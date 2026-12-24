// The front door's art (door/art.mjs) out of the server's own archives, made as the server starts:
// one PNG per picture, and meta.json with the frames' and letters' places. The page then looks like
// the game before the player has given it a file.
import { openAsBlob } from 'node:fs';
import { crc32, deflateSync } from 'node:zlib';
import { buildDoorArt } from './door/art.mjs';
import { inspect } from './door/detect.mjs';
import { readMpqFile } from './door/mpq-read.mjs';

function chunk(type, data) {
  const out = Buffer.alloc(12 + data.length);
  out.writeUInt32BE(data.length, 0);
  out.write(type, 4, 'latin1');
  data.copy(out, 8);
  out.writeUInt32BE(crc32(out.subarray(4, 8 + data.length)), 8 + data.length);
  return out;
}

function png({ w, h, px }) {
  const rows = Buffer.alloc((w * 4 + 1) * h);
  for (let y = 0; y < h; y++) Buffer.from(px.buffer, y * w * 4, w * 4).copy(rows, y * (w * 4 + 1) + 1);
  const head = Buffer.alloc(13);
  head.writeUInt32BE(w, 0); head.writeUInt32BE(h, 4);
  head[8] = 8; head[9] = 6;  // 8 bits, RGBA
  return Buffer.concat([Buffer.from('\x89PNG\r\n\x1a\n', 'latin1'), chunk('IHDR', head), chunk('IDAT', deflateSync(rows)), chunk('IEND', Buffer.alloc(0))]);
}

// paths: the three archives that hold it, the first to be asked first. Answers name -> bytes.
export async function doorArt(paths) {
  const archives = await Promise.all(paths.map(async (path) => {
    const blob = await openAsBlob(path);
    return { blob, info: await inspect(blob) };
  }));
  const { meta, images } = await buildDoorArt(async (name) => {
    for (const { blob, info } of archives) {
      const at = info.names?.(name);
      const file = at && await readMpqFile(blob, info.base, info.shift, at, name);
      if (file) return file.arrayBuffer();
    }
    throw new Error(`the archives hold no ${name}`);
  });
  return new Map([['meta.json', Buffer.from(JSON.stringify(meta))], ...Object.entries(images).map(([name, image]) => [`${name}.png`, png(image)])]);
}
