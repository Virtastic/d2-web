// Just enough of the MPQ format to check a host's archives before serving them: is it an archive,
// is it whole, does it hold a named file, and what do that file's first bytes say.
import { closeSync, fstatSync, openSync, readSync } from 'node:fs';
import { inflateSync } from 'node:zlib';

const CRYPT = new Uint32Array(0x500);
for (let i = 0, seed = 0x00100001; i < 0x100; i++) {
  for (let j = 0, at = i; j < 5; j++, at += 0x100) {
    seed = (seed * 125 + 3) % 0x2aaaab;
    const high = (seed & 0xffff) << 16;
    seed = (seed * 125 + 3) % 0x2aaaab;
    CRYPT[at] = (high | (seed & 0xffff)) >>> 0;
  }
}

const HASH_OFFSET = 0; const HASH_A = 1; const HASH_B = 2; const HASH_KEY = 3;

function hash(name, type) {
  let a = 0x7fed7fed; let b = 0xeeeeeeee;
  for (const c of name.toUpperCase().replaceAll('/', '\\')) {
    const v = c.charCodeAt(0) & 0xff;
    a = (CRYPT[type * 0x100 + v] ^ (a + b)) >>> 0;
    b = (v + a + b + (b << 5) + 3) >>> 0;
  }
  return a;
}

function decrypt(data, key) {
  let seed = 0xeeeeeeee;
  for (let at = 0; at + 4 <= data.length; at += 4) {
    seed = (seed + CRYPT[0x400 + (key & 0xff)]) >>> 0;
    const v = (data.readUInt32LE(at) ^ (key + seed)) >>> 0;
    data.writeUInt32LE(v, at);
    key = ((((~key << 21) >>> 0) + 0x11111111) | (key >>> 11)) >>> 0;
    seed = (v + seed + (seed << 5) + 3) >>> 0;
  }
  return data;
}

// PKWARE "implode", stopped once `want` bytes are out (after Mark Adler's blast.c).
export function explode(data, want) {
  let at = 0; let bits = 0; let count = 0;
  const take = (n) => {
    while (count < n) {
      if (at >= data.length) throw new Error('compressed data ends early');
      bits |= data[at++] << count;
      count += 8;
    }
    const v = bits & ((1 << n) - 1);
    bits >>>= n;
    count -= n;
    return v;
  };
  const table = (compact) => {
    const lengths = compact.flatMap((v) => Array((v >> 4) + 1).fill(v & 15));
    const counts = Array(14).fill(0);
    for (const n of lengths) counts[n]++;
    const symbols = [];
    for (let len = 1; len < 14; len++) lengths.forEach((n, s) => { if (n === len) symbols.push(s); });
    return { counts, symbols };
  };
  const decode = ({ counts, symbols }) => {
    for (let len = 1, code = 0, first = 0, index = 0; len < 14; len++) {
      code |= take(1) ^ 1;
      if (code < first + counts[len]) return symbols[index + code - first];
      index += counts[len];
      first = (first + counts[len]) << 1;
      code <<= 1;
    }
    throw new Error('bad compressed data');
  };
  const literals = table([11, 124, 8, 7, 28, 7, 188, 13, 76, 4, 10, 8, 12, 10, 12, 10, 8, 23, 8, 9, 7, 6, 7, 8, 7, 6, 55, 8, 23,
    24, 12, 11, 7, 9, 11, 12, 6, 7, 22, 5, 7, 24, 6, 11, 9, 6, 7, 22, 7, 11, 38, 7, 9, 8, 25, 11, 8, 11, 9, 12, 8, 12, 5, 38,
    5, 38, 5, 11, 7, 5, 6, 21, 6, 10, 53, 8, 7, 24, 10, 27, 44, 253, 253, 253, 252, 252, 252, 13, 12, 45, 12, 45, 12, 61, 12,
    45, 44, 173]);
  const lengths = table([2, 35, 36, 53, 38, 23]);
  const distances = table([2, 20, 53, 230, 247, 151, 248]);
  const base = [3, 2, 4, 5, 6, 7, 8, 9, 10, 12, 16, 24, 40, 72, 136, 264];
  const extra = [0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8];
  const coded = take(8); const window = take(8);
  if (coded > 1 || window < 4 || window > 6) throw new Error('bad compressed data');
  const out = [];
  while (out.length < want) {
    if (take(1)) {
      const s = decode(lengths);
      const n = base[s] + take(extra[s]);
      if (n === 519) break;
      const low = n === 2 ? 2 : window;
      const distance = (decode(distances) << low) + take(low) + 1;
      if (distance > out.length) throw new Error('bad compressed data');
      for (let i = 0; i < n; i++) out.push(out[out.length - distance]);
    } else {
      out.push(coded ? decode(literals) : take(8));
    }
  }
  return Buffer.from(out);
}

