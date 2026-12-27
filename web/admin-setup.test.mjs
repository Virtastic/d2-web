// A server that starts without its game files, the files added in the browser, and how far the setup
// has come (admin-files.mjs, host.mjs), against host.mjs on loopback with small stand-in archives that
// the real checks read (archives.mjs):
//   node --test web/admin-setup.test.mjs
import assert from 'node:assert/strict';
import { spawn, spawnSync } from 'node:child_process';
import { existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { createServer as tcpServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';
import { invite, makeAdmin } from './access.mjs';
import { ARCHIVES, SERVER_ARCHIVES, checkArchive } from './archives.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const temp = (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'd2setup-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  return dir;
};
const sleep = (ms) => new Promise((ok) => { setTimeout(ok, ms); });
const free = async () => {
  const s = tcpServer();
  const port = await new Promise((ok) => { s.listen(0, '127.0.0.1', () => ok(s.address().port)); });
  await new Promise((ok) => s.close(ok));
  return port;
};

// An MPQ as the check reads one: stored files, the two tables encrypted.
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
function mpq(files, padding = 0) {
  const HASHES = 64;
  const names = Object.keys(files);
  const parts = names.map((n) => Buffer.from(files[n]));
  const blocks = Buffer.alloc(names.length * 16);
  const hashes = Buffer.alloc(HASHES * 16, 0xff);
  let at = 32 + padding;
  names.forEach((name, i) => {
    [at, parts[i].length, parts[i].length, 0x80000000].forEach((v, j) => blocks.writeUInt32LE(v >>> 0, i * 16 + j * 4));
    at += parts[i].length;
    let slot = hash(name, 0) % HASHES;
    while (hashes.readUInt32LE(slot * 16 + 12) !== 0xffffffff) slot = (slot + 1) % HASHES;
    [hash(name, 1), hash(name, 2), 0, i].forEach((v, j) => hashes.writeUInt32LE(v >>> 0, slot * 16 + j * 4));
  });
  const head = Buffer.alloc(32);
  head.writeUInt32LE(0x1a51504d, 0);
  head.writeUInt32LE(32, 4);
  head.writeUInt32LE(at + hashes.length + blocks.length, 8);
  head.writeUInt16LE(3, 14);
  [at, at + hashes.length, HASHES, names.length].forEach((v, i) => head.writeUInt32LE(v, 16 + i * 4));
  const noise = Buffer.alloc(padding);
  for (let i = 0; i < padding; i++) noise[i] = (i * 31 + (i >> 8)) & 0xff;
  return Buffer.concat([head, noise, ...parts, encrypt(hashes, hash('(hash table)', 3)), encrypt(blocks, hash('(block table)', 3))]);
}

const SINCE_114 = 'data\\local\\MacUI\\DEU\\d2resources.rsrc';
const archive = (name, padding = 1000) => mpq({ [ARCHIVES.find((a) => a.name === name).holds]: `of ${name}`,
  ...name === 'patch_d2.mpq' && { [SINCE_114]: 'x' } }, padding);
const CLASSIC = mpq({ 'data\\IAmExpansion': 'x', [SINCE_114]: 'x', 'data\\global\\chars\\AI\\LG\\AILGlitTNhth.dcc': Buffer.from([0, 0, 1]) });
const OLD = mpq({ 'data\\IAmExpansion': 'x' });
const ALL = ARCHIVES.map((a) => a.name);

// The title page's art is read out of real archives; and who asks can be made one whose password
// was entered too long ago.
const HOOKS = `import { registerHooks } from 'node:module';
  registerHooks({ load: (url, context, next) => {
    if (url.endsWith('/web/door-art.mjs')) return { format: 'module', shortCircuit: true, source: "export const doorArt = async () => new Map([['meta.json', Buffer.from('{}')]]);" };
    const got = next(url, context);
    if (!url.endsWith('/web/access.mjs') || !process.env.D2_TEST_STALE) return got;
    const source = String(got.source);
    if (!source.includes('return { ...found, address')) throw new Error('the hook no longer fits access.mjs');
    return { ...got, source: source.replace('return { ...found, address', 'return { ...found, fresh: false, address') };
  } });`;

async function host(t, { env = {}, access, mpqs, files = [], wrap = [], dies = false } = {}) {
  const dir = temp(t);
  const folder = access ?? join(dir, 'access');
  const data = mpqs ?? join(dir, 'mpq');
  const build = join(dir, 'build');
  mkdirSync(data, { recursive: true });
  mkdirSync(build);
  for (const name of files) writeFileSync(join(data, name), archive(name.toLowerCase()));
  writeFileSync(join(build, 'opend2.js'), '// js\n');
  writeFileSync(join(build, 'opend2.wasm'), 'wasm');
  const port = await free();
  const command = [...wrap, process.execPath, '--import', `data:text/javascript,${encodeURIComponent(HOOKS)}`, join(here, 'host.mjs')];
  const child = spawn(command[0], command.slice(1), { env: { PATH: process.env.PATH, D2_DATA: data, D2_BUILD: build, D2_PORT: String(port), D2_ACCESS_DIR: folder, D2_UPLOADS: 'on', ...env } });
  let said = '';
  child.stdout.on('data', (d) => { said += d; });
  child.stderr.on('data', (d) => { said += d; });
  const exited = new Promise((ok) => { child.once('exit', ok); });
  t.after(() => child.kill());
  if (dies) return { code: await exited, said: () => said };
  while (!/access: /.test(said)) {
    if (child.exitCode !== null) throw new Error(said);
    await sleep(20);
  }

  const get = (path, { method = 'GET', headers = {}, body } = {}) => new Promise((done, fail) => {
    const req = request({ host: '127.0.0.1', port, path, method, headers, agent: false }, (res) => {
      let text = '';
      res.on('data', (c) => { text += c; });
      res.on('end', () => done({ status: res.statusCode, headers: res.headers, text }));
    });
    req.on('error', fail);
    req.end(body);
  });
  // By the link, or signed in with a name and password.
  const enter = async (who) => {
    const answer = who ? await get('/admin/login', { method: 'POST', body: JSON.stringify(who) })
      : await get('/admin/enter', { method: 'POST', body: makeAdmin(folder) });
    let cookie = answer.headers['set-cookie'][0].split(';')[0];
    const post = async (what, body) => {
      const got = await get(`/admin/${what}`, { method: 'POST', body: JSON.stringify(body), headers: { Cookie: cookie } });
      cookie = got.headers['set-cookie']?.[0].split(';')[0] ?? cookie;  // a password makes a new session
      return [got.status, JSON.parse(got.text || '{}')];
    };
    const state = async () => JSON.parse((await get('/admin/state', { headers: { Cookie: cookie } })).text);
    const file = async (name) => (await state()).files.find((f) => f.name === name);
    const start = (name, content, stamp = '1') => post('file-start', { name, size: content.length, stamp });
    const put = async (name, at, id, piece, headers = {}) => {
      const got = await get(`/admin/file/${name}?at=${at}&id=${id}`, { method: 'PUT', body: piece, headers: { Cookie: cookie, 'Content-Length': piece.length, ...headers } });
      return [got.status, JSON.parse(got.text || '{}')];
    };
    // Sends part of a piece and loses the connection.
    const cut = (name, at, id, piece, after) => new Promise((done) => {
      const req = request({ host: '127.0.0.1', port, path: `/admin/file/${name}?at=${at}&id=${id}`, method: 'PUT', agent: false,
        headers: { Cookie: cookie, 'Content-Length': piece.length } });
      req.on('error', () => {});
      req.on('close', done);
      req.write(piece.subarray(0, after), () => setTimeout(() => req.destroy(), 100));
    });
    // A piece that stays open until it is told to end.
    const stall = (name, id, content) => {
      const req = request({ host: '127.0.0.1', port, path: `/admin/file/${name}?at=0&id=${id}`, method: 'PUT', agent: false,
        headers: { Cookie: cookie, 'Content-Length': content.length } });
      const answered = new Promise((done) => {
        req.on('response', (res) => { res.resume(); res.on('end', () => done(res.statusCode)); });
        req.on('error', () => done(0));
      });
      req.write(content.subarray(0, 100));
      return { req, answered, end: () => req.end(content.subarray(100)) };
    };
    // The whole of it, as the page does it.
    const send = async (name, content, piece = 700) => {
      let [code, said_] = await start(name, content);
      if (code !== 200 || said_.done) return [code, said_];
      const { id } = said_;
      let { at } = said_;
      do {
        [code, said_] = await put(name, at, id, content.subarray(at, at + piece));
        at = said_.at;
      } while (code === 200 && !said_.done);
      return [code, said_];
    };
    return { cookie: () => cookie, post, state, file, start, put, cut, stall, send };
  };
  const config = async () => JSON.parse(/d2-config" content="([^"]*)"/.exec((await get('/')).text)[1].replaceAll('&quot;', '"'));
  return { get, enter, config, data, folder, child, port, said: () => said, stop: () => { child.kill(); return exited; } };
}

test('a folder the host named is not served without its files', async (t) => {
  const s = await host(t, { env: { D2_UPLOADS: '' }, files: ['d2data.mpq'], dies: true });
  assert.equal(s.code, 1);
  assert.match(s.said(), /d2char\.mpq is missing/);
});

test('without the files: players wait, the admin page works, and the last file starts the game', async (t) => {
  const s = await host(t);
  for (const path of ['/', '/index.html', '/saves', '/mpq/x/d2data.mpq']) {
    const got = await s.get(path);
    assert.equal(got.status, 503, path);
    assert.match(got.text, /being set up/);
  }
  assert.equal((await s.get('/healthz')).text, 'ok\n');
  assert.equal((await s.get('/invite.css')).status, 200);
  assert.equal((await s.get('/admin')).status, 200);
  const admin = await s.enter();
  let state = await admin.state();
  assert.deepEqual([state.ready, state.upload, state.setup.done, state.assets], [false, true, false, 'hosted']);
  assert.deepEqual(state.files.filter((f) => f.need).map((f) => f.name), ALL.filter((n) => n !== 'd2video.mpq'));
  assert.ok(state.free > 0);

  for (const name of ALL.filter((n) => n !== 'd2video.mpq')) {
    assert.equal((await s.get('/')).status, 503, name);
    assert.deepEqual(await admin.send(name.toUpperCase(), archive(name)).then(([c]) => c), 200, name);
    assert.ok(readFileSync(join(s.data, name)).equals(archive(name)), 'stored under its own name');
  }
  assert.equal((await s.get('/')).status, 200, 'no restart');
  assert.equal((await admin.state()).ready, true);
  const { data } = await s.config();
  assert.equal((await s.get(`/${data}/d2char.mpq`)).status, 200);
  assert.deepEqual(readdirSync(s.data).filter((f) => !f.endsWith('.mpq')), []);
  // The one that may be missing comes later.
  assert.equal((await admin.send('d2video.mpq', archive('d2video.mpq')))[0], 200);
  assert.ok((await s.config()).archives.includes('d2video.mpq'));
  assert.match(s.said(), /added the game file d2video\.mpq/);
});

test('where players bring their own, three files are asked for', async (t) => {
  const s = await host(t);
  const admin = await s.enter();
  assert.equal((await admin.post('settings', { D2_ASSETS: 'own' }))[0], 200);
  assert.deepEqual((await admin.state()).files.filter((f) => f.need).map((f) => f.name), SERVER_ARCHIVES);
  for (const name of SERVER_ARCHIVES) assert.equal((await admin.send(name, archive(name)))[0], 200);
  const config = await s.config();
  assert.deepEqual(config.archives, ['patch_d2.mpq']);
  // Hosting needs the rest, and says which.
  const [code, said] = await admin.post('settings', { D2_ASSETS: 'hosted' });
  assert.equal(code, 409);
  assert.equal(said.list.length, 7);
});

test('an upload cut anywhere goes on where it stopped, also after a restart', async (t) => {
  let s = await host(t);
  let admin = await s.enter();
  const content = archive('d2data.mpq', 300000);
  let [, said] = await admin.start('d2data.mpq', content);
  assert.equal(said.at, 0);
  let at = 0;
  for (const after of [1, 500, 65536, 100000]) {
    await admin.cut('d2data.mpq', at, said.id, content.subarray(at), after);
    await sleep(100);
    [, said] = await admin.start('d2data.mpq', content);
    assert.equal(said.at, at + after);
    at = said.at;
    assert.deepEqual((await admin.file('d2data.mpq')).half, { size: content.length, at });
  }
  assert.ok(!existsSync(join(s.data, 'd2data.mpq')));
  await s.stop();
  s = await host(t, { access: s.folder, mpqs: s.data });
  admin = await s.enter();
  [, said] = await admin.start('d2data.mpq', content);
  assert.equal(said.at, at);
  // A piece for another place is told where to go.
  assert.deepEqual(await admin.put('d2data.mpq', 0, said.id, content.subarray(0, 10)), [409, { at }]);
  assert.deepEqual(await admin.put('d2data.mpq', at, said.id, content.subarray(at)), [200, { done: true }]);
  assert.ok(readFileSync(join(s.data, 'd2data.mpq')).equals(content));
  // The answer that got lost: asked again, the file is in.
  assert.deepEqual(await admin.start('d2data.mpq', content), [200, { done: true }]);

  // Another file under the same name starts over.
  [, said] = await admin.start('d2exp.mpq', content);
  await admin.put('d2exp.mpq', 0, said.id, content.subarray(0, 1000));
  [, said] = await admin.start('d2exp.mpq', content, '2');
  assert.equal(said.at, 0);
});

test('a wrong file is refused with what is wrong, and does not take a good one’s place', async (t) => {
  const s = await host(t, { files: ['patch_d2.mpq', 'd2sfx.mpq'] });
  const admin = await s.enter();
  const good = archive('patch_d2.mpq');
  for (const [name, content, sentence] of [
    ['patch_d2.mpq', Buffer.alloc(5000, 1), /patch_d2\.mpq is not an MPQ archive/],
    ['patch_d2.mpq', good.subarray(0, good.length - 40), /patch_d2\.mpq is cut short/],
    ['patch_d2.mpq', archive('d2char.mpq'), /patch_d2\.mpq is not the expansion's patch/],
    ['patch_d2.mpq', CLASSIC, /classic \(non-expansion\)/],
    ['patch_d2.mpq', OLD, /looks older than 1\.14d/],
    ['d2sfx.mpq', archive('d2char.mpq'), /d2sfx\.mpq is not the right archive.*It looks like d2char\.mpq/],
  ]) {
    const [code, said] = await admin.send(name, content);
    assert.equal(code, 422, sentence);
    assert.match(said.error, sentence);
    assert.ok(readFileSync(join(s.data, name)).equals(archive(name)), 'the good one stays');
    assert.deepEqual(readdirSync(s.data).sort(), ['d2sfx.mpq', 'patch_d2.mpq']);
  }
  assert.deepEqual(checkArchive(join(s.data, 'd2sfx.mpq'), 'd2sfx.mpq'), {});
});

test('nobody but an owner adds files', async (t) => {
  const content = archive('d2data.mpq');
  const s = await host(t, { env: { D2_ACCESS: 'invited' } });
  const player = await s.get('/invite', { method: 'POST', body: invite(s.folder, 'anna') });
  assert.equal(player.status, 503, 'being set up');
  const body = JSON.stringify({ name: 'd2data.mpq', size: content.length });
  for (const Cookie of ['', 'd2invite-x=anna.a.9999999999.x', 'd2admin-x=a.9999999999.x']) {
    assert.equal((await s.get('/admin/file-start', { method: 'POST', body, headers: { Cookie } })).status, 401);
    assert.equal((await s.get('/admin/file/d2data.mpq?at=0', { method: 'PUT', body: content, headers: { Cookie } })).status, 401);
    assert.equal((await s.get('/admin/setup-done', { method: 'POST', body: '{}', headers: { Cookie } })).status, 401);
  }
  const admin = await s.enter();
  assert.equal((await s.get('/admin/file/d2data.mpq?at=0', { method: 'PUT', body: content, headers: { Cookie: admin.cookie(), Origin: 'http://elsewhere' } })).status, 403);
  assert.deepEqual(readdirSync(s.data), []);

  const other = await host(t);
  const owner = await other.enter();
  assert.equal((await owner.post('password', { name: 'admin', password: 'the owner of this' }))[0], 200);
  const [, added] = await owner.post('people-add', { name: 'bert', role: 'helper' });
  const helper = await other.enter({ name: 'bert', password: added.password });
  assert.equal((await helper.state()).me.role, 'helper');
  assert.equal((await helper.start('d2data.mpq', content))[0], 403);
  assert.equal((await helper.put('d2data.mpq', 0, 'x', content))[0], 403);
  assert.equal((await helper.post('setup-done', {}))[0], 403);
  assert.equal((await helper.post('settings', { D2_ASSETS: 'own' }))[0], 403);
  const state = await helper.state();
  assert.deepEqual([state.files, state.setup], [undefined, undefined]);
  assert.deepEqual(readdirSync(other.data), []);
});

test('replacing a good file wants the password, and cuts only what was replaced', async (t) => {
  const s = await host(t, { files: ALL });
  const admin = await s.enter();
  const before = (await s.config()).data;
  assert.equal((await admin.send('d2char.mpq', archive('d2char.mpq', 2000)))[0], 200);
  const after = (await s.config()).data;
  assert.notEqual(after, before);
  assert.equal((await s.get(`/${before}/d2char.mpq`)).status, 404, 'its old address reads none of the new bytes');
  assert.equal((await s.get(`/${before}/d2data.mpq`)).status, 200, 'what was not replaced goes on');
  assert.equal((await s.get(`/${after}/d2char.mpq`)).status, 200);

  const stale = await host(t, { env: { D2_TEST_STALE: '1' }, files: ['d2data.mpq'] });
  const old = await stale.enter();
  assert.deepEqual(await old.start('d2data.mpq', archive('d2data.mpq', 2000)), [403, { again: true }]);
  assert.equal((await old.start('d2exp.mpq', archive('d2exp.mpq')))[0], 200, 'adding one that is not there does not');
});

test('one upload of a file at a time, and several files beside each other', async (t) => {
  const s = await host(t);
  const admin = await s.enter();
  const content = archive('d2data.mpq', 5000);
  const [, first] = await admin.start('d2data.mpq', content);
  const open = admin.stall('d2data.mpq', first.id, content);
  await sleep(200);
  const [code, said] = await admin.start('d2data.mpq', content);
  assert.deepEqual([code, said.busy], [409, true]);
  assert.deepEqual(await admin.put('d2data.mpq', 0, first.id, content), [409, { busy: true }]);
  assert.equal((await admin.send('d2exp.mpq', archive('d2exp.mpq')))[0], 200);
  open.end();
  assert.equal(await open.answered, 200);
  assert.ok(readFileSync(join(s.data, 'd2data.mpq')).equals(content));
  // An upload that another has taken over is told so.
  const [, one] = await admin.start('d2sfx.mpq', archive('d2sfx.mpq'));
  const [, two] = await admin.start('d2sfx.mpq', archive('d2sfx.mpq'));
  const [taken, why] = await admin.put('d2sfx.mpq', 0, one.id, archive('d2sfx.mpq'));
  assert.deepEqual([taken, why.taken], [409, true]);
  assert.equal((await admin.put('d2sfx.mpq', 0, two.id, archive('d2sfx.mpq')))[0], 200);
});

test('names and sizes: nothing leaves the folder, and nothing but the game’s files gets in', async (t) => {
  const s = await host(t);
  const admin = await s.enter();
  for (const name of ['', 'd2data', '../d2data.mpq', '..\\d2data.mpq', 'd2data.mpq/../x', '/etc/passwd', 'd2data.mpq\0', 'd2data.mpq.part', 'settings.json', '__proto__', 'constructor']) {
    assert.equal((await admin.post('file-start', { name, size: 1000 }))[0], 400, JSON.stringify(name));
  }
  for (const size of [0, 31, 2 ** 31, 1.5, -1, '1000', null]) {
    assert.equal((await admin.post('file-start', { name: 'd2data.mpq', size }))[0], 400, JSON.stringify(size));
  }
  for (const path of ['..%2fx', '%2e%2e%2fx', 'd2data.mpq%2f..', 'x', 'd2data.mpq/x', '', 'toString']) {
    const got = await s.get(`/admin/file/${path}?at=0`, { method: 'PUT', body: 'x', headers: { Cookie: admin.cookie() } });
    assert.equal(got.status, 404, path);
  }
  const content = archive('d2data.mpq');
  const [, said] = await admin.start('d2data.mpq', content);
  assert.equal((await admin.put('d2data.mpq', 0, said.id, Buffer.concat([content, Buffer.alloc(1)])))[0], 400, 'longer than said');
  assert.equal((await admin.put('d2data.mpq', -1, said.id, content))[0], 409);
  const long = await s.get(`/admin/file/d2data.mpq?at=0&id=${said.id}`, { method: 'PUT', headers: { Cookie: admin.cookie(), 'Content-Length': 9 * 2 ** 20 } }).catch(() => ({ status: 413 }));
  assert.equal(long.status, 413);
  assert.deepEqual(readdirSync(s.data).sort(), ['d2data.mpq.part', 'd2data.mpq.part.json']);
});

// A small disk of its own, in namespaces this user may make.
const UNSHARE = ['unshare', '-rm', 'sh', '-c', 'mount -t tmpfs -o size=72m none "$D2_DATA" && exec "$@"', 'sh'];
const canMount = spawnSync(UNSHARE[0], [...UNSHARE.slice(1), 'true'], { env: { PATH: process.env.PATH, D2_DATA: tmpdir() } }).status === 0;

test('a full disk is said before the upload, and during it the file goes on later', { skip: !canMount && 'no namespaces here' }, async (t) => {
  const s = await host(t, { wrap: UNSHARE });
  const admin = await s.enter();
  const [code, said] = await admin.post('file-start', { name: 'd2data.mpq', size: 20 * 2 ** 20 });
  assert.equal(code, 507);
  assert.match(said.error, /not enough room/);

  const content = archive('d2data.mpq', 3 * 2 ** 20);
  const [, from] = await admin.start('d2data.mpq', content);
  // The disk as the server sees it, filled by somebody else.
  const inside = join('/proc', String(s.child.pid), 'root', s.data);
  assert.throws(() => writeFileSync(join(inside, 'filler'), Buffer.alloc(80 * 2 ** 20)), /ENOSPC/);
  const [full, why] = await admin.put('d2data.mpq', 0, from.id, content);
  assert.equal(full, 507);
  assert.match(why.error, /disk is full/);
  rmSync(join(inside, 'filler'));
  const [, now] = await admin.start('d2data.mpq', content);
  assert.deepEqual(await admin.put('d2data.mpq', now.at, now.id, content.subarray(now.at)), [200, { done: true }]);
});

test('the setup is the server’s to remember, and one that ran before has been set up', async (t) => {
  let s = await host(t, { files: ALL });
  let admin = await s.enter();
  assert.deepEqual((await admin.state()).setup, { done: false, answered: [] });
  assert.equal((await admin.post('setup-step', { step: 'access' }))[0], 200);
  assert.equal((await admin.post('setup-step', { step: '../x' }))[0], 400);
  await s.stop();
  s = await host(t, { access: s.folder, mpqs: s.data });
  admin = await s.enter();
  assert.deepEqual((await admin.state()).setup, { done: false, answered: ['access'] });
  assert.equal((await admin.post('setup-done', {}))[0], 200);
  assert.equal((await admin.state()).setup.done, true);

  // As 1.1.3 left its access folder: a key, and no word of a setup.
  rmSync(join(s.folder, 'setup.json'));
  await s.stop();
  s = await host(t, { access: s.folder, mpqs: s.data, env: { D2_UPLOADS: '' } });
  admin = await s.enter();
  const state = await admin.state();
  assert.deepEqual([state.setup.done, state.upload, state.files], [true, false, undefined]);
  assert.equal((await admin.start('d2data.mpq', archive('d2data.mpq')))[0], 400, 'a named folder is only read');
});
