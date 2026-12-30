// Automatic gold pickup and the loot filter on the realm, by a ladder character: nothing while the
// realm's rule is off, however much the player wants it; with it on, gold comes from monsters killed
// without one click on it, and is in the character the realm keeps. The filter is the player's own
// and works either way.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node loot.mjs
//
// It changes the realm's rule "auto-gold" and puts back what was there.
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { Player, STACK, run, say, sleep } from './player.mjs';
import { createGame, inGame, leaveGame, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const account = `loo${tag}`;
const hero = `Gold${tag}`;
const filter = readFileSync(new URL('../../../../web/scripts/8e-loot-filter.filter', import.meta.url), 'utf8');

function ask(...words) {
  const code = `import('/app/web/realm-admin.mjs').then((m) => m.askRealm('/control/realm.sock', ...${JSON.stringify(words)})).then((a) => console.log(JSON.stringify(a)))`;
  const answer = JSON.parse(execFileSync('docker', ['exec', `${STACK}-web-1`, 'node', '-e', code], { encoding: 'utf8' }));
  if (answer.error) throw new Error(`${words[0]}: ${answer.error}`);
  return answer;
}

// A number as the script's own "expect" says it, whatever it is.
async function field(p, name) {
  const lines = await p.do(`expect ${name} >= 0`);
  return Number(/: it is (-?\d+)/.exec(lines.findLast((l) => l.includes(`expect ${name} `)))[1]);
}

const before = JSON.stringify(ask('rules')).match(/"auto-gold":"?(\w+)/)?.[1];
say(`the rule was ${before}`);
await run('loot', async () => {
  try {
    ask('rules-set', 'auto-gold', '0');
    const p = new Player('gold', { gold: true, loot: filter });
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, account, `pw-${tag}-${Math.floor(Math.random() * 1e9)}`);
    await makeCharacter(p, hero);

    // The rule is off. The filter hides one scroll of two only where there is no room for both.
    await createGame(p, `g${tag}1`);
    await inGame(p);
    await sleep(3000);
    await p.do(['expect autogold == 0', 'expect lootrules == 4', 'key I', 'waitfor ui 1', 'put isc inv ground', 'put tsc inv ground']);
    await p.key('Escape', 800);
    await p.do(['expect noui 1', 'move 400 100', 'keydown Left Alt']);
    await sleep(800);
    await p.do('expect labels == 2');
    await p.shot('labels');
    await p.do(['keyup Left Alt', 'hover tsc yes', 'move 400 100', 'pickup isc']);
    await leaveGame(p, hero);

    // The rule is on.
    ask('rules-set', 'auto-gold', '1');
    await createGame(p, `g${tag}2`);
    await inGame(p);
    await sleep(3000);
    await p.do('expect autogold == 1');
    const from = await field(p, 'gold');
    await p.do(['timeout 400', 'travel 2', 'kill 12'], { secs: 800 });
    const now = await field(p, 'gold');
    say(`gold ${from}, then ${now}`);
    if (now <= from) throw new Error('no gold came');
    await leaveGame(p, hero);

    // The realm kept it.
    await createGame(p, `g${tag}3`);
    await inGame(p);
    await sleep(3000);
    const kept = await field(p, 'gold');
    if (kept < now) throw new Error(`${now} gold when leaving, ${kept} when back`);
    await leaveGame(p, hero);
  } finally {
    if (before !== undefined) ask('rules-set', 'auto-gold', before === '1' || before === 'true' ? '1' : '0');
  }
});
