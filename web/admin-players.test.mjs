// What the admin page does with players (admin-realm.mjs): who may do it, what it asks the realm
// (a stand-in: OpenD2/Server/realm/test/players.mjs has the real one) and what goes on the record.
//   node --test web/admin-players.test.mjs
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { realmPart } from './admin-realm.mjs';
import { askRealm } from './realm-admin.mjs';

async function standIn(t, answers) {
  const dir = mkdtempSync(join(tmpdir(), 'd2players-'));
  const path = join(dir, 'realm.sock');
  const lines = [];
  const server = createServer((s) => {
    s.on('error', () => {});
    s.once('data', (d) => {
      const line = String(d).trim();
      lines.push(line);
      const answer = answers[line.split(' ')[0]] ?? '{}';
      s.end(typeof answer === 'function' ? answer(line) : answer);
    });
  });
  await new Promise((ok) => { server.listen(path, ok); });
  t.after(() => { server.close(); rmSync(dir, { recursive: true, force: true }); });
  const realm = async (...words) => {
    const said = await askRealm(path, ...words);
    return [said.error ? 400 : 200, said];
  };
  return { lines, posts: realmPart({ control: path, realm }).posts };
}

test('a helper may look and speak; deleting and restoring ask for the password again', async (t) => {
  const { posts } = await standIn(t, {});
  const helper = ['online', 'accounts', 'kick', 'ban', 'unban', 'reset', 'news', 'message', 'character', 'bin'];
  const again = ['delete', 'character-delete', 'bin-restore', 'bin-delete'];
  for (const [name, action] of Object.entries(posts)) {
    assert.equal(action.role === 'helper', helper.includes(name), `helpers and ${name}`);
    assert.equal(Boolean(action.again), again.includes(name), `the password again for ${name}`);
  }
  for (const name of [...again, 'character-delete', 'game-end', 'message', 'account-make']) assert.ok(posts[name].record, `${name} is recorded`);
});

test('what the realm is asked, word for word', async (t) => {
  let busy = 2;
  const r = await standIn(t, { 'character-delete': () => (busy-- > 0 ? '{"busy":true}' : '{}'), 'game-end': '{"error":"That game is over already."}' });
  await r.posts.character.act({ name: 'anna', character: 'Anna\nunban eve' });
  await r.posts.bin.act({ from: -5 });
  await r.posts.bin.act({ from: '50' });
  await r.posts['bin-restore'].act({ id: '17-0 x' });
  await r.posts['bin-delete'].act({});
  assert.deepEqual(await r.posts['game-end'].act({ game: 'my game' }), [400, { error: 'That game is over already.' }]);
  await r.posts.message.act({ text: '  Grüße 100%  ' });
  await r.posts['account-make'].act({ name: 'marta', password: 'a b' });
  assert.deepEqual(r.lines, ['character anna Anna%0Aunban%20eve', 'bin 0', 'bin 50', 'bin-restore 17-0%20x', 'bin-delete', 'game-end my%20game',
    'message Gr%FC%DFe%20100%25', 'account-make marta a%20b']);

  r.lines.length = 0;
  assert.deepEqual(await r.posts['character-delete'].act({ name: 'anna', character: 'Anna' }), [200, {}]);
  assert.equal(r.lines.filter((l) => l === 'character-delete anna Anna').length, 3, 'asked again while it leaves its game');
});

test('a message is one line the game can draw', async (t) => {
  const r = await standIn(t, {});
  for (const text of ['', '   ', 'two\nlines', 'x'.repeat(201), '“curly”', '🙂']) assert.equal((await r.posts.message.act({ text }))[0], 400, JSON.stringify(text));
  assert.deepEqual(await r.posts['account-make'].act({ name: 'marta', password: '€€€€' }), [400, { error: 'A password has letters, digits and signs, without spaces.' }]);
  assert.deepEqual(r.lines, []);
});

test('the record names whom and what, and never a password', async (t) => {
  const { posts } = await standIn(t, {});
  assert.equal(posts['account-make'].record({ name: 'marta', password: 'Secret-1' }, {}), 'made the account marta');
  assert.equal(posts['character-delete'].record({ name: 'anna', character: 'Annabel' }, {}), 'deleted the character Annabel of anna');
  assert.equal(posts['bin-restore'].record({ id: '17-0' }, { account: 'anna', name: '' }), 'brought back the account anna');
  assert.equal(posts['bin-delete'].record({ id: '17-0' }, { account: 'anna', name: 'Annabel' }), 'deleted for good the character Annabel of anna');
});
