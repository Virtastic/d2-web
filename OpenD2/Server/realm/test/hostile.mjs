// What one person can do to annoy others on d2realm, on loopback: lock
// somebody out of an account with wrong passwords, leave connections hanging with bad packets,
// fill the log with refused connections; and a player who dropped while joining coming back.
//
//   unshare -rn sh -c 'ip link set lo up; node OpenD2/Server/realm/test/hostile.mjs build-server/d2realm <mpq folder> <scratch>'
//
// The realm runs with 127.0.0.1 as its trusted proxy, so each connection here names its own
// player address. D2_ONLY=passwords|packets|rejoin|log runs one part.
import { spawn } from 'node:child_process';
import { createHash, randomBytes } from 'node:crypto';
import { mkdtempSync } from 'node:fs';
import { connect } from 'node:net';
import { join } from 'node:path';

const [exe, mpq, scratch] = process.argv.slice(2);
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
let failed = 0;
const check = (ok, what) => { if (!ok) failed++; console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); };

const u32 = (v) => { const b = Buffer.alloc(4); b.writeUInt32LE(v >>> 0); return b; };
const u16 = (v) => { const b = Buffer.alloc(2); b.writeUInt16LE(v & 0xffff); return b; };
const str = (s) => Buffer.from(`${s}\0`, 'latin1');

// The client's side of the SRP logon (Srp.cpp).
const N = BigInt(`0x${Buffer.from('87c7238565f61612d91232c7786c977e55b592a08cb68621031899618b1afff8', 'hex').reverse().toString('hex')}`);
const le = (n) => { const b = Buffer.alloc(32); for (let i = 0; i < 32; i++) b[i] = Number((n >> BigInt(8 * i)) & 0xffn); return b; };
const num = (b) => BigInt(`0x${Buffer.from(b).reverse().toString('hex')}`);
const trimmed = (b) => { let n = b.length; while (n && !b[n - 1]) n--; return b.subarray(0, n); };
const sha1 = (...p) => createHash('sha1').update(Buffer.concat(p)).digest();
const power = (b, e) => { let r = 1n; b %= N; while (e) { if (e & 1n) r = r * b % N; b = b * b % N; e >>= 1n; } return r; };

function proofOf(name, x, a, salt, Bb) {
  const v = power(47n, x);
  const u = BigInt(sha1(trimmed(Bb)).readUInt32BE(0));
  let p = trimmed(le(power((num(Bb) - v + N) % N, a + u * x)));
  let at = 0;
  while (at < p.length && !p[at]) at++;
  p = p.subarray(at);
  if (p.length & 1) p = p.subarray(1);
  const K = Buffer.alloc(40);
  for (let half = 0; half < 2; half++) {
    const bytes = Buffer.alloc(p.length / 2);
    for (let i = 0; i < p.length / 2; i++) bytes[i] = p[2 * i + half];
    const h = sha1(bytes);
    for (let i = 0; i < 20; i++) K[2 * i + half] = h[i];
  }
  const hn = sha1(le(N)), hg = sha1(Buffer.from([47]));
  for (let i = 0; i < 20; i++) hn[i] ^= hg[i];
  return sha1(hn, sha1(Buffer.from(name.toUpperCase())), salt, le(power(47n, a)), Bb, K);
}

