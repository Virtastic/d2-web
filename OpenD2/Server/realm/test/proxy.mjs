// d2realm and the PROXY line, on loopback: believed from a trusted address, refused from any
// other, and the per-address limit counts the address it names.
//
//   unshare -rn sh -c 'ip link set lo up; node OpenD2/Server/realm/test/proxy.mjs build-server/d2realm <mpq folder> <scratch>'
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { connect } from 'node:net';

const [exe, mpq, data] = process.argv.slice(2);
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });

// Connects, sends `bytes`, and says whether the realm kept the connection.
async function send(bytes) {
  const socket = connect(6112, '127.0.0.1');
  let open = true;
  socket.on('error', () => {});
  socket.on('close', () => { open = false; });
  socket.write(bytes);
  await sleep(150);
  return { socket, open: () => open };
}
const line = (ip) => `PROXY TCP4 ${ip} 127.0.0.1 40000 6112\r\n\x01`;

async function withRealm(extra, check) {
  const realm = spawn(exe, ['--mpq', mpq, '--data', data, '--max-per-ip', '3', ...extra], { stdio: ['ignore', 'pipe', 'pipe'] });
  let log = '';
  realm.stdout.on('data', (d) => { log += d; });
  realm.stderr.on('data', (d) => { log += d; });
  try {
    for (let i = 0; !/listening|bncs/i.test(log) && i < 100; i++) await sleep(100);
    await sleep(500);
    await check(() => log);
  } catch (error) { console.log(log); throw error; } finally {
    realm.kill('SIGKILL');
    await new Promise((ok) => realm.once('exit', ok));
  }
}

await withRealm([], async () => {
  assert.equal((await send('\x01')).open(), true, 'a plain client is served');
  assert.equal((await send(line('192.0.2.1'))).open(), false, 'a PROXY line from an unnamed address is refused');
});

await withRealm(['--trusted-proxy', '127.0.0.1'], async (log) => {
  const held = [];
  for (let i = 0; i < 3; i++) held.push(await send(line('192.0.2.1')));
  for (const c of held) assert.equal(c.open(), true);
  assert.equal((await send(line('192.0.2.1'))).open(), false, 'the fourth from one player');
  const other = await send(line('192.0.2.2'));
  assert.equal(other.open(), true, 'another player behind the same proxy');
  // A connection is logged once it has sent a whole frame: here a ping.
  other.socket.write(Buffer.from([0xff, 0x25, 4, 0]));
  await sleep(150);
  assert.match(log(), /192\.0\.2\.2 connected/);
  assert.equal((await send('\x01')).open(), false, 'a trusted proxy must say whose the connection is');
  assert.equal((await send('PROXY TCP4 nonsense 127.0.0.1 1 2\r\n')).open(), false);
  assert.equal((await send(`PROXY ${'x'.repeat(200)}`)).open(), false, 'an endless line');
  const slow = await send('PROXY TC');
  assert.equal(slow.open(), true, 'half a line is waited for');
  slow.socket.write('P4 192.0.2.3 127.0.0.1 1 2\r\n\x01');
  await sleep(150);
  assert.equal(slow.open(), true);
});
console.log('PASS');
process.exit(0);
