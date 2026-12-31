// The server's side of the archive reads made ahead of the game (web/host.mjs): the list of what a
// game reads on the way to the camp, and after it, made for the archives this server has. It says
// where in them to read and nothing more, under the same access checks as the archives, and nothing
// the request chooses.
//
// The list (warm-files.json, web/warm-list.mjs) was traced on one edition of the archives. An
// archive of another size is read by its own tables: the list also names what it read by the two
// hashes of each file's name, which the tables of every archive carry. A file an archive lacks is
// read where the game then finds it: one 1.14d patch repeats files of d2exp.mpq, another does not.
import { readFileSync, statSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { openArchive } from './mpq.mjs';

const BLOCK = 32 * 1024;  // Win32Posix/WebArchive.js has the same
const MOST = 8;           // blocks in one run
// The archives the game looks through first, in its order (D2WinArchive.cpp); the others follow.
const ORDER = ['patch_d2.mpq', 'd2exp.mpq', 'd2xmusic.mpq', 'd2xtalk.mpq', 'd2xvideo.mpq'];
const LIST = join(dirname(fileURLToPath(import.meta.url)), 'warm-files.json');

// [[archive, first block, blocks]] of a list of [archive, block], joining what touches.
function runsOf(blocks) {
  const seen = new Set(); const runs = [];
  for (const [a, b] of blocks) {
    if (seen.has(`${a}:${b}`)) continue;
    seen.add(`${a}:${b}`);
    const last = runs[runs.length - 1];
    if (last && last[0] === a && b === last[1] + last[2] && last[2] < MOST) last[2]++; else runs.push([a, b, 1]);
  }
  return runs;
}

// The list for these archives: { archives: [[name, size]], runs, areas: { level: runs }, next }.
// files: name -> { path, size }. An archive the list cannot be made for is left out of it.
export function listFor(list, files, open = openArchive) {
  const layouts = new Map();  // archive index -> its files by name hashes, or null if it cannot be read
  const layoutOf = (i) => {
    if (!layouts.has(i)) {
      layouts.set(i, null);
      try {
        const archive = open(files.get(list.archives[i][0]).path);
        try { layouts.set(i, archive.layout()); } finally { archive.close(); }
      } catch { /* left out of the list */ }
    }
    return layouts.get(i);
  };
  const same = list.archives.map(([name, size]) => files.get(name)?.size === size);
  const have = list.archives.map(([name], i) => (same[i] || (files.has(name) && layoutOf(i)) ? files.get(name).size : 0));
  const rank = (i) => { const at = ORDER.indexOf(list.archives[i][0]); return at < 0 ? ORDER.length : at; };
  const order = have.map((_, i) => i).filter((i) => have[i]).sort((x, y) => rank(x) - rank(y));
  // Where a file that was read from archive a lies here: [archive, [offset, length]].
  const find = (a, hash) => {
    for (const i of [a, ...order.filter((o) => o !== a)]) {
      const at = layoutOf(i)?.get(hash);
      if (at) return [i, at];
    }
    return [a, null];
  };
  // One traced run, as blocks of this server's archives.
  const blocksOf = ([a, first, count, parts]) => {
    if (!have[a]) return [];
    const out = [];
    if (same[a]) {
      for (let b = first; b < first + count; b++) out.push([a, b]);
      return out;
    }
    for (const [hash, from, length] of parts ?? []) {
      const [i, at] = find(a, hash);
      if (!at || from >= at[1]) continue;
      const begin = at[0] + from; const end = at[0] + Math.min(at[1], from + length);
      for (let b = Math.floor(begin / BLOCK); b * BLOCK < end; b++) out.push([i, b]);
    }
    return out;
  };
  const make = (runs) => runsOf(runs.flatMap(blocksOf).filter(([a, b]) => b * BLOCK < have[a]));
  return {
    archives: list.archives.map(([name], i) => [name, have[i]]),
    runs: make(list.camp),
    areas: Object.fromEntries(Object.entries(list.areas ?? {}).map(([level, runs]) => [level, make(runs)])),
    next: list.next ?? {},
  };
}

const made = new WeakMap();  // the offered files -> the answer made of them
function prepare(files) {
  const sizes = [...files.values()].map((f) => statSync(f.path, { throwIfNoEntry: false })?.size).join();
  let of = made.get(files);
  if (of?.sizes === sizes) return of;  // else the files were replaced since
  try {
    of = { sizes, list: Buffer.from(JSON.stringify(listFor(JSON.parse(readFileSync(LIST, 'utf8')), files))) };
  } catch { return null; }
  made.set(files, of);
  return of;
}

// GET mpq/<version>/warm.json. files: what that version offers, or nothing where the players bring
// their own game files, which is answered as an address that is not there.
export async function warm(req, res, files, headers) {
  const of = files?.size ? prepare(files) : null;
  const body = of ? of.list : Buffer.from('not found\n');
  res.writeHead(of ? 200 : 404, { ...headers, 'Content-Type': of ? 'application/json' : 'text/plain; charset=utf-8',
    'Cache-Control': 'no-store', 'Content-Length': body.length });
  res.end(req.method === 'HEAD' ? undefined : body);
}
