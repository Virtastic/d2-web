// The players' single-player characters on the server (D2_SAVES=server): what saves-sync.mjs in the
// page reads and writes. The browser keeps its own copy, and the game plays from that one.
//
// Kept in D2_ACCESS_DIR/saves, a folder for each player: <character>.d2s, <character>.key, the stash
// pages <character>.d2x and the shared _LOD_[HC_]SharedStashSave.sss, who.json with whose it is,
// <file>.past, the hashes of its last versions, by which a browser knows its own for an older one, and
// <file>.gone, the hash of a file its player deleted, so that another browser of theirs deletes it too
// and does not bring it back.
//
// Items move between a character and the stash files, so several files are also taken in one request,
// all or none: <file>.next hold them and .commit lists what is to be done, so that a server that stops
// in the middle finishes it.
//
// Who a player is: the name their invitation or the sign-in in front of the server gives, or
// else a code this browser gets as a cookie, which the player can take to another browser as a link.
import { createHash, randomBytes } from 'node:crypto';
import { existsSync, mkdirSync, readdirSync, readFileSync, renameSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { bytes, cookies, https, limiter, ourPage, seal } from './access.mjs';
import { network, playerAddress } from './bridge.mjs';
import { SAVED, STASH, characterName, mostOf, whole, wholeStash } from './savefile.mjs';
import { replace } from './settings.mjs';

const YEAR = 365 * 24 * 3600;
const CODE = /^[\w-]{22}$/;
const FILES = 400;               // of one player, deleted ones included
const PAST = 50;                 // earlier versions a file's hashes are kept of
const ROOM = 1024 ** 3;          // of all players
const SET = 32 * 1024 * 1024;    // bytes of one request with several files
const NEW_PLAYERS = 20;          // from one address in an hour
const HOUR = 3600 * 1000;
const PLAYER = /^[0-9a-f]{32}$/;
const JOURNAL = '.commit';

const hashOf = (content) => createHash('sha256').update(content).digest('hex');
const stem = (name) => name.slice(0, name.lastIndexOf('.')).toLowerCase();

// Whether this is not to be kept: cut, damaged, or not what its name says.
function refuses(name, content) {
  if (content.length > mostOf(name)) return true;
  if (/\.d2s$/i.test(name)) return !whole(content) || `${characterName(content)}.d2s`.toLowerCase() !== name.toLowerCase();
  if (STASH.test(name)) return !wholeStash(name, content);
  return !content.length;
}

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
    for (const player of players()) {
      recover(player);
      for (const file of inside(join(dir, player))) used += sizeOf(join(dir, player, file));
    }
  }

  const past = (path) => { try { return readFileSync(`${path}.past`, 'latin1').split('\n').filter(Boolean); } catch { return []; } };

  // Does what a journal lists. Each step can be done again after a stop.
  function carryOut(folder, plan) {
    for (const name of plan.put) {
      const path = join(folder, name);
      const next = `${path}.next`;
      if (!existsSync(next)) continue;  // in place already
      if (existsSync(path)) {
        const old = hashOf(readFileSync(path));
        if (old !== hashOf(readFileSync(next))) replace(`${path}.past`, [...past(path).filter((h) => h !== old), old].slice(-PAST).join('\n'));
      }
      renameSync(next, path);
      rmSync(`${path}.gone`, { force: true });
    }
    for (const name of plan.del) {
      const path = join(folder, name);
      if (!existsSync(path)) continue;
      replace(`${path}.gone`, hashOf(readFileSync(path)));
      rmSync(path);
      rmSync(`${path}.past`, { force: true });
    }
    rmSync(join(folder, JOURNAL), { force: true });
  }

  // A commit that a stop cut in two is finished; files staged for one that never began are dropped.
  function recover(id) {
    const folder = join(dir, id);
    const names = inside(folder);
    if (names.includes(JOURNAL)) carryOut(folder, JSON.parse(readFileSync(join(folder, JOURNAL), 'utf8')));
    else for (const file of names) if (file.endsWith('.next')) rmSync(join(folder, file), { force: true });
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

  // The game does not tell upper from lower case in a name, so neither do the files here.
  function list(id) {
    recover(id);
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

  // Takes the files wanted, { name, over, content } with no content for one to delete, all or none.
  // Each only over the version the page has seen: another browser's is never lost without a word.
  function write(req, id, wanted, named) {
    const folder = join(dir, id);
    const files = list(id);
    const puts = [];
    const dels = [];
    let stale = false;
    for (const { name, over, content } of wanted) {
      const there = files.get(name.toLowerCase());
      const current = there?.hash ?? '';
      if (current === (content ? hashOf(content) : '')) continue;  // so already
      if (current !== over) stale = true;
      else if (content) puts.push({ name: there?.name ?? name, content, there });
      else dels.push({ name: there.name, hash: current });
    }
    if (stale) return [412, { files: Object.fromEntries(wanted.map((w) => [w.name, files.get(w.name.toLowerCase())?.hash ?? ''])) }];
    // A deleted character's own pages go with it: a new one of the name must never find them.
    for (const { name } of [...dels]) {
      if (!/\.d2s$/i.test(name)) continue;
      const pages = files.get(`${stem(name)}.d2x`);
      const touched = [...puts, ...dels].some((f) => f.name.toLowerCase() === pages?.name.toLowerCase());
      if (pages?.hash && !touched) dels.push({ name: pages.name, hash: pages.hash });
    }
    // Nor are pages kept without their character.
    const have = new Set([...files].filter(([, f]) => f.hash).map(([key]) => key));
    for (const { name } of puts) have.add(name.toLowerCase());
    for (const { name } of dels) have.delete(name.toLowerCase());
    if (puts.some(({ name }) => /\.d2x$/i.test(name) && !have.has(`${stem(name)}.d2s`))) return [400, {}];
    if (!puts.length && !dels.length) return [200, {}];

    if (files.size + puts.filter((p) => !p.there).length > FILES) return [507, {}];
    let more = 0;
    for (const { name, content } of puts) more += content.length - sizeOf(join(folder, name));
    for (const { name } of dels) more -= sizeOf(join(folder, name));
    if (more > 0 && used + more > room) {
      log(`no room for more single-player characters: ${Math.round(used / 1024 ** 2)} MB are in use`);
      return [507, {}];
    }
    if (!inside(folder).length) {
      if (!mayBegin(network(playerAddress(req, fronts)))) return [429, {}];
      mkdirSync(folder, { recursive: true, mode: 0o700 });
      replace(join(folder, 'who.json'), JSON.stringify({ name: named ?? null, since: new Date(now()).toISOString() }));
    }
    const plan = { put: puts.map((p) => p.name), del: dels.map((d) => d.name) };
    for (const { name, content } of puts) replace(join(folder, `${name}.next`), content);
    replace(join(folder, JOURNAL), JSON.stringify(plan));
    carryOut(folder, plan);
    used += more;
    return [200, {}];
  }

  // The files of a request for several, or null when it is none.
  function asked(text) {
    let files;
    try { files = JSON.parse(text).files; } catch { return null; }
    if (!Array.isArray(files) || !files.length || files.length > FILES) return null;
    const seen = new Set();
    const wanted = [];
    for (const file of files) {
      const { name, over, data } = file ?? {};
      if (typeof name !== 'string' || !SAVED.test(name) || seen.has(name.toLowerCase())) return null;
      if (typeof over !== 'string' || (data !== null && typeof data !== 'string')) return null;
      seen.add(name.toLowerCase());
      const content = data === null ? null : Buffer.from(data, 'base64');
      if (content && refuses(name, content)) return null;
      wanted.push({ name, over, content });
    }
    return wanted;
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
    // Several files at once.
    if (path === '/saves' && req.method === 'PUT') {
      if (!me) return json(404, {});
      const text = await bytes(req, SET, 120000);
      if (text === null) return json(413, {}, { Connection: 'close' });
      const wanted = asked(text.toString('utf8'));
      return wanted ? json(...write(req, me.id, wanted, me.name)) : json(400, {});
    }
    const name = path.slice('/saves/'.length);
    if (!me || !SAVED.test(name)) return json(404, {});
    if (req.method === 'GET') {
      const there = list(me.id).get(name.toLowerCase());
      if (!there?.hash) return json(404, {});
      const content = readFileSync(join(dir, me.id, there.name));
      return send(req, res, 200, 'application/octet-stream', content, { ...fresh, ETag: `"${hashOf(content)}"` });
    }
    const over = /^"([0-9a-f]{64})"$/.exec(req.headers['if-match'] ?? '')?.[1] ?? '';
    if (req.method === 'DELETE') {
      // The shared stash belongs to every character.
      if (/\.sss$/i.test(name)) return json(400, {});
      const [code, said] = write(req, me.id, [{ name, over, content: null }], me.name);
      return json(code, code === 412 ? { hash: said.files[name] } : said);
    }
    if (req.method !== 'PUT') return json(405, {}, { Allow: 'GET, PUT, DELETE' });
    const content = await bytes(req, mostOf(name), STASH.test(name) ? 120000 : undefined);
    if (content === null) return json(413, {}, { Connection: 'close' });
    if (refuses(name, content)) return json(400, {});
    const [code, said] = write(req, me.id, [{ name, over, content }], me.name);
    if (code === 200) return json(200, { hash: hashOf(content) });
    return json(code, code === 412 ? { hash: said.files[name] } : said);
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
      // A player's folder is read in one go, so that no request changes it halfway.
      recover(id);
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
