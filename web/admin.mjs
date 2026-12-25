// The host's page of a hosted server, /admin: where the game files come from, who gets in, and the
// invitations. The first time, with nothing chosen, it asks one thing after the other.
//
// Nobody gets anything here but the bare page without the cookie that the link of "d2-host admin"
// is exchanged for (access.mjs, adminGate).
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { adminGate, body, invite, invites, ourPage, uninvite } from './access.mjs';
import { choices } from './settings.mjs';

const here = dirname(fileURLToPath(import.meta.url));

// state(): what the page shows. apply(changes): puts settings into effect; throws { unready: [..] }
// when the game folder lacks what they need. send(req, res, code, type, body, headers).
export function adminPages({ dir, fronts, log, state, apply, send }) {
  const door = adminGate(dir, { fronts, log });
  const page = readFileSync(join(here, 'admin.html'));
  const style = readFileSync(join(here, 'admin.css'));
  const script = createHash('sha256').update(/<script>([^]*)<\/script>/.exec(page)[1]).digest('base64');
  const fresh = { 'Cache-Control': 'no-store' };
  const json = (req, res, code, what) => send(req, res, code, 'application/json', Buffer.from(JSON.stringify(what)), fresh);
  const all = () => ({ ...state(), invites: invites(dir) });

  const posts = {
    async settings(wanted) {
      const changes = choices(wanted);
      if (!changes) return [400, { error: 'These are not settings of this server.' }];
      try { await apply(changes); } catch (error) {
        if (!error.unready) throw error;
        return [409, { error: 'The game folder is not ready for that:', list: error.unready }];
      }
      log(`admin: ${Object.entries(changes).map(([name, value]) => `${name}=${value}`).join(' ')}`);
      return [200, all()];
    },
    invite({ name }) {
      let code;
      try { code = invite(dir, String(name ?? '')); } catch (error) {
        if (error.code) throw error;  // the disk's trouble, not the name's
        return [400, { error: error.message }];
      }
      return [200, { ...all(), code }];
    },
    uninvite: ({ name }) => (uninvite(dir, String(name ?? '')) ? [200, all()] : [404, { error: 'That name is not invited.' }]),
  };

  async function answer(req, res, path) {
    if (path === '/admin.css' && req.method !== 'POST') return send(req, res, 200, 'text/css; charset=utf-8', style, { 'Cache-Control': 'no-cache' });
    if (path === '/admin' && req.method !== 'POST') {
      return send(req, res, 200, 'text/html; charset=utf-8', page, { ...fresh,
        'Content-Security-Policy': `default-src 'none'; script-src 'sha256-${script}'; style-src 'self'; img-src data:; `
          + "connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" });
    }
    // The page asks this first to know whether it is locked: no error in anybody's console.
    if (path === '/admin/state' && req.method !== 'POST') return json(req, res, 200, door.claims(req) ? all() : { locked: true });
    if (req.method !== 'POST') return json(req, res, 404, {});
    if (!ourPage(req)) return send(req, res, 403, 'text/plain', Buffer.from('refused\n'), { ...fresh, Connection: 'close' });
    const text = await body(req);
    if (text === null) return send(req, res, 413, 'text/plain', Buffer.from('too long\n'), { ...fresh, Connection: 'close' });
    if (path === '/admin/enter') {
      const { status, cookie } = door.redeem(req, text);
      return send(req, res, status, 'text/plain', Buffer.alloc(0), { ...fresh, ...(cookie && { 'Set-Cookie': cookie }) });
    }
    if (!door.claims(req)) return json(req, res, 401, {});
    const what = path.slice('/admin/'.length);
    let asked;
    try { asked = JSON.parse(text); } catch { /* below */ }
    if (!Object.hasOwn(posts, what) || !asked || typeof asked !== 'object') return json(req, res, 400, { error: 'The server did not understand.' });
    return json(req, res, ...await posts[what](asked));
  }

  // Answers whether the path is the admin page's.
  return async (req, res, path) => {
    if (path !== '/admin' && path !== '/admin.css' && !path.startsWith('/admin/')) return false;
    await answer(req, res, path);
    return true;
  };
}