const open = new Set();
class Conn {
  constructor(port, ip) {
    this.mcp = port === 6113;
    this.buf = Buffer.alloc(0);
    this.frames = [];
    this.closed = false;
    this.socket = connect(port, '127.0.0.1');
    this.socket.on('error', () => {});
    this.socket.on('close', () => { this.closed = true; });
    this.socket.on('data', (d) => {
      this.buf = Buffer.concat([this.buf, d]);
      while (this.buf.length >= 4) {
        const n = this.mcp ? this.buf.readUInt16LE(0) : this.buf.readUInt16LE(2);
        if (n < 3 || this.buf.length < n) break;
        this.frames.push({ id: this.buf[this.mcp ? 2 : 1], body: Buffer.from(this.buf.subarray(this.mcp ? 3 : 4, n)) });
        this.buf = this.buf.subarray(n);
      }
    });
    if (ip) this.socket.write(`PROXY TCP${ip.includes(':') ? 6 : 4} ${ip} ${ip.includes(':') ? '::1' : '127.0.0.1'} 40000 ${port}\r\n`);
    open.add(this);
  }
  write(b) { if (!this.closed && !this.socket.destroyed) this.socket.write(b); }
  send(id, body = Buffer.alloc(0)) {
    this.write(this.mcp ? Buffer.concat([u16(body.length + 3), Buffer.from([id]), body])
      : Buffer.concat([Buffer.from([0xff, id]), u16(body.length + 4), body]));
  }
  async answer(id, ms = 10000) {
    const until = Date.now() + ms;
    while (Date.now() < until) {
      const at = this.frames.findIndex((f) => f.id === id);
      if (at >= 0) return this.frames.splice(at, 1)[0].body;
      if (this.closed) break;
      await sleep(5);
    }
    return null;
  }
  drop() { this.socket.destroy(); this.closed = true; open.delete(this); }
}

// A chat connection past the version check.
async function hello(ip) {
  const c = new Conn(6112, ip);
  c.write(Buffer.from([1]));
  c.send(0x50, Buffer.concat([u32(0), u32(0x49583836), u32(0x44325850), u32(0x0e), Buffer.alloc(20)]));
  if (!await c.answer(0x50)) throw new Error(`no answer to ${ip}`);
  c.send(0x51, Buffer.concat([u32(1), u32(1), u32(1), u32(1), u32(0), Buffer.alloc(40)]));
  await c.answer(0x51);
  return c;
}

const letters = (n) => [...randomBytes(n)].map((c) => 'abcdefghijklmnopqrstuvwxyz'[c % 26]).join('');
async function makeAccount(ip) {
  const user = { name: `u${letters(8)}`, hero: `H${letters(8)}`, x: num(randomBytes(16)) };
  const c = await hello(ip);
  c.send(0x52, Buffer.concat([randomBytes(32), le(power(47n, user.x)), str(user.name)]));
  if ((await c.answer(0x52))?.readUInt32LE(0) !== 0) throw new Error('no account made');
  c.drop();
  return user;
}

// The challenge: its status, and what the proof is made from.
async function challenge(c, user) {
  const a = num(randomBytes(32)) % N;
  const from = Date.now();
  c.send(0x53, Buffer.concat([le(power(47n, a)), str(user.name)]));
  const r = await c.answer(0x53, 20000);
  return { a, status: r?.readUInt32LE(0) ?? -1, salt: r?.subarray(4, 36), B: r?.subarray(36, 68), ms: Date.now() - from };
}
async function prove(c, user, ch, x = user.x) {
  c.send(0x54, proofOf(user.name, x, ch.a, ch.salt, ch.B));
  return (await c.answer(0x54))?.readUInt32LE(0) ?? -1;
}
// Logs on from an address. challenged: the realm took the try; status: the proof's answer.
async function logOn(ip, user, { right = true, keep = false } = {}) {
  const c = await hello(ip);
  const ch = await challenge(c, user);
  const status = ch.status === 0 ? await prove(c, user, ch, right ? user.x : user.x + 1n) : -1;
  if (!keep) c.drop();
  return { c, challenged: ch.status === 0, ok: status === 0, ms: ch.ms };
}
const wrong = async (ip, user, times) => {
  let taken = 0;
  for (let i = 0; i < times; i++) taken += (await logOn(ip, user, { right: false })).challenged;
  return taken;
};

