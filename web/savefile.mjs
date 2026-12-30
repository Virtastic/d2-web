// What the files of a player say of themselves: a character (.d2s) and the stash pages beside it (.d2x,
// .sss, D2Game/Player/StashFile.h). For the page and for the server.
const SIGNATURE = 0xaa55aa55;
const HEADER = 0x14f;
const VERSION = 0x5c;  // the first with this header (D2Launch/Launcher.cpp)

// What is kept of a player: of a character the save, its own keys and its own stash pages, and the two
// stashes all characters share. The automap's files stay in the browser.
export const SAVED = /^(?:[a-z][a-z_-]{0,14}\.(?:d2s|key|d2x)|_LOD_(?:HC_)?SharedStashSave\.sss)$/i;
export const STASH = /\.(d2x|sss)$/i;
export const MOST = 16 * 1024;  // bytes of one file: the game's own saves have 8 KB at the most
export const MOST_STASH = 2 * 1024 * 1024;
export const mostOf = (name) => (STASH.test(name) ? MOST_STASH : MOST);

const view = (bytes) => new DataView(bytes.buffer, bytes.byteOffset, bytes.length);

// The name the file carries, or null when it is no character file.
export function characterName(bytes) {
  if (bytes.length < 64 || view(bytes).getUint32(0, true) !== SIGNATURE) return null;
  const name = new TextDecoder().decode(bytes.subarray(20, 36)).split('\0')[0];
  return /^[a-z][a-z_-]{0,14}$/i.test(name) ? name : null;
}

// Whether the file is all there: its length and its checksum are the ones it carries (Fog/Save.cpp).
export function whole(bytes) {
  if (bytes.length < HEADER || !characterName(bytes)) return false;
  const v = view(bytes);
  if (v.getUint32(4, true) < VERSION || v.getUint32(8, true) !== bytes.length) return false;
  let sum = 0;
  for (let i = 0; i < bytes.length; i++) sum = ((i >= 12 && i < 16 ? 0 : bytes[i]) + (sum < 0 ? 1 : 0) + sum * 2) | 0;
  return sum === v.getInt32(12, true);
}

const CRC = Uint32Array.from({ length: 256 }, (_, n) => {
  for (let k = 0; k < 8; k++) n = n >>> 1 ^ (n & 1 ? 0xedb88320 : 0);
  return n >>> 0;
});
const crc32 = (bytes) => {
  let crc = 0xffffffff;
  for (const b of bytes) crc = CRC[(crc ^ b) & 255] ^ crc >>> 8;
  return ~crc >>> 0;
};

// Whether a stash file is all there, by the trailer the game writes: the length of each page's items,
// the number of pages, a CRC-32 of everything before it and "OD2P". One without the trailer is not
// taken: how long its item lists are only the game can tell.
export const wholeStash = (name, bytes) => itemsIn(name, bytes) !== false;

// How many items are on the pages of a stash file, or false when the file is not all there.
export function itemsIn(name, bytes) {
  const n = bytes.length;
  let items = 0;
  if (n < 22 || n > MOST_STASH) return false;
  const v = view(bytes);
  const u32 = (at) => v.getUint32(at, true);
  const is = (at, text) => at + text.length <= n && [...text].every((c, i) => bytes[at + i] === c.charCodeAt(0));
  const pages = u32(n - 12);
  const end = n - 12 - pages * 4;
  if (!is(n - 4, 'OD2P') || pages > 1000 || end < 0 || crc32(bytes.subarray(0, n - 8)) !== u32(n - 8)) return false;
  let at;
  if (/\.d2x$/i.test(name)) at = is(0, 'CSTM01') ? 10 : -1;
  else at = is(0, 'SSS\x0001') ? 6 : is(0, 'SSS\x0002') ? 10 : -1;
  if (at < 0 || at + 4 > end || u32(at) !== pages) return false;
  at += 4;
  for (let i = 0; i < pages; i++) {
    if (at + 6 > end || !is(at, 'ST')) return false;
    const zero = bytes.indexOf(0, at + 6);
    const length = u32(end + i * 4);
    if (zero < 0 || length < 4 || length > 0x4000 || zero + 1 + length > end || !is(zero + 1, 'JM')) return false;
    items += v.getUint16(zero + 3, true);
    at = zero + 1 + length;
  }
  return at === end && items;
}

// Whether a file of this name may be taken as it is: all there, and not too large.
export function intact(name, bytes) {
  if (!bytes.length || bytes.length > mostOf(name)) return false;
  if (/\.d2s$/i.test(name)) return whole(bytes);
  return !STASH.test(name) || wholeStash(name, bytes);
}

export function describe(bytes) {
  return { level: bytes[43], saved: new Date(view(bytes).getUint32(48, true) * 1000) };
}
