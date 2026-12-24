// A player in a game loses the network without a goodbye: nothing closes.
// The same player, on another browser, must be back in a game within about a minute, and never
// while the first still holds the character.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node vanish.mjs
import { Player, URL_, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { blackhole } from './blackhole.mjs';
import { chooseCharacter, createGame, inGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const account = `van${tag}`;
const hero = `Vanya${tag}`;
const password = `pw-${tag}-${Math.floor(Math.random() * 1e9)}`;

await run('vanish', async () => {
  const net = await blackhole(Number(new URL(URL_).port));
  const first = new Player('first', { url: net.url });
  await first.start();
  await toBattleNet(first);
  await makeAccount(first, account, password);
  await makeCharacter(first, hero);
  await createGame(first, `v${tag}`);
  await inGame(first);
  await realmSays(new RegExp(`${hero.toLowerCase()} entered|${hero} entered`));

  const from = realmLog().length;
  net.cut();
  const cutAt = Date.now();
  say('the first browser\'s network is gone');
  await realmSays(new RegExp(`${hero} left`, 'i'), { from, secs: 75 });
  say(`the character left its game ${((Date.now() - cutAt) / 1000).toFixed(0)} s after the cut`);
  first.kill();

  // The owner, on another browser, at once.
  const second = new Player('second');
  await second.start();
  await toBattleNet(second);
  const logon = await logOn(second, account, password);
  await realmSays(new RegExp(`${account} on the realm`), { from: logon, secs: 60 });
  await sleep(3000);
  await chooseCharacter(second, hero);
  await createGame(second, `w${tag}`);
  await inGame(second);
  const back = (Date.now() - cutAt) / 1000;
  say(`back in a game ${back.toFixed(0)} s after the cut`);
  net.close();
});