async function passwords() {
  const owner = await makeAccount('192.0.2.50');
  const session = await logOn('192.0.2.50', owner, { keep: true });
  check(session.ok, 'the owner logs on');
  const taken = await wrong('198.51.100.1', owner, 14);
  check(taken === 10, `one address gets ten guesses at an account (${taken})`);
  session.c.send(0x0b, u32(0));
  check(Boolean(await session.c.answer(0x0b)), 'the owner\'s open session goes on');
  session.c.drop();
  await sleep(200);
  check((await logOn('192.0.2.50', owner)).ok, 'the owner gets in from another address while a stranger guesses');

  // A household: one address, two people.
  const clumsy = await makeAccount('198.18.7.1'), other = await makeAccount('198.18.7.1');
  await wrong('198.18.7.7', clumsy, 12);
  check((await logOn('198.18.7.7', other)).ok, 'one person\'s typing errors do not lock out another at the same address');
  check(!(await logOn('198.18.7.7', clumsy)).ok, 'and the one who mistyped waits');

  // Challenges taken before the limit was reached are no way round it.
  const held = await makeAccount('198.18.8.1');
  const early = await hello('198.18.8.8');
  const ch = await challenge(early, held);
  await wrong('198.18.8.8', held, 10);
  check(await prove(early, held, ch) !== 0, 'a challenge kept from before does not open an exhausted address');
  early.drop();

  // IPv6: a player has a whole /64, so that is one address.
  const six = await makeAccount('198.18.9.1');
  await wrong('2001:db8:1:2::1', six, 10);
  check(!(await logOn('2001:db8:1:2:ffff::9', six)).challenged, 'another address of the same /64 is the same guesser');
  check((await logOn('2001:db8:1:3::1', six)).ok, 'another /64 is not');
  let made = 0;
  for (let i = 0; i < 12; i++) made += await makeAccount(`2001:db8:1:4::${i}`).then(() => 1, () => 0);
  check(made === 10, `a /64 makes ten accounts an hour, whichever of its addresses it uses (${made})`);

  // One address over many accounts.
  const many = [];
  for (let i = 0; i < 6; i++) many.push(await makeAccount(`198.18.10.${i}`));
  let spread = 0;
  for (const user of many) spread += await wrong('198.18.10.10', user, 10);
  check(spread === 50, `one address gets fifty guesses over all accounts (${spread})`);

  // Many addresses at one account: its answers slow down, and nobody is refused.
  const target = await makeAccount('198.18.11.1'), quiet = await makeAccount('198.18.11.2');
  const holding = await logOn('198.18.11.1', target, { keep: true });
  for (let i = 0; i < 10; i++) await wrong(`198.18.12.${i}`, target, 10);
  const own = await logOn('198.18.13.1', quiet);
  check(own.ok && own.ms < 1000, `another account is answered at once (${own.ms} ms)`);
  holding.c.drop();
  await sleep(200);
  const slow = await logOn('198.18.11.1', target);
  check(slow.ok && slow.ms >= 4000, `after a hundred guesses the owner still gets in, slowly (ok=${slow.ok}, ${slow.ms} ms)`);
  const guess = await logOn('198.18.14.1', target, { right: false });
  check(guess.challenged && guess.ms >= 4000, `and a guesser waits the same (${guess.ms} ms)`);
}

async function packets() {
  const bad = [
    ['chat: two junk bytes', 6112, [1], [0, 0]],
    ['chat: one junk byte', 6112, [1], [0x41]],
    ['realm: a frame shorter than its header', 6113, [1], [1, 0]],
    ['realm: a frame of no length', 6113, [1], [0, 0]],
    ['realm: a frame too long', 6113, [1], [0xff, 0xff]],
  ];
  for (const [i, [what, port, selector, bytes]] of bad.entries()) {
    const c = new Conn(port, `198.18.20.${i}`);
    c.write(Buffer.from(selector));
    c.write(Buffer.from(bytes));
    await sleep(500);
    check(c.closed, `${what}: closed`);
    c.drop();
  }
  // Half a good header is waited for.
  const c = new Conn(6112, '198.19.20.1');
  c.write(Buffer.from([1, 0xff, 0x00]));
  await sleep(500);
  check(!c.closed, 'half a good header is waited for');
  c.write(Buffer.from([4, 0]));
  await sleep(300);
  check(!c.closed, 'and the frame is served when the rest comes');
  c.drop();
}

