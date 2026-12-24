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
import { settle, widthFor } from './shape.mjs';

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
async function page(url) {
  const source = readFileSync(join(here, 'main.mjs'), 'utf8')
    .replace(/^import .*$/gm, '')
    .replaceAll('import.meta.url', 'location.href');
  const fetched = [];
  let started;
  const module = new Promise((done) => { started = done; });
  // Any element, class list or style: every property is another of them, and calling one does nothing.
  const element = () => new Proxy(() => {}, { get: (_, name) => (name === Symbol.toPrimitive ? () => '' : name === 'then' ? undefined : element()), set: () => true, apply: () => undefined });
  const window = { addEventListener() {}, isSecureContext: true };
  const presenter = async () => ({ attach() {}, stats: {}, enhancer: { settings: {} } });
  const context = vm.createContext({
    URL, URLSearchParams, TextEncoder, Error, window, WebAssembly, SharedArrayBuffer, performance, crossOriginIsolated: true,
    console: { ...console, error: (error) => started({ failure: String(error?.message ?? error) }) },
    location: new URL(url), navigator: { gpu: {} }, localStorage: { getItem: () => null },
    document: { querySelector: () => null, getElementById: element, body: element(), documentElement: element() },
    innerWidth: 800, innerHeight: 600, devicePixelRatio: 1, addEventListener() {}, setInterval: () => 0, clearInterval() {},
    MutationObserver: class { observe() {} }, settle, widthFor,
    createRenderer: presenter, createPresenter: presenter, createAudio: () => ({ attach: async () => {} }), setUpSaves() {},
    setUpEnhancements: () => ({ close() {} }),
    createDiablo2: async (m) => { started(m); return { wasmMemory: { buffer: new SharedArrayBuffer(64) }, _WebHost_Shared: () => 0, _WebAudio_Shared: () => 0 }; },
    fetch: async (what) => { fetched.push(String(what)); return { text: async () => '' }; },
  });
  vm.runInContext(source, context);
  const m = await module;
  if (m.failure) return { fetched, failure: m.failure };
  const env = {};
  m.preRun[0]({ ENV: env, FS: { createPath() {}, createDataFile() {} } });
  return { fetched, args: m.arguments.join(' '), save: env.XDG_DATA_HOME };
}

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
