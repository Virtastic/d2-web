// The archive reader (Win32Posix/WebArchive.js) outside the browser: node --test web/webarchive.test.mjs
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import vm from 'node:vm';
import { keepWholeGame } from './keep.mjs';

const source = readFileSync(join(dirname(fileURLToPath(import.meta.url)), '../Source/Win32Posix/WebArchive.js'), 'utf8')
  .replace(/\{\{\{ cDefs\.\w+ \}\}\}/g, '9');
const BLOCK = 32 * 1024;
const content = Buffer.alloc(100 * BLOCK + 100);
for (let i = 0; i < content.length; i += 4) content.writeUInt32LE(i, i);

// The reader with one archive behind it. answer: what the server says for its list; traced: the
// size of that archive in the built-in one; storage: more of the browser's globals.
function reader({ url = 'http://host/mpq/x.mpq', answer, traced, storage = {} } = {}) {
  const channels = new Map();
  const ranges = [];
  let library = null;
  const HEAPU8 = new Uint8Array(32 * BLOCK);
  const backends = [];
  const context = vm.createContext({
    addToLibrary: (given) => { library = given; }, wasmFS$backends: backends, HEAPU8, navigator: {}, performance, setTimeout,
    TextDecoder, UTF8ToString: (s) => s, __wasmfs_fetch_get_file_url: (file) => file,
    d2aWarm: { archives: traced ? [['x.mpq', traced]] : [], runs: [] },
    BroadcastChannel: class { constructor(name) { channels.set(name, this); this.said = []; } postMessage(m) { this.said.push(m); } },
    fetch: async (what, options) => {
      if (what.endsWith('/warm.json')) return answer ? answer() : { ok: false };
      const [, from, to] = /bytes=(\d+)-(\d+)/.exec(options.headers.Range);
      ranges.push([Number(from), Number(to)]);
      const part = content.subarray(Number(from), Number(to) + 1);
      return { status: 206, headers: { get: () => `bytes ${from}-${to}/${content.length}` }, arrayBuffer: async () => Uint8Array.from(part).buffer };
    },
    ...storage,
  });
  vm.runInContext(source, context);
  library._wasmfs_create_fetch_backend_js(0);
  const backend = backends[0];
  backend.allocFile(url);
  // to: where in the memory, so that reads at once do not write over each other.
  const read = async (offset, length, to = 0) => {
    assert.equal(await backend.read(url, to, length, offset), length);
    assert.ok(content.subarray(offset, offset + length).equals(HEAPU8.subarray(to, to + length)), `${length} bytes at ${offset}`);
  };
  return { read, ranges, channel: (name) => channels.get(name) };
}

test('no more is held than the limit says, and what was dropped is read again', async () => {
  const { read, ranges, channel } = reader();
  channel('d2-trace').onmessage({ data: { trace: true, most: 40 * BLOCK } });
  for (let at = 0; at < 100; at++) await read(at * BLOCK, BLOCK);
  const said = channel('d2-trace').said.filter((m) => m.held !== undefined);
  assert.ok(said.length && said.every((m) => m.held <= 40 * BLOCK && m.peak <= 40 * BLOCK), 'held');
  assert.ok(said.at(-1).dropped > 0);
  const before = ranges.length;
  await read(BLOCK + 5, 100);
  assert.ok(ranges.length > before, 'asked for again');
});

test('a block a read waits for is never dropped', async () => {
  const { read, channel } = reader();
  channel('d2-trace').onmessage({ data: { most: 1 } });
  await Promise.all([read(0, 8 * BLOCK), read(3 * BLOCK + 7, 9 * BLOCK, 10 * BLOCK),
    read(99 * BLOCK, BLOCK + 100, 20 * BLOCK), read(5, 10, 24 * BLOCK)]);
});

const versioned = 'http://host/mpq/0123456789abcdef//x.mpq';
test('the server is asked for its list only where the built-in one was traced on other archives', async () => {
  for (const [size, asked] of [[content.length, 0], [content.length + 1, 1]]) {
    let lists = 0;
    const { read, ranges } = reader({ url: versioned, traced: size,
      answer: () => { lists++; return { ok: true, json: async () => ({ archives: [['x.mpq', content.length]], runs: [[0, 50, 2]] }) }; } });
    await read(0, 10);
    await new Promise((ok) => { setTimeout(ok, 50); });
    assert.equal(lists, asked);
    assert.equal(ranges.some(([from]) => from === 50 * BLOCK), asked === 1);
  }
});

test('a file of the player’s own is read again from the player’s computer, never the server', async () => {
  const local = { name: 'x.mpq', size: content.length, slice: (a, b) => ({ arrayBuffer: async () => Uint8Array.from(content.subarray(a, b)).buffer }) };
  const { read, ranges, channel } = reader({ url: 'page:1/x.mpq' });
  const first = read(0, 10);
  await new Promise((ok) => { setTimeout(ok, 10); });
  channel('d2-files-1').onmessage({ data: { files: { 'x.mpq': local } } });
  await first;
  channel('d2-trace').onmessage({ data: { most: 2 * BLOCK } });
  for (const at of [3, 7, 11, 3, 0]) await read(at * BLOCK + 9, BLOCK);
  assert.deepEqual(ranges, []);
});

// A browser's database that takes its time to write, and may turn out to be full.
function slowDatabase(full) {
  const stored = new Map();
  const answer = (result) => { const r = { result }; setTimeout(() => { r.onupgradeneeded?.(); r.onsuccess(); }); return r; };
  const db = {
    createObjectStore() {},
    transaction(_name, mode) {
      const t = {}; const puts = [];
      if (mode) setTimeout(() => { if (full) t.onabort(); else { for (const [k, v] of puts) stored.set(k, v); t.oncomplete(); } }, 150);
      t.objectStore = () => ({ getAllKeys: () => answer([...stored.keys()]), get: (k) => answer(stored.get(k)), put: (v, k) => puts.push([k, v]) });
      return t;
    },
  };
  return { stored, globals: { indexedDB: { databases: async () => [], open: () => answer(db) },
    navigator: { storage: { estimate: async () => ({ quota: 1e12, usage: 0 }) } } } };
}

test('all is said to be kept once it is in the browser’s database, and not before', async () => {
  for (const full of [false, true]) {
    const { stored, globals } = slowDatabase(full);
    const { read, channel } = reader({ url: versioned, storage: globals });
    await read(0, 10);
    const said = channel('d2-keep').said;
    channel('d2-keep').onmessage({ data: { keep: true } });
    while (!said.some((m) => m.finished || m.failed)) await new Promise((ok) => { setTimeout(ok, 5); });
    if (full) {
      assert.deepEqual({ ...said.at(-1) }, { failed: 'no room' });
    } else {
      assert.ok(said.at(-1).finished);
      assert.equal([...stored].reduce((n, [k, v]) => n + (k.endsWith('size') ? 0 : v.byteLength), 0), content.length);
    }
  }
});

test('the page hears how far keeping the whole game is', () => {
  const channel = { said: [], postMessage(m) { this.said.push(m); }, close() { this.closed = true; } };
  const heard = [];
  keepWholeGame((p) => heard.push(p), channel);
  assert.deepEqual(channel.said, [{ keep: true }]);
  channel.onmessage({ data: { done: 1, total: 2 } });
  channel.onmessage({ data: { done: 2, total: 2, finished: true } });
  assert.equal(heard.length, 2);
  assert.ok(channel.closed);
});
