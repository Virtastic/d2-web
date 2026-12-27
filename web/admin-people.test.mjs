// Signing in to the admin page, who may do what there, and the record (access.mjs, admin-people.mjs):
//   node --test web/admin-people.test.mjs
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtempSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { createServer, request } from 'node:http';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { fileURLToPath } from 'node:url';
import { adminGate, limiter, makeAdmin, seal } from './access.mjs';
import { adminPages } from './admin.mjs';
import { recordBook } from './admin-people.mjs';

const DAY = 24 * 3600 * 1000;
const WORD = 'correct horse battery';
const temp = (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'd2people-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  return dir;
};
const HOST = { state: () => ({ assets: 'hosted', access: 'open', invites: [] }), apply: async () => {} };

// The admin page alone, on a port of its own. Every request can say from which address it is, as
// a trusted proxy would.
async function server(t, { dir = temp(t) } = {}) {
  const log = [];
  const pages = adminPages({ dir, fronts: ['127.0.0.1'], log: (line) => log.push(line), host: HOST,
    send: (req, res, code, type, body, headers) => { res.writeHead(code, { 'Content-Type': type, ...headers }); res.end(body); } });
  const http = createServer(async (req, res) => { if (!await pages(req, res, new URL(req.url, 'http://x').pathname)) res.writeHead(404).end(); });
  await new Promise((ok) => { http.listen(0, '127.0.0.1', ok); });
  t.after(() => { http.close(); http.closeAllConnections(); });
  const { port } = http.address();
  const send = (path, { method = 'GET', headers = {}, body } = {}) => new Promise((done, fail) => {
    const req = request({ host: '127.0.0.1', port, path, method, headers, agent: false }, (res) => {
      let text = '';
      res.on('data', (c) => { text += c; });
      res.on('end', () => {
        let said = null;
        try { said = JSON.parse(text); } catch { /* not JSON */ }
        done({ status: res.statusCode, headers: res.headers, text, said });
      });
    });
    req.on('error', fail);
    req.end(body);
  });
  // A browser: it keeps the cookie it is given.
  function browser(address = '198.51.100.1') {
    const b = { cookie: '', address };
    b.send = async (path, { method = 'GET', headers = {}, body } = {}) => {
      const answer = await send(path, { method, body, headers: { 'X-Forwarded-For': b.address, ...(b.cookie && { Cookie: b.cookie }), ...headers } });
      const set = answer.headers['set-cookie']?.[0];
      if (set) b.cookie = set.split(';')[0].endsWith('=') ? '' : set.split(';')[0];
      return answer;
    };
    b.post = (what, asked = {}, headers) => b.send(`/admin/${what}`, { method: 'POST', body: JSON.stringify(asked), headers });
    b.state = async () => (await b.send('/admin/state')).said;
    b.locked = async () => (await b.state()).locked === true;
    b.link = (code = makeAdmin(dir)) => b.send('/admin/enter', { method: 'POST', body: code });
    b.login = (name, password = WORD) => b.post('login', { name, password });
    return b;
  }
  return { dir, log, browser, send, port };
}

// A server with an owner "admin", and if asked a helper "hel".
async function owned(t, { helper = false } = {}) {
  const s = await server(t);
  const owner = s.browser();
  await owner.link();
  assert.equal((await owner.post('password', { password: WORD })).status, 200);
  if (!helper) return { s, owner };
  const added = await owner.post('people-add', { name: 'hel', role: 'helper' });
  assert.equal(added.status, 200);
  const hel = s.browser('198.51.100.2');
  assert.equal((await hel.login('hel', added.said.password)).status, 200);
  return { s, owner, hel, first: added.said.password };
}

const record = async (b, query = '') => (await b.post('record', { query })).said.list;
const files = (dir) => readdirSync(dir, { recursive: true }).map((f) => join(dir, f)).filter((f) => statSync(f).isFile());

