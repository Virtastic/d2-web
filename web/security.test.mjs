// What a stranger can reach of the page and its server: node --test web/security.test.mjs
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import vm from 'node:vm';
import { createLoot } from './loot.mjs';
import { wanted } from './saves.mjs';
import { HEIGHTS, heightFor, settle, widthFor } from './shape.mjs';

const here = dirname(fileURLToPath(import.meta.url));

async function serve(run) {
  const dir = mkdtempSync(join(tmpdir(), 'd2serve-'));
  for (const name of ['mpq', 'out', 'out-private']) mkdirSync(join(dir, name));
  writeFileSync(join(dir, 'out', 'mine.txt'), 'mine');
  writeFileSync(join(dir, 'out-private', 'key.txt'), 'not served');
  const port = 20000 + Math.floor(Math.random() * 20000);
  const child = spawn(process.execPath, [join(here, 'serve.mjs'), '--mpq', join(dir, 'mpq'), '--out', join(dir, 'out'), '--port', String(port)]);
  try {
    await new Promise((ready, fail) => { child.stdout.once('data', ready); child.once('exit', fail); });
    const get = (path, { method = 'GET', headers = {}, body } = {}) => new Promise((done, fail) => {
      const req = request({ host: '127.0.0.1', port, path, method, headers }, (res) => {
        let text = '';
        res.on('data', (chunk) => { text += chunk; });
        res.on('end', () => done({ status: res.statusCode, text }));
      });
      req.on('error', fail);
      req.end(body);
    });
    await run(get, dir, port);
  } finally {
    child.kill();
    rmSync(dir, { recursive: true, force: true });
  }
}

test('a path cannot leave its folder for one whose name starts the same', () => serve(async (get, dir) => {
  assert.equal((await get('/out/mine.txt')).text, 'mine');
  assert.equal((await get('/out/..%2fout-private%2fkey.txt')).status, 404);
  assert.equal((await get('/out/..%2fout-private%2fplanted.txt', { method: 'PUT', body: 'x' })).status, 404);
  assert.throws(() => readFileSync(join(dir, 'out-private', 'planted.txt')));
}));

test('a request under another host name is refused (DNS rebinding)', () => serve(async (get, dir, port) => {
  for (const host of [`localhost:${port}`, `127.0.0.1:${port}`]) {
    assert.equal((await get('/out/mine.txt', { headers: { Host: host } })).status, 200, host);
  }
  assert.equal((await get('/out/mine.txt', { headers: { Host: `rebound.example:${port}` } })).status, 403);
}));

