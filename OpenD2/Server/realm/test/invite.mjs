// A server closed to the uninvited (selfhost/d2-host with D2_ACCESS=invited):
// one browser without an invitation gets the plain page and nothing else; one with a link plays
// to the camp on the realm, is uninvited there, and is out within seconds with its character saved.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... [and d2-host's D2_NAME, D2_PORT, D2_NET] node invite.mjs
//
// D2_HOST names another d2-host: an installed package's.
import { execFileSync } from 'node:child_process';
import { writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { OUT, Player, URL_, realmLog, realmSays, run, say, sleep, webLog } from './player.mjs';
import { chooseCharacter, createGame, inGame, logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const host = process.env.D2_HOST || join(dirname(fileURLToPath(import.meta.url)), '../../../../selfhost/d2-host');
const d2host = (...args) => execFileSync(host, args, { encoding: 'utf8', timeout: 60000, stdio: ['ignore', 'pipe', 'pipe'] });
const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const friend = `friend-${tag}`;
const password = `pw-${tag}-${Math.floor(Math.random() * 1e9)}`;
const invite = () => /(http\S+\/invite#[\w-]+)/.exec(d2host('invite', friend))[1];

async function picture(p, name) {
  const { data } = await p.page.send('Page.captureScreenshot', { format: 'png' });
  writeFileSync(join(OUT, `${name}.png`), Buffer.from(data, 'base64'));
}

// A browser with no game in it: Player's start waits for one, so this one is driven by hand.
class Stranger extends Player {
  async open(url) {
    const { page } = this;
    await page.send('Page.navigate', { url });
    await sleep(2000);
    return page.evaluate('({ text: document.body.innerText, game: Boolean(window.d2), address: location.href })');
  }
}

await run('invite', async () => {
  // The invited player first: its browser warms the GPU up.
  const link = invite();
  const p = new Player('invited', { link });
  await p.start();
  const address = await p.page.evaluate('location.href');
  // The link names the host as the server was told, not as this run does: only its secret matters.
  if (new URL(address).pathname !== '/' || address.includes('#') || address.includes('?')) throw new Error(`the address was not cleared: it is ${address.replace(/#.*/, '#...')}`);
  const cookie = (await p.page.send('Network.getCookies', { urls: [URL_] })).cookies.find((c) => c.name.startsWith('d2invite-'));
  say(`cookie: httpOnly ${cookie?.httpOnly}, sameSite ${cookie?.sameSite}, secure ${cookie?.secure}, days ${Math.round((cookie?.expires - Date.now() / 1000) / 86400)}`);
  if (!cookie?.httpOnly || cookie.sameSite !== 'Strict') throw new Error('not the cookie asked for');

  const stranger = new Stranger('stranger');
  // Chromium only: to a plain page, with nothing to wait for.
  await stranger.launch();
  const seen = await stranger.open(URL_);
  await picture(stranger, 'refused');
  if (seen.game || !/An invitation is needed/.test(seen.text)) throw new Error('the stranger did not get the plain page');
  const got = await stranger.page.evaluate(`Promise.all(['', 'invite.css', 'favicon.ico', 'healthz', 'net/6112', 'mpq/x/d2data.mpq']
    .map((path) => fetch(path || 'index.html', { headers: { Range: 'bytes=0-3' } }).then((r) => path + ' ' + r.status)))`);
  say(`stranger: ${got.join(', ')}`);
  const upgraded = await stranger.page.evaluate(`new Promise((ok) => { const w = new WebSocket(location.origin.replace('http', 'ws') + '/net/6112');
    w.onopen = () => ok('open'); w.onerror = () => ok('refused'); })`);
  if (upgraded !== 'refused') throw new Error('the stranger opened a game connection');
  await stranger.page.evaluate("document.getElementById('code').value = 'not-a-code'; document.querySelector('button').click()");
  await sleep(1000);
  await picture(stranger, 'wrong-code');
  if (!/does not work/.test(await stranger.page.evaluate('document.body.innerText'))) throw new Error('no answer to a wrong code');
  stranger.kill();

  await toBattleNet(p);
  const account = `in${tag}`;
  const hero = `In${tag}`;
  await makeAccount(p, account, password);
  await makeCharacter(p, hero);
  await createGame(p, `g${tag}`);
  await inGame(p);
  await sleep(5000);
  await p.shot('camp');
  const before = await p.errors();
  if (before.length) throw new Error(`errors before the end of the invitation: ${before.slice(0, 4).join(' | ')}`);

  const realmFrom = realmLog().length;
  const webFrom = webLog().length;
  const at = Date.now();
  const told = d2host('uninvite', friend);
  const returned = (Date.now() - at) / 1000;
  say(`${told.trim()} (the command took ${returned.toFixed(1)} s)`);
  await realmSays(new RegExp(`${hero} left`), { from: realmFrom, secs: 30 });
  say(`the realm let ${hero} go ${((Date.now() - at) / 1000).toFixed(1)} s after the command was given`);
  await sleep(4000);
  await p.shot('uninvited-in-game');  // the game's own picture: a screenshot of WebGPU is blank
  say(`web: ${webLog().slice(webFrom).split('\n').filter(Boolean).slice(0, 6).join(' | ')}`);
  say(`realm: ${realmLog().slice(realmFrom).split('\n').filter(Boolean).slice(0, 10).join(' | ')}`);
  const range = await p.page.evaluate("fetch(document.querySelector('meta[name=d2-config]').content.match(/\"data\":\"([^\"]+)/)[1] + '/d2data.mpq', { cache: 'reload', headers: { Range: 'bytes=0-3' } }).then((r) => r.status)")
    .catch((e) => String(e));
  say(`an archive range from the page that was open: ${range}`);
  await p.page.send('Page.reload', { ignoreCache: false });
  await sleep(2000);
  await picture(p, 'uninvited-reload');
  if (!/An invitation is needed/.test(await p.page.evaluate('document.body.innerText'))) throw new Error('a reload was let in');
  p.kill();

  // Invited again, the same account has its character.
  const back = new Player('again', { link: invite() });
  await back.start();
  await toBattleNet(back);
  const from = await logOn(back, account, password);
  await realmSays(new RegExp(`${account} on the realm`, 'i'), { from, secs: 90 });
  await sleep(5000);
  await back.shot('characters');
  await chooseCharacter(back, hero);
  await createGame(back, `h${tag}`);
  await inGame(back);
  await back.shot('camp-again');
  say(`${hero} is back in the camp`);
  d2host('uninvite', friend);
  await back.close();
});
