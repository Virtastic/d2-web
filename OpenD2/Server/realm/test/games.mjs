// What a game refuses and lets in: a wrong and a right password, a full
// game, a non-ladder and a hardcore character, a game just emptied and one just closed. The
// realm's code for each refusal is checked, the player is shown it, and can go on.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node games.mjs
import { Player, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { createGame, inGame, joinGame, leaveGame, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const user = (name, kind) => ({ name, account: `${name}${tag}`, hero: `${name[0].toUpperCase()}${name.slice(1)}${tag}`, password: `pw-${tag}-${Math.floor(Math.random() * 1e9)}`, kind });

async function arrive(u) {
  const p = new Player(u.name);
  await p.start();
  await toBattleNet(p);
  await makeAccount(p, u.account, u.password);
  await makeCharacter(p, u.hero, [400, 330], u.kind);
  return p;
}

// A join the realm must refuse with this code; the frame is what the player read.
async function refused(p, game, code, what, options) {
  const from = await joinGame(p, game, options);
  await realmSays(new RegExp(`not let into a game: ${code}$`), { from, secs: 30 });
  await sleep(2000);
  await p.shot(what);
  await p.click(482, 418, 1500);  // cancel
  say(`${what}: refused with 0x${code}`);
}

await run('games', async () => {
  const one = user('host');
  const two = user('guest');
  const three = user('plain', { ladder: false });
  const four = user('hard', { hardcore: true });
  const a = await arrive(one);
  // D2_ONLY=hardcore: that part alone.
  async function hardcore() {
    const d = await arrive(four);
    await createGame(d, `h${tag}`);
    await inGame(d);
    say('a hardcore character makes and enters a game');
    await refused(a, `h${tag}`, '71', 'softcore-into-hardcore');
  }
  if (process.env.D2_ONLY === 'hardcore') return hardcore();
  const b = await arrive(two);
  const c = await arrive(three);

  await createGame(a, `p${tag}`, { password: 'sesame' });
  await inGame(a);
  await refused(b, `p${tag}`, '29', 'wrong-password', { password: 'open' });
  await refused(b, `p${tag}`, '29', 'no-password');
  await joinGame(b, `p${tag}`, { password: 'sesame' });
  await inGame(b);
  say('the right password lets in');
  await refused(c, `p${tag}`, '29', 'plain-without-password');
  await refused(c, `p${tag}`, '7d', 'non-ladder-into-ladder', { password: 'sesame' });
  await leaveGame(b, two.hero);
  await leaveGame(a, one.hero);

  await createGame(a, `f${tag}`, { players: 1 });
  await inGame(a);
  await refused(b, `f${tag}`, '2b', 'game-full');
  await leaveGame(a, one.hero);

  // Emptied, and not yet closed: it lets in. After it has closed, it does not exist.
  const from = realmLog().length;
  await joinGame(b, `f${tag}`);
  await inGame(b);
  say('a game just emptied lets in');
  await leaveGame(b, two.hero);
  await realmSays(/: game \d+ closed$|d2realm: game \d+ closed/, { from, secs: 420 });
  await refused(b, `f${tag}`, '2a', 'game-closed');
  await createGame(b, `n${tag}`);
  await inGame(b);
  say('and the player goes on to a new one');
  await leaveGame(b, two.hero);
  await c.close();
  await hardcore();
});
