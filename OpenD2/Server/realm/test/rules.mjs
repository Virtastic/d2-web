// The realm's rules (AdminRules.cpp, Rules.h), against a d2realm this test starts itself, as the
// players' connections meet them: bans with an end and a reason, closed accounts, limits, the
// realm's name and its numbers, across restarts. No browser; port 4000 must be free.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node rules.mjs
import { existsSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { askRealm, backup, restore } from '../../../../web/realm-admin.mjs';
import { Client, data, log, start, stop } from './protocol.mjs';

let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const socket = join(data, 'admin.sock');
const ask = (...words) => askRealm(socket, ...words);
const restart = async () => { await stop(); await start(['--admin', '/accounts/admin.sock']); };
const set = (...pairs) => ask('rules-set', ...pairs);
const str = (s) => Buffer.from(`${s}\0`, 'latin1');
const cstr = (b, at = 0) => { const end = b.indexOf(0, at); return [b.toString('latin1', at, end), end + 1]; };
const now = () => Math.floor(Date.now() / 1000);

async function player(name, hero, flags = 0x20) {
  const c = await new Client().connect();
  const made = await c.create(name, `pw-${name}`);
  const status = await c.logon(name, `pw-${name}`);
  if (status) throw new Error(`${name} cannot log on (${made}, ${status})`);
  if (await c.realm()) throw new Error(`${name}: not on the realm`);
  if (hero) {
    if (await c.character(hero, 4, flags)) throw new Error(`${name}: ${hero} not made`);
    await c.choose(hero);
  }
  await c.enter();
  return c;
}
// The status of a logon, and the words the client's box would show for it.
async function logon(name, password = `pw-${name}`) {
  const c = await new Client().connect();
  const status = await c.logon(name, password);
  const said = await c.bncs.read(0x3a, 100);
  c.close();
  return { status, words: said && said.readUInt32LE(0) === 6 ? cstr(said, 4)[0] : '' };
}
const notices = async (c) => (await c.events(300)).filter(([id]) => id === 18).map(([, , text]) => text);
const realmName = async (c) => { c.bncs.send(0x40); const b = await c.bncs.need(0x40); const [name, at] = cstr(b, 12); return [name, cstr(b, at)[0]]; };
const news = async (c) => { c.bncs.send(0x46, Buffer.alloc(4)); return (await c.bncs.need(0x46)).toString('latin1', 17).replace(/\0$/, ''); };

await start(['--admin', '/accounts/admin.sock']);
try {
  // As 1.1.3 has it.
  let r = (await ask('rules')).rules;
  check(r.accounts === 'open' && r['accounts-per-hour'] === '10' && r['max-games'] === '0' && r['max-players'] === '8'
    && r['ladder-games'] === '1' && r['classic-characters'] === '1' && r.name === 'opend2' && r.description === '', 'the rules of a realm nobody has set');
  check(!existsSync(join(data, 'rules')), 'and no file for them');
  for (const bad of [['accounts', 'maybe'], ['max-players', '9'], ['max-players', '0'], ['accounts-per-hour', 'x'], ['name', ''],
    ['name', 'a,b'], ['name', ' padded'], ['name', 'x'.repeat(16)], ['name', '1234'], ['name', 'BetaWest'], ['name', 'Grüße'],
    ['description', 'a\nb'], ['description', 'x'.repeat(101)], ['nothing', '1'], ['max-games', '-1']]) {
    check(Boolean((await set(...bad)).error), `refused: ${bad[0]} ${JSON.stringify(bad[1].slice(0, 20))}`);
  }
  check(Boolean((await set('max-games', '3', 'max-players', '12')).error) && (await ask('rules')).rules['max-games'] === '0', 'all or nothing');

  const anna = await player('anna', 'Annabel', 0x60);
  const bob = await player('bob', 'Bobby', 0x24);
  const carl = await player('carl', 'Carlo', 0);
  const dora = await player('dora', 'Doris');

  // New accounts.
  await set('accounts', 'closed');
  let c = await new Client().connect();
  check(await c.create('newbie', 'pw') === 0, 'closed: the client is told to go on to its logon');
  // The logon is answered at once with its failed result: there is no challenge to prove.
  c.bncs.send(0x53, Buffer.alloc(32, 1), str('newbie'));
  check((await c.bncs.need(0x54)).readUInt32LE(0) === 0x0f, 'where it is refused');
  check(/New accounts are closed/.test(cstr((await c.bncs.read(0x3a, 500)) ?? Buffer.alloc(9), 4)[0]), 'with words for its box');
  check(!existsSync(join(data, 'accounts/newbie.acct')), 'and no account is made');
  check(await c.create('anna', 'pw') === 4, 'a name that is taken is still said to be');
  c.close();
  check((await logon('newbie', 'pw')).status === 1, 'it does not exist afterwards');
  check((await ask('account-make', 'Marta', 'Secret-1x')).name === 'Marta' && (await logon('Marta', 'Secret-1x')).status === 0, 'the host still makes accounts');
  check(!(await ask('delete', 'Marta')).error, 'which can be deleted');
  // Neither counted against the address. Six have been asked for from here: four made, one
  // refused as taken, and the next one.
  await set('accounts', 'open', 'accounts-per-hour', '6');
  c = await new Client().connect();
  const made = [];
  for (const name of ['eve', 'fay']) made.push(await c.create(name, `pw-${name}`));
  check(made.join() === '0,32', `the hour's accounts, as many as the rules say from one address: ${made}`);
  c.close();
  await set('accounts-per-hour', '100');

  // Games.
  await set('max-players', '3', 'max-games', '2');
  check(await anna.createGame('g1', '', '', 0xff, 8) === 0 && await bob.createGame('g2') === 0, 'two games');
  let games = (await ask('state')).games;
  check(games.every((g) => g.max === 3), 'at most the players the rules say');
  check(await carl.createGame('g3') === 0x22, 'no third game');
  check((await notices(carl)).some((t) => /as many games as it allows/.test(t)), 'and why, in the chat');
  carl.mcp.send(0x06, Buffer.from([1, 0]), str('g1'));
  check((await carl.mcp.need(0x06))[12] === 3, 'the list beside the games says so too');
  await set('max-games', '0', 'ladder-games', '0', 'hardcore-games', '0', 'classic-games', '0', 'max-players', '8');
  check(await anna.createGame('g4') === 0x22 && (await notices(anna)).includes('This realm takes no new ladder games.'), 'no ladder games');
  check(await bob.createGame('g5') === 0x22 && (await notices(bob)).includes('This realm takes no new hardcore games.'), 'no hardcore games');
  check(await carl.createGame('g6') === 0x22 && (await notices(carl)).includes('This realm takes no new classic games.'), 'no classic games');
  check(await dora.createGame('g7') === 0, 'the others can still be made');
  check((await ask('state')).games.length === 3, 'and the games there were stay');

  // Characters.
  await set('ladder-characters', '0', 'hardcore-characters', '0', 'classic-characters', '0');
  for (const [hero, flags, what] of [['Lad', 0x60, 'ladder'], ['Hard', 0x24, 'hardcore'], ['Old', 0, 'classic']]) {
    check(await dora.character(hero, 4, flags) === 0x15, `no new ${what} character`);
  }
  check(await dora.character('Plain', 4, 0x20) === 0, 'an ordinary one is made');
  check(await anna.choose('Annabel') === 0 && await bob.choose('Bobby') === 0 && await carl.choose('Carlo') === 0, 'those there are play on');
  await set('ladder-characters', '1', 'hardcore-characters', '1', 'classic-characters', '1', 'ladder-games', '1', 'hardcore-games', '1', 'classic-games', '1');

  // The name and description.
  check((await realmName(anna)).join('|') === 'opend2|Characters kept on this server', 'the realm as 1.1.3 lists it');
  anna.join('hall'); dora.join('hall');
  await anna.events(); await dora.events();
  check(!(await set('name', "Tom's Realm", 'description', 'Fridays at eight, Grüße')).error, 'a new name while people are on');
  check((await realmName(anna)).join('|') === "Tom's Realm|Fridays at eight, Grüße", 'as the list has it');
  // What stands beside a character is made when its player enters chat, as after every game.
  await dora.enter(); dora.join('hall');
  const seen = await anna.events(300);
  check(seen.some(([id, , text]) => id === 2 && text.includes("Tom's Realm,")), 'as others see it beside a character, once they enter chat again');
  check((await news(anna)).startsWith('Fridays at eight, Grüße\n'), 'the description heads the news');
  const late = await player('gus').catch((e) => e);
  check(late instanceof Client && await late.realm() === 0, 'a client that has the old name still gets to the realm');
  late.close?.();

  // Bans.
  check((await ask('ban', 'anna', 1, 60, 'spamming the hall')).address === true, 'a ban for an hour, with a reason and the address');
  await sleep(200);
  check(anna.bncs.closed && anna.mcp.closed, 'she is out at once');
  check(await new Client().connect().then(() => false, () => true), 'and nothing comes in from there');
  let list = await ask('bans');
  check(list.bans.length === 1 && list.bans[0].account === 'anna' && list.bans[0].reason === 'spamming the hall'
    && Math.abs(list.bans[0].until - now() - 3600) < 30, 'the list of bans');
  check(list.addresses.length === 1 && list.addresses[0].address === '127.0.0.1' && list.addresses[0].until === list.bans[0].until, 'and of addresses');
  check(!(await ask('address-unban', '127.0.0.1')).error && Boolean((await ask('address-unban', '127.0.0.1')).error), 'an address is lifted alone');
  let got = await logon('anna');
  check(got.status === 0x0f && /^This account is banned from this server until \d\d \w{3} \d{4} \d\d:\d\d UTC\. Reason: spamming the hall$/.test(got.words), `the player is told: ${got.words}`);
  check((await logon('anna', 'wrong')).words === '', 'and a wrong password is told nothing');
  check(Boolean((await ask('ban', 'anna', 0, -1, '')).error) && Boolean((await ask('ban', 'anna', 0, 5, 'x'.repeat(81))).error)
    && Boolean((await ask('ban', 'nobody', 0, 5, '')).error), 'bad bans are refused');
  await ask('ban', 'bob', 0, 0, 'x'.repeat(80));
  check((await logon('bob')).words.length <= 127, 'the longest words fit the box');
  await ask('ban', 'carl', 0);
  check((await ask('bans')).bans.find((b) => b.account === 'carl').until === 0, 'the old request bans for good');
  check(readFileSync(join(data, 'accounts/carl.banned'), 'utf8') === 'banned\n', 'as 1.1.3 wrote it');

  // Across a restart, and at their end.
  await restart();
  check((await logon('anna')).status === 0x0f && (await ask('rules')).rules.name === "Tom's Realm", 'bans and rules last a restart');
  writeFileSync(join(data, 'accounts/anna.banned'), `banned\n${now() + 2}\nshort`);
  writeFileSync(join(data, 'accounts/dora.banned'), 'banned\n'); // one written by 1.1.3
  writeFileSync(join(data, 'banned-addresses'), `192.0.2.7 dora\n192.0.2.8 anna ${now() - 5}\n192.0.2.9 anna ${now() + 2}\n`);
  await restart();
  got = await logon('dora');
  check(got.status === 0x0f && got.words === 'This account is banned from this server.', 'a ban 1.1.3 wrote holds');
  list = await ask('bans');
  check(list.addresses.map((a) => a.address).join() === '192.0.2.7,192.0.2.9', 'a run out address is not listed');
  await sleep(3000);
  check((await logon('anna')).status === 0, 'a ban ends by itself');
  list = await ask('bans');
  check(list.bans.map((b) => b.account).sort().join() === 'bob,carl,dora' && list.addresses.map((a) => a.address).join() === '192.0.2.7', 'and leaves the lists');
  check(!existsSync(join(data, 'accounts/anna.banned')), 'and the folder');
  await ask('unban', 'dora');
  check((await ask('bans')).addresses.length === 0, 'unban lifts the addresses');

  // Through the bin and back.
  await ask('ban', 'carl', 0, 60, 'binned');
  const kept = readFileSync(join(data, 'accounts/carl.banned'), 'utf8');
  check(!(await ask('delete', 'carl')).error, 'a banned account goes to the bin');
  const entry = (await ask('bin', 0)).entries.find((e) => e.account === 'carl');
  check(!(await ask('bin-restore', entry.id)).error && readFileSync(join(data, 'accounts/carl.banned'), 'utf8') === kept, 'and comes back with its reason and end');
  check(/until .* Reason: binned$/.test((await logon('carl')).words), 'as the player is told');

  // Numbers.
  const online = await player('hugo', 'Hugo');
  await sleep(1500);
  let n = await ask('numbers');
  for (let i = 0; (n.counting || !n.counted) && i < 50; i++) { await sleep(100); n = await ask('numbers'); }
  // anna's and carl's Amazons... every character here is a level 1 Barbarian.
  check(n.accounts === 7 && n.characters.length === 7 && n.characters[4][0] === 6 && n.characters.flat().reduce((a, b) => a + b) === 6,
    `accounts and characters: ${n.accounts}, ${JSON.stringify(n.characters)}`);
  const today = n.days.at(-1);
  check(n.online === 1 && today[0] === n.today && today[1] >= 4, `the most online today: ${JSON.stringify(n.days)}`);
  online.close();
  writeFileSync(join(data, 'players-by-day'), `${n.today - 200} 9\n${n.today - 1} 7\n`);
  await restart();
  const ida = await player('ida');
  await sleep(1500);
  n = await ask('numbers');
  ida.close();
  check(n.days.map((d) => d[0] - n.today).join() === '-1,0' && n.days[0][1] === 7, `ninety days are kept: ${JSON.stringify(n.days)}`);

  // A backup put back: what the realm keeps in memory of these files is read again.
  await set('name', 'Kept', 'max-games', '7');
  await ask('ban', 'ida', 0, 60, 'kept');
  const parts = [];
  await backup(socket, { write: (p) => { parts.push(Buffer.from(p)); return true; } }, () => {});
  const tar = Buffer.concat(parts);
  await set('name', 'Lost', 'max-games', '0');
  await ask('unban', 'ida');
  writeFileSync(join(data, 'players-by-day'), `${n.today - 2} 99\n`);
  const restored = await restore(socket, ['restore'], tar.length, [tar], () => {});
  check(!restored.error, `restore ${JSON.stringify(restored)}`);
  r = (await ask('rules')).rules;
  check(r.name === 'Kept' && r['max-games'] === '7', 'the rules are the backup\'s');
  check((await ask('bans')).bans.some((b) => b.account === 'ida' && b.reason === 'kept'), 'and its timed bans');
  check((await ask('numbers')).days.every((d) => d[1] !== 99), 'and its daily numbers');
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
