// Channels on the host's channel (AdminChannels.cpp) and the chat helpers' commands, against a
// d2realm this test starts itself, with players who speak the 1.14d client's messages. No browser;
// the game server's port (4000) must be free.
//
//   D2_REALM_BIN=build-realm/d2realm D2_MPQ=<folder> node channels.mjs
import { readFileSync, rmSync } from 'node:fs';
import { join } from 'node:path';
import { askRealm } from '../../../../web/realm-admin.mjs';
import { Client, data, log, start, stop } from './protocol.mjs';

let failed = 0;
const check = (ok, what) => { console.log(`${ok ? 'ok  ' : 'FAIL'} ${what}`); if (!ok) failed++; };
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const socket = join(data, 'admin.sock');
const ask = (...words) => askRealm(socket, ...words);

const SHOWUSER = 1, JOIN = 2, LEAVE = 3, WHISPER = 4, TALK = 5, CHANNEL = 7, USERFLAGS = 9, SENT = 10, INFO = 18, ERROR = 19, EMOTE = 23;
const FIRST = 1, BACK = 2, ASKED = 0;

// The chat events that have arrived.
async function events(c, ms = 150) {
  await sleep(ms);
  const out = [];
  for (let b; (b = await c.bncs.read(0x0f, 0));) {
    const end = b.indexOf(0, 24);
    out.push({ id: b.readUInt32LE(0), flags: b.readUInt32LE(4), user: b.toString('latin1', 24, end), text: b.toString('latin1', end + 1, b.length - 1) });
  }
  return out;
}
const has = (got, id, text = /(?:)/, user) => got.some((e) => e.id === id && text.test(e.text) && (user === undefined || e.user === user));
const shown = (got) => got.map((e) => `${e.id}:${e.user}:${e.text.slice(0, 40)}`).join(' | ');
const say = async (c, line) => { await sleep(600); c.say(line); return events(c); };
const join_ = async (c, channel, flags = ASKED) => {
  await sleep(600);
  const body = Buffer.alloc(4);
  body.writeUInt32LE(flags);
  c.bncs.send(0x0c, body, Buffer.from(`${channel}\0`, 'latin1'));
  return events(c);
};
const where = (got) => got.filter((e) => e.id === CHANNEL).at(-1)?.text;
const drain = async (...all) => { for (const c of all) await events(c); };

async function logon(name, { make = true, character = true } = {}) {
  const c = await new Client().connect();
  if (make) await c.create(name, `pw-${name}`);
  if (await c.logon(name, `pw-${name}`)) throw new Error(`${name} cannot log on`);
  if (character) {
    if (await c.realm()) throw new Error(`${name}: not on the realm`);
    await c.character(`H${name}`);
    await c.choose(`H${name}`);
  }
  await c.enter();
  return c;
}
const state = () => ask('channels');
const channel = async (name) => (await state()).channels.find((c) => c.name === name);
const users = async (name) => (await channel(name))?.users.map((u) => u.name) ?? [];
const chatter = async (name, to) => { const c = await logon(name); await join_(c, to); await sleep(100); return c; };

