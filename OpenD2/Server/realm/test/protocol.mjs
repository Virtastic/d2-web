// The realm's messages, sent and read as the 1.14d client does, to a d2realm
// this test starts itself on 127.0.0.1 with a data folder of its own. No browser. The game
// server's port (4000) must be free.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node protocol.mjs [<part>...]
import { spawn, spawnSync } from 'node:child_process';
import { createHash, randomBytes } from 'node:crypto';
import { existsSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import net from 'node:net';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';

const BIN = resolve(process.env.D2_REALM_BIN ?? 'build-realm/d2realm');
const MPQ = resolve(process.env.D2_MPQ ?? 'mpq');
const BNCS = 26112, MCP = 26113;
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };

// --- The client's SRP (Source/Bnclient/SRP/SRP.cpp): little endian numbers, B = v + g^b.
const N = le(Buffer.from('87c7238565f61612d91232c7786c977e55b592a08cb6862103189961 8b1afff8'.replace(/ /g, ''), 'hex'));
const G = 0x2fn;
const sha1 = (...parts) => createHash('sha1').update(Buffer.concat(parts.map((p) => Buffer.from(p)))).digest();
function le(b) { let n = 0n; for (let i = b.length - 1; i >= 0; i--) n = (n << 8n) | BigInt(b[i]); return n; }
function bytes(n, size) { const b = Buffer.alloc(size); for (let i = 0; i < size; i++, n >>= 8n) b[i] = Number(n & 0xffn); return b; }
const trimmed = (n) => { const b = bytes(n, 32); let len = 32; while (len && !b[len - 1]) len--; return b.subarray(0, len); };
function pow(b, e, m) { let r = 1n; for (b %= m; e; e >>= 1n, b = b * b % m) if (e & 1n) r = r * b % m; return r; }
const passwordX = (salt, name, password) => le(sha1(salt, sha1(`${name.toUpperCase()}:${password.toUpperCase()}`)));
export const verifier = (salt, name, password) => bytes(pow(G, passwordX(salt, name, password), N), 32);

function sessionKey(S) {
  let p = trimmed(S);
  while (p.length && !p[0]) p = p.subarray(1);
  if (p.length & 1) p = p.subarray(1);
  const halves = [0, 1].map((h) => sha1(Uint8Array.from({ length: p.length / 2 }, (_, i) => p[2 * i + h])));
  return Buffer.from(Uint8Array.from({ length: 40 }, (_, i) => halves[i & 1][i >> 1]));
}

function clientProof(name, password, salt, a, A, B) {
  const x = passwordX(salt, name, password);
  const u = BigInt(sha1(trimmed(le(B))).readUInt32BE(0));
  const S = pow((le(B) - pow(G, x, N) + N) % N, a + u * x, N);
  const n = sha1(bytes(N, 32)), g = sha1(Buffer.from([Number(G)]));
  const ng = Buffer.from(n.map((v, i) => v ^ g[i]));
  return sha1(ng, sha1(name.toUpperCase()), salt, A, B, sessionKey(S));
}

// --- Frames.
const u32 = (...n) => { const b = Buffer.alloc(4 * n.length); n.forEach((v, i) => b.writeUInt32LE(v >>> 0, 4 * i)); return b; };
const u16 = (n) => { const b = Buffer.alloc(2); b.writeUInt16LE(n); return b; };
const u8 = (...n) => Buffer.from(n);
const str = (s) => Buffer.from(`${s}\0`, 'latin1');
const cstr = (b, at = 0) => { const end = b.indexOf(0, at); return [b.toString('latin1', at, end), end + 1]; };

class Link {
  constructor(port, mcp) { this.port = port; this.mcp = mcp; this.got = []; this.buffer = Buffer.alloc(0); this.closed = false; }

