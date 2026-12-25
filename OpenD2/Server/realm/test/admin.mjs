// The host's channel (Admin.cpp), against a d2realm this test starts itself: what it shows, and a
// kick, a ban, a reset, a deletion, the news and a backup as the players' connections meet them.
// No browser; the game server's port (4000) must be free.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node admin.mjs
import { execFileSync } from 'node:child_process';
import { createWriteStream, existsSync, mkdtempSync, readFileSync, readdirSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { connect } from 'node:net';
import { join } from 'node:path';
import { askRealm, backup } from '../../../../web/realm-admin.mjs';
import { Client, data, log, start, stop } from './protocol.mjs';

let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const socket = join(data, 'admin.sock');
const ask = (...words) => askRealm(socket, ...words);
const raw = (text) => new Promise((done) => {
  let got = '';
  const c = connect(socket, () => c.write(text));
  c.on('data', (d) => { got += d; }).on('error', () => {}).on('close', () => done(got));
});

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
const logon = async (name, password = `pw-${name}`) => {
  const c = await new Client().connect();
  const status = await c.logon(name, password);
  c.close();
  return status;
};
const news = async (c) => { c.bncs.send(0x46, Buffer.alloc(4)); return (await c.bncs.need(0x46)).toString('latin1', 17).replace(/\0$/, ''); };

await start(['--admin', '/accounts/admin.sock']);
try {
  check((statSync(socket).mode & 0o777) === 0o600, 'the socket is the realm’s own user’s');
  const anna = await player('Anna', 'Annabel');
  const bob = await player('bob', 'Bobby');
  await anna.character('Annasor', 1);
  await anna.character('Annadin', 3, 0x24);
  await anna.choose('Annabel');
  const hers = (await ask('accounts', 0, 'anna', 0)).accounts[0].characters;
  check(hers.map((c) => `${c.name} ${c.class} ${c.hardcore}`).join() === 'Annabel 4 false,Annadin 3 true,Annasor 1 false', 'every character of an account');
  anna.join('hall');
  await anna.createGame('annas game', 'secret', 'only friends');
  await sleep(200);

  let s = await ask('state');
  const online = s.online.find((p) => p.account === 'Anna');
  check(s.online.length === 2 && online.character.name === 'Annabel' && online.character.level === 1 && online.channel === 'hall'
    && online.address === '127.0.0.1', 'who is online, with character, channel and address');
  check(s.games.length === 1 && s.games[0].name === 'annas game' && s.games[0].private && !JSON.stringify(s).includes('secret'), 'the games, without their passwords');

  for (const [words, found] of [[['accounts', 0, '', 0], 'anna,bob'], [['accounts', 0, 'NN', 0], 'anna'], [['accounts', 0, 'bobby', 0], 'bob'],
    [['accounts', 1, '', 0], 'bob'], [['accounts', 0, 'x y%/..', 0], ''], [['accounts', 0, '', 1], '']]) {
    const got = await ask(...words);
    check(got.accounts.map((a) => a.name).join() === found && got.all === 2, `${JSON.stringify(words)}: ${found || 'none'}`);
  }

  check((await ask('kick', 'bob')).kicked === true, 'kick');
  await sleep(200);
  check(bob.bncs.closed && bob.mcp.closed && !anna.bncs.closed, 'his connections are closed, hers is not');
  check((await ask('kick', 'bob')).kicked === false, 'nobody left to kick');
  check(await logon('bob') === 0, 'he can come back');

  check((await ask('ban', 'bob', 1)).address === false, 'a ban, without an address when he is not here');
  check(await logon('bob') === 0x0f, 'the banned cannot log on');
  check(await logon('bob', 'wrong') === 2, 'and a wrong password learns nothing of it');
  check((await ask('accounts', 0, '', 1)).accounts.map((a) => a.name).join() === 'bob', 'the banned alone');
  await ask('unban', 'bob');
  check(await logon('bob') === 0, 'no longer banned');

  check((await ask('ban', 'anna', 1)).address === true, 'a ban with the address');
  await sleep(200);
  check(anna.bncs.closed && anna.mcp.closed, 'she is out at once');
  const shut = await new Client().connect().then(() => false, () => true).catch(() => true);
  check(shut, 'nobody comes in from there');
  await stop();
  check(!existsSync(socket), 'the socket goes with the realm');
  await start(['--admin', '/accounts/admin.sock']);
  check(await new Client().connect().then(() => false, () => true), 'nor after a restart');
  await ask('unban', 'anna');
  check(await logon('anna') === 0 && !existsSync(join(data, 'banned-addresses')), 'the address is free with the account');

  const { code } = await ask('reset', 'bob');
  const c = await new Client().connect();
  check(await c.changePassword('bob', code, 'new-bob') === 0 && await c.logon('bob', 'new-bob') === 0, 'the code sets a new password');
  check(!log.includes(code), 'the code is in no log');

  check(!(await ask('news', 'Grüße\nfrom the "host" \\ 100%')).error, 'the news');
  check(await news(c) === 'Grüße\nfrom the "host" \\ 100%' && (await ask('state')).news === 'Grüße\nfrom the "host" \\ 100%', 'as the player and the page read it');
  check(Boolean((await ask('news', 'x'.repeat(501))).error), 'too long is refused');
  await ask('news', '');
  check((await news(c)).startsWith('Welcome.') && (await ask('state')).news === '', 'and taken back');
  c.close();

  const out = mkdtempSync(join(data, 'out-'));
  const tar = join(data, '..', `${Date.now()}.tar`);
  const file = createWriteStream(tar);
  await backup(socket, file, () => {});
  await new Promise((ok) => { file.end(ok); });
  execFileSync('tar', ['-xf', tar, '-C', out]);
  const save = 'chars/anna/annabel.d2s';
  check(readFileSync(join(out, save)).equals(readFileSync(join(data, save))) && readFileSync(join(out, 'names/bobby'), 'utf8') === 'bob'
    && readdirSync(join(out, 'accounts')).sort().join() === readdirSync(join(data, 'accounts')).sort().join(), 'a backup holds every file');
  rmSync(tar);
  rmSync(out, { recursive: true });

  check(!(await ask('delete', 'anna')).error, 'delete');
  check(await logon('anna') !== 0 && !existsSync(join(data, 'chars/anna')) && readdirSync(join(data, 'names')).join() === 'bobby','the account, its characters and their names are gone');
  check((await ask('accounts', 0, '', 0)).all === 1 && existsSync(join(data, save.replace(/anna\/.*/, 'bob/bobby.d2s'))), 'the others are not');

  writeFileSync(join(data, 'accounts', 'keep.txt'), '');
  for (const bad of ['', 'x', 'kick', 'kick nobody', 'delete ../accounts', 'reset bob more', 'ban bob', 'accounts 0', 'kick %', 'kick %ZZ', 'state now']) {
    check(/^\{"error":/.test(await raw(`${bad}\n`)), `refused: "${bad}"`);
  }
  check(/too long/.test(await raw('x'.repeat(5000))), 'refused: too long a line');
  const idle = Array.from({ length: 12 }, () => connect(socket).on('error', () => {}));
  await sleep(300);
  check(await logon('bob', 'new-bob') === 0, 'callers who say nothing do not hold up the players');
  for (const i of idle) i.destroy();
  await sleep(100);
  check((await ask('state')).online.length === 0, 'nor the next caller');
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
