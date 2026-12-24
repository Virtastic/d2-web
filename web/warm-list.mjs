#!/usr/bin/env node
// Writes Source/Win32Posix/WebArchiveWarm.js: what a game reads from its archives on the
// way to the camp, in the order it asks, so that the browser can have it on the way before it is
// asked for. Offsets and lengths only, nothing of the archives themselves; an archive of another
// size than the one measured is left out by the reader.
//
//   node web/warm-list.mjs --mpq <folder> --trace <linktime visit folder> --until <seconds>
//
// The trace is the requests.txt of a run whose build reads exactly what the game asks for (in
// WebArchive.js: D2A_BLOCK = 4096, D2A_AHEAD = 0 and no warm list); --until is that run's "camp".
import { readFileSync, statSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';

const option = (name) => process.argv[process.argv.indexOf(`--${name}`) + 1];
const BLOCK = 32 * 1024;  // WebArchive.js has the same
const MOST = 8;           // blocks in one request
const GAP = 2;            // blocks not asked for that are cheaper to take than to go round
const BACK = 12;          // how many requests back a neighbour may still be joined

const reads = readFileSync(join(option('trace'), 'requests.txt'), 'utf8').split('\n').map((l) => l.split(' '))
  .filter(([at, method, file, range]) => method === 'GET' && file.endsWith('.mpq') && range && +at < +option('until'))
  .map(([, , file, range]) => [file.toLowerCase(), ...range.split('-').map(Number)]);

const listed = new Set(); const runs = [];
for (const [file, from, to] of reads) {
  for (let b = Math.floor(from / BLOCK); b <= Math.floor(to / BLOCK); b++) {
    if (listed.has(`${file}:${b}`)) continue;
    listed.add(`${file}:${b}`);
    const near = runs.slice(-BACK).findLast((r) => r[0] === file && b >= r[2] && b - r[2] <= GAP && b - r[1] < MOST);
    if (near) near[2] = b + 1; else runs.push([file, b, b + 1]);
  }
}

const names = [...new Set(runs.map((r) => r[0]))];
const sizes = names.map((n) => statSync(join(option('mpq'), n)).size);
const flat = runs.map(([file, first, end]) => [names.indexOf(file), first, end - first]);
const target = join(dirname(fileURLToPath(import.meta.url)), '../Source/Win32Posix/WebArchiveWarm.js');
writeFileSync(target, `// Made by web/warm-list.mjs: what the game reads on the way to the camp, in order, as
// [archive, first block of 32 KiB, blocks]. An archive is only read ahead from if its size is this.
addToLibrary({
  $d2aWarm: {
    archives: ${JSON.stringify(names.map((n, i) => [n, sizes[i]]))},
    runs: ${JSON.stringify(flat).replace(/(\],){10}/g, '$&\n      ')},
  },
});
`);
console.log(`${runs.length} requests, ${(flat.reduce((s, r) => s + r[2], 0) * BLOCK / 1e6).toFixed(1)} MB`);
