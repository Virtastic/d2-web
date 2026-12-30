#!/usr/bin/env node
// Runs one script (Win32Posix/UserScript.cpp) through the browser build in a headless Chromium or
// Firefox and reports what happened. No window is opened.
//
//   node web/drive.mjs --mpq <folder> --script <file> --out <folder> [--secs 60]
//     [--browser chromium|firefox]   (drive-browser.mjs; --browser-args and --gputime are Chromium's)
//     [--args "<game arguments>"] [--profile <folder>] [--save <name>]
//     [--wide 1068] [--tall 720] [--backgrounds <folder>] [--screen <seconds,...>] [--view <width>x<height>]
//     [--game <host:port>]   the game server the browser's connections reach (web/bridge.mjs)
//     [--url <address>]   drive a server that is already running (web/host.mjs) instead of our own
//     [--lose <seconds>] [--no-adapter] [--smooth 0|1]
//     [--audio] [--busy <ms>] [--gesture <secs>] [--mpq-delay <ms>] [--press <second>:<x>,<y>;...]
//     [--enhance <names>] [--gputime] [--dpr <ratio>] [--full-screen <seconds>]
//     [--on "<shot>:<action>|<action>...;<shot>:..."]   when the script has asked for that shot:
//       resize=<w>x<h>   the browser window's size, as the player's own change of it
//       wait=<ms>
//       screen           the canvas at its own size, as on-<shot>-<n>.png
//       tap=<x>,<y>      the page's mouse button at this point of the game's 800x600 layout, which
//                        stands in the middle of a wider screen: a player's click in a panel
//       move=<x>,<y>     the mouse moved there, in the same layout
//       button=<id>      a press on the page's own button with that id
//       unemulate        the window at its own size again, which full screen then changes
//     "on" in the result says the width and the sizes after each, and the program's memory
//     [--browser-args "<Chromium switches>"]   after ours, so they win
//     [--tree <build folder>]   the folder the page's program is served from (build-wasm), such as
//                               a second one configured for lockstep
//     [--videos]   play the videos before the main menu, which a test run otherwise skips
//     [--stash]    the game gets the stash pages (D2_STASH=1), which it otherwise does not
//     [--ladder]   the ladder's runewords (D2_LADDER_ITEMS=1), which are otherwise off
//     [--pandemonium]   the Pandemonium Event (D2_PANDEMONIUM=1), which is otherwise off
//     [--charms]   the charms that break immunities (D2_IMMUNITY_CHARMS=1), which are otherwise off
//     [--terror]   the terror zones (D2_TERROR_ZONES=1), which are otherwise off here
//     [--terror-clock <unix seconds>]   the time their clock starts at (D2_TERROR_CLOCK)
//     [--gold]     automatic gold pickup, which is otherwise off
//     [--loot <filter file>]   the game gets this loot filter, and otherwise none
//     [--sound-jitter <ms>]   the mixer and stream threads sleep up to that long more, at random
//
// --enhance chooses the page's enhancements (web/enhance.mjs; "original" is all off), --gputime times
// the GPU's passes (stats.passes), --dpr is the display's pixels to a CSS pixel, and --full-screen
// gives the window another size (--view's, then the screen's) at that second.
//
// --smooth 1 draws frames between the game's ticks. Off by default here: a frame shot then is of a
// moment the clock chose, and two runs' shots would differ. With --url the page's own setting
// holds, which is on. --smooth check counts, each tick, the pixels by which the kept frame drawn
// again differs from the tick's own.
//
// --smooth forced draws each tick's four frames at once, a quarter step apart, and writes where
// each draw went to smooth.txt; --hold <tick> keeps the frames of the first moving tick from there
// on screen and saves them as held-<0..3>.png.
//
// --clicks "tick:x:y;..." clicks at those server ticks and writes the state of each tick to
// state.txt.
//
// --press presses the page's mouse button at a point of the browser window, held as a person holds
// it: the way a player's clicks come in, where a script's own go straight to the game.
//
// --screen saves the page as the player sees it at each of those seconds, as screen-<second>.png.
// --view is the browser window's size; without it the window has the game's own.
// --hide <second>:<secs> hides the page for that long at that second, with another tab in front, and
// "hidden" says what it saw.
//
// --lose destroys the page's GPU device at that second, and --no-adapter gives the page a browser
// with none: both runs fail, and "status" is what the player is told.
//
// --audio records the sound: <out>/wasm/mix.wav is what the game's mixer produced, events.json
// the script's steps and each sound's start, and tap.wav is what reached the audio output. web/audio-report.mjs compares them.
//
// In the script, "shot /shots/<name>.bmp" saves a frame; it lands in <out>/wasm/<name>.bmp,
// as do, with --saves, the characters' saves.
// --lockstep runs on the lockstep clock (Win32Posix/Win32PosixLockstep.h): script times are frames
// of 40 ms, the build must have been configured with -DOPEND2_LOCKSTEP=ON, and the script
// should end with "exit 0". --ref <folder> compares the run with a kept run's <out>/wasm folder:
// state records, packets, every presented frame and every shot. web/regress.mjs is the check.
// --profile keeps the browser's storage between runs (a reload test); without it each run is clean.
// The exit code is 0 only when the run got through its script (web/script-steps.mjs: --secs running
// out in the middle is a failure) and had no failure, no console error, no WebGPU error and no
// differing pixel between the GPU's picture and the software conversion, and with --ref, no
// difference from the reference.
import { spawn } from 'node:child_process';
import { copyFileSync, existsSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { cutShort } from './script-steps.mjs';
import { heightFor, widthFor } from './shape.mjs';
import { BROWSERS, launch } from './drive-browser.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : fallback; };
const mpq = resolve(option('mpq') ?? join(here, '../../retail/D2/1.14d/data'));
const script = option('script');
const out = resolve(option('out') ?? 'drive-out');
const secs = Number(option('secs', 60));
const args = option('args', '');
const smooth = option('smooth', '0');
const audio = process.argv.includes('--audio');
const skipBootVideos = !process.argv.includes('--videos');
const lockstep = process.argv.includes('--lockstep');
const reference = option('ref') && resolve(option('ref'));
const gold = process.argv.includes('--gold');
const extras = ['stash', 'ladder', 'pandemonium', 'charms', 'terror'].filter((name) => process.argv.includes(`--${name}`));
const filter = option('loot') && resolve(option('loot'));
if (filter && (!existsSync(filter) || statSync(filter).size > 256 * 1024)) { console.error(`drive: --loot ${filter} is no file of 256 KB at most`); process.exit(2); }
if (!script) { console.error('drive: --script <file> is required'); process.exit(2); }
if (!existsSync(join(mpq, 'd2data.mpq'))) { console.error(`drive: no d2data.mpq in ${mpq}; name the archives' folder with --mpq`); process.exit(2); }
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
const kind = option('browser', 'chromium');
if (!BROWSERS.includes(kind)) { console.error(`drive: --browser is ${BROWSERS.join(' or ')}, not "${kind}"`); process.exit(2); }
for (const name of kind === 'firefox' ? ['browser-args', 'gputime'] : []) {
  if (process.argv.includes(`--${name}`)) { console.error(`drive: --${name} has no counterpart in Firefox`); process.exit(2); }
}

async function line(child, stream, pattern, ms) {
  let text = '';
  return new Promise((ok, bad) => {
    const timer = setTimeout(() => bad(new Error(`no "${pattern}" from ${child.spawnfile}: ${text.slice(-500)}`)), ms);
    child[stream].on('data', (d) => { text += d; const m = pattern.exec(text); if (m) { clearTimeout(timer); ok(m); } });
  });
}

const pixels = (file) => { const b = readFileSync(file); return b.subarray(b.readUInt32LE(10)); };
// The pixels that differ between two saved frames, or why they cannot be counted.
function differingPixels(one, other) {
  if (!existsSync(one) || !existsSync(other)) return 'missing in one run';
  const [a, b] = [pixels(one), pixels(other)];
  if (a.length !== b.length) return 'sizes differ';
  let differing = 0;
  const step = a.length % 4 || a.length === 800 * 600 * 3 || a.length === 640 * 480 * 3 ? 3 : 4;
  for (let i = 0; i + 2 < a.length; i += step) if (a[i] !== b[i] || a[i + 1] !== b[i + 1] || a[i + 2] !== b[i + 2]) differing++;
  return differing;
}

// One lockstep run against another: every presented frame's hashes, every shot, and the report the
// game wrote while comparing its state with the reference's log.
function compare(dir, ref) {
  const lines = (file) => (existsSync(file) ? readFileSync(file, 'utf8').split('\n').filter(Boolean) : []);
  const [a, b] = [lines(join(ref, 'frames.txt')), lines(join(dir, 'frames.txt'))];
  const n = Math.min(a.length, b.length);
  let differing = 0; let first = null;
  for (let i = 0; i < n; i++) if (a[i] !== b[i]) { differing++; first ??= { frame: i, reference: a[i], here: b[i] }; }
  const names = new Set([ref, dir].flatMap((d) => readdirSync(d).filter((f) => f.endsWith('.bmp'))));
  const shots = Object.fromEntries([...names].sort().map((f) => [f, differingPixels(join(ref, f), join(dir, f))]));
  const report = lines(join(dir, 'report.txt'));
  const summary = report.at(-1) ?? 'no report';
  return {
    frames: { reference: a.length, here: b.length, compared: n, differing, first },
    shots,
    records: summary,
    causes: report.filter((l) => l.startsWith('cause ')),
    same: a.length > 0 && a.length === b.length && !differing && Object.values(shots).every((d) => d === 0)
      && /^summary: (\d+) records, \1 compared, 0 differing, 0 beyond/.test(summary),
  };
}

async function run(ref) {
  const dir = join(out, 'wasm');
  rmSync(dir, { recursive: true, force: true }); mkdirSync(dir, { recursive: true });
  copyFileSync(script, join(dir, 'script.txt'));
  if (filter) copyFileSync(filter, join(dir, 'loot.filter'));
  // The browser's storage belongs to the port as well as the host, so a kept profile keeps its port,
  // in a file of its own: two profiles can run at once. One from before that file had 8131.
  const kept = option('profile');
  const portFile = kept && join(resolve(kept), 'd2-port');
  const port = Number(option('port', portFile && existsSync(portFile) ? readFileSync(portFile, 'utf8')
    : kept && existsSync(join(resolve(kept), 'Default')) ? 8131 : 20000 + Math.floor(Math.random() * 12000)));
  const url = option('url')?.replace(/\/*$/, '/');
  const server = url ? null : spawn(process.execPath, [join(here, 'serve.mjs'), '--mpq', mpq, '--out', dir, '--port', String(port),
    '--delay', option('mpq-delay', '0'), ...(option('game') ? ['--game', option('game')] : []),
    ...(option('tree') ? ['--build', option('tree')] : []),
    ...(option('backgrounds') ? ['--backgrounds', option('backgrounds')] : [])], { stdio: ['ignore', 'pipe', 'inherit'] });
  const profile = kept ? resolve(kept) : mkdtempSync(join(tmpdir(), 'd2-drive-'));
  mkdirSync(profile, { recursive: true });
  if (portFile) writeFileSync(portFile, String(port));
  const env = { ...process.env }; delete env.DISPLAY; delete env.WAYLAND_DISPLAY;
  if (lockstep) env.TZ = 'UTC';
  if (ref) copyFileSync(join(ref, 'state.d2rplay'), join(dir, 'reference.d2rplay'));
  // However the driver ends, a crash of its own or timeout(1) included, neither outlives it
  // (drive-browser.mjs sees to the browser).
  process.on('exit', () => { server?.kill(); });
  for (const signal of ['SIGINT', 'SIGTERM', 'SIGHUP']) process.once(signal, () => process.exit(1));
  const result = {};
  let page = null;
  try {
    if (server) await line(server, 'stdout', /http:\/\/\S+/, 10000);
    page = await launch(kind, { profile, env, gesture: !!option('gesture'), args: [
      ...(process.argv.includes('--gputime') ? ['--enable-webgpu-developer-features'] : []),  // unrounded times
      ...option('browser-args', '').split(' ').filter(Boolean)] });
    // The GPU process may still be starting: until it is up, no adapter is offered.
    await page.navigate(url ? `${url}healthz` : `http://localhost:${port}/web/present.mjs`);
    for (let i = 0; i < 20; i++) {
      await sleep(500);
      result.adapter = await page.evaluate('navigator.gpu?.requestAdapter().then((a) => a && `${a.info.vendor} ${a.info.architecture}`)').catch(() => null);
      if (result.adapter) break;
    }
    // A viewport that gives the canvas the game's size, so it is presented 1:1 and its pixels can be
    // checked. One row spare: at 600 the page's own arithmetic rounds the width down to 799.
    const wide = option('wide', '800');
    const tall = heightFor(option('tall', '600'));
    const shown = wide === 'fit' ? wide : widthFor(wide, 0, 0, tall);
    const [viewWidth, viewHeight] = option('view', `${shown}x${tall + 1}`).split('x').map(Number);
    const dpr = Number(option('dpr', 1));
    await page.viewport(viewWidth, viewHeight, dpr);
    let resizeAt = Number(option('full-screen', 0));
    let [hideAt, hideFor] = option('hide', '0:0').split(':').map(Number);
    // --registry <file>: the player's Registry.ini before the game starts (the storage is the origin's,
    // which the page still shows).
    if (option('registry')) {
      await page.evaluate(`(async () => {
        let at = await navigator.storage.getDirectory();
        for (const name of ${JSON.stringify([option('save', 'player'), 'Diablo II'])}) at = await at.getDirectoryHandle(name, { create: true });
        const file = await (await at.getFileHandle('Registry.ini', { create: true })).createWritable();
        await file.write(${JSON.stringify(readFileSync(option('registry'), 'utf8'))});
        await file.close();
      })()`);
    }
    const on = (option('on', '') || '').split(';').filter(Boolean).map((one) => {
      const [shot, ...rest] = one.split(':');
      return { shot, actions: rest.join(':').split('|') };
    });
    const seconds = (name) => (option(name, '') || '').split(',').filter(Boolean).map(Number);
    const screens = seconds('screen');
    const presses = (option('press', '') || '').split(';').filter(Boolean).map((p) => p.split(/[:,]/).map(Number));
    const query = new URLSearchParams({ script: '/out/script.txt', args, save: option('save', 'player'), wide, smooth,
      ...(option('clicks') !== undefined && { clicks: option('clicks') }), ...(option('hold') && { hold: option('hold') }),
      ...(option('enhance') && { enhance: option('enhance') }), ...(process.argv.includes('--gputime') && { gputime: '1' }),
      ...(process.argv.includes('--offscreen') && { offscreen: '1' }),  // for measuring: present.mjs
      ...Object.fromEntries(extras.map((name) => [name, '1'])),
      ...(tall > 600 && { tall: String(tall) }),
      ...(option('terror-clock') && { terrorclock: option('terror-clock') }),
      ...(gold && { gold: '1' }), ...(filter && { loot: '/out/loot.filter' }) });
    // --hold <tick> (with --smooth forced): each held frame is read back off the canvas.
    let held = 0;
    if (lockstep) query.set('lockstep', '1');
    if (ref) query.set('reference', '/out/reference.d2rplay');
    if (option('sound-jitter')) query.set('soundjitter', option('sound-jitter'));
    if (option('bink-frames')) query.set('binkframes', option('bink-frames'));
    if (skipBootVideos) query.set('bootvideos', '0');
    if (audio) {
      query.set('audio', '1');
      await page.preload(readFileSync(join(here, 'audiotap.js'), 'utf8'));
    }
    // --canvas-shots: at each "shot" of the script the canvas is read back too, as <name>.png.
    if (process.argv.includes('--canvas-shots')) {
      await page.preload(`window.d2canvas = {};
        const info = console.info.bind(console);
        console.info = (...all) => {
          info(...all);
          const name = /script \\d+ ms: shot \\/shots\\/(\\w+)\\.bmp/.exec(all[0])?.[1];
          if (name && window.d2?.presenter?.screen) d2.presenter.screen().then((body) => {
            const r = new FileReader(); r.onload = () => { d2canvas[name] = r.result.split(',')[1]; }; r.readAsDataURL(body);
          }, () => { /* the device went away under it */ });
        };`);
    }
    // --busy <ms>: the page's thread does nothing else for that long once a second.
    if (option('busy')) {
      await page.preload(`setInterval(() => { const t = performance.now(); while (performance.now() - t < ${Number(option('busy'))}); }, 1000);`);
    }
    const began = Date.now();
    if (process.argv.includes('--no-adapter')) await page.preload('navigator.gpu.requestAdapter = async () => null;');
    // A host's page takes no script from its address: the driver hands it one, and the player's
    // choice of view.
    if (url) await page.preload(`window.d2test = ${JSON.stringify({ args, script: readFileSync(script, 'utf8'), skipBootVideos, ...Object.fromEntries(extras.map((name) => [name, true])), terrorClock: option('terror-clock'), gold, loot: filter ? readFileSync(filter, 'utf8') : null })}; localStorage.setItem('d2wide', '${Number(wide)}'); localStorage.setItem('d2tall', '${tall}');`);
    // --d2s <file>: a character file, in the player's folder before the game starts. The game wants
    // it under the character's name, which the file carries at byte 20.
    if (option('d2s')) {
      const bytes = readFileSync(option('d2s'));
      const name = bytes.subarray(0x14, 0x24).toString('latin1').replace(/\0.*$/s, '');
      await page.evaluate(`(async () => {
        let d = await navigator.storage.getDirectory();
        for (const n of [${JSON.stringify(option('save', 'player'))}, 'Diablo II', 'Save']) d = await d.getDirectoryHandle(n, { create: true });
        const w = await (await d.getFileHandle(${JSON.stringify(`${name}.d2s`)}, { create: true })).createWritable();
        await w.write(Uint8Array.from(atob('${bytes.toString('base64')}'), (c) => c.charCodeAt(0)));
        await w.close();
      })()`);
    }
    await page.navigate(url ?? `http://localhost:${port}/web/?${query}`);
    let state = {};
    let lose = Number(option('lose', 0));
    // --gesture <secs>: the browser's own rule for sound, and a click on the page then. It reaches
    // the game too, so it is made in a corner.
    let gesture = option('gesture') ? Number(option('gesture')) * 1000 : Infinity;
    while (Date.now() - began < secs * 1000) {
      await sleep(500);
      if (lose && Date.now() - began >= lose * 1000) { await page.evaluate('d2.device.destroy()').catch(() => {}); lose = 0; }
      // Another tab in front hides the page as a player's would; closing it brings the page back.
      if (hideAt && Date.now() - began >= hideAt * 1000) {
        hideAt = 0;
        const uncover = await page.cover();
        await sleep(500);
        const seen = () => page.evaluate('({ state: document.visibilityState, frames: d2.presenter.stats.frames, refreshes: d2.presenter.where?.().refreshes })');
        const from = await seen();
        await sleep(hideFor * 1000);
        const to = await seen();
        if (from.state !== 'hidden') result.failure ??= `--hide: another tab in front did not hide the page in ${kind}`;
        await uncover();
        await sleep(2000);
        result.hidden = { from, to, after: await seen() };
      }
      if (resizeAt && Date.now() - began >= resizeAt * 1000) {
        resizeAt = 0;
        await page.viewport(1920, 1080, dpr);
        await page.evaluate('document.documentElement.requestFullscreen()', { userGesture: true });
      }
      while (on.length && await page.evaluate(`!!window.d2 && d2.log.some((l) => l.includes('shot /shots/${on[0].shot}.bmp'))`).catch(() => false)) {
        const { shot, actions } = on.shift();
        let pictures = 0;
        for (const action of actions) {
          const [verb, value = ''] = action.split('=');
          if (verb === 'resize') {
            const [width, height] = value.split('x').map(Number);
            await page.viewport(width, height, dpr);
          } else if (verb === 'unemulate') await page.clearViewport();
          else if (verb === 'button') {
            // One of the page's own buttons, pressed by the mouse: a player's gesture, which full screen needs.
            const [x, y] = await page.evaluate(`(() => { const r = document.getElementById(${JSON.stringify(value)}).getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; })()`);
            for (const type of ['move', 'down', 'up']) { await page.mouse(type, x, y); await sleep(150); }
          } else if (verb === 'move') {
            const [gx, gy] = value.split(',').map(Number);
            const at = await page.evaluate('(({ left, top, width, height }) => ({ left, top, width, height }))(document.getElementById("canvas").getBoundingClientRect())');
            await page.mouse('move', at.left + at.width / 2 + (gx - 400) * at.height / 600, at.top + gy * at.height / 600);
          } else if (verb === 'wait') await sleep(Number(value));
          else if (verb === 'screen') {
            // The canvas at its own size: a headless browser's screenshot leaves a WebGPU canvas out.
            const data = await Promise.race([page.evaluate(`d2.presenter.screen().then((body) => new Promise((ok) => {
              const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]); r.readAsDataURL(body); }))`), sleep(5000)]);
            const file = `on-${shot}-${++pictures}.png`;
            if (data) writeFileSync(join(dir, file), Buffer.from(data, 'base64')); else (result.unseen ??= []).push(file);
          } else if (verb === 'tap') {
            const [gx, gy] = value.split(',').map(Number);
            const at = await page.evaluate('(({ left, top, width, height }) => ({ left, top, width, height }))(document.getElementById("canvas").getBoundingClientRect())');
            const x = at.left + at.width / 2 + (gx - 400) * at.height / 600; const y = at.top + gy * at.height / 600;
            for (const type of ['move', 'down', 'up']) { await page.mouse(type, x, y); await sleep(150); }
          }
        }
        (result.on ??= []).push({ shot, ...await page.evaluate(`({ width: d2.width, window: innerWidth + 'x' + innerHeight,
          canvas: document.getElementById('canvas').width + 'x' + document.getElementById('canvas').height,
          memory: d2.module.wasmMemory.buffer.byteLength, atlas: d2.presenter.stats.atlas, full: !!document.fullscreenElement })`) });
      }
      if (Date.now() - began >= gesture) {
        gesture = Infinity;
        result.beforeGesture = await page.evaluate('d2.audio && d2.audio.context.state');
        for (const type of ['down', 'up']) await page.mouse(type, 2, 2);
      }
      // "end" in a script, or a verb that failed, ends the run without waiting out --secs. A script's
      // "exit" ends the game's thread without the page hearing of it: the log says so.
      state = await page.evaluate('window.d2 ? { exited: d2.exited, failure: d2.failure, over: (d2.log || []).some((l) => /script: (END|FAIL)/.test(l)), failed: (d2.log || []).some((l) => /script: FAIL/.test(l)), ended: (d2.log || []).some((l) => /script \\d+ ms: exit/.test(l)) } : {}').catch(() => ({}));
      if (state.failure || state.ended || state.exited !== null && state.exited !== undefined) break;
      while (presses.length && Date.now() - began >= presses[0][0] * 1000) {
        const [at, x, y] = presses.shift();
        // <second>:Escape is that key, pressed on the page as a person presses it.
        if (y === undefined) {
          for (const type of ['down', 'up']) { await page.key(type, 'Escape'); await sleep(120); }
          (result.presses ??= []).push({ at, key: 'Escape' });
          continue;
        }
        const on = await page.evaluate(`addEventListener('pointerdown', (e) => { d2.pressed = [e.target.id, e.offsetX, e.offsetY]; }, { capture: true, once: true }); document.elementFromPoint(${x}, ${y})?.id`);
        for (const type of ['move', 'down', 'up']) { await page.mouse(type, x, y); await sleep(120); }
        (result.presses ??= []).push({ at, on, came: await page.evaluate('d2.pressed') });
      }
      while (screens.length && Date.now() - began >= screens[0] * 1000) {
        const file = `screen-${screens.shift()}.png`;
        const saved = await Promise.race([page.evaluate(`d2.presenter.screen().then((body) => new Promise((ok) => {
          const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]); r.readAsDataURL(body); }))`), sleep(5000)]);
        if (saved) writeFileSync(join(dir, file), Buffer.from(saved, 'base64')); else (result.unseen ??= []).push(file);
      }
      while (option('hold') && held < await page.evaluate("(d2?.log || []).filter((l) => l.startsWith('smooth: held')).length")) {
        await sleep(1000);
        const saved = await Promise.race([page.evaluate(`d2.presenter.screen().then((body) => new Promise((ok) => {
          const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]); r.readAsDataURL(body); }))`), sleep(2000)]);
        if (saved) writeFileSync(join(dir, `held-${held}.png`), Buffer.from(saved, 'base64')); else (result.unseen ??= []).push(`held-${held}.png`);
        held++;
      }
      // A lockstep run ends at the script's "exit", a frame of its own: ending at "end" would end it
      // when this loop happened to look. A failed step leaves no "exit" to wait for.
      if (state.over && (!lockstep || state.failed)) { await sleep(1500); break; }
    }
    result.seconds = (Date.now() - began) / 1000;
    if (state.ended) await sleep(1000);
    if (state.exited === null && !state.failure && !state.ended) {
      const asked = Date.now();
      const patience = Number(option('patience', 5));
      const v = await Promise.race([page.evaluate('d2.presenter.verify().then((v) => ({ differing: v.differing, colours: v.colours, width: v.width, height: v.height, canvas: v.canvas, canvasDiffering: v.canvasDiffering, notCompared: v.notCompared }))'), sleep(patience * 1000)])
        .catch(() => null);  // a lost device: "status" says what the player reads
      if (v) result.gpu = { ...v, ms: Date.now() - asked };
      else {
        result.failure = `The game stopped drawing: no new frame within ${patience} s`;
        // What did move: the game's frames, the page's display refreshes, or only the read back.
        const where = () => Promise.race([page.evaluate('d2.presenter.where()'), sleep(5000).then(() => 'the page did not answer in 5 s')]);
        const stall = result.stall = { after5s: await where(), threads: await page.threadStacks() };
        await sleep(10000);
        stall.after15s = await where();
        stall.threadsLater = await page.threadStacks();
        stall.gameThread = [stall.threads, stall.threadsLater].map((all) => all.find((s) => s.includes('_main_thread')) ?? 'asleep in a wait');
        // Frames from the game between the samples: it did not stop, the page is behind. Still a failure.
        if (stall.after15s.presented > stall.after5s.presented) {
          result.failure = `The page is starved: verify() had no new frame within ${patience} s while the game presented ${stall.after15s.presented - stall.after5s.presented} frames and the page had ${stall.after15s.refreshes - stall.after5s.refreshes} animation frames`;
        }
      }
    }
    const stopped = result.failure;
    // --keep-saves: the characters and stashes the game wrote, and what a save left half done, into <out>/<build>.
    if (process.argv.includes('--keep-saves')) {
      const saves = await page.evaluate(`(async () => {
        let d = await navigator.storage.getDirectory();
        for (const n of [${JSON.stringify(option('save', 'player'))}, 'Diablo II', 'Save']) d = await d.getDirectoryHandle(n, { create: true });
        const found = [];
        for await (const [name, handle] of d.entries()) {
          if (handle.kind !== 'file' || !/\\.(d2s|d2x|sss|new|staged|json)$/i.test(name)) continue;
          let text = '';
          for (const b of new Uint8Array(await (await handle.getFile()).arrayBuffer())) text += String.fromCharCode(b);
          found.push([name, btoa(text)]);
        }
        return found;
      })()`);
      for (const [name, data] of saves) writeFileSync(join(dir, name), Buffer.from(data, 'base64'));
    }
    result.status = await page.evaluate('document.getElementById("status")?.textContent');  // what the player reads
    Object.assign(result, await page.evaluate('({ exited: d2.exited, failure: d2.failure, messages: d2.messages, stats: d2.presenter && d2.presenter.stats, log: d2.log, sound: d2.audio && { state: d2.audio.context.state, underruns: d2.audio.underruns() } })'));
    result.failure ??= stopped;
    for (const [name, data] of Object.entries(await page.evaluate('window.d2canvas ?? {}'))) {
      writeFileSync(join(dir, `${name}.png`), Buffer.from(data, 'base64'));
    }
    result.shots = await page.evaluate(`d2.module ? d2.module.FS.readdir('/shots').filter((n) => /\\.(bmp|wav|txt|d2rplay)$/.test(n)) : []`);
    for (const n of result.shots) {
      const data = await page.evaluate(`new Promise((ok) => { const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]);
        r.readAsDataURL(new Blob([d2.module.FS.readFile('/shots/${n}')])); })`);
      writeFileSync(join(dir, n), Buffer.from(data, 'base64'));
    }
    // --saves: the characters saved, as files, for a server to be given. Asked for only: reading the
    // save mount needs threads that a game which has quit no longer has, and may never answer.
    if (process.argv.includes('--saves')) {
      const folder = `/save/${option('save', 'player')}/Diablo II/Save`;
      const saved = await Promise.race([page.evaluate(`Promise.all(d2.module.FS.readdir('${folder}').filter((n) => /\\.d2s$/.test(n))
        .map((n) => new Promise((ok) => { const r = new FileReader(); r.onload = () => ok([n, r.result.split(',')[1]]);
          r.readAsDataURL(new Blob([d2.module.FS.readFile('${folder}/' + n)])); })))`), sleep(10000)]);
      if (!saved) result.failure ??= 'The saves could not be read within 10 s';
      for (const [n, data] of saved ?? []) writeFileSync(join(dir, n), Buffer.from(data, 'base64'));
    }
    if (audio) result.audio = await page.evaluate('d2audio.put()');
    // --lose is only a check of the recovery if the page says it lost its device.
    if (option('lose')) {
      result.lost = page.warnings().filter((w) => w.includes('device was lost'));
    }
    result.errors = page.errors();
  } catch (error) { result.failure ??= String(error.stack); } finally {
    await page?.close(); server?.kill();
    await sleep(300);
    if (!kept) rmSync(profile, { recursive: true, force: true, maxRetries: 5, retryDelay: 200 });
  }
  writeFileSync(join(dir, 'log.txt'), (result.log ?? []).join('\n'));
  result.failure ??= (result.log ?? []).find((l) => l.includes('script: FAIL'));
  // Without an adapter the game never starts, and the page's word on that is the result.
  if (!process.argv.includes('--no-adapter')) result.failure ??= cutShort(readFileSync(script, 'utf8'), result.log ?? []);
  // The pictures the script asked for and did not get.
  const untaken = (result.log ?? []).map((l) => /script \d+ ms: shot \/shots\/(\S+)/.exec(l)?.[1]).filter((n) => n && !result.shots?.includes(n));
  if (untaken.length) result.untaken = untaken;
  result.pass = !result.failure && !result.unseen && !result.untaken && !result.errors?.length && !result.stats?.errors?.length && !(result.gpu?.differing > 0);
  return result;
}

// --build, from before the browser build was the only one, is accepted and ignored.
const result = await run(reference);
const results = [result];
if (lockstep && reference) {
  const c = compare(join(out, 'wasm'), reference);
  results.push({ against: reference, ...c, pass: c.same });
}
if (result.log) result.log = result.log.slice(-Number(option('tail', 12)));
console.log(JSON.stringify(results, null, 1));
process.exit(results.every((r) => r.pass) ? 0 : 1);
