// For tests: stash files as the game writes them (D2Game/Player/StashFile.h).
import { crc32 } from 'node:zlib';

const u32 = (n) => { const b = Buffer.alloc(4); b.writeUInt32LE(n >>> 0); return b; };

// A file of the given kind (by its name) whose first page is called `label`, which tells versions
// apart; `pages` of `size` bytes of items each make it large.
export function stash(name, label = '', pages = 1, size = 4) {
  const list = Buffer.alloc(size);
  list.write('JM');
  const page = (i) => Buffer.concat([Buffer.from('ST'), u32(0), Buffer.from(`${i ? '' : label}\0`), list]);
  const head = /\.d2x$/i.test(name) ? Buffer.concat([Buffer.from('CSTM01'), u32(0)]) : Buffer.from('SSS\x0001', 'latin1');
  const body = Buffer.concat([head, u32(pages), ...Array.from({ length: pages }, (_, i) => page(i)),
    ...Array.from({ length: pages }, () => u32(size)), u32(pages)]);
  return Buffer.concat([body, u32(crc32(body)), Buffer.from('OD2P')]);
}