// The game logon (0x68), for the game and hash the realm service gave.
function gameLogon(game, hash, hero) {
  const name = Buffer.alloc(16);
  name.write(hero, 'latin1');
  return Buffer.concat([Buffer.from([0x68]), u32(hash), u16(game), Buffer.from([1]), u32(0x0e),
    Buffer.from('50cc5dedb619a591', 'hex'), Buffer.from([0]), name]);
}

// Chat logon, realm logon and the character chosen (made the first time).
async function toRealm(user, ip) {
  const at = await logOn(ip, user, { keep: true });
  if (!at.ok) return null;
  const bn = at.c;
  bn.send(0x3e, Buffer.concat([u32(1), Buffer.alloc(20), str('opend2')]));
  const t = await bn.answer(0x3e);
  const mcp = new Conn(6113, ip);
  mcp.write(Buffer.from([1]));
  mcp.send(0x01, Buffer.concat([t.subarray(0, 16), t.subarray(24, 72), str(user.name)]));
  if ((await mcp.answer(0x01))?.readUInt32LE(0) !== 0) return null;
  if (!user.made) {
    mcp.send(0x02, Buffer.concat([u32(1), u16(0x20), str(user.hero)]));
    user.made = (await mcp.answer(0x02))?.readUInt32LE(0) === 0;
  }
  mcp.send(0x07, str(user.hero));
  await mcp.answer(0x07);
  return { bn, mcp, drop() { bn.drop(); mcp.drop(); } };
}

// Asks the realm to join and dials the game server, up to the step named.
async function joinGame(on, user, game, steps = 3) {
  on.mcp.send(0x04, Buffer.concat([u16(3), str(game), str('')]));
  const r = await on.mcp.answer(0x04);
  const result = r?.readUInt32LE(14) ?? -1;
  if (result) return { result };
  const s = connect(4000, '127.0.0.1');
  s.bytes = 0;
  s.on('error', () => {});
  s.on('data', (d) => { s.bytes += d.length; });
  await new Promise((ok) => { s.once('connect', ok); });
  for (const m of [gameLogon(r.readUInt32LE(2), r.readUInt32LE(10), user.hero), Buffer.from([0x6b]), Buffer.from([0x6a])].slice(0, steps)) {
    s.write(m);
    await sleep(250);
  }
  return { result, s };
}

async function rejoin(log) {
  const entered = (user) => log().split(`${user.hero} entered`).length - 1;
  const host = await makeAccount('198.18.30.1');
  const hosting = await toRealm(host, '198.18.30.1');
  hosting.mcp.send(0x03, Buffer.concat([u16(2), u32(0), Buffer.from([1, 0xff, 8]), str('stays'), str(''), str('d')]));
  check((await hosting.mcp.answer(0x03))?.readUInt32LE(6) === 0, 'a game is made');
  const hostGame = await joinGame(hosting, host, 'stays');
  await sleep(1000);
  check(entered(host) === 1, 'its host is in it');
  const beat = setInterval(() => {
    const ping = Buffer.alloc(13);
    ping[0] = 0x6d;
    ping.writeUInt32LE(Date.now() >>> 0, 1);
    hostGame.s.write(ping);
  }, 500);

  for (const [i, [when, steps]] of [['the game logon', 1], ['the join act', 2], ['entering', 3]].entries()) {
    const user = await makeAccount(`198.18.31.${i}`);
    let on = await toRealm(user, `198.18.31.${i}`);
    const first = await joinGame(on, user, 'stays', steps);
    check(first.result === 0, `dropped after ${when}: the first join is given`);
    first.s?.destroy();
    on.drop();
    await sleep(500);
    // A stranger naming the character gets nowhere.
    const stranger = connect(4000, '127.0.0.1');
    stranger.on('error', () => {});
    const before = entered(user);
    stranger.write(gameLogon(1, 0x12345678, user.hero));
    await sleep(300);
    stranger.destroy();
    check(entered(user) === before, `dropped after ${when}: a stranger's logon under the name is not let in`);
    const from = Date.now();
    on = await toRealm(user, `198.18.31.${i}`);
    const again = await joinGame(on, user, 'stays');
    for (let n = 0; n < 40 && entered(user) === before; n++) await sleep(100);
    check(entered(user) > before, `dropped after ${when}: back in at once (join result 0x${again.result.toString(16)}, ${Date.now() - from} ms)`);
    again.s?.write(Buffer.from([0x69]));
    await sleep(500);
    again.s?.destroy();
    on.drop();
  }

  // Dropped between the realm's answer and the game server: the realm's own ticket is replaced.
  const late = await makeAccount('198.18.32.1');
  let on = await toRealm(late, '198.18.32.1');
  await joinGame(on, late, 'stays', 0);
  on.drop();
  await sleep(300);
  on = await toRealm(late, '198.18.32.1');
  const back = await joinGame(on, late, 'stays');
  check(back.result === 0 && entered(late) === 1, `dropped before the game logon: back in at once (0x${back.result.toString(16)})`);

  // The character is in the game with its connection open: a second logon of the account must
  // not push it out.
  on.drop();
  await sleep(500);
  const twice = await toRealm(late, '198.18.32.1');
  const second = await joinGame(twice, late, 'stays');
  await sleep(500);
  check(entered(late) === 1 && !back.s.destroyed && !back.s.readableEnded, 'a character being played is not pushed out by a second join');
  second.s?.destroy();
  twice.drop();
  back.s.destroy();
  clearInterval(beat);
  hostGame.s.destroy();
  hosting.drop();
}

