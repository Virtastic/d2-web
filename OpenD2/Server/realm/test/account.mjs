// An account's life: the name rules (asked of the realm with frames of the
// test's own, since the client's edit box allows less than a hostile client can send), whisper
// and channel change between two browsers, deleting a character, and changing the password.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node account.mjs
import { execFileSync } from 'node:child_process';
import { Player, STACK, URL_, realmLog, realmSays, run, say, sleep } from './player.mjs';
import { logOn, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const one = { account: `own${tag}`, hero: `Own${tag}`, password: `pw-${tag}-one` };
const two = { account: `fri${tag}`, hero: `Fri${tag}`, password: `pw-${tag}-two` };
const newPassword = `pw-${tag}-changed`;

// SID_AUTH_ACCOUNTCREATE for each name, on one connection: the realm's status for each.
async function statuses(names) {
  const ws = new WebSocket(`${URL_.replace(/^http/, 'ws')}net/6112`);
  ws.binaryType = 'arraybuffer';
  const got = [];
  let buffer = Buffer.alloc(0);
  ws.onmessage = ({ data }) => {
    buffer = Buffer.concat([buffer, Buffer.from(data)]);
    while (buffer.length >= 4 && buffer.length >= buffer.readUInt16LE(2)) {
      got.push({ id: buffer[1], body: buffer.subarray(4, buffer.readUInt16LE(2)) });
      buffer = buffer.subarray(buffer.readUInt16LE(2));
    }
  };
  await new Promise((ok, bad) => { ws.onopen = ok; ws.onerror = () => bad(new Error('no bridge')); });
  const words = (...n) => { const b = Buffer.alloc(4 * n.length); n.forEach((v, i) => b.writeUInt32LE(v, 4 * i)); return b; };
  const send = (id, body) => { const head = Buffer.from([0xff, id, 0, 0]); head.writeUInt16LE(body.length + 4, 2); ws.send(Buffer.concat([head, body])); };
  const reply = async (id) => {
    for (let i = 0; i < 100; i++) {
      const at = got.findIndex((f) => f.id === id);
      if (at >= 0) return got.splice(at, 1)[0].body;
      await sleep(50);
    }
    throw new Error(`no answer ${id.toString(16)}`);
  };
  ws.send(Buffer.from([1]));
  send(0x50, words(0, 0x49583836, 0x44325850, 0x0e));
  await reply(0x50);
  send(0x51, words(1, 0, 0, 1, 0));
  await reply(0x51);
  const out = [];
  for (const name of names) {
    send(0x52, Buffer.concat([Buffer.alloc(64, 7), Buffer.from(`${name}\0`, 'latin1')]));
    out.push((await reply(0x52)).readUInt32LE(0));
  }
  ws.close();
  return out;
}

const saves = (account) => execFileSync('docker', ['exec', `${STACK}-realm-1`, 'ls', `/accounts/chars/${account}`], { encoding: 'utf8' }).trim();

async function changePassword(p, account, old, next) {
  await p.click(400, 511, 3000);  // account settings
  await p.click(400, 318, 3000);  // change password
  for (const [y, text] of [[335, account], [389, old], [443, next], [497, next]]) {
    await p.click(403, y, 500);
    await p.type(text);
  }
  await p.click(690, 555, 5000);
}

// The password: a wrong old one changes nothing, the right one does, and the client goes on
// with the new one by itself.
async function password() {
  const d = new Player('password');
  await d.start();
  await toBattleNet(d);
  await changePassword(d, one.account, 'not-it-at-all', newPassword);
  await realmSays(new RegExp(`${one.account}: password not changed, wrong password`), { secs: 20 });
  await d.shot('change-refused');
  await d.close();
  const e = new Player('password2');
  await e.start();
  await toBattleNet(e);
  const from = realmLog().length;
  await changePassword(e, one.account, one.password, newPassword);
  await realmSays(new RegExp(`${one.account}: password changed`), { from, secs: 20 });
  await realmSays(new RegExp(`${one.account} on the realm`), { from, secs: 30 });
  await e.shot('changed');
  await e.close();
  say('the password is changed, and the client logged on with it');
  const f = new Player('after');
  await f.start();
  await toBattleNet(f);
  const old = await logOn(f, one.account, one.password);
  await realmSays(new RegExp(`${one.account}: wrong password`), { from: old, secs: 20 });
  await f.shot('old-refused');
  await f.close();
  const g = new Player('after2');
  await g.start();
  await toBattleNet(g);
  const fresh = await logOn(g, one.account.toUpperCase(), newPassword);
  await realmSays(new RegExp(`${one.account} on the realm`, 'i'), { from: fresh, secs: 30 });
  say('the old password is refused, the new one lets in, the name in capitals');
}

// Ten accounts an hour from an address: the next is refused, and limit.png has the client say why.
async function limit() {
  const got = await statuses([...'abcdefghijk'].map((c) => `lim${tag}${c}`));
  if (got.at(-1) !== 0x20) throw new Error(`the limit on accounts answers ${got.join()}`);
  const p = new Player('limit');
  await p.start();
  await toBattleNet(p);
  await p.click(400, 554, 4000);
  await p.click(592, 496, 2000);
  for (const [y, text] of [[335, `lim${tag}z`], [388, one.password], [442, one.password]]) {
    await p.click(403, y);
    await p.type(text);
  }
  await p.click(690, 555, 3000);
  await p.click(590, 496, 6000);
  await p.shot('limit');
  await p.close();
  say(`new accounts at the limit: ${got.join()}`);
}

await run('account', async () => {
  if (process.env.D2_ONLY === 'limit') return limit();
  // D2_ONLY=password: that part alone.
  if (process.env.D2_ONLY === 'password') {
    const p = new Player('maker');
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, one.account, one.password);
    await p.close();
    return password();
  }
  // Name rules. 0 made, 4 taken, 7 blank, 8 bad.
  const cases = [['', 7], ['a', 8], ['abcdefghijklmnop', 8], ['1234', 8], ['ab cd', 8], ['ab/..', 8], ['..', 8], ['caf\xe9', 8],
    [`Nm${tag}`, 0], [`nM${tag.toUpperCase()}`, 4], ['abcdefghi-_1234', null]];
  const got = await statuses(cases.map(([name]) => name));
  say(`name rules: ${cases.map(([name], i) => `${JSON.stringify(name)}=${got[i]}`).join(' ')}`);
  const wrong = cases.filter(([, want], i) => want !== null && got[i] !== want);
  if (wrong.length) throw new Error(`wrong status for ${wrong.map(([n]) => JSON.stringify(n)).join(', ')}`);

  const a = new Player('owner');
  const b = new Player('friend');
  for (const [p, u] of [[a, one], [b, two]]) {
    await p.start();
    await toBattleNet(p);
    await makeAccount(p, u.account, u.password);
    await makeCharacter(p, u.hero);
    await p.click(85, 470, 5000);  // enter chat
  }
  await a.type(`/w ${two.account.toUpperCase()} over here`);
  await a.key('Return', 2000);
  await a.shot('whisper-sent');
  await b.shot('whisper-got');
  await b.type('/join secret');
  await b.key('Return', 3000);
  await realmSays(new RegExp(`${two.account} joined secret`), { secs: 15 });
  await a.type(`/w ${two.account} still there`);
  await a.key('Return', 2000);
  await a.shot('after-channel');
  await b.shot('in-secret');
  await a.close();
  await b.close();

  // Delete the character, from the character screen.
  const c = new Player('delete');
  await c.start();
  await toBattleNet(c);
  await logOn(c, one.account, one.password);
  await sleep(6000);
  if (!saves(one.account).includes('.d2s')) throw new Error('no save to delete');
  await c.click(170, 120, 1000);
  await c.click(516, 498, 3000);
  await c.click(468, 322, 5000);  // yes
  await c.shot('deleted');
  if (saves(one.account)) throw new Error(`still there after delete: ${saves(one.account)}`);
  say('the character is deleted');
  await c.close();

  await password();
  await limit();
});