// main.mjs run with a stand-in page; answers what it fetched and the command line it gave the game,
// or why it did not start one.
async function page(url, kept = {}, { d2test, config } = {}) {
  const source = readFileSync(join(here, 'main.mjs'), 'utf8')
    .replace(/^import .*$/gm, '')
    .replaceAll('import.meta.url', 'location.href');
  const fetched = [];
  const env = {};
  const files = new Map();
  const memory = new SharedArrayBuffer(64);
  let started;
  const module = new Promise((done) => { started = done; });
  // Any element, class list or style: every property is another of them, and calling one does nothing.
  const element = () => new Proxy(() => {}, { get: (_, name) => (name === Symbol.toPrimitive ? () => '' : name === 'then' ? undefined : element()), set: () => true, apply: () => undefined });
  const window = { addEventListener() {}, isSecureContext: true, d2test };
  const meta = config && { content: JSON.stringify(config) };
  const presenter = async () => ({ attach() {}, stats: {}, enhancer: { settings: {} } });
  const context = vm.createContext({
    // The program is not compiled here: the stand-in createDiablo2 takes none.
    URL, URLSearchParams, TextEncoder, Error, window, WebAssembly: { validate: WebAssembly.validate, compileStreaming: async () => ({}) }, SharedArrayBuffer, performance, crossOriginIsolated: true,
    console: { ...console, error: (error) => started({ failure: String(error?.message ?? error) }) },
    location: new URL(url), navigator: { gpu: {} }, localStorage: { getItem: (key) => kept[key] ?? null },
    document: { querySelector: () => meta ?? null, getElementById: element, body: element(), documentElement: element(), addEventListener() {} },
    innerWidth: 800, innerHeight: 600, devicePixelRatio: 1, addEventListener() {}, setInterval: () => 0, clearInterval() {},
    MutationObserver: class { observe() {} }, settle, widthFor, HEIGHTS, heightFor, wanted, finish: async () => {},
    createLoot, setUpLoot() {}, setUpPicture() {}, Atomics, Uint32Array,
    createRenderer: presenter, createPresenter: presenter, createAudio: () => ({ attach: async () => {} }), setUpSaves() {},
    setUpEnhancements: () => ({ close() {} }),
    // The program's part: preRun before it is made, as Emscripten does.
    createDiablo2: async (m) => {
      m.preRun[0]({ ENV: env, FS: { createPath() {}, createDataFile: (folder, name, bytes) => files.set(name, new TextDecoder().decode(bytes)) } });
      setImmediate(() => started(m));  // after main.mjs has had its turn with the made program
      return Object.assign(m, { wasmMemory: { buffer: memory }, _WebHost_Shared: () => 0, _WebAudio_Shared: () => 0, _WebGpu_Shared: () => 0,
        FS: { writeFile: (path, bytes) => files.set(path.slice(1), new TextDecoder().decode(bytes)), rename() {} } });
    },
    fetch: async (what) => {
      fetched.push(String(what));
      return { ok: true, text: async () => 'ItemDisplay[hp1]:', clone() { return this; }, body: { getReader: () => ({ read: async () => ({ done: true }) }) } };
    },
  });
  vm.runInContext(source, context);
  const m = await module;
  if (m.failure) return { fetched, failure: m.failure };
  return { fetched, args: m.arguments.join(' '), save: env.XDG_DATA_HOME, stash: env.D2_STASH, ladder: env.D2_LADDER_ITEMS, pandemonium: env.D2_PANDEMONIUM, charms: env.D2_IMMUNITY_CHARMS, terror: env.D2_TERROR_ZONES, terrorClock: env.D2_TERROR_CLOCK, gold: env.D2_AUTO_GOLD,
    filter: files.get('loot.txt'), word: new Uint32Array(memory)[8] };
}

test('the game gets the stash pages, the ladder’s items, the Pandemonium Event and the immunity charms only when the player, the host or a test wants them', async () => {
  const url = 'http://localhost:8080/web/';
  const hosted = 'https://play.example/web/';
  const extras = ({ stash, ladder, pandemonium, charms }) => ({ stash, ladder, pandemonium, charms });
  const none = { stash: undefined, ladder: undefined, pandemonium: undefined, charms: undefined };
  assert.deepEqual(extras(await page(url)), none);
  for (const name of Object.keys(none)) {
    const only = { ...none, [name]: '1' };
    assert.deepEqual(extras(await page(url, { [`d2${name}`]: '0' })), none);
    assert.deepEqual(extras(await page(url, { [`d2${name}`]: '1' })), only);
    assert.deepEqual(extras(await page(`${url}?${name}=1`)), only);
    assert.deepEqual(extras(await page(hosted, {}, { config: { [name]: true } })), only);
    assert.deepEqual(extras(await page(hosted, { [`d2${name}`]: '0' }, { config: { [name]: true } })), none);
    // A link to a hosted page does not set it.
    assert.deepEqual(extras(await page(`${hosted}?${name}=1`)), none);
  }
});

test('the terror zones are on unless the player or the host turned them off, and in a test run only when it asks', async () => {
  const url = 'http://localhost:8080/web/';
  const hosted = 'https://play.example/web/';
  const terror = async (...how) => (await page(...how)).terror;
  assert.equal(await terror(url), '1');
  assert.equal(await terror(url, { d2terror: '0' }), '0');
  assert.equal(await terror(`${url}?terror=0`), '0');
  assert.equal(await terror(hosted, {}, { config: {} }), '1');
  assert.equal(await terror(hosted, {}, { config: { terror: true } }), '1');
  assert.equal(await terror(hosted, {}, { config: { terror: false } }), '0');
  assert.equal(await terror(hosted, { d2terror: '1' }, { config: { terror: false } }), '1');
  assert.equal(await terror(hosted, { d2terror: '0' }, { config: { terror: true } }), '0');
  // A link to a hosted page sets neither them nor their clock.
  assert.equal(await terror(`${hosted}?terror=0`, {}, { config: { terror: true } }), '1');
  assert.equal((await page(`${hosted}?terrorclock=5`, {}, { config: {} })).terrorClock, undefined);
  assert.equal(await terror(`${url}?script=/out/s.txt`), '0');
  assert.equal(await terror(url, { d2terror: '1' }, { d2test: {} }), '0');
  assert.equal(await terror(`${url}?script=/out/s.txt&terror=1`), '1');
  const asked = await page(url, {}, { d2test: { terror: true, terrorClock: '1800' } });
  assert.deepEqual([asked.terror, asked.terrorClock], ['1', '1800']);
});

