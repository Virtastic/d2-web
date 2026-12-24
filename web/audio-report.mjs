#!/usr/bin/env node
// Reads what drive.mjs --audio left behind and measures it.
//
//   node web/audio-report.mjs <out>/wasm [<out>/native]
//
// Phases run from one "shot" step of the script to the next. For each: the level of the mixer's
// output and the sounds started. With tap.wav (the browser) it also lines the audio output up
// with the mixer's output and reports dropouts, speed, level and the delay from a sound's start
// to the moment it is heard.
import { existsSync, readFileSync } from 'node:fs';
import { basename, join } from 'node:path';

function wav(file) {
  const b = readFileSync(file);
  const rate = b.readUInt32LE(24);
  const n = Math.floor((b.length - 44) / 4);
  const mono = new Float32Array(n);
  for (let i = 0; i < n; i++) mono[i] = (b.readInt16LE(44 + 4 * i) + b.readInt16LE(46 + 4 * i)) / 65536;
  return { rate, mono };
}

const db = (x) => (x > 0 ? (20 * Math.log10(x)).toFixed(1) : '-inf');
function level(a, from, to) {
  let sum = 0, peak = 0;
  from = Math.max(0, Math.floor(from)); to = Math.min(a.length, Math.floor(to));
  for (let i = from; i < to; i++) { sum += a[i] * a[i]; peak = Math.max(peak, Math.abs(a[i])); }
  return { rms: to > from ? Math.sqrt(sum / (to - from)) : 0, peak };
}

function read(dir) {
  const mix = wav(join(dir, 'mix.wav'));
  const meta = JSON.parse(readFileSync(join(dir, 'events.json'), 'utf8'));
  const steps = [], plays = [];
  for (const e of meta.events) {
    let m = /script (\d+) ms: (\S+) ?(.*)/.exec(e.line);
    if (m) steps.push({ ...e, at: Number(m[1]), verb: m[2], arg: m[3] });
    m = /^dsound: at (\d+) play frames=(\d+) rate=(\d+) ch=(\d+) bits=(\d+) loop=(\d) left=([\d.]+) right=([\d.]+)/.exec(e.line);
    // "at" counts the game's mix, 22050 Hz; the reference may be that mix resampled.
    if (m) plays.push({ ...e, mix: Number(m[1]) * mix.rate / 22050,frames: Number(m[2]), rate: Number(m[3]), loop: m[6] === '1', left: Number(m[7]), right: Number(m[8]) });
  }
  return { mix, meta, steps, plays };
}

// The mix position at a wall time: from the nearest sound start, which carries both.
function position(run, ms) {
  let best = null;
  for (const p of run.plays) if (!best || Math.abs(p.ms - ms) < Math.abs(best.ms - ms)) best = p;
  return best ? best.mix + (ms - best.ms) * run.mix.rate / 1000 : 0;
}

function phases(run) {
  const marks = [{ name: 'start', mix: 0 }];
  for (const s of run.steps) if (s.verb === 'shot') marks.push({ name: basename(s.arg, '.bmp'), mix: position(run, s.ms) });
  marks.push({ name: 'end', mix: run.mix.mono.length });
  return marks.slice(0, -1).map((m, i) => ({ name: `${m.name}..${marks[i + 1].name}`, from: m.mix, to: marks[i + 1].mix }));
}

// ---- the output against the mix ----

function resample(a, from, to) {
  const out = new Float32Array(Math.floor(a.length * to / from));
  for (let i = 0; i < out.length; i++) {
    const x = i * from / to, j = Math.floor(x), f = x - j;
    out[i] = a[j] + ((a[j + 1] ?? a[j]) - a[j]) * f;
  }
  return out;
}

function correlate(a, at, b, bt, n, step = 1) {
  let ab = 0, aa = 0, bb = 0;
  for (let i = 0; i < n; i += step) {
    const x = a[at + i] ?? 0, y = b[bt + i] ?? 0;
    ab += x * y; aa += x * x; bb += y * y;
  }
  return aa && bb ? ab / Math.sqrt(aa * bb) : 0;
}

