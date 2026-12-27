// The host's page of a hosted server, /admin: the bare page for anybody, and what it asks for only
// for who is let in (access.mjs, adminGate). What it can do is in the parts, admin-*.mjs, each
//
//   (ctx) => ({ state(me), posts: { name: action }, raws: { 'GET name': action } })
//
// state: its share of what GET admin/state answers. An action:
//   act(asked, me)            a post: answers [status, JSON]. asked is what the page sent, an object
//   act(req, res, rest, me)   a raw one, which answers by itself; rest is the path after its name
//   role: 'helper'            helpers may do it too; without it only an owner
//   again: true               wants the password entered in the last minutes
//   record(asked, said)       the line for the record of who did what, once it is done; no secrets
//   most                      bytes a post may have, where 4096 are not enough
// me: { name, role: 'owner' | 'helper', fresh }: who asks, and whether the password was just entered.
// (access.mjs's claims has more in it.) act may answer a third thing, headers.
import { readdirSync, readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { FULL, adminGate, body, ourPage } from './access.mjs';
import { backupsPart } from './admin-backups.mjs';
import { channelsPart } from './admin-channels.mjs';
import { filesPart } from './admin-files.mjs';
import { ladderPart } from './admin-ladder.mjs';
import { peoplePart, recordBook, tidy } from './admin-people.mjs';
import { realmPart } from './admin-realm.mjs';
import { rulesPart } from './admin-rules.mjs';
import { serverPart } from './admin-server.mjs';
import { settingsPart } from './admin-settings.mjs';
import { NoSuchLetter, askRealm } from './realm-admin.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const PARTS = [settingsPart, filesPart, realmPart, ladderPart, channelsPart, rulesPart, backupsPart, serverPart, peoplePart];
const POST = 4096;
const fresh = { 'Cache-Control': 'no-store' };
const POLICY = "default-src 'none'; script-src 'self'; style-src 'self'; img-src data:; connect-src 'self'; "
  + "base-uri 'none'; form-action 'none'; frame-ancestors 'none'";

// dir: the access folder. fronts: the trusted proxies. log(text). host: what host.mjs lets the page
// see and change, { state(), apply(changes) }. send(req, res, code, type, body, headers). control:
// the path of the realm's socket, or empty: the page has then nothing about players. characters: the
// single-player ones saved here (saves-store.mjs), or null. keeper: the path of the keeper's socket
// (selfhost/keeper), or empty.
export function adminPages({ dir, fronts, log, host, send, control = '', characters = null, keeper = '' }) {
  const book = recordBook(dir, { log });
  const door = adminGate(dir, { fronts, log, record: book.add, full: book.full });
  const page = readFileSync(join(here, 'admin.html'));
  const style = readFileSync(join(here, 'admin.css'));
  const scripts = new Map(readdirSync(join(here, 'admin')).filter((f) => /(?<!\.test)\.mjs$/.test(f)).map((f) => [f, readFileSync(join(here, 'admin', f))]));
  const json = (req, res, code, what, headers) => send(req, res, code, 'application/json', Buffer.from(JSON.stringify(what)), { ...fresh, ...headers });
  const plain = (req, res, code, what) => send(req, res, code, 'text/plain', Buffer.from(what), { ...fresh, Connection: 'close' });

  // What the realm answers to a request of its channel, as a post's answer.
  async function realm(...words) {
    let said;
    try { said = await askRealm(control, ...words); } catch (error) {
      if (error instanceof NoSuchLetter) return [400, { error: error.message }];
      log(`admin: no answer from the realm (${error.code ?? error.message})`);
      return [503, { error: 'The Battle.net realm did not answer. It may be starting: try again in a moment.' }];
    }
    return [said.error ? 400 : 200, said];
  }

  const parts = [];
  const all = (me) => Object.assign({ me: { name: me.name, role: me.role, fresh: me.fresh, password: me.password, given: me.given } },
    ...parts.map((p) => p.state?.(me)));
  const record = (me, text) => {
    log(`admin: ${me.name}: ${tidy(text)}`);
    book.add(me.name, text, me.address);
  };
  const ctx = { dir, fronts, log, host, send, control, characters, keeper, all, record, door, book, realm };
  for (const part of PARTS) parts.push(part(ctx));
  const posts = Object.assign({}, ...parts.map((p) => p.posts));
  const raws = Object.assign({}, ...parts.map((p) => p.raws));

  // Why somebody who is let in may not do this now, as an answer, or null.
  const refusal = (action, me) => {
    if (action.role !== 'helper' && me.role !== 'owner') return [403, { error: 'Only an owner of this server may do that.' }];
    if (action.again && !me.fresh) return [403, { again: true }];
    return action.record && book.full(me.name) ? FULL : null;
  };

  async function answer(req, res, path) {
    const reading = req.method === 'GET' || req.method === 'HEAD';
    if (reading) {
      if (path === '/admin.css') return send(req, res, 200, 'text/css; charset=utf-8', style, { 'Cache-Control': 'no-cache' });
      if (path === '/admin') return send(req, res, 200, 'text/html; charset=utf-8', page, { ...fresh, 'Content-Security-Policy': POLICY });
      const script = path.startsWith('/admin/ui/') && scripts.get(path.slice('/admin/ui/'.length));
      if (script) return send(req, res, 200, 'text/javascript; charset=utf-8', script, { 'Cache-Control': 'no-cache' });
      // The page asks this first to know whether it is locked: no error in anybody's console.
      if (path === '/admin/state') {
        const me = door.claims(req);
        return json(req, res, 200, me ? all(me) : { locked: true });
      }
    }
    const [what, ...rest] = path.slice('/admin/'.length).split('/');
    const raw = `${req.method} ${what}`;
    if (Object.hasOwn(raws, raw)) {
      if (!reading && !ourPage(req)) return plain(req, res, 403, 'refused\n');
      const me = door.claims(req);
      const no = me ? refusal(raws[raw], me) : [401, {}];
      if (no) return json(req, res, ...no);
      return raws[raw].act(req, res, rest.join('/'), me);
    }
    if (req.method !== 'POST') return json(req, res, 404, {});
    if (!ourPage(req)) return plain(req, res, 403, 'refused\n');
    const action = Object.hasOwn(posts, what) && !rest.length ? posts[what] : null;
    // Who is not let in has no more to say than a code, or a name and password.
    const signing = what === 'enter' || what === 'login';
    const early = signing ? null : door.claims(req);
    const text = await body(req, (early && action?.most) || POST);
    if (text === null) return plain(req, res, 413, 'too long\n');
    if (what === 'enter') {
      const { status, cookie } = door.redeem(req, text);
      return send(req, res, status, 'text/plain', Buffer.alloc(0), { ...fresh, ...(cookie && { 'Set-Cookie': cookie }) });
    }
    // Asked again: the session may have ended while the post arrived.
    const me = signing ? null : door.claims(req);
    if (!me && !signing) return json(req, res, 401, {});
    let asked;
    try { asked = JSON.parse(text); } catch { /* below */ }
    const understood = asked && typeof asked === 'object' && !Array.isArray(asked);
    if (what === 'login' && understood) return json(req, res, ...await door.login(req, asked.name, asked.password));
    if (!action || !understood) return json(req, res, 400, { error: 'The server did not understand.' });
    const no = refusal(action, me);
    if (no) return json(req, res, ...no);
    const [code, said, headers] = await action.act(asked, me);
    const did = code === 200 && action.record?.(asked, said);
    if (did) record(me, did);
    return json(req, res, code, said, headers);
  }

  // Answers whether the path is the admin page's.
  return async (req, res, path) => {
    if (path !== '/admin' && path !== '/admin.css' && !path.startsWith('/admin/')) return false;
    await answer(req, res, path);
    return true;
  };
}