  async open() {
    this.socket = net.connect(this.port, '127.0.0.1');
    await new Promise((ok, bad) => { this.socket.once('connect', ok); this.socket.once('error', bad); });
    this.socket.on('error', () => {});
    this.socket.on('close', () => { this.closed = true; });
    this.socket.on('data', (d) => {
      this.buffer = Buffer.concat([this.buffer, d]);
      const at = this.mcp ? 0 : 2;
      while (this.buffer.length >= (this.mcp ? 3 : 4) && this.buffer.length >= this.buffer.readUInt16LE(at)) {
        const size = this.buffer.readUInt16LE(at);
        this.got.push({ id: this.buffer[this.mcp ? 2 : 1], body: Buffer.from(this.buffer.subarray(this.mcp ? 3 : 4, size)) });
        this.buffer = this.buffer.subarray(size);
      }
    });
    this.socket.write(u8(1));
    return this;
  }

  send(id, ...parts) {
    const body = Buffer.concat(parts);
    const head = this.mcp ? Buffer.concat([u16(body.length + 3), u8(id)]) : Buffer.concat([u8(0xff, id), u16(body.length + 4)]);
    this.socket.write(Buffer.concat([head, body]));
  }

  // The next frame of this id, or null after `ms`.
  async read(id, ms = 3000) {
    for (let waited = 0; ; waited += 10) {
      const at = this.got.findIndex((f) => f.id === id);
      if (at >= 0) return this.got.splice(at, 1)[0].body;
      if (waited >= ms) return null;
      await sleep(10);
    }
  }

  async need(id, ms) {
    const body = await this.read(id, ms);
    if (!body) throw new Error(`no answer 0x${id.toString(16)}`);
    return body;
  }

  close() { this.socket.destroy(); }
}

export class Client {
  async connect() {
    this.bncs = await new Link(BNCS, false).open();
    this.bncs.send(0x50, u32(0, 0x49583836, 0x44325850, 0x0e, 0, 0, 0, 0, 0));
    await this.bncs.need(0x50);
    this.bncs.send(0x51, u32(1, 0, 0, 1, 0));
    await this.bncs.need(0x51);
    return this;
  }

  async create(name, password) {
    const salt = randomBytes(32);
    this.bncs.send(0x52, salt, verifier(salt, name, password), str(name));
    return (await this.bncs.need(0x52)).readUInt32LE(0);
  }

  // 0 logged on; otherwise the realm's status. this.askedEmail: SID_SETEMAIL came first.
  async logon(name, password) {
    const a = le(randomBytes(32)), A = bytes(pow(G, a, N), 32);
    this.bncs.send(0x53, A, str(name));
    const c = await this.bncs.need(0x53, 8000);
    if (c.readUInt32LE(0)) return c.readUInt32LE(0);
    this.bncs.send(0x54, clientProof(name, password, c.subarray(4, 36), a, A, c.subarray(36, 68)));
    const r = await this.bncs.need(0x54);
    this.askedEmail = this.bncs.got.some((f) => f.id === 0x59);
    if (!r.readUInt32LE(0)) this.account = name;
    return r.readUInt32LE(0);
  }

  async changePassword(name, old, next) {
    const a = le(randomBytes(32)), A = bytes(pow(G, a, N), 32);
    this.bncs.send(0x55, A, str(name));
    const c = await this.bncs.need(0x55, 8000);
    if (c.readUInt32LE(0)) return c.readUInt32LE(0);
    const salt = randomBytes(32);
    this.bncs.send(0x56, clientProof(name, old, c.subarray(4, 36), a, A, c.subarray(36, 68)), salt, verifier(salt, name, next));
    return (await this.bncs.need(0x56)).readUInt32LE(0);
  }

  async realm() {
    this.bncs.send(0x3e, u32(1), Buffer.alloc(20), str('opend2'));
    const r = await this.bncs.need(0x3e);
    const words = Buffer.concat([r.subarray(0, 16), r.subarray(24, 72)]);
    this.mcp = await new Link(MCP, true).open();
    this.mcp.send(0x01, words, str(this.account));
    return (await this.mcp.need(0x01)).readUInt32LE(0);
  }

  async character(name, cls = 4, flags = 0x20) {
    this.mcp.send(0x02, u32(cls), u16(flags), str(name));
    return (await this.mcp.need(0x02)).readUInt32LE(0);
  }

  async choose(name) {
    this.mcp.send(0x07, str(name));
    return (await this.mcp.need(0x07)).readUInt32LE(0);
  }

