// What a character file (.d2s) says of itself. For the page and for the server.
const SIGNATURE = 0xaa55aa55;
const HEADER = 0x14f;
const VERSION = 0x5c;  // the first with this header (D2Launch/Launcher.cpp)

// What is kept of a character: the save, and its own keys. The automap's files stay in the browser.
export const SAVED = /^([a-z][a-z_-]{0,14})\.(d2s|key)$/i;
export const MOST = 16 * 1024;  // bytes of one file: the game's own saves have 8 KB at the most

const view = (bytes) => new DataView(bytes.buffer, bytes.byteOffset, bytes.length);

// The name the file carries, or null when it is no character file.
export function characterName(bytes) {
  if (bytes.length < 64 || view(bytes).getUint32(0, true) !== SIGNATURE) return null;
  const name = new TextDecoder().decode(bytes.subarray(20, 36)).split('\0')[0];
  return SAVED.test(`${name}.d2s`) ? name : null;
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

export function describe(bytes) {
  return { level: bytes[43], saved: new Date(view(bytes).getUint32(48, true) * 1000) };
}
