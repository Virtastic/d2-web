// Single-player characters saved on the server: the server's side (saves-store.mjs) and the page's
// (saves-sync.mjs), the second in browsers made of a few maps.
//   node --test web/saves.test.mjs
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:http';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { characterName, whole } from './savefile.mjs';
import { savesPages } from './saves-store.mjs';
import { serverSaves, takeLink } from './saves-sync.mjs';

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
  constructor(url) { this.url = url; }
  put(name, bytes) { this.files.set(name, { bytes: Buffer.from(bytes), at: this.clock++ }); }
  level(name) { return this.files.get(`${name}.d2s`)?.bytes[43]; }
  use() {
    const { files, kept } = this;
    const handle = (name) => ({ kind: 'file',
      getFile: async () => { const f = files.get(name); if (!f) throw new DOMException('gone', 'NotFoundError'); return { lastModified: f.at, size: f.bytes.length, arrayBuffer: async () => Uint8Array.from(f.bytes).buffer }; },
      createWritable: async () => { let got; return { write: async (b) => { got = b; }, close: async () => this.put(name, got) }; } });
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
      const answer = await real(url, { ...options, headers: { ...options.headers, ...(this.cookie && { Cookie: this.cookie }) } });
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
      choose: async (two) => { this.asked.push(`${two.name} ${two.here.level} ${two.there.level}`); return this.answer === 'there'; } });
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
