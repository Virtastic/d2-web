// The host's page of a hosted server (admin.mjs, settings.mjs), against host.mjs on loopback:
//   node --test web/admin.test.mjs
import assert from 'node:assert/strict';
import { execFileSync, spawn } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { request } from 'node:http';
import { connect, createServer as tcpServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';
import { invite, makeAdmin } from './access.mjs';
import { choices, choose, withChoices } from './settings.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const temp = (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'd2admin-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  return dir;
};
const listen = (server) => new Promise((ok) => { server.listen(0, '127.0.0.1', () => ok(server.address().port)); });
const free = async () => { const s = tcpServer(); const port = await listen(s); await new Promise((ok) => s.close(ok)); return port; };

// In place of the check of real archives, and of the pictures read out of them.
const ARCHIVES = `
  import { statSync } from 'node:fs';
  export const SERVER_ARCHIVES = ['d2data.mpq', 'd2exp.mpq', 'patch_d2.mpq'];
  export function checkArchives(folder, only = [...SERVER_ARCHIVES, 'd2char.mpq']) {
    const files = new Map(); const errors = [];
    for (const name of only) {
      const path = folder + '/' + name;
      const found = statSync(path, { throwIfNoEntry: false });
      if (found) files.set(name, { path, size: found.size, mtimeMs: found.mtimeMs }); else errors.push(name + ' is missing.');
    }
    return { files, errors, warnings: [] };
  }`;
const ART = `export const doorArt = async () => new Map([['meta.json', Buffer.from('{}')]]);`;
const HOOKS = `import { registerHooks } from 'node:module';
  const put = { '/web/archives.mjs': ${JSON.stringify(ARCHIVES)}, '/web/door-art.mjs': ${JSON.stringify(ART)} };
  registerHooks({ load: (url, context, next) => {
    const name = Object.keys(put).find((n) => url.endsWith(n));
    return name ? { format: 'module', shortCircuit: true, source: put[name] } : next(url, context);
  } });`;