  async enter() {
    this.bncs.send(0x0a, str(''), str(''));
    this.name = cstr(await this.bncs.need(0x0a))[0];
    return this.name;
  }

  join(channel) { this.bncs.send(0x0c, u32(2), str(channel)); }
  say(line) { this.bncs.send(0x0e, str(line)); }

  // Chat events that arrive within `ms`, as [id, user, text].
  async events(ms = 200) {
    await sleep(ms);
    const out = [];
    for (let body; (body = await this.bncs.read(0x0f, 0));) {
      const [user, at] = cstr(body, 24);
      out.push([body.readUInt32LE(0), user, cstr(body, at)[0]]);
    }
    return out;
  }

  async createGame(name, password = '', description = '', levelDiff = 0xff, max = 8) {
    this.mcp.send(0x03, u16(7), u32(0), u8(1, levelDiff, max), str(name), str(password), str(description));
    return (await this.mcp.need(0x03)).readUInt32LE(6);
  }

  close() { this.bncs?.close(); this.mcp?.close(); }
}

// --- The realm under test.
export const data = mkdtempSync(join(tmpdir(), 'd2-proto-'));
export let log = '';
let server;
// The server is linked statically for the image it ships in (selfhost/Dockerfile.realm), so it runs
// in that image's base here too, on this machine's loopback.
let bin = BIN;
export const inImage = (args) => ['run', '--rm', '-i', '--init', '--network', 'host', '-w', '/tmp', '-e', 'HOME=/tmp', '-u', `${process.getuid()}:${process.getgid()}`,
  '-v', `${bin}:/d2realm:ro`, '-v', `${MPQ}:/mpq:ro`, '-v', `${data}:/accounts`, process.env.D2_IMAGE ?? 'alpine:3', '/d2realm', ...args];

export async function start(args = []) {
  log = '';
  server = spawn('docker', inImage(['--mpq', '/mpq', '--data', '/accounts', '--bncs-port', `${BNCS}`, '--mcp-port', `${MCP}`, ...args]), { stdio: ['ignore', 'pipe', 'pipe'] });
  server.stdout.on('data', (d) => { log += d; });
  server.stderr.on('data', (d) => { log += d; });
  for (let i = 0; !log.includes('server up on'); i++) {
    await sleep(100);
    if (server.exitCode !== null || i > 600) throw new Error(`d2realm did not start:\n${log}`);
  }
}
export async function stop(signal = 'SIGTERM') {
  if (!server || server.exitCode !== null || server.signalCode !== null) return;
  const gone = new Promise((r) => { server.once('exit', r); });
  server.kill(signal);
  await gone;
}

// An account logged on, with a character chosen and in chat.
async function player(name, { hero = `H${name}`, cls = 4, flags = 0x20, password = `pw-${name}` } = {}) {
  const c = await new Client().connect();
  const made = await c.create(name, password);
  const status = await c.logon(name, password);
  if (status) throw new Error(`${name}: cannot log on (made ${made}, logon ${status})\n${log.slice(-2000)}`);
  if (await c.realm()) throw new Error(`${name}: not on the realm`);
  await c.character(hero, cls, flags);
  await c.choose(hero);
  await c.enter();
  c.hero = hero;
  return c;
}

const parts = {};

// What works already: account, password, realm, character, chat, a game.
parts.basics = async () => {
  const a = await player('basea');
  const b = await player('baseb');
  a.join('hall');
  await a.events();
  b.join('hall');
  await a.events();
  b.say('hello there');
  check((await a.events()).some(([id, user, text]) => id === 5 && user === 'baseb' && text === 'hello there'), 'talk in a channel');
  check(await a.createGame('base game') === 0, 'a game is made');
  check(await a.changePassword('basea', 'pw-basea', 'other-basea') === 0, 'the password changes');
  a.close();
  b.close();
};

