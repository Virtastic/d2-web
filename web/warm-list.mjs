#!/usr/bin/env node
// Writes what a game is known to read from its archives, for the browser to have it on the way
// before it is asked for: the way to the camp, in the order it asks, and what each area adds.
// Offsets, lengths and the hashes of file names only, nothing of the archives themselves.
//   Source/Win32Posix/WebArchiveWarm.js   built into the game; an archive of another size than the
//                                         one measured is left out by the reader
//   web/warm-files.json                   for the server, which makes the list for its own files
//                                         (web/warm.mjs)
//
//   node web/warm-list.mjs --mpq <folder> [--trace <linktime visit folder> --until <seconds>]
//     [--areas <trace.json>,<trace.json>,...]
//
// What is not given is taken from the lists as they are. Where the folder's archives are not the ones
// they were made on, the files they name are looked up in the folder's.
//
// --trace: the requests.txt of a run whose build reads exactly what the game asks for (in
// WebArchive.js: D2A_BLOCK = 4096, D2A_AHEAD = 0 and no warm list); --until is that run's "camp".
// --areas: the trace.json of runs of web/linktime.mjs --trace, which travel from area to area and
// stay a few seconds in each. A block counts for the area whose arrival comes next after it was
// first read, and not at all where the camp's list has it.
import { existsSync, readFileSync, statSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { openArchive } from './mpq.mjs';
import { listFor } from './warm.mjs';

const option = (name) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : null; };
const here = dirname(fileURLToPath(import.meta.url));
const TARGET = join(here, '../Source/Win32Posix/WebArchiveWarm.js');
const BLOCK = 32 * 1024;  // WebArchive.js has the same
const MOST = 8;           // blocks in one request
const GAP = 2;            // blocks not asked for that are cheaper to take than to go round
const BACK = 12;          // how many requests back a neighbour may still be joined
const SETTLE = 6000;      // ms after an arrival that still belong to it

// From the area the player is in (Levels.txt's ids), what is fetched ahead: its neighbours, and at
// an act's end the next act's town.
const NEXT = {
  1: [2, 3], 2: [3, 8], 3: [4, 9, 17], 4: [5, 10], 5: [6, 10], 6: [7, 11, 20], 7: [12, 26], 8: [2], 17: [3, 18, 19],
  26: [27, 28], 27: [28], 28: [29], 29: [30], 30: [31], 31: [32], 32: [33], 33: [34], 34: [35], 35: [36, 40], 36: [37, 40], 37: [40],
  40: [41], 73: [75], 75: [76], 102: [103], 103: [104], 108: [109], 109: [110],
};

// The list as it stands, read by giving the library file its addToLibrary.
function standing() {
  if (!existsSync(TARGET)) return { archives: [], runs: [], areas: {} };
  let library = null;
  new Function('addToLibrary', readFileSync(TARGET, 'utf8'))((given) => { library = given; });
  return library.$d2aWarm;
}
const before = standing();
const names = before.archives.map(([name]) => name);
const index = (name) => (names.includes(name) ? names.indexOf(name) : names.push(name) - 1);

// [[archive, first block, blocks]] of reads [archive, first, last], near ones joined.
function joined(reads, listed = new Set()) {
  const runs = [];
  for (const [a, from, to] of reads) {
    for (let b = from; b <= to; b++) {
      if (listed.has(`${a}:${b}`)) continue;
      listed.add(`${a}:${b}`);
      const near = runs.slice(-BACK).findLast((r) => r[0] === a && b >= r[1] && b - (r[1] + r[2]) < GAP && b - r[1] < MOST);
      if (near) near[2] = Math.max(near[2], b - near[1] + 1); else runs.push([a, b, 1]);
    }
  }
  return runs;
}

