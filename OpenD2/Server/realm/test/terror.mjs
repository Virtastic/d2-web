// The terror zones on the realm: the maker of a game has beaten Baal, and both players in it are told the
// same zone, the one the clock says. In a game whose maker has not, and with the realm's rule off, none is.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node terror.mjs
//
// D2_BLOOD_MOOR=1 says the realm's clock was started in Blood Moor's turn (D2_TERROR_CLOCK=1798776000):
// then its monsters are worth experience to a character of level 80 in Normal, and not with the rule off.
//
// It changes the realm's rule "terror-zones" and puts back what was there. The two saves are rewritten
// in the realm's folder while they are in no game (web/scripts/make-character.mjs).
import { execFileSync } from 'node:child_process';
import { readFileSync, writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { OUT, Player, STACK, run, say, sleep } from './player.mjs';
import { chooseCharacter, createGame, inGame, joinGame, leaveGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const password = `pw-${tag}-${Math.floor(Math.random() * 1e9)}`;
const maker = { account: `tza${tag}`, hero: `Baal${tag}` };
const guest = { account: `tzb${tag}`, hero: `New${tag}` };
const RULE = 'terror-zones';
const bloodMoor = process.env.D2_BLOOD_MOOR === '1';
const tool = fileURLToPath(new URL('../../../../web/scripts/make-character.mjs', import.meta.url));

function ask(...words) {
  const code = `import('/app/web/realm-admin.mjs').then((m) => m.askRealm('/control/realm.sock', ...${JSON.stringify(words)})).then((a) => console.log(JSON.stringify(a)))`;
  const answer = JSON.parse(execFileSync('docker', ['exec', `${STACK}-web-1`, 'node', '-e', code], { encoding: 'utf8' }));
  if (answer.error) throw new Error(`${words[0]}: ${answer.error}`);
  return answer;
}
const inRealm = (command, input) => execFileSync('docker', ['exec', '-i', `${STACK}-realm-1`, 'sh', '-c', command], { input });

// A new character becomes one of level 80 in the realm's folder, and logs on.
async function grown(who, name, ...how) {
  const save = `/accounts/chars/${who.account}/${who.hero.toLowerCase()}.d2s`;
  writeFileSync(`${OUT}/${name}-new.d2s`, inRealm(`cat ${save}`));
  execFileSync('node', [tool, `${OUT}/${name}-new.d2s`, `${OUT}/${name}.d2s`, '--act', '1', '--level80', '--keys', '45', ...how]);
  inRealm(`cat > ${save}`, readFileSync(`${OUT}/${name}.d2s`));
  const p = new Player(name);
  await p.start();
  await toBattleNet(p);
  await logOn(p, who.account, password);
  await sleep(8000);
  await chooseCharacter(p, who.hero);
  return p;
}
const told = (p) => p.do(bloodMoor ? 'expect terror == 0' : ['expect terror >= 0', 'expect terror == terrornow']);

async function enter(who, name) {
  const p = new Player(name);
  await p.start();
  await toBattleNet(p);
  await makeAccount(p, who.account, password);
  await makeCharacter(p, who.hero, [622, 320], { ladder: false });  // a Sorceress
  return p;
}

const before = JSON.stringify(ask('rules')).match(new RegExp(`"${RULE}":"?(\\w+)`))?.[1];
say(`the rule was ${before}`);

await run('terror', async () => {
  try {
    ask('rules-set', RULE, '1');
    // In games of their own: neither has beaten Baal.
    await Promise.all([[maker, 'maker-new', 'm'], [guest, 'guest-new', 'g']].map(async ([who, name, letter]) => {
      const p = await enter(who, name);
      await createGame(p, `t${tag}${letter}`);
      await inGame(p);
      await sleep(2000);
      await p.do('expect terror == -1');
      await leaveGame(p, who.hero);
      await p.close();
    }));
    // The guest has not still. He is of the maker's level: a game takes nobody 8 levels from its maker's.
    const [a, b] = await Promise.all([grown(maker, 'maker', '--hell', '--baal'), grown(guest, 'guest')]);

    await createGame(a, `t${tag}1`);
    await inGame(a);
    await sleep(2000);
    await told(a);
    await a.shot('told');
    await joinGame(b, `t${tag}1`);
    await inGame(b);
    await sleep(2000);
    await told(b);
    await b.shot('told');
    if (bloodMoor) {
      await a.do(['timeout 300', 'travel 2', 'mark', 'kill 3', 'expect exp > mark'], { secs: 400 });
      await a.shot('killed');
    }
    await leaveGame(b, guest.hero);
    await leaveGame(a, maker.hero);

    ask('rules-set', RULE, '0');
    await createGame(a, `t${tag}2`);
    await inGame(a);
    await sleep(2000);
    await a.do('expect terror == -1');
    if (bloodMoor) await a.do(['timeout 300', 'travel 2', 'mark', 'kill 3', 'expect exp == mark'], { secs: 400 });
    await leaveGame(a, maker.hero);
  } finally {
    if (before !== undefined) ask('rules-set', RULE, before === '1' || before === 'true' ? '1' : '0');
  }
});
