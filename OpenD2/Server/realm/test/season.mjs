// The ladder and its seasons (AdminSeason.cpp), against a d2realm this test starts itself: the
// board as the game asks for it, characters taken off it, the date, and a season that ends with a
// player in a ladder game, and another that ends over a kill in the middle. No browser; the game
// server's port (4000) must be free.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node season.mjs
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { connect } from 'node:net';
import { join } from 'node:path';
import { crc32 } from 'node:zlib';
import { END, entry } from '../../../../web/admin-tar.mjs';
import { askRealm, backup, restore } from '../../../../web/realm-admin.mjs';
import { Client, data, log, start, stop } from './protocol.mjs';

let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const socket = join(data, 'admin.sock');
const ask = (...words) => askRealm(socket, ...words);
const args = ['--admin', '/accounts/admin.sock'];
const u32 = (...n) => { const b = Buffer.alloc(4 * n.length); n.forEach((v, i) => b.writeUInt32LE(v >>> 0, 4 * i)); return b; };
const u16 = (n) => { const b = Buffer.alloc(2); b.writeUInt16LE(n); return b; };
const str = (s) => Buffer.from(`${s}\0`, 'latin1');
async function until(what, ok, secs = 30) {
  for (let i = 0; i < secs * 20; i++) {
    if (await ok()) return true;
    await sleep(50);
  }
  console.log(`     (waited ${secs} s for ${what})`);
  return false;
}

// --- Saves.
const file = (account, hero) => join(data, 'chars', account, `${hero.toLowerCase()}.d2s`);
const read = (account, hero) => readFileSync(file(account, hero));
function checksum(save) {
  let sum = 0;
  for (const byte of Buffer.from(save).fill(0, 12, 16)) sum = (((sum << 1) | (sum >>> 31)) + byte) >>> 0;
  return sum;
}
// A header as the realm made it, with experience in its "gf" section and bytes of its own after.
function withExperience(header, experience) {
  const save = Buffer.alloc(765 + 64, 0);
  header.copy(save, 0, 0, 335);
  save.write('gf', 765, 'latin1');
  let bit = 767 * 8;
  for (const [value, width] of [[13, 9], [experience, 32], [0x1ff, 9]]) {
    for (let i = 0; i < width; i++, bit++) save[bit >> 3] |= (Math.floor(value / 2 ** i) % 2) << (bit & 7);
  }
  for (let i = 790; i < save.length; i++) save[i] = i * 7;
  save.writeUInt32LE(checksum(save), 12);
  return save;
}
// What a season's end may do to a save: the ladder bit, and the checksum again.
function converted(before, after) {
  if (before.length !== after.length || after.readUInt32LE(12) !== checksum(after) || after[0x24] !== (before[0x24] & ~0x40)) return false;
  const rest = (s) => Buffer.from(s).fill(0, 12, 16).fill(0, 0x24, 0x25);
  return rest(before).equals(rest(after));
}

// --- Players.
async function player(account, hero, { cls = 4, flags = 0x60 } = {}) {
  const c = await new Client().connect();
  await c.create(account, `pw-${account}`);
  if (await c.logon(account, `pw-${account}`)) throw new Error(`${account} cannot log on`);
  if (await c.realm()) throw new Error(`${account}: not on the realm`);
  await c.character(hero, cls, flags);
  await c.choose(hero);
  await c.enter();
  Object.assign(c, { hero, cls });
  return c;
}
// The names on a board of the game's, by its mode, or null when the realm keeps its dashes.
async function board(c, mode) {
  c.mcp.send(0x11, Buffer.from([mode]), u16(0));
  const r = await c.mcp.read(0x11, 800);
  if (!r || !r.readUInt16LE(1)) return r ? [] : null;
  const d = r.subarray(7);
  return Array.from({ length: d.readUInt32LE(4) }, (_, i) => d.toString('latin1', 24 + 28 * i, 40 + 28 * i).replace(/\0.*$/s, ''));
}
async function rank(c, hero) {
  c.mcp.send(0x16, u32(0, 1), str(hero));
  return (await c.mcp.need(0x11)).readUInt16LE(1) > 0;
}
// Joins a game through the realm and the game server, and stays: a ping every half second.
async function join_(c, game) {
  c.mcp.send(0x04, u16(3), str(game), str(''));
  const r = await c.mcp.need(0x04);
  if (r.readUInt32LE(14)) return { result: r.readUInt32LE(14) };
  const entered = () => log.split(`${c.hero} entered`).length - 1;
  const before = entered();
  const s = connect(4000, '127.0.0.1');
  s.closed_ = false;
  s.on('error', () => {});
  s.on('data', () => {});
  s.on('close', () => { s.closed_ = true; clearInterval(s.beat); });
  await new Promise((ok) => { s.once('connect', ok); });
  const name = Buffer.alloc(16);
  name.write(c.hero, 'latin1');
  for (const m of [Buffer.concat([Buffer.from([0x68]), u32(r.readUInt32LE(10)), u16(r.readUInt32LE(2)), Buffer.from([c.cls]), u32(0x0e),
    Buffer.from('50cc5dedb619a591', 'hex'), Buffer.from([0]), name]), Buffer.from([0x6b]), Buffer.from([0x6a])]) {
    s.write(m);
    await sleep(300);
  }
  s.beat = setInterval(() => { const ping = Buffer.alloc(13); ping[0] = 0x6d; ping.writeUInt32LE(Date.now() >>> 0, 1); s.write(ping); }, 500);
  return { result: 0, s, entered: await until(`${c.hero} to enter`, () => entered() > before, 10) };
}
const makeGame = async (c, name) => c.createGame(name);