function search(mix, at, out, n, lo, hi, coarse = 1) {
  let best = { r: -2, lag: 0 };
  for (let lag = lo; lag <= hi; lag += coarse) {
    const r = correlate(mix, at, out, at + lag, n, coarse > 1 ? 3 : 1);
    if (r > best.r) best = { r, lag };
  }
  if (coarse > 1) return search(mix, at, out, n, best.lag - coarse, best.lag + coarse);
  return best;
}

// seed: roughly where the mix sits in the recording, when the events tell.
function align(run, tap, seed = null) {
  const rate = run.mix.rate;
  const out = resample(tap.mono, tap.rate, rate);
  const mix = run.mix.mono;
  const N = 2048;
  const windows = [];
  let lag = null, lost = 0;
  for (let at = 0; at + N < mix.length; at += N) {
    if (level(mix, at, at + N).rms < 0.002) continue;
    let best = lag === null ? { r: -2 } : search(mix, at, out, N, lag - 64, lag + 64);
    if (best.r < 0.9) {
      const near = search(mix, at, out, N, (lag ?? 0) - 2000, (lag ?? 0) + 2000, 2);
      if (near.r > best.r) best = near;
    }
    // Lost it: look everywhere once for the first window, later two seconds either way.
    lost = best.r < 0.9 ? lost + 1 : 0;
    if (best.r < 0.9 && (lag === null ? lost % 8 === 1 : lost === 3)) {
      const span = lag === null && seed === null ? 8 * rate : 2 * rate;
      const wide = search(mix, at, out, N, (lag ?? seed ?? 0) - span, (lag ?? seed ?? 0) + span, 2);
      if (wide.r > best.r) best = wide;
    }
    if (at + best.lag + N > out.length) break;  // the recording ended before the mix did
    if (best.r >= 0.9) lag = best.lag;
    const gain = level(out, at + best.lag, at + best.lag + N).rms / level(mix, at, at + N).rms;
    windows.push({ at, r: best.r, lag: best.lag, gain });
  }
  return { out, windows, rate, N };
}

function dropouts(a) {
  const list = [];
  let last = null, broken = false;
  for (const w of a.windows) {
    if (w.r < 0.9) {
      if (last === null) continue;  // before the output started: nothing was being heard
      if (!broken) list.push({ s: +(w.at / a.rate).toFixed(2), why: `no match r=${w.r.toFixed(2)}` });
      broken = true;
      continue;
    }
    if (last !== null && Math.abs(w.lag - last) > 16 && !broken) list.push({ s: +(w.at / a.rate).toFixed(2), why: `jump ${((w.lag - last) * 1000 / a.rate).toFixed(1)} ms` });
    last = w.lag; broken = false;
  }
  return list;
}

const median = (v) => (v.length ? [...v].sort((x, y) => x - y)[v.length >> 1] : NaN);

// The output's speed against the mix: the slope of the delay over the stretches without a jump.
function speed(a) {
  let rise = 0, run = 0;
  let stretch = [];
  const end = () => {
    if (stretch.length > 20) {
      const [f, l] = [stretch[0], stretch.at(-1)];
      rise += l.lag - f.lag; run += l.at - f.at;
    }
    stretch = [];
  };
  for (const w of a.windows) {
    if (w.r < 0.9 || (stretch.length && Math.abs(w.lag - stretch.at(-1).lag) > 16)) end();
    if (w.r >= 0.9) stretch.push(w);
  }
  end();
  return run ? 1 / (1 + rise / run) : NaN;
}