parts.profile = async () => {
  const a = await player('profa');
  const b = await player('profb');
  const keys = ['profile\\sex', 'profile\\location', 'profile\\description'];
  const read = async (c, account) => {
    c.bncs.send(0x26, u32(1, 3, 1), str(account), ...keys.map(str));
    const r = await c.bncs.need(0x26);
    let at = 12;
    return keys.map(() => { const [value, next] = cstr(r, at); at = next; return value; });
  };
  const write = (c, account, ...values) => c.bncs.send(0x27, u32(1, 3), str(account), ...keys.map(str), ...values.map(str));
  check((await read(b, 'profa')).join('|') === '||', 'an empty profile is answered at once');
  write(a, 'profa', 'f', 'Lut Gholein', `line one\r\nline two ${'x'.repeat(300)}`);
  await sleep(200);
  const got = await read(b, 'ProfA');
  check(got[0] === 'f' && got[1] === 'Lut Gholein' && got[2].startsWith('line one\r\nline two') && got[2].length === 200, 'a profile is kept and cut to size');
  write(b, 'profa', 'm', 'elsewhere', 'not mine');
  await sleep(200);
  check((await read(a, 'profa'))[1] === 'Lut Gholein', 'nobody writes another\'s profile');
  check((await read(a, 'nosuchone')).join('|') === '||', 'no account reads as an empty profile');
  a.close();
  b.close();
};

parts.upgrade = async () => {
  const a = await player('upga', { flags: 0 });
  const save = () => readFileSync(join(data, 'chars/upga/hupga.d2s'));
  const upgrade = async (name) => { a.mcp.send(0x18, str(name)); return (await a.mcp.need(0x18)).readUInt32LE(0); };
  check(!(save()[0x24] & 0x20), 'a classic character');
  check(await upgrade('Hupga') === 0, 'is converted to the expansion');
  const after = save();
  let sum = 0;
  const zeroed = Buffer.from(after).fill(0, 12, 16);
  for (const byte of zeroed) sum = (((sum << 1) | (sum >>> 31)) + byte) >>> 0;
  check((after[0x24] & 0x20) !== 0 && after.readUInt32LE(12) === sum, 'with the bit set and the checksum right');
  check(await upgrade('Hupga') !== 0, 'not twice');
  check(await upgrade('Nobody') !== 0, 'not a character there is not');
  a.close();
};

parts.gameinfo = async () => {
  const a = await player('infoa');
  const info = async (name) => {
    a.mcp.send(0x06, u16(5), str(name));
    const r = await a.mcp.need(0x06);
    return { request: r.readUInt16LE(0), token: r.readUInt32LE(2), count: r[13], level: r[10], range: r[11], max: r[12], description: cstr(r, 46)[0] };
  };
  await a.createGame('look at me', '', 'come in', 5, 4);
  const got = await info('look at me');
  check(got.request === 5 && got.token !== 0xffffffff && got.count === 0 && got.level === 1 && got.range === 5 && got.max === 4 && got.description === 'come in', 'the panel of a game is answered');
  check((await info('not there')).token === 0xffffffff, 'a game there is not is said so');
  a.close();
};

