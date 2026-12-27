// The tar files of the backups (POSIX ustar): folders and plain files, and nothing else.
import { open } from 'node:fs/promises';

const BLOCK = 512;
export const END = Buffer.alloc(2 * BLOCK);
const MOST = 16 * 1024 * 1024;  // bytes of one file, as the realm takes them

// A file, or a folder when the name ends with a slash. time: seconds.
export function entry(name, content = Buffer.alloc(0), time = 0) {
  const head = Buffer.alloc(BLOCK);
  const folder = name.endsWith('/');
  const octal = (value, at, width) => head.write(value.toString(8).padStart(width - 1, '0'), at, 'latin1');
  let short = name;
  if (Buffer.byteLength(short, 'latin1') > 100) {
    const cut = name.indexOf('/', name.length - 101);
    if (cut < 0 || cut > 155) throw new Error(`${name} is too long for a backup`);
    head.write(name.slice(0, cut), 345, 155, 'latin1');
    short = name.slice(cut + 1);
  }
  head.write(short, 0, 100, 'latin1');
  octal(folder ? 0o700 : 0o600, 100, 8);
  octal(0, 108, 8);
  octal(0, 116, 8);
  octal(content.length, 124, 12);
  octal(Math.floor(time), 136, 12);
  head.fill(' ', 148, 156);
  head.write(folder ? '5' : '0', 156, 'latin1');
  head.write('ustar\x0000', 257, 'latin1');
  head.write(`${head.reduce((a, b) => a + b, 0).toString(8).padStart(6, '0')}\0 `, 148, 'latin1');
  return Buffer.concat([head, content, Buffer.alloc(-content.length & (BLOCK - 1))]);
}

export class BadTar extends Error {}
const bad = () => { throw new BadTar('The file is damaged, cut short, or not one of this server’s backups.'); };

// Every entry of a file, checked: { name, folder, time, data }. Throws BadTar unless the whole
// file is in order, down to its end.
export async function* entries(path) {
  const file = await open(path, 'r');
  try {
    const { size: length } = await file.stat();
    let at = 0;
    const read = async (n) => {
      if (at + n > length) bad();
      const buffer = Buffer.alloc(n);
      for (let got = 0; got < n;) {
        const { bytesRead } = await file.read(buffer, got, n - got, at + got);
        if (!bytesRead) bad();
        got += bytesRead;
      }
      at += n;
      return buffer;
    };
    const zero = (buffer) => buffer.every((c) => !c);
    for (;;) {
      const head = await read(BLOCK);
      if (zero(head)) {
        if (at === length) bad();
        while (at < length) if (!zero(await read(Math.min(1 << 16, length - at)))) bad();
        return;
      }
      const text = (from, width) => { const s = head.toString('latin1', from, from + width); const end = s.indexOf('\0'); return end < 0 ? s : s.slice(0, end); };
      const number = (from, width) => { const s = text(from, width).trim(); return /^[0-7]+$/.test(s) ? parseInt(s, 8) : bad(); };
      let sum = 0;
      for (let i = 0; i < BLOCK; i++) sum += i >= 148 && i < 156 ? 32 : head[i];
      if (number(148, 8) !== sum || text(257, 6).trim() !== 'ustar') bad();
      const type = text(156, 1);
      const prefix = text(345, 155);
      const name = (prefix ? `${prefix}/` : '') + text(0, 100);
      const size = number(124, 12);
      const folder = type === '5';
      if (!['', '0', '5'].includes(type) || size > MOST || (folder && size) || folder !== name.endsWith('/')
        || name.replace(/\/$/, '').split('/').some((part) => part === '' || part === '.' || part === '..')) bad();
      const data = await read(size);
      await read(-size & (BLOCK - 1));
      yield { name, folder, time: number(136, 12), data };
    }
  } finally { await file.close(); }
}