async function host(t, { env = {}, access, files = ['d2data.mpq', 'd2exp.mpq', 'patch_d2.mpq', 'd2char.mpq'] } = {}) {
  const dir = temp(t);
  const mpq = join(dir, 'mpq');
  const build = join(dir, 'build');
  mkdirSync(mpq);
  mkdirSync(build);
  for (const name of files) writeFileSync(join(mpq, name), `stand-in for ${name}`);
  writeFileSync(join(build, 'opend2.js'), '// js\n');
  writeFileSync(join(build, 'opend2.wasm'), 'wasm');
  const game = tcpServer((s) => { s.on('error', () => {}); });
  const gamePort = await listen(game);
  const port = await free();
  const folder = access ?? join(dir, 'access');
  const child = spawn(process.execPath, ['--import', `data:text/javascript,${encodeURIComponent(HOOKS)}`, join(here, 'host.mjs')], { env: { PATH: process.env.PATH,
    D2_DATA: mpq, D2_BUILD: build, D2_PORT: String(port), D2_ACCESS_DIR: folder, D2_GAME_SERVER: `127.0.0.1:${gamePort}`, ...env } });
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
  const enter = async (code = makeAdmin(folder)) => {
    const answer = await get('/admin/enter', { method: 'POST', body: code });
    const set = answer.headers['set-cookie']?.[0];
    const cookie = set?.split(';')[0];
    const post = (what, body, headers) => get(`/admin/${what}`, { method: 'POST', body: JSON.stringify(body), headers: { Cookie: cookie, ...headers } });
    const state = async () => JSON.parse((await get('/admin/state', { headers: { Cookie: cookie } })).text);
    return { status: answer.status, set, cookie, post, state };
  };
  const config = async (headers = {}) => JSON.parse(/d2-config" content="([^"]*)"/.exec((await get('/', { headers })).text)[1].replaceAll('&quot;', '"'));
  // Whether a cookie opens nothing: the answer then says so and holds nothing else.
  const locked = async (cookie) => (await get('/admin/state', { headers: cookie ? { Cookie: cookie } : {} })).text === '{"locked":true}';
  return { get, enter, locked, config, folder, mpq, port, said: () => said, stop: () => new Promise((ok) => { child.once('exit', ok); child.kill(); }) };
}

test('a stranger gets the bare page and nothing it could change', async (t) => {
  for (const env of [{}, { D2_ACCESS: 'open' }, { D2_ACCESS: 'invited' }]) {
    const s = await host(t, { env });
    const page = await s.get('/admin');
    assert.equal(page.status, 200);
    assert.equal(page.headers['cache-control'], 'no-store');
    assert.match(page.headers['content-security-policy'], /default-src 'none'; script-src 'self';/);
    const app = await s.get(`/${/<script type="module" src="([^"]+)"/.exec(page.text)[1]}`);
    assert.equal(app.status, 200);
    for (const [, name] of app.text.matchAll(/from '\.\/([\w-]+\.mjs)'/g)) assert.equal((await s.get(`/admin/ui/${name}`)).status, 200, name);
    for (const name of ['../admin.mjs', '..%2fadmin.mjs', 'nothing.mjs']) assert.notEqual((await s.get(`/admin/ui/${name}`)).status, 200, name);
    assert.ok(await s.locked());
    for (const what of ['settings', 'invite', 'uninvite']) {
      assert.equal((await s.get(`/admin/${what}`, { method: 'POST', body: '{"D2_ACCESS":"open","name":"eve"}' })).status, 401, what);
    }
    assert.equal((await s.enter('')).status, 403, 'no link was ever made');
    assert.equal((await s.enter('guess')).status, 403);
  }
  // An invited player is not the host.
  const s = await host(t, { env: { D2_ACCESS: 'invited' } });
  const player = await s.get('/invite', { method: 'POST', body: invite(s.folder, 'anna') });
  const cookie = player.headers['set-cookie'][0].split(';')[0];
  assert.ok(await s.locked(cookie));
  assert.ok(await s.locked(cookie.replace('d2invite', 'd2admin')));
});

test('the link: a cookie for the page alone, and a new link ends the old one', async (t) => {
  const s = await host(t, { env: { D2_ACCESS: 'open' } });
  const admin = await s.enter();
  assert.equal(admin.status, 204);
  assert.match(admin.set, /; Path=\/admin; Max-Age=\d+; HttpOnly; SameSite=Strict$/);
  assert.equal((await admin.state()).assets, 'hosted');
  assert.equal(statSync(join(s.folder, 'admin')).mode & 0o077, 0);
  const second = await s.enter();
  assert.ok(await s.locked(admin.cookie));
  assert.equal((await second.state()).access, 'open');
  const run = (...args) => execFileSync(process.execPath, [join(here, 'access.mjs'), ...args], { encoding: 'utf8', env: { PATH: process.env.PATH, D2_ACCESS_DIR: s.folder } });
  const code = /http:\/\/localhost:\d+\/admin#([\w-]{22})\n/.exec(run('admin'))[1];
  const third = await s.enter(code);
  assert.equal(third.status, 204);
  assert.ok(!s.said().includes(code));
  run('admin', 'off');
  assert.ok(await s.locked(third.cookie));
  assert.equal((await s.enter(code)).status, 403);
  for (let i = 0; i < 12; i++) await s.enter('wrong');
  assert.equal((await s.enter()).status, 429);
});

test('another site cannot post, and what is no setting is refused', async (t) => {
  const s = await host(t);
  const admin = await s.enter();
  assert.equal((await admin.post('settings', { D2_ASSETS: 'own' }, { Origin: 'http://elsewhere' })).status, 403);
  for (const bad of [{}, [], { D2_ASSETS: 'all' }, { D2_DATA: '/' }, { D2_ASSETS: 'own', D2_PORT: '1' }, { D2_ACCESS: ['open'] }, { __proto__: null, constructor: 'x' }]) {
    assert.equal((await admin.post('settings', bad)).status, 400, JSON.stringify(bad));
  }
  assert.equal((await admin.post('toString', {})).status, 400);
  assert.equal((await admin.post('settings', { x: 'a'.repeat(5000) })).status, 413);
  assert.equal((await admin.state()).assets, 'hosted');
});

test('from hosted files to the players’ own and back, while it runs and after a restart', async (t) => {
  const s = await host(t);
  const admin = await s.enter();
  assert.deepEqual((await admin.state()).decided, { assets: false, access: false });
  const hosted = await s.config();
  assert.equal(hosted.assets, 'hosted');
  assert.equal((await s.get(`/${hosted.data}/d2char.mpq`)).status, 200);

  const answer = await admin.post('settings', { D2_ASSETS: 'own' });
  assert.equal(answer.status, 200);
  assert.deepEqual(JSON.parse(answer.text).decided, { assets: true, access: false });
  const own = await s.config();
  assert.equal(own.assets, 'own');
  assert.deepEqual(own.archives, ['patch_d2.mpq']);
  assert.equal((await s.get(`/${own.doorArt}meta.json`)).status, 200);
  assert.equal((await s.get(`/${own.data}/patch_d2.mpq`)).status, 200);
  for (const data of [hosted.data, own.data]) {
    for (const name of ['d2char.mpq', 'd2data.mpq', 'd2exp.mpq']) assert.equal((await s.get(`/${data}/${name}`)).status, 404, `${data} ${name}`);
  }

  await s.stop();
  const again = await host(t, { access: s.folder });
  assert.equal((await again.config()).assets, 'own');
  const back = await again.enter();
  const patch = (await again.config()).data;
  assert.equal((await back.post('settings', { D2_ASSETS: 'hosted' })).status, 200);
  const now = await again.config();
  assert.equal(now.assets, 'hosted');
  assert.equal((await again.get(`/${now.data}/d2char.mpq`)).status, 200);
  // Who opened the page before the change plays on.
  assert.equal((await again.get(`/${patch}/patch_d2.mpq`)).status, 200);
});

test('single-player characters are saved here with hosted files, and where the host says otherwise', async (t) => {
  const s = await host(t);
  const h = await s.enter();
  const saves = async (headers) => (await s.get('/saves', { headers })).status;
  assert.equal((await s.config()).saves, true);
  assert.equal(await saves(), 200);
  await h.post('settings', { D2_ASSETS: 'own' });
  assert.equal((await s.config()).saves, false, 'it goes with the files');
  assert.equal(await saves(), 404);
  assert.equal((await s.get('/saves/Anna.key', { method: 'PUT', body: 'x' })).status, 405);
  await h.post('settings', { D2_SAVES: 'server' });
  assert.equal((await s.config()).saves, true);
  await h.post('settings', { D2_ASSETS: 'hosted', D2_SAVES: 'browser' });
  assert.equal((await s.config()).saves, false);
  const state = await h.state();
  assert.deepEqual([state.saves, state.savesSaid, state.kept], ['browser', 'browser', { players: 0, characters: 0 }]);
  assert.equal((await h.post('settings', { D2_SAVES: 'elsewhere' })).status, 400);
  assert.equal((await s.get('/admin/characters')).status, 401);
  const tar = await s.get('/admin/characters', { headers: { Cookie: h.cookie } });
  assert.match(tar.headers['content-disposition'], /opend2-characters-.*\.tar/);

  // Behind an invitation, and by its name.
  const closed = await host(t, { env: { D2_ACCESS: 'invited' } });
  assert.equal((await closed.get('/saves')).status, 401);
  const anna = await closed.get('/invite', { method: 'POST', body: invite(closed.folder, 'anna') });
  const Cookie = anna.headers['set-cookie'][0].split(';')[0];
  assert.equal(JSON.parse((await closed.get('/saves', { headers: { Cookie } })).text).name, 'anna');

  // A sign-in in front of the server names the player, and only that front does.
  for (const [proxy, name] of [['127.0.0.1', 'eve@example.com'], ['192.0.2.9', undefined]]) {
    const behind = await host(t, { env: { D2_ACCESS: 'open', D2_TRUSTED_PROXY: proxy, D2_USER_HEADER: 'X-Signed-In' } });
    assert.equal(JSON.parse((await behind.get('/saves', { headers: { 'x-signed-in': 'Eve@example.com' } })).text).name, name);
  }
});

test('files that are not there cannot be hosted', async (t) => {
  const s = await host(t, { env: { D2_ASSETS: 'own' }, files: ['d2data.mpq', 'd2exp.mpq', 'patch_d2.mpq'] });
  const admin = await s.enter();
  assert.deepEqual((await admin.state()).missing, ['d2char.mpq is missing.']);
  const answer = await admin.post('settings', { D2_ASSETS: 'hosted', D2_ACCESS: 'invited' });
  assert.equal(answer.status, 409);
  assert.deepEqual(JSON.parse(answer.text).list, ['d2char.mpq is missing.']);
  assert.equal((await s.config()).assets, 'own', 'nothing of a refused change is in effect');
  assert.equal((await admin.state()).access, 'open');
  writeFileSync(join(s.mpq, 'd2char.mpq'), 'here now');
  assert.equal((await admin.post('settings', { D2_ASSETS: 'hosted' })).status, 200);
});

test('closing the server puts out who has no invitation, and opening it lets them in', async (t) => {
  const s = await host(t);
  // The page is how a server nobody has set up yet is set up, also through a proxy.
  assert.equal((await s.get('/', { headers: { Host: 'game.example.com' } })).status, 403);
  assert.equal((await s.get('/admin', { headers: { Host: 'game.example.com' } })).status, 200);
  const admin = await s.enter();
  const c = connect(s.port, '127.0.0.1');
  t.after(() => c.destroy());
  c.on('error', () => {});
  c.write('GET /net/4000 HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: Upgrade\r\nUpgrade: websocket\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n\r\n');
  assert.match(String(await new Promise((ok) => { c.once('data', ok); })), /^HTTP\/1\.1 101/);
  const closed = new Promise((ok) => { c.once('close', ok); });
  assert.equal((await admin.post('settings', { D2_ACCESS: 'invited' })).status, 200);
  await closed;
  assert.equal((await s.get('/')).status, 401);

  const made = JSON.parse((await admin.post('invite', { name: 'anna' })).text);
  assert.equal(made.invites[0].name, 'anna');
  const player = await s.get('/invite', { method: 'POST', body: made.code });
  const cookie = player.headers['set-cookie'][0].split(';')[0];
  assert.equal((await s.get('/', { headers: { Cookie: cookie } })).status, 200);
  assert.equal((await admin.post('invite', { name: 'anna' })).status, 400);
  assert.equal((await admin.post('invite', { name: '../key' })).status, 400);
  assert.deepEqual(JSON.parse((await admin.post('uninvite', { name: 'anna' })).text).invites, []);
  assert.equal((await admin.post('uninvite', { name: 'anna' })).status, 404);
  assert.equal((await s.get('/', { headers: { Cookie: cookie } })).status, 401);

  assert.equal((await admin.post('settings', { D2_ACCESS: 'open' })).status, 200);
  assert.equal((await s.get('/', { headers: { Host: 'game.example.com' } })).status, 200);
});

// A stand-in for the realm's socket (Admin.cpp), which its own test covers: the lines it was sent,
// and what it answers each with.
async function realm(t, answers) {
  const path = join(temp(t), 'realm.sock');
  const lines = [];
  const server = tcpServer((s) => {
    s.on('error', () => {});
    s.once('data', (d) => {
      const line = String(d);
      lines.push(line);
      const answer = answers[line.trim().split(' ')[0]];
      s.end(typeof answer === 'function' ? answer(line) : answer);
    });
  });
  await new Promise((ok) => { server.listen(path, ok); });
  t.after(() => server.close());
  return { path, lines, close: () => new Promise((ok) => server.close(ok)) };
}

test('the players: only the host asks the realm, and only what the page has', async (t) => {
  let busy = 2;
  const r = await realm(t, { state: '{"online":[],"games":[],"news":"Gr\\u00fc\\u00dfe"}', accounts: '{"accounts":[]}', kick: '{"kicked":true}', ban: '{"address":true}',
    unban: '{}', reset: '{"code":"ABCD"}', news: '{}', delete: () => (busy-- > 0 ? '{"busy":true}' : '{}') });
  const s = await host(t, { env: { D2_CONTROL: r.path, D2_ACCESS: 'open' } });
  const posts = ['online', 'accounts', 'kick', 'ban', 'unban', 'reset', 'delete', 'news'];
  for (const what of posts) assert.equal((await s.get(`/admin/${what}`, { method: 'POST', body: '{"name":"anna"}' })).status, 401, what);
  assert.equal((await s.get('/admin/backup')).status, 401);
  assert.deepEqual(r.lines, []);

  const admin = await s.enter();
  assert.equal((await admin.state()).players, true);
  for (const what of posts) assert.equal((await admin.post(what, { name: 'anna' }, { Origin: 'http://elsewhere' })).status, 403, what);
  assert.deepEqual(r.lines, []);
  assert.equal(JSON.parse((await admin.post('online', {})).text).news, 'Grüße');
  assert.equal((await admin.post('accounts', { from: 50, query: 'an na', banned: true })).status, 200);
  await admin.post('kick', { name: 'anna\nunban eve' });
  await admin.post('ban', { name: 'anna', address: true });
  await admin.post('news', { text: 'Grüße\r\n100%' });
  assert.deepEqual(r.lines, ['state\n', 'accounts 50 an%20na 1\n', 'kick anna%0Aunban%20eve\n', 'ban anna 1\n', 'news Gr%FC%DFe%0A100%25\n']);
  assert.equal(JSON.parse((await admin.post('reset', { name: 'anna' })).text).code, 'ABCD');
  assert.ok(!s.said().includes('ABCD'));
  assert.equal((await admin.post('delete', { name: 'anna' })).status, 200, 'asked again while a character leaves its game');
  assert.equal(r.lines.filter((l) => l === 'delete anna\n').length, 3);
  assert.equal((await admin.post('news', { text: 'x'.repeat(501) })).status, 400);
  assert.equal((await admin.post('news', { text: '“curly”' })).status, 400);

  await r.close();
  assert.deepEqual(JSON.parse((await admin.post('online', {})).text), { away: true });
  assert.equal((await admin.post('kick', { name: 'anna' })).status, 503);
});

test('without a realm of this server’s own the page has no players', async (t) => {
  const s = await host(t, { env: { D2_ACCESS: 'open' } });
  const admin = await s.enter();
  assert.equal((await admin.state()).players, false);
  assert.equal((await admin.post('online', {})).status, 400);
  assert.equal((await s.get('/admin/backup', { headers: { Cookie: admin.cookie } })).status, 404);
});

test('a backup comes whole or not at all', async (t) => {
  const tar = Buffer.concat([Buffer.alloc(200000, 7), Buffer.alloc(1024)]);
  let sent = tar;
  const r = await realm(t, { backup: () => sent });
  const s = await host(t, { env: { D2_CONTROL: r.path, D2_ACCESS: 'open' } });
  const { cookie } = await s.enter();
  const download = () => fetch(`http://127.0.0.1:${s.port}/admin/backup`, { headers: { Cookie: cookie } });
  const whole = await download();
  assert.match(whole.headers.get('content-disposition'), /^attachment; filename="opend2-accounts-\d{4}-\d\d-\d\d\.tar"$/);
  assert.ok(Buffer.from(await whole.arrayBuffer()).equals(tar));
  sent = tar.subarray(0, 100000);
  await assert.rejects(async () => (await download()).arrayBuffer());
  await r.close();
  assert.equal((await download()).status, 503);
});

test('the last word counts: the page’s or the command line’s', async (t) => {
  const dir = temp(t);
  assert.deepEqual(withChoices({ D2_ASSETS: 'hosted' }, dir), { D2_ASSETS: 'hosted' });
  choose(dir, { D2_ASSETS: 'own' });
  const now = Date.now() / 1000;
  assert.equal(withChoices({ D2_ASSETS: 'hosted' }, dir).D2_ASSETS, 'own');
  assert.equal(withChoices({ D2_ASSETS: 'hosted', D2_ASSETS_AT: String(now - 100) }, dir).D2_ASSETS, 'own');
  assert.equal(withChoices({ D2_ASSETS: 'hosted', D2_ASSETS_AT: String(now + 100) }, dir).D2_ASSETS, 'hosted');
  assert.equal(withChoices({ D2_ACCESS: 'open' }, dir).D2_ACCESS, 'open');
  choose(dir, { D2_ACCESS: 'invited' });
  assert.equal(withChoices({}, dir).D2_ASSETS, 'own');
  assert.ok(!readFileSync(join(dir, 'settings.json'), 'utf8').includes('tmp'));
  writeFileSync(join(dir, 'settings.json'), '{"D2_ASSETS":{"value":"x","at":9e9}');
  assert.deepEqual(withChoices({}, dir), {});
  assert.equal(choices(null), null);
});