parts.commands = async () => {
  const a = await player('cmda');
  const b = await player('cmdb');
  a.join('hall');
  await a.events();
  b.join('hall');
  await a.events();
  await b.events();
  // What the client shows for a line typed: the events of that line. Spaced for the chat limit.
  const say = async (c, line) => { await sleep(600); c.say(line); return c.events(); };
  const info = async (line, pattern) => {
    const got = await say(a, line);
    check(got.some(([id, , text]) => id === 18 && pattern.test(text)), `${line}: ${got.map((e) => e[2]).join(' / ')}`);
  };
  const error = async (line, pattern) => {
    const got = await say(a, line);
    check(got.some(([id, , text]) => id === 19 && pattern.test(text)), `${line}: ${got.map((e) => e[2]).join(' / ')}`);
  };
  await info('/help', /\/who/);
  await info('/?', /\/whois/);
  await info('/who hall', /cmda.*cmdb/);
  await info('/users', /^2 logged on, \d+ games/);
  await info('/whois cmdb', /Hcmdb \(\*cmdb\) is in channel hall/);
  await info('/where Hcmdb', /in channel hall/);
  await info('/whoami', /You are Hcmda/);
  await info('/time', /Realm time/);
  await info('/squelch *cmdb', /has been squelched/);
  await info('/unsquelch cmdb', /no longer squelched/);
  await info('/ignore cmdb', /has been squelched/);
  await error('/kick cmdb', /no channel operators/);
  await error('/ban cmdb', /no channel operators/);
  await error('/nonsense', /\/help lists/);
  await error('/w nobody hi', /not logged on/);
  check((await say(b, '/me waves')).some(([id, user, text]) => id === 23 && user === 'cmdb' && text === 'waves') &&
    (await a.events()).some(([id]) => id === 23), '/me is an emote to the channel');
  check((await say(a, '/w Hcmdb by character')).some(([id]) => id === 10) &&
    (await b.events()).some(([id, user, text]) => id === 4 && user === 'cmda' && text === 'by character'), 'a whisper by character name');
  await say(b, '/away lunch');
  check((await say(a, '/w cmdb hi')).some(([id, , text]) => id === 18 && /away \(lunch\)/.test(text)), 'a whisper to one who is away is told so');
  await say(b, '/away');
  await say(b, '/dnd busy');
  await b.events();
  check((await say(a, '/w cmdb hi')).some(([id, , text]) => id === 18 && /unavailable \(busy\)/.test(text)) &&
    !(await b.events()).some(([id]) => id === 4), 'do not disturb gets no whisper');
  await say(b, '/dnd');

  // In a game the client has sent SID_LEAVECHAT and types its commands all the same.
  check(await b.createGame('cmd game') === 0, 'a game');
  b.mcp.send(0x04, u16(3), str('cmd game'), str(''));
  await b.mcp.need(0x04);
  b.bncs.send(0x10);
  await a.events();
  await info('/whois cmdb', /is in the game cmd game/);
  await say(a, '/w cmdb are you there');
  check((await b.events()).some(([id, , text]) => id === 4 && text === 'are you there'), 'a whisper reaches a player in a game');
  check((await say(b, '/whoami')).some(([id, , text]) => id === 18 && /in the game cmd game/.test(text)), 'a command typed in a game is answered');
  check((await say(b, '/w cmda yes')).some(([id]) => id === 10) &&
    (await a.events()).some(([id, , text]) => id === 4 && text === 'yes'), 'and whispers from it arrive');
  a.close();
  b.close();
};

parts.friends = async () => {
  const a = await player('frda');
  const b = await player('frdb');
  b.join('pals');
  await b.events();
  const say = async (line) => { await sleep(600); a.say(line); return (await a.events()).map((e) => e[2]).join(' / '); };
  const is = async (line, pattern) => { const got = await say(line); check(pattern.test(got), `${line}: ${got}`); };
  await is('/f list', /empty/);
  await is('/f add frdb', /frdb was added/);
  await is('/f a nosuchone', /nosuchone was added/);
  await is('/f add frdb', /already/);
  await is('/f add frda', /yourself/);
  await is('/f add ../x', /Name an account/);
  await is('/f list', /frdb: in channel pals \/ nosuchone: offline/);
  await is('/f msg evening all', /evening all/);
  check((await b.events()).some(([id, user, text]) => id === 4 && user === 'frda' && text === 'evening all'), '/f msg reaches a friend');
  check(readFileSync(join(data, 'accounts/frda.friends'), 'utf8') === 'frdb\nnosuchone\n', 'the list is kept with the account');
  await is('/f remove frdb', /removed/);
  await is('/f remove frdb', /not on your/);
  await is('/f msg anyone', /None of your friends/);
  a.close();
  b.close();
};

parts.motd = async () => {
  const a = await player('motda');
  const news = async () => { a.bncs.send(0x46, u32(0)); const r = await a.bncs.need(0x46); return [r[0], cstr(r, 17)[0]]; };
  const panel = async () => { a.mcp.send(0x12); return cstr(await a.mcp.need(0x12), 1)[0]; };
  check((await panel()).includes('/help') && (await news()).join().includes('/help'), 'the default message of the day');
  writeFileSync(join(data, 'motd.txt'), 'Cows at nine.\r\nBring a leg.\x07\n');
  check(await panel() === 'Cows at nine.\nBring a leg.', 'the host\'s message in the lobby');
  check((await news()).join('|') === '1|Cows at nine.\nBring a leg.', 'and in the news panel');
  rmSync(join(data, 'motd.txt'));
  a.close();
};