const args = ['--admin', '/accounts/admin.sock', '--max-per-ip', '120'];
// Forty players for the full channel, made ten at a time: a realm lets one address make no more in
// an hour, and counts that in memory.
const crowdNames = Array.from({ length: 40 }, (_, i) => `crowd${i}`);
for (let at = 0; at < crowdNames.length; at += 10) {
  await start(args);
  for (const name of crowdNames.slice(at, at + 10)) {
    const c = await new Client().connect();
    await c.create(name, `pw-${name}`);
    c.close();
  }
  await stop();
}
await start(args);
try {
  const anna = await chatter('anna', 'hall');
  const bert = await chatter('bert', 'hall');
  const cleo = await chatter('cleo', 'den');
  await drain(anna, bert, cleo);

  let s = await state();
  check(s.arrival === 'Diablo II' && s.channels.map((c) => c.name).join() === 'Diablo II,den,hall', `the channels: ${JSON.stringify(s.channels.map((c) => c.name))}`);
  const hall = await channel('hall');
  check(hall.users.map((u) => u.account).sort().join() === 'anna,bert' && hall.users[0].character === 'Hanna' && !hall.users[0].helper && !hall.users[0].silenced, 'who is in one, with their character');

  // Moving.
  await drain(anna, bert, cleo);
  check(!(await ask('channel-move', 'bert', 'den')).error, 'a move is taken');
  let got = await events(bert);
  check(where(got) === 'den' && has(got, SHOWUSER, undefined, 'cleo') && has(got, SHOWUSER, undefined, 'bert') && has(got, INFO, /host moved you/), `the moved one is told what a join tells: ${shown(got)}`);
  check(has(await events(anna), LEAVE, undefined, 'bert') && has(await events(cleo), JOIN, undefined, 'bert'), 'and both channels see it');
  check((await users('den')).sort().join() === 'bert,cleo', 'the list follows');
  check((await ask('channel-move', 'nosuch', 'den')).error && (await ask('channel-move', 'bert', '\x01\x02')).error, 'nobody, or no channel, is refused');

  // Throwing out: to the arrival channel, and from there to the Void.
  check(!(await ask('channel-throw', 'bert')).error, 'a throw is taken');
  got = await events(bert);
  check(where(got) === 'Diablo II' && has(got, INFO, /thrown you out/), `they land in the arrival channel: ${shown(got)}`);
  await ask('channel-throw', 'bert');
  got = await events(bert);
  check(where(got) === 'The Void' && has(got, SHOWUSER, undefined, 'bert'), `and from that one in the Void: ${shown(got)}`);
  await drain(anna, cleo);
  got = await say(bert, 'anybody?');
  check(has(got, ERROR, /Nobody hears you/) && !has(await events(anna), TALK) && !has(await events(cleo), TALK), 'where nobody hears them');
  const dora = await chatter('dora', 'The Void');
  got = await events(bert);
  check(!has(got, JOIN) && (await users('The Void')).length === 2, 'two in the Void do not see each other');
  dora.close();
  got = await join_(bert, 'hall');
  check(where(got) === 'hall', 'and they can join another');

  // Silence.
  await drain(anna, bert);
  check((await ask('silence', 'bert', '0.5')).error && (await ask('silence', 'bert', '-1')).error && (await ask('silence', 'bert', '43201')).error
    && (await ask('silence', 'bert', 'x')).error && (await ask('silence', 'nosuch', '5')).error && (await ask('silence', '../anna', '5')).error, 'a bad silence is refused');
  check(!(await ask('silence', 'BERT', '90')).error, 'a silence is taken');
  check(has(await events(bert), INFO, /silenced you for 1 hour and 30 minutes/), 'the silenced one is told');
  const quiet = async (line) => {
    const got = await say(bert, line);
    check(has(got, ERROR, /silenced\. You can talk again in 1 hour/) && !has(await events(anna), TALK) && !has(got, SENT), `silenced: ${line}: ${shown(got)}`);
  };
  await quiet('hello');
  await quiet('/w anna psst');
  await quiet('/msg *anna psst');
  await quiet('/me waves');
  await quiet('/away buy my things');
  await quiet('/dnd buy my things');
  await say(bert, '/f add anna');
  await quiet('/f msg psst');
  check(!(await events(anna)).some((e) => [WHISPER, EMOTE, TALK].includes(e.id)), 'nothing of it arrived');
  await say(anna, 'can you read this');
  check(has(await events(bert), TALK, /can you read this/, 'anna'), 'and they still read');
  check((await state()).silenced[0]?.account === 'bert' && (await channel('hall')).users.find((u) => u.account === 'bert').silenced > 5000, 'the page sees it');
  bert.close();
  const bert2 = await logon('bert', { make: false, character: false });
  await join_(bert2, 'hall');
  await drain(anna);
  got = await say(bert2, 'again');
  check(has(got, ERROR, /silenced/) && !has(await events(anna), TALK), 'a new logon does not end it');

  // Kept across a restart.
  await ask('channel-arrival', 'Town square');
  await ask('channel-close', 'den');
  await stop();
  await start(args);
  s = await state();
  check(s.arrival === 'Town square' && s.silenced[0]?.account === 'bert' && (await channel('den'))?.closed === true, `it survives a restart: ${JSON.stringify(s)}`);
  const a = await logon('anna', { make: false, character: false });
  const b = await logon('bert', { make: false });
  got = await join_(b, 'Diablo II', FIRST);
  check(where(got) === 'Town square', 'the client’s first join goes to the chosen channel');
  await join_(a, 'Diablo II', FIRST);
  await drain(a, b);
  got = await say(b, 'and now?');
  check(has(got, ERROR, /silenced/), 'and the silence holds');
  check(!(await ask('silence', 'bert', '0')).error && has(await events(b), INFO, /may talk again/), 'it can be lifted');
  got = await say(b, 'thanks');
  check(!has(got, ERROR) && has(await events(a), TALK, /thanks/), 'and then they talk');
  b.bncs.send(0x0b, Buffer.alloc(4));
  check((await b.bncs.need(0x0b)).toString('latin1').startsWith('Town square\0Diablo II\0Trade\0'), 'the list of channels names the arrival one first');

  // Closing and opening.
  got = await join_(b, 'den');
  check(!where(got) && has(got, ERROR, /closed/) && (await users('Town square')).includes('bert'), 'a closed channel cannot be joined, and they stay where they were');
  got = await say(b, '/join den');
  check(!where(got) && has(got, ERROR, /closed/), 'nor by typing it');
  got = await join_(b, 'DEN', BACK);
  check(where(got) !== 'DEN' && has(got, INFO, /closed/) && where(got) !== undefined, `the client's way back to it lands elsewhere: ${shown(got)}`);
  check(!(await ask('channel-open', 'den')).error, 'opening it');
  got = await join_(b, 'den');
  check(where(got) === 'den', 'lets them in');
  await drain(a, b);
  check(!(await ask('channel-close', 'Den')).error, 'closing it with people in it');
  got = await events(b);
  check(where(got) === 'Town square' && has(got, INFO, /closed the channel Den/), `moves them to the arrival channel: ${shown(got)}`);
  check((await ask('channel-close', 'town square')).error && (await ask('channel-close', 'the void')).error && (await ask('channel-close', '')).error, 'not the arrival one, nor the Void');
  check((await ask('channel-arrival', 'den')).error && (await ask('channel-arrival', 'The Void')).error, 'a closed channel is no arrival');
  check((await ask('channel-move', 'bert', 'den')).error, 'nobody is moved into a closed one');
  await ask('channel-open', 'den');
  for (let i = 0; i < 50; i++) await ask('channel-close', `shut ${i}`);
  check((await ask('channel-close', 'one too many')).error && !(await ask('channel-close', 'shut 3')).error, 'no more than 50 closed channels');
  for (let i = 0; i < 50; i++) await ask('channel-open', `shut ${i}`);
  await ask('channel-close', `x${'y'.repeat(200)}\n\tarrival\there`);
  s = await state();
  check(s.arrival === 'Town square' && s.channels.every((c) => c.name.length <= 31), 'a hostile name changes nothing else');
  await ask('channel-open', `x${'y'.repeat(30)}`);
  await ask('channel-arrival', 'Diablo II');

  // Helpers.
  await join_(a, 'hall');
  await join_(b, 'hall');
  const c = await chatter('cato', 'hall');
  await drain(a, b, c);
  got = await say(a, '/kick bert');
  check(has(got, ERROR, /no channel operators/), 'without helpers it answers as before');
  check((await ask('chat-helper', 'nosuch', '1')).error && (await ask('chat-helper', 'anna', '2')).error, 'a helper has to be an account');
  check(!(await ask('chat-helper', 'Anna', '1')).error, 'a helper is named');
  check(has(await events(a), INFO, /chat helper now/) && has(await events(b), USERFLAGS, undefined, 'anna'), 'those in the channel see their flag change');
  check((await state()).helpers.join() === 'anna' && (await channel('hall')).users.find((u) => u.account === 'anna').helper, 'the page shows it');
  got = await join_(c, 'hall');
  check(got.find((e) => e.id === SHOWUSER && e.user === 'anna')?.flags === 2 && got.find((e) => e.id === SHOWUSER && e.user === 'bert')?.flags === 0, 'a join shows who is an operator');
  got = await say(c, '/kick bert');
  check(has(got, ERROR, /Only a chat helper/), 'others are refused');
  check(has(await say(a, '/help'), INFO, /Chat helper: \/kick/), '/help tells a helper');
  await drain(a, b, c);

  got = await say(a, '/kick Hbert too loud');
  check(has(got, INFO, /bert was kicked out of the channel by anna\. \(too loud\)/), `the channel is told: ${shown(got)}`);
  got = await events(b);
  check(where(got) === 'Diablo II' && has(got, INFO, /anna kicked you out of the channel\. \(too loud\)/), `the kicked one lands in the arrival channel: ${shown(got)}`);
  check(has(await events(c), LEAVE, undefined, 'bert'), 'and leaves');
  got = await join_(b, 'hall');
  check(where(got) === 'hall', 'a kick keeps nobody out');
  await drain(a, c);

  got = await say(a, `/ban bert ${'z'.repeat(150)}`);
  check(has(got, INFO, /bert was banned/), 'a ban');
  got = await events(b);
  check(where(got) === 'Diablo II' && has(got, INFO, new RegExp(`banned you from the channel\\. \\(z{80}\\)$`)), `with a long reason cut: ${shown(got)}`);
  got = await join_(b, 'hall');
  check(!where(got) && has(got, ERROR, /banned from that channel/), 'and keeps them out');
  got = await join_(b, 'HALL', BACK);
  check(has(got, INFO, /banned/) && where(got) !== 'HALL', 'the client’s way back too');
  got = await join_(b, 'den');
  check(where(got) === 'den', 'but of that channel only');
  check((await channel('hall')).banned.join() === 'bert', 'the page lists it');
  check(has(await say(a, '/ban bert'), ERROR, /banned from this channel already/), 'not twice');
  got = await say(a, '/unban Bert');
  check(has(got, INFO, /bert was unbanned by anna/), '/unban');
  check(where(await join_(b, 'hall')) === 'hall', 'lets them back');
  await say(a, '/ban nobodyhere');
  check((await channel('hall')).banned.join() === 'nobodyhere', 'somebody who is not there can be banned by account');
  check(!(await ask('channel-unban', 'hall', 'nobodyhere')).error && (await ask('channel-unban', 'hall', 'nobodyhere')).error, 'and unbanned on the page');

  await drain(a, b, c);
  check(has(await say(a, '/kick anna'), ERROR, /yourself/), 'not on oneself');
  await ask('chat-helper', 'cato', '1');
  await drain(a, c);
  check(has(await say(a, '/kick cato'), ERROR, /chat helper too/) && has(await say(a, '/ban *cato'), ERROR, /chat helper too/), 'not on another helper');
  check(!(await ask('channel-throw', 'cato')).error, 'the host may');
  await drain(c, a);
  await join_(b, 'den');
  await drain(a);
  check(has(await say(a, '/kick bert'), ERROR, /not in this channel/), 'kick is for who is there');
  await join_(b, 'hall');
  await drain(a);
  for (const bad of ['', '*', '../anna', 'a/b', 'x'.repeat(200), '%00']) {
    got = await say(a, `/ban ${bad}`);
    check(has(got, ERROR, /Name somebody/), `no such name: ${JSON.stringify(bad.slice(0, 20))}: ${shown(got)}`);
  }
  check(!readFileSync(join(data, 'channels.txt'), 'latin1').includes('ban\t'), 'none of it was kept');
  await ask('channel-throw', 'anna');
  await ask('channel-throw', 'anna');
  await drain(a);
  check(has(await say(a, '/kick bert'), ERROR, /Use it in a chat channel/), 'not from the Void');
  await join_(a, 'hall');
  check(!(await ask('chat-helper', 'anna', '0')).error, 'a helper is no longer one');
  await drain(a, b);
  check(has(await say(a, '/kick bert'), ERROR, /Only a chat helper/) && (await state()).helpers.join() === 'cato', 'and has no commands then');

  // A helper of an account that was deleted does not live on in a new one of its name.
  await ask('chat-helper', 'dora', '1');
  await ask('delete', 'dora');
  await ask('chat-helper', 'anna', '1');   // the list is written while she is in the bin
  const entry = (await ask('bin')).entries.find((e) => e.account === 'dora');
  check(!(await state()).helpers.includes('dora') && !(await ask('bin-restore', entry.id)).error && (await state()).helpers.includes('dora'),
    'a helper who was deleted and brought back is one again');
  await ask('chat-helper', 'anna', '0');
  await ask('delete', 'dora');
  rmSync(join(data, 'bin'), { recursive: true, force: true });
  const d = await logon('dora', { character: false });
  await join_(d, 'hall');
  check(has(await say(d, '/kick bert'), ERROR, /Only a chat helper/), 'a new account of the same name is no helper');

  // A full channel: the next to arrive goes on to the one of the next number.
  const crowd = [];
  await ask('channel-arrival', 'lobby');
  for (const name of crowdNames) {
    const m = await logon(name, { make: false, character: false });
    await join_(m, 'Diablo II', FIRST);
    crowd.push(m);
  }
  check((await users('lobby')).length === 40, 'forty in the arrival channel');
  got = await join_(d, 'Diablo II', FIRST);
  check(where(got) === 'lobby-2' && has(got, INFO, /full/), `the next lands beside it: ${shown(got)}`);
  got = await join_(d, 'lobby');
  check(!where(got) && has(got, ERROR, /full/), 'asking for the full one is refused as before');
  check((await ask('channel-move', 'dora', 'lobby')).error, 'and so is a move into it');
  for (const m of crowd) m.close();
  d.close();
  check(!log.includes('pw-'), 'no password in the log');
} catch (error) {
  console.error(error);
  console.error(log.slice(-2000));
  failed++;
}
await stop();
rmSync(data, { recursive: true, force: true });
console.log(failed ? `FAIL ${failed}` : 'PASS');
process.exit(failed ? 1 : 0);