const FILES = join(here, 'warm-files.json');
const offered = new Map(names.map((name) => {
  const path = join(option('mpq'), name);
  return [name, { path, size: statSync(path).size }];
}));
if (before.archives.some(([name, size]) => offered.get(name).size !== size)) {
  const made = listFor(JSON.parse(readFileSync(FILES, 'utf8')), offered);
  const again = (runs, listed) => joined(runs.map(([a, first, count]) => [a, first, first + count - 1]), listed);
  const inCamp = new Set();
  before.runs = again(made.runs, inCamp);
  before.areas = Object.fromEntries(Object.entries(made.areas).map(([level, runs]) => [level, again(runs, new Set(inCamp))]));
}

let camp = before.runs;
if (option('trace')) {
  camp = joined(readFileSync(join(option('trace'), 'requests.txt'), 'utf8').split('\n').map((l) => l.split(' '))
    .filter(([at, method, file, range]) => method === 'GET' && file.endsWith('.mpq') && range && +at < +option('until'))
    .map(([, , file, range]) => [index(file.toLowerCase()), ...range.split('-').map((n) => Math.floor(Number(n) / BLOCK))]));
}
let areas = before.areas ?? {};
if (option('areas')) {
  areas = {};
  const inCamp = new Set(camp.flatMap(([a, first, count]) => Array.from({ length: count }, (_, i) => `${a}:${first + i}`)));
  for (const path of option('areas').split(',')) {
    const { trace, arrivals } = JSON.parse(readFileSync(path, 'utf8'));
    const listed = new Set(inCamp);
    let from = -Infinity;
    for (const { at, level } of arrivals) {
      const to = at + SETTLE;
      const reads = trace.filter((r) => r.at > from && r.at <= to && r.file.endsWith('.mpq')).map((r) => [index(r.file), r.first, r.last]);
      from = to;
      if (level === 1) { joined(reads, listed); continue; }  // the camp's own
      const runs = joined(reads, listed);
      if (runs.length) areas[level] = [...areas[level] ?? [], ...runs];
    }
  }
}

const sizes = names.map((name) => statSync(join(option('mpq'), name)).size);
const archives = names.map((name, i) => [name, sizes[i]]);
const flat = (runs) => JSON.stringify(runs).replace(/(\],){10}/g, '$&\n      ');
writeFileSync(TARGET, `// Made by web/warm-list.mjs: what the game reads on the way to the camp, in order, as
// [archive, first block of 32 KiB, blocks], what each area adds (by Levels.txt's id), and from
// which area which are fetched ahead. An archive is only read ahead from if its size is this.
addToLibrary({
  $d2aWarm: {
    archives: ${JSON.stringify(archives)},
    runs: ${flat(camp)},
    areas: {${Object.entries(areas).map(([level, runs]) => `\n      ${level}: ${flat(runs)},`).join('')}
    },
    next: ${JSON.stringify(NEXT)},
  },
});
`);

// Each run with the files it read, as [name hashes, from, length] within the file.
const layouts = names.map((name) => {
  const archive = openArchive(join(option('mpq'), name));
  try { return [...archive.layout()].sort((x, y) => x[1][0] - y[1][0]); } finally { archive.close(); }
});
const withParts = ([a, first, count]) => {
  const start = first * BLOCK; const end = start + count * BLOCK;
  const parts = layouts[a].filter(([, [at, packed]]) => at < end && at + packed > start)
    .map(([hash, [at, packed]]) => [hash, Math.max(0, start - at), Math.min(end, at + packed) - Math.max(at, start)]);
  return [a, first, count, parts];
};
writeFileSync(FILES, `${JSON.stringify({ archives, camp: camp.map(withParts),
  areas: Object.fromEntries(Object.entries(areas).map(([level, runs]) => [level, runs.map(withParts)])), next: NEXT })}\n`);

const mb = (runs) => `${runs.length} requests, ${(runs.reduce((s, r) => s + r[2], 0) * BLOCK / 1e6).toFixed(1)} MB`;
console.log(`camp: ${mb(camp)}`);
for (const [level, runs] of Object.entries(areas)) console.log(`area ${level}: ${mb(runs)}`);