parts.ladder = async () => {
  // Three ladder characters and one that is not, each with a save that has experience in it.
  const made = [];
  for (const [account, hero, cls, experience] of [['lada', 'Alpha', 1, 500], ['ladb', 'Beta', 4, 9000], ['ladc', 'Gamma', 1, 70], ['ladd', 'Offside', 1, 1e9]]) {
    const c = await player(account, { hero, cls, flags: account === 'ladd' ? 0x20 : 0x60 });
    const path = join(data, 'chars', account, `${hero.toLowerCase()}.d2s`);
    const save = Buffer.alloc(765 + 16);
    readFileSync(path).copy(save, 0, 0, 335);
    save.write('gf', 765, 'latin1');
    let bit = 767 * 8;
    for (const [value, width] of [[13, 9], [experience, 32], [0x1ff, 9]]) {
      for (let i = 0; i < width; i++, bit++) save[bit >> 3] |= (Math.floor(value / 2 ** i) % 2) << (bit & 7);
    }
    writeFileSync(path, save);
    made.push(c);
  }
  const [a] = made;
  const board = async (id, ...parts) => {
    a.mcp.send(id, ...parts);
    const r = await a.mcp.read(0x11, 1000);
    if (!r) return null;
    const total = r.readUInt16LE(1);
    if (!total) return { mode: r[0], rows: [] };
    const d = r.subarray(7);
    const rows = Array.from({ length: d.readUInt32LE(4) }, (_, i) => {
      const at = 12 + 28 * i;
      return [cstr(d, at + 12)[0], Number(d.readBigUInt64LE(at)), d.readUInt32LE(at + 8) & 0xf];
    });
    return { mode: r[0], start: d.readUInt32LE(0), total: total === d.length, rows };
  };
  const all = await board(0x11, u8(0x1b), u16(0));
  check(all?.total && all.start === 0 && all.rows.map((r) => r.join(':')).join(' ') === 'Beta:9000:4 Alpha:500:1 Gamma:70:1', `the expansion ladder: ${JSON.stringify(all?.rows)}`);
  check((await board(0x11, u8(0x1d), u16(0)))?.rows.map((r) => r[0]).join() === 'Alpha,Gamma', 'and one class of it');
  check(await board(0x11, u8(0x09), u16(0)) === null, 'an empty board keeps its dashes');
  const found = await board(0x16, u32(0, 1), str('gamma'));
  check(found?.mode === 0x1b && found.rows.length === 3, 'a search finds the page of a name');
  check((await board(0x16, u32(0, 1), str('Offside')))?.rows.length === 0, 'and says a name is not on the ladder');
  made.forEach((c) => c.close());
};

parts.idle = async () => {
  await stop();
  await start(['--idle', '6']);
  const a = await player('idlea');
  const answer = async () => { for (let body; (body = await a.bncs.read(0x25, 0));) a.bncs.send(0x25, body); };
  for (let i = 0; i < 130; i++, await sleep(100)) await answer();
  check(!a.bncs.closed && !a.mcp.closed, 'a client that answers the ping is kept, and its realm connection with it');
  await sleep(9000);
  check(a.bncs.closed, 'one that answers nothing is dropped');
  a.close();
  await stop();
  await start();
};

// The host's command, beside the running realm.
const reset = (account) => spawnSync('docker', inImage(['--data', '/accounts', '--reset-password', account]), { encoding: 'utf8' });

