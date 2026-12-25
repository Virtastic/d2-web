// Starts the game: what the browser needs first, then the wasm build with its archives and saves
// mounted.
//
// Served by host.mjs, the page's settings are in its <meta name="d2-config">. Served by serve.mjs
// (development) there are none, and the address may carry, for tests, and only when the page is on
// this machine (a link must not drive somebody's game):
//   ?args=-seed%201       the game's command line, after the default
//   ?script=<url>         a D2_POSIX_SCRIPT file (Win32Posix/UserScript.cpp) of this page's origin
//   ?save=<name>          another player's folder in the browser's storage, for a clean start
//   ?wide=<width>|fit     the wide view: 1068 is 16:9, "fit" (the default) the browser window's
//                         shape, 800 the original's 4:3
//   ?lockstep=1          the lockstep clock (Win32Posix/Win32PosixLockstep.h); the run's frame
//                         hashes, state log and report land in /shots
//   ?reference=<url>      a lockstep state log of another run, to compare this one with
//   ?enhance=<names>      enhancements in place of the player's kept choice (enhance.mjs): original,
//                         sharp, enhanced, upscale, sharpen=0.4, x2, x3, bloom=0.5, crt, ...
//   ?gputime              the GPU passes are timed (d2.presenter.stats.passes)
//   ?door                 the player's own files are asked for first, as with host.mjs's D2_ASSETS=own
// Either way, ?smooth=0 draws one frame a game tick (25 a second), as the original does.
// A test driver may set window.d2test = { args, script, skipBootVideos } before the page loads.
// skipBootVideos, or ?bootvideos=0, leaves out the videos before the main menu, for scripts that
// click the menu at fixed times.
import { createAudio } from './audio.mjs';
import { createPresenter } from './present.mjs';
import { createRenderer } from './renderer.mjs';
import { chooseVersion, setUpSaves } from './saves.mjs';
import { serverSaves, takeLink } from './saves-sync.mjs';
import { setUpEnhancements } from './enhance-menu.mjs';
import { settle, widthFor } from './shape.mjs';

const ARCHIVES = ['d2char.mpq', 'd2data.mpq', 'd2exp.mpq', 'd2music.mpq', 'd2sfx.mpq', 'd2speech.mpq', 'd2video.mpq',
  'd2xmusic.mpq', 'd2xtalk.mpq', 'd2xvideo.mpq', 'patch_d2.mpq'];
// The pictures D2Client/UI/WideArt.cpp draws around the panels and the bottom bar.
const WIDE_ART = ['D2MRStoneBack', 'D2MRFancyVerticalBar', 'D2MRFancyHorizontalBar', 'D2MRFancyPanelInvertLeft',
  'D2MRFancyPanelInvertRight', 'D2MRFancyPanelInvertHorizontalBar', ...['InterfaceLeft', 'InterfaceRight', 'TopLeft', 'TopRight',
    'BottomLeft', 'BottomRight', 'CornerTopLeft', 'CornerTopRight', 'CornerBottomLeft', 'CornerBottomRight'].map((n) => `NeoD2MRFancyBorder${n}`)];

const meta = document.querySelector('meta[name="d2-config"]');
const config = meta ? JSON.parse(meta.content) : null;
const local = ['localhost', '127.0.0.1', '[::1]'].includes(location.hostname);
const query = new URLSearchParams(config || !local ? '' : location.search);
const test = window.d2test ?? {};
// No leading dot: "." and ".." would name the folders above the saves.
const player = (query.get('save') ?? '').replace(/[^\w .-]/g, '_').replace(/^\.+/, '') || 'player';
const canvas = document.getElementById('canvas');
// The in-game width at 600 lines (Win32Posix/WideScreen.h); "fit", the default, takes the window's
// own shape, and follows it as it changes. The player's choice is kept in the browser, and settled for
// as long as the page is open. "wide" is the width shown: the one the game has taken.
const asked = query.get('wide') ?? localStorage.getItem('d2wide') ?? 'fit';
let wide = widthFor(asked, innerWidth, innerHeight);
function shape(width) {
  wide = width;
  state.width = width;  // for the tests
  document.documentElement.style.setProperty('--shape', String(width / 600));
}
const status = document.getElementById('status');
const progress = document.getElementById('progress');
const loading = document.getElementById('loading');
const say = (text) => { status.textContent = text; loading.hidden = !text; };
const log = [];
const state = { log, messages: [], exited: null, module: null, presenter: null, failure: null };
window.d2 = state;
shape(wide);

