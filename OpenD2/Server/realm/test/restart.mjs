// Item copying by a restart of the server: one player gives a scroll to
// another, the taker leaves (and is saved with it), and the realm is stopped while the giver is
// still in the game. Unless the stop saves the giver too, the scroll is in both saves.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node restart.mjs
import { execFileSync } from 'node:child_process';
import { Player, STACK, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { createGame, inGame, joinGame, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';
import { savedItems } from './saves.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const users = ['giver', 'taker'].map((who) => ({ account: `${who.slice(0, 2)}${tag}`, hero: `${who === 'giver' ? 'Gi' : 'Ta'}${tag}`, password: `pw-${tag}-${Math.floor(Math.random() * 1e9)}` }));
const [giver, taker] = users;

await run('restart', async () => {
  const a = new Player('giver');
  const b = new Player('taker');
  for (const [p, u] of [[a, giver], [b, taker]]) {
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, u.account, u.password);
    await makeCharacter(p, u.hero);
  }
  await createGame(a, `r${tag}`);
  await inGame(a);
  await joinGame(b, `r${tag}`);
  await inGame(b);
  await a.do('key I');
  await a.do('use isc inv');
  await sleep(500);
  await a.do('click 250 380');
  await sleep(2500);
  await a.do('key I');
  await b.do('pickup isc 60', { secs: 90 });
  await sleep(2000);
  let mark = realmLog().length;
  b.kill();
  await realmSays(new RegExp(`${taker.hero} left`), { from: mark, secs: 60 });
  mark = realmLog().length;
  // D2_CRASH: the server is killed, as by a crash or a power cut, instead of asked to stop.
  execFileSync('docker', process.env.D2_CRASH ? ['kill', `${STACK}-realm-1`] : ['stop', '-t', '20', `${STACK}-realm-1`]);
  say(`stopped:\n${realmLog().slice(mark).split('\n').filter((l) => !/alive/.test(l)).join('\n')}`);
  a.kill();
  execFileSync('docker', ['start', `${STACK}-realm-1`]);
  await sleep(3000);
  const stored = { giver: savedItems(giver.account, giver.hero), taker: savedItems(taker.account, taker.hero) };
  say(`stored: ${JSON.stringify(stored)}`);
  const scrolls = [...stored.giver, ...stored.taker].filter((c) => c === 'isc').length;
  if (scrolls !== 2) throw new Error(`${scrolls} identify scrolls stored, the two players had 2`);
});
