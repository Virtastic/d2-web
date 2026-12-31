#!/usr/bin/env node
// Times the game as a player on another machine meets it: host.mjs behind a slow link
// (slowlink.mjs), a headless Chromium, and input given when each screen is up and not at fixed
// times. No window is opened.
//
//   node web/linktime.mjs --mpq <folder> --out <folder> [--build build-wasm] [--rtt 50] [--mbit 50]
//     [--visits 2] [--play] [--port 8150] [--kills 3] [--args "-seed 1234"] [--invited]
//     [--d2s <file>] [--then <lines>] [--trace] [--most <MB>]
//
// --d2s puts a saved character in the browser first, and the game takes it instead of making one.
// --then appends the file's script lines ("+<ms> travel 2") once in the camp; its last is
// "shot /shots/done.bmp". For each area arrived at: the longest wait for a read since the one before.
// --trace writes visit<n>/trace.json, every read and arrival, for web/warm-list.mjs --areas.
// --most holds the reader to that many megabytes of blocks in memory.
//
// --invited closes the server to all but an invitation of this run, so every request is checked.
// Reports, for each visit: seconds from navigation to the title screen, the main menu and the
// camp, with the archive requests and megabytes of each stretch, and every stop of the game's
// frames over 250 ms after the camp. The second visit keeps the browser's storage and cache.
// --play walks the camp, opens panels, walks to the Blood Moor and fights: it needs a build with
// the state-aware script verbs (waitfor, travel, kill).
import { spawn } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { invite } from './access.mjs';
import { startLink } from './slowlink.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : fallback; };
const mpq = resolve(option('mpq', join(here, '../../retail/D2/1.14d/data')));
const out = resolve(option('out', 'linktime-out'));
const build = resolve(here, '..', option('build', 'build-wasm'));
const rtt = Number(option('rtt', 50));
const mbit = Number(option('mbit', 50));
const port = Number(option('port', 8150));
const visits = Number(option('visits', 2));
const play = process.argv.includes('--play');
const kills = Number(option('kills', 3));
const limit = Number(option('limit', 600)) * 1000;
const STOP_MS = 250;
const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });

async function cdp(url) {
  const ws = new WebSocket(url);
  await new Promise((ok, bad) => { ws.onopen = ok; ws.onerror = () => bad(new Error('cannot reach Chromium')); });
  let id = 0; const waiting = new Map(); const events = [];
  ws.onmessage = ({ data }) => {
    const m = JSON.parse(data);
    if (m.id) { const w = waiting.get(m.id); waiting.delete(m.id); if (m.error) w.bad(new Error(m.error.message)); else w.ok(m.result); } else events.push(m);
  };
  const send = (method, params = {}) => new Promise((ok, bad) => { waiting.set(++id, { ok, bad }); ws.send(JSON.stringify({ id, method, params })); });
  const evaluate = async (expression) => {
    const r = await send('Runtime.evaluate', { expression, awaitPromise: true, returnByValue: true });
    if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description ?? r.exceptionDetails.text);
    return r.result.value;
  };
  return { send, evaluate, events, close: () => ws.close() };
}

async function line(child, stream, pattern, ms) {
  let text = '';
  return new Promise((ok, bad) => {
    const timer = setTimeout(() => bad(new Error(`no "${pattern}" from ${child.spawnfile}: ${text.slice(-500)}`)), ms);
    child[stream].on('data', (d) => { text += d; const m = pattern.exec(text); if (m) { clearTimeout(timer); ok(m); } });
  });
}

