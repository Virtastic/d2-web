// The stash's pages on the realm, by an account with three characters: pages of one's own and shared
// ones, a browser killed on another page, the shared pages handed from one character to the next, two
// characters in play at once, one that is not of the ladder, and the season's end. After each step
// every scroll is counted in what the realm has stored: none lost, none twice.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node stash.mjs
//
// It turns the realm's stash pages on, and ends its season: not for a server somebody plays on.
import { execFileSync } from 'node:child_process';
import { Player, STACK, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { createGame, inGame, leaveGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const account = `sta${tag}`;
const password = `pw-${tag}-${Math.floor(Math.random() * 1e9)}`;
const [first, second, third] = ['Aa', 'Bb', 'Cc'].map((s) => s + tag);  // the list is in this order
const SLOTS = { [first]: [170, 120], [second]: [440, 120], [third]: [170, 215] };
const CODES = ['isc', 'tsc'];  // each character starts with one of each

// A question on the admin page's channel, from the web server's container, which has the socket.
function ask(...words) {
  const code = `import('/app/web/realm-admin.mjs').then((m) => m.askRealm('/control/realm.sock', ...${JSON.stringify(words)})).then((a) => console.log(JSON.stringify(a)))`;
  const answer = JSON.parse(execFileSync('docker', ['exec', `${STACK}-web-1`, 'node', '-e', code], { encoding: 'utf8' }));
  if (answer.error) throw new Error(`${words[0]}: ${answer.error}`);
  return answer;
}

// The codes of the items in a stored file (saves.mjs says how they are found).
function codes(bytes, from) {
  const found = [];
  const bits = (at, n) => { let v = 0; for (let i = 0; i < n; i++) v |= ((bytes[(at + i) >> 3] >> ((at + i) & 7)) & 1) << i; return v >>> 0; };
  for (let at = from; at + 14 <= bytes.length; at++) {
    if (bytes[at] !== 0x4a || bytes[at + 1] !== 0x4d) continue;
    const code = [0, 1, 2, 3].map((i) => String.fromCharCode(bits(at * 8 + 76 + 8 * i, 8))).join('');
    if (/^[a-z0-9]{3} $/.test(code)) found.push(code.trim());
  }
  return found;
}

// What the realm has of the account: { file: 'isc tsc' }, only the scrolls.
function stored() {
  const folder = `/accounts/chars/${account}`;
  const exec = (...args) => execFileSync('docker', ['exec', `${STACK}-realm-1`, ...args], { maxBuffer: 1 << 24 });
  const all = {};
  for (const file of exec('ls', '-A', folder).toString().split('\n').filter(Boolean)) {
    if (/journal|\.new$/.test(file)) throw new Error(`${file} was left behind`);
    all[file.replace(tag, '')] = codes(exec('cat', `${folder}/${file}`), file.endsWith('.d2s') ? 0x14f : 0).filter((c) => CODES.includes(c)).sort().join(' ');
  }
  return all;
}

function check(what, characters, want) {
  const all = stored();
  say(`${what}: ${JSON.stringify(all)}`);
  for (const code of CODES) {
    const n = Object.values(all).join(' ').split(' ').filter((c) => c === code).length;
    if (n !== characters) throw new Error(`${what}: ${n} of ${code} stored, ${characters} were made`);
  }
  for (const [file, scrolls] of Object.entries(want)) {
    if ((all[file] ?? '') !== scrolls) throw new Error(`${what}: ${file} has "${all[file] ?? ''}", not "${scrolls}"`);
  }
}

async function enter(name, hero, { make = null, account: isNew = false } = {}) {
  const p = new Player(name);
  await p.start();
  // Its connections, for cut().
  await p.page.evaluate(`(() => { const send = WebSocket.prototype.send; window.sockets = new Set();
    WebSocket.prototype.send = function (data) { sockets.add(this); return send.call(this, data); }; })()`);
  await toBattleNet(p);
  if (isNew) {
    await makeAccount(p, account, password);
  } else {
    const from = await logOn(p, account, password);
    await realmSays(new RegExp(`${account} on the realm`), { from, secs: 60 });
    await sleep(3000);
  }
  if (make) {
    await makeCharacter(p, hero, undefined, make);
  } else {
    const from = realmLog().length;
    await p.click(...SLOTS[hero], 1000);
    await p.click(690, 555, 3000);
    await realmSays(new RegExp(`plays ${hero}`), { from, secs: 60 });
    await sleep(3000);
  }
  return p;
}

let games = 0;
async function play(p) {
  await createGame(p, `s${tag}${++games}`);
  await inGame(p);
}

const open = (p) => p.do(['object 267', 'waitfor ui 25'], { secs: 60 });
const close = async (p) => { await p.key('Escape', 800); await p.do('expect noui 25'); };
// One step at the stash, and time for the server's answer.
async function step(p, ...steps) { for (const s of steps) { await p.do(s); await sleep(/^expect/.test(s) ? 0 : 900); } }
// Its log-on is lost and its game goes on: the only way to have two of an account's characters in play.
const cut = (p) => p.page.evaluate(`[...sockets].filter((s) => s.readyState === 1 && !s.url.endsWith('/net/4000')).map((s) => { s.close(); return s.url; }).length`);
async function gone(p, hero) {
  const from = realmLog().length;
  p.kill();
  await realmSays(new RegExp(`${hero} left`, 'i'), { from, secs: 120 });
  await sleep(500);
}

await run('stash', async () => {
  ask('rules-set', 'stash-pages', '1');

  // The first character: one scroll on its second page, one on the shared page. Killed there.
  let p = await enter('first', first, { account: true, make: {} });
  await play(p);
  await open(p);
  await step(p, 'expect stashpage == 1', 'expect stashshared == 0', 'stashpage shared', 'expect stashshared == 1', 'quick isc inv', 'expect n:isc:stash == 1',
    'stashpage personal', 'stashpage next', 'expect stashpage == 2', 'quick tsc inv', 'expect n:tsc:stash == 1', 'expect n:isc:stash == 0');
  await p.shot('second-page');
  await gone(p, first);
  check('killed on the second page', 1, { 'aa.d2s': '', 'aa.d2x': 'tsc', 'ladder.sss': 'isc' });

  // The second one finds the shared scroll, and takes it.
  p = await enter('second', second, { make: {} });
  await play(p);
  await open(p);
  await step(p, 'expect n:isc:stash == 0', 'stashpage shared', 'expect stashshared == 1', 'expect n:isc:stash == 1');
  await p.shot('shared');
  await step(p, 'quick isc stash', 'expect n:isc:inv == 2', 'expect n:isc:stash == 0');
  await close(p);
  await leaveGame(p, second);
  check('taken by the second', 2, { 'aa.d2x': 'tsc', 'bb.d2s': 'isc isc tsc', 'ladder.sss': '' });

  // It puts both back and loses its log-on, but not its game. The first comes meanwhile: the shared
  // pages are closed to it, and what the second does with them is what is kept.
  await play(p);
  await open(p);
  await step(p, 'stashpage shared', 'quick isc inv', 'quick isc inv', 'expect n:isc:stash == 2');
  if (!await cut(p)) throw new Error('no log-on to cut');
  let q = await enter('first-again', first);
  await play(q);
  await open(q);
  await step(q, 'stashpage next', 'expect n:tsc:stash == 1', 'stashpage shared', 'expect stashshared == 2', 'expect n:isc:stash == 0');
  await q.shot('closed');
  await step(p, 'expect n:isc:stash == 2', 'quick isc stash', 'expect n:isc:inv == 1');
  await gone(p, second);
  check('two at once, the holder gone', 2, { 'aa.d2x': 'tsc', 'bb.d2s': 'isc tsc', 'ladder.sss': 'isc' });
  await gone(q, first);
  check('and the other', 2, { 'aa.d2s': '', 'aa.d2x': 'tsc', 'bb.d2s': 'isc tsc', 'ladder.sss': 'isc' });

  // Killed with the scroll in the shared pages, and the next one comes at once.
  q = await enter('first-third', first);
  await play(q);
  await open(q);
  await step(q, 'stashpage shared', 'expect stashshared == 1', 'quick isc stash', 'expect n:isc:inv == 1');
  await gone(q, first);
  check('one after the other', 2, { 'aa.d2s': 'isc', 'bb.d2s': 'isc tsc', 'ladder.sss': '' });
  p = await enter('second-again', second);
  await play(p);
  await open(p);
  await step(p, 'stashpage shared', 'expect stashshared == 1', 'quick isc inv', 'expect n:isc:stash == 1');
  await close(p);
  await leaveGame(p, second);
  p.kill();
  check('put back', 2, { 'aa.d2s': 'isc', 'bb.d2s': 'tsc', 'ladder.sss': 'isc' });

  // One that is not of the ladder has shared pages of its own.
  p = await enter('third', third, { make: { ladder: false } });
  await play(p);
  await open(p);
  await step(p, 'stashpage shared', 'expect stashshared == 1', 'expect n:isc:stash == 0', 'quick tsc inv', 'expect n:tsc:stash == 1');
  await close(p);
  await leaveGame(p, third);
  check('not of the ladder', 3, { 'cc.d2s': 'isc', 'softcore.sss': 'tsc', 'ladder.sss': 'isc' });

  // The season ends: what was shared on the ladder comes after the others' pages.
  ask('season-end', 'Next');
  await sleep(2000);
  check('the season has ended', 3, {});
  await play(p);
  await open(p);
  await step(p, 'stashpage shared', 'expect n:tsc:stash == 1', 'stashpage next', 'expect n:isc:stash == 1');
  await p.shot('after-the-season');
  await close(p);
  await leaveGame(p, third);
  check('after the season', 3, { 'softcore.sss': 'isc tsc', 'ladder.sss': '' });
});
