// The lists read ahead from and their addresses (warm.mjs): node --test web/warm.test.mjs
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { mkdirSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { invite } from './access.mjs';
import { ARCHIVES } from './archives.mjs';
import { listFor } from './warm.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const BLOCK = 32 * 1024;

test('a list made on other archives is made again by the names of the files read', () => {
  const list = { archives: [['same.mpq', 4 * BLOCK], ['other.mpq', 10 * BLOCK], ['gone.mpq', BLOCK]],
    camp: [[0, 1, 2, []], [1, 0, 1, [['a', 0, 100], ['b', BLOCK, BLOCK], ['missing', 0, 5]]], [2, 0, 1, []]],
    areas: { 2: [[1, 3, 1, [['a', 10, 10]]]] }, next: { 1: [2] } };
  const files = new Map([['same.mpq', { path: 'same', size: 4 * BLOCK }], ['other.mpq', { path: 'other', size: 8 * BLOCK }]]);
  // Here 'a' starts in block 5 and 'b', shorter than what was read of it, lies across blocks 2 and 3.
  const open = () => ({ layout: () => new Map([['a', [5 * BLOCK, 200]], ['b', [2 * BLOCK, BLOCK + 10]]]), close() {} });
  const made = listFor(list, files, open);
  assert.deepEqual(made.archives, [['same.mpq', 4 * BLOCK], ['other.mpq', 8 * BLOCK], ['gone.mpq', 0]]);
  assert.deepEqual(made.runs, [[0, 1, 2], [1, 5, 1], [1, 3, 1]]);
  assert.deepEqual(made.areas, { 2: [[1, 5, 1]] });
});

test('a file the archive lacks is read ahead where the game then finds it', () => {
  const list = { archives: [['d2data.mpq', 9 * BLOCK], ['d2exp.mpq', 9 * BLOCK], ['patch_d2.mpq', 9 * BLOCK]],
    camp: [[2, 0, 1, [['kept', 0, 10], ['repeated', 0, 10], ['old', 0, 10]]], [1, 7, 1, []]] };
  const files = new Map([['d2data.mpq', { path: 'data', size: 9 * BLOCK }], ['d2exp.mpq', { path: 'exp', size: 9 * BLOCK }],
    ['patch_d2.mpq', { path: 'patch', size: 2 * BLOCK }]]);
  const has = { data: [['repeated', [3 * BLOCK, 10]], ['old', [4 * BLOCK, 10]]],
    exp: [['kept', [6 * BLOCK, 10]], ['repeated', [5 * BLOCK, 10]]], patch: [['kept', [BLOCK, 10]]] };
  const made = listFor(list, files, (path) => ({ layout: () => new Map(has[path]), close() {} }));
  assert.deepEqual(made.runs, [[2, 1, 1], [1, 5, 1], [0, 4, 1], [1, 7, 1]]);
});

// An archive the server's check takes: the one file it asks for, stored, the two tables encrypted.
const CRYPT = new Uint32Array(0x500);
for (let i = 0, seed = 0x00100001; i < 0x100; i++) {
  for (let j = 0, at = i; j < 5; j++, at += 0x100) {
    seed = (seed * 125 + 3) % 0x2aaaab;
    const high = (seed & 0xffff) << 16;
    seed = (seed * 125 + 3) % 0x2aaaab;
    CRYPT[at] = (high | (seed & 0xffff)) >>> 0;
  }
}
function hash(name, type) {
  let a = 0x7fed7fed; let b = 0xeeeeeeee;
  for (const c of name.toUpperCase()) {
    const v = c.charCodeAt(0) & 0xff;
    a = (CRYPT[type * 0x100 + v] ^ (a + b)) >>> 0;
    b = (v + a + b + (b << 5) + 3) >>> 0;
  }
  return a;
}
function encrypt(data, key) {
  let seed = 0xeeeeeeee;
  for (let at = 0; at + 4 <= data.length; at += 4) {
    seed = (seed + CRYPT[0x400 + (key & 0xff)]) >>> 0;
    const v = data.readUInt32LE(at);
    data.writeUInt32LE((v ^ (key + seed)) >>> 0, at);
    key = ((((~key << 21) >>> 0) + 0x11111111) | (key >>> 11)) >>> 0;
    seed = (v + seed + (seed << 5) + 3) >>> 0;
  }
  return data;
}
function mpq(names) {
  const HASHES = 64;
  const blocks = Buffer.alloc(names.length * 16);
  const hashes = Buffer.alloc(HASHES * 16, 0xff);
  names.forEach((name, i) => {
    [32 + i, 1, 1, 0x80000000].forEach((v, j) => blocks.writeUInt32LE(v >>> 0, i * 16 + j * 4));
    let slot = hash(name, 0) % HASHES;
    while (hashes.readUInt32LE(slot * 16 + 12) !== 0xffffffff) slot = (slot + 1) % HASHES;
    [hash(name, 1), hash(name, 2), 0, i].forEach((v, j) => hashes.writeUInt32LE(v >>> 0, slot * 16 + j * 4));
  });
  const head = Buffer.alloc(32);
  const at = 32 + names.length;
  head.writeUInt32LE(0x1a51504d, 0);
  head.writeUInt32LE(32, 4);
  head.writeUInt32LE(at + hashes.length + blocks.length, 8);
  head.writeUInt16LE(3, 14);
  [at, at + hashes.length, HASHES, names.length].forEach((v, i) => head.writeUInt32LE(v, 16 + i * 4));
  return Buffer.concat([head, Buffer.alloc(names.length, 1), encrypt(hashes, hash('(hash table)', 3)), encrypt(blocks, hash('(block table)', 3))]);
}

async function host(t, env) {
  const dir = mkdtempSync(join(tmpdir(), 'd2warm-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  for (const name of ['mpq', 'build', 'access']) mkdirSync(join(dir, name));
  for (const a of ARCHIVES) {
    writeFileSync(join(dir, 'mpq', a.name), mpq([a.holds, ...a.name === 'patch_d2.mpq' ? ['data\\local\\MacUI\\DEU\\d2resources.rsrc'] : []]));
  }
  writeFileSync(join(dir, 'build', 'opend2.js'), '// js\n');
  writeFileSync(join(dir, 'build', 'opend2.wasm'), 'wasm');
  const port = await new Promise((ok) => { const s = createServer(); s.listen(0, '127.0.0.1', () => { const p = s.address().port; s.close(() => ok(p)); }); });
  // The title page's art is read out of real archives.
  const hooks = `import { registerHooks } from 'node:module';
    registerHooks({ load: (url, context, next) => url.endsWith('/web/door-art.mjs')
      ? { format: 'module', shortCircuit: true, source: "export const doorArt = async () => new Map([['meta.json', Buffer.from('{}')]]);" }
      : next(url, context) });`;
  const child = spawn(process.execPath, ['--import', `data:text/javascript,${encodeURIComponent(hooks)}`, join(here, 'host.mjs')],
    { env: { PATH: process.env.PATH, D2_DATA: join(dir, 'mpq'), D2_BUILD: join(dir, 'build'), D2_PORT: String(port), D2_ACCESS_DIR: join(dir, 'access'), ...env } });
  t.after(() => child.kill());
  let said = '';
  child.stdout.on('data', (d) => { said += d; });
  child.stderr.on('data', (d) => { said += d; });
  while (!/access: /.test(said)) {
    if (child.exitCode !== null) throw new Error(said);
    await new Promise((ok) => { setTimeout(ok, 20); });
  }
  const get = (path, { method = 'GET', headers = {}, body } = {}) => new Promise((done, fail) => {
    const req = request({ host: '127.0.0.1', port, path, method, headers, agent: false }, (res) => {
      const parts = [];
      res.on('data', (c) => parts.push(c));
      res.on('end', () => done({ status: res.statusCode, headers: res.headers, data: Buffer.concat(parts) }));
    });
    req.on('error', fail);
    req.end(body);
  });
  return { get, dir: join(dir, 'access') };
}
const dataAt = async (get, cookie) => {
  const page = await get('/', { headers: cookie ? { Cookie: cookie } : {} });
  return JSON.parse(/name="d2-config" content="([^"]*)"/.exec(String(page.data))[1].replaceAll('&quot;', '"').replaceAll('&amp;', '&')).data;
};

test('the list is given as the archives are, and nothing else is', async (t) => {
  const { get } = await host(t, { D2_ACCESS: 'open' });
  const data = await dataAt(get);
  const all = await get(`/${data}/warm.json`);
  assert.equal(all.status, 200);
  assert.equal(all.headers['cross-origin-resource-policy'], 'same-origin');
  assert.deepEqual(Object.keys(JSON.parse(all.data)), ['archives', 'runs', 'areas', 'next']);
  assert.equal((await get(`/${data}/warm.json`, { method: 'POST' })).status, 405);
  for (const path of [`/mpq/0123456789abcdef/warm.json`, `/${data}/warm.json.bak`, `/${data}/warm-files.json`, '/web/warm-files.json']) {
    assert.equal((await get(path)).status, 404, path);
  }
});

test('where players bring their own files, the lists are not there', async (t) => {
  const { get } = await host(t, { D2_ACCESS: 'open', D2_ASSETS: 'own' });
  const data = await dataAt(get);
  assert.equal((await get(`/${data}/warm.json`)).status, 404);
});

test('a server that asks for an invitation asks for it here too', async (t) => {
  const { get, dir } = await host(t, { D2_ACCESS: 'invited' });
  const answer = await get('/invite', { method: 'POST', body: invite(dir, 'friend') });
  const cookie = answer.headers['set-cookie'][0].split(';')[0];
  const data = await dataAt(get, cookie);
  assert.equal((await get(`/${data}/warm.json`)).status, 401);
  assert.equal((await get(`/${data}/warm.json`, { headers: { Cookie: cookie } })).status, 200);
});
