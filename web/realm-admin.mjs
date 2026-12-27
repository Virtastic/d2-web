// The admin page's end of the realm's own channel (OpenD2/Server/realm/Admin.cpp): a Unix socket in
// a folder that only the web server and the realm share. One question for each connection.
import { connect } from 'node:net';

// The realm's texts are one byte a letter, as the 1.14d client's are. Another letter is not sent:
// cut to its low byte it would name somebody else.
export const oneByte = (text) => !/[^\0-\xff]/.test(text);
export class NoSuchLetter extends Error {}
function word(value) {
  if (!oneByte(String(value))) throw new NoSuchLetter('Battle.net does not know some of those letters.');
  return [...Buffer.from(String(value), 'latin1')]
    .map((c) => (/[\w.-]/.test(String.fromCharCode(c)) ? String.fromCharCode(c) : `%${c.toString(16).toUpperCase().padStart(2, '0')}`)).join('');
}

function open(path, words, patience = 10000) {
  const line = `${words.map(word).join(' ')}\n`;
  const socket = connect(path);
  socket.setTimeout(patience,() => socket.destroy(new Error('the realm does not answer')));
  socket.write(line);
  return socket;
}

// The realm's answer; { error } is its own refusal. Throws when there is no realm to ask.
export const askRealm = (path, ...words) => askWithin(10000, path, ...words);

// The same with another patience, in ms: the keeper (selfhost/keeper) is asked this way too.
export async function askWithin(patience, path, ...words) {
  const parts = [];
  for await (const part of open(path, words, patience)) parts.push(part);
  return JSON.parse(Buffer.concat(parts).toString('latin1'));
}

// Puts a backup of the data folder back. words: 'restore', or 'restore-account' and the account.
// size bytes of tar come from parts. ready() runs once whom it touches are out, before anything
// changes; what it throws gives the restore up. Answers the realm's last word, as askRealm does.
export async function restore(path, words, size, parts, ready) {
  const socket = open(path, [...words, size], 120000);
  let got = '';
  let over = false;
  let failed = null;
  let wake = () => {};
  socket.on('data', (part) => { got += part.toString('latin1'); wake(); });
  socket.on('error', (error) => { failed = error; });
  socket.on('close', () => { over = true; wake(); });
  const until = async (done) => { while (!over && !done()) await new Promise((go) => { wake = go; }); };
  try {
    for await (const part of parts) {
      if (socket.destroyed) break;
      if (!socket.write(part)) await new Promise((go) => { socket.once('drain', go); socket.once('close', go); });
    }
    await until(() => got.includes('\n'));
    if (got.startsWith('{"ready":true}\n')) {
      got = got.slice(got.indexOf('\n') + 1);
      socket.setTimeout(0);
      await ready();
      socket.setTimeout(120000);
      socket.write('go\n');
    }
    await until(() => false);
    if (!got) throw failed ?? new Error('the realm closed without an answer');
    return JSON.parse(got);
  } finally { socket.destroy(); }
}

// The realm's data folder as a tar file, written to `to` as it comes: started() once the first of
// it is here. Throws when it is not whole: the archive's end is 1024 zeros.
export async function backup(path, to, started) {
  let tail = Buffer.alloc(0);
  let any = false;
  for await (const part of open(path, ['backup'], 60000)) {  // no slower than the realm's own patience
    if (!any) started();
    any = true;
    tail = Buffer.concat([tail, part]).subarray(-1024);
    if (!to.write(part)) {
      await new Promise((go) => { to.once('drain', go); to.once('close', go); });
    }
    if (to.destroyed) return;
  }
  if (tail.length < 1024 || tail.some((c) => c)) throw new Error('the backup was cut short');
}
