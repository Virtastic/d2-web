// The players' single-player characters on the server (D2_SAVES=server): what saves-sync.mjs in the
// page reads and writes. The browser keeps its own copy, and the game plays from that one.
//
// Kept in D2_ACCESS_DIR/saves, a folder for each player: <character>.d2s and <character>.key, who.json with
// whose it is, <file>.past, the hashes of its last versions, by which a browser knows its own for an
// older one, and <file>.gone, the hash of a file its player deleted, so that another browser of theirs
// deletes it too and does not bring it back.
//
// Who a player is: the name their invitation or the sign-in in front of the server gives, or
// else a code this browser gets as a cookie, which the player can take to another browser as a link.
import { createHash, randomBytes } from 'node:crypto';
import { mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { bytes, cookies, https, limiter, ourPage, seal } from './access.mjs';
import { network, playerAddress } from './bridge.mjs';
import { MOST, SAVED, characterName, whole } from './savefile.mjs';
import { replace } from './settings.mjs';

const YEAR = 365 * 24 * 3600;
const CODE = /^[\w-]{22}$/;
const FILES = 200;               // of one player, deleted ones included
const PAST = 50;                 // earlier versions a file's hashes are kept of
const ROOM = 1024 ** 3;          // of all players
const NEW_PLAYERS = 20;          // from one address in an hour
const HOUR = 3600 * 1000;
const PLAYER = /^[0-9a-f]{32}$/;

const hashOf = (content) => createHash('sha256').update(content).digest('hex');

// who(req): the name the player is known by, or null.
export function savesPages({ dir, accessDir, fronts = [], log = () => {}, who = () => null, send, room = ROOM, now = Date.now }) {
  mkdirSync(dir, { recursive: true, mode: 0o700 });
  // A folder that cannot be written is found out now and not at a player's first save.
  writeFileSync(join(dir, '.try'), '');
  rmSync(join(dir, '.try'));
  const { mark } = seal(accessDir);
  const cookie = `d2saves-${mark}`;
  const { count, refusing } = limiter(now);
  const newcomers = new Map();  // address -> times

  const players = () => readdirSync(dir).filter((n) => PLAYER.test(n));
  const inside = (folder) => { try { return readdirSync(folder); } catch { return []; } };
  const sizeOf = (path) => statSync(path, { throwIfNoEntry: false })?.size ?? 0;
  let used = 0;
  // Also after a restore has put other files in the folder.
  function recount() {
    used = 0;
    for (const player of players()) for (const file of inside(join(dir, player))) used += sizeOf(join(dir, player, file));
  }
  recount();

  function mayBegin(address) {
    const at = now();
    for (const [known, times] of newcomers) {
      const recent = times.filter((t) => at - t < HOUR);
      if (recent.length) newcomers.set(known, recent); else newcomers.delete(known);
    }
    const times = newcomers.get(address) ?? [];
    if (times.length >= NEW_PLAYERS) return false;
    newcomers.set(address, [...times, at]);
    return true;
  }

  // The player of a request: a folder's name, and the name or the code it is made from.
  function player(req) {
    const name = who(req);
    if (name) return { name, id: hashOf(`name:${name}`).slice(0, 32) };
    const code = [...cookies(req, cookie)].find((c) => CODE.test(c));
    return code ? { code, id: hashOf(`code:${code}`).slice(0, 32) } : null;
  }
  const setCookie = (req, code) => ({ 'Set-Cookie': `${cookie}=${code}; Path=/; Max-Age=${YEAR}; HttpOnly; SameSite=Strict${https(req, fronts) ? '; Secure' : ''}` });

  const past = (path) => { try { return readFileSync(`${path}.past`, 'latin1').split('\n').filter(Boolean); } catch { return []; } };

  // The game does not tell upper from lower case in a name, so neither do the files here.
  function list(id) {
    const files = new Map();
    for (const file of inside(join(dir, id))) {
      const gone = file.endsWith('.gone');
      const name = gone ? file.slice(0, -5) : file;
      if (!SAVED.test(name) || (gone && files.has(name.toLowerCase()))) continue;
      const content = readFileSync(join(dir, id, file));
      files.set(name.toLowerCase(), gone ? { name, gone: content.toString('latin1') } : { name, hash: hashOf(content), past: past(join(dir, id, file)) });
    }
    return files;
  }

  function write(req, id, name, content, known, named) {
    const folder = join(dir, id);
    const files = list(id);
    const there = files.get(name.toLowerCase());
    // Only over the version the page has seen: another browser's is never lost without a word.
    if ((there?.hash ?? '') !== known) return [412, { hash: there?.hash ?? '' }];
    if (!there && files.size >= FILES) return [507, {}];
    const old = there?.hash ? sizeOf(join(folder, there.name)) : 0;
    if (used + content.length - old > room) {
      log(`no room for more single-player characters: ${Math.round(used / 1024 ** 2)} MB are in use`);
      return [507, {}];
    }
    if (!inside(folder).length) {
      if (!mayBegin(network(playerAddress(req, fronts)))) return [429, {}];
      mkdirSync(folder, { recursive: true, mode: 0o700 });
      replace(join(folder, 'who.json'), JSON.stringify({ name: named ?? null, since: new Date(now()).toISOString() }));
    }
    const path = join(folder, there?.name ?? name);
    const hash = hashOf(content);
    if (there?.hash && there.hash !== hash) replace(`${path}.past`, [...there.past.filter((h) => h !== hash), there.hash].slice(-PAST).join('\n'));
    replace(path, content);
    rmSync(`${path}.gone`, { force: true });
    used += content.length - old;
    return [200, { hash }];
  }

  function remove(id, name, known) {
    const there = list(id).get(name.toLowerCase());
    if (!there?.hash) return [200, {}];
    if (there.hash !== known) return [412, { hash: there.hash }];
    const path = join(dir, id, there.name);
    const size = sizeOf(path);
    replace(`${path}.gone`, there.hash);
    rmSync(path);
    rmSync(`${path}.past`, { force: true });
    used -= size;
    return [200, {}];
  }

  // A request for /saves or below it.
  async function answer(req, res, path) {
    const fresh = { 'Cache-Control': 'no-store' };
    const json = (code, what, extra) => send(req, res, code, 'application/json', Buffer.from(JSON.stringify(what)), { ...fresh, ...extra });
    // A request another site makes the browser send comes without the cookie, and must not set a new one.
    if (!ourPage(req) || (req.headers['sec-fetch-site'] ?? 'same-origin') !== 'same-origin') return json(403, {}, { Connection: 'close' });
    const me = player(req);
    if (path === '/saves' && req.method === 'GET') {
      if (me?.name) return json(200, { id: me.id.slice(0, 8), files: [...list(me.id).values()], name: me.name });
      const code = me?.code ?? randomBytes(16).toString('base64url');
      const id = hashOf(`code:${code}`).slice(0, 32);
      return json(200, { id: id.slice(0, 8), files: [...list(id).values()], code }, setCookie(req, code));
    }
    // The code of another browser, from its link.
    if (path === '/saves' && req.method === 'POST') {
      const address = playerAddress(req, fronts);
      if (refusing(address)) return json(429, {}, { Connection: 'close' });
      const code = (await bytes(req, 64))?.toString('latin1') ?? '';
      if (who(req)) return json(409, {});
      if (!CODE.test(code) || !inside(join(dir, hashOf(`code:${code}`).slice(0, 32))).length) { count(address); return json(404, {}); }
      return json(200, {}, setCookie(req, code));
    }
    const name = path.slice('/saves/'.length);
    if (!me || !SAVED.test(name)) return json(404, {});
    if (req.method === 'GET') {
      const there = list(me.id).get(name.toLowerCase());
      if (!there?.hash) return json(404, {});
      const content = readFileSync(join(dir, me.id, there.name));
      return send(req, res, 200, 'application/octet-stream', content, { ...fresh, ETag: `"${hashOf(content)}"` });
    }
    const known = /^"([0-9a-f]{64})"$/.exec(req.headers['if-match'] ?? '')?.[1] ?? '';
    if (req.method === 'DELETE') return json(...remove(me.id, name, known));
    if (req.method !== 'PUT') return json(405, {}, { Allow: 'GET, PUT, DELETE' });
    const content = await bytes(req, MOST);
    if (content === null) return json(413, {}, { Connection: 'close' });
    if (/\.d2s$/i.test(name) ? !whole(content) || `${characterName(content)}.d2s`.toLowerCase() !== name.toLowerCase() : !content.length) return json(400, {});
    return json(...write(req, me.id, name, content, known, me.name));
  }

  // For the admin page.
  function kept() {
    const all = players().map((id) => inside(join(dir, id)).filter((f) => /\.d2s$/i.test(f)).length);
    return { players: all.filter(Boolean).length, characters: all.reduce((a, b) => a + b, 0) };
  }

  // Everything as a tar file (POSIX ustar), a player's folder at a time.
  function* tar() {
    const entry = (name, content, type) => {
      const head = Buffer.alloc(512);
      const octal = (value, at, width) => head.write(value.toString(8).padStart(width - 1, '0'), at, 'latin1');
      head.write(name, 0, 100, 'latin1');
      octal(type === '5' ? 0o700 : 0o600, 100, 8);
      octal(process.getuid() & 0o7777777, 108, 8);
      octal(process.getgid() & 0o7777777, 116, 8);
      octal(content.length, 124, 12);
      octal(Math.floor(now() / 1000), 136, 12);
      head.fill(' ', 148, 156);
      head.write(type, 156, 'latin1');
      head.write('ustar\x0000', 257, 'latin1');
      head.write(`${head.reduce((a, b) => a + b, 0).toString(8).padStart(6, '0')}\0 `, 148, 'latin1');
      return Buffer.concat([head, content, Buffer.alloc(-content.length & 511)]);
    };
    for (const id of players()) {
      const parts = [entry(`${id}/`, Buffer.alloc(0), '5')];
      for (const file of inside(join(dir, id))) {
        if (!SAVED.test(file.replace(/\.(gone|past)$/, '')) && file !== 'who.json') continue;
        let content;
        try { content = readFileSync(join(dir, id, file)); } catch { continue; }  // deleted meanwhile
        parts.push(entry(`${id}/${file}`, content, '0'));
      }
      yield Buffer.concat(parts);
    }
    yield Buffer.alloc(1024);
  }

  return { answer, kept, tar, recount };
}
