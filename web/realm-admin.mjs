// The admin page's end of the realm's own channel (OpenD2/Server/realm/Admin.cpp): a Unix socket in
// a folder that only the web server and the realm share. One question for each connection.
import { connect } from 'node:net';

// The realm's texts are one byte a letter, as the 1.14d client's are.
const word = (value) => [...Buffer.from(String(value), 'latin1')]
  .map((c) => (/[\w.-]/.test(String.fromCharCode(c)) ? String.fromCharCode(c) : `%${c.toString(16).toUpperCase().padStart(2, '0')}`)).join('');
export const oneByte = (text) => !/[^\0-\xff]/.test(text);

function open(path, words, patience = 10000) {
  const socket = connect(path);
  socket.setTimeout(patience,() => socket.destroy(new Error('the realm does not answer')));
  socket.write(`${words.map(word).join(' ')}\n`);
  return socket;
}

// The realm's answer; { error } is its own refusal. Throws when there is no realm to ask.
export async function askRealm(path, ...words) {
  const parts = [];
  for await (const part of open(path, words)) parts.push(part);
  return JSON.parse(Buffer.concat(parts).toString('latin1'));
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