// Every tab's elements are in one page: a second of a name is never found.
test('no id twice in the page and its tabs', () => {
  const web = fileURLToPath(new URL('.', import.meta.url));
  const texts = ['admin.html', ...readdirSync(join(web, 'admin')).map((f) => `admin/${f}`)].map((f) => readFileSync(join(web, f), 'utf8'));
  const ids = texts.flatMap((text) => [...text.matchAll(/ id="([^"$]+)"/g), ...text.matchAll(/^ {2}id: '([\w-]+)'/gm), ...text.matchAll(/default \{ id: '([\w-]+)'/g)].map((m) => m[1]));
  assert.deepEqual(ids.filter((id, i) => ids.indexOf(id) !== i), []);
});

test('the first password: after the link, by the name admin or another, long enough', async (t) => {
  const s = await server(t);
  const b = s.browser();
  assert.ok(await b.locked());
  assert.equal((await b.login('admin')).status, 403);
  assert.equal((await b.link()).status, 204);
  assert.deepEqual((await b.state()).me, { name: 'host', role: 'owner', fresh: true, password: false, given: false });
  assert.equal((await b.post('password', { password: 'short' })).status, 400);
  assert.equal((await b.post('password', { password: 'x'.repeat(300) })).status, 400);
  assert.equal((await b.post('password', { password: WORD, name: '../key' })).status, 400);
  assert.equal((await b.post('password', { password: WORD, name: 'host' })).status, 400);
  assert.equal((await b.post('people-add', { name: 'eve', role: 'owner' })).status, 409, 'the own password first');
  const linked = b.cookie;
  const set = await b.post('password', { password: WORD });
  assert.equal(set.status, 200);
  assert.deepEqual([set.said.me.name, set.said.me.password, set.said.people.length], ['admin', true, 1]);
  assert.match(set.headers['set-cookie'][0], /; Path=\/admin; Max-Age=2592000; HttpOnly; SameSite=Strict$/);
  assert.notEqual(b.cookie, linked);
  assert.equal((await s.send('/admin/state', { headers: { Cookie: linked } })).said.locked, true, 'the link’s session is over');

  const stored = JSON.parse(readFileSync(join(s.dir, 'people/admin.json'), 'utf8'));
  assert.deepEqual(Object.keys(stored), ['role', 'salt', 'hash', 'made', 'places']);
  for (const file of files(s.dir)) {
    assert.equal(statSync(file).mode & 0o077, 0, file);
    const text = readFileSync(file, 'utf8');
    assert.ok(!text.includes(WORD) && !text.includes(b.cookie.split('=')[1]), `${file} holds a secret`);
  }
  assert.ok(!s.log.join('\n').includes(WORD));
  const behind = await b.send('/admin/login', { method: 'POST', body: JSON.stringify({ name: 'Admin', password: WORD }), headers: { 'X-Forwarded-Proto': 'https' } });
  assert.equal(behind.status, 200);
  assert.match(behind.headers['set-cookie'][0], /; Secure$/);
});

test('the link works as before until somebody has a password, and then once', async (t) => {
  const s = await server(t);
  const code = makeAdmin(s.dir);
  const a = s.browser();
  const b = s.browser();
  assert.equal((await a.link(code)).status, 204);
  assert.equal((await b.link(code)).status, 204, 'no password yet');
  await a.post('password', { password: WORD });
  assert.ok(await b.locked(), 'other sessions of the link end with the first password');
  assert.equal((await b.link(code)).status, 403, 'and the link is spent');

  const next = makeAdmin(s.dir);
  assert.equal((await b.link(next)).status, 204);
  assert.equal((await s.browser().link(next)).status, 403, 'one use');
  assert.equal((await b.state()).me.password, false);
  assert.ok(!await a.locked(), 'a new link ends no password session');
  rmSync(join(s.dir, 'admin'));
  assert.ok(await b.locked(), '"admin off" ends the link’s');
  assert.ok(!await a.locked());
});

test('a lost password: the link sets a new one, and the old sessions end', async (t) => {
  const { s, owner, hel } = await owned(t, { helper: true });
  const b = s.browser();
  await b.link();
  assert.equal((await b.post('password', { password: 'another long one', name: 'hel' })).status, 409, 'not a helper’s');
  assert.equal((await b.post('password', { password: 'another long one', name: 'admin' })).status, 200);
  assert.ok(await owner.locked());
  assert.ok(!await hel.locked());
  assert.equal((await s.browser().login('admin')).status, 403);
  assert.equal((await s.browser().login('admin', 'another long one')).status, 200);
});

test('a link’s session that is old cannot take over an owner, or confirm', async (t) => {
  const dir = temp(t);
  let at = Date.now();
  const door = adminGate(dir, { now: () => at });
  const socket = { remoteAddress: '198.51.100.7' };
  const code = makeAdmin(dir);
  const first = door.redeem({ headers: {}, socket }, code);
  const me = () => door.claims({ headers: { cookie: first.cookie.split(';')[0] }, socket });
  at += 16 * 60 * 1000;
  assert.equal(me().fresh, false);
  assert.equal((await door.confirm(me(), WORD))[0], 403);
  writeFileSync(join(dir, 'people/admin.json'), JSON.stringify({ role: 'owner', salt: '00', hash: '00' }));
  assert.equal((await door.setPassword(me(), { password: WORD }))[0], 403);
  assert.equal((await door.setPassword(me(), { password: WORD, name: 'eve' }))[0], 403);
});

test('confirm: the password again for five minutes, and what asks for it', async (t) => {
  const dir = temp(t);
  let at = Date.now();
  const door = adminGate(dir, { now: () => at });
  const socket = { remoteAddress: '198.51.100.7' };
  const as = (cookie) => door.claims({ headers: { cookie: cookie.split(';')[0] }, socket });
  const link = door.redeem({ headers: {}, socket }, makeAdmin(dir));
  const set = await door.setPassword(as(link.cookie), { password: WORD });
  const { cookie } = { cookie: set[2]['Set-Cookie'] };
  assert.equal(as(cookie).fresh, true);
  at += 6 * 60 * 1000;
  assert.equal(as(cookie).fresh, false);
  assert.equal((await door.confirm(as(cookie), 'not the password'))[0], 403);
  assert.equal(as(cookie).fresh, false);
  assert.equal((await door.confirm(as(cookie), WORD))[0], 200);
  assert.equal(as(cookie).fresh, true);

  // Seven days unused, thirty days in all.
  at += 6 * DAY;
  assert.ok(as(cookie));
  at += 8 * DAY;
  assert.equal(as(cookie), null, 'unused');
  const again = (await door.login({ headers: {}, socket }, 'admin', WORD))[2]['Set-Cookie'];
  for (let day = 3; day < 30; day += 3) { at += 3 * DAY; assert.ok(as(again), `day ${day}`); }
  at += 3 * DAY;
  assert.equal(as(again), null, 'thirty days');
  assert.equal(readdirSync(join(dir, 'sessions')).length, 0);
});

test('1.1.3’s cookie still lets the host in until there is a password', async (t) => {
  const s = await server(t);
  makeAdmin(s.dir);
  const { mark, sign } = seal(s.dir);
  const { id } = JSON.parse(readFileSync(join(s.dir, 'admin'), 'utf8'));
  const cookie = (expires = Math.floor(Date.now() / 1000) + 3600, of = id) => `d2admin-${mark}=${of}.${expires}.${sign(`!admin.${of}.${expires}`)}`;
  const b = s.browser();
  b.cookie = cookie();
  assert.equal((await b.state()).me.name, 'host');
  assert.ok((await s.send('/admin/state', { headers: { Cookie: cookie(1) } })).said.locked, 'expired');
  assert.ok((await s.send('/admin/state', { headers: { Cookie: cookie(undefined, 'other') } })).said.locked, 'another link’s');
  assert.equal((await b.post('password', { password: WORD })).status, 200);
  assert.ok((await s.send('/admin/state', { headers: { Cookie: cookie() } })).said.locked, 'ended by the password');

  // Logging out ends it too.
  const other = await server(t);
  makeAdmin(other.dir);
  const two = seal(other.dir);
  const link = JSON.parse(readFileSync(join(other.dir, 'admin'), 'utf8')).id;
  const expires = Math.floor(Date.now() / 1000) + 3600;
  const old = `d2admin-${two.mark}=${link}.${expires}.${two.sign(`!admin.${link}.${expires}`)}`;
  const c = other.browser();
  c.cookie = old;
  assert.equal((await c.post('logout')).status, 200);
  assert.ok((await other.send('/admin/state', { headers: { Cookie: old } })).said.locked);
});

test('forged cookies open nothing', async (t) => {
  const { s, owner } = await owned(t);
  const name = owner.cookie.split('=')[0];
  const [file] = readdirSync(join(s.dir, 'sessions'));
  const { id } = JSON.parse(readFileSync(join(s.dir, 'admin'), 'utf8'));
  for (const value of ['', 'x', file, '../admin', '..%2fadmin', `${id}.9999999999.AAAA`, `${id}.9999999999.`, 'a.b.c.d', `host`,
    createHash('sha256').update('x').digest('base64url')]) {
    const said = (await s.send('/admin/state', { headers: { Cookie: `${name}=${value}` } })).said;
    assert.deepEqual(said, { locked: true }, value);
  }
  assert.ok(!await owner.locked());
});

test('a wrong name and a wrong password look and take alike, and guessing is stopped', async (t) => {
  const { s, owner } = await owned(t);
  const times = { admin: [], nobody: [] };
  const answers = new Set();
  for (let i = 0; i < 8; i++) {
    for (const name of ['admin', 'nobody']) {
      const at = performance.now();
      const answer = await s.browser(`203.0.113.${i}`).login(name, 'a wrong password');
      times[name].push(performance.now() - at);
      answers.add(`${answer.status} ${answer.text} ${answer.headers['set-cookie']}`);
    }
  }
  assert.equal(answers.size, 1, [...answers].join(' / '));
  const median = (list) => list.sort((a, b) => a - b)[list.length >> 1];
  const [known, unknown] = [median(times.admin), median(times.nobody)];
  t.diagnostic(`a wrong password ${known.toFixed(0)} ms, a wrong name ${unknown.toFixed(0)} ms`);
  assert.ok(known > 30 && unknown > 30, 'both are worked out');
  assert.ok(Math.abs(known - unknown) < 0.4 * known, `${known} ${unknown}`);

  // One address: ten tries, then none, whatever the name, and the right password neither.
  const one = s.browser('192.0.2.1');
  for (let i = 0; i < 10; i++) assert.equal((await one.login(`n${i}`, 'wrong')).status, 403);
  assert.equal((await one.login('admin')).status, 429);
  // All of a /64 is one.
  for (let i = 0; i < 10; i++) await s.browser(`2001:db8::${i + 1}`).login(`n${i}`, 'wrong');
  assert.equal((await s.browser('2001:db8::ffff').login('admin')).status, 429);

  // One name from many addresses: 30 tries (8 are used above).
  for (let i = 0; i < 22; i++) assert.equal((await s.browser(`203.0.113.${100 + i}`).login('admin', 'wrong')).status, 403, String(i));
  assert.equal((await s.browser('203.0.113.200').login('admin')).status, 429);
  // That shuts out neither the owner who is in, nor one who signs in from where they did before.
  assert.equal((await owner.post('confirm', { password: WORD })).status, 200);
  await owner.post('logout');
  assert.equal((await owner.login('admin')).status, 200);
  const b = s.browser('203.0.113.201');
  // Wrong links from one /64 stop only that one.
  for (let i = 0; i < 12; i++) await s.browser(`2001:db8:1::${i + 1}`).send('/admin/enter', { method: 'POST', body: 'x' });
  assert.equal((await b.link()).status, 204, 'the link still lets the host in');
});

test('strangers with thousands of addresses shut nobody out who belongs here', async (t) => {
  const dir = temp(t);
  const gate = adminGate(dir, { fronts: ['127.0.0.1'] });
  const from = (address, cookie) => ({ socket: { remoteAddress: '127.0.0.1' }, headers: { 'x-forwarded-for': address, ...(cookie && { cookie }) } });
  const here = '192.0.2.7';
  const first = gate.redeem(from(here), makeAdmin(dir));
  const set = await gate.setPassword(gate.claims(from(here, first.cookie.split(';')[0])), { password: WORD });
  assert.equal(set[0], 200);
  const mine = set[2]['Set-Cookie'].split(';')[0];
  // Every address of the tables taken: the links' by wrong codes, the passwords' by tries that all count at once.
  const many = (i) => `2001:db8:${(i >> 8).toString(16)}:${(i & 255).toString(16)}::1`;
  for (let i = 0; i < 4200; i++) gate.redeem(from(many(i)), 'wrong');
  assert.equal(gate.redeem(from('198.51.100.9'), 'wrong').status, 429, 'the links’ table is full');
  assert.equal(gate.redeem(from('198.51.100.9'), makeAdmin(dir)).status, 204, 'the right link still lets in');
  // One's own wrong tries are counted all the same.
  for (let i = 0; i < 10; i++) assert.equal((await gate.login(from(here), 'admin', 'wrong'))[0], 403);
  assert.equal((await gate.login(from(here), 'admin', WORD))[0], 429);
  assert.equal((await gate.confirm(gate.claims(from(here, mine)), WORD))[0], 200, 'and who is in is counted alone');
});

test('a full table of limits empties by itself, and right answers leave nothing in it', () => {
  let time = 0;
  const { count, back, refusing } = limiter(() => time);
  for (let i = 0; i < 5000; i++) { count(`right ${i}`); back(`right ${i}`); }
  assert.ok(!refusing('somebody'));
  for (let i = 0; i < 5000; i++) count(`wrong ${i}`);
  assert.ok(refusing('somebody'));
  time += 4 * 60 * 1000;
  assert.ok(refusing('somebody'));
  time += 60 * 1000;
  assert.ok(!refusing('somebody'), 'after five minutes there is room again');
});

test('a flood of sign-ins is turned away, and the server keeps answering', async (t) => {
  const { s, owner } = await owned(t);
  const flood = Promise.all(Array.from({ length: 80 }, (_, i) => s.browser(`198.51.100.${i}`).login(`n${i}`, 'wrong')));
  await new Promise((ok) => { setTimeout(ok, 50); });
  const at = performance.now();
  assert.ok(!await owner.locked());
  assert.ok(performance.now() - at < 500);
  const codes = (await flood).map((a) => a.status);
  assert.ok(codes.includes(503) && codes.includes(403), String(codes));
  assert.equal((await s.browser('203.0.113.1').login('admin')).status, 200, 'and takes the right one afterwards');
});

test('nothing but strings is a name or a password', async (t) => {
  const { s, owner } = await owned(t);
  const b = s.browser('203.0.113.1');
  for (const asked of [{}, { name: { toString: 1 }, password: WORD }, { name: ['admin'], password: WORD }, { name: 'admin', password: { length: 20 } }, { name: '__proto__', password: WORD }]) {
    assert.equal((await b.post('login', asked)).status, 403, JSON.stringify(asked));
  }
  for (const what of ['people-add', 'people-remove', 'people-role']) {
    for (const name of [{ toString: 1 }, '../admin', '../../key', null]) {
      assert.ok((await owner.post(what, { name, role: 'owner' })).status >= 400, `${what} ${JSON.stringify(name)}`);
    }
  }
  assert.ok(!await owner.locked());
});

test('a helper is refused everything that is an owner’s, by the server', async (t) => {
  const { s, owner, hel, first } = await owned(t, { helper: true });
  const state = await hel.state();
  assert.deepEqual([state.me.name, state.me.role, state.me.given, state.people], ['hel', 'helper', true, undefined]);
  assert.deepEqual(state.invites, []);

  // Every action there is, from the parts themselves: what is not marked for helpers is refused.
  const names = ['settings', 'files', 'realm', 'ladder', 'channels', 'rules', 'backups', 'server', 'people'];
  const posts = {};
  const raws = {};
  for (const name of names) {
    const module = await import(`./admin-${name === 'realm' ? 'realm' : name}.mjs`);
    const part = Object.values(module).find((f) => f.name.endsWith('Part'))({ control: '', dir: s.dir });
    Object.assign(posts, part.posts);
    Object.assign(raws, part.raws);
  }
  for (const [what, action] of Object.entries(posts)) {
    if (action.role === 'helper') continue;
    const answer = await hel.post(what, { name: 'admin', role: 'helper', from: 0, D2_ACCESS: 'invited' });
    assert.deepEqual([answer.status, answer.said.again], [403, undefined], what);
  }
  for (const [what, action] of Object.entries(raws)) {
    if (action.role === 'helper') continue;
    const [method, path] = what.split(' ');
    assert.equal((await hel.send(`/admin/${path}`, { method, body: method === 'GET' ? undefined : 'x' })).status, 403, what);
  }
  for (const what of ['settings', 'invite', 'uninvite', 'people-add', 'people-remove', 'people-role', 'record']) assert.ok(posts[what], what);

  // Their own password, and no other.
  assert.equal((await hel.post('password', { password: 'my own long password' })).status, 403, 'not without the present one');
  assert.equal((await hel.post('password', { password: 'my own long password', old: WORD })).status, 403);
  const changed = await hel.post('password', { password: 'my own long password', old: first, name: 'admin', role: 'owner' });
  assert.equal(changed.status, 200);
  assert.deepEqual([changed.said.me.name, changed.said.me.role, changed.said.me.given], ['hel', 'helper', false]);
  assert.equal((await s.browser().login('admin')).status, 200, 'the owner’s is as it was');
  assert.ok(!await owner.locked());
});

test('another site can neither sign in nor do anything with a session', async (t) => {
  const { s, owner } = await owned(t, { helper: true });
  for (const Origin of ['https://elsewhere.example', 'null', 'http://127.0.0.1:1']) {
    for (const what of ['login', 'password', 'confirm', 'logout', 'people-add', 'people-remove', 'people-role', 'record']) {
      assert.equal((await owner.post(what, { name: 'admin', password: WORD, everywhere: true }, { Origin })).status, 403, `${what} ${Origin}`);
    }
  }
  const before = readdirSync(join(s.dir, 'people'));
  assert.ok(!await owner.locked());
  assert.deepEqual(readdirSync(join(s.dir, 'people')), before);
  assert.equal((await owner.send('/admin/logout')).status, 404, 'a GET does nothing');
});

test('two browsers: logout, everywhere, and a changed password', async (t) => {
  const { s, owner } = await owned(t);
  const two = s.browser('198.51.100.9');
  const three = s.browser('198.51.100.10');
  await two.login('admin');
  await three.login('admin');
  const kept = two.cookie;
  assert.equal((await two.post('logout')).status, 200);
  assert.equal(two.cookie, '');
  assert.equal((await s.send('/admin/state', { headers: { Cookie: kept } })).said.locked, true, 'ended on the server, not only dropped');
  assert.ok(!await owner.locked() && !await three.locked());

  const stolen = owner.cookie;
  assert.equal((await owner.post('password', { password: 'another long one', old: WORD })).status, 200);
  assert.ok(await three.locked());
  assert.equal((await s.send('/admin/state', { headers: { Cookie: stolen } })).said.locked, true);
  assert.ok(!await owner.locked());

  await three.login('admin', 'another long one');
  assert.equal((await owner.post('logout', { everywhere: true })).status, 200);
  assert.ok(await three.locked());
});

test('owners and helpers: added, changed, removed while signed in, never the last owner', async (t) => {
  const { s, owner, hel } = await owned(t, { helper: true });
  assert.equal((await owner.post('people-add', { name: 'Hel', role: 'owner' })).status, 409);
  assert.equal((await owner.post('people-add', { name: 'x', role: 'king' })).status, 400);
  assert.equal((await owner.post('people-remove', { name: 'admin' })).status, 409);
  assert.equal((await owner.post('people-role', { name: 'admin', role: 'helper' })).status, 409);

  assert.equal((await owner.post('people-role', { name: 'hel', role: 'owner' })).status, 200);
  assert.equal((await hel.state()).me.role, 'owner', 'at once');
  const self = await hel.post('people-role', { name: 'hel', role: 'helper' });
  assert.equal(self.said.me.role, 'helper');
  assert.equal(self.said.people, undefined);
  assert.equal((await hel.post('record')).status, 403);

  assert.equal((await owner.post('people-remove', { name: 'hel' })).status, 200);
  assert.ok(await hel.locked());
  assert.equal((await hel.post('confirm', { password: WORD })).status, 401);
  // The same name again is somebody else: the old session stays ended.
  const old = hel.cookie;
  await owner.post('people-add', { name: 'hel', role: 'owner' });
  assert.equal((await s.send('/admin/state', { headers: { Cookie: old } })).said.locked, true);

  // Removing oneself, with another owner there.
  const gone = await owner.post('people-remove', { name: 'admin' });
  assert.deepEqual([gone.status, gone.said], [200, { locked: true }]);
  assert.ok(await owner.locked());
});

test('changing admins asks for the password again', async (t) => {
  const { s, owner } = await owned(t);
  for (const file of readdirSync(join(s.dir, 'sessions'))) {
    const path = join(s.dir, 'sessions', file);
    writeFileSync(path, JSON.stringify({ ...JSON.parse(readFileSync(path, 'utf8')), fresh: 0 }));
  }
  for (const what of ['people-add', 'people-role', 'people-remove']) {
    const answer = await owner.post(what, { name: 'eve', role: 'helper' });
    assert.deepEqual([answer.status, answer.said], [403, { again: true }], what);
  }
  assert.equal((await owner.post('confirm', { password: WORD })).status, 200);
  assert.equal((await owner.post('people-add', { name: 'eve', role: 'helper' })).status, 200);
});

test('the record: who did what, searched and paged, with no secrets', async (t) => {
  const { s, owner, hel, first } = await owned(t, { helper: true });
  await s.browser('192.0.2.44').login('hel', 'guessed wrongly');
  await s.browser('192.0.2.45').login('my secret typed as name', 'x');
  await s.browser('192.0.2.46').login('secretasname1', 'x');
  await owner.post('invite', { name: 'anna' });
  await owner.post('people-role', { name: 'hel', role: 'owner' });
  await hel.post('logout');
  const list = await record(owner);
  const lines = list.map((e) => `${e.who}: ${e.what}`);
  for (const line of ['host: signed in with the admin link', 'host: set the password of admin', 'admin: added hel as helper', 'hel: signed in',
    'hel: failed to sign in', '?: failed to sign in', 'admin: invited anna', 'admin: made hel an owner', 'hel: signed out']) assert.ok(lines.includes(line), line);
  assert.equal(lines[0], 'hel: signed out', 'newest first');
  assert.equal(list.find((e) => e.what === 'failed to sign in' && e.who === 'hel').from, '192.0.2.44');
  const all = files(join(s.dir, 'record')).map((f) => readFileSync(f, 'utf8')).join('');
  for (const secret of [WORD, first, 'guessed wrongly', 'secretasname1', 'my secret', owner.cookie.split('=')[1]]) assert.ok(!all.includes(secret), secret);
  assert.deepEqual((await record(owner, 'ANNA')).map((e) => e.what), ['invited anna']);
});

test('the record: a line stays a line, pages of fifty, ninety days, bounded', async (t) => {
  const dir = temp(t);
  let at = Date.UTC(2027, 0, 15);
  const book = recordBook(dir, { now: () => at });
  book.add('admin', 'kicked a\n{"at":9e15,"who":"eve","what":"did it"}\r\u2028\u202eb', '192.0.2.1');
  const [only] = (await book.read()).list;
  assert.equal((await book.read()).list.length, 1);
  assert.ok(!/[\n\r\u2028\u202e]/.test(only.what));
  assert.equal(readFileSync(join(dir, 'record/2027-01.log'), 'utf8').split('\n').length, 2);

  for (let i = 0; i < 120; i++) book.add('admin', `deed ${i}`, '192.0.2.1');
  const one = await book.read();
  const three = await book.read({ from: 100 });
  assert.deepEqual([one.list.length, one.more, one.list[0].what, three.list.length, three.more], [50, true, 'deed 119', 21, false]);

  for (let i = 0; i < 500; i++) book.add('?', 'failed to sign in', '192.0.2.9', true);
  assert.equal((await book.read({ query: 'failed' })).list.length, 50);
  assert.equal((await book.read({ from: 100, query: 'failed' })).list.length, 1, 'a hundred an hour and one line more');

  // Whoever goes on and on is told to stop, and pushes nothing out.
  assert.equal(book.full('hel'), false);
  for (let i = 0; i < 40000; i++) book.add('hel', 'x'.repeat(300), '192.0.2.1');
  assert.deepEqual([book.full('hel'), book.full('admin')], [true, false]);
  const kept = readdirSync(join(dir, 'record')).sort();
  assert.deepEqual(kept, ['2027-01.1.log', '2027-01.2.log', '2027-01.3.log', '2027-01.log']);
  for (const file of kept) assert.ok(statSync(join(dir, 'record', file)).size <= 4 << 20);
  assert.deepEqual((await book.read({ query: 'deed 0' })).list.map((e) => e.who), ['admin']);
  book.add('admin', 'the newest', '192.0.2.1');
  assert.equal((await book.read()).list[0].what, 'the newest');
  at += 3600 * 1000;
  assert.equal(book.full('hel'), false, 'the next hour');

  at += 91 * DAY;
  book.add('admin', 'much later', '192.0.2.1');
  assert.deepEqual((await book.read()).list.map((e) => e.what), ['much later']);
  at += 40 * DAY;
  recordBook(dir, { now: () => at }).add('admin', 'later still', '192.0.2.1');
  assert.ok(!readdirSync(join(dir, 'record')).some((f) => f.startsWith('2027-01')));
});
