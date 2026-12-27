// What the host does with players (AdminPlayers.cpp, Bin.cpp), against a d2realm this test starts
// itself, with clients that speak as the game's do: a character looked at, deleted and brought
// back; accounts in the bin; a game ended; a message; an account made; damaged saves and hostile
// words. No browser; the game server's port (4000) must be free.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node players.mjs
//
// D2_SAVES=<a.d2s:b.d2s>: saves a game wrote, to be read as well.
import { existsSync, mkdirSync, readFileSync, readdirSync, renameSync, rmSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { askRealm, backup, restore } from '../../../../web/realm-admin.mjs';
import { Client, data, log, start, stop } from './protocol.mjs';
import { Writable } from 'node:stream';

let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const socket = join(data, 'admin.sock');
const ask = (...words) => askRealm(socket, ...words);
const said = (answer) => answer.error ?? '';
const read = (path) => readFileSync(join(data, path));
const has = (path) => existsSync(join(data, path));
const u16 = (n) => { const b = Buffer.alloc(2); b.writeUInt16LE(n); return b; };
const str = (s) => Buffer.from(`${s}\0`, 'latin1');

async function player(name, hero, { make = true, cls = 4, flags = 0x20 } = {}) {
  const c = await new Client().connect();
  if (make) await c.create(name, `pw-${name}`);
  const status = await c.logon(name, `pw-${name}`);
  if (status) throw new Error(`${name}: logon ${status}`);
  if (await c.realm()) throw new Error(`${name}: not on the realm`);
  if (hero) {
    if (make) await c.character(hero, cls, flags);
    if (await c.choose(hero)) throw new Error(`${name}: cannot choose ${hero}`);
    await c.enter();
  }
  return c;
}
const logon = async (name, password = `pw-${name}`) => {
  const c = await new Client().connect();
  const status = await c.logon(name, password);
  c.close();
  return status;
};
// MCP_JOINGAME: from the answer on, the character is on its way into the game.
const join_ = async (c, game, password = '') => {
  c.mcp.send(0x04, u16(9), str(game), str(password));
  return (await c.mcp.need(0x04)).readUInt32LE(14);
};

// A save as a game writes it, after the header the realm made: quests, waypoints and NPCs blank,
// the stats, the skills and the items.
function bits(parts) {
  const out = [];
  let at = 0;
  for (const [value, width] of parts) {
    for (let i = 0; i < width; i++, at++) {
      if (!(at % 8)) out.push(0);
      out[at >> 3] |= ((value / 2 ** i) & 1) << (at % 8);
    }
  }
  return Buffer.from(out);
}
const code = (text) => [...text.padEnd(4)].map((c) => [c.charCodeAt(0), 8]);
function item(name, { mode = 0, slot = 0, plain = false, sockets = 0, quality = 2, flags = 0 } = {}) {
  const head = [[(flags | (plain ? 0x200000 : 0)) >>> 0, 32], [101, 10], [mode, 3], [slot, 4], [0, 4], [0, 4], [1, 3], ...code(name)];
  return Buffer.concat([Buffer.from('JM'), bits(plain ? head : [...head, [sockets, 3], [7, 32], [10, 7], [quality, 4], [0, 24]])]);
}
function sheet(header, { experience = 123456, gold = 789, stash = 4000000, items = [], count = items.length } = {}) {
  const widths = { 0: 10, 12: 7, 13: 32, 14: 25, 15: 25 };
  const stats = [[0, 30], [12, header[0x2b]], [13, experience], [14, gold], [15, stash]].flatMap(([id, value]) => [[id, 9], [value, widths[id]]]);
  return Buffer.concat([header.subarray(0, 0x14f), Buffer.alloc(298 + 80 + 52), Buffer.from('gf'), bits([...stats, [0x1ff, 9]]),
    Buffer.from('if'), Buffer.alloc(30), Buffer.from('JM'), u16(count), ...items, Buffer.from('JM'), u16(0), Buffer.from('jfkf\0')]);
}

await start(['--admin', '/accounts/admin.sock']);
try {
  // --- an account for somebody
  check((await ask('account-make', 'Marta', 'Secret-1x')).name === 'Marta', 'an account is made');
  check(await logon('marta', 'secret-1X') === 0 && await logon('Marta', 'Secret-2x') === 2, 'it logs on with that password, in either case, and no other');
  check(!log.includes('Secret-1x') && !log.includes('SECRET-1X'), 'the password is in no log');
  for (const [name, password, why] of [['marta', 'abcd', /already/], ['../x', 'abcd', /name/], ['x', 'abcd', /name/], ['12', 'abcd', /name/], ['n'.repeat(16), 'abcd', /name/],
    ['nina', 'abc', /password/i], ['nina', 'x'.repeat(13), /password/i], ['nina', 'ab cd', /password/i], ['nina', 'äbcd', /password/i], ['nina', '', /password/i]]) {
    check(why.test(said(await ask('account-make', name, password))), `refused: ${name} with ${password.length} letters`);
  }
  check((await ask('accounts', 0, '', 0)).all === 1, 'nothing else was made');

  // --- a character looked at
  const anna = await player('anna', 'Annabel', { flags: 0x60 });
  let c = await ask('character', 'ANNA', 'annabel');
  check(c.name === 'Annabel' && c.class === 4 && c.level === 1 && c.ladder && c.expansion && !c.hardcore && !c.played && !c.damaged && c.worn.length === 0 && c.saved > 1e9, 'a character that never played');
  const save = 'chars/anna/annabel.d2s';
  const header = Buffer.from(read(save));
  header[0x2b] = 42;
  header[0x25] = 7;
  header[0xa9] = 0x80 | 3;
  const items = [item('cap', { mode: 1, slot: 1, quality: 7, flags: 0x800, sockets: 2 }), item('r01', { mode: 6, plain: true }), item('gld', { mode: 6 }),
    item('hax', { mode: 1, slot: 4, quality: 4, flags: 0x400000 }), item('hp1', { mode: 2, plain: true }), item('tsc', { plain: true })];
  writeFileSync(join(data, save), sheet(header, { items, count: 4 }));
  c = await ask('character', 'anna', 'Annabel');
  check(c.level === 42 && c.beaten === 7 && c.difficulty === 1 && c.act === 3 && c.played && !c.damaged, 'level, difficulty and act');
  check(c.experience === 123456 && c.gold === 789 && c.stash === 4000000, 'experience and gold');
  check(c.worn.map((i) => `${i.slot} ${i.code} ${i.quality}`).join() === '1 cap 7,4 hax 4' && c.worn[0].socketed && c.worn[1].ethereal, 'what is worn, by place and base kind');
  check(c.carried === 2, 'and how many other items, not counting what sits in sockets');

  for (const path of (process.env.D2_SAVES ?? '').split(':').filter(Boolean)) {
    const real = readFileSync(path);
    writeFileSync(join(data, save), real);
    const got = await ask('character', 'anna', 'Annabel');
    console.log('     ', path, JSON.stringify(got));
    check(got.played && !got.damaged && got.worn.length > 0, `a game's own save is read whole: ${path.split('/').pop()}`);
  }

  // --- damaged saves
  const good = sheet(header, { items });
  let asked = 0;
  let answered = 0;
  const look = async (bytes) => {
    writeFileSync(join(data, save), bytes);
    asked++;
    const got = await ask('character', 'anna', 'Annabel');
    if (got.error || typeof got.level === 'number') answered++;
    return got;
  };
  check(/damaged/.test(said(await look(good.subarray(0, 200)))), 'a save cut inside its header');
  check(/damaged/.test(said(await look(Buffer.concat([good, Buffer.alloc(9000)])))), 'one too large');
  check((await look(good.subarray(0, 800))).damaged, 'one cut inside its stats');
  check((await look(sheet(header, { items, count: 65535 }))).damaged, 'one that claims 65535 items');
  check((await look(Buffer.concat([header, Buffer.alloc(2000, 0xff)]))).damaged, 'one with nonsense after the header');
  let seed = 1;
  const random = (n) => { seed = (seed * 48271) % 2147483647; return seed % n; };
  for (let i = 0; i < 400; i++) {
    const bytes = Buffer.from(good.subarray(0, i % 2 ? good.length : 335 + random(good.length - 335)));
    for (let k = random(20); k >= 0; k--) bytes[random(bytes.length)] = random(256);
    await look(bytes);
  }
  check(answered === asked, `the realm answered for every one of ${asked} damaged saves`);
  writeFileSync(join(data, save), good);

  for (const words of [['character', 'anna', 'nobody'], ['character', 'nobody', 'Annabel'], ['character', 'marta', 'Annabel'], ['character', 'anna', '../../x'],
    ['character', '../accounts', 'Annabel'], ['character', 'anna'], ['character-delete', 'marta', 'Annabel'], ['character-delete', 'anna', '..'],
    ['bin-restore', '../accounts'], ['bin-restore', '1-1'], ['bin-delete', '..'], ['bin-delete', ''], ['bin-delete', '-'], ['game-end', 'none'], ['game-end', ''],
    ['message', ''], ['message', 'x'.repeat(201)], ['message', 'two\nlines'], ['account-make', 'onlyname']]) {
    check(said(await ask(...words)) !== '', `refused: ${words.join(' ').slice(0, 40).replace(/\n/g, '\\n')}`);
  }
  check(has(save), 'and nothing was lost by it');

  // --- one character into the bin, and back
  await anna.character('Annasor', 1);
  await anna.choose('Annabel'); // a new one is chosen at once
  check(!(await ask('character-delete', 'anna', 'annabel')).error, 'a character is deleted while it is logged on');
  await sleep(300);
  check(anna.bncs.closed && anna.mcp.closed, 'its player is put out');
  check(!has(save) && !has('names/annabel') && has('chars/anna/annasor.d2s'), 'the save and the name are gone, the other character stays');
  let bin = await ask('bin');
  check(bin.days === 30 && bin.all === 1 && bin.entries[0].name === 'Annabel' && bin.entries[0].account === 'anna' && bin.entries[0].characters[0].level === 42, 'the bin has it');
  const first = bin.entries[0].id;
  check(read(`bin/${first}/annabel.d2s`).equals(good), 'byte for byte');

  const thief = await player('thief', 'Annabel');
  check(/named Annabel/.test(said(await ask('bin-restore', first))), 'not back while somebody else has the name');
  await ask('character-delete', 'thief', 'Annabel');
  const second = (await ask('bin')).entries.find((e) => e.account === 'thief').id;
  const full = await player('anna', null, { make: false });
  for (const name of ['Ab', 'Ac', 'Ad', 'Ae', 'Af', 'Ag', 'Ah']) await full.character(name);
  check(/full/.test(said(await ask('bin-restore', first))), 'nor into a full account');
  await ask('character-delete', 'anna', 'Ah');
  check(!(await ask('bin-restore', first)).error, 'brought back');
  check(read(save).equals(good) && read('names/annabel').toString() === 'anna' && !has(`bin/${first}`), 'the same save, its name and no bin entry');
  const again = await player('anna', null, { make: false }); // Ah was the one `full` had chosen
  check((await ask('character', 'anna', 'Annabel')).level === 42 && await again.choose('Annabel') === 0, 'and it can be played');
  again.close();
  full.close();
  thief.close();
  check(!(await ask('bin-delete', second)).error && !has(`bin/${second}`), 'another is deleted for good');
  for (const e of (await ask('bin')).entries) await ask('bin-delete', e.id);

  // A damaged save can be deleted as any other.
  writeFileSync(join(data, 'chars/anna/ab.d2s'), 'rubbish');
  check(!(await ask('character-delete', 'anna', 'Ab')).error && !has('chars/anna/ab.d2s') && !has('names/ab'), 'a damaged character is deleted');
  await ask('bin-delete', (await ask('bin')).entries[0].id);

  // --- an account into the bin, and back
  const ben = await player('ben', 'Benny');
  ben.join('hall');
  await ben.events();
  ben.say('/email ben@example.invalid');
  ben.say('/f add anna');
  await sleep(300);
  await ask('ban', 'ben', 0);
  const before = readdirSync(join(data, 'accounts')).filter((f) => f.startsWith('ben.')).sort();
  const kept = before.map((f) => read(`accounts/${f}`).toString('hex')).join();
  const benny = read('chars/ben/benny.d2s');
  check(before.join() === 'ben.acct,ben.banned,ben.email,ben.friends', 'an account with a password, a ban, an e-mail and friends');
  check(!(await ask('delete', 'ben')).error, 'deleted');
  check(!has('chars/ben') && !has('names/benny') && !readdirSync(join(data, 'accounts')).some((f) => f.startsWith('ben.')), 'all of it is gone from where it was');
  check(await logon('ben') !== 0 && said(await ask('character', 'ben', 'Benny')) !== '', 'it cannot log on');
  bin = await ask('bin');
  const gone = bin.entries[0];
  check(gone.account === 'ben' && gone.name === '' && gone.characters.map((h) => h.name).join() === 'Benny', 'the bin has the account with its characters');
  const out = [];
  await backup(socket, new Writable({ write(chunk, _, done) { out.push(chunk); done(); } }), () => {});
  const tar = Buffer.concat(out);
  check(tar.includes(`bin/${gone.id}/chars/benny.d2s`), 'and a backup holds the bin');
  await ask('bin-delete', gone.id);
  const put = await restore(socket, ['restore'], tar.length, [tar], () => {});
  check(!put.error && has(`bin/${gone.id}/chars/benny.d2s`) && (await ask('bin')).entries.some((e) => e.id === gone.id),
    `a restored backup brings the bin with it ${put.error ?? ''}`);

  await ask('account-make', 'ben', 'other');
  check(/account named ben/.test(said(await ask('bin-restore', gone.id))), 'not back while the name is another’s');
  await ask('delete', 'ben');
  const other = (await ask('bin')).entries.find((e) => e.id !== gone.id);
  await ask('bin-delete', other.id);
  const taker = await player('taker', 'Benny');
  check(/character named benny/i.test(said(await ask('bin-restore', gone.id))), 'nor while a character’s name is');
  check(has(`bin/${gone.id}/accounts/ben.acct`) && !has('accounts/ben.acct'), 'and it stays whole in the bin');
  await ask('character-delete', 'taker', 'Benny');
  taker.close();
  await ask('character-delete', 'anna', 'Annasor');
  const sor = (await ask('bin')).entries.find((e) => e.name === 'Annasor').id;
  await ask('delete', 'anna');
  check(/account anna is gone/i.test(said(await ask('bin-restore', sor))), 'a character waits for its account');
  const annaEntry = (await ask('bin')).entries.find((e) => e.account === 'anna' && !e.name).id;
  check(!(await ask('bin-restore', annaEntry)).error && !(await ask('bin-restore', sor)).error, 'account first, then the character');
  check(!(await ask('bin-restore', gone.id)).error, 'the account is back');
  check(readdirSync(join(data, 'accounts')).filter((f) => f.startsWith('ben.')).sort().join() === before.join()
    && before.map((f) => read(`accounts/${f}`).toString('hex')).join() === kept && read('chars/ben/benny.d2s').equals(benny)
    && read('names/benny').toString() === 'ben', 'password, ban, e-mail, friends and character, byte for byte');
  check(await logon('ben') === 0x0f, 'still banned');
  await ask('unban', 'ben');
  check(await logon('ben') === 0, 'and the old password logs on');

  // --- thirty days
  const old = `${Math.floor(Date.now() / 1000) - 30 * 86400 - 60}-0`;
  const young = `${Math.floor(Date.now() / 1000) - 29 * 86400}-0`;
  for (const id of [old, young]) {
    mkdirSync(join(data, 'bin', id), { recursive: true });
    writeFileSync(join(data, 'bin', id, 'info'), 'character\nben\nOldone\n');
    writeFileSync(join(data, 'bin', id, 'oldone.d2s'), header);
  }
  await stop();
  await start(['--admin', '/accounts/admin.sock']);
  await sleep(500);
  check(!has(`bin/${old}`) && has(`bin/${young}`), 'after 30 days it vanishes by itself, not before');

  // --- a message to everybody
  const talker = await player('ben', 'Benny', { make: false });
  talker.join('hall');
  const idle = await player('thief', null, { make: false });
  const host = await player('anna', 'Annabel', { make: false });
  const guest = await player('cora', 'Cora', { flags: 0x60 });
  check(await host.createGame('annas game') === 0 && await join_(host, 'annas game') === 0, 'a game, and a player on the way into it');
  await talker.events(300);
  const reached = await ask('message', 'Restart at 10, Grüße');
  check(reached.chat === 1 && reached.games === 1, `it reaches one in chat and one in a game (${JSON.stringify(reached)})`);
  const got = (events) => events.some(([id, , text]) => id === 18 && text === 'Host: Restart at 10, Grüße');
  check(got(await talker.events(300)) && got(await host.events(0)) && !got(await guest.events(0)) && !got(await idle.events(0)), 'and nobody who is in neither');

  // --- a game ended
  let state = await ask('state');
  check(state.games.length === 1, 'one game');
  check(!(await ask('game-end', 'ANNAS GAME')).error, 'the host ends it');
  state = await ask('state');
  check(state.games.length === 0 && await join_(host, 'annas game') !== 0, 'it is gone');
  check(!(await ask('character-delete', 'anna', 'Annabel')).error, 'its player is not busy any more');
  check(await guest.createGame('annas game') === 0, 'and the name is free');
  talker.close();
  idle.close();
  host.close();
  guest.close();
} catch (error) {
  console.log(error.stack ?? error);
  console.log(log.slice(-2000));
  failed++;
} finally {
  await stop();
  rmSync(data, { recursive: true, force: true });
}
console.log(failed ? `FAIL (${failed})` : 'PASS');
process.exit(failed ? 1 : 0);