// Runs in the page: watches the frames the game presents and says which screen the newest one is.
function probe(wanted) {
  window.d2link = { frames: [], reads: [], trace: [], arrivals: [], held: null };
  // The archive reads that waited: { end (ms since 1970), ms, file }, from the backend's thread.
  new BroadcastChannel('d2-reads').onmessage = (e) => d2link.reads.push(e.data);
  // The areas the player arrives in, as the game tells the reader; and what the reader reads and holds.
  const now = () => performance.timeOrigin + performance.now();
  new BroadcastChannel('d2-area').onmessage = (e) => d2link.arrivals.push({ at: now(), level: e.data });
  const trace = new BroadcastChannel('d2-trace');
  trace.onmessage = ({ data }) => {
    if (data.file === undefined) d2link.held = data; else if (wanted.trace) d2link.trace.push({ at: now(), ...data });
  };
  // Asked until the reader is there to hear.
  const ask = setInterval(() => {
    trace.postMessage({ trace: true, most: wanted.most });
    if (d2link.held || d2link.trace.length) clearInterval(ask);
  }, 200);
  let seen = 0;
  // The game's frames: the software renderer's taken ones, or the GPU scene's.
  const tick = () => {
    requestAnimationFrame(tick);
    const stats = window.d2?.presenter?.stats;
    const n = stats ? stats.frames ?? stats.taken : 0;
    if (n === seen) return;
    seen = n;
    d2link.frames.push(performance.now());
  };
  requestAnimationFrame(tick);

  // What the canvas shows, read back from the GPU in the task that drew it, whichever renderer did:
  // headless Chromium photographs a WebGPU canvas blank.
  let device = null; let texture = null; let busy = false; let picture = null;
  const request = GPUAdapter.prototype.requestDevice;
  GPUAdapter.prototype.requestDevice = async function (...args) { device = await request.apply(this, args); return device; };
  const current = GPUCanvasContext.prototype.getCurrentTexture;
  GPUCanvasContext.prototype.getCurrentTexture = function () { texture = current.call(this); return texture; };
  // The copy goes at the end of the encoder that drew the canvas; it is mapped once submitted.
  const ROW = Math.ceil(800 * 4 / 256) * 256;
  let out = null; let red = 0;
  const finish = GPUCommandEncoder.prototype.finish;
  GPUCommandEncoder.prototype.finish = function (...args) {
    const shown = texture; texture = null;
    if (shown && !busy && device && shown.width === 800 && shown.height === 600) {
      busy = true;
      red = shown.format.startsWith('bgra') ? 2 : 0;
      out = device.createBuffer({ size: ROW * 600, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      this.copyTextureToBuffer({ texture: shown }, { buffer: out, bytesPerRow: ROW }, [800, 600]);
    }
    return finish.apply(this, args);
  };
  const submit = GPUQueue.prototype.submit;
  GPUQueue.prototype.submit = function (buffers) {
    submit.call(this, buffers);
    const copy = out; out = null;
    copy?.mapAsync(GPUMapMode.READ).then(() => {
      const mapped = new Uint8Array(copy.getMappedRange());
      picture = new Uint8Array(800 * 600 * 4);
      for (let y = 0; y < 600; y++) picture.set(mapped.subarray(y * ROW, y * ROW + 800 * 4), y * 800 * 4);
      if (red) for (let i = 0; i < picture.length; i += 4) { const b = picture[i]; picture[i] = picture[i + 2]; picture[i + 2] = b; }
      for (let i = 3; i < picture.length; i += 4) picture[i] = 255;
      copy.destroy();
      setTimeout(() => { busy = false; }, 200);
    });
  };

  // The picture the screen is judged by, for a run that failed.
  d2link.picture = () => {
    if (!picture) return null;
    const sheet = new OffscreenCanvas(800, 600);
    sheet.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(picture), 800, 600), 0, 0);
    return sheet.convertToBlob().then((body) => new Promise((ok) => {
      const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]); r.readAsDataURL(body);
    }));
  };

  d2link.screen = () => {
    if (!picture) return 'loading';
    // The share of a rectangle's pixels that answer to a test of their colour.
    const share = (x0, y0, x1, y1, is) => {
      let hit = 0; let all = 0;
      for (let y = y0; y < y1; y += 2) {
        for (let x = x0; x < x1; x += 2) {
          const i = (y * 800 + x) * 4;
          all++; if (is(picture[i], picture[i + 1], picture[i + 2])) hit++;
        }
      }
      return hit / all;
    };
    const red = (r, g, b) => r > 60 && g < r * 0.4 && b < r * 0.4;
    const blue = (r, g, b) => b > 60 && r < b * 0.6 && g < b * 0.6;
    const stone = (r, g, b) => r > 55 && Math.abs(r - g) < 14 && Math.abs(g - b) < 14;
    const gold = (r, g, b) => r > 90 && g > 70 && b < g * 0.85;
    const lit = (r, g, b) => r + g + b > 30;
    if (share(30, 525, 110, 590, red) > 0.3 && share(690, 525, 770, 590, blue) > 0.3) return 'ingame';
    // The main menu's Single Player button. Its logo is as gold as the class screen's heading.
    if (share(290, 292, 510, 320, stone) > 0.35) return 'menu';
    const exit = share(45, 545, 145, 568, stone) > 0.2;
    const ok = share(640, 545, 750, 568, stone) > 0.2;
    // Select Hero Class, with the name box and OK once a class is picked.
    if (exit && share(280, 28, 520, 48, gold) > 0.08) return ok ? 'classnamed' : 'class';
    if (exit && ok) return 'select';
    if (share(0, 0, 800, 600, lit) > 0.3) return 'title';
    return 'black';
  };
}

