// The client's own account screens, in a browser: register an address when
// the account is made, change it from the login screen, ask for a new password, and get back in
// with a reset code from "d2-host reset-password" given on "Change Password".
//
//   D2_NAME=<stack's D2_NAME> D2_REALM_URL=... D2_STACK=... D2_OUT=... node email.mjs
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import { Player, STACK, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const account = `eml${tag}`, password = `pw-${tag}-one`, next = `pw-${tag}-two`;
const kept = () => execFileSync('docker', ['exec', `${STACK}-realm-1`, 'sh', '-c', `cat /accounts/accounts/${account}.email 2>/dev/null || true`], { encoding: 'utf8' });
const host = fileURLToPath(new URL('../../../../selfhost/d2-host', import.meta.url));

// Types into the boxes at these heights.
async function fill(p, boxes) {
  for (const [y, text] of boxes) {
    await p.click(398, y, 500);
    await p.type(text);
  }
}

async function onSettings(name, button) {
  const p = new Player(name);
  await p.start();
  await toBattleNet(p);
  await p.click(400, 511, 3000);  // account settings
  await p.click(400, button, 3000);
  return p;
}

await run('email', async () => {
  const a = new Player('register');
  await a.start();
  await toBattleNet(a);
  await a.click(400, 554, 4000);
  await a.click(592, 496, 2000);
  await fill(a, [[335, account], [388, password], [442, password]]);
  await a.click(690, 555, 3000);
  await a.click(590, 496, 6000);
  await realmSays(new RegExp(`${account} logged on`));
  await sleep(4000);
  await fill(a, [[335, 'first@example.com'], [389, 'first@example.com']]);
  await a.shot('register');
  await a.click(401, 510, 3000);  // register
  await realmSays(new RegExp(`${account}: e-mail registered`));
  if (kept() !== 'first@example.com') throw new Error(`kept: ${kept()}`);
  await realmSays(new RegExp(`${account} on the realm`), { secs: 60 });
  await a.close();
  say('an address is registered at the client\'s own screen');

  const b = await onSettings('change', 488);
  await fill(b, [[389, account], [439, 'first@example.com'], [489, 'new@example.com'], [539, 'new@example.com']]);
  await b.click(690, 555, 4000);
  await realmSays(new RegExp(`${account}: e-mail changed`));
  if (kept() !== 'new@example.com') throw new Error(`kept: ${kept()}`);
  await b.shot('changed');
  await b.close();
  say('"Change Email" changes it');

  const c = await onSettings('getnew', 403);
  await fill(c, [[415, account], [465, 'new@example.com']]);
  await c.click(690, 555, 4000);
  await realmSays(/asked for a new password by mail/);
  await c.shot('answer');
  await c.close();

  const printed = execFileSync(host, ['reset-password', account], { encoding: 'utf8' });
  const code = /: ([A-Z2-9]{10})/.exec(printed)?.[1];
  if (!code) throw new Error('d2-host printed no code');
  const d = await onSettings('code', 318);  // change password
  const from = realmLog().length;
  await fill(d, [[335, account], [389, code], [443, next], [497, next]]);
  await d.click(690, 555, 5000);
  await realmSays(new RegExp(`${account}: password changed`), { from, secs: 20 });
  await realmSays(new RegExp(`${account} on the realm`), { from, secs: 30 });
  await d.shot('back-in');
  if (realmLog().includes(code) || realmLog().includes('example.com')) throw new Error('a code or an address is in the log');
  say('the host\'s code, given as the old password, sets a new one and logs on; neither it nor an address is in the log');
  await d.close();
});