test('a test run gets gold pickup and a loot filter only when it asks, and a link to a hosted page sets neither', async () => {
  const url = 'http://localhost:8080/web/';
  const kept = { d2loot: JSON.stringify({ gold: true, filter: 'own', own: 'ItemDisplay[r01]: x' }) };
  const nothing = { gold: undefined, filter: undefined, word: 0 };
  const loot = ({ gold, filter, word }) => ({ gold, filter, word });
  // A script or a driver's window.d2test makes it a test run: the kept choice and the host's default stay out.
  assert.deepEqual(loot(await page(`${url}?script=/out/s.txt`, kept)), nothing);
  assert.deepEqual(loot(await page(url, kept, { d2test: {} })), nothing);
  assert.deepEqual(loot(await page('https://play.example/web/', kept, { d2test: {}, config: { autoGold: true } })), nothing);
  assert.deepEqual(loot(await page(`${url}?script=/out/s.txt&gold=1`)), { gold: '1', filter: '', word: 3 });
  assert.deepEqual(loot(await page(url, {}, { d2test: { gold: true, loot: 'ItemDisplay[r02]: y' } })), { gold: '1', filter: 'ItemDisplay[r02]: y', word: 3 });
  const asked = await page(`${url}?loot=/out/loot.filter`);
  assert.deepEqual(loot(asked), { gold: undefined, filter: 'ItemDisplay[hp1]:', word: 2 });
  assert.deepEqual(asked.fetched, ['http://localhost:8080/out/loot.filter']);
  assert.match((await page(`${url}?loot=https://elsewhere.example/f`)).failure, /own server/);
  // A player's: the kept choice, gold else the host's; the game may offer the pickup either way.
  assert.deepEqual(loot(await page(url, kept)), { gold: '1', filter: 'ItemDisplay[r01]: x', word: 3 });
  assert.deepEqual(loot(await page(url)), { gold: '1', filter: '', word: 2 });
  assert.equal((await page('https://play.example/web/', {}, { config: { autoGold: true } })).word, 3);
  // A link to a hosted page does not set them.
  const linked = await page('https://play.example/web/?gold=1&loot=data:,x');
  assert.deepEqual(loot(linked), { gold: '1', filter: '', word: 2 });
  assert.deepEqual(linked.fetched.filter((f) => f.startsWith('data:')), []);
});

test('a link to a hosted page cannot drive the game or set its command line', async () => {
  const hosted = await page('https://play.example/web/?script=data:,0%20quit&args=-seed%201');
  assert.deepEqual(hosted.fetched, []);
  assert.equal(hosted.args, '-w');
});

test('the test parameters still work on this machine, with a script of this page only', async () => {
  const local = await page('http://localhost:8114/web/?script=/out/script.txt&args=-seed%201&save=t1');
  assert.deepEqual(local.fetched, ['http://localhost:8114/out/script.txt']);
  assert.equal(local.args, '-w -seed 1');
  assert.equal(local.save, '/save/t1');
  const foreign = await page('http://localhost:8114/web/?script=https://elsewhere.example/s.txt');
  assert.deepEqual(foreign.fetched, []);
  assert.match(foreign.failure, /own server/);
});

test('a save name cannot leave the save folder', async () => {
  for (const name of ['..', '.', '%2e%2e', '../x', '']) {
    const { save } = await page(`https://play.example/web/?save=${name}`);
    assert.match(save, /^\/save\/[\w ][\w .-]*$/, name);
  }
});
