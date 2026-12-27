// Restoring a backup (Restore.cpp) against a d2realm this test starts itself: everything and one
// account, with a player in a game meanwhile; files a restore must refuse; and a realm killed at
// each moment of the swap. No browser; the game server's port (4000) must be free. The kills need
// gdb, and a "docker run" whose process is the realm itself.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node restore.mjs
import { spawn } from 'node:child_process';
import { cpSync, existsSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { connect } from 'node:net';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { END, entries, entry } from '../../../../web/admin-tar.mjs';
import { askRealm, backup, restore } from '../../../../web/realm-admin.mjs';
import { Client, data, log, start, stop } from './protocol.mjs';

let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const socket = join(data, 'admin.sock');
const ask = (...words) => askRealm(socket, ...words);
const work = mkdtempSync(join(tmpdir(), 'd2-restore-'));
const binned = `bin/${Math.floor(Date.now() / 1000)}-0`; // dated now: the realm removes old ones

// The data folder as it is: path -> bytes, folders included.
function snapshot(root = data, under = '', out = new Map()) {
  for (const name of readdirSync(join(root, under)).sort()) {
    const path = under + name;
    if (path === 'admin.sock') continue;
    const found = statSync(join(root, path));
    if (found.isDirectory()) { out.set(`${path}/`, ''); snapshot(root, `${path}/`, out); } else out.set(path, readFileSync(join(root, path)).toString('hex'));
  }
  return out;
}
const differ = (a, b) => [...new Set([...a.keys(), ...b.keys()])].filter((k) => a.get(k) !== b.get(k));
const same = (a, b, what) => { const d = differ(a, b); check(!d.length, d.length ? `${what}: differs in ${d.slice(0, 6).join(' ')}` : what); };

async function take(name) {
  const parts = [];
  await backup(socket, { write: (p) => { parts.push(Buffer.from(p)); return true; } }, () => {});
  const path = join(work, name);
  writeFileSync(path, Buffer.concat(parts));
  return path;
}
const put = (tar, account, ready = () => {}) => restore(socket, account ? ['restore-account', account] : ['restore'], tar.length, [tar], ready);

async function player(name, hero) {
  const c = await new Client().connect();
  await c.create(name, `pw-${name}`);
  if (await c.logon(name, `pw-${name}`)) throw new Error(`${name} cannot log on`);
  if (await c.realm()) throw new Error(`${name}: not on the realm`);
  await c.character(hero);
  await c.choose(hero);
  await c.enter();
  return c;
}
const logon = async (name) => {
  const c = await new Client().connect();
  const status = await c.logon(name, `pw-${name}`);
  c.close();
  return status;
};

// Into a game on the game server, as hostile.mjs does it: the logon, the join act and entering.
async function play(c, hero, game) {
  c.mcp.send(0x04, Buffer.from([3, 0]), Buffer.from(`${game}\0\0`));
  const r = await c.mcp.need(0x04);
  if (r.readUInt32LE(14)) throw new Error(`join refused ${r.readUInt32LE(14)}`);
  const s = connect(4000, '127.0.0.1');
  s.on('error', () => {}).on('data', () => {});
  await new Promise((ok) => { s.once('connect', ok); });
  const hello = Buffer.alloc(16 + 0);
  hello.write(hero, 'latin1');
  const logonPacket = Buffer.alloc(1 + 4 + 2 + 1 + 4 + 8 + 1);
  logonPacket[0] = 0x68;
  r.copy(logonPacket, 1, 10, 14);
  r.copy(logonPacket, 5, 2, 4);
  logonPacket[7] = 4;
  logonPacket.writeUInt32LE(0x0e, 8);
  Buffer.from('50cc5dedb619a591', 'hex').copy(logonPacket, 12);
  for (const m of [Buffer.concat([logonPacket, hello]), Buffer.from([0x6b]), Buffer.from([0x6a])]) { s.write(m); await sleep(300); }
  return s;
}

// A tar of given entries; a header may be bent after it is made.
const tarOf = (list) => Buffer.concat([...list, END]);
const bend = (buffer, at, text) => {
  const copy = Buffer.from(buffer);
  copy.write(text, at, 'latin1');
  copy.fill(' ', 148, 156);
  copy.write(`${copy.subarray(0, 512).reduce((a, b) => a + b, 0).toString(8).padStart(6, '0')}\0 `, 148, 'latin1');
  return copy;
};

await start(['--admin', '/accounts/admin.sock']);
try {
  const anna = await player('anna', 'Annabel');
  const bob = await player('bob', 'Bobby');
  await bob.character('Bobsor', 1);
  await ask('news', 'from before');
  await ask('ban', 'bob', 1);
  writeFileSync(join(data, 'accounts', 'anna.email'), 'anna@example.com');
  writeFileSync(join(data, 'accounts', 'anna.friends'), 'bob\n');
  writeFileSync(join(data, 'channels.json'), '{"arrival":"hall"}');
  writeFileSync(join(data, 'rules'), 'games 3\n');
  for (const [folder, file] of [[binned, 'info'], [`${binned}/accounts`, 'gone.acct'], ['seasons/1', 'standings']]) {
    mkdirSync(join(data, folder), { recursive: true });
    writeFileSync(join(data, folder, file), `kept ${file}\n`);
  }
  writeFileSync(join(data, 'stray thing'), 'not the realm’s');
  anna.close();
  await sleep(300);
  const tarPath = await take('one.tar');
  const tar = readFileSync(tarPath);
  rmSync(join(data, 'stray thing'));
  const before = snapshot();
  const names = [];
  for await (const e of entries(tarPath)) names.push(e.name);
  check(['accounts/anna.acct', 'chars/bob/bobsor.d2s', 'names/bobsor', 'banned-addresses', `${binned}/accounts/gone.acct`, 'seasons/1/standings', 'rules']
    .every((n) => names.includes(n)) && !names.includes('stray thing'), 'the backup holds what the realm writes, and no stray file');

  // Everything changes.
  await ask('unban', 'bob');
  await ask('delete', 'anna');
  await ask('news', 'from after');
  rmSync(join(data, 'bin'), { recursive: true });
  writeFileSync(join(data, 'channels.json'), '{}');
  writeFileSync(join(data, 'seasons', 'later'), 'x');
  const carl = await player('carl', 'Carla');
  const bob2 = await new Client().connect();
  check(await bob2.logon('bob', 'pw-bob') === 0, 'bob logs on');
  await bob2.realm();
  await bob2.choose('Bobby');
  await bob2.enter();
  check(await bob2.createGame('long') === 0, 'a game is made');
  const game = await play(bob2, 'Bobby', 'long');
  await sleep(1500);
  check((await ask('state')).games[0]?.players.map((p) => p.name).join() === 'Bobby', 'and he is in it');
  const fresh = readFileSync(join(data, 'chars/bob/bobby.d2s')).length;

  // A file that must be refused changes nothing, and nobody is put out.
  const good = [entry('accounts/'), entry('chars/'), entry('names/')];
  const acct = entry('accounts/eve.acct', Buffer.alloc(64));
  const changed = snapshot();
  const refused = {
    'cut short': tar.subarray(0, tar.length - 1500),
    'cut in a file': tar.subarray(0, 700),
    'no end': tar.subarray(0, tar.length - 1024),
    'a wrong checksum': Buffer.concat([tar.subarray(0, 512), Buffer.from([tar[512] ^ 1]), tar.subarray(513)]),
    'a way up': tarOf([...good, entry('accounts/../../up', Buffer.from('x'))]),
    'a way up from the top': tarOf([...good, entry('../up', Buffer.from('x'))]),
    'an absolute path': tarOf([...good, entry('/tmp/up', Buffer.from('x'))]),
    'a symbolic link': tarOf([...good, bend(entry('motd.txt'), 156, '2')]),
    'a hard link': tarOf([...good, bend(entry('motd.txt'), 156, '1')]),
    'a huge size': tarOf([...good, bend(entry('motd.txt'), 124, '77777777777')]),
    'a long save': tarOf([...good, entry('chars/eve/'), entry('chars/eve/evil.d2s', Buffer.alloc(8193))]),
    'a base-256 size': tarOf([...good, bend(entry('motd.txt'), 124, '\x80')]),
    'a bad account name': tarOf([...good, entry('accounts/e.v.e.acct', Buffer.alloc(64))]),
    'a capital': tarOf([...good, entry('accounts/Eve.acct', Buffer.alloc(64))]),
    'a bad character name': tarOf([...good, entry('chars/eve/'), entry('chars/eve/e1.d2s', Buffer.alloc(400))]),
    'a name file of nonsense': tarOf([...good, entry('names/evil', Buffer.from('../../x'))]),
    'a season two thousand million': tarOf([...good, entry('seasons/'), entry('seasons/current', Buffer.from('2147483000\n1\nLong\n'))]),
    'an end of the last season there can be': tarOf([...good, entry('seasons/'), entry('seasons/journal', Buffer.from('9999\n1\nLong\n'))]),
    'a season of no number':tarOf([...good, entry('seasons/'), entry('seasons/journal', Buffer.from('x\n1\nLong\n'))]),
    'nested too deep': tarOf([...good, entry('bin/a/b/c/d/e/f', Buffer.from('x'))]),
    'a folder of its own': tarOf([...good, entry('other/'), entry('other/x', Buffer.from('x'))]),
    'a dot file': tarOf([...good, entry('.restore/journal', Buffer.from('out\n'))]),
    'the same file twice': tarOf([...good, acct, acct]),
    'a file where a folder is': tarOf([...good, entry('bin', Buffer.from('x')), entry('bin/1/info', Buffer.from('x'))]),
    'no accounts folder': tarOf([entry('motd.txt', Buffer.from('x'))]),
    'more after the end': Buffer.concat([tarOf(good), acct, END]),
    'not a tar': Buffer.alloc(5000, 'z'),
  };
  for (const [what, bytes] of Object.entries(refused)) {
    let out = false;
    const said = await put(bytes, undefined, () => { out = true; });
    const d = differ(changed, snapshot()).filter((p) => !p.startsWith('chars/bob/'));
    check(said.error && !out && !d.length && !existsSync(join(data, '.restore')) && !existsSync(join(work, 'up')), `refused: ${what} (${said.error ?? JSON.stringify(said)})`);
  }
  check((await ask('restore', 2e9)).error && (await ask('restore', 'x')).error, 'refused: too large, and no size');
  const half = connect(socket, () => { half.write(`restore ${tar.length}\n`); half.write(tar.subarray(0, 2000)); setTimeout(() => half.destroy(), 200); });
  await sleep(500);
  check(!existsSync(join(data, '.restore')), 'an upload that stops leaves nothing');
  check(!game.destroyed && !carl.bncs.closed && !bob2.bncs.closed && (await ask('state')).games[0]?.players.length === 1, 'and everybody still plays');

  // Everything, with him in the game.
  let between = null;
  let online = null;
  const said = await put(tar, undefined, async () => {
    online = await ask('state');
    check(await logon('carl').catch(() => 'out') === 'out', 'nobody gets in while it waits');
    between = await take('between.tar');
  });
  check(said.restored === true, `restored (${said.error ?? ''})`);
  check(online.online.length === 0 && online.games.every((g) => !g.players.length), 'everybody was out before anything changed');
  await sleep(300);
  check(carl.bncs.closed && bob2.bncs.closed, 'their connections are closed');
  let save = null;
  for await (const e of entries(between)) if (e.name === 'chars/bob/bobby.d2s') save = e.data;
  check(save && save.length > fresh, `the backup taken meanwhile has him as stored on the way out (${fresh} -> ${save?.length} bytes)`);
  same(before, snapshot(), 'every file has the same bytes again, and nothing else is there');
  check((await ask('accounts', 0, '', 1)).accounts.map((a) => a.name).join() === 'bob', 'the ban is back');
  check(await new Client().connect().then(() => false, () => true), 'and the banned address, which was in memory');
  await ask('unban', 'bob');
  check(await logon('anna') === 0 && await logon('carl') !== 0, 'the deleted account logs on, the newer one does not exist');

  // One account.
  await put(tar);
  await ask('unban', 'bob');
  await ask('delete', 'anna');
  const dora = await player('dora', 'Annabel');
  dora.close();
  await sleep(200);
  let account = await put(tar, 'anna');
  check(/belongs to another account/.test(account.error ?? ''), `refused while the name is another's (${account.error})`);
  check(!existsSync(join(data, 'accounts/anna.acct')), 'and nothing came back');
  await ask('delete', 'dora');
  const erin = await player('erin', 'Erina');
  const keep = snapshot();
  account = await put(tar, 'ANNA');
  check(account.restored === true && !erin.bncs.closed, 'one account is put back while another plays');
  const want = new Map(keep);
  for (const [path, bytes] of before) if (/^(accounts\/anna\.|chars\/anna\/|names\/annabel$)/.test(path)) want.set(path, bytes);
  same(want, snapshot(), 'its files are those of the backup, the others untouched');
  check(await logon('anna') === 0, 'it logs on');
  check(/no account named/.test((await put(tar, 'nobody')).error ?? ''), 'refused: an account the backup does not have');
  erin.close();
  game.destroy();
  await stop();

  // A realm killed at each moment of the swap: the old data or the new, never a mixture. gdb stops
  // at the n-th entry into or return from rename(), and ends it there.
  const bin = resolve(process.env.D2_REALM_BIN ?? 'build-realm/d2realm');
  const mpq = resolve(process.env.D2_MPQ ?? 'mpq');
  const at = join(work, 'kill');
  const run = async (kill = null) => {
    const child = spawn('docker', ['run', '-v', `${bin}:/d2realm`, '-v', `${mpq}:/mpq`, '-v', `${at}:/accounts`, '-v', `${work}:/control`, 'none',
      '/d2realm', '--mpq', '/mpq', '--data', '/accounts', '--bncs-port', '26112', '--mcp-port', '26113', '--admin', '/control/kill.sock']);
    let said = '';
    child.stdout.on('data', (d) => { said += d; });
    child.stderr.on('data', (d) => { said += d; });
    const gone = new Promise((ok) => { child.once('exit', ok); });
    for (let i = 0; !said.includes('server up on'); i++) {
      await sleep(100);
      if (child.exitCode !== null || i > 600) throw new Error(said);
    }
    let gdb = null;
    if (kill !== null) {
      gdb = spawn('gdb', ['-batch', '-nx', '-p', `${child.pid}`, '-ex', 'catch syscall rename', '-ex', `ignore 1 ${kill}`,
        '-ex', 'echo READY\\n', '-ex', 'continue', '-ex', 'kill']);
      let told = '';
      gdb.stdout.on('data', (d) => { told += d; });
      gdb.stderr.on('data', (d) => { told += d; });
      for (let i = 0; !told.includes('READY'); i++) {
        await sleep(50);
        if (gdb.exitCode !== null || i > 400) throw new Error(`gdb: ${told}`);
      }
      await sleep(100);
    }
    return { stop: async () => {
      child.kill('SIGTERM');
      await gone;
      gdb?.kill();
    } };
  };
  mkdirSync(at);
  let realm = await run();
  await restore(join(work, 'kill.sock'), ['restore'], tar.length, [tar], () => {});
  const wanted = snapshot(at);
  // The old state: something else.
  const other = tarOf([entry('accounts/'), entry('chars/'), entry('names/'), entry('accounts/zed.acct', Buffer.alloc(64, 7)),
    entry('motd.txt', Buffer.from('the other')), entry('seasons/'), entry('seasons/now', Buffer.from('2'))]);
  await restore(join(work, 'kill.sock'), ['restore'], other.length, [other], () => {});
  const old = snapshot(at);
  await realm.stop();
  cpSync(at, join(work, 'start'), { recursive: true });
  const outcomes = [];
  for (const account of [undefined, 'anna']) {
    for (let n = 0; n < 80; n++) {
      rmSync(at, { recursive: true });
      cpSync(join(work, 'start'), at, { recursive: true });
      realm = await run(n);
      const alive = await restore(join(work, 'kill.sock'), account ? ['restore-account', account] : ['restore'], tar.length, [tar], () => {})
        .then((r) => Boolean(r.restored), () => false);
      await realm.stop();
      const again = await run();
      await again.stop();
      const now = snapshot(at);
      const full = account ? new Map([...old, ...[...wanted].filter(([p]) => /^(accounts\/anna\.|chars\/anna\/|names\/annabel$)/.test(p))]) : wanted;
      const is = !differ(now, old).length ? 'old' : !differ(now, full).length ? 'new' : `mixed: ${differ(now, full).slice(0, 5).join(' ')}`;
      outcomes.push(is);
      if (is.startsWith('mixed') || existsSync(join(at, '.restore'))) check(false, `killed at ${n}: ${is}`);
      if (alive) break;  // more renames than the swap has: it ran through
    }
    console.log(`     ${account ? 'one account' : 'everything'}: ${outcomes.join(' ')}`);
    check(outcomes.includes('old') && outcomes.at(-1) === 'new' && !outcomes.some((o) => o.startsWith('mixed')) && outcomes.length > 8,
      `killed at ${outcomes.length - 1} moments of ${account ? 'one account’s' : 'the'} swap: old or new each time`);
    outcomes.length = 0;
  }
} catch (error) {
  console.log(error.stack ?? error);
  console.log(log.slice(-3000));
  failed++;
} finally {
  await stop();
  rmSync(data, { recursive: true, force: true });
  rmSync(work, { recursive: true, force: true });
}
console.log(failed ? `FAIL (${failed})` : 'PASS');
process.exit(failed ? 1 : 0);