function report(dir) {
  const run = read(dir);
  console.log(`\n== ${dir}: mix ${run.mix.rate} Hz, ${(run.mix.mono.length / run.mix.rate).toFixed(1)} s, ${run.plays.length} sounds started`);
  const tapFile = join(dir, 'tap.wav');
  const first = run.plays.find((p) => p.frame >= 0);
  const seed = first ? Math.round(first.frame * run.mix.rate / run.meta.rate - first.mix) : null;
  const a = existsSync(tapFile) ? align(run, wav(tapFile), seed) : null;
  console.log('phase                         mix rms   peak  plays loops' + (a ? '  out rms   peak  match' : ''));
  for (const p of phases(run)) {
    const m = level(run.mix.mono, p.from, p.to);
    const started = run.plays.filter((x) => x.mix >= p.from && x.mix < p.to);
    let line = `${p.name.padEnd(28)} ${db(m.rms).padStart(8)} ${db(m.peak).padStart(6)} ${String(started.length).padStart(6)} ${String(started.filter((x) => x.loop).length).padStart(5)}`;
    if (a) {
      const w = a.windows.filter((x) => x.at >= p.from && x.at < p.to);
      const lag = median(w.filter((x) => x.r >= 0.9).map((x) => x.lag));
      const o = Number.isFinite(lag) ? level(a.out, p.from + lag, p.to + lag) : { rms: 0, peak: 0 };
      line += ` ${db(o.rms).padStart(8)} ${db(o.peak).padStart(6)}  ${w.filter((x) => x.r >= 0.9).length}/${w.length}`;
    }
    console.log(line);
  }
  if (!a) return;
  const gaps = dropouts(a);
  const good = a.windows.filter((w) => w.r >= 0.9);
  const seconds = a.windows.length * a.N / a.rate;
  console.log(`dropouts: ${gaps.length} in ${seconds.toFixed(1)} s of sound = ${(gaps.length * 60 / seconds).toFixed(1)} a minute`);
  for (const g of gaps.slice(0, 12)) console.log(`  at ${g.s} s: ${g.why}`);
  console.log(`speed (output against mix): ${speed(a).toFixed(5)}; level: ${db(median(good.map((w) => w.gain)))} dB`);
  // Delay from a sound's start (the game's Play) to the sample reaching the output.
  const extra = (run.meta.latency?.output ?? 0) * 1000;
  const delays = [];
  for (const p of run.plays) {
    if (p.frame < 0 || p.frame === undefined) continue;
    const w = good.reduce((b, x) => (!b || Math.abs(x.at - p.mix) < Math.abs(b.at - p.mix) ? x : b), null);
    if (!w || Math.abs(w.at - p.mix) > a.rate) continue;
    delays.push(((p.mix + w.lag) / a.rate - p.frame / run.meta.rate) * 1000 + extra);
  }
  console.log(`delay, Play to output: median ${median(delays).toFixed(0)} ms, max ${Math.max(...delays).toFixed(0)} ms (of which device ${extra.toFixed(0)} ms)`);
}

// From a press of the mouse to the first one-shot sound the game starts.
function clicks(dir) {
  const run = read(dir);
  const out = [];
  for (const s of run.steps) {
    if (s.verb !== 'down' && s.verb !== 'click') continue;
    const p = run.plays.find((x) => x.ms >= s.ms && x.ms < s.ms + 400);
    out.push(`${s.at}:${p ? `${Math.round(p.ms - s.ms)}ms` : '-'}`);
  }
  console.log(`press to Play (game side): ${out.join(' ')}`);
}

// The same music in two runs' mixes (native and browser, or a run on a slow server): how much of
// the first is found in the second, at what speed and level.
function compare(dirA, dirB, seconds) {
  const [a, b] = [read(dirA), read(dirB)];
  a.mix.mono = a.mix.mono.subarray(0, seconds * a.mix.rate);
  // Both start with the title music: their first sounds line up.
  const x = align(a, b.mix, a.plays[0] && b.plays[0] ? Math.round(b.plays[0].mix - a.plays[0].mix) : null);
  const good = x.windows.filter((w) => w.r >= 0.9);
  console.log(`first ${seconds} s of ${dirA} in ${dirB}: ${good.length}/${x.windows.length} windows match (median r ${median(good.map((w) => w.r)).toFixed(4)}), ` +
    `speed ${speed(x).toFixed(5)}, level ${db(median(good.map((w) => w.gain)))} dB`);
}

if (process.argv[2] === '--compare') compare(process.argv[3], process.argv[4], Number(process.argv[5] ?? 8));
else for (const dir of process.argv.slice(2)) { report(dir); clicks(dir); }
