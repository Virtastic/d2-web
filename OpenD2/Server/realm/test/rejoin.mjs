// A player's browser dies while it is joining a game, and the player comes
// straight back with a new one: the first ask to join must get them in. A second player stays
// in the game all along.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node rejoin.mjs
//
// D2_SECS: how long to keep asking before giving up (default 30); the time taken is printed.
import { Player, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { chooseCharacter, createGame, inGame, joinGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const game = `r${tag}`;
const host = { account: `hos${tag}`, hero: `Hos${tag}`, password: `pw-${tag}-host` };
const back = { account: `bac${tag}`, hero: `Bac${tag}`, password: `pw-${tag}-back` };
const limit = Number(process.env.D2_SECS ?? 30);

await run('rejoin', async () => {
  const a = new Player('host');
  const b = new Player('dies');
  for (const [p, u] of [[a, host], [b, back]]) {
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, u.account, u.password);
    await makeCharacter(p, u.hero);
  }
  await createGame(a, game);
  await inGame(a);

  // The game connection says its first thing, the game logon, and nothing after it: the browser
  // is stopped there, and killed once the realm has let it in.
  await b.page.evaluate(`(() => { const send = WebSocket.prototype.send; const said = new WeakSet();
    WebSocket.prototype.send = function (data) {
      if (!this.url.endsWith('/net/4000')) return send.call(this, data);
      if (said.has(this)) return undefined;
      said.add(this);
      return send.call(this, data);
    }; })()`);
  const from = await joinGame(b, game);
  await realmSays(new RegExp(`${back.hero.toLowerCase()} admitted`), { from, secs: 60 });
  b.kill();
  const killed = Date.now();
  if (realmLog().slice(from).includes(`${back.hero} entered`)) throw new Error('the browser had entered before it was killed');
  say('the browser is killed while it joins');

  const c = new Player('back');
  await c.start();
  await toBattleNet(c);
  await logOn(c, back.account, back.password);
  await sleep(5000);
  await chooseCharacter(c, back.hero);
  const asked = realmLog().length;
  await joinGame(c, game);
  let tries = 1;
  for (;;) {
    await c.shot(`asked-${tries}`);  // a second after the click
    await sleep(4000);
    if (realmLog().slice(asked).includes(`${back.hero} entered`)) break;
    await c.shot(`refused-${tries}`);
    if (Date.now() - killed > limit * 1000) throw new Error(`still not in after ${limit} s and ${tries} asks`);
    await sleep(5000);
    await joinGame(c, game);  // the panel is gone after a refusal
    tries++;
  }
  say(`back in ${Math.round((Date.now() - killed) / 1000)} s after the kill, ${tries} asks`);
  await inGame(c);
  await c.shot('back-in');
  if (/left/.test(realmLog().slice(asked).split('\n').filter((l) => l.includes(host.hero)).join())) throw new Error('the host left');
});