async function visit(number, profile, link) {
  const dir = join(out, `visit${number}`);
  mkdirSync(dir, { recursive: true });
  link.requests.length = 0;
  const env = { ...process.env }; delete env.DISPLAY; delete env.WAYLAND_DISPLAY;
  const browser = spawn(process.env.CHROMIUM ?? 'chromium', ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${profile}`,
    '--no-first-run', '--enable-unsafe-webgpu', '--enable-features=Vulkan', '--use-angle=vulkan', '--ignore-gpu-blocklist',
    '--disable-vulkan-surface', '--autoplay-policy=no-user-gesture-required', '--mute-audio', '--window-size=800,600', 'about:blank'],
  { env, stdio: ['ignore', 'ignore', 'pipe'] });
  const result = { visit: number };
  let page = null;
  try {
    const [, debug] = await line(browser, 'stderr', /DevTools listening on ws:\/\/([^/\s]+)/, 30000);
    const target = (await (await fetch(`http://${debug}/json/list`)).json()).find((t) => t.type === 'page');
    page = await cdp(target.webSocketDebuggerUrl);
    await page.send('Runtime.enable'); await page.send('Log.enable'); await page.send('Page.enable');
    const url = `http://localhost:${link.port}/`;
    await page.send('Page.navigate', { url: `${url}healthz` });
    for (let i = 0; i < 40; i++) {
      await sleep(500);
      if (await page.evaluate('navigator.gpu?.requestAdapter().then((a) => !!a)').catch(() => false)) break;
    }
    // The first visit opens its invitation; the second has the cookie the browser kept.
    if (code && number === 1) {
      const status = await page.evaluate(`fetch('invite', { method: 'POST', body: '${code}' }).then((r) => r.status)`);
      if (status !== 204) throw new Error(`the invitation was answered ${status}`);
    }
    link.requests.length = 0;
    await page.send('Emulation.setDeviceMetricsOverride', { width: 800, height: 601, deviceScaleFactor: 1, mobile: false });
    await page.send('Page.addScriptToEvaluateOnNewDocument', {
      source: `window.d2test = ${JSON.stringify({ args: option('args', '-seed 1234'), script:'# driven by linktime.mjs\n' })}; (${probe})(${JSON.stringify({ trace: process.argv.includes('--trace'), most: Number(option('most', 0)) * 1024 * 1024 })});`,
    });
    if (option('d2s') && number === 1) {
      const bytes = readFileSync(option('d2s'));
      const name = bytes.subarray(0x14, 0x24).toString('latin1').replace(/\0.*$/s, '');  // the character's
      await page.evaluate(`(async () => {
        let d = await navigator.storage.getDirectory();
        for (const n of ['player', 'Diablo II', 'Save']) d = await d.getDirectoryHandle(n, { create: true });
        const w = await (await d.getFileHandle(${JSON.stringify(`${name}.d2s`)}, { create: true })).createWritable();
        await w.write(Uint8Array.from(atob('${bytes.toString('base64')}'), (c) => c.charCodeAt(0)));
        await w.close();
      })()`);
    }
    const began = performance.now();
    await page.send('Page.navigate', { url });
    const now = () => (performance.now() - began) / 1000;
    const screen = () => page.evaluate('window.d2link?.screen() ?? "loading"').catch(() => 'loading');
    const failure = () => page.evaluate('window.d2 ? d2.failure ?? (d2.exited === null ? null : `exited ${d2.exited}`) : null').catch(() => null);
    // Lines appended to the script: each runs that long after the game reads it.
    const script = (lines) => page.evaluate(`(() => { const FS = d2.module.FS; const text = FS.readFile('/script.txt', { encoding: 'utf8' });
      FS.writeFile('/script.txt', new TextEncoder().encode(text + ${JSON.stringify(`${lines.join('\n')}\n`)})); })()`);
    const press = (x, y) => [`+0 move ${x} ${y}`, `+100 down ${x} ${y}`, `+250 up ${x} ${y}`];
    // Waits for one of the screens; every `again` ms it repeats the input that asks for it.
    const until = async (wanted, input, again = 2000) => {
      let last = -Infinity;
      for (;;) {
        const at = await screen();
        if (wanted.includes(at)) return at;
        const broke = await failure();
        if (broke) throw new Error(broke);
        if (performance.now() - began > limit) throw new Error(`no ${wanted} screen within ${limit / 1000} s: it shows ${at}`);
        if (input && at !== 'loading' && performance.now() - last > again) { await script(input()); last = performance.now(); }
        await sleep(100);
      }
    };
    const stretches = {};
    const stretch = (name) => { stretches[name] = now(); };
    await until(['title', 'menu']); stretch('title');
    await until(['menu'], () => press(780, 20), 3000); stretch('menu');
    // A repeated click that lands late on the class screen picks a class by itself, and the list of
    // characters has a name in gold where that screen has its heading: both look 'classnamed'.
    const first = await until(['class', 'select', 'classnamed'], () => press(400, 306), 6000);
    result.savedCharacter = (number > 1 || Boolean(option('d2s'))) && first !== 'class';  // one that is there already
    // Under load a key or a click can find its screen not ready: the whole of it is given again,
    // the name box emptied first.
    const named = () => [...press(402, 250), ...Array.from({ length: 15 }, (_, i) => `+${600 + i * 40} key Backspace`),
      '+1600 type Linkbarb', '+2200 move 698 554', '+2300 down 698 554', '+2450 up 698 554'];
    await until(['ingame'], () => (result.savedCharacter ? press(698, 554) : named()), 8000); stretch('camp');
    const campAt = await page.evaluate('performance.now()');

    if (play) {
      // Walk across the camp, open the panels, walk out to the Blood Moor, fight.
      const walk = (x, y, ms) => [`+200 down ${x} ${y}`, `+${200 + ms} up ${x} ${y}`];
      const steps = [...walk(640, 420, 1500), ...walk(160, 420, 3000).map((l) => l.replace(/^\+(\d+)/, (_, n) => `+${Number(n) + 2000}`))];
      let at = 7000;
      for (const key of ['I', 'I', 'C', 'C', 'T', 'T', 'Q', 'Q', 'Tab', 'Tab', 'Escape', 'Escape']) {
        steps.push(`+${at} key ${key}`); at += 700;
      }
      steps.push(`+${at} shot /shots/camp.bmp`, `+${at + 500} timeout 300`, `+${at + 600} travel 2`, `+${at + 700} shot /shots/moor.bmp`,
        `+${at + 800} kill ${kills}`, `+${at + 900} shot /shots/fought.bmp`, `+${at + 1500} shot /shots/done.bmp`);
      await script(steps);
      for (;;) {
        await sleep(500);
        const broke = await failure();
        if (broke) throw new Error(broke);
        if (await page.evaluate("d2.module.FS.analyzePath('/shots/done.bmp').exists || d2.module.FS.analyzePath('/shots/fail.bmp').exists")) break;
        if (performance.now() - began > limit) { result.playTimedOut = true; break; }
      }
    } else if (option('then')) {
      await script(readFileSync(option('then'), 'utf8').split('\n').filter(Boolean));
      for (;;) {
        await sleep(500);
        const broke = await failure();
        if (broke) throw new Error(broke);
        if (await page.evaluate("d2.module.FS.analyzePath('/shots/done.bmp').exists || d2.module.FS.analyzePath('/shots/fail.bmp').exists")) break;
        if (performance.now() - began > limit) { result.playTimedOut = true; break; }
      }
    } else {
      await sleep(8000);
    }
    stretch('end');
    const { trace, arrivals, held, reads: waits } = await page.evaluate('({ trace: d2link.trace, arrivals: d2link.arrivals, held: d2link.held, reads: d2link.reads })');
    if (process.argv.includes('--trace')) writeFileSync(join(dir, 'trace.json'), JSON.stringify({ trace, arrivals }));
    result.held = held;
    // The longest read a thread stood for while the area was come to: from 3 s after the arrival
    // before to 3 s after this one.
    let since = 0;
    result.areas = arrivals.map(({ at, level }) => {
      const mine = waits.filter((r) => r.end > since && r.end <= at + 3000);
      since = at + 3000;
      return { level, longestWaitMs: Math.round(Math.max(0, ...mine.map((r) => r.ms))), waitedMs: Math.round(mine.reduce((a, r) => a + r.ms, 0)), waits: mine.filter((r) => r.ms > 50).length };
    });

    result.seconds = { title: stretches.title, menu: stretches.menu, camp: stretches.camp };
    result.traffic = {};
    let from = 0;
    for (const name of ['title', 'menu', 'camp', 'end']) {
      const mine = link.requests.filter((r) => r.at - began >= from * 1000 && r.at - began < stretches[name] * 1000 && r.path.startsWith('/mpq/'));
      result.traffic[name] = { requests: mine.length, mb: +(mine.reduce((a, r) => a + r.bytes, 0) / 1e6).toFixed(1) };
      from = stretches[name];
    }
    const frames = await page.evaluate('d2link.frames');
    const origin = await page.evaluate('performance.now()');
    const pageBegan = (performance.now() - began) - origin;  // added to a page time: ms since navigation
    result.stops = [];
    for (let i = 1; i < frames.length; i++) {
      const gap = frames[i] - frames[i - 1];
      if (frames[i - 1] >= campAt && gap > STOP_MS) {
        const a = frames[i - 1] + pageBegan; const b = frames[i] + pageBegan;
        result.stops.push({ at: +(a / 1000).toFixed(1), ms: Math.round(gap), requests: link.requests.filter((r) => r.at - began >= a - rtt && r.at - began <= b).length });
      }
    }
    // Stops from the reads themselves, which a starved GPU cannot fake: reads that follow one
    // another within a frame of the game (40 ms) hold it as one.
    const campTime = await page.evaluate(`performance.timeOrigin + ${campAt}`);
    const beganTime = (await page.evaluate('Date.now()')) - (performance.now() - began);
    const reads = (await page.evaluate('d2link.reads')).sort((a, b) => (a.end - a.ms) - (b.end - b.ms));
    const bursts = [];
    for (const r of reads) {
      const start = r.end - r.ms; const last = bursts[bursts.length - 1];
      if (last && start - last.end < 40) {
        last.waited += Math.max(0, r.end - Math.max(start, last.end)); last.end = Math.max(last.end, r.end); last.reads++;
      } else bursts.push({ start, end: r.end, waited: r.ms, reads: 1 });
    }
    const sum = (list) => Math.round(list.reduce((a, b) => a + b.waited, 0));
    const after = bursts.filter((b) => b.start >= campTime);
    result.reads = {
      waitedBeforeCampMs: sum(bursts.filter((b) => b.start < campTime)), waitedAfterCampMs: sum(after),
      longestAfterCampMs: Math.round(Math.max(0, ...after.map((b) => b.waited))),
      over250AfterCamp: after.filter((b) => b.waited > STOP_MS).map((b) => ({ at: +((b.start - beganTime) / 1000).toFixed(1), ms: Math.round(b.waited), reads: b.reads })),
    };
    result.framesAfterCamp =frames.filter((t) => t >= campAt).length;
    result.longestStop = Math.round(Math.max(0, ...frames.slice(1).map((t, i) => (frames[i] >= campAt ? t - frames[i] : 0))));
    const v = await Promise.race([page.evaluate('d2.presenter.verify().then((v) => v.differing)'), sleep(8000)]);
    result.gpuDiffering = v ?? 'no frame';
    result.shots = await page.evaluate("d2.module.FS.readdir('/shots').filter((n) => n.endsWith('.bmp'))");
    for (const n of result.shots) {
      const data = await page.evaluate(`new Promise((ok) => { const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]);
        r.readAsDataURL(new Blob([d2.module.FS.readFile('/shots/${n}')])); })`);
      writeFileSync(join(dir, n), Buffer.from(data, 'base64'));
    }
    writeFileSync(join(dir, 'log.txt'), (await page.evaluate('d2.log.join("\\n")')));
    result.scriptFailed = await page.evaluate("d2.log.filter((l) => l.startsWith('script: FAIL'))");
    result.errors = page.events.flatMap((e) => {
      if (e.method === 'Runtime.exceptionThrown') return [e.params.exceptionDetails.exception?.description ?? e.params.exceptionDetails.text];
      if (e.method === 'Runtime.consoleAPICalled' && e.params.type === 'error') return [e.params.args.map((a) => a.description ?? a.value).join(' ')];
      if (e.method === 'Log.entryAdded' && e.params.entry.level === 'error') return [`${e.params.entry.text} ${e.params.entry.url ?? ''}`];
      return [];
    });
    writeFileSync(join(dir, 'requests.txt'), link.requests.map((r) => `${((r.at - began) / 1000).toFixed(3)} ${r.method} ${r.path.replace(/^\/mpq\/\w+\//, '')} ${r.range}`).join('\n'));
    // A closed browser has written its cache out; a killed one may not have.
    await Promise.race([page.send('Browser.close').catch(() => {}), sleep(5000)]);
    await sleep(1500);
  } catch (error) {
    result.failure = String(error.stack);
    const state = await page?.evaluate('JSON.stringify({ stats: d2.presenter?.stats, failure: d2.failure, messages: d2.messages, log: d2.log.slice(-30), reads: d2link.reads.length })').catch(() => null);
    if (state) writeFileSync(join(dir, 'failed.json'), state);
    const seen = await Promise.race([page?.evaluate('d2link.picture()').catch(() => null), sleep(8000)]);
    if (seen) writeFileSync(join(dir, 'failed.png'), Buffer.from(seen, 'base64'));
  } finally {
    page?.close(); browser.kill();
    await sleep(500);
  }
  return result;
}

