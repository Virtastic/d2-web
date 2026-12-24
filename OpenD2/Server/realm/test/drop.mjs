// Item copying by a browser that is killed and comes back at once: one
// player drops one scroll on the ground and gives another away, is killed before leaving, logs
// on and joins again. Each scroll is counted in the game (both players and the ground) and in
// the stored saves.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node drop.mjs
import { Player, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { chooseCharacter, inGame, joinGame, logOn, createGame, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';
import { savedItems } from './saves.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const users = ['giver', 'taker'].map((who) => ({ who, account: `${who.slice(0, 2)}${tag}`, hero: `${who === 'giver' ? 'Gi' : 'Ta'}${tag}`, password: `pw-${tag}-${Math.floor(Math.random() * 1e9)}` }));
const [giver, taker] = users;
const game = `d${tag}`;

// The items a player carries (inventory, belt, body and cursor), and those on the ground near.
const count = (lines, code) => lines.filter((l) => new RegExp(`script: ITEM (player|cursor) ${code} `).test(l)).length;
const carried = async (p, code) => count(await p.do('items'), code);
const onGround = async (p, code) => (await p.do('look 60')).filter((l) => new RegExp(`script: UNIT type=4 class=\\d+ ${code}`).test(l)).length;

async function tally(players, codes) {
  const out = {};
  for (const code of codes) {
    const each = {};
    for (const p of players) each[p.name] = await carried(p, code);
    each.ground = await onGround(players[players.length - 1], code);
    out[code] = each;
  }
  return out;
}

async function enter(p, u, make) {
  await p.start();
  await toBattleNet(p);
  if (make) {
    await makeAccount(p, u.account, u.password);
    await makeCharacter(p, u.hero);
  } else {
    const from = await logOn(p, u.account, u.password);
    await realmSays(new RegExp(`${u.account} on the realm`), { from, secs: 60 });
    await sleep(3000);
    await chooseCharacter(p, u.hero);
  }
}

await run('drop', async () => {
  const b = new Player('taker');
  const a = new Player('giver');
  await enter(a, giver, true);
  await enter(b, taker, true);
  await createGame(a, game);
  await inGame(a);
  await joinGame(b, game);
  await inGame(b);
  const before = await tally([a, b], ['tsc', 'isc']);
  say(`before: ${JSON.stringify(before)}`);

  // Both scrolls onto the ground from the giver's inventory; the taker picks one up.
  await a.do('key I');
  for (const code of ['tsc', 'isc']) {
    await a.do(`use ${code} inv`);
    await sleep(500);
    await a.do(code === 'tsc' ? 'click 150 280' : 'click 250 380');
    await sleep(2500);
  }
  await a.do('key I');
  await b.do('pickup isc 60', { secs: 90 });
  await sleep(2000);
  const given = await tally([a, b], ['tsc', 'isc']);
  say(`dropped and given: ${JSON.stringify(given)}`);
  await a.shot('dropped');

  const from = realmLog().length;
  a.kill();
  say('the giver\'s browser is killed');
  const killed = Date.now();
  const a2 = new Player('giver2');
  await enter(a2, giver, false);
  say(`stored after the kill: ${JSON.stringify(savedItems(giver.account, giver.hero))}`);
  await joinGame(a2, game);
  await inGame(a2);
  say(`back in the same game ${((Date.now() - killed) / 1000).toFixed(0)} s after the kill`);
  await sleep(3000);
  const after = await tally([a2, b], ['tsc', 'isc']);
  say(`after: ${JSON.stringify(after)}`);

  // Every player leaves, and the saves are what the next game will have.
  const mark = realmLog().length;
  a2.kill();
  b.kill();
  await realmSays(new RegExp(`(${giver.hero}|${taker.hero}) left`), { from: mark, count: 2, secs: 90 });
  await sleep(1000);
  const stored = { giver: savedItems(giver.account, giver.hero), taker: savedItems(taker.account, taker.hero) };
  say(`stored: ${JSON.stringify(stored)}`);
  say(realmLog().slice(from).split('\n').filter((l) => /saved|left|admitted|closed|not let/.test(l)).join('\n'));

  const twice = [];
  for (const code of ['tsc', 'isc']) {
    const inPlay = after[code].giver2 + after[code].taker + after[code].ground;
    const kept = stored.giver.filter((c) => c === code).length + stored.taker.filter((c) => c === code).length;
    // Each player starts with one of each.
    const wantPlay = before[code].giver + before[code].taker;
    if (inPlay !== wantPlay) twice.push(`${code}: ${inPlay} in the game, ${wantPlay} before`);
    if (kept > wantPlay) twice.push(`${code}: ${kept} stored, ${wantPlay} before`);
  }
  if (twice.length) throw new Error(twice.join('; '));
});
