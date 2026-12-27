// The admin page's chat channels (admin-channels.mjs), with a stand-in for the realm, whose own
// test is OpenD2/Server/realm/test/channels.mjs:
//   node --test web/admin-channels.test.mjs
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { channelsPart } from './admin-channels.mjs';
import { askRealm } from './realm-admin.mjs';

async function realm(t) {
  const dir = mkdtempSync(join(tmpdir(), 'd2chan-'));
  const path = join(dir, 'realm.sock');
  const lines = [];
  const server = createServer((s) => {
    s.on('error', () => {});
    s.once('data', (d) => { lines.push(String(d)); s.end(String(d) === 'channels\n' ? '{"arrival":"Diablo II","channels":[]}' : '{}'); });
  });
  await new Promise((ok) => { server.listen(path, ok); });
  const close = () => new Promise((ok) => server.close(ok));
  t.after(() => { server.close(); rmSync(dir, { recursive: true, force: true }); });
  const ask = async (...words) => [200, await askRealm(path, ...words)];
  return { lines, close, part: channelsPart({ control: path, realm: ask }) };
}

test('without a realm of this server’s own there is no tab', () => {
  const part = channelsPart({ control: '' });
  assert.deepEqual(part.state(), { chat: false });
  assert.equal(part.posts, undefined);
});

test('what a helper may do, and what only an owner', async (t) => {
  const { part } = await realm(t);
  assert.deepEqual(part.state(), { chat: true });
  const helpers = Object.keys(part.posts).filter((n) => part.posts[n].role === 'helper').sort();
  assert.deepEqual(helpers, ['channel-move', 'channel-throw', 'channel-unban', 'channels', 'silence']);
  const others = Object.keys(part.posts).filter((n) => part.posts[n].role !== 'helper').sort();
  assert.deepEqual(others, ['channel-arrival', 'channel-close', 'channel-open', 'chat-helper']);
  // Whatever changes something is written down.
  for (const [name, action] of Object.entries(part.posts)) assert.equal(Boolean(action.record), name !== 'channels', name);
});

test('the words the realm is sent', async (t) => {
  const r = await realm(t);
  const post = (name, asked) => r.part.posts[name].act(asked);
  assert.deepEqual(await post('channels', {}), [200, { arrival: 'Diablo II', channels: [] }]);
  await post('channel-move', { name: 'anna', to: ' Town square ' });
  await post('channel-throw', { name: 'anna\nchat-helper eve 1' });
  await post('channel-close', { channel: 'Trädgård' });
  await post('channel-open', { channel: 'den' });
  await post('channel-arrival', { channel: 'den' });
  await post('channel-unban', { channel: 'den', name: 'bert' });
  await post('silence', { name: 'bert', minutes: 15 });
  await post('silence', { name: 'bert', minutes: 0 });
  await post('chat-helper', { name: 'anna', on: true });
  await post('chat-helper', { name: 'anna', on: false });
  assert.deepEqual(r.lines.slice(1), ['channel-move anna Town%20square\n', 'channel-throw anna%0Achat-helper%20eve%201\n', 'channel-close Tr%E4dg%E5rd\n',
    'channel-open den\n', 'channel-arrival den\n', 'channel-unban den bert\n', 'silence bert 15\n', 'silence bert 0\n', 'chat-helper anna 1\n', 'chat-helper anna 0\n']);
  await r.close();
  assert.deepEqual(await post('channels', {}), [200, { away: true }]);
});

test('what is no channel and no time is not passed on', async (t) => {
  const r = await realm(t);
  const post = async (name, asked) => (await r.part.posts[name].act(asked))[0];
  for (const channel of [undefined, '', '   ', 'x'.repeat(32), 'a\nb', 'a\tb', '“curly”', '🙂']) {
    for (const name of ['channel-close', 'channel-open', 'channel-arrival']) assert.equal(await post(name, { channel }), 400, `${name} ${JSON.stringify(channel)}`);
    assert.equal(await post('channel-move', { name: 'anna', to: channel }), 400);
    assert.equal(await post('channel-unban', { name: 'anna', channel }), 400);
  }
  for (const minutes of [undefined, -1, 1.5, 43201, 'ten', Infinity]) assert.equal(await post('silence', { name: 'anna', minutes }), 400, String(minutes));
  assert.deepEqual(r.lines, []);
  assert.equal(r.part.posts.silence.record({ name: 'anna', minutes: '5' }), 'silenced anna for 5 minutes');
  assert.equal(r.part.posts.silence.record({ name: 'anna', minutes: 0 }), 'ended the silence of anna');
});
