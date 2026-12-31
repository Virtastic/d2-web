// What a browser fetches to start the game (host.mjs), against host.mjs on loopback with small
// stand-ins for the archives and the build:
//   node --test web/start.test.mjs
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { cpSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { createServer as tcpServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';
import { brotliCompressSync, brotliDecompressSync, constants } from 'node:zlib';

const here = dirname(fileURLToPath(import.meta.url));
const temp = (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'd2start-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  return dir;
};
const listen = (server) => new Promise((ok) => { server.listen(0, '127.0.0.1', () => ok(server.address().port)); });
const free = async () => { const s = tcpServer(); const port = await listen(s); await new Promise((ok) => s.close(ok)); return port; };

// The server's check of the game folder would want the real archives: in its place, this one.
const STAND_IN = `
  import { statSync } from 'node:fs';
  export const SERVER_ARCHIVES = ['d2data.mpq'];
  export function checkArchives(folder) {
    const path = folder + '/d2data.mpq';
    const { size, mtimeMs } = statSync(path);
    return { files: new Map([['d2data.mpq', { path, size, mtimeMs }]]), errors: [], warnings: [] };
  }`;
const HOOKS = `import { registerHooks } from 'node:module';
  registerHooks({ load: (url, context, next) => (url.endsWith('/web/archives.mjs')
    ? { format: 'module', shortCircuit: true, source: ${JSON.stringify(STAND_IN)} } : next(url, context)) });`;

const PROGRAM = { 'opend2.js': '// the loader\n'.repeat(200), 'opend2.wasm': 'the program '.repeat(2000) };
const best = (text) => brotliCompressSync(text, { params: { [constants.BROTLI_PARAM_QUALITY]: 11 } });

function folders(t, program = PROGRAM) {
  const dir = temp(t);
  const mpq = join(dir, 'mpq');
  const build = join(dir, 'build');
  mkdirSync(mpq);
  mkdirSync(build);
  writeFileSync(join(mpq, 'd2data.mpq'), 'MPQ\x1a, a stand-in');
  for (const [name, content] of Object.entries(program)) writeFileSync(join(build, name), content);
  return { dir, mpq, build };
}

// web: the folder of the server's and the page's files.
async function host(t, { mpq, build, dir }, web = here, env = {}) {
  const port = await free();
  const child = spawn(process.execPath, ['--import', `data:text/javascript,${encodeURIComponent(HOOKS)}`, join(web, 'host.mjs')],
    { env: { PATH: process.env.PATH, D2_DATA: mpq, D2_BUILD: build, D2_PORT: String(port), D2_ACCESS: 'open', D2_ACCESS_DIR: join(dir, 'access'), ...env } });
  let said = '';
  child.stdout.on('data', (d) => { said += d; });
  child.stderr.on('data', (d) => { said += d; });
  t.after(() => child.kill());
  await new Promise((ok, bad) => {
    const look = setInterval(() => { if (/access: /.test(said)) { clearInterval(look); ok(); } }, 20);
    child.once('exit', () => { clearInterval(look); bad(new Error(said)); });
  });
  const get = (path, headers = {}) => new Promise((done, fail) => {
    const req = request({ host: '127.0.0.1', port, path, headers, agent: false }, (res) => {
      const parts = [];
      res.on('data', (c) => parts.push(c));
      res.on('end', () => done({ status: res.statusCode, headers: res.headers, body: Buffer.concat(parts) }));
    });
    req.on('error', fail);
    req.end();
  });
  // The addresses the page names, as a browser resolves them.
  const page = async () => {
    const html = String((await get('/')).body);
    const at = new URL(/<base href="([^"]*)"/.exec(html)[1], 'http://host/');
    const config = JSON.parse(/d2-config" content="([^"]*)"/.exec(html)[1].replaceAll('&quot;', '"'));
    const loader = new URL(/<script src="([^"]*)"/.exec(html)[1], at).pathname;
    return { base: at.pathname, config, loader, wasm: loader.replace(/js$/, 'wasm'), html };
  };
  return { get, page, port };
}

// The page's files as a browser with an empty cache would have them, by address: what is named in
// them relatively is the group's own, so it is enough to take one file of each group.
async function visit(s, kept = new Set()) {
  const { base, loader, wasm, config } = await s.page();
  const wanted = [`${base}main.mjs`, `${base}present.mjs`, loader, wasm, `/${config.backgrounds}manifest.json`];
  let bytes = 0;
  for (const path of wanted) {
    if (kept.has(path)) continue;
    const answer = await s.get(path, { 'Accept-Encoding': 'br' });
    assert.equal(answer.status, 200, path);
    assert.match(answer.headers['cache-control'], /immutable/);
    bytes += answer.body.length;
    kept.add(path);
  }
  return { wanted, bytes, config };
}

test('an update is fetched by the group that changed, and nothing else again', async (t) => {
  const made = folders(t);
  const paintings = join(made.dir, 'paintings');
  mkdirSync(paintings);
  writeFileSync(join(paintings, 'manifest.json'), '{}');
  const web = join(made.dir, 'web');
  cpSync(here, web, { recursive: true });
  const before = await host(t, made, web, { D2_BACKGROUNDS: paintings });
  const kept = new Set();
  const first = await visit(before, kept);
  const programs = first.wanted.filter((p) => p.includes('/build/'));

  // One module changes: the program and the paintings keep their addresses.
  writeFileSync(join(web, 'present.mjs'), `${readFileSync(join(web, 'present.mjs'), 'utf8')}// changed\n`);
  const after = await host(t, made, web, { D2_BACKGROUNDS: paintings });
  const second = await visit(after, kept);
  assert.deepEqual(second.wanted.filter((p) => p.includes('/build/')), programs);
  assert.equal(second.config.backgrounds, first.config.backgrounds);
  assert.notEqual(second.wanted[0], first.wanted[0]);
  assert.ok(second.bytes < first.bytes, `${second.bytes} of ${first.bytes}`);
  // The page left open reads the program still.
  assert.equal((await after.get(programs[0])).status, 200);

  // The program changes: the modules keep their address.
  writeFileSync(join(made.build, 'opend2.wasm'), 'another program');
  const third = await visit(await host(t, made, web, { D2_BACKGROUNDS: paintings }), kept);
  assert.equal(third.wanted[0], second.wanted[0]);
  assert.ok(third.wanted.every((p, i) => !p.includes('/build/') || p !== second.wanted[i]));
});

test('the program compressed beside the build is sent as it is, and one left from another build is not', async (t) => {
  const made = folders(t);
  writeFileSync(join(made.build, 'opend2.wasm.br'), best(PROGRAM['opend2.wasm']));
  writeFileSync(join(made.build, 'opend2.js.br'), best('// an earlier loader\n'));
  const s = await host(t, made);
  const { wasm, loader } = await s.page();
  const sent = await s.get(wasm, { 'Accept-Encoding': 'br' });
  assert.equal(sent.headers['content-encoding'], 'br');
  assert.deepEqual(sent.body, best(PROGRAM['opend2.wasm']));
  const js = await s.get(loader, { 'Accept-Encoding': 'br' });
  assert.equal(String(brotliDecompressSync(js.body)), PROGRAM['opend2.js']);
});
