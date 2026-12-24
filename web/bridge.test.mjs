// web/bridge.mjs against hostile and awkward peers, on loopback:  node --test web/bridge.test.mjs
import assert from 'node:assert/strict';
import { createServer as httpServer } from 'node:http';
import { connect, createServer as tcpServer } from 'node:net';
import { test } from 'node:test';
import { bridge, network } from './bridge.mjs';

const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const listen = (server) => new Promise((ok) => { server.listen(0, '127.0.0.1', () => ok(server.address().port)); });

async function setup(t, onGame, options) {
  const seen = { bytes: [], sockets: [], log: [] };
  const game = tcpServer((s) => {
    seen.sockets.push(s);
    s.on('error', () => {});
    s.on('data', (d) => seen.bytes.push(d));
    onGame?.(s);
  });
  const http = httpServer((q, r) => r.end('ok'));
  const gamePort = await listen(game);
  bridge(http, { 4000: `127.0.0.1:${gamePort}` }, (line) => seen.log.push(line), options);
  const port = await listen(http);
  const clients = [];
  t.after(() => {
    for (const s of [...clients, ...seen.sockets]) s.destroy();
    game.close();
    http.close();
  });
  seen.open = async (headers = '') => {
    const c = connect(port, '127.0.0.1');
    clients.push(c);
    c.on('error', () => {});
    c.write(`GET /net/4000 HTTP/1.1\r\nHost: x\r\nConnection: Upgrade\r\nUpgrade: websocket\r\n` +
      `Sec-WebSocket-Version: 13\r\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\r\n${headers}\r\n`);
    const reply = await new Promise((ok) => { c.once('data', (d) => ok(String(d))); c.once('close', () => ok('')); });
    return { c, reply };
  };
  seen.alive = async () => assert.equal(await (await fetch(`http://127.0.0.1:${port}/`)).text(), 'ok');
  return seen;
}

function masked(payload) {
  const mask = [1, 2, 3, 4];
  const head = payload.length < 126 ? [0x82, 0x80 | payload.length] : [0x82, 0xfe, payload.length >> 8, payload.length & 0xff];
  return Buffer.from([...head, ...mask, ...payload.map((b, i) => b ^ mask[i & 3])]);
}

const gone = (socket) => Promise.race([new Promise((ok) => { socket.once('close', () => ok(true)); }), sleep(2000).then(() => false)]);

test('a null, malformed or foreign Origin is refused and the server lives', async (t) => {
  const s = await setup(t);
  for (const origin of ['null', '::::', '', 'http://elsewhere']) {
    const { reply } = await s.open(`Origin: ${origin}\r\n`);
    assert.match(reply, /^HTTP\/1\.1 404/, `Origin "${origin}"`);
  }
  assert.match((await s.open('Origin: http://x\r\n')).reply, /^HTTP\/1\.1 101/);
  await s.alive();
});

test('a peer that resets a refused upgrade does not take the server down', async (t) => {
  const s = await setup(t);
  for (let i = 0; i < 50; i++) {
    const { c } = await s.open('Origin: null\r\n');
    c.resetAndDestroy();
  }
  await sleep(200);
  await s.alive();
});

test('a reader that stops is held back, then closed', async (t) => {
  let sent = 0;
  const flood = (socket) => {
    const block = Buffer.alloc(65536);
    const go = () => { while (sent < 1024 && !socket.destroyed) { sent++; if (!socket.write(block)) return socket.once('drain', go); } };
    go();
  };
  const s = await setup(t, flood, { stallMs: 800 });
  const { c } = await s.open();
  c.pause();
  await sleep(400);
  assert.ok(sent < 512, `the game side kept being read: ${sent} blocks of 64 KB`);
  await sleep(1200);
  assert.ok(s.log.some((line) => line.includes('stalled')), s.log.join('\n'));
  s.sockets[0].resume();
  await sleep(200);
  assert.ok(s.sockets[0].destroyed || s.sockets[0].readableEnded, 'the game side is still open');
  await s.alive();
});

test('a game server that stops reading holds back the browser, then both are closed', async (t) => {
  const s = await setup(t, (socket) => socket.pause(), { stallMs: 800 });
  const { c } = await s.open();
  const message = masked(Buffer.alloc(60000));
  let sent = 0;
  const go = () => { while (sent < 1000 && !c.destroyed) { sent++; if (!c.write(message)) return c.once('drain', go); } };
  go();
  await sleep(400);
  assert.ok(sent < 1000, 'the browser side kept being read');
  assert.ok(await gone(c));
  await s.alive();
});

test('a frame split across chunks, and two in one, arrive as their bytes', async (t) => {
  const s = await setup(t);
  const { c } = await s.open();
  const first = masked(Buffer.from('a'.repeat(300)));
  for (const piece of [first.subarray(0, 1), first.subarray(1, 3), first.subarray(3, 9), first.subarray(9)]) {
    c.write(piece);
    await sleep(20);
  }
  c.write(Buffer.concat([masked(Buffer.from('bc')), masked(Buffer.from('d'))]));
  await sleep(100);
  assert.equal(String(Buffer.concat(s.bytes)), `${'a'.repeat(300)}bcd`);
});

for (const [name, bad] of [
  ['an oversized frame', Buffer.from([0x82, 0xff, 0, 0, 0, 0, 0x40, 0, 0, 0])],
  ['an unmasked frame', Buffer.from([0x82, 0x02, 0x68, 0x69])],
]) {
  test(`${name} closes the connection and passes nothing on`, async (t) => {
    const s = await setup(t);
    const { c } = await s.open();
    c.resume();
    c.write(bad);
    assert.ok(await gone(c));
    assert.equal(s.bytes.length, 0);
    await s.alive();
  });
}

