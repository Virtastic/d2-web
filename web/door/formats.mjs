// The three formats the front door's art is made of (art.mjs): DC6 pictures, pal.dat palettes and
// the fonts' .tbl. Each throws on bytes that are not what they should be.
const MAX_FRAMES = 16384;
const MAX_SIDE = 4096;

/** A pal.dat (256 BGR triples) as 256 RGBA colours. */
export function decodeDatPalette(bytes) {
  if (bytes.length !== 768) throw new RangeError(`a palette is 768 bytes, not ${bytes.length}`);
  const rgba = new Uint8Array(1024);
  for (let i = 0; i < 256; i++) rgba.set([bytes[i * 3 + 2], bytes[i * 3 + 1], bytes[i * 3], 255], i * 4);
  return rgba;
}

function decodeFrame(bytes, view, at) {
  const width = view.getUint32(at + 4, true), height = view.getUint32(at + 8, true);
  if (!width || !height || width > MAX_SIDE || height > MAX_SIDE) throw new RangeError(`a DC6 frame of ${width}x${height}`);
  const indices = new Uint8Array(width * height), opaque = new Uint8Array(width * height);
  const end = at + 32 + view.getUint32(at + 28, true);
  // Run-length coded from the bottom row up: 0x80 ends a row, a high bit skips, the rest are pixels.
  for (let p = at + 32, x = 0, y = height - 1; p < end && y >= 0;) {
    const c = bytes[p++];
    if (c === 0x80) { x = 0; y--; continue; }
    const run = c & 0x7f;
    if (x + run > width) throw new RangeError('a DC6 row runs over');
    if (!(c & 0x80)) {
      if (p + run > end) throw new RangeError('a DC6 frame is cut short');
      indices.set(bytes.subarray(p, p + run), y * width + x);
      opaque.fill(255, y * width + x, y * width + x + run);
      p += run;
    }
    x += run;
  }
  return { width, height, offsetX: view.getInt32(at + 12, true), offsetY: view.getInt32(at + 16, true), indices, opaque };
}

/** A DC6's frames, direction by direction. Transparent pixels have opaque[i] === 0. */
export function decodeDc6(bytes) {
  const view = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
  const count = view.getUint32(16, true) * view.getUint32(20, true);
  if (!count || count > MAX_FRAMES) throw new RangeError(`a DC6 of ${count} frames`);
  return { frames: Array.from({ length: count }, (_, i) => decodeFrame(bytes, view, view.getUint32(24 + i * 4, true))) };
}

/** A frame's pixels through a palette, as RGBA. */
export function dc6FrameToRgba(frame, palette) {
  const rgba = new Uint8ClampedArray(frame.indices.length * 4);
  for (let i = 0; i < frame.indices.length; i++) {
    if (frame.opaque[i]) rgba.set(palette.subarray(frame.indices[i] * 4, frame.indices[i] * 4 + 4), i * 4);
  }
  return rgba;
}

/** A font's .tbl: for each character code its advance and the DC6 frame that draws it. */
export function decodeFontTbl(bytes) {
  if (String.fromCharCode(...bytes.subarray(0, 4)) !== 'Woo!') throw new Error('not a font table');
  const chars = new Map();
  for (let b = 12; b + 14 <= bytes.length; b += 14) chars.set(bytes[b] | (bytes[b + 1] << 8), { width: bytes[b + 3], imageIndex: bytes[b + 8] });
  return { chars };
}

// Where a pal.pl2 keeps the 13 colour shifts text is drawn with, after its other tables.
const TEXT_SHIFTS = 1024 + 8192 + 4096 + 256 + 5 * 65536 + 111 * 256 + 768 + 14 * 256 + 65536 + 256 + 39;
/** The palette a glyph is drawn through in one of the game's text colours. */
export function textColourPalette(pl2, palette, colour) {
  const out = palette.slice();
  for (let k = 0; k < 256; k++) {
    const j = pl2[TEXT_SHIFTS + colour * 256 + k];
    out.set(palette.subarray(j * 4, j * 4 + 3), k * 4);
  }
  return out;
}
