// The admin page's ladder (admin-ladder.mjs), against a stand-in for the realm's socket:
//   node --test web/admin-ladder.test.mjs
import assert from 'node:assert/strict';
import { mkdtempSync, readdirSync, rmSync } from 'node:fs';
import { createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { keeper } from './admin-backups.mjs';
import { ladderPart } from './admin-ladder.mjs';
import { END, entry } from './admin-tar.mjs';
import { NoSuchLetter, askRealm } from './realm-admin.mjs';

const TAR = Buffer.concat([entry('accounts/'), END]);

async function stand(t, answers = {}) {
  const dir = mkdtempSync(join(tmpdir(), 'd2ladder-'));
  const control = join(dir, 'realm.sock');
  const lines = [];
  const server = createServer((socket) => {
    socket.on('data', (d) => {
      const line = d.toString().trim();
      lines.push(line);
      const what = line.split(' ')[0];
      socket.end(answers[what] ?? (what === 'backup' ? TAR : what === 'season' ? '{"changing":false}' : '{}'));
    });
  });
  await new Promise((ok) => { server.listen(control, ok); });
  t.after(() => { server.close(); rmSync(dir, { recursive: true, force: true }); });
  const realm = async (...words) => {
    const said = await askRealm(control, ...words);
    return [said.error ? 400 : 200, said];
  };
  const ctx = { control, realm, dir, log: () => {} };
  const { posts } = ladderPart(ctx);
  // As admin.mjs has it: the backups part, which comes later, puts it there.
  ctx.backupNow = keeper({ dir, control }).make;
  return { dir, posts, lines };
}

test('who may do what', async (t) => {
  const { posts } = await stand(t);
  for (const name of ['ladder', 'season', 'seasons', 'season-standings']) assert.equal(posts[name].role, 'helper', name);
  for (const name of ['ladder-off', 'ladder-on', 'season-name', 'season-date', 'season-end']) {
    assert.equal(posts[name].role, undefined, name);
    assert.ok(posts[name].record, name);
  }
  assert.ok(posts['season-end'].again && posts['season-date'].again);
  assert.deepEqual(ladderPart({ control: '' }), {});
  // A letter the realm has not is never cut down to one it has: that would be another name.
  await assert.rejects(askRealm('/nowhere', 'ban', '\u0162\u016f\u0162'), NoSuchLetter);
});

test('what the page asks reaches the realm in order', async (t) => {
  const s = await stand(t);
  await s.posts.ladder.act({ kind: 0x24, class: 3, from: 50 });
  await s.posts.ladder.act({ kind: 'x', class: 'all', from: -4 });
  await s.posts['season-standings'].act({ id: 2, kind: 32, class: -1, from: 0 });
  await s.posts['ladder-off'].act({ name: 'Bad name\nkick anna' });
  await s.posts['season-date'].act({ date: 0 });
  assert.deepEqual(s.lines, ['ladder 36 3 50', 'ladder 0 -1 0', 'season-standings 2 32 -1 0', 'ladder-off Bad%20name%0Akick%20anna', 'season-date 0']);
});

test('a season ends only after a backup', async (t) => {
  const s = await stand(t);
  assert.equal((await s.posts['season-end'].act({ next: 'Season 2' }))[0], 200);
  assert.deepEqual(s.lines, ['season', 'backup', 'season-end Season%202']);
  const kept = readdirSync(join(s.dir, 'backups'));
  assert.equal(kept.length, 1);
  assert.match(kept[0], /-season-end\.tar$/);
});

test('no backup, no end', async (t) => {
  const s = await stand(t, { backup: TAR.subarray(0, 512) });
  assert.equal((await s.posts['season-end'].act({ next: 'Two' }))[0], 500);
  assert.ok(!s.lines.some((l) => l.startsWith('season-end')));
  assert.deepEqual(readdirSync(join(s.dir, 'backups')), []);
});

test('a name the game cannot show, or a season that is ending, is refused before anything', async (t) => {
  const s = await stand(t, { season: '{"changing":true}' });
  for (const next of ['', '   ', 'x'.repeat(31), '“curly”', 'two\nlines']) {
    assert.equal((await s.posts['season-end'].act({ next }))[0], 400, JSON.stringify(next));
    assert.equal((await s.posts['season-name'].act({ name: next }))[0], 400);
  }
  assert.deepEqual(s.lines, []);
  assert.equal((await s.posts['season-end'].act({ next: 'Two' }))[0], 400);
  assert.deepEqual(s.lines, ['season']);
});
