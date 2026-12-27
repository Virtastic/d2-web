// The "Realm" tab's requests (admin-rules.mjs, and the ban of admin-realm.mjs), against a stand-in
// for the realm's socket. The realm's own side: OpenD2/Server/realm/test/rules.mjs.
//   node --test web/admin-rules.test.mjs
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { realmPart } from './admin-realm.mjs';
import { rulesPart } from './admin-rules.mjs';
import { askRealm } from './realm-admin.mjs';

async function parts(t, answer = '{}') {
  const dir = mkdtempSync(join(tmpdir(), 'd2rules-'));
  const control = join(dir, 'realm.sock');
  const lines = [];
  const server = createServer((s) => { s.once('data', (d) => { lines.push(String(d)); s.end(answer); }); });
  await new Promise((ok) => { server.listen(control, ok); });
  t.after(() => { server.close(); rmSync(dir, { recursive: true, force: true }); });
  const realm = async (...words) => {
    const said = await askRealm(control, ...words);
    return [said.error ? 400 : 200, said];
  };
  const ctx = { control, realm };
  return { lines, rules: rulesPart(ctx).posts, people: realmPart(ctx).posts };
}

test('the rules go to the realm as pairs, and only those there are', async (t) => {
  const { lines, rules } = await parts(t);
  assert.deepEqual(await rules['rules-set'].act({ name: "Tom's Realm", 'max-games': 3, description: '' }), [200, {}]);
  assert.equal(lines.at(-1), 'rules-set name Tom%27s%20Realm max-games 3 description \n');
  for (const bad of [{}, { other: '1' }, { name: ['x'] }, { description: 'curly ’ quote' }, { 'max-games': null }]) {
    assert.equal((await rules['rules-set'].act(bad))[0], 400, JSON.stringify(bad));
  }
  assert.equal(lines.length, 1);
  assert.match(rules['rules-set'].record({ name: 'hall' }), /name hall/);
});

test('bans, addresses and numbers are asked for; a helper may see and lift bans', async (t) => {
  const { lines, rules } = await parts(t);
  await rules.bans.act({});
  await rules.numbers.act({});
  await rules.rules.act({});
  await rules['address-unban'].act({ address: '192.0.2.7\nunban anna' });
  assert.deepEqual(lines, ['bans\n', 'numbers\n', 'rules\n', 'address-unban 192.0.2.7%0Aunban%20anna\n']);
  assert.deepEqual(Object.keys(rules).filter((k) => rules[k].role === 'helper'), ['bans', 'address-unban']);
});

test('a ban with a time and a reason, and the old one without', async (t) => {
  const { lines, people } = await parts(t, '{"address":false}');
  await people.ban.act({ name: 'bob', address: false, minutes: 60, reason: ' rude words ' });
  await people.ban.act({ name: 'bob', address: true, minutes: 0, reason: 'why' });
  await people.ban.act({ name: 'bob', address: true });
  await people.ban.act({ name: 'bob', address: false, minutes: -5 });
  assert.deepEqual(lines, ['ban bob 0 60 rude%20words\n', 'ban bob 1 0 why\n', 'ban bob 1\n', 'ban bob 0\n']);
  assert.equal((await people.ban.act({ name: 'bob', reason: '😀' }))[0], 400);
});

test('without a realm there is nothing', () => {
  assert.deepEqual(rulesPart({ control: '' }), {});
});