// Opens an archive and reads its tables. Throws, in plain words, when the file is not a whole one.
export function openArchive(path) {
  const fd = openSync(path, 'r');
  try {
    const size = fstatSync(fd).size;
    const read = (position, length) => {
      if (position < 0 || position + length > size) throw new Error('is cut short (copy it again)');
      const out = Buffer.alloc(length);
      for (let done = 0; done < length;) {
        const n = readSync(fd, out, done, length - done, position + done);
        if (!n) throw new Error('is cut short (copy it again)');
        done += n;
      }
      return out;
    };
    let start = 0; let head = null;
    for (; start + 32 <= size && start <= 0x100000; start += 512) {
      const h = read(start, 32);
      if (h.readUInt32LE(0) === 0x1a51504d) { head = h; break; }
    }
    if (!head) throw new Error('is not an MPQ archive');
    const sectorSize = 512 << head.readUInt16LE(14);
    const [hashAt, blockAt, hashCount, blockCount] = [16, 20, 24, 28].map((i) => head.readUInt32LE(i));
    if (hashCount > 1 << 20 || blockCount > 1 << 20) throw new Error('is damaged');
    const hashes = decrypt(read(start + hashAt, hashCount * 16), hash('(hash table)', HASH_KEY));
    const blocks = decrypt(read(start + blockAt, blockCount * 16), hash('(block table)', HASH_KEY));

    const find = (name) => {
      const a = hash(name, HASH_A); const b = hash(name, HASH_B);
      for (let i = 0, at = hash(name, HASH_OFFSET) % hashCount; i < hashCount; i++, at = (at + 1) % hashCount) {
        const block = hashes.readUInt32LE(at * 16 + 12);
        if (block === 0xffffffff) return null;
        if (block < blockCount && hashes.readUInt32LE(at * 16) === a && hashes.readUInt32LE(at * 16 + 4) === b) {
          const [offset, packed, length, flags] = [0, 4, 8, 12].map((j) => blocks.readUInt32LE(block * 16 + j));
          if (flags >= 0x80000000) return { offset, packed, length, flags };
        }
      }
      return null;
    };

    // The first `want` bytes of a file, from its first sector.
    const head_ = (name, want) => {
      const file = find(name);
      if (!file) return null;
      const { offset, packed, length, flags } = file;
      const single = (flags & 0x01000000) !== 0;
      const compressed = (flags & 0x300) !== 0;
      let key = hash(name.split(/[\\/]/).pop(), HASH_KEY);
      if (flags & 0x20000) key = ((key + offset) ^ length) >>> 0;
      let from = 0; let bytes = Math.min(packed, single ? packed : sectorSize);
      if (compressed && !single) {
        const table = read(start + offset, (Math.ceil(length / sectorSize) + 1) * 4);
        if (flags & 0x10000) decrypt(table, (key - 1) >>> 0);
        from = table.readUInt32LE(0);
        bytes = table.readUInt32LE(4) - from;
      }
      const data = read(start + offset + from, bytes);
      if (flags & 0x10000) decrypt(data, key);
      const whole = single ? length : Math.min(length, sectorSize);
      if (!compressed || data.length >= whole) return data.subarray(0, want);
      if (flags & 0x100) return explode(data, Math.min(want, whole)).subarray(0, want);
      if (data[0] === 0x08) return explode(data.subarray(1), Math.min(want, whole)).subarray(0, want);
      if (data[0] === 0x02) return inflateSync(data.subarray(1)).subarray(0, want);
      throw new Error(`holds ${name} in a compression this check does not read`);
    };

    // Every file, by the two hashes of its name: where it lies and how long it is there (warm.mjs).
    const layout = () => {
      const files = new Map();
      for (let i = 0; i < hashCount; i++) {
        const block = hashes.readUInt32LE(i * 16 + 12);
        if (block >= blockCount || blocks.readUInt32LE(block * 16 + 12) < 0x80000000) continue;
        files.set(`${hashes.readUInt32LE(i * 16)}:${hashes.readUInt32LE(i * 16 + 4)}`,
          [start + blocks.readUInt32LE(block * 16), blocks.readUInt32LE(block * 16 + 4)]);
      }
      return files;
    };

    return { size, has: (name) => find(name) !== null, head: head_, layout, close: () => closeSync(fd) };
  } catch (error) {
    closeSync(fd);
    throw error;
  }
}
