#!/usr/bin/env node
// The regression check: a browser run against a kept browser run, on the lockstep clock. The same
// script twice must give 0 differing state records and 0 differing frames, every time.
//
//   node web/regress.mjs --out <folder> [--mpq <folder>] [--scripts <file,...>] [--runs 5] [--jobs 1]
//     [--seed 1234] [--secs 600] [--lock <file>] [--renderers gpu,sw] [--sound-jitter <ms>]
//
// The build in build-wasm must have been configured with -DOPEND2_LOCKSTEP=ON.
//
// Each script runs with each renderer of --renderers: gpu, the WebGPU renderer
// (a frame is the hash of its records), and sw, the software renderer (a frame is the hash of its
// pixels and palette). <out>/<script>-<renderer>
// holds the reference in ref/ and the runs against it in 1/, 2/, ... A reference already there is
// kept: build again, run again, and the runs compare with the old build. One more run with another
// seed must differ, or the check is not looking. The exit code is 0 only when every run passed.
import { spawn } from 'node:child_process';
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import { basename, dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : fallback; };
if (!option('out')) { console.error('regress: --out <folder> is required'); process.exit(2); }
const out = resolve(option('out'));
const scripts = option('scripts', ['camp.txt', '2-loot-level.txt'].map((f) => join(here, 'scripts', f)).join(',')).split(',');
const runs = Number(option('runs', 5));
const jobs = Number(option('jobs', 1));
const seed = Number(option('seed', 1234));

const switches = { gpu: '', sw: ' -software' };
const renderers = option('renderers', 'gpu,sw').split(',');
const unknown = renderers.find((r) => !(r in switches));
if (unknown !== undefined) { console.error(`regress: no renderer "${unknown}"`); process.exit(2); }

// One run of drive.mjs: its comparison, or for a reference whether it passed.
function drive(script, dir, renderer, runSeed, ref) {
  mkdirSync(dir, { recursive: true });
  const args = [join(here, 'drive.mjs'), '--script', script, '--out', dir, '--lockstep', '--secs', option('secs', '600'),
    '--args', `-seed ${runSeed}${switches[renderer]}`, ...(option('mpq') ? ['--mpq', option('mpq')] : []), ...(ref ? ['--ref', ref] : []),
    // Forced timing for the runs against the reference, not for the reference itself.
    ...(ref && option('sound-jitter') ? ['--sound-jitter', option('sound-jitter')] : [])];
  return new Promise((done) => {
    let text = '';
    // --lock <file>: each run holds it, for a machine that others run browsers on.
    const lock = option('lock');
    const child = spawn(lock ? 'flock' : process.execPath, lock ? [lock, process.execPath, ...args] : args, { stdio: ['ignore', 'pipe', 'inherit'] });
    child.stdout.on('data', (d) => { text += d; });
    child.on('exit', () => {
      writeFileSync(join(dir, 'result.json'), text);
      let results = [];
      try { results = JSON.parse(text); } catch { /* the run died: no results */ }
      const [run, against] = results;
      // A run whose script did not reach its end compares only what it reached: not a pass.
      const ended = existsSync(join(dir, 'wasm', 'log.txt')) && /script \d+ ms: exit/.test(readFileSync(join(dir, 'wasm', 'log.txt'), 'utf8'));
      const frames = existsSync(join(dir, 'wasm', 'frames.txt')) ? readFileSync(join(dir, 'wasm', 'frames.txt'), 'utf8').split('\n').length - 1 : 0;
      done({ ended, frames, ran: !!run?.pass, against });
    });
  });
}

const describe = ({ ended, frames, against: a }) => !a ? `no comparison (${frames} frames, script ${ended ? 'ended' : 'did not end'})`
  : `frames ${a.frames.differing} of ${a.frames.compared} differ (${a.frames.here} against ${a.frames.reference})`
    + `${a.frames.first ? `, first ${a.frames.first.frame}` : ''}; shots differing ${Object.values(a.shots).filter((d) => d !== 0).length} of ${Object.keys(a.shots).length}`
    + `; records ${a.records.replace(/^summary: /, '')}${ended ? '' : '; script did not end'}`;

const work = [];
let failed = 0;
for (const script of scripts.map((s) => resolve(s))) {
  for (const renderer of renderers) {
    const name = `${basename(script, '.txt')}-${renderer}`;
    const ref = join(out, name, 'ref', 'wasm');
    const made = (async () => {
      if (existsSync(join(ref, 'state.d2rplay'))) return true;
      const r = await drive(script, join(out, name, 'ref'), renderer, seed);
      console.log(`${name} reference: ${r.frames} frames, ${r.ran && r.ended ? 'ran to its end' : 'FAILED'}`);
      if (!r.ran || !r.ended) failed++;
      return r.ran && r.ended;
    });
    let reference;
    const get = () => (reference ??= made());
    for (let i = 1; i <= runs; i++) {
      work.push(async () => {
        if (!await get()) return;
        const r = await drive(script, join(out, name, String(i)), renderer, seed, ref);
        const pass = r.ran && r.ended && r.against?.same;
        if (!pass) failed++;
        console.log(`${name} run ${i}: ${pass ? 'PASS' : 'FAIL'} ${describe(r)}`);
      });
    }
    work.push(async () => {
      if (!await get()) return;
      const r = await drive(script, join(out, name, 'planted'), renderer, seed + 1, ref);
      const caught = r.against && !r.against.same;
      if (!caught) failed++;
      console.log(`${name} planted seed ${seed + 1}: ${caught ? 'caught' : 'NOT CAUGHT'} ${describe(r)}`);
    });
  }
}
let next = 0;
await Promise.all(Array.from({ length: jobs }, async () => { while (next < work.length) await work[next++](); }));
console.log(failed ? `regress: ${failed} FAILED` : 'regress: PASS');
process.exit(failed ? 1 : 0);