const keep = (line, write) => { log.push(line); if (log.length > 5000) log.shift(); write(line); };
function stop(text) {
  progress.hidden = true;
  document.body.classList.add('stopped');
  say(text);
}
function fail(error) {
  state.failure = String(error?.stack ?? error);
  console.error(error);
  stop(String(error?.message ?? error));
}

// What the game cannot do without, each with what a player can do about it.
function missing() {
  if (!window.isSecureContext) return 'This page must be opened over HTTPS (or on the computer that serves it, as localhost). Ask the host for the https:// address.';
  if (!crossOriginIsolated || typeof SharedArrayBuffer === 'undefined') return 'This browser gives the page no shared memory. Use a current Chrome, Edge or Firefox; if you do, the host’s proxy is dropping the cross-origin isolation headers.';
  // A module with one 64-bit memory.
  if (!WebAssembly.validate(new Uint8Array([0, 97, 115, 109, 1, 0, 0, 0, 5, 3, 1, 4, 1]))) return 'This browser cannot run 64-bit WebAssembly. Use a current Chrome, Edge or Firefox.';
  // Firefox has it on every system, and leaves it off on some (Linux as of 162).
  if (!navigator.gpu && navigator.userAgent.includes('Firefox/')) return 'Firefox has WebGPU switched off here. Set dom.webgpu.enabled to true in about:config and reload, or use a current Chrome or Edge.';
  if (!navigator.gpu) return 'This browser has no WebGPU. Use a current Chrome, Edge or Firefox, with hardware acceleration on.';
  return null;
}

// Fetches the program into the browser's cache, showing how far it is: Emscripten's own load of
// it, straight after, then comes from there.
async function download(url, bytes) {
  progress.hidden = false;
  const response = await fetch(url);
  if (!response.ok) throw new Error(`The game cannot be downloaded (${response.status}). Reload the page.`);
  const reader = response.body.getReader();
  for (let got = 0; ;) {
    const { done, value } = await reader.read();
    if (done) break;
    got += value.length;
    progress.value = state.downloaded = got / bytes;
    say(`Downloading the game: ${Math.floor(100 * got / bytes)}%`);
  }
  progress.hidden = true;
}

// The player's own files (door/), with the server's patch in place of theirs, so that every version of
// the game plays. The address given to the game names this page and not the server: the thread that
// reads the archives (Win32Posix/WebArchive.js) asks here for the files behind it.
async function playersFiles(root) {
  const { frontDoor } = await import('./door/door.mjs');
  const files = await frontDoor({
    artUrl: new URL(config?.doorArt ?? '../door-art/', root),
    backgroundsUrl: config?.backgrounds !== false && new URL(config?.backgrounds ?? '../backgrounds/', root),
    stage: () => {
      if (state.failure || state.exited !== null || state.messages.length) return 'failed';
      if (state.presenter?.stats.drawn) return 'shown';
      return state.module ? 'made' : state.downloaded;
    },
  });
  files['patch_d2.mpq'] = new URL(`${config?.data ?? '../mpq'}/patch_d2.mpq`, root).href;
  const id = crypto.randomUUID();
  const channel = new BroadcastChannel(`d2-files-${id}`);
  channel.onmessage = ({ data }) => {
    if (data.want) channel.postMessage({ files });
    if (data.unreadable && !state.messages.length) {
      state.messages.push(`${data.unreadable} cannot be read`);
      say(`${data.unreadable} can no longer be read. If it was moved or changed, or its drive is gone, reload the page and choose your files again.`);
    }
  };
  return { url: `page:${id}`, names: Object.keys(files) };
}