mkdirSync(out, { recursive: true });
const access = process.argv.includes('--invited') ? mkdtempSync(join(tmpdir(), 'd2-link-access-')) : null;
const code = access && invite(access, 'linktime');
const host = spawn(process.execPath, [join(here, 'host.mjs')], { stdio: ['ignore', 'pipe', 'inherit'],
  env: { ...process.env, D2_DATA: mpq, D2_BUILD: build, D2_PORT: String(port + 1),
    D2_ACCESS: access ? 'invited' : 'open', ...(access && { D2_ACCESS_DIR: access }) } });
// A run that is stopped from outside takes its server with it.
process.on('exit', () => { host.kill(); if (access) rmSync(access, { recursive: true, force: true }); });
for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => process.exit(1));
const requests = [];
const link = await startLink({ to: port + 1, port, rtt, mbit,
  onRequest: (method, path, range) => {
    const [a, b] = range.split('-').map(Number);
    requests.push({ at: performance.now(), method, path: path.replace(/\/+/g, '/'), range, bytes: method === 'GET' && range && b >= a ? b - a + 1 : 0 });
  } });
link.requests = requests;
const profile = mkdtempSync(join(tmpdir(), 'd2-link-'));
const results = [];
try {
  await line(host, 'stdout', /listening on/, 60000);
  for (let n = 1; n <= visits; n++) results.push(await visit(n, profile, link));
} finally {
  link.close(); host.kill();
  rmSync(profile, { recursive: true, force: true, maxRetries: 5, retryDelay: 200 });
}
console.log(JSON.stringify({ rtt, mbit, build, results }, null, 1));
writeFileSync(join(out, 'result.json'), JSON.stringify({ rtt, mbit, build, results }, null, 1));
process.exit(results.every((r) => !r.failure) ? 0 : 1);