const letters = (n) => [...n.toString(26).padStart(4, '0')].map((d) => 'abcdefghijklmnopqrstuvwxyz'[parseInt(d, 26)]).join('');
// Ladder characters written straight to disk: accounts of eight.
function crowd(header, tag, many) {
  const made = [];
  for (let i = 0; i < many; i++) {
    const account = `${tag}${letters(Math.floor(i / 8))}`;
    const hero = `${tag.toUpperCase()}${letters(i)}`;
    if (i % 8 === 0) {
      writeFileSync(join(data, 'accounts', `${account}.acct`), Buffer.alloc(64));
      mkdirSync(join(data, 'chars', account), { recursive: true });
    }
    const own = Buffer.from(header);
    own.fill(0, 0x14, 0x24);
    own.write(hero, 0x14, 'latin1');
    writeFileSync(file(account, hero), withExperience(own, 1000 + i));
    writeFileSync(join(data, 'names', hero.toLowerCase()), account);
    made.push([account, hero]);
  }
  return made;
}

// --- Stash pages (StashFile.h): shared ones, a page for each count, items the realm never reads.
function shared(...counts) {
  const lists = counts.map((n) => Buffer.concat([Buffer.from('JM'), u16(n), Buffer.alloc(4 * n, 0x5a)]));
  const body = Buffer.concat([Buffer.from('SSS\x0001', 'latin1'), u32(counts.length),
    ...lists.map((list) => Buffer.concat([Buffer.from('ST'), u32(1), Buffer.from([0]), list])),
    ...lists.map((list) => u32(list.length)), u32(counts.length)]);
  return Buffer.concat([body, u32(crc32(body)), Buffer.from('OD2P')]);
}
const stash = (account, name) => join(data, 'chars', account, name);
const holds = (account, name, want) => existsSync(stash(account, name)) && readFileSync(stash(account, name)).equals(want);

// --- Backups.
async function take() {
  const parts = [];
  await backup(socket, { write: (p) => { parts.push(Buffer.from(p)); return true; } }, () => {});
  return Buffer.concat(parts);
}
const put = (tar, account) => restore(socket, account ? ['restore-account', account] : ['restore'], tar.length, [tar], () => {});
// The data folder as it lies there, as a tar file: what somebody might copy by hand.
function copy(under = '', parts = []) {
  for (const found of readdirSync(join(data, under), { withFileTypes: true }).sort((a, b) => (a.name < b.name ? -1 : 1))) {
    const path = under + found.name;
    if (found.isDirectory()) { parts.push(entry(`${path}/`)); copy(`${path}/`, parts); }
    else if (found.isFile() && !path.endsWith('.new')) parts.push(entry(path, readFileSync(join(data, path))));
  }
  return under ? parts : Buffer.concat([...parts, END]);
}