parts.reset = async () => {
  const c = await new Client().connect();
  await c.create('forgot', 'the-old-one');
  const issued = reset('forgot');
  const code = /Reset code for forgot: ([A-Z2-9]{10})/.exec(issued.stdout)?.[1];
  check(issued.status === 0 && !!code, 'the host gets a code');
  check(!log.includes(code) && !readFileSync(join(data, 'accounts/forgot.reset')).includes(code), 'kept as a verifier, in no log');
  check(reset('nobody').status !== 0 && reset('../forgot').status !== 0, 'no code for no account');
  check(await c.changePassword('forgot', 'AAAAAAAAAA', 'stolen') === 2, 'a wrong code changes nothing');
  check(await c.changePassword('forgot', 'the-old-one', 'the-old-one') === 0, 'and the owner\'s own password is asked next');
  reset('forgot').status;
  const second = /: ([A-Z2-9]{10})/.exec(reset('forgot').stdout)[1];
  check(await c.changePassword('forgot', second.toLowerCase(), 'brand-new-one') === 0, 'the code, typed in either case, sets a new password');
  check(await c.changePassword('forgot', second, 'again') === 2, 'once only');
  const d = await new Client().connect();
  check(await d.logon('forgot', 'the-old-one') === 2 && await d.logon('forgot', 'brand-new-one') === 0, 'the new password logs on');
  c.close();
  d.close();

  // A character and its save are nothing to a reset.
  const owner = await player('owner');
  owner.close();
  const save = () => readFileSync(join(data, 'chars/owner/howner.d2s'));
  const before = save();
  await c.connect();
  await c.create('other', 'pw-other');
  const codeOf = (name) => /: ([A-Z2-9]{10})/.exec(reset(name).stdout)[1];
  const theirs = codeOf('owner');
  check(await c.changePassword('other', theirs, 'stolen') === 2, 'a code is nothing for another account');
  codeOf('other');
  check(await c.changePassword('other', theirs, 'stolen') === 2, 'nor beside that account\'s own code');
  check(await c.changePassword('owner', theirs, 'owner-new') === 0, 'and works for its own');
  check(save().equals(before), 'the character\'s save is byte for byte as it was');
  await c.logon('owner', 'owner-new');
  check(await c.realm() === 0 && await c.choose('Howner') === 0, 'and is played under the new password');
  c.close();

  // A code ends after a day.
  const old = codeOf('owner');
  const path = join(data, 'accounts/owner.reset');
  const file = readFileSync(path);
  const day = file.readBigInt64LE(64) - BigInt(Math.floor(Date.now() / 1000));
  check(day > 86000n && day <= 86400n, 'it is good for a day');
  file.writeBigInt64LE(BigInt(Math.floor(Date.now() / 1000) - 1), 64);
  writeFileSync(path, file);
  await c.connect();
  check(await c.changePassword('owner', old, 'too-late') === 2 && !existsSync(path), 'an ended one does nothing and is removed');

  // Guessing: the logon's limits, ten wrong from one address for one account.
  const last = codeOf('other');
  const answers = [];
  for (let i = 0; i < 12; i++) answers.push(await c.changePassword('other', `WRONG${i}WRONG`, 'x'));
  check(answers.slice(-3).every((a) => a !== 0) && await c.changePassword('other', last, 'x') !== 0 && await c.changePassword('other', last, 'x') !== 0,
    `after ten wrong ones not even the code is taken: ${answers.join()}`);
  check(await c.changePassword('nobody', last, 'x') === 1 && await c.logon('nobody', 'x') === 1, 'an account there is not answers as the logon screen already does');
  c.close();
};

parts.limit = async () => {
  const c = await new Client().connect();
  const answers = [];
  for (let i = 0; i < 11; i++) answers.push(await c.create(`many${'abcdefghijk'[i]}`, 'pw-many'));
  check(answers.slice(0, 10).every((a) => a === 0) && answers[10] === 0x20, `the eleventh account in an hour is refused for what it is: ${answers.join()}`);
  c.close();
};