// The server's copies of the characters, brought together with this browser's before the game starts.
async function charactersOnServer(url) {
  const trouble = await takeLink(url, () => confirm('This link brings a player’s characters to this browser. Open it only if it is your own. Go on?'));
  if (trouble) alert(trouble);
  sync = serverSaves(player, { url, choose: chooseVersion, tell: showServer });
  await sync.begin();
}

// The loading text stays until the game has drawn: before that it is reading its archives.
function awaitFirstFrame() {
  const began = performance.now();
  const timer = setInterval(() => {
    if (state.failure || state.exited !== null || state.messages.length) { clearInterval(timer); return; }
    if (state.presenter.stats.drawn) { clearInterval(timer); say(''); return; }
    say(`Reading the game’s files… ${Math.round((performance.now() - began) / 1000)} s`);
  }, 250);
}

async function start() {
  const lack = missing();
  if (lack) { stop(lack); state.failure = lack; return; }
  say('Starting');
  // The saves are in this site's storage, which a browser short of disk space may clear unless asked not to.
  navigator.storage?.persist?.().catch(() => {});
  const root = new URL('.', location.href);
  if (config?.saves) characters = charactersOnServer(new URL('saves', root).href);
  const own =(config ? config.assets === 'own' : query.has('door')) && await playersFiles(root);
  // The GPU draws the scene (D2WebGpu), with -gpucheck comparing it with the software renderer's frame;
  // with -software the software renderer draws it and the GPU only presents.
  const extra = (test.args ?? query.get('args') ?? '').split(' ').filter(Boolean);
  const webgpu = !extra.includes('-software');
  state.presenter = await (webgpu ? createRenderer : createPresenter)(canvas, {
    onLost: (message) => { state.messages.push(message); say(message); },
    enhance: query.get('enhance') ?? test.enhance ?? null, timing: query.has('gputime'),
    check: extra.includes('-gpucheck') || extra.includes('-gpuslots') });
  state.enhance = state.presenter.enhancer.settings;
  enhancements = setUpEnhancements(document.getElementById('enhancements'), state.enhance,
    { scene: webgpu });
  const wasm = new URL('../build/opend2.wasm', import.meta.url).href;
  if (config) await download(wasm, config.wasmBytes);
  const named = query.get('script') ? new URL(query.get('script'), location.href) : null;
  if (named && named.origin !== location.origin) throw new Error('The script must come from this page’s own server.');
  const script = test.script ?? (named ? await (await fetch(named)).text() : null);
  const lockstep = query.get('lockstep') === '1';
  const reference = query.get('reference') ? new Uint8Array(await (await fetch(query.get('reference'))).arrayBuffer()) : null;
  const art = wide > 800 ? await fetchArt() : [];
  // Without the paintings the menus stand between black sides.
  const backgrounds = config?.backgrounds !== false && new URL(config?.backgrounds ?? '../backgrounds/', root);
  if (wide > 800 && backgrounds) state.presenter.loadBackgrounds(backgrounds).catch(fail);
  const started = wide;

  const Module = {
    canvas,
    // Where the game's TCP connections go (Win32Posix/SocketsWeb.inl): this plus the port.
    d2netUrl: new URL('../net/', root).href.replace(/^http/, 'ws'),
    // SDL's own divides by 4n, but Emscripten hands its main-thread calls pointers as Numbers.
    SDL3: { CPtrToHeap32Index: (pointer) => Number(pointer) / 4 },
    arguments: ['-w', ...extra],
    locateFile: (file) => new URL(`../build/${file}`, import.meta.url).href,
    print: (line) => keep(line, console.log),
    printErr: (line) => keep(line, console.info),  // the game's stderr is its log, not its errors
    preRun: [(m) => {
      Object.assign(m.ENV, {
        D2_WEB_DATA_URL: own ? own.url : new URL(config?.data ?? '../mpq', root).href,
        D2_WEB_FILES: (own ? own.names : config?.archives ?? ARCHIVES).join('|'),
        D2_MPQ_DIR: '/mpq',
        XDG_DATA_HOME: `/save/${player}`,
        HOME: '/save',
        // Frames between the game's ticks (D2Client/Game/SmoothFrames.cpp), unless ?smooth=0.
        // ?smooth=check also draws each tick's frame again and counts the differing pixels.
        // ?smooth=forced (a test's) draws four frames a tick whatever the clock says and logs where
        // each draw went to /shots/smooth.txt; ?hold=<tick> leaves each frame of one tick on screen.
        D2_SMOOTH: { 0: '0', check: 'check', forced: 'forced' }[new URLSearchParams(location.search).get('smooth')] ?? '1',
        D2_SMOOTH_HOLD: new URLSearchParams(location.search).get('hold') ?? '0',
        D2_WIDE: String(started),
        D2_WIDE_ART: '/freeres',
        // -gpuslots: the check also calls the slots and modes play does not reach.
        ...(webgpu && { D2_WEBGPU: extra.includes('-gpuslots') ? 'slots' : extra.includes('-gpucheck') ? 'check' : '1' }),
      });
      if (art.length) putArt(m.FS, art);
      if (query.get('audio')) Object.assign(m.ENV, { D2_DSOUND_WAV: '/shots/mix.wav', D2_DSOUND_LOG: '1' });
      if (test.skipBootVideos || query.get('bootvideos') === '0') m.ENV.D2_SKIP_BOOT_VIDEOS = '1';
      if (query.get('soundjitter')) m.ENV.D2_SOUND_JITTER = query.get('soundjitter');
      if (query.get('binkframes')) Object.assign(m.ENV, { D2_BINK_FRAMES: query.get('binkframes'), D2_BINK_DUMP: '/shots' });
      if (script !== null) {
        m.FS.createPath('/', 'shots', true, true);
        m.FS.createDataFile('/', 'script.txt', new TextEncoder().encode(script), true, true);
        m.ENV.D2_POSIX_SCRIPT = '/script.txt';
        // ?clicks=tick:x:y;... with the game's state logged each tick to /shots/state.txt
        // (D2Client/Game/StateLog.cpp): a test's.
        const clicks = query.get('clicks');
        if (clicks !== null) Object.assign(m.ENV, { D2_STATE_HASH: '/shots/state.txt', D2_STATE_CLICKS: clicks });
      }
      if (lockstep) {
        m.FS.createPath('/', 'shots', true, true);
        Object.assign(m.ENV, {
          D2_LOCKSTEP: '1',
          D2_LOCKSTEP_FRAMES: '/shots/frames.txt',
          D2_LOCKSTEP_RECORD: '/shots/state.d2rplay',
          D2_LOCKSTEP_REPORT: '/shots/report.txt',
        });
      }
      if (reference !== null) {
        m.FS.createDataFile('/', 'reference.d2rplay', reference, true, false);
        m.ENV.D2_LOCKSTEP_COMPARE = '/reference.d2rplay';
      }
    }],
    onMessageBox: (caption, text) => { state.messages.push(`${caption}: ${text}`); say(text); },
    onAbort: (what) => fail(new Error(`The game stopped: ${what}. Reload the page.`)),
    onExit: (code) => {
      if (state.exited !== null) return;
      state.exited = code;
      state.presenter.stop();
      audio.context.close();
      // The game's other threads (the mixer, timers) would otherwise run on.
      Module.PThread.terminateAllThreads();
      stop(`The game has closed (${code}). Reload the page to play again.`);
    },
  };
  await characters;  // the game lists them once it is there
  state.module = await createDiablo2(Module);
  state.device = state.presenter.device;  // for the test of a lost device
  // The game is told while the tab is hidden, and then draws no frames between its ticks
  // (WebHost.cpp's nHidden).
  const tell = () => Atomics.store(new Uint32Array(Module.wasmMemory.buffer, Number(Module._WebHost_Shared()), 8), 7,
    document.hidden ? 1 : 0);
  document.addEventListener('visibilitychange', tell);
  tell();
  if (webgpu) {
    // And the software driver's mailbox, which the videos' pictures come through.
    state.presenter.attach(state.module.wasmMemory, Number(state.module._WebGpu_Shared()), Number(state.module._WebHost_Shared()));
  } else {
    state.presenter.attach(state.module.wasmMemory, Number(state.module._WebHost_Shared()));
  }
  await audio.attach(state.module.wasmMemory, Number(state.module._WebAudio_Shared()));
  state.presenter.listen?.(audio.videoHeardMs, audio.setVideoLead);
  awaitFirstFrame();
  if (asked === 'fit') follow(art.length > 0, backgrounds, started);
}