await start(args);
try {
  // Offline characters of each kind, their saves made before the board is first asked for.
  const kinds = [['anna', 'Alpha', 0x60, 500], ['bert', 'Beta', 0x60, 9000], ['cora', 'Offy', 0x60, 700], ['dora', 'Classy', 0x40, 80], ['emil', 'Hardy', 0x64, 90]];
  for (const [account, hero, flags, experience] of kinds) {
    const c = await player(account, hero, { cls: 1, flags });
    writeFileSync(file(account, hero), withExperience(read(account, hero), experience));
    c.close();
  }
  const soft = await player('soft', 'Softie', { flags: 0x20 });
  const lad = await player('ladd', 'Runner');

  // The board in the game, and taking one off it.
  check((await board(lad, 0x1b))?.join() === 'Beta,Offy,Alpha,Runner', 'the board: expansion ladder');
  check((await board(lad, 0x13))?.join() === 'Hardy' && (await board(lad, 0x09))?.join() === 'Classy', 'hardcore and classic have their own');
  check(await rank(lad, 'Offy'), 'a search finds one');
  check(!(await ask('ladder-off', 'offy')).error, 'taken off');
  check((await board(lad, 0x1b))?.join() === 'Beta,Alpha,Runner', 'and gone from the game’s board at once');
  check((await board(lad, 0x1d))?.join() === 'Beta,Alpha', 'and from the class’s board');
  check(!(await rank(lad, 'Offy')), 'and a search does not find it');
  check(read('cora', 'Offy')[0x24] & 0x40, 'it stays a ladder character');
  check((await ask('season')).off.map((o) => `${o.name} ${o.account}`).join() === 'offy cora', 'the page is told who is off');
  check((await ask('ladder', 0x20, -1, 0)).rows.map((r) => r.name).join() === 'Beta,Alpha,Runner', 'the page sees the same board');
  check((await ask('ladder', 0x20, -1, 1)).rows[0].rank === 2, 'from the second rank');
  check(Boolean((await ask('ladder-off', 'Softie')).error) && Boolean((await ask('ladder-off', 'Nobody')).error), 'only a ladder character can be taken off');
  check(!(await ask('ladder-on', 'Offy')).error && (await board(lad, 0x1b))?.join() === 'Beta,Offy,Alpha,Runner', 'put back, and on the board again');
  await ask('ladder-off', 'Offy');

  // The date.
  check(!(await ask('season-name', 'First steps')).error && (await ask('season')).name === 'First steps', 'the season has a name');
  check(Boolean((await ask('season-name', '   ')).error) && Boolean((await ask('season-name', 'x'.repeat(31))).error), 'not an empty or long one');
  const later = Math.floor(Date.now() / 1000) + 3600;
  check(Boolean((await ask('season-date', 5, 'Old')).error), 'a date gone by is refused');
  check(!(await ask('season-date', later, 'Second')).error, 'a date is set');
  lad.close();
  soft.close();
  await stop();
  await start(args);
  let s = await ask('season');
  check(s.date === later && s.next === 'Second' && !s.changing, 'and survives a restart');
  check(!(await ask('season-date', 0)).error && (await ask('season')).date === 0, 'and can be taken back');

  // A season ends with a ladder character in a game, which has stash pages.
  check(!(await ask('rules-set', 'stash-pages', '1')).error, 'stash pages are turned on');
  writeFileSync(stash('ladd', 'ladder.sss'), shared(2, 1));
  writeFileSync(stash('ladd', 'softcore.sss'), shared(3));
  const hosts = await player('soft', 'Softie', { flags: 0x20 });
  const runner = await player('ladd', 'Runner');
  check(await makeGame(hosts, 'plain') === 0 && await makeGame(runner, 'race') === 0, 'two games, one of the ladder');
  const calm = await join_(hosts, 'plain');
  const race = await join_(runner, 'race');
  check(calm.entered && race.entered, 'both are in their games');
  await sleep(1000);
  const before = kinds.map(([account, hero]) => [account, hero, read(account, hero)]);
  const marks = log.length;
  check(!(await ask('season-end', 'Second')).error, 'the season is ended');
  check(await until('the end', async () => !(await ask('season')).changing, 5), 'and done, though others are in a game');
  check(await until('the game to close', () => race.s.closed_, 5), 'the ladder player is put out');
  check(log.slice(marks).indexOf('saved Runner') >= 0, 'and saved first');
  check(!calm.s.closed_, 'the other stays in their game');
  check(/saved Runner: \d+ bytes, \d+ and \d+ of stash pages\n/.test(log.slice(marks)) && existsSync(stash('ladd', 'runner.d2x')), 'the game server stored its stash pages with it');
  check(holds('ladd', 'softcore.sss', shared(3, 2, 1)) && !existsSync(stash('ladd', 'ladder.sss')), 'the ladder’s shared pages are added after the others, once');
  const stored = readFileSync(join(data, 'seasons/1/before/ladd.runner.d2s'));
  check(stored.length > 335 && (stored[0x24] & 0x40) && converted(stored, read('ladd', 'Runner')), 'as the game stored them, they are no longer ladder and otherwise the same');
  check(before.every(([account, hero, was]) => converted(was, read(account, hero)) && !(read(account, hero)[0x24] & 0x40)), 'every other ladder save too');
  check(await board(runner, 0x1b) === null && await board(runner, 0x09) === null && await board(runner, 0x13) === null, 'the new board is empty');
  s = await ask('season');
  check(s.id === 2 && s.name === 'Second' && !s.off.length, 'the new season has its name');
  const past = (await ask('seasons')).seasons;
  check(past.length === 1 && past[0].name === 'First steps' && past[0].ended >= past[0].started, 'the old one is listed');
  const rows = async (id, kind, cls) => (await ask('season-standings', id, kind, cls, 0)).rows.map((r) => r.name).join();
  check(await rows(1, 0x20, -1) === 'Beta,Alpha,Runner' && await rows(1, 0, -1) === 'Classy' && await rows(1, 0x24, -1) === 'Hardy'
    && await rows(1, 0x20, 1) === 'Beta,Alpha' && await rows(1, 0x20, 4) === 'Runner', 'its standings are kept by kind and class, without the one taken off');
  check(await makeGame(runner, 'after') === 0, 'the converted character makes a game');
  const again = await join_(runner, 'after');
  check(again.entered, 'and the game server takes the save');
  await sleep(1000);
  const left_ = log.length;
  again.s?.destroy();
  check(await until('its save', () => /saved Runner: .* of stash pages\n/.test(log.slice(left_)), 30), 'saved with its pages as it leaves');
  check(holds('ladd', 'softcore.sss', shared(3, 2, 1)) && !/NOT STORED/.test(log), 'the pages come back from the game as they were');
  check(!(await ask('rules-set', 'stash-pages', '0')).error && existsSync(stash('ladd', 'runner.d2x')), 'turned off, the files stay');
  calm.s?.destroy();
  race.s?.destroy();
  hosts.close();
  runner.close();
  await sleep(500);

  // A season with many, a character made meanwhile, and a kill in the middle.
  const host = await player('soft', 'Softie', { flags: 0x20 });
  const header = read('anna', 'Alpha');
  header[0x24] |= 0x40;
  const many = crowd(header, 'q', Number(process.env.D2_CROWD ?? 1000));
  const flagged = () => many.filter(([a, h]) => read(a, h)[0x24] & 0x40).length;
  const first = many.map(([a, h]) => read(a, h));
  const owners = [...new Set(many.map(([a]) => a))];
  for (const a of owners) {
    writeFileSync(stash(a, 'ladder.sss'), shared(2));
    writeFileSync(stash(a, 'softcore.sss'), shared(1));
  }
  check(!(await ask('season-end', 'Third')).error, 'a second season is ended');
  const late = await player('late', 'Newcomer');
  check((await ask('season')).changing, 'while it is under way');
  check(await makeGame(late, 'early') === 0x22, 'no ladder game is made');
  check(await makeGame(host, 'meanwhile') === 0, 'others play on');
  check(Boolean((await ask('season-end', 'Twice')).error) && Boolean((await ask('ladder-off', 'Newcomer')).error), 'it cannot be ended twice');
  await until('some to be done', async () => (await ask('season')).done > 40);
  await stop('SIGKILL');
  const left = flagged();
  check(left > 0 && left < many.length, `killed in the middle: ${left} of ${many.length} still to do`);
  await start(args);
  check((await ask('season')).changing, 'it goes on after the restart');
  check(await until('the end', async () => !(await ask('season')).changing, 600), 'and is done');
  check(flagged() === 0 && many.every(([a, h], i) => converted(first[i], read(a, h))), 'all of them, nothing else changed');
  check(owners.every((a) => holds(a, 'softcore.sss', shared(1, 2)) && !existsSync(stash(a, 'ladder.sss'))), `the shared pages of ${owners.length} accounts too, none twice`);
  check(read('late', 'Newcomer')[0x24] & 0x40, 'the one made meanwhile is of the new season');
  const before_ = (id) => join(data, `seasons/${id}/before`);
  check(readdirSync(before_(2)).length === many.length, 'each save as it was is kept beside the season');
  const taken = await take();
  check(taken.includes('seasons/2/standings') && !taken.includes('seasons/2/before'), 'and in no backup');
  const second = await ask('season-standings', 2, 0x20, -1, 0);
  check(second.found === many.length && second.rows[0].experience === 1000 + many.length - 1, `the standings hold each once: ${second.found}`);
  host.close();
  late.close();

  // A season that ends on its date.
  check(!(await ask('season-date', Math.floor(Date.now() / 1000) + 3, 'Fourth')).error, 'a date a moment ahead');
  check(await until('the date', async () => (await ask('season')).id === 4, 15), 'the season ends by itself');
  s = await ask('season');
  check(s.name === 'Fourth' && !s.date && !(read('late', 'Newcomer')[0x24] & 0x40), 'with the name given, and the date is gone');
  check(await rows(3, 0x20, -1) === 'Newcomer' && await rows(1, 0x20, -1) === 'Beta,Alpha,Runner', 'each season keeps its own standings');
  check(existsSync(join(data, 'seasons/current')) && !existsSync(join(data, 'seasons/journal')), 'no journal is left');

  // Backups and restores around a season's end.
  const ladders = crowd(header, 'r', 400);
  const still = () => ladders.filter(([a, h]) => read(a, h)[0x24] & 0x40).length;
  const originals = ladders.map(([a, h]) => read(a, h));
  check(!(await ask('ladder-off', ladders[399][1])).error, 'one of them is taken off');
  const date = Math.floor(Date.now() / 1000) + 3600;
  await ask('season-date', date, 'Restored');
  // The date of the backup below will have passed when it comes back.
  const short = Math.floor(Date.now() / 1000) + 8;
  await ask('season-date', short, 'Never');
  const old = await take();
  await ask('season-date', 0);
  const boardThen = (await ask('ladder', 0x20, -1, 0)).rows.map((r) => r.name).join();

  const slow = connect(socket);
  await new Promise((ok) => { slow.once('connect', ok); });
  slow.write('backup\n');
  await sleep(500);
  check(!(await ask('season-end', 'Fifth')).error, 'ended while a backup is being taken');
  let tail = Buffer.alloc(0);
  slow.on('data', (d) => { tail = Buffer.concat([tail, d]).subarray(-1024); });
  await new Promise((ok) => { slow.once('close', ok); slow.on('error', () => {}); });
  check(tail.some((b) => b), 'that backup is cut short');
  check(await take().then(() => false, () => true), 'none is made while it ends');
  const no = await put(old);
  check(/season is ending/.test(no.error), `nor is one restored: ${no.error}`);
  await until('some to be done', () => still() < ladders.length, 60);
  await stop('SIGKILL');
  check(still() > 0, `stopped half way, ${still()} still to do`);
  const half = copy();
  await start(args);
  check(await until('the end', async () => !(await ask('season')).changing, 600) && still() === 0, 'and finished');

  await sleep(Math.max(0, short * 1000 - Date.now()) + 1000);
  check((await put(old)).restored, 'the backup from before is restored');
  await sleep(3000);
  s = await ask('season');
  check(s.id === 4 && s.name === 'Fourth' && !s.changing && still() === ladders.length, 'the old season is back, and no date gone by ends it again');
  check(!s.date && s.off.length === 1, 'the date is dropped and the one taken off is off');
  check((await ask('ladder', 0x20, -1, 0)).rows.map((r) => r.name).join() === boardThen && (await ask('seasons')).seasons.length === 3, 'board and past seasons are read again');

  const halfPut = await put(half);
  check(halfPut.restored, `a copy of a data folder with a season half ended is restored${halfPut.error ? `: ${halfPut.error}` : ''}`);
  check(await until('it to finish', async () => !(await ask('season')).changing, 600), 'and the season’s end is finished');
  s = await ask('season');
  check(s.id === 5 && s.name === 'Fifth' && still() === 0 && ladders.every(([a, h], i) => converted(originals[i], read(a, h))), 'as after a crash');
  check((await ask('season-standings', 4, 0x20, -1, 0)).found === ladders.length - 1, 'with its standings whole, without the one taken off');

  // Ladder characters put away, and brought back within their season and after it has ended.
  const flag = (account, hero) => Boolean(read(account, hero)[0x24] & 0x40);
  const four = [['binned', 'Binchar'], ['whole', 'Wholechar'], ['saved', 'Savedchar']];
  for (const [account, hero] of four) (await player(account, hero)).close();
  await sleep(1500);
  const sheets = four.map(([account, hero]) => read(account, hero));
  const own = Buffer.from('a character’s own pages');
  writeFileSync(stash('binned', 'binchar.d2x'), own);
  writeFileSync(stash('whole', 'ladder.sss'), shared(4));
  writeFileSync(stash('saved', 'ladder-hardcore.sss'), shared(5));
  writeFileSync(stash('saved', 'savedchar.d2x'), own);
  const away = async () => {
    check(!(await ask('character-delete', 'binned', 'Binchar')).error && !(await ask('delete', 'whole')).error, 'a character and an account go to the bin');
    return (await ask('bin')).entries;
  };
  const back = async (entries) => {
    for (const e of entries) check(!(await ask('bin-restore', e.id)).error, `brought back: ${e.name || e.account}`);
  };
  let inSeason = await take();
  let binned = await away();
  check(binned.length === 2 && binned.every((e) => !e.ended), 'the bin knows their season is not over');
  await back(binned);
  check((await put(inSeason, 'saved')).restored, 'an account is restored within the season');
  check(four.every(([a, h], i) => flag(a, h) && read(a, h).equals(sheets[i])), 'all three are ladder characters still, byte for byte');
  check(holds('binned', 'binchar.d2x', own) && holds('whole', 'ladder.sss', shared(4)) && holds('saved', 'ladder-hardcore.sss', shared(5))
    && holds('saved', 'savedchar.d2x', own), 'and every stash file is back as it was');

  inSeason = await take();
  check(inSeason.includes('chars/saved/savedchar.d2x') && inSeason.includes('chars/saved/ladder-hardcore.sss'), 'a backup holds the stash files');
  binned = await away();
  check(!(await ask('season-end', 'Sixth')).error && await until('the end', async () => !(await ask('season')).changing, 600), 'the season ends');
  binned = (await ask('bin')).entries;
  check(binned.every((e) => e.ended), 'the bin knows their season is over');
  await back(binned);
  check(!flag('binned', 'Binchar') && !flag('whole', 'Wholechar'), 'what comes out of the bin is not on the new ladder');
  check((await put(inSeason, 'saved')).restored && !flag('saved', 'Savedchar'), 'nor what comes from a backup of the old season');
  check(four.every(([a, h], i) => converted(sheets[i], read(a, h))), 'and only the flag and the checksum differ');
  /* 'whole' was in the bin while its season ended, 'saved' came out of a backup of it. */
  const ended = (a, kind, want) => readdirSync(join(data, 'chars', a)).some((f) => f.startsWith('ended-') && f.endsWith(`-${kind}.sss`) && holds(a, f, want));
  check(ended('whole', 'softcore', shared(4)) && !existsSync(stash('whole', 'ladder.sss')), 'the bin’s ladder pages are put aside for the others');
  check(ended('saved', 'hardcore', shared(5)) && !existsSync(stash('saved', 'ladder-hardcore.sss')) && holds('saved', 'savedchar.d2x', own), 'and the backup’s');
  check(holds('binned', 'binchar.d2x', own), 'a character’s own pages come back with it');
  check(!(await ask('ladder', 0x20, -1, 0)).rows.length, 'the new board is empty still');
  await sleep(1500);
  (await player('newer', 'Newchar')).close();
  check(!(await ask('character-delete', 'newer', 'Newchar')).error, 'one of the new season goes to the bin');
  await back((await ask('bin')).entries);
  check(flag('newer', 'Newchar'), 'and comes back a ladder character');

  // A season's end that cannot write one of the saves.
  const stuck = crowd(header, 's', 40);
  const flaggedStill = () => stuck.filter(([a, h]) => flag(a, h)).length;
  const kept = stuck.map(([a, h]) => read(a, h));
  const [badAccount, badHero] = stuck[20];
  const block = `${file(badAccount, badHero)}.new`;  // where the new save is written first
  const sound = await take();
  mkdirSync(block);
  check(!(await ask('season-end', 'Seventh')).error, 'a season is ended with one save that cannot be written');
  check(await until('it to say so', async () => (await ask('season')).trouble.includes(badHero), 15), 'the page is told which');
  check(!(await ask('season')).stuck && await take().then(() => false, () => true) && /season is ending/.test((await put(sound)).error), 'at first no backup and no restore');
  check(await until('it to be stuck', async () => (await ask('season')).stuck, 30), 'after a while it counts as stuck');
  const meanwhile = await take().catch(() => null);
  check(meanwhile?.length > 1024 && !meanwhile.includes('seasons/6/before'), 'a backup can be taken then, without the copies of the saves');
  check(/only a full backup/.test((await put(sound, badAccount)).error), 'one account is not restored into it');
  await stop('SIGKILL');
  await start(args);
  check(await until('it to be stuck again', async () => (await ask('season')).stuck, 30), 'stuck again after a restart');
  check((await put(sound)).restored, 'a full backup from before is restored');
  await sleep(3000);
  s = await ask('season');
  check(s.id === 6 && s.name === 'Sixth' && !s.changing && !s.stuck && !s.trouble && !existsSync(join(data, 'seasons/journal')), 'the change is over and the old season back');
  check(stuck.every(([a, h], i) => read(a, h).equals(kept[i])) && !existsSync(block), 'with every save as it was');
  check(!existsSync(join(data, 'seasons/6')) && (await ask('seasons')).seasons.length === 5, 'and nothing of the ended one');

  // The same, mended.
  mkdirSync(block);
  check(!(await ask('season-end', 'Seventh')).error && await until('it to be stuck', async () => (await ask('season')).stuck, 30), 'stuck again');
  rmSync(block, { recursive: true });
  check(await until('the end', async () => !(await ask('season')).changing, 60) && flaggedStill() === 0, 'and finished once the save can be written');
  check(!(await ask('season')).trouble && (await ask('season-standings', 6, 0x20, -1, 0)).found === stuck.length + 1, 'with its standings whole');
  const ticks = [...log.matchAll(/longest tick of the season's end took (\d+) ms/g)].map((m) => Number(m[1]));
  console.log(`     longest ticks of the last ends: ${ticks.join(', ')} ms`);

  // The copies of the saves as they were are gone 30 days after their season.
  const ago = (id, days) => {
    const about = join(data, `seasons/${id}/about`);
    const [began, , name] = readFileSync(about, 'utf8').split('\n');
    writeFileSync(about, `${began}\n${Math.floor(Date.now() / 1000) - days * 86400}\n${name}\n`);
  };
  await stop();
  // (the full restores above brought no copies back)
  for (const id of [1, 2]) {
    mkdirSync(before_(id), { recursive: true });
    for (let i = 0; i < 3000; i++) writeFileSync(join(before_(id), `x.${letters(i)}.d2s`), 'x');
  }
  ago(1, 31);
  ago(2, 29);
  await start(args);
  check(await until('them to go', async () => !existsSync(before_(1)), 60), 'gone after 30 days');
  check(existsSync(before_(2)), 'kept before that');
  check((await ask('season-standings', 1, 0x20, -1, 0)).found > 0, 'the standings stay');

  // A backup with no seasons at all, as one made before there were any.
  const parts = [];
  for (const top of ['accounts', 'chars', 'names']) { parts.push(entry(`${top}/`)); copy(`${top}/`, parts); }
  check((await put(Buffer.concat([...parts, END]))).restored, 'a backup without seasons is restored');
  check(!(await ask('season-name', 'Fresh')).error && (await ask('season')).id === 1, 'and the first season begins again');

  // The last number a season can have: it does not end, by hand or by its date, so the realm never
  // holds one that a restore refuses.
  await stop();
  mkdirSync(join(data, 'seasons'), { recursive: true });
  writeFileSync(join(data, 'seasons/current'), `9999\n${Math.floor(Date.now() / 1000) - 60}\nLast\n`);
  writeFileSync(join(data, 'seasons/date'), `${Math.floor(Date.now() / 1000) + 4}\nMore\n`);
  await start(args);
  check(/last season/.test((await ask('season-end', 'More')).error), 'season 9999 is not ended by hand');
  check(await until('its date', async () => (await ask('season')).trouble), 'nor on its date');
  s = await ask('season');
  check(s.id === 9999 && s.name === 'Last' && !s.changing, 'and goes on');
} catch (error) {
  console.log(error.stack ?? error);
  console.log(log.slice(-3000));
  failed++;
} finally {
  await stop();
  rmSync(data, { recursive: true, force: true });
}
console.log(failed ? `FAIL (${failed})` : 'PASS');
process.exit(failed ? 1 : 0);