parts.email = async () => {
  const kept = (name) => { const p = join(data, 'accounts', `${name}.email`); return existsSync(p) ? readFileSync(p, 'utf8') : null; };
  const c = await new Client().connect();
  await c.create('mailed', 'pw-mailed');
  await c.logon('mailed', 'pw-mailed');
  check(c.askedEmail, 'the logon after making an account asks for an address');
  c.bncs.send(0x59, str('first@example.com'));
  await sleep(200);
  check(kept('mailed') === 'first@example.com', 'it is kept with the account');
  c.bncs.send(0x59, str('second@example.com'));
  await sleep(200);
  check(kept('mailed') === 'first@example.com', 'registered once');
  const say = async (line) => { await sleep(600); c.say(line); return (await c.events()).map((e) => e[2]).join(' / '); };
  await c.enter();
  check(/is registered/.test(await say('/email')), '/email says there is one, not what it is');
  c.close();

  const d = await new Client().connect();
  await d.logon('mailed', 'pw-mailed');
  check(!d.askedEmail, 'a later logon is not asked');
  d.close();

  // The login screen's two, before any logon.
  const e = await new Client().connect();
  const change = async (name, old, next) => { e.bncs.send(0x5b, str(name), str(old), str(next)); await sleep(200); return kept(name.toLowerCase()); };
  check(await change('mailed', 'wrong@example.com', 'thief@example.com') === 'first@example.com', 'Change Email needs the old address');
  check(await change('Mailed', 'FIRST@example.com', 'bad address') === 'first@example.com', 'and a new one that is an address');
  check(await change('mailed', 'first@example.com', 'new@example.com') === 'new@example.com', 'Change Email changes it');
  await change('nosuch', 'a@example.com', 'b@example.com');
  check(kept('nosuch') === null, 'and nothing for an account there is not');
  await change('mailed', 'x@example.com', 'y@example.com');
  check(await change('mailed', 'new@example.com', 'sixth@example.com') === 'new@example.com', 'five tries an hour');
  e.bncs.send(0x5a, str('mailed'), str('new@example.com'));
  e.bncs.send(0x5a, str('nosuch'), str('new@example.com'));
  await sleep(200);
  check(!e.bncs.closed && !existsSync(join(data, 'accounts/mailed.reset')), 'Get New Password is taken, and with no mail does nothing');
  e.close();

  const f = await new Client().connect();
  await f.logon('mailed', 'pw-mailed');
  await f.enter();
  c.bncs = f.bncs;
  await say('/email none');
  check(kept('mailed') === null, '/email none removes it');
  await say('/email late@example.com');
  check(kept('mailed') === 'late@example.com', 'and /email adds one');
  check(!/@example\.com/.test(log), 'no address is in the log');
  f.close();
};

// With D2_OLD_BIN, a d2realm of the version before: the data folder it makes opens in this one.
parts.before = async () => {
  if (!process.env.D2_OLD_BIN) return console.log('     (no D2_OLD_BIN: not run)');
  await stop();
  bin = resolve(process.env.D2_OLD_BIN);
  await start();
  const a = await player('older', { hero: 'Oldhand', flags: 0x20 });
  check(await a.changePassword('older', 'pw-older', 'second-older') === 0, 'the old realm: an account, a character, a changed password');
  a.close();
  const b = await player('oldclassic', { hero: 'Plain', flags: 0 });
  b.close();
  await stop();
  const files = () => ['accounts/older.acct', 'chars/older/oldhand.d2s', 'chars/oldclassic/plain.d2s'].map((f) => readFileSync(join(data, f)));
  const made = files();
  bin = BIN;
  await start();
  const c = await new Client().connect();
  check(await c.logon('older', 'second-older') === 0 && !c.askedEmail, 'the new one: the password works, and no new screen');
  check(await c.realm() === 0 && await c.choose('Oldhand') === 0, 'the character is there and can be chosen');
  check(!!await c.enter(), 'and goes to chat');
  check(files().every((f, i) => f.equals(made[i])), 'nothing kept was rewritten');
  const d = await new Client().connect();
  check(await d.logon('oldclassic', 'pw-oldclassic') === 0 && await d.realm() === 0 && await d.choose('Plain') === 0, 'a classic character too');
  c.close();
  d.close();
};

const only = process.argv.slice(2);
if (import.meta.filename === resolve(process.argv[1])) {
  await start();
  try {
    for (const [name, part] of Object.entries(parts)) {
      if (only.length && !only.includes(name)) continue;
      console.log(`--- ${name}`);
      // A realm afresh for each: the limits (ten new accounts an address an hour) are in memory.
      await stop();
      await start();
      await part();
    }
    check(server.exitCode === null, 'the realm is still running');
  } catch (error) {
    console.log(error.stack ?? error);
    failed++;
  } finally {
    await stop();
    rmSync(data, { recursive: true, force: true });
  }
  console.log(failed ? `FAIL (${failed})` : 'PASS');
  process.exit(failed ? 1 : 0);
}
