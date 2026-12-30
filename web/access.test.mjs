// The invitations of a hosted server (access.mjs), against host.mjs and bridge.mjs on loopback:
//   node --test web/access.test.mjs
import assert from 'node:assert/strict';
import { execFileSync, spawn } from 'node:child_process';
import { createHash, createHmac } from 'node:crypto';
import { mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { connect, createServer as tcpServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';
import { accessMode, gate, invite, invites, uninvite } from './access.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const temp = (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'd2access-'));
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

// host.mjs with stand-ins for the archives and the build, and a stand-in game server.
async function host(t, env = { D2_ACCESS: 'invited' }, access = undefined) {
  const dir = temp(t);
  const mpq = join(dir, 'mpq');
  const build = join(dir, 'build');
  mkdirSync(mpq);
  mkdirSync(build);
  writeFileSync(join(mpq, 'd2data.mpq'), 'MPQ\x1a, a stand-in');
  writeFileSync(join(build, 'opend2.js'), '// js\n');
  writeFileSync(join(build, 'opend2.wasm'), 'wasm');

  const game = tcpServer((s) => { s.on('error', () => {}); s.on('data', (d) => s.write(d)); });
  const gamePort = await listen(game);
  const port = await free();
  const accessFolder = access ?? join(dir, 'access');
  const child = spawn(process.execPath, ['--import', `data:text/javascript,${encodeURIComponent(HOOKS)}`, join(here, 'host.mjs')], { env: { PATH: process.env.PATH, D2_DATA: mpq,
    D2_BUILD: build, D2_PORT: String(port), D2_ACCESS_DIR: accessFolder, D2_GAME_SERVER: `127.0.0.1:${gamePort}`, ...env } });
  let said = '';
  child.stdout.on('data', (d) => { said += d; });
  child.stderr.on('data', (d) => { said += d; });
  t.after(() => { child.kill(); game.close(); });
  await new Promise((ok, bad) => {
    const look = setInterval(() => { if (/access: /.test(said)) { clearInterval(look); ok(); } }, 20);
    child.once('exit', () => { clearInterval(look); bad(new Error(said)); });
  });

  const get = (path, { method = 'GET', headers = {}, body } = {}) => new Promise((done, fail) => {
    const req = request({ host: '127.0.0.1', port, path, method, headers, agent: false }, (res) => {
      let text = '';
      res.on('data', (c) => { text += c; });
      res.on('end', () => done({ status: res.statusCode, headers: res.headers, text }));
    });
    req.on('error', fail);
    req.end(body);
  });
  const post = (code, headers) => get('/invite', { method: 'POST', body: code, headers });
  const enter = async (name) => {
    const code = invite(accessFolder, name);
    const answer = await post(code);
    assert.equal(answer.status, 204);
    return { code, cookie: answer.headers['set-cookie'][0].split(';')[0], set: answer.headers['set-cookie'][0] };
  };
  // A WebSocket upgrade: the first line of the answer, and the socket.
  const upgrade = async (cookie, named = '127.0.0.1') => {
    const c = connect(port, '127.0.0.1');
    t.after(() => c.destroy());
    c.on('error', () => {});
    c.write(`GET /net/4000 HTTP/1.1\r\nHost: ${named}\r\nConnection: Upgrade\r\nUpgrade: websocket\r\nSec-WebSocket-Version: 13\r\n`
      + `Sec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n${cookie ? `Cookie: ${cookie}\r\n` : ''}\r\n`);
    const reply = await new Promise((ok) => { c.once('data', (d) => ok(String(d))); c.once('close', () => ok('')); });
    return { c, reply };
  };
  const config = async (cookie) => {
    const page = await get('/', { headers: cookie ? { Cookie: cookie } : {} });
    return JSON.parse(/d2-config" content="([^"]*)"/.exec(page.text)[1].replaceAll('&quot;', '"'));
  };
  return { get, post, enter, upgrade, config, dir: accessFolder, port, said: () => said };
}

const isolated = (h) => {
  assert.equal(h['cross-origin-opener-policy'], 'same-origin');
  assert.equal(h['cross-origin-embedder-policy'], 'require-corp');
  assert.equal(h['cross-origin-resource-policy'], 'same-origin');
};

test('without a cookie there is the plain page, its style, and nothing else', async (t) => {
  const s = await host(t);
  const { cookie } = await s.enter('anna');
  const real = await s.config(cookie);
  const version = /<base href="v\/(\w+)\//.exec((await s.get('/', { headers: { Cookie: cookie } })).text)[1];
  for (const path of ['/', '/index.html']) {
    const page = await s.get(path);
    assert.equal(page.status, 401);
    assert.match(page.text, /An invitation is needed/);
    assert.doesNotMatch(page.text, /d2-config|anna/);
  }
  const app = [`/v/${version}/web/main.mjs`, `/v/${version}/build/opend2.wasm`, `/v/${version}/build/opend2.js`,
    `/v/${version}/web/style.css`, `/${real.data}/d2data.mpq`, '/mpq/x/d2data.mpq', '/favicon.ico', '/nothing', '/net/4000'];
  for (const path of app) {
    const open = await s.get(path, { headers: { Cookie: cookie } });
    if (!['/mpq/x/d2data.mpq', '/nothing', '/net/4000'].includes(path)) assert.ok(open.status < 300, `${path} with a cookie: ${open.status}`);
    const refused = await s.get(path);
    assert.equal(refused.status, 401, path);
    isolated(refused.headers);
  }
  // A range request, HEAD, and the doubled slash Emscripten asks with.
  const range = `/${real.data}//d2data.mpq`;
  assert.equal((await s.get(range, { headers: { Cookie: cookie, Range: 'bytes=0-3' } })).text, 'MPQ\x1a');
  assert.equal((await s.get(range, { headers: { Range: 'bytes=0-3' } })).status, 401);
  assert.equal((await s.get(range, { method: 'HEAD' })).status, 401);
  assert.equal((await s.get('/invite.css')).status, 200);
});

test('the link page: its headers, and no secret anywhere but the link', async (t) => {
  const s = await host(t);
  for (const path of ['/invite', '/']) {
    const page = await s.get(path);
    isolated(page.headers);
    assert.equal(page.headers['referrer-policy'], 'no-referrer');
    assert.equal(page.headers['cache-control'], 'no-store');
    assert.equal(page.headers['x-content-type-options'], 'nosniff');
    const script = /<script>([^]*)<\/script>/.exec(page.text)[1];
    const policy = page.headers['content-security-policy'];
    assert.ok(policy.includes(`script-src 'sha256-${createHash('sha256').update(script).digest('base64')}'`), policy);
    assert.match(policy, /default-src 'none'/);
    assert.match(policy, /frame-ancestors 'none'/);
  }
  const { code, set } = await s.enter('anna');
  assert.equal(Buffer.from(code, 'base64url').length, 16);
  assert.match(set, /; Path=\/; Max-Age=31536000; HttpOnly; SameSite=Strict$/);
  const kept = readFileSync(join(s.dir, 'invites', 'anna'), 'utf8');
  assert.ok(!kept.includes(code));
  assert.equal(JSON.parse(kept).hash, createHash('sha256').update(code).digest('hex'));
  assert.equal(statSync(join(s.dir, 'key')).mode & 0o077, 0);
  assert.equal(statSync(join(s.dir, 'invites', 'anna')).mode & 0o077, 0);
  assert.ok(!s.said().includes(code) && !s.said().includes(set.split('=')[1].split(';')[0]));
});

test('a forged, expired or uninvited cookie is refused', async (t) => {
  const s = await host(t);
  const { cookie } = await s.enter('anna');
  const ok = async (c) => (await s.get('/', { headers: { Cookie: c } })).status;
  assert.equal(await ok(cookie), 200);
  const [name, value] = cookie.split('=');
  const [who, id, expires, signed] = value.split('.');
  const key = Buffer.from(readFileSync(join(s.dir, 'key'), 'utf8'), 'hex');
  const sign = (text, k = key) => `${text}.${createHmac('sha256', k).update(text).digest('base64url')}`;
  for (const bad of [`${who}.${id}.${Number(expires) + 1}.${signed}`, `bob.${id}.${expires}.${signed}`, `${who}.${id}.${expires}.`,
    `${who}.${id}.${expires}.${signed.slice(1)}`, sign(`${who}.${id}.${expires}`, Buffer.alloc(32)), 'x', '']) {
    assert.equal(await ok(`${name}=${bad}`), 401, bad);
  }
  assert.equal(await ok(`${name}=${sign(`${who}.${id}.${Math.floor(Date.now() / 1000) - 1}`)}`), 401, 'expired');
  assert.equal(await ok(`d2invite-00000000=${value}`), 401);
  assert.equal(await ok(`${name}=junk; ${cookie}`), 200);
  assert.ok(uninvite(s.dir, 'anna'));
  assert.equal(await ok(cookie), 401, 'uninvited');
  // Invited again under the same name: the old cookie stays dead.
  invite(s.dir, 'anna');
  assert.equal(await ok(cookie), 401);
});

test('an upgrade needs the cookie, and uninviting closes what is open', async (t) => {
  const s = await host(t);
  const { cookie } = await s.enter('anna');
  const other = await s.enter('bob');
  assert.match((await s.upgrade()).reply, /^HTTP\/1\.1 401/);
  assert.match((await s.upgrade('d2invite-0=x')).reply, /^HTTP\/1\.1 401/);
  const anna = await s.upgrade(cookie);
  const bob = await s.upgrade(other.cookie);
  assert.match(anna.reply, /^HTTP\/1\.1 101/);
  const closed = new Promise((ok) => { anna.c.once('close', () => ok(Date.now())); });
  const from = Date.now();
  uninvite(s.dir, 'anna');
  const took = await Promise.race([closed, sleep(3000).then(() => Infinity)]) - from;
  assert.ok(took < 2000, `closed after ${took} ms`);
  assert.ok(!bob.c.destroyed);
  assert.match((await s.upgrade(cookie)).reply, /^HTTP\/1\.1 401/);
});

test('invitations and cookies survive a restart', async (t) => {
  const first = await host(t);
  const { cookie, code } = await first.enter('anna');
  const second = await host(t, undefined, first.dir);
  assert.equal((await second.get('/', { headers: { Cookie: cookie } })).status, 200);
  assert.equal((await second.post(code)).status, 204);
});

test('a wrong code tells nothing, and ten from one address wait, right or wrong', async (t) => {
  const s = await host(t);
  const code = invite(s.dir, 'anna');
  const answers = [];
  for (let i = 0; i < 10; i++) answers.push(await s.post(i % 2 ? 'anna' : 'A'.repeat(22)));
  assert.deepEqual([...new Set(answers.map((a) => `${a.status} ${a.text} ${a.headers['set-cookie']}`))], ['403  undefined']);
  assert.equal((await s.post('wrong')).status, 429);
  assert.equal((await s.post(code)).status, 429);
  // Without a trusted proxy a header changes nothing.
  assert.equal((await s.post(code, { 'X-Forwarded-For': '192.0.2.1' })).status, 429);
});

test('the address counted is the trusted proxy’s word only, and https is too', async (t) => {
  const s = await host(t, { D2_TRUSTED_PROXY: '127.0.0.1' });
  const code = invite(s.dir, 'anna');
  const from = (address, extra) => ({ 'X-Forwarded-For': `203.0.113.99, ${address}`, ...extra });
  for (let i = 0; i < 10; i++) assert.equal((await s.post('wrong', from('192.0.2.1'))).status, 403);
  assert.equal((await s.post(code, from('192.0.2.1'))).status, 429);
  const plain = await s.post(code, from('192.0.2.2'));
  assert.equal(plain.status, 204);
  assert.doesNotMatch(plain.headers['set-cookie'][0], /Secure/);
  const secure = await s.post(code, from('192.0.2.2', { 'X-Forwarded-Proto': 'https' }));
  assert.match(secure.headers['set-cookie'][0], /; Secure$/);
  // The machine's own probe gets /healthz; what a proxy forwards does not.
  assert.equal((await s.get('/healthz')).status, 200);
  assert.equal((await s.get('/healthz', { headers: from('192.0.2.3') })).status, 401);
});

test('a body too long, a query and a foreign page get nowhere', async (t) => {
  const s = await host(t);
  const code = invite(s.dir, 'anna');
  assert.equal((await s.post('a'.repeat(5000))).status, 413);
  assert.equal((await s.post('a'.repeat(600), { 'Transfer-Encoding': 'chunked' })).status, 413);
  for (let i = 0; i < 20; i++) assert.equal((await s.post(code, { Origin: 'http://elsewhere' })).status, 403);
  const query = await s.get(`/?code=${code}`);
  assert.equal(query.status, 401);
  assert.equal(query.headers['set-cookie'], undefined);
  assert.equal((await s.get(`/invite?code=${code}`, { method: 'POST' })).text, 'no');
  assert.equal((await s.post(code, { Origin: `http://127.0.0.1:${s.port}` })).status, 204);
});

test('the host’s D2_STASH is the page’s default for the stash pages, off unless it is 1', async (t) => {
  for (const [D2_STASH, stash] of [[undefined, false], ['0', false], ['1', true]]) {
    const s = await host(t, D2_STASH === undefined ? {} : { D2_STASH });
    assert.equal((await s.config()).stash, stash, `${D2_STASH}`);
  }
});

test('when the server is closed by default, and when it is open', async (t) => {
  const mode = (env) => accessMode(env).mode;
  for (const D2_BIND of [undefined, '127.0.0.1', '127.0.0.5', '::1', 'localhost']) assert.equal(mode({ D2_BIND }), 'open', D2_BIND);
  for (const D2_BIND of ['0.0.0.0', '::', '198.51.100.5', '127.0.0.1.example']) assert.equal(mode({ D2_BIND }), 'invited', D2_BIND);
  assert.equal(mode({ D2_LISTEN: '0.0.0.0' }), 'invited');
  assert.equal(mode({ D2_LISTEN: '0.0.0.0', D2_BIND: '127.0.0.1' }), 'open');
  assert.equal(mode({ D2_TRUSTED_PROXY: '198.51.100.1' }), 'invited');
  assert.equal(mode({ D2_BIND: '0.0.0.0', D2_ACCESS: 'open' }), 'open');
  assert.equal(mode({ D2_ACCESS: 'invited' }), 'invited');
  assert.throws(() => mode({ D2_ACCESS: 'yes' }), /invited/);

  const closed = await host(t, { D2_BIND: '0.0.0.0' });
  assert.match(closed.said(), /invited only \(D2_ACCESS is not set[^\n]*d2-host invite <name>/);
  assert.equal((await closed.get('/')).status, 401);
  const open = await host(t, {});
  assert.match(open.said(), /access: open/);
  assert.equal((await open.get('/')).status, 200);
  assert.equal((await open.get('/invite')).headers.location, './');
  assert.match((await open.upgrade()).reply, /^HTTP\/1\.1 101/);
});

test('a server nobody chose to open answers only this machine, not what a proxy on it brings', async (t) => {
  const s = await host(t, {});
  const { archives, data } = await s.config();
  const brought = [{ Host: 'game.example.com' }, { Host: '127.0.0.1.example' }, { Host: 'localhost@game.example.com' },
    { 'X-Forwarded-For': '192.0.2.1' }, { 'X-Real-IP': '192.0.2.1' }, { Forwarded: 'for=192.0.2.1' }, { Via: '1.1 proxy' }];
  for (const headers of brought) {
    for (const path of ['/', '/invite', `/${data}/${archives[0]}`]) {
      const answer = await s.get(path, { headers });
      assert.equal(answer.status, 403, `${path} ${JSON.stringify(headers)}`);
      assert.match(answer.text, /D2_ACCESS/);
    }
  }
  assert.doesNotMatch((await s.upgrade(undefined, 'game.example.com')).reply, /101/);
  assert.match(s.said(), /set D2_ACCESS=invited/);
  for (const Host of ['localhost', `localhost:${s.port}`, `[::1]:${s.port}`, 'd2.localhost']) {
    assert.equal((await s.get('/', { headers: { Host } })).status, 200, Host);
  }
  const chosen = await host(t, { D2_ACCESS: 'open' });
  for (const headers of brought) assert.equal((await chosen.get('/', { headers })).status, 200);
});

test('the commands: a link once, the names with their times, an end', async (t) => {
  const dir = temp(t);
  const run = (...args) => execFileSync(process.execPath, [join(here, 'access.mjs'), ...args],
    { encoding: 'utf8', env: { PATH: process.env.PATH, D2_ACCESS_DIR: dir, D2_URL: 'https://play.example' }, stdio: 'pipe' });
  const link = /https:\/\/play\.example\/invite#([\w-]{22})\n/.exec(run('invite', 'anna'));
  assert.ok(link);
  assert.throws(() => run('invite', 'anna'), /already invited/);
  for (const name of ['../x', 'a b', 'a.b', '', '-a', 'x'.repeat(33)]) assert.throws(() => run('invite', name), undefined, name);
  assert.match(run('invites'), /^anna +made \d{4}-\d\d-\d\d \d\d:\d\d UTC +last used never$/m);
  assert.ok(!run('invites').includes(link[1]));
  const door = gate(dir);
  assert.equal(door.redeem({ headers: {}, socket: { remoteAddress: '127.0.0.1' } }, link[1]).status, 204);
  await sleep(100);
  assert.match(invites(dir)[0].used, /^\d{4}-/);
  assert.match(run('uninvite', 'anna'), /no longer/);
  assert.throws(() => run('uninvite', 'anna'), /not invited/);
  assert.match(run('invites'), /Nobody/);
  assert.deepEqual(readdirSync(join(dir, 'invites')), []);
});