async function fetchArt() {
  return Promise.all(WIDE_ART.map(async (piece) => {
    const res = await fetch(new URL(`freeres/${piece}.dc6`, import.meta.url));
    if (!res.ok) throw new Error(`The wide view's ${piece} is missing (${res.status}).`);
    return [`${piece}.dc6`, new Uint8Array(await res.arrayBuffer())];
  }));
}

function putArt(FS, art) {
  FS.createPath('/', 'freeres', true, true);
  for (const [file, bytes] of art) FS.createDataFile('/freeres', file, bytes, true, false);
}

// The window's shape while the game runs: once it has been still for a moment the game is told the
// width (WebHost.cpp's nWantWidth), and takes it between two of its frames when it can; the page's
// shape changes when it has (nWidth). Neither side waits for the other.
function follow(haveArt, backgrounds, started) {
  const Module = state.module;
  const words = () => new Int32Array(Module.wasmMemory.buffer, Number(Module._WebHost_Shared()) + 20, 2);
  let art = haveArt ? Promise.resolve(true) : null;
  // Once, when first needed; a window that stays narrow loads none of it.
  const wideArt = () => (art ??= (async () => {
    putArt(Module.FS, await fetchArt());
    if (backgrounds) state.presenter.loadBackgrounds(backgrounds).catch((e) => console.warn('The menu backgrounds cannot be loaded:', e.message));
    return true;
  })().catch((e) => { art = null; console.warn('The view keeps its shape:', e.message); return false; }));
  const want = async () => {
    if (state.exited !== null || state.failure) return;
    if (widthFor(asked, innerWidth, innerHeight) > 800 && !await wideArt()) return;
    // The window may have changed again while the art loaded.
    const width = widthFor(asked, innerWidth, innerHeight);
    if (width > 800 && !art) return;
    Atomics.store(words(), 0, width);
  };
  const changed = settle(want);
  addEventListener('resize', changed);
  // A mouse that rests is over another point of the game once the width changes, and says nothing
  // until it moves: its last move is told again.
  let mouse = null;
  canvas.addEventListener('pointermove', (event) => { if (event.pointerType === 'mouse') mouse = event; });
  let taken = started;
  const timer = setInterval(() => {
    if (state.exited !== null || state.failure) { clearInterval(timer); return; }
    const width = Atomics.load(words(), 1);
    if (!width || width === taken) return;
    taken = width;
    shape(width);
    fit();
    dispatchEvent(new Event('resize'));  // SDL measures the canvas again, for the pointer
    // After the game's window has its new size.
    setTimeout(() => { if (mouse) canvas.dispatchEvent(new PointerEvent('pointermove', mouse)); }, 100);
  }, 50);
  want();  // the window may have changed while the game loaded
}