// What the game side got from one connection that sent "hi" with these request headers.
async function arrived(t, options, headers = '') {
  const s = await setup(t, undefined, options);
  const { c, reply } = await s.open(headers);
  if (reply.startsWith('HTTP/1.1 101')) c.write(masked(Buffer.from('hi')));
  await sleep(100);
  return String(Buffer.concat(s.bytes));
}

test('a proxy port gets the player\'s address first, and no other port does', async (t) => {
  assert.equal(await arrived(t), 'hi');
  assert.match(await arrived(t, { proxyPorts: [4000] }), /^PROXY TCP4 127\.0\.0\.1 127\.0\.0\.1 \d+ \d+\r\nhi$/);
});

test('X-Forwarded-For is read only from a named front', async (t) => {
  const header = 'X-Forwarded-For: 198.51.100.9, 192.0.2.7\r\n';
  assert.match(await arrived(t, { proxyPorts: [4000] }, header), /^PROXY TCP4 127\.0\.0\.1 /);
  assert.match(await arrived(t, { proxyPorts: [4000], fronts: ['198.51.100.1'] }, header), /^PROXY TCP4 127\.0\.0\.1 /);
  assert.match(await arrived(t, { proxyPorts: [4000], fronts: ['127.0.0.1'] }, header), /^PROXY TCP4 192\.0\.2\.7 /);
  assert.match(await arrived(t, { proxyPorts: [4000], fronts: ['127.0.0.1'] }, 'X-Forwarded-For: x\r\nX-Other: 1\r\n'), /^PROXY TCP4 127\.0\.0\.1 /);
  assert.match(await arrived(t, { proxyPorts: [4000], fronts: ['127.0.0.1'] }, 'X-Forwarded-For: 2001:db8::5\r\n'), /^PROXY TCP6 2001:db8::5 ::1 /);
});

test('a length no memory holds is refused before anything waits for it', async (t) => {
  const s = await setup(t);
  const { c } = await s.open();
  c.resume();
  const head = Buffer.from([0x82, 0xff, 0x40, 0, 0, 0, 0, 0, 0, 0]);
  c.write(head);
  assert.ok(await gone(c));
  await s.alive();
});

test('upgrades dropped at every moment leave no connection to the game server', async (t) => {
  let open = 0;
  const s = await setup(t, (game) => { open++; game.on('close', () => { open--; }); });
  for (let i = 0; i < 300; i++) {
    const c = s.open();
    const drop = i % 5;
    setTimeout(() => c.then(({ c: socket }) => socket.destroy()), drop);
    if (i % 25 === 0) await sleep(10);
  }
  await sleep(1000);
  assert.equal(open, 0);
  await s.alive();
});

test('a flood of refused upgrades writes a line and then a count, not a line each', async (t) => {
  const s = await setup(t, undefined, { limits: { 4000: 1 }, refusalMs: 300 });
  await s.open();
  const lines = () => s.log.filter((l) => l.includes('refused'));
  for (let i = 0; i < 30; i++) await s.open();
  assert.equal(lines().length, 1, lines().join('\n'));
  await sleep(700);
  assert.equal(lines().length, 2, lines().join('\n'));
  assert.match(lines()[1], /too many connections to port 4000, 29 more/);
});

test('one address holds only so many connections to a limited port', async (t) => {
  const s = await setup(t, undefined, { limits: { 4000: 2 }, fronts: ['127.0.0.1'] });
  const from = (ip) => s.open(`X-Forwarded-For: ${ip}\r\n`);
  const first = await from('192.0.2.1');
  await from('192.0.2.1');
  assert.match((await from('192.0.2.1')).reply, /^HTTP\/1\.1 429/);
  assert.match((await from('192.0.2.2')).reply, /^HTTP\/1\.1 101/);
  first.c.destroy();
  await sleep(100);
  assert.match((await from('192.0.2.1')).reply, /^HTTP\/1\.1 101/);
  // IPv6: the /64 is the address.
  await from('2001:db8:1:2::1');
  await from('2001:db8:1:2:ffff::9');
  assert.match((await from('2001:0db8:1:2:3:4:5:6')).reply, /^HTTP\/1\.1 429/);
  assert.match((await from('2001:db8:1:3::1')).reply, /^HTTP\/1\.1 101/);
  assert.equal(network('::1'), '0:0:0:0/64');
  assert.equal(network('2001:db8::7'), '2001:db8:0:0/64');
  assert.equal(network('192.0.2.1'), '192.0.2.1');
});

test('a browser that answers no ping is dropped with its TCP connection, one that does is kept', async (t) => {
  const s = await setup(t, undefined, { pingMs: 40, deadMs: 200 });
  const silent = await s.open();
  const answering = await s.open();
  answering.c.on('data', () => answering.c.write(Buffer.from([0x8a, 0x80, 1, 2, 3, 4])));  // a masked, empty pong
  silent.c.on('data', () => {});
  await sleep(600);
  assert.equal(silent.c.destroyed || silent.c.readableEnded, true);
  assert.equal(s.sockets[0].destroyed, true);
  assert.equal(answering.c.destroyed || answering.c.readableEnded, false);
  assert.equal(s.sockets[1].destroyed, false);
  assert.equal(s.bytes.length, 0);
});
