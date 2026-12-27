// The admin page's hold on the server (admin-server.mjs), against host.mjs on loopback with a
// stand-in for the keeper, and closing for maintenance:
//   node --test web/admin-server.test.mjs
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { mkdirSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { connect, createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';
import { makeAdmin } from './access.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const listen = (server, ...at) => new Promise((ok) => { server.listen(...at, () => ok(server.address())); });
const free = async () => { const s = createServer(); const { port } = await listen(s, 0, '127.0.0.1'); await new Promise((ok) => s.close(ok)); return port; };

// In place of the check of real archives.
const ARCHIVES = `
  export const SERVER_ARCHIVES = [];
  export const checkArchives = () => ({ files: new Map(), errors: [], warnings: [] });`;
const HOOKS = `import { registerHooks } from 'node:module';
  registerHooks({ load: (url, context, next) => (url.endsWith('/web/archives.mjs')
    ? { format: 'module', shortCircuit: true, source: ${JSON.stringify(ARCHIVES)} } : next(url, context)) });`;

async function host(t, { env = {}, dir } = {}) {
  if (!dir) {
    dir = mkdtempSync(join(tmpdir(), 'd2server-'));
    t.after(() => rmSync(dir, { recursive: true, force: true }));
    mkdirSync(join(dir, 'build'));
    for (const name of ['opend2.js', 'opend2.wasm']) writeFileSync(join(dir, 'build', name), name);
  }
  const game = createServer((s) => { s.on('error', () => {}); });
  const { port: gamePort } = await listen(game, 0, '127.0.0.1');
  const port = await free();
  const folder = join(dir, 'access');
  const child = spawn(process.execPath, ['--import', `data:text/javascript,${encodeURIComponent(HOOKS)}`, join(here, 'host.mjs')], { env: { PATH: process.env.PATH,
    D2_DATA: dir, D2_BUILD: join(dir, 'build'), D2_PORT: String(port), D2_ACCESS_DIR: folder, D2_GAME_SERVER: `127.0.0.1:${gamePort}`, D2_ACCESS: 'open', ...env } });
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
  const enter = async () => {
    const answer = await get('/admin/enter', { method: 'POST', body: makeAdmin(folder) });
    const cookie = answer.headers['set-cookie'][0].split(';')[0];
    return async (what, body = {}) => {
      const a = await get(`/admin/${what}`, { method: 'POST', body: JSON.stringify(body), headers: { Cookie: cookie } });
      return { status: a.status, said: JSON.parse(a.text) };
    };
  };
  const upgrade = () => new Promise((done) => {
    const c = connect(port, '127.0.0.1');
    t.after(() => c.destroy());
    c.on('error', () => {});
    c.once('data', (d) => done({ socket: c, first: String(d) }));
    c.once('close', () => done({ socket: c, first: '' }));
    c.write('GET /net/4000 HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: Upgrade\r\nUpgrade: websocket\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n\r\n');
  });
  return { get, enter, upgrade, dir, said: () => said, stop: () => new Promise((ok) => { child.once('exit', ok); child.kill(); }) };
}

async function keeper(t, answers) {
  const dir = mkdtempSync(join(tmpdir(), 'd2sock-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  const path = join(dir, 'keeper.sock');
  const lines = [];
  const server = createServer((s) => {
    s.on('error', () => {});
    s.once('data', (d) => { lines.push(String(d)); s.end(answers[String(d).trim().split(' ')[0]] ?? '{"error":"no"}'); });
  });
  await listen(server, path);
  t.after(() => server.close());
  return { path, lines, close: () => new Promise((ok) => server.close(ok)) };
}

test('the page reaches the keeper only for the host, with the words of the requests', async (t) => {
  const k = await keeper(t, { state: '{"version":"x"}', job: '{"job":null,"log":[]}', restart: '{"job":{"from":"a"}}', update: '{"job":{"from":"a"}}', set: '{"job":{}}',
    logs: '{"lines":["one"]}', 'check-update': '{"newer":false}' });
  const s = await host(t, { env: { D2_KEEPER_SOCKET: k.path } });
  const posts = ['server-info', 'server-job', 'server-restart', 'server-update', 'server-set', 'server-logs', 'server-check', 'server-maintenance'];
  for (const what of posts) assert.equal((await s.get(`/admin/${what}`, { method: 'POST', body: '{"closed":true}' })).status, 401, what);
  assert.deepEqual(k.lines, []);
  const post = await s.enter();
  assert.equal((await post('server-info')).said.keeper.version, 'x');
  assert.deepEqual((await post('server-logs', { service: 'realm' })).said.lines, ['one']);
  await post('server-logs', { service: '../keeper', lines: 9999 });
  await post('server-set', { D2_PORT: '9000', D2_URL: '' });
  for (const what of ['server-restart', 'server-update', 'server-check', 'server-job']) assert.equal((await post(what)).status, 200, what);
  assert.deepEqual(k.lines.map((l) => l.trim()), ['state', 'logs realm 500', 'logs web 500', 'set D2_PORT 9000 D2_URL', 'restart', 'update', 'check-update', 'job']);
  assert.equal(k.lines[3], 'set D2_PORT 9000 D2_URL \n');
  assert.equal((await post('server-set', {})).status, 400);
  assert.match(s.said(), /admin: host: changed the server's settings: D2_PORT=9000 D2_URL=/);
  await k.close();
  assert.equal((await post('server-restart')).status, 503);
  assert.equal((await post('server-info')).said.away, true);
});

test('without a keeper the page still knows something, and asks nothing of Docker', async (t) => {
  const s = await host(t);
  const post = await s.enter();
  const info = (await post('server-info')).said;
  assert.ok(info.own.since && info.own.disk.free > 0 && !info.keeper);
  assert.equal((await post('server-restart')).status, 409);
});

test('closed for maintenance: players see the message, /admin stays, and it lasts over a restart', async (t) => {
  const s = await host(t);
  const post = await s.enter();
  const before = await s.upgrade();
  assert.match(before.first, /^HTTP\/1\.1 101/);
  const ended = new Promise((ok) => { before.socket.once('close', ok); });
  const answer = await post('server-maintenance', { closed: true, message: 'Back <soon> & "well"\nAt 8.' });
  assert.equal(answer.status, 200);
  await ended;
  assert.equal(answer.said.server.closed, 'Back <soon> & "well"\nAt 8.');
  const page = await s.get('/');
  assert.equal(page.status, 503);
  assert.match(page.text, /<p>Back &#60;soon&#62; &#38; &#34;well&#34;<\/p><p>At 8\.<\/p>/);
  assert.match(page.headers['content-security-policy'], /default-src 'none'; style-src 'self'/);
  assert.equal((await s.get('/invite.css')).status, 200);
  assert.equal((await s.get('/mpq/x/y.mpq')).status, 503);
  assert.equal((await s.get('/healthz')).status, 200);
  assert.equal((await s.get('/admin')).status, 200);
  assert.doesNotMatch((await s.upgrade()).first, /101/);
  assert.equal((await post('server-maintenance', { closed: true, message: 'x'.repeat(501) })).status, 400);
  assert.equal((await post('server-maintenance', { closed: 'yes' })).status, 400);
  await s.stop();

  const again = await host(t, { dir: s.dir });
  assert.equal((await again.get('/')).status, 503);
  const post2 = await again.enter();
  await post2('settings', { D2_SAVES: 'browser' });
  assert.equal((await again.get('/')).status, 503);
  assert.equal((await post2('server-maintenance', { closed: false })).said.server.closed, null);
  assert.equal((await again.get('/')).status, 200);
  assert.match((await again.upgrade()).first, /101/);
});