// The page's own buttons open from the corner, and close at the next press on the game.
const menu = document.getElementById('menu');
let enhancements = null;
function openMenu(open) {
  if (!open) enhancements?.close();
  menu.parentElement.classList.toggle('open', open);
  menu.setAttribute('aria-expanded', String(open));
}
menu.addEventListener('click', () => { openMenu(menu.getAttribute('aria-expanded') !== 'true'); canvas.focus(); });
canvas.addEventListener('pointerdown', () => openMenu(false));

// Full screen keeps Escape for the game's menu where the browser allows (hold it to leave).
document.getElementById('fullscreen').addEventListener('click', async () => {
  if (document.fullscreenElement) return document.exitFullscreen();
  await document.documentElement.requestFullscreen();
  await navigator.keyboard?.lock?.(['Escape']).catch(() => {});
  canvas.focus();
});

// "Whole pixels": every game pixel the same number of screen pixels, with a border around it.
const scaling = document.getElementById('scaling');
// The game's picture is 800 x 600, or wider; the canvas's own size follows what it is shown at.
function fit() {
  const ratio = devicePixelRatio;
  let times = Math.floor(Math.min(innerWidth * ratio / wide, innerHeight * ratio / 600));
  if (times < 1) times = Math.min(innerWidth * ratio / wide, innerHeight * ratio / 600);  // too small for it: fill
  document.body.style.setProperty('--whole-width', `${wide * times / ratio}px`);
  document.body.style.setProperty('--whole-height', `${600 * times / ratio}px`);
}
scaling.addEventListener('click', () => {
  fit();
  scaling.textContent = document.body.classList.toggle('whole') ? 'Fill window' : 'Whole pixels';
  dispatchEvent(new Event('resize'));  // SDL measures the canvas again, for the pointer
});
addEventListener('resize', fit);

