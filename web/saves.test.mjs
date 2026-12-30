// Single-player characters saved on the server: the server's side (saves-store.mjs) and the page's
// (saves-sync.mjs), the second in browsers made of a few maps.
//   node --test web/saves.test.mjs
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { existsSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:http';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { SAVED, characterName, itemsIn, whole, wholeStash } from './savefile.mjs';
import { savesPages } from './saves-store.mjs';
import { serverSaves, takeLink } from './saves-sync.mjs';
import { exportable, importFiles, wanted } from './saves.mjs';
import { stash } from './stash-stand-in.mjs';

// A character's file as the game writes it: header, length, checksum.
function hero(name, level = 1, more = 0) {
  const b = Buffer.alloc(0x14f + more, 0);
  b.writeUInt32LE(0xaa55aa55, 0);
  b.writeUInt32LE(0x60, 4);
  b.writeUInt32LE(b.length, 8);
  b.write(name, 20, 'latin1');
  b[43] = level;
  b.writeUInt32LE(1_798_000_000, 48);
  let sum = 0;
  for (const c of b) sum = (c + (sum < 0 ? 1 : 0) + sum * 2) | 0;
  b.writeInt32LE(sum, 12);
  return b;
}

async function server(t, more = {}) {
  const top = mkdtempSync(join(tmpdir(), 'd2saves-'));
  const dir = join(top, 'saves');
  const send = (req, res, code, type, content, extra) => { res.writeHead(code, { 'Content-Type': type, 'Content-Length': content.length, ...extra }); res.end(content); };
  const store = savesPages({ dir, accessDir: top, send, ...more });
  const http = createServer((req, res) => { store.answer(req, res, new URL(req.url, 'http://h').pathname).catch((e) => { res.writeHead(500); res.end(String(e.stack)); }); });
  await new Promise((ok) => { http.listen(0, '127.0.0.1', ok); });
  t.after(() => { http.closeAllConnections(); http.close(); rmSync(top, { recursive: true, force: true }); });
  return { dir, store, url: `http://127.0.0.1:${http.address().port}/saves` };
}

// A browser: its storage, its cookie, and the globals the page's modules use while it is the one at work.
const real = globalThis.fetch;
class Browser {
  files = new Map(); kept = new Map(); cookie = ''; asked = []; clock = 1; online = true; answer = 'there'; report = null;
  sent = [];    // the requests that change something on the server
  dies = null;  // a file whose writing the tab does not survive
  deaf = false;  // the server takes a change and its answer is lost
  constructor(url) { this.url = url; }
  put(name, bytes) { this.files.set(name, { bytes: Buffer.from(bytes), at: this.clock++ }); }
  level(name) { return this.files.get(`${name}.d2s`)?.bytes[43]; }
  use() {
    const { files, kept } = this;
    const handle = (name) => ({ kind: 'file',
      getFile: async () => { const f = files.get(name); if (!f) throw new DOMException('gone', 'NotFoundError'); return { lastModified: f.at, size: f.bytes.length, arrayBuffer: async () => Uint8Array.from(f.bytes).buffer }; },
      createWritable: async () => { let got; return { write: async (b) => { got = b; }, close: async () => { if (this.dies === name) throw new Error('the tab is gone'); this.put(name, got); } }; } });
    const folder = { getDirectoryHandle: async () => folder, getFileHandle: async (name) => handle(name), removeEntry: async (name) => { files.delete(name); },
      async* entries() { for (const name of [...files.keys()]) yield [name, handle(name)]; } };
    const set = (name, value) => Object.defineProperty(globalThis, name, { value, configurable: true, writable: true });
    set('navigator', { storage: { getDirectory: async () => folder } });
    set('localStorage', { getItem: (k) => kept.get(k) ?? null, setItem: (k, v) => kept.set(k, String(v)), removeItem: (k) => kept.delete(k) });
    set('document', { addEventListener() {} });
    set('history', { replaceState() {} });
    set('location', { hash: '', pathname: '/', search: '' });
    set('setInterval', () => 0);  // the test looks when it wants to
    globalThis.fetch = async (url, options = {}) => {
      if (!this.online) throw new TypeError('offline');
      if (options.method) this.sent.push({ method: options.method, url: String(url), size: options.body?.length ?? 0, keepalive: options.keepalive ?? false });
      const answer = await real(url, { ...options, headers: { ...options.headers, ...(this.cookie && { Cookie: this.cookie }) } });
      if (options.method && this.deaf) throw new TypeError('the answer was lost');
      const cookie = answer.headers.get('set-cookie');
      if (cookie) this.cookie = cookie.split(';')[0];
      return answer;
    };
    return this;
  }
  // The page is opened.
  async open() {
    this.use();
    this.sync = serverSaves('player', { url: this.url, tell: (s) => { this.report = { ...s }; },
      choose: async (two) => {
        const list = (side) => side.map((c) => `${c.name} ${c.level ?? c.items}`).join(' ');
        this.asked.push(two.set ? `set: ${list(two.here)} / ${list(two.there)}` : `${two.name} ${two.here.level} ${two.there.level}`);
        return this.answer === 'there';
      } });
    await this.sync.begin();
    return this;
  }
  async look() { this.use(); await this.sync.look(); }
}
const quiet = (t) => { const warn = console.warn; console.warn = () => {}; t.after(() => { console.warn = warn; globalThis.fetch = real; }); };

test('a character file knows whether it is all there', () => {
  assert.ok(whole(hero('Anna', 3, 400)));
  assert.equal(characterName(hero('Anna')), 'Anna');
  assert.ok(!whole(hero('Anna').subarray(0, 340 - 10)));
  const bent = hero('Anna'); bent[200] = 1;
  assert.ok(!whole(bent));
  assert.equal(characterName(hero('../x')), null);
  assert.ok(!whole(Buffer.alloc(0)));
});

test('what a browser saves is on the server, and another with the link has it', async (t) => {
  quiet(t);
  const s = await server(t);
  const a = new Browser(s.url);
  a.put('Anna.d2s', hero('Anna', 5));
  a.put('Anna.key', 'keys');
  a.put('Anna.map', 'automap');
  await a.open();
  assert.ok(a.report.ok);
  assert.deepEqual(s.store.kept(), { players: 1, characters: 1 });
  a.put('Anna.d2s', hero('Anna', 6, 100));
  a.put('Bob.d2s', hero('Bob', 1));
  await a.look();
  assert.equal(s.store.kept().characters, 2);

  // A stranger has none of it.
  const c = await new Browser(s.url).open();
  assert.equal(c.files.size, 0);

  const b = new Browser(s.url).use();
  globalThis.location.hash = `#characters=${a.report.code}`;
  assert.equal(await takeLink(s.url, () => true), null);
  await b.open();
  assert.equal(b.level('Anna'), 6);
  assert.equal(b.level('Bob'), 1);
  assert.equal(b.files.get('Anna.key').bytes.toString(), 'keys');
  assert.ok(!b.files.has('Anna.map'));

  // Played on in the second: the first has it at its next visit, without a question.
  b.put('Anna.d2s', hero('Anna', 9));
  await b.look();
  await a.open();
  assert.equal(a.level('Anna'), 9);
  assert.deepEqual(a.asked, []);

  // The first forgets what it shared, as a browser that is killed can: its own is still known for an older one.
  b.put('Anna.d2s', hero('Anna', 10));
  await b.look();
  a.kept.clear();
  await a.open();
  assert.equal(a.level('Anna'), 10);
  assert.deepEqual(a.asked, []);

  a.use();
  globalThis.location.hash = '#characters=AAAAAAAAAAAAAAAAAAAAAA';
  assert.match(await takeLink(s.url, () => true), /does not work/);
  globalThis.location.hash = `#characters=${a.report.code}`;
  assert.equal(await takeLink(s.url, () => false), null);
});

test('a character played on both sides is asked about, and neither goes without a word', async (t) => {
  quiet(t);
  for (const answer of ['there', 'here']) {
    const s = await server(t, { who: () => 'anna' });
    const a = new Browser(s.url); const b = new Browser(s.url);
    a.put('Anna.d2s', hero('Anna', 5));
    await a.open();
    await b.open();
    assert.equal(b.level('Anna'), 5);
    // Both have the page open and play.
    a.put('Anna.d2s', hero('Anna', 7)); await a.look();
    b.put('Anna.d2s', hero('Anna', 6)); await b.look();
    assert.ok(!b.report.ok, 'the page says that the server has another');
    b.put('Anna.d2s', hero('Anna', 8)); await b.look();
    assert.equal(b.level('Anna'), 8);
    b.answer = answer;
    await b.open();
    assert.deepEqual(b.asked, ['Anna 8 7']);
    assert.equal(b.level('Anna'), answer === 'there' ? 7 : 8);
    assert.ok(b.report.ok);
    await a.open();
    assert.equal(a.level('Anna'), answer === 'there' ? 7 : 8);
    assert.deepEqual(a.asked, []);
  }
});

test('deleting: a character deleted in the game goes everywhere, a cleared browser deletes nothing', async (t) => {
  quiet(t);
  const s = await server(t, { who: () => 'anna' });
  const a = new Browser(s.url); const b = new Browser(s.url);
  a.put('Anna.d2s', hero('Anna', 5)); a.put('Bob.d2s', hero('Bob', 2));
  await a.open(); await b.open(); await a.look(); await b.look();
  a.files.delete('Bob.d2s');
  await a.look();
  assert.equal(s.store.kept().characters, 2, 'not at the first look: the game may be writing');
  await a.look();
  assert.equal(s.store.kept().characters, 1);
  await b.open();
  assert.ok(!b.files.has('Bob.d2s'));
  assert.equal(b.level('Anna'), 5);
  // Made again under the same name.
  a.put('Bob.d2s', hero('Bob', 1)); await a.look(); await b.open();
  assert.equal(b.level('Bob'), 1);

  a.files.clear();
  await a.open();
  assert.equal(a.level('Anna'), 5);
  a.files.clear(); a.kept.clear();
  await a.open();
  assert.equal(a.level('Anna'), 5);

  // The server loses its folder: the browser's go there again.
  rmSync(s.dir, { recursive: true });
  await a.open();
  assert.equal(s.store.kept().characters, 2);
});

test('a server that is away costs nothing, and what is half written waits', async (t) => {
  quiet(t);
  const s = await server(t, { who: () => 'anna' });
  const a = new Browser(s.url);
  a.put('Anna.d2s', hero('Anna', 5));
  a.online = false;
  await a.open();
  assert.ok(!a.report.ok);
  assert.equal(a.level('Anna'), 5);
  a.put('Anna.d2s', hero('Anna', 6));
  await a.look();
  a.online = true;
  await a.look();
  assert.ok(a.report.ok);
  a.put('Anna.d2s', hero('Anna', 7, 500).subarray(0, 600));
  await a.look();
  const b = await new Browser(s.url).open();
  assert.equal(b.level('Anna'), 6);
  // Cut short for good: the server's whole one is taken.
  await a.open();
  assert.equal(a.level('Anna'), 6);
});

test('another player in the same browser does not lose or overwrite', async (t) => {
  quiet(t);
  let name = 'anna';
  const s = await server(t, { who: () => name });
  const a = new Browser(s.url);
  a.put('Hero.d2s', hero('Hero', 5));
  await a.open();
  name = 'bob';
  const b = new Browser(s.url);
  b.put('Hero.d2s', hero('Hero', 30));
  await b.open();
  await a.open();
  assert.deepEqual(a.asked, ['Hero 5 30']);
});

test('the server takes characters only, whole, over the version known, and within bounds', async (t) => {
  const s = await server(t, { room: 3000 });
  const first = await real(s.url);
  const Cookie = first.headers.get('set-cookie').split(';')[0];
  assert.match(first.headers.get('set-cookie'), /HttpOnly; SameSite=Strict/);
  const put = (name, body, headers = {}) => real(`${s.url}/${name}`, { method: 'PUT', body, headers: { Cookie, ...headers } }).then((r) => r.status);
  assert.equal(await put('Anna.d2s', hero('Anna')), 200);
  assert.equal(await put('anna.d2s', hero('Anna', 2)), 412);
  assert.equal(await put('Bob.d2s', hero('Anna')), 400, 'another name');
  assert.equal(await put('Bob.d2s', 'hello'), 400);
  assert.equal(await put('Bob.d2s', Buffer.alloc(20000)), 413);
  for (const name of ['who.json', 'Anna.d2s.gone', '..%2f..%2fkey', '.key', 'Anna.exe', 'a%00.d2s']) assert.equal(await put(name, 'x'), 404, name);
  assert.equal(await put('Bob.d2s', hero('Bob'), { Cookie: '' }), 404, 'nobody');
  assert.equal(await put('Bob.d2s', hero('Bob'), { Origin: 'https://elsewhere.example' }), 403);
  assert.equal((await real(s.url, { headers: { 'Sec-Fetch-Site': 'cross-site' } })).headers.get('set-cookie'), null);
  assert.equal(await put('Bob.d2s', hero('Bob', 1, 3000)), 507, 'full');
  assert.equal((await real(`${s.url}/Anna.d2s`)).status, 404, 'somebody else’s');
  assert.equal(readdirSync(s.dir).length, 1);
  // New players from one address.
  const codes = await Promise.all([...Array(20)].map(async () => (await real(s.url)).headers.get('set-cookie').split(';')[0]));
  const answers = [];
  for (const cookie of codes) answers.push(await put('Cy.key', 'k', { Cookie: cookie }));
  assert.equal(answers.filter((a) => a === 200).length, 19);
  assert.equal(answers.at(-1), 429);
});

test('all of them as a tar file', async (t) => {
  let name = 'anna';
  const s = await server(t, { who: () => name });
  for (name of ['anna', 'bob']) assert.equal((await real(`${s.url}/Hero.d2s`, { method: 'PUT', body: hero('Hero', name.length) })).status, 200);
  const to = mkdtempSync(join(tmpdir(), 'd2tar-'));
  t.after(() => rmSync(to, { recursive: true, force: true }));
  writeFileSync(join(to, 'all.tar'), Buffer.concat([...s.store.tar()]));
  execFileSync('tar', ['-C', to, '-xf', join(to, 'all.tar')]);
  const levels = readdirSync(to).filter((d) => !d.includes('.')).map((d) => [JSON.parse(readFileSync(join(to, d, 'who.json'))).name, readFileSync(join(to, d, 'Hero.d2s'))[43]]);
  assert.deepEqual(levels.sort(), [['anna', 4], ['bob', 3]]);
});

// ---- the stash pages: <name>.d2x and the shared stash move with the characters ----

const SHARED = '_LOD_SharedStashSave.sss';
const HARDCORE = '_LOD_HC_SharedStashSave.sss';
const pages = (label) => stash('Anna.d2x', label);
const shared = (label) => stash(SHARED, label);
const ID = createHash('sha256').update('name:anna').digest('hex').slice(0, 32);
// What the server has of the player: name -> bytes, deleted and helper files left out.
const onServer = (s) => Object.fromEntries(readdirSync(join(s.dir, ID)).filter((f) => SAVED.test(f)).map((f) => [f, readFileSync(join(s.dir, ID, f))]));
const has = (b, name, bytes) => assert.deepEqual(b.files.get(name)?.bytes, bytes, name);
const level = (bytes) => bytes?.[43];

// Two browsers of one player that have met: Anna with pages of her own, Bob, a shared stash.
async function two(t) {
  quiet(t);
  const s = await server(t, { who: () => 'anna' });
  const a = new Browser(s.url); const b = new Browser(s.url);
  a.put('Anna.d2s', hero('Anna', 5)); a.put('Anna.d2x', pages('a0')); a.put('Bob.d2s', hero('Bob', 2)); a.put(SHARED, shared('s0'));
  await a.open(); await b.open(); await a.look(); await b.look();
  return { s, a, b };
}

test('a stash file is taken only whole, by its own name', () => {
  for (const name of ['Anna.d2x', SHARED, HARDCORE]) {
    const good = stash(name, 'x', 3, 40);
    assert.ok(SAVED.test(name) && wholeStash(name, good), name);
    assert.ok(!wholeStash(name, good.subarray(0, good.length - 1)), 'cut');
    assert.ok(!wholeStash(name, good.subarray(0, 30)), 'cut short');
    const bent = Buffer.from(good); bent[20] ^= 1;
    assert.ok(!wholeStash(name, bent), 'damaged');
    assert.ok(!wholeStash(name, good.subarray(0, good.length - 24)), 'without the trailer');
    assert.ok(!wholeStash(name, Buffer.alloc(0)));
  }
  assert.ok(!wholeStash(SHARED, pages('x')), 'a character’s pages under the shared name');
  assert.ok(!wholeStash('Anna.d2x', shared('x')));
  for (const name of ['Anna.d2x.new', `${SHARED}.new`, '../Anna.d2x', 'a/b.d2x', 'Other.sss', '_LOD_SharedStashSave.d2x', '_LOD_XX_SharedStashSave.sss', `x${SHARED}`, 'Anna.d2x.staged', '.d2x']) {
    assert.ok(!SAVED.test(name), name);
  }
});

test('the server takes stash files whole and within bounds, a character’s pages only with the character', async (t) => {
  const s = await server(t, { who: () => 'anna' });
  const put = (name, body, headers = {}) => real(`${s.url}/${name}`, { method: 'PUT', body, headers }).then((r) => r.status);
  assert.equal(await put('Anna.d2x', pages('a')), 400, 'no such character');
  assert.equal(await put('Anna.d2s', hero('Anna')), 200);
  assert.equal(await put('Anna.d2x', pages('a').subarray(0, 20)), 400);
  assert.equal(await put('Anna.d2x', shared('a')), 400);
  assert.equal(await put(SHARED, stash(SHARED, 'big', 100, 0x4000)), 200, 'far larger than a character');
  assert.equal(await put(HARDCORE, stash(HARDCORE, 'x', 130, 0x4000)), 413, 'more than 2 MB');
  assert.equal(await put('Anna.d2x', pages('a')), 200);
  assert.equal(await put('Anna.d2x.new', pages('a')), 404);
  const hashOf = (bytes) => createHash('sha256').update(bytes).digest('hex');
  const remove = (name, bytes) => real(`${s.url}/${name}`, { method: 'DELETE', headers: { 'If-Match': `"${hashOf(bytes)}"` } }).then((r) => r.status);
  assert.equal(await remove(SHARED, stash(SHARED, 'big', 100, 0x4000)), 400, 'the shared stash stays');
  assert.equal(await remove('Anna.d2s', hero('Anna')), 200);
  assert.deepEqual(Object.keys(onServer(s)), [SHARED], 'the pages went with the character');
  assert.equal(await put('Anna.d2s', hero('Anna', 1)), 200);
  assert.ok(!('Anna.d2x' in onServer(s)), 'a new one of the name has none');
});

test('several files are taken all or none, and a stop in the middle is finished', async (t) => {
  const s = await server(t, { who: () => 'anna', room: 100000 });
  const hashOf = (bytes) => createHash('sha256').update(bytes).digest('hex');
  const file = (name, bytes, was) => ({ name, over: was ? hashOf(was) : '', data: bytes && bytes.toString('base64') });
  const set = (...files) => real(s.url, { method: 'PUT', body: JSON.stringify({ files }) }).then((r) => r.status);
  assert.equal(await set(file('Anna.d2s', hero('Anna')), file('Anna.d2x', pages('a')), file(SHARED, shared('s'))), 200);
  const before = onServer(s);
  assert.equal(await set(file('Anna.d2s', hero('Anna', 2), hero('Anna')), file(SHARED, shared('t'), shared('not that'))), 412);
  assert.equal(await set(file('Anna.d2s', hero('Anna', 2), hero('Anna')), file(SHARED, shared('t').subarray(1), shared('s'))), 400);
  assert.equal(await set(file('Anna.d2s', hero('Anna', 2), hero('Anna')), file('../x.d2s', hero('Anna'))), 400);
  assert.equal(await set(file(SHARED, shared('t'), shared('s')), file(SHARED, shared('u'), shared('s'))), 400, 'twice');
  assert.equal(await set(file('Anna.d2s', hero('Anna', 2), hero('Anna')), file('Zed.d2x', pages('z'))), 400, 'pages of nobody');
  assert.equal(await set(file('Anna.d2s', hero('Anna', 2), hero('Anna')), file(HARDCORE, stash(HARDCORE, 'x', 7, 0x4000))), 507);
  assert.equal(await real(s.url, { method: 'PUT', body: 'nonsense' }).then((r) => r.status), 400);
  assert.equal(await real(s.url, { method: 'PUT', body: '{"files":[]}' }).then((r) => r.status), 400);
  assert.deepEqual(onServer(s), before, 'nothing changed');
  // An answer that was lost: the same again is taken.
  assert.equal(await set(file('Anna.d2s', hero('Anna'), undefined)), 200);

  // Stopped after the list was written down, with one file of it in place already.
  const folder = join(s.dir, ID);
  writeFileSync(join(folder, 'Anna.d2s'), hero('Anna', 3));
  writeFileSync(join(folder, `${SHARED}.next`), shared('t'));
  writeFileSync(join(folder, '.commit'), JSON.stringify({ put: ['Anna.d2s', SHARED], del: ['Anna.d2x'] }));
  const listed = await (await real(s.url)).json();
  assert.deepEqual(onServer(s), { 'Anna.d2s': hero('Anna', 3), [SHARED]: shared('t') });
  assert.equal(listed.files.find((f) => f.name === 'Anna.d2x').gone, hashOf(pages('a')));
  // Stopped before: what was staged is dropped.
  writeFileSync(join(folder, `${SHARED}.next`), shared('u'));
  await real(s.url);
  assert.ok(!existsSync(join(folder, `${SHARED}.next`)));
  has({ files: new Map([[SHARED, { bytes: onServer(s)[SHARED] }]]) }, SHARED, shared('t'));
});

test('stash files reach the server and another browser; what was saved together is sent in one request', async (t) => {
  const { s, a, b } = await two(t);
  assert.ok(a.report.ok && b.report.ok);
  has(b, 'Anna.d2x', pages('a0'));
  has(b, SHARED, shared('s0'));
  a.sent.length = 0;
  a.put('Anna.d2s', hero('Anna', 6)); a.put('Anna.d2x', pages('a1')); a.put(SHARED, shared('s1'));
  await a.look();
  assert.deepEqual(a.sent.map((r) => [r.method, r.url]), [['PUT', s.url]]);
  await b.open();
  assert.equal(b.level('Anna'), 6);
  has(b, 'Anna.d2x', pages('a1'));
  has(b, SHARED, shared('s1'));
  assert.deepEqual(b.asked, []);
  assert.deepEqual([...b.files.keys()].filter((n) => /staged|json/.test(n)), []);
});

test('while the game is writing, nothing of the set is sent', async (t) => {
  const { s, a } = await two(t);
  const nothing = async () => { a.sent.length = 0; await a.look(); assert.deepEqual(a.sent, []); };
  a.put('Anna.d2s', hero('Anna', 6));
  a.put(`${SHARED}.new`, shared('s1').subarray(0, 10));
  await nothing();
  a.files.delete(`${SHARED}.new`);
  a.put(SHARED, shared('s1').subarray(0, 10));
  await nothing();
  // Written between the look at the folder and the sending.
  a.put(SHARED, shared('s1'));
  a.sent.length = 0;
  setTimeout(() => a.put('Anna.d2x', pages('a1')), 100);
  await a.look();
  assert.deepEqual(a.sent, []);
  await a.look();
  assert.equal(level(onServer(s)['Anna.d2s']), 6);
  assert.deepEqual(onServer(s)['Anna.d2x'], pages('a1'));
  assert.deepEqual(onServer(s)[SHARED], shared('s1'));
});

test('a large stash is not sent as a request that outlives the page', async (t) => {
  const { s, a } = await two(t);
  a.put(SHARED, stash(SHARED, 'big', 8, 0x4000));
  await a.look();
  assert.equal(a.sent.at(-1).keepalive, false);
  assert.equal(onServer(s)[SHARED].length, stash(SHARED, 'big', 8, 0x4000).length);
  a.put('Bob.d2s', hero('Bob', 3));
  await a.look();
  assert.equal(a.sent.at(-1).keepalive, true);
});

// Both play with the page open: a moves something into the shared stash with Anna.
async function diverged(t, played) {
  const { s, a, b } = await two(t);
  a.put('Anna.d2s', hero('Anna', 7)); a.put(SHARED, shared('of a'));
  await a.look();
  await played(b);
  return { s, a, b };
}

test('played on both sides with a shared stash: one side goes on as a whole, and nothing is thrown away', async (t) => {
  for (const answer of ['there', 'here']) {
    const { s, a, b } = await diverged(t, async (b_) => {
      b_.put('Anna.d2s', hero('Anna', 8)); b_.put('Anna.d2x', pages('of b')); b_.put(SHARED, shared('of b'));
      await b_.look();
    });
    assert.ok(!b.report.ok);
    assert.deepEqual(onServer(s)[SHARED], shared('of a'), 'nothing of b’s was taken');
    assert.equal(level(onServer(s)['Anna.d2s']), 7);
    b.put('Bob.d2s', hero('Bob', 3));
    b.sent.length = 0;
    await b.look();
    assert.deepEqual(b.sent, [], 'and nothing more of it is sent while the page is open');

    b.answer = answer;
    await b.open();
    assert.deepEqual(b.asked, ['set: Anna 8 Bob 3 shared stash 0 / Anna 7 Bob 2 shared stash 0']);
    assert.ok(b.report.ok);
    const won = answer === 'there'
      ? { anna: 7, bob: 2, pages: pages('a0'), shared: shared('of a') }
      : { anna: 8, bob: 3, pages: pages('of b'), shared: shared('of b') };
    assert.equal(b.level('Anna'), won.anna);
    assert.equal(b.level('Bob'), won.bob);
    has(b, 'Anna.d2x', won.pages);
    has(b, SHARED, won.shared);
    assert.equal(level(onServer(s)['Anna.d2s']), won.anna);
    assert.equal(level(onServer(s)['Bob.d2s']), won.bob);
    assert.deepEqual(onServer(s)['Anna.d2x'], won.pages);
    assert.deepEqual(onServer(s)[SHARED], won.shared);
    has(b, `${SHARED}.replaced`, shared(answer === 'there' ? 'of b' : 'of a'));
    await a.open();
    assert.equal(a.level('Anna'), won.anna);
    has(a, SHARED, won.shared);
    assert.deepEqual(a.asked, []);
  }
});

test('the items of a stash the game wrote are counted, two pages with one each', () => {
  const file = Buffer.from('U1NTADAxAgAAAFNUAQAAAABKTQEASk0QAKIAZQDqSjc3BgJTVAEAAAAASk0BAEpNEACiAGUAypo2NwYCEgAAABIAAAACAAAAZiQYY09EMlA=', 'base64');
  assert.equal(itemsIn(SHARED, file), 2);
  assert.equal(itemsIn(SHARED, file.subarray(1)), false);
});

test('both used the shared stash with different characters: one question, all from one side', async (t) => {
  for (const answer of ['there', 'here']) {
    const { s, b } = await diverged(t, async (b_) => {
      b_.put('Bob.d2s', hero('Bob', 3)); b_.put(SHARED, shared('of b'));
      await b_.look();
    });
    b.answer = answer;
    await b.open();
    assert.deepEqual(b.asked, ['set: Anna 5 Bob 3 shared stash 0 / Anna 7 Bob 2 shared stash 0']);
    // Anna was changed there only and Bob here only, but both went through the shared stash.
    const there = answer === 'there';
    assert.equal(b.level('Anna'), there ? 7 : 5);
    assert.equal(b.level('Bob'), there ? 2 : 3);
    has(b, SHARED, shared(there ? 'of a' : 'of b'));
    assert.deepEqual(onServer(s)[SHARED], shared(there ? 'of a' : 'of b'));
  }
});

test('one side left the shared stash alone: the two are merged without a question', async (t) => {
  const { s, a, b } = await diverged(t, async (b_) => {
    b_.put('Bob.d2s', hero('Bob', 3));
    await b_.look();
  });
  await b.open();
  assert.deepEqual(b.asked, []);
  assert.equal(b.level('Anna'), 7);
  assert.equal(level(onServer(s)['Bob.d2s']), 3);
  has(b, SHARED, shared('of a'));
  await a.open();
  assert.equal(a.level('Bob'), 3);
});

test('one character played on both sides without the shared stash: asked about that one', async (t) => {
  const { s, a, b } = await two(t);
  a.put('Anna.d2s', hero('Anna', 9)); a.put('Anna.d2x', pages('of a')); await a.look();
  b.put('Anna.d2s', hero('Anna', 8)); await b.look();
  await b.open();
  assert.deepEqual(b.asked, ['Anna 8 9']);
  has(b, 'Anna.d2x', pages('of a'));
  has(b, SHARED, shared('s0'));
  assert.deepEqual(onServer(s)['Anna.d2x'], pages('of a'));
});

test('a deleted character takes its pages along, the shared stash stays', async (t) => {
  const { s, a, b } = await two(t);
  a.files.delete('Anna.d2s'); a.files.delete('Anna.d2x');
  await a.look();
  assert.ok('Anna.d2x' in onServer(s), 'not at the first look');
  await a.look();
  assert.deepEqual(Object.keys(onServer(s)).sort(), ['Bob.d2s', SHARED].sort());
  await b.open();
  assert.ok(!b.files.has('Anna.d2s') && !b.files.has('Anna.d2x'));
  has(b, SHARED, shared('s0'));
  assert.deepEqual(b.asked, []);
  a.put('Anna.d2s', hero('Anna', 1)); await a.look(); await b.open();
  assert.equal(b.level('Anna'), 1);
  assert.ok(!b.files.has('Anna.d2x'));
  // The shared stash is not deleted by a browser that lost it.
  a.files.delete(SHARED);
  await a.look(); await a.look();
  assert.deepEqual(onServer(s)[SHARED], shared('s0'));
  await a.open();
  has(a, SHARED, shared('s0'));
});

test('a new character of an old name never finds the old one’s pages', async (t) => {
  const { s, a, b } = await two(t);
  // Deleted and made again between two looks: the game removed the pages (D2Launch/Launcher.cpp).
  a.put('Anna.d2s', hero('Anna', 1)); a.files.delete('Anna.d2x');
  await a.look(); await a.look();
  assert.ok(!('Anna.d2x' in onServer(s)));
  await b.open();
  assert.equal(b.level('Anna'), 1);
  assert.ok(!b.files.has('Anna.d2x'));
  // Pages that were left without a character are removed.
  b.put('Zed.d2x', pages('left over'));
  await b.open();
  assert.ok(!b.files.has('Zed.d2x'));
  assert.ok(!('Zed.d2x' in onServer(s)));
});

test('a tab closed while the server’s files were being written: finished at the next visit', async (t) => {
  const { b, a } = await two(t);
  a.put('Anna.d2s', hero('Anna', 7)); a.put('Anna.d2x', pages('a1')); a.put(SHARED, shared('s1'));
  await a.look();
  b.dies = 'Anna.d2x';
  await b.open();
  assert.ok(!b.report.ok);
  b.dies = null;
  b.online = false;
  await b.open();
  assert.equal(b.level('Anna'), 7);
  has(b, 'Anna.d2x', pages('a1'));
  has(b, SHARED, shared('s1'));
  assert.deepEqual([...b.files.keys()].filter((n) => /staged|json/.test(n)), []);
});

test('a tab closed while the game was writing a save with its stash: finished at the next visit, and not sent before', async (t) => {
  const { s, a } = await two(t);
  const before = onServer(s);
  // As the game leaves them (D2Game/Player/StashPages.cpp): the pages are in place, the character is not.
  a.put('Anna.d2x.staged', pages('a1')); a.put(`${SHARED}.staged`, shared('s1')); a.put('Anna.d2s.staged', hero('Anna', 8));
  a.put('d2changes.json', `{"writes":["Anna.d2x","${SHARED}","Anna.d2s"],"removes":[]}`);
  a.put('Anna.d2x', pages('a1'));
  a.sent.length = 0;
  await a.look();
  assert.deepEqual(a.sent, []);
  assert.deepEqual(onServer(s), before);
  await a.open();
  assert.equal(a.level('Anna'), 8);
  has(a, 'Anna.d2x', pages('a1'));
  has(a, SHARED, shared('s1'));
  assert.deepEqual([...a.files.keys()].filter((n) => /staged|json/.test(n)), []);
  assert.equal(level(onServer(s)['Anna.d2s']), 8);
});

test('an answer lost on the way: the next visit finds both sides as they are', async (t) => {
  const { s, a, b } = await two(t);
  a.deaf = true;
  a.put('Anna.d2s', hero('Anna', 6)); a.put(SHARED, shared('s1'));
  await a.look();
  a.deaf = false;
  assert.equal(level(onServer(s)['Anna.d2s']), 6);
  await a.open();
  assert.deepEqual(a.asked, []);
  await b.open();
  assert.equal(b.level('Anna'), 6);
  has(b, SHARED, shared('s1'));
});

test('a damaged stash file in the browser: the server’s set is taken, and nothing damaged is sent', async (t) => {
  const { s, b } = await two(t);
  b.put('Anna.d2s', hero('Anna', 9));
  b.put(SHARED, shared('s0').subarray(0, 12));
  b.sent.length = 0;
  await b.open();
  assert.deepEqual(b.sent, []);
  assert.deepEqual(b.asked, []);
  assert.equal(b.level('Anna'), 5);
  has(b, SHARED, shared('s0'));
  // One the server has no copy of is left alone.
  b.put('Bob.d2x', pages('b').subarray(0, 12));
  await b.open();
  has(b, 'Bob.d2x', pages('b').subarray(0, 12));
  assert.ok(!('Bob.d2x' in onServer(s)));
});

test('the server’s files put back to before the stash, or lost altogether', async (t) => {
  const { s, a } = await two(t);
  a.put('Anna.d2s', hero('Anna', 6)); await a.look();
  const folder = join(s.dir, ID);
  writeFileSync(join(folder, 'Anna.d2s'), hero('Anna', 5));
  rmSync(join(folder, SHARED));
  await a.open();
  assert.equal(a.level('Anna'), 5);
  assert.ok(!a.files.has(SHARED), 'the stash of a later time would double what Anna has again');
  has(a, `${SHARED}.replaced`, shared('s0'));

  const lost = await two(t);
  rmSync(lost.s.dir, { recursive: true });
  await lost.a.open();
  assert.deepEqual(Object.keys(onServer(lost.s)).sort(), ['Anna.d2s', 'Anna.d2x', 'Bob.d2s', SHARED].sort());
});

test('export and import: whole files, pages with their character, nothing on a wrong one', async (t) => {
  quiet(t);
  const b = new Browser('').use();
  const file = (name, bytes) => ({ name, arrayBuffer: async () => Uint8Array.from(bytes).buffer });
  const questions = [];
  const take = (chosen, answer = true) => importFiles('player', chosen, (q) => { questions.push(q); return answer; });

  for (const [chosen, why] of [
    [[file('Anna.d2x', pages('a'))], /no character Anna/],
    [[file('x.d2s', hero('Anna')), file('Anna.d2x', pages('a').subarray(0, 30))], /damaged/],
    [[file('Anna (1).d2x', pages('a'))], /not named/],
    [[file('other.sss', shared('s'))], /not named/],
    [[file(SHARED, pages('a'))], /damaged/],
    [[file('x.d2s', Buffer.from('hello'))], /not a Diablo II/],
  ]) await assert.rejects(take(chosen), why);
  assert.equal(b.files.size, 0);

  await take([file('copy.d2s', hero('Anna', 4)), file('Anna.d2x', pages('a')), file(SHARED, shared('s'))]);
  assert.equal(b.level('Anna'), 4);
  has(b, 'Anna.d2x', pages('a'));
  has(b, SHARED, shared('s'));
  assert.deepEqual(questions, []);

  assert.equal(await take([file('Anna.d2s', hero('Anna', 8))], false), null);
  assert.match(questions.at(-1), /stash pages are removed/);
  assert.equal(b.level('Anna'), 4);
  await take([file('Anna.d2s', hero('Anna', 8))]);
  assert.ok(!b.files.has('Anna.d2x'), 'another file’s pages do not stay');
  has(b, SHARED, shared('s'));
  assert.equal(await take([file(SHARED, shared('t'))], false), null);
  has(b, SHARED, shared('s'));
  await take([file('Anna.d2x', pages('b'))]);
  has(b, 'Anna.d2x', pages('b'));

  b.put(`${SHARED}.replaced`, shared('old'));
  b.put('Anna.map', 'automap');
  const rows = await exportable('player');
  assert.deepEqual(rows.map((r) => [r.label, ...r.buttons.map((x) => x.save)]),
    [['Anna', 'Anna.d2s', 'Anna.d2x'], ['Shared stash', SHARED], [`Replaced: ${SHARED}`, SHARED]]);
});

test('single player’s extras: the player’s choice, else the host’s, and a test’s when it asks', () => {
  assert.equal(wanted(null, undefined), false);
  assert.equal(wanted(null, false), false);
  assert.equal(wanted(null, true), true);
  assert.equal(wanted('0', true), false);
  assert.equal(wanted('1', false), true);
  assert.equal(wanted('0', false, true), true);
});
