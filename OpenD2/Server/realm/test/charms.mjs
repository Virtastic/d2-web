// The charms that break immunities on the realm, by a character outside the ladder: in Hell most of
// what lives in Travincal is immune to cold. While the realm's rule is off her cold spell takes none of
// those any life, with the charm in her pack; with it on it does, and the charm is in the character the
// realm keeps.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node charms.mjs
//
// It changes the realm's rule "immunity-charms" and puts back what was there. Her save is rewritten in the
// realm's folder while she is in no game (web/scripts/make-character.mjs): Hell's Kurast Docks, with the
// charm against cold in her pack and Ice Blast on both buttons.
import { execFileSync } from 'node:child_process';
import { mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { OUT, Player, STACK, run, say, sleep } from './player.mjs';
import { chooseCharacter, createGame, inGame, leaveGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const account = `cha${tag}`;
const password = `pw-${tag}-${Math.floor(Math.random() * 1e9)}`;
const hero = `Cold${tag}`;
const save = `/accounts/chars/${account}/${hero.toLowerCase()}.d2s`;
const RULE = 'immunity-charms';
const maker = fileURLToPath(new URL('../../../../web/scripts/make-character.mjs', import.meta.url));

function ask(...words) {
  const code = `import('/app/web/realm-admin.mjs').then((m) => m.askRealm('/control/realm.sock', ...${JSON.stringify(words)})).then((a) => console.log(JSON.stringify(a)))`;
  const answer = JSON.parse(execFileSync('docker', ['exec', `${STACK}-web-1`, 'node', '-e', code], { encoding: 'utf8' }));
  if (answer.error) throw new Error(`${words[0]}: ${answer.error}`);
  return answer;
}
const inRealm = (command, input) => execFileSync('docker', ['exec', '-i', `${STACK}-realm-1`, 'sh', '-c', command], { input });

const before = JSON.stringify(ask('rules')).match(new RegExp(`"${RULE}":"?(\\w+)`))?.[1];
say(`the rule was ${before}`);

// From the docks to Travincal, the eighth of the waypoint panel.
async function toTravincal(p) {
  await inGame(p);
  await sleep(3000);
  await p.do(['expect area == 75', 'expect n:cm3:inv == 1', 'expect stat:43 == -90', 'object waypoint']);
  await sleep(700);
  await p.do('down 250 383 panel');
  await sleep(150);
  await p.do('up 250 383 panel');
  await p.do(['waitfor area 83', 'mark']);
}

// With the rule so, a game of her own in which she does what the verb says. She stands alone among the
// council's zealots and may be killed before it is settled, which shows nothing: then again, from the
// same save in a new game, three times at most. Any other failure is one.
async function inTravincal(name, rule, verb) {
  ask('rules-set', RULE, rule);
  for (let attempt = 1; ; attempt++) {
    inRealm(`cat > ${save}`, readFileSync(`${OUT}/cold.d2s`));
    const p = new Player(`${name}${attempt}`);
    await p.start();
    await toBattleNet(p);
    await logOn(p, account, password);
    await sleep(8000);
    await chooseCharacter(p, hero);
    await createGame(p, `c${tag}${name}${attempt}`, { difficulty: 2 });
    await toTravincal(p);
    let failure = null;
    try { await p.do([verb, 'expect casts > mark'], { secs: 400 }); } catch (error) { failure = error; }
    const died = failure && await p.line(/script: the player died/);
    say(`${p.name}: ${failure ? failure.message : await p.line(/script: class=\d+ (is immune|lost life)/)}${died ? ', she died' : ''}`);
    await p.shot('end');
    // She is still among them, where the menu is hard to reach: the browser closes, and the realm lets her go.
    const errors = await p.close();
    if (errors.length) throw new Error(`${p.name} had errors: ${errors[0]}`);
    for (let i = 0; JSON.stringify(ask('state')).toLowerCase().includes(hero.toLowerCase()); i++) {
      if (i > 60) throw new Error(`${hero} is still online two minutes after her browser closed`);
      await sleep(2000);
    }
    if (!failure) return;
    if (!died || attempt === 3) throw failure;
  }
}

await run('charms', async () => {
  try {
    ask('rules-set', RULE, '0');
    const p = new Player('maker');
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, account, password);
    await makeCharacter(p, hero, [622, 320], { ladder: false });  // the Sorceress
    await createGame(p, `c${tag}0`);
    await inGame(p);
    await sleep(3000);
    await leaveGame(p, hero);
    await p.close();

    mkdirSync(OUT, { recursive: true });
    writeFileSync(`${OUT}/new.d2s`, inRealm(`cat ${save}`));
    execFileSync('node', [maker, `${OUT}/new.d2s`, `${OUT}/cold.d2s`, '--act', '3', '--hell', '--level80',
      '--keys', '45', '--pack', 'cold@0,0']);

    await inTravincal('off', '0', 'kill immune 1');  // as in the original
    await inTravincal('on', '1', 'kill cold 1');
  } finally {
    if (before !== undefined) ask('rules-set', RULE, before === '1' || before === 'true' ? '1' : '0');
  }
});