// When the game sizes its window (each time between the menus and a game), SDL gives the canvas that
// size and not the one it is shown at, and the browser stretches the picture. SDL measures the
// canvas only when told of a resize, so it is told of one.
new MutationObserver(() => {
  const shown = canvas.getBoundingClientRect();
  if (canvas.width && (Math.abs(canvas.width - shown.width * devicePixelRatio) > 1 ||
      Math.abs(canvas.height - shown.height * devicePixelRatio) > 1)) dispatchEvent(new Event('resize'));
}).observe(canvas, { attributes: true, attributeFilter: ['width', 'height'] });

// The wide view starts with the game, so choosing it loads the page again; a player in a running
// game is asked first.
const widescreen = document.getElementById('widescreen');
// By what was chosen, not by the width: a window of 4:3 has the wide view and is 800 all the same.
widescreen.textContent = asked === '800' ? 'Widescreen' : 'Original 4:3';
widescreen.addEventListener('click', () => {
  localStorage.setItem('d2wide', asked === '800' ? 'fit' : '800');
  location.reload();
});

let characters = null;  // settled once they are the latest, or the server could not be asked
let sync = null;
const showServer = setUpSaves(player, () => state.module !== null && state.exited === null);

// SDL asks to be told of the page closing; Emscripten's handler for that aborts on wasm64. A
// player in a running game is asked first: what was not saved is lost.
window.addEventListener('beforeunload', (e) => {
  e.stopImmediatePropagation();
  sync?.look();
  if (config && state.presenter?.stats.drawn && state.exited === null && !state.failure) e.preventDefault();
}, { capture: true });
canvas.addEventListener('contextmenu', (e) => e.preventDefault());
canvas.addEventListener('pointerdown', () => canvas.focus());
window.addEventListener('error', (e) => { state.failure ??= String(e.error?.stack ?? e.message); });
window.addEventListener('unhandledrejection', (e) => { state.failure ??= String(e.reason?.stack ?? e.reason); });
// Made before the game is loaded, so that a click made while it loads already starts the sound.
const audio = createAudio();
state.audio = audio;
start().catch(fail);
