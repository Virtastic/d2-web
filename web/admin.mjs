// The host's page of a hosted server, /admin: who plays, the realm's accounts, where the game files
// come from, who gets in, and the invitations. The first time, with nothing chosen, it asks one
// thing after the other.
//
// Nobody gets anything here but the bare page without the cookie that the link of "d2-host admin"
// is exchanged for (access.mjs, adminGate).
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { adminGate, body, invite, invites, ourPage, uninvite } from './access.mjs';
import { askRealm, backup, oneByte } from './realm-admin.mjs';
import { choices } from './settings.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const POST = 4096;  // a text of 500 letters, whatever they need
const NEWS = 500;   // letters: the realm's limit (Admin.cpp)
const sleep = (ms) => new Promise((go) => { setTimeout(go, ms); });

// state(): what the page shows. apply(changes): puts settings into effect; throws { unready: [..] }
// when the game folder lacks what they need. send(req, res, code, type, body, headers). control:
// the path of the realm's socket, or empty: the page has then nothing about players. characters: the
// single-player ones saved here (saves-store.mjs), or null.
export function adminPages({ dir, fronts, log, state, apply, send, control = '', characters = null }) {
  const door = adminGate(dir, { fronts, log });
  const page = readFileSync(join(here, 'admin.html'));
  const style = readFileSync(join(here, 'admin.css'));
  const script = createHash('sha256').update(/<script>([^]*)<\/script>/.exec(page)[1]).digest('base64');
  const fresh = { 'Cache-Control': 'no-store' };
  const json = (req, res, code, what) => send(req, res, code, 'application/json', Buffer.from(JSON.stringify(what)), fresh);
  const all = () => ({ ...state(), players: Boolean(control), invites: invites(dir) });

  // What the realm answers, as a post's answer.
  async function realm(...words) {
    let said;
    try { said = await askRealm(control, ...words); } catch (error) {
      log(`admin: no answer from the realm (${error.code ?? error.message})`);
      return [503, { error: 'The Battle.net realm did not answer. It may be starting: try again in a moment.' }];
    }
    return [said.error ? 400 : 200, said];
  }
  const account = (what, ...more) => ({ name }) => realm(what, String(name ?? ''), ...more);

  const players = {
    // The page asks for this every few seconds: a realm that is away is an answer, not an error.
    async online() {
      try { return [200, await askRealm(control, 'state')]; } catch { return [200, { away: true }]; }
    },
    accounts: ({ from, query, banned }) => realm('accounts', Math.max(0, Math.trunc(Number(from)) || 0), String(query ?? '').slice(0, 32), banned ? 1 : 0),
    kick: account('kick'),
    ban: ({ name, address }) => realm('ban', String(name ?? ''), address ? 1 : 0),
    unban: account('unban'),
    reset: account('reset'),
    // A character in a game is stored as it leaves, a moment after it is told to.
    async delete({ name }) {
      for (let i = 0; ; i++) {
        const [code, said] = await realm('delete', String(name ?? ''));
        if (!said.busy) return [code, said];
        if (i === 20) return [409, { error: 'A character of this account is still leaving its game. Try again in a moment.' }];
        await sleep(250);
      }
    },
    news({ text }) {
      const news = String(text ?? '').replaceAll('\r\n', '\n');
      if (news.length > NEWS) return [400, { error: `The news can have ${NEWS} letters.` }];
      if (!oneByte(news)) return [400, { error: 'The game’s font lacks some of these letters. It has those of Western European languages, and no emoji or curly quotes.' }];
      return realm('news', news);
    },
  };

  const posts = {
    ...(control && players),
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

  // One that fails midway breaks the connection: the browser then says that the file is not whole.
  async function download(res, what) {
    const begin = () => res.writeHead(200, { ...fresh, 'Content-Type': 'application/x-tar', 'X-Content-Type-Options': 'nosniff',
      'Content-Disposition': `attachment; filename="opend2-${what}-${new Date().toISOString().slice(0, 10)}.tar"` });
    try {
      if (what === 'accounts') await backup(control, res, begin);
      else {
        begin();
        for (const part of characters.tar()) {
          if (!res.write(part)) await new Promise((go) => { res.once('drain', go); res.once('close', go); });
          if (res.destroyed) return;
        }
      }
      res.end();
    } catch (error) {
      log(`admin: the backup failed (${error.code ?? error.message})`);
      if (res.headersSent) res.destroy();
      else res.writeHead(503, { ...fresh, 'Content-Type': 'text/plain' }).end('The Battle.net realm did not answer.\n');
    }
  }

  async function answer(req, res, path) {
    if (path === '/admin.css' && req.method !== 'POST') return send(req, res, 200, 'text/css; charset=utf-8', style, { 'Cache-Control': 'no-cache' });
    if (path === '/admin' && req.method !== 'POST') {
      return send(req, res, 200, 'text/html; charset=utf-8', page, { ...fresh,
        'Content-Security-Policy': `default-src 'none'; script-src 'sha256-${script}'; style-src 'self'; img-src data:; `
          + "connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" });
    }
    // The page asks this first to know whether it is locked: no error in anybody's console.
    if (path === '/admin/state' && req.method !== 'POST') return json(req, res, 200, door.claims(req) ? all() : { locked: true });
    if (path === '/admin/backup' && req.method === 'GET' && control) return door.claims(req) ? download(res, 'accounts') : json(req, res, 401, {});
    if (path === '/admin/characters' && req.method === 'GET' && characters) return door.claims(req) ? download(res, 'characters') : json(req, res, 401, {});
    if (req.method !== 'POST') return json(req, res, 404, {});
    if (!ourPage(req)) return send(req, res, 403, 'text/plain', Buffer.from('refused\n'), { ...fresh, Connection: 'close' });
    const text = await body(req, POST);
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
