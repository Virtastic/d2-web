// The server's backups (admin-backups.mjs): what is in one, how long each is kept, putting one back
// and files somebody else made. With the realm: OpenD2/Server/realm/test/restore.mjs.
//   node --test web/admin-backups.test.mjs
import assert from 'node:assert/strict';
import { existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { createServer, request } from 'node:http';
import { tmpdir } from 'node:os';
import { dirname, join } from 'node:path';
import { test } from 'node:test';
import { invite, makeAdmin, uninvite } from './access.mjs';
import { keeper } from './admin-backups.mjs';
import { END, entries, entry } from './admin-tar.mjs';
import { adminPages } from './admin.mjs';
import { savesPages } from './saves-store.mjs';
import { stash } from './stash-stand-in.mjs';

const DAY = 24 * 3600 * 1000;
const PLAYER = 'ab'.repeat(16);
const KEY = 'c0'.repeat(32);
const temp = (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'd2backup-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  return dir;
};
const write = (dir, path, content) => {
  mkdirSync(dirname(join(dir, path)), { recursive: true });
  writeFileSync(join(dir, path), content);
};
// Every file below a folder: path -> content.
const files = (dir) => Object.fromEntries((existsSync(dir) ? readdirSync(dir, { recursive: true, withFileTypes: true }) : [])
  .filter((f) => f.isFile()).map((f) => join(f.parentPath, f.name)).sort().map((f) => [f.slice(dir.length + 1), readFileSync(f, 'latin1')]));
const kept = (dir) => Object.fromEntries(Object.entries(files(dir)).filter(([name]) => /^(saves|invites|used)\//.test(name)));
const inside = async (path) => { const names = []; for await (const e of entries(path)) names.push(e.name); return names; };

// An access folder with a bit of everything.
function server(t, options = {}) {
  const dir = temp(t);
  invite(dir, 'anna');
  write(dir, 'used/anna', '2026-01-01T00:00:00.000Z');
  write(dir, 'settings.json', '{"D2_ACCESS":{"value":"invited","at":1}}');
  write(dir, `saves/${PLAYER}/who.json`, '{"name":"anna"}');
  write(dir, `saves/${PLAYER}/Hero.d2s`, 'the hero as she was');
  write(dir, 'key', KEY);
  for (const secret of ['admin', 'people/admin.json', 'sessions/one', 'record/2026-12.log']) write(dir, secret, `secret ${secret}`);
  const characters = savesPages({ dir: join(dir, 'saves'), accessDir: dir, send: () => {} });
  const clock = { at: Date.parse('2026-03-02T12:00:00Z') };
  const backups = keeper({ dir, characters, now: () => clock.at, ...options });
  const file = (name) => join(dir, 'backups', name);
  return { dir, characters, clock, backups, file };
}

test('a backup: invitations, settings and characters, and nothing that lets anybody in as admin', async (t) => {
  const s = server(t);
  const name = await s.backups.make();
  assert.match(name, /^2026-03-02T12-00-00\.000Z-manual\.tar$/);
  const names = await inside(s.file(name));
  assert.deepEqual(names.filter((n) => !n.endsWith('/')).sort(),
    ['access/invites/anna', 'access/settings.json', 'access/used/anna', `saves/${PLAYER}/Hero.d2s`, `saves/${PLAYER}/who.json`]);
  assert.ok(!readFileSync(s.file(name)).includes('secret ') && !readFileSync(s.file(name)).includes(KEY));
  const [a, b] = await Promise.all([s.backups.make(), s.backups.make()]);
  assert.notEqual(a, b);
  assert.equal(s.backups.list().length, 3);
  assert.deepEqual(readdirSync(join(s.dir, 'backups')).filter((n) => n.startsWith('.')), []);
});

test('one a day by itself; 7 daily and 4 weekly are kept, the others 30 days', async (t) => {
  const s = server(t);
  const byHand = await s.backups.make('manual');
  await s.backups.make('season-end');
  for (let hour = 0; hour < 90 * 24; hour += 6) {
    await s.backups.tick();
    s.clock.at += 6 * 3600 * 1000;
  }
  const list = s.backups.list();
  assert.ok(list.every((b) => b.why === 'daily'), 'the old ones by hand are gone');
  assert.ok(!list.some((b) => b.name === byHand));
  assert.equal(list.length, 11);
  const ages = list.map((b) => Math.floor((s.clock.at - b.time) / DAY));
  assert.deepEqual(ages.slice(0, 7), [0, 1, 2, 3, 4, 5, 6].map((n) => ages[0] + n), 'the last seven days');
  for (let i = 7; i < 11; i++) assert.ok(ages[i] - ages[i - 1] <= 7 && ages[i] > ages[i - 1], `weekly: ${ages}`);
  assert.ok(ages[10] >= 28 && ages[10] <= 36, `four weeks before those: ${ages}`);
  assert.equal(new Set(list.slice(8).map((b) => new Date(b.time).getUTCDay())).size, 1, 'the same day of each week');
});

test('the newest is kept however old, and the page warns once it is two days old', async (t) => {
  const s = server(t);
  assert.equal(s.backups.state().stale, false);
  await s.backups.make();
  s.clock.at += 2 * DAY - 1000;
  assert.equal(s.backups.state().stale, false);
  s.clock.at += 2000;
  assert.equal(s.backups.state().stale, true);
  s.clock.at += 100 * DAY;
  await s.backups.make('uploaded');
  assert.equal(s.backups.list().length, 2);
});

test('a realm that is away: no half backup, no noise, another try later', async (t) => {
  const lines = [];
  const s = server(t, { control: join(tmpdir(), 'no-such-realm.sock'), log: (l) => lines.push(l) });
  await s.backups.tick();
  await s.backups.tick();
  assert.deepEqual(s.backups.list(), []);
  assert.deepEqual(readdirSync(join(s.dir, 'backups')), []);
  assert.equal(lines.length, 1);
  assert.match(s.backups.state().failed, /did not answer/);
  assert.equal(s.backups.state().stale, true);
  await assert.rejects(s.backups.restore('nothing.tar', 'all'), /no such backup/);
});

test('restore: everything or the characters, what was there backed up first, admins untouched', async (t) => {
  const s = server(t);
  const name = await s.backups.make();
  const then = kept(s.dir);
  write(s.dir, `saves/${PLAYER}/Hero.d2s`, 'the hero later on, who has grown');
  write(s.dir, `saves/${PLAYER}/Other.d2s`, 'another');
  uninvite(s.dir, 'anna');
  invite(s.dir, 'bob');
  write(s.dir, 'settings.json', '{"D2_ACCESS":{"value":"open","at":2}}');
  write(s.dir, 'people/admin.json', 'a new password');
  const now = kept(s.dir);

  s.clock.at += 1000;
  await s.backups.restore(name, 'characters');
  assert.equal(readFileSync(join(s.dir, `saves/${PLAYER}/Hero.d2s`), 'utf8'), 'the hero as she was');
  assert.deepEqual(Object.keys(files(join(s.dir, 'saves'))), [`${PLAYER}/Hero.d2s`, `${PLAYER}/who.json`]);
  assert.ok(existsSync(join(s.dir, 'invites/bob')), 'invitations are not the characters');
  assert.equal(s.characters.kept().characters, 1);
  const before = s.backups.list().find((b) => b.why === 'before-restore');
  assert.ok((await inside(s.file(before.name))).includes(`saves/${PLAYER}/Other.d2s`));

  const asked = [];
  const host = { state: () => ({ assets: 'hosted', access: 'open', saves: 'server' }), apply: async (c) => asked.push(c) };
  await s.backups.restore(name, 'all', '', host);
  assert.deepEqual(kept(s.dir), then);
  assert.deepEqual(asked, [{ D2_ACCESS: 'invited' }]);
  assert.deepEqual(await s.backups.look(name), { invites: [], replaced: [] }, 'every invitation in it works already');

  // One that would let in more people than now does not: only the page's Settings do.
  write(s.dir, 'settings.json', '{"D2_ACCESS":{"value":"open","at":2},"D2_ASSETS":{"value":"hosted","at":2},"D2_SAVES":{"value":"browser","at":2}}');
  invite(s.dir, 'mallory');
  const wide = await s.backups.make();
  uninvite(s.dir, 'mallory');
  uninvite(s.dir, 'anna');
  invite(s.dir, 'anna');
  assert.deepEqual(await s.backups.look(wide), { invites: ['mallory'], replaced: ['anna'] }, 'one that is gone, and one with another link now');
  asked.length = 0;
  const notes = await s.backups.restore(wide, 'all', '', { ...host, state: () => ({ assets: 'own', access: 'invited', saves: 'server' }) });
  assert.deepEqual(asked, [{ D2_SAVES: 'browser' }]);
  assert.equal(notes.length, 2);
  assert.match(notes.join(' '), /bring their own.*only the invited/);
  await s.backups.restore(name, 'all', '', host);
  assert.equal(readFileSync(join(s.dir, 'people/admin.json'), 'utf8'), 'a new password');
  assert.equal(readFileSync(join(s.dir, 'key'), 'utf8'), KEY);
  assert.deepEqual(['restore-new', 'restore-old', 'restore.swap'].filter((n) => existsSync(join(s.dir, n))), []);
  assert.notDeepEqual(then, now);
  await assert.rejects(s.backups.restore(name, 'account', 'anna'), /no Battle\.net accounts/);
  await assert.rejects(s.backups.restore('../key', 'all'), /no such backup/);
});

test('stash files are backed up and restored with their characters; a damaged one is never taken', async (t) => {
  const s = server(t);
  const own = stash('Hero.d2x', 'of then');
  const shared = stash('_LOD_SharedStashSave.sss', 'of then', 80, 0x4000);  // larger than a character may be
  write(s.dir, `saves/${PLAYER}/Hero.d2x`, own);
  write(s.dir, `saves/${PLAYER}/_LOD_SharedStashSave.sss`, shared);
  const name = await s.backups.make();
  const then = kept(s.dir);
  write(s.dir, `saves/${PLAYER}/Hero.d2x`, stash('Hero.d2x', 'later'));
  write(s.dir, `saves/${PLAYER}/_LOD_HC_SharedStashSave.sss`, stash('_LOD_HC_SharedStashSave.sss', 'later'));
  rmSync(join(s.dir, `saves/${PLAYER}/_LOD_SharedStashSave.sss`));
  s.clock.at += 1000;
  await s.backups.restore(name, 'characters');
  assert.deepEqual(kept(s.dir), then);

  const tar = (file, content) => Buffer.concat([entry('saves/'), entry(`saves/${PLAYER}/`), entry(`saves/${PLAYER}/${file}`, content), END]);
  const sent = (content) => s.backups.upload([content], 0, content.length);
  assert.equal((await sent(tar('Hero.d2x', own)))[0], 200);
  for (const [file, content] of [['Hero.d2x', own.subarray(0, 30)], ['_LOD_SharedStashSave.sss', own]]) {
    const [code, said] = await sent(tar(file, content));
    assert.equal(code, 400);
    assert.match(said.error, /damaged/);
  }
  assert.equal((await sent(tar('Hero.d2x.new', own)))[0], 400);
  assert.equal((await sent(tar('Hero.d2s', Buffer.alloc(20000))))[0], 400, 'a character stays small');
  assert.deepEqual(kept(s.dir), then);
});

test('a crash in the middle of the swap is finished at the next start', (t) => {
  for (const moved of [0, 1]) {
    const dir = temp(t);
    write(dir, 'restore-new/saves/new', 'new');
    write(dir, 'restore-new/invites/new', 'new');
    write(dir, 'restore.swap', '["saves","invites"]');
    mkdirSync(join(dir, 'restore-old'));
    if (moved) { write(dir, 'restore-old/saves/old', 'old'); mkdirSync(join(dir, 'saves')); } else write(dir, 'saves/old', 'old');
    write(dir, 'invites/old', 'old');
    keeper({ dir });
    assert.deepEqual(files(dir), { 'invites/new': 'new', 'saves/new': 'new' }, `${moved}`);
  }
});

// The admin page on a port of its own, as admin-people.test.mjs has it.
async function page(t) {
  const s = server(t);
  const pages = adminPages({ dir: s.dir, fronts: [], log: () => {}, host: { state: () => ({ assets: 'hosted', access: 'open', saves: 'server' }), apply: async () => {} },
    characters: s.characters, send: (req, res, code, type, body, headers) => { res.writeHead(code, { 'Content-Type': type, ...headers }); res.end(body); } });
  const http = createServer(async (req, res) => { if (!await pages(req, res, new URL(req.url, 'http://x').pathname)) res.writeHead(404).end(); });
  await new Promise((ok) => { http.listen(0, '127.0.0.1', ok); });
  t.after(() => { http.close(); http.closeAllConnections(); });
  const send = (path, { method = 'GET', cookie = '', body } = {}) => new Promise((done, fail) => {
    const req = request({ host: '127.0.0.1', port: http.address().port, path, method, headers: cookie ? { Cookie: cookie } : {}, agent: false }, (res) => {
      const parts = [];
      res.on('data', (c) => parts.push(c));
      res.on('end', () => {
        const bytes = Buffer.concat(parts);
        let said = null;
        try { said = JSON.parse(bytes); } catch { /* not JSON */ }
        done({ status: res.statusCode, headers: res.headers, bytes, said });
      });
    });
    req.on('error', fail);
    req.end(body);
  });
  const post = (cookie, what, asked = {}) => send(`/admin/${what}`, { method: 'POST', cookie, body: JSON.stringify(asked) });
  const signIn = async (answer) => (await answer).headers['set-cookie'][0].split(';')[0];
  const owner = await signIn(send('/admin/enter', { method: 'POST', body: makeAdmin(s.dir) }));
  const upload = async (cookie, content, piece = content.length) => {
    let said;
    for (let at = 0; at < content.length; at += piece) {
      said = await send(`/admin/backup-upload?at=${at}&size=${content.length}`, { method: 'PUT', cookie, body: content.subarray(at, at + piece) });
      if (said.status !== 200) break;
    }
    return said;
  };
  return { ...s, send, post, owner, upload, signIn };
}

test('the page: back up, download, send in, restore, delete', async (t) => {
  const s = await page(t);
  const made = await s.post(s.owner, 'backup-now');
  assert.equal(made.status, 200);
  const [backup] = made.said.backups.list;
  const got = await s.send(`/admin/backup-download/${backup.name}`, { cookie: s.owner });
  assert.equal(got.status, 200);
  assert.match(got.headers['content-disposition'], /attachment; filename="opend2-backup-/);
  assert.equal(got.bytes.length, backup.size);
  assert.equal((await s.send('/admin/backup-download/..%2fkey', { cookie: s.owner })).status, 404);
  // Today's characters alone, as before.
  const characters = await s.send('/admin/characters', { cookie: s.owner });
  assert.equal(characters.status, 200);

  for (const [content, piece] of [[got.bytes, 1000], [characters.bytes, characters.bytes.length]]) {
    write(s.dir, `saves/${PLAYER}/Hero.d2s`, 'changed');
    const sent = await s.upload(s.owner, content, piece);
    assert.equal(sent.status, 200, JSON.stringify(sent.said));
    assert.match(sent.said.name, /-uploaded\.tar$/);
    const restored = await s.post(s.owner, 'backup-restore', { name: sent.said.name, what: 'characters' });
    assert.equal(restored.status, 200, JSON.stringify(restored.said));
    assert.equal(readFileSync(join(s.dir, `saves/${PLAYER}/Hero.d2s`), 'utf8'), 'the hero as she was');
  }
  const gone = await s.post(s.owner, 'backup-delete', { name: backup.name });
  assert.ok(!gone.said.backups.list.some((b) => b.name === backup.name));
});

test('a file somebody else made changes nothing', async (t) => {
  const s = await page(t);
  const before = files(s.dir);
  const whole = (...list) => Buffer.concat([...list, END]);
  const folders = [entry('access/'), entry('access/invites/'), entry('saves/')];
  const bend = (buffer, at, text) => {
    const copy = Buffer.from(buffer);
    copy.write(text, at, 'latin1');
    copy.fill(' ', 148, 156);
    copy.write(`${copy.subarray(0, 512).reduce((a, b) => a + b, 0).toString(8).padStart(6, '0')}\0 `, 148, 'latin1');
    return copy;
  };
  const invited = (content) => entry('access/invites/eve', Buffer.from(content));
  const bad = {
    'the key': whole(...folders, entry('access/key', Buffer.from('mine'))),
    'an admin': whole(...folders, entry('access/admin', Buffer.from('{}'))),
    'a person': whole(...folders, entry('access/people/eve.json', Buffer.from('{}'))),
    'a session': whole(...folders, entry('access/sessions/eve', Buffer.from('{}'))),
    'a way up': whole(...folders, entry('access/invites/../../key', Buffer.from('x'))),
    'a way up from the top': whole(...folders, entry('saves/../key', Buffer.from('x'))),
    'an absolute path': whole(...folders, entry('/tmp/x', Buffer.from('x'))),
    'a link': whole(...folders, bend(entry('access/invites/eve'), 156, '2')),
    'a huge size': whole(...folders, bend(invited('{}'), 124, '77777777777')),
    'no invitation': whole(...folders, invited('{}')),
    'a program among the characters': whole(...folders, entry(`saves/${PLAYER}/run.sh`, Buffer.from('x'))),
    'a player of no such name': whole(...folders, entry('saves/eve/Hero.d2s', Buffer.from('x'))),
    'nested': whole(...folders, entry(`saves/${PLAYER}/a/b.d2s`, Buffer.from('x'))),
    'a part of its own': whole(...folders, entry('other/', Buffer.alloc(0))),
    'cut short': whole(...folders, invited('x'.repeat(100))).subarray(0, 2100),
    'no end': Buffer.concat(folders),
    'empty': END,
    'not a tar': Buffer.alloc(4096, 'z'),
  };
  for (const [what, content] of Object.entries(bad)) {
    const sent = await s.upload(s.owner, content);
    assert.equal(sent.status, 400, `${what}: ${JSON.stringify(sent.said)}`);
    // The same from the list, where somebody put it there.
    write(s.dir, 'backups/2026-01-01T00-00-00.000Z-manual.tar', content);
    assert.equal((await s.post(s.owner, 'backup-restore', { name: '2026-01-01T00-00-00.000Z-manual.tar', what: 'all' })).status, 409, what);
  }
  assert.equal((await s.send(`/admin/backup-upload?at=0&size=${2 ** 31}`, { method: 'PUT', cookie: s.owner, body: 'x' })).status, 413);
  assert.equal((await s.send('/admin/backup-upload?at=512&size=4096', { method: 'PUT', cookie: s.owner, body: 'x' })).status, 409);
  rmSync(join(s.dir, 'backups'), { recursive: true });
  const after = files(s.dir);
  for (const name of Object.keys(after)) if (name.startsWith('record/') || name.startsWith('sessions/')) delete after[name];
  for (const name of Object.keys(before)) if (name.startsWith('record/') || name.startsWith('sessions/')) delete before[name];
  assert.deepEqual(after, before);
});

test('a helper gets none of it, and restoring and deleting want the password again', async (t) => {
  // The sign-in takes its clock when it is made.
  const realNow = Date.now;
  let later = 0;
  Date.now = () => realNow() + later;
  t.after(() => { Date.now = realNow; });
  const s = await page(t);
  const set = await s.post(s.owner, 'password', { password: 'correct horse battery' });
  const mine = set.headers['set-cookie']?.[0].split(';')[0] ?? s.owner;
  const added = await s.post(mine, 'people-add', { name: 'hel', role: 'helper' });
  assert.equal(added.status, 200, JSON.stringify(added.said));
  const helper = await s.signIn(s.post('', 'login', { name: 'hel', password: added.said.password }));
  for (const what of ['backup-now', 'backup-delete', 'backup-restore']) assert.equal((await s.post(helper, what)).status, 403, what);
  assert.equal((await s.send('/admin/backup-upload?at=0&size=512', { method: 'PUT', cookie: helper, body: 'x' })).status, 403);
  assert.equal((await s.send('/admin/backup-download/x', { cookie: helper })).status, 403);
  assert.equal((await s.send('/admin/state', { cookie: helper })).said.backups, undefined);
  assert.equal((await s.send('/admin/backup-download/x')).status, 401);
  // Signed in with the password, a session is not fresh for what cannot be undone for ever.
  const owner = await s.signIn(s.post('', 'login', { name: 'admin', password: 'correct horse battery' }));
  later = 3600 * 1000;
  for (const what of ['backup-delete', 'backup-restore']) {
    const answer = await s.post(owner, what, { name: 'x' });
    assert.deepEqual([answer.status, answer.said.again], [403, true], what);
  }
});