// Floods of refused connections: what they write.
async function flood(log) {
  const lines = () => log().split('\n').filter(Boolean);
  const before = lines().length;
  const held = [];
  for (let i = 0; i < 8; i++) held.push(new Conn(6112, '203.0.113.9'));
  await sleep(300);
  for (let round = 0; round < 10; round++) {
    const extra = [];
    for (let i = 0; i < 30; i++) extra.push(new Conn(6112, '203.0.113.9'));  // past the limit of eight
    for (let i = 0; i < 30; i++) {
      const junk = new Conn(6113, '203.0.113.10');
      junk.write(Buffer.from([9]));
      extra.push(junk);
    }
    for (let i = 0; i < 10; i++) {
      const s = connect(4000, '127.0.0.1');  // a game logon no realm issued
      s.on('error', () => {});
      s.write(gameLogon(1, 1 + i, 'Nobody'));
      extra.push({ drop: () => s.destroy() });
    }
    await sleep(300);
    extra.forEach((c) => c.drop());
  }
  held.forEach((c) => c.drop());
  await sleep(62000);
  const made = lines().slice(before);
  check(made.length < 20, `700 refused connections write few lines (${made.length})`);
  check(made.some((l) => /203\.0\.113\.9 refused: too many connections.*\b\d{3} more/.test(l)), 'with a count of them');
  if (made.length >= 20) console.log(made.slice(0, 12).join('\n'));
  else console.log(made.join('\n'));
}

const data = mkdtempSync(join(scratch, 'hostile.'));
const realm = spawn(exe, ['--mpq', mpq, '--data', data, '--trusted-proxy', '127.0.0.1'], { stdio: ['ignore', 'pipe', 'pipe'] });
let text = '';
realm.stdout.on('data', (d) => { text += d; });
realm.stderr.on('data', (d) => { text += d; });
// The realm's own lines: a checked build also prints its reports.
const log = () => text.split('\n').filter((l) => l.startsWith('d2realm: ')).join('\n');
try {
  for (let i = 0; !/server up|server: listening|game server/i.test(log()) && i < 100; i++) await sleep(100);
  await sleep(2000);
  const only = process.env.D2_ONLY;
  // The log first: the others' own lines would be counted with the flood's.
  for (const [name, part] of [['log', flood], ['passwords', passwords], ['packets', packets], ['rejoin', rejoin]]) {
    if (only && only !== name) continue;
    console.log(`== ${name}`);
    for (const c of open) c.drop();
    try { await part(log); } catch (error) { check(false, `${name}: ${error.stack}`); }
  }
  check(realm.exitCode === null, 'the realm is still up');
} finally {
  realm.kill('SIGKILL');
}
console.log(failed ? `${failed} checks failed` : 'PASS');
process.exit(failed ? 1 : 0);
