// The ladder's items and the Pandemonium Event on the realm, by a character outside the ladder: while
// the realm's rules are off her runes make no ladder runeword, and the cube refuses the ladder's rune
// recipe and the three keys; with them on it is a runeword, a rune, and a portal she goes through, and
// what she made is in the character the realm keeps.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node ladder.mjs
//
// It changes the realm's rules "ladder-items" and "pandemonium-event" and puts back what was there. Her
// save is rewritten in the realm's folder while she is in no game (web/scripts/make-character.mjs):
// Hell's Harrogath, with the runes, the keys and the cube in her pack.
import { execFileSync } from 'node:child_process';
import { mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { OUT, Player, STACK, run, say, sleep } from './player.mjs';
import { chooseCharacter, createGame, inGame, leaveGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const account = `lad${tag}`;
const password = `pw-${tag}-${Math.floor(Math.random() * 1e9)}`;
const hero = `Word${tag}`;
const save = `/accounts/chars/${account}/${hero.toLowerCase()}.d2s`;
const RULES = ['ladder-items', 'pandemonium-event'];
const maker = fileURLToPath(new URL('../../../../web/scripts/make-character.mjs', import.meta.url));

function ask(...words) {
  const code = `import('/app/web/realm-admin.mjs').then((m) => m.askRealm('/control/realm.sock', ...${JSON.stringify(words)})).then((a) => console.log(JSON.stringify(a)))`;
  const answer = JSON.parse(execFileSync('docker', ['exec', `${STACK}-web-1`, 'node', '-e', code], { encoding: 'utf8' }));
  if (answer.error) throw new Error(`${words[0]}: ${answer.error}`);
  return answer;
}
const inRealm = (command, input) => execFileSync('docker', ['exec', '-i', `${STACK}-realm-1`, 'sh', '-c', command], { input });

const rules = JSON.stringify(ask('rules'));
const before = RULES.map((rule) => [rule, rules.match(new RegExp(`"${rule}":"?(\\w+)`))?.[1]]);
say(`the rules were ${before.map((r) => r.join(' ')).join(', ')}`);

// The four runes on the sword, the ladder's recipe and then the keys in the cube.
const ALL = ['key I', 'waitfor ui 1', 'put r07 inv inv 0 1', 'put r10 inv inv 0 1', 'put r09 inv inv 0 1', 'put r11 inv inv 0 1'];
const RUNES = ['use box inv right', 'waitfor ui 26', 'put r23 inv cube 0 0', 'put r23 inv cube 1 0', 'put gsv inv cube 0 1', 'transmute'];
const KEYS = ['put pk1 inv cube 0 0', 'put pk2 inv cube 1 0', 'put pk3 inv cube 2 0', 'transmute'];

// One at a time: the realm answers each before the next item is taken up.
async function each(p, steps) {
  for (const step of steps) { await p.do(step); await sleep(700); }
  await sleep(2000);
}

await run('ladder', async () => {
  try {
    for (const rule of RULES) ask('rules-set', rule, '0');
    let p = new Player('maker');
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, account, password);
    await makeCharacter(p, hero, [400, 330], { ladder: false });
    await createGame(p, `w${tag}0`);
    await inGame(p);
    await sleep(3000);
    await leaveGame(p, hero);
    await p.close();

    mkdirSync(OUT, { recursive: true });
    writeFileSync(`${OUT}/new.d2s`, inRealm(`cat ${save}`));
    execFileSync('node', [maker, `${OUT}/new.d2s`, `${OUT}/hell.d2s`, '--act', '5', '--hell',
      '--pack', 'crs@0,0+box@2,0+r07@4,0+r10@5,0+r09@6,0+r11@7,0+r23@4,1+r23@5,1+gsv@6,1+pk1@4,2+pk2@5,2+pk3@6,2']);
    const give = () => inRealm(`cat > ${save}`, readFileSync(`${OUT}/hell.d2s`));
    give();

    p = new Player('player');
    await p.start();
    await toBattleNet(p);
    await logOn(p, account, password);
    await sleep(8000);
    await chooseCharacter(p, hero);

    // The rules are off: as in the original.
    await createGame(p, `w${tag}1`, { difficulty: 2 });
    await inGame(p);
    await sleep(3000);
    await p.do('expect area == 109');
    await each(p, ALL);
    await p.do('expect word:crs:inv == 0');
    await each(p, RUNES);
    await p.do('expect n:r23:cube == 2');
    await each(p, ['put r23 cube inv 7 1', 'put r23 cube inv 8 1', 'put gsv cube inv 9 1', ...KEYS]);
    await p.do(['expect n:pk*:cube == 3', 'expect area == 109']);
    await p.key('Escape', 800);
    await p.do(['expect noui 26', 'expect noui 1']);
    await leaveGame(p, hero);

    // The rules are on, and she has it all again.
    for (const rule of RULES) ask('rules-set', rule, '1');
    give();
    await createGame(p, `w${tag}2`, { difficulty: 2 });
    await inGame(p);
    await sleep(3000);
    await each(p, ALL);
    await p.do('expect word:crs:inv == 1');
    await each(p, RUNES);
    await p.do(['expect n:any:cube == 1', 'expect n:r24:cube == 1']);
    await each(p, ['put r24 cube inv 7 1', ...KEYS]);
    await p.do('expect n:any:cube == 0');
    await p.key('Escape', 800);
    await p.do(['expect noui 26', 'expect noui 1', 'object portal', 'expect area >= 133', 'expect area <= 135']);
    await p.shot('place');
    await leaveGame(p, hero);

    // The realm kept them.
    await createGame(p, `w${tag}3`, { difficulty: 2 });
    await inGame(p);
    await sleep(3000);
    await p.do(['expect word:crs:inv == 1', 'expect n:r24:inv == 1', 'expect n:pk*:inv == 0']);
    await leaveGame(p, hero);
  } finally {
    for (const [rule, was] of before) if (was !== undefined) ask('rules-set', rule, was === '1' || was === 'true' ? '1' : '0');
  }
});
