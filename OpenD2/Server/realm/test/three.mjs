// Three players in one game: all see each other, one leaves and comes back
// late, a party is made, two trade a scroll, one turns hostile.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node three.mjs
//   D2_BROWSERS=firefox,chromium    each player's browser in turn, and as many players as named
//                                   when that is two: the last is the one who leaves and comes back
import { existsSync, readFileSync, unlinkSync } from 'node:fs';
import { Player, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { createGame, inGame, joinGame, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const game = `t${tag}`;
const browsers = (process.env.D2_BROWSERS || '').split(',').filter(Boolean);
const users = ['one', 'two', 'three'].slice(0, browsers.length === 2 ? 2 : 3).map((who) => ({ who, account: `${who.slice(0, 2)}${tag}`, hero: `${{ one: 'On', two: 'Tw', three: 'Th' }[who]}${tag}`, password: `pw-${tag}-${Math.floor(Math.random() * 1e9)}` }));

const others = async (p) => (await p.do('look 80')).map((l) => /script: UNIT type=0 .*guid=(\d+) .*screen=(-?\d+),(-?\d+)/.exec(l)).filter(Boolean)
  .map((m) => ({ guid: Number(m[1]), x: Number(m[2]), y: Number(m[3]) }));
const carried = async (p, code) => (await p.do('items')).filter((l) => new RegExp(`script: ITEM (player|cursor) ${code} `).test(l)).length;

async function sees(players, how) {
  await sleep(3000);
  for (const p of players) {
    const n = (await others(p)).length;
    say(`${p.name} sees ${n} other players ${how}`);
    if (n !== players.length - 1) { await p.shot('unseen'); throw new Error(`${p.name} sees ${n} others, not ${players.length - 1}, ${how}`); }
  }
}

await run('three', async () => {
  const players = users.map((u, i) => new Player(u.who, { ...browsers.length && { browser: browsers[i % browsers.length] } }));
  const [a, b, c] = players;  // c: none in a game of two
  const last = players.at(-1);
  say(players.map((p) => `${p.name}: ${p.kind}`).join(', '));
  for (const [i, p] of players.entries()) {
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, users[i].account, users[i].password);
    await makeCharacter(p, users[i].hero);
  }
  await createGame(a, game);
  await inGame(a);
  await joinGame(b, game);
  await inGame(b);
  await sees([a, b], 'with two in the game');
  if (players.length > 2) {
    await joinGame(last, game);
    await inGame(last);
    await sees(players, 'after the third joined late');
  }

  // The last leaves by the game's own menu, and comes back.
  await last.key('Escape', 1000);
  await last.shot('menu');
  const from = realmLog().length;
  await last.click(400, 280, 3000);  // save and exit game
  await realmSays(new RegExp(`${users.at(-1).hero} left`), { from, secs: 60 });
  await sees(players.slice(0, -1), 'after the last left');
  await sleep(5000);
  await last.shot('lobby');
  await joinGame(last, game);
  await inGame(last);
  await sees(players, 'after the last came back');

  // A party: the first invites the others from the party screen.
  await a.key('P', 1500);
  await a.shot('party-before');
  for (const y of [142, 180].slice(0, players.length - 1)) await a.click(297, y, 1500);
  await a.key('P', 1000);
  for (const p of players.slice(1)) {
    await p.key('P', 1500);
    await p.click(297, 142, 1500);  // accept
    await p.key('P', 1000);
  }
  // A partied player sees the others' portraits, each with its green life bar, at the top left.
  await sleep(2000);
  for (const p of players) {
    await p.shot('partied');
    for (const x of [38, 94].slice(0, players.length - 1)) {
      const [r, g, bl] = await p.pixel(x, 17);
      if (!(g > 80 && r < 60 && bl < 60)) throw new Error(`${p.name} has no party portrait at ${x} (${r},${g},${bl})`);
    }
  }
  say(`the ${players.length} are one party`);

  // The first trades its town portal scroll to whoever its click asks.
  const [other] = await others(a);
  const [x, y] = [other.x, other.y - 30];
  await a.do(`move ${x} ${y}`); await sleep(500);
  await a.do(`down ${x} ${y}`); await sleep(200);
  await a.do(`up ${x} ${y}`); await sleep(3000);
  for (const p of players.slice(1)) await p.click(320, 104, 2500);  // "agree to trade", for the one asked
  await a.do('use tsc inv');
  await sleep(800);
  await a.click(113, 332, 2000);  // into its own half
  await a.shot('offered');
  await a.click(318, 462, 4000);
  for (const p of players.slice(1)) await p.click(318, 462, 4000);
  const scrolls = [];
  for (const p of players) scrolls.push(await carried(p, 'tsc'));
  say(`town portal scrolls after the trade: ${scrolls.join(', ')}`);
  if (scrolls[0] !== 0 || scrolls.reduce((n, v) => n + v) !== players.length) { await a.shot('trade-failed'); throw new Error(`scrolls ${scrolls.join(', ')} after the trade`); }

  // Hostility needs level 9 of both (the game's rule), so these new characters cannot try it.
  // D2_EXPLORE=<file>: hold here and run each piece of JavaScript written to that file, to find
  // the places of new screens. "end" leaves.
  const file = process.env.D2_EXPLORE;
  if (file) {
    const Piece = Object.getPrototypeOf(async () => {}).constructor;
    for (let code = ''; code !== 'end';) {
      await sleep(1000);
      if (!existsSync(file)) continue;
      code = readFileSync(file, 'utf8').trim();
      unlinkSync(file);
      if (code === 'end') break;
      try { say(`explore: ${JSON.stringify(await new Piece('a', 'b', 'c', 'sleep', code)(a, b, c, sleep))}`); } catch (e) { say(`explore failed: ${e.message}`); }
    }
  }
});
