// A headless browser for the test drivers (drive.mjs, the realm's player.mjs): Chromium over its
// DevTools protocol, or Firefox over WebDriver BiDi. Here is all that differs between the two.
// No window is opened, and the profile is the one the caller names, never the user's own.
//
//   const browser = await launch('firefox', { profile });
//   navigate(url), preload(source), evaluate(expression, { userGesture })
//   viewport(width, height, dpr), clearViewport()
//   mouse('move' | 'down' | 'up', x, y), key('down' | 'up', 'Escape')
//   cover() -> uncover()   another tab in front of the page
//   errors(), warnings()   console errors and uncaught exceptions; failed requests are errors
//   threadStacks(), kill(), close()
//
// WebGPU is off by default in Firefox on Linux, so the profile made here switches it on.
import { spawn } from 'node:child_process';
import { mkdirSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';

export const BROWSERS = ['chromium', 'firefox'];

const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });

// However the driver ends, a crash of its own or timeout(1) included, no browser outlives it.
const running = new Set();
process.on('exit', () => { for (const kill of running) kill(); });
function killer(child, detached) {
  // detached: the browser is a process group of its own, and all of it goes at once.
  const kill = (signal) => { if (!detached) child.kill(signal); else try { process.kill(-child.pid, signal ?? 'SIGKILL'); } catch { /* gone */ } };
  running.add(kill);
  child.once('exit', () => running.delete(kill));
  return kill;
}

function announced(child, pattern, ms) {
  let text = '';
  return new Promise((ok, bad) => {
    const timer = setTimeout(() => bad(new Error(`no "${pattern}" from ${child.spawnfile}: ${text.slice(-500)}`)), ms);
    child.stderr.on('data', (d) => {
      text = (text + d).slice(-4000);
      const m = pattern.exec(text);
      if (m) { clearTimeout(timer); ok(m); }
    });
  });
}

// Requests and their answers over one socket. timeout: how long an answer may take, if limited.
async function socket(url, what, timeout, answer) {
  const ws = new WebSocket(url);
  await new Promise((ok, bad) => { ws.onopen = ok; ws.onerror = () => bad(new Error(`cannot reach ${what}`)); });
  let id = 0; const waiting = new Map(); const events = [];
  ws.onmessage = ({ data }) => {
    const m = JSON.parse(data);
    if (!m.id) { events.push(m); return; }
    const w = waiting.get(m.id); waiting.delete(m.id);
    if (!w) return;  // answered after its time: the caller has been told
    answer(m, w);
  };
  const send = (method, params = {}, more = {}) => new Promise((ok, bad) => {
    const n = ++id;
    const timer = timeout && setTimeout(() => { waiting.delete(n); bad(new Error(`${method}: the page did not answer in ${timeout / 1000} s`)); }, timeout);
    waiting.set(n, { ok: (v) => { clearTimeout(timer); ok(v); }, bad: (e) => { clearTimeout(timer); bad(e); } });
    ws.send(JSON.stringify({ id: n, method, params, ...more }));
  });
  return { send, events, close: () => ws.close() };
}

async function chromium({ profile, env, timeout, detached, gesture, args = [] }) {
  const child = spawn(process.env.CHROMIUM ?? 'chromium', ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${profile}`,
    '--no-first-run', '--enable-unsafe-webgpu', '--enable-features=Vulkan', '--use-angle=vulkan', '--ignore-gpu-blocklist',
    '--disable-vulkan-surface',  // a surface needs a display; without this Chromium falls back to software
    ...gesture ? [] : ['--autoplay-policy=no-user-gesture-required'],
    '--mute-audio', '--window-size=800,600', ...args, 'about:blank'], { env, detached, stdio: ['ignore', 'ignore', 'pipe'] });
  const kill = killer(child, detached);
  const [, debug] = await announced(child, /DevTools listening on ws:\/\/([^/\s]+)/, 30000);
  const target = (await (await fetch(`http://${debug}/json/list`)).json()).find((t) => t.type === 'page');
  const page = await socket(target.webSocketDebuggerUrl, 'Chromium', timeout,
    (m, w) => { if (m.error) w.bad(new Error(m.error.message)); else w.ok(m.result); });
  const { send, events } = page;
  await send('Runtime.enable'); await send('Log.enable'); await send('Page.enable');

  const mouseTypes = { move: 'mouseMoved', down: 'mousePressed', up: 'mouseReleased' };
  return {
    kind: 'chromium',
    send,
    navigate: (url) => send('Page.navigate', { url }),
    preload: (source) => send('Page.addScriptToEvaluateOnNewDocument', { source }),
    async evaluate(expression, { userGesture } = {}) {
      const r = await send('Runtime.evaluate', { expression, awaitPromise: true, returnByValue: true, ...userGesture && { userGesture } });
      if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description ?? r.exceptionDetails.text);
      return r.result.value;
    },
    viewport: (width, height, deviceScaleFactor = 1) => send('Emulation.setDeviceMetricsOverride', { width, height, deviceScaleFactor, mobile: false }),
    clearViewport: () => send('Emulation.clearDeviceMetricsOverride'),
    mouse: (type, x, y) => send('Input.dispatchMouseEvent', { type: mouseTypes[type], x, y, ...(type !== 'move' && { button: 'left', clickCount: 1 }) }),
    key(type, key) {
      if (key !== 'Escape') throw new Error(`no key "${key}" here`);
      return send('Input.dispatchKeyEvent', { type: type === 'down' ? 'keyDown' : 'keyUp', key, code: key, windowsVirtualKeyCode: 27 });
    },
    async cover() {
      const other = await (await fetch(`http://${debug}/json/new?about:blank`, { method: 'PUT' })).json();
      await fetch(`http://${debug}/json/activate/${other.id}`);
      return () => fetch(`http://${debug}/json/close/${other.id}`);
    },
    errors: () => events.flatMap((e) => {
      if (e.method === 'Runtime.exceptionThrown') return [e.params.exceptionDetails.exception?.description ?? e.params.exceptionDetails.text];
      if (e.method === 'Runtime.consoleAPICalled' && e.params.type === 'error') return [e.params.args.map((a) => a.description ?? a.value).join(' ')];
      if (e.method === 'Log.entryAdded' && e.params.entry.level === 'error') return [`${e.params.entry.text} ${e.params.entry.url ?? ''}`];
      return [];
    }),
    warnings: () => events.filter((e) => e.method === 'Runtime.consoleAPICalled' && e.params.type === 'warning')
      .map((e) => e.params.args.map((a) => a.value ?? a.description).join(' ')),
    // Where each of the game's threads is: the functions on its stack, innermost first. The thread
    // whose stack ends in _main_thread is the game's. One that sleeps in a wait does not pause.
    async threadStacks() {
      const within = (promise) => Promise.race([promise, sleep(3000)]);
      await send('Target.setAutoAttach', { autoAttach: true, waitForDebuggerOnStart: false, flatten: true });
      await sleep(1000);
      // A thread is attached once: a second call finds those of the first.
      const sessions = events.filter((e) => e.method === 'Target.attachedToTarget').map((e) => e.params.sessionId);
      return Promise.all(sessions.map(async (sessionId) => {
        const at = events.length;
        send('Debugger.enable', {}, { sessionId }).then(() => send('Debugger.pause', {}, { sessionId })).catch(() => {});
        for (let i = 0; i < 30; i++) {
          await sleep(100);
          const paused = events.slice(at).find((e) => e.method === 'Debugger.paused' && e.sessionId === sessionId);
          if (!paused) continue;
          const stack = paused.params.callFrames.map((f) => f.functionName).filter((n) => !n.startsWith('byn$fpcast'));
          await within(send('Debugger.disable', {}, { sessionId }));
          return stack.join(' < ');
        }
        return 'did not pause in 3 s: asleep in a wait';
      }));
    },
    kill,
    async close() { page.close(); kill(); },
  };
}

// A BiDi remote value as the plain value it stands for, as far as JSON would carry it.
function plain(v) {
  if (v.type === 'null') return null;
  if (v.type === 'string' || v.type === 'boolean') return v.value;
  if (v.type === 'number') return typeof v.value === 'string' ? Number(v.value) : v.value;
  if (v.type === 'array') return v.value.map(plain);
  if (v.type === 'object') return Object.fromEntries(v.value.map(([k, x]) => [k, plain(x)]));
  return undefined;
}

async function firefox({ profile, env, timeout, detached, gesture, args = [] }) {
  if (args.length) throw new Error('--browser-args takes Chromium switches: there is no counterpart in Firefox');
  mkdirSync(profile, { recursive: true });
  const prefs = {
    'browser.shell.checkDefaultBrowser': false,
    'datareporting.policy.dataSubmissionEnabled': false,
    'toolkit.telemetry.reportingpolicy.firstRun': false,
    'app.update.disabledForTesting': true,
    'app.normandy.enabled': false,
    'dom.webgpu.enabled': true,
    'gfx.webgpu.ignore-blocklist': true,
    'media.volume_scale': '0.0',  // muted
    'media.autoplay.default': gesture ? 1 : 0,
    'media.autoplay.block-webaudio': !!gesture,
  };
  writeFileSync(join(profile, 'user.js'), Object.entries(prefs).map(([k, v]) => `user_pref(${JSON.stringify(k)}, ${JSON.stringify(v)});\n`).join(''));
  const child = spawn(process.env.FIREFOX ?? 'firefox', ['--headless', '--no-remote', '--profile', profile, '--remote-debugging-port=0', 'about:blank'],
    { env: { ...env, MOZ_HEADLESS: '1' }, detached, stdio: ['ignore', 'ignore', 'pipe'] });
  const exited = new Promise((ok) => { child.once('exit', ok); });
  const kill = killer(child, detached);
  const [, listening] = await announced(child, /WebDriver BiDi listening on (ws:\/\/\S+)/, 30000);
  const page = await socket(`${listening}/session`, 'Firefox', timeout,
    (m, w) => { if (m.type === 'error') w.bad(new Error(`${m.error}: ${m.message}`)); else w.ok(m.result); });
  const { send, events } = page;
  await send('session.new', { capabilities: { alwaysMatch: { acceptInsecureCerts: true } } });
  await send('session.subscribe', { events: ['log.entryAdded', 'network.responseCompleted', 'network.fetchError'] });
  const context = (await send('browsingContext.getTree')).contexts[0].context;
  const act = (source) => send('input.performActions', { context, actions: [source] });
  const logged = (level) => events.filter((e) => e.method === 'log.entryAdded' && e.params.level === level).map((e) => e.params.text ?? '');

  return {
    kind: 'firefox',
    send,
    navigate: (url) => send('browsingContext.navigate', { context, url, wait: 'interactive' }),
    preload: (source) => send('script.addPreloadScript', { functionDeclaration: `() => {\n${source}\n}` }),
    async evaluate(expression, { userGesture } = {}) {
      const r = await send('script.evaluate', { expression, target: { context }, awaitPromise: true, userActivation: !!userGesture,
        serializationOptions: { maxObjectDepth: 20 } });
      if (r.type === 'exception') throw new Error(r.exceptionDetails.text);
      return plain(r.result);
    },
    viewport: (width, height, devicePixelRatio = 1) => send('browsingContext.setViewport', { context, viewport: { width, height }, devicePixelRatio }),
    clearViewport: () => send('browsingContext.setViewport', { context, viewport: null, devicePixelRatio: null }),
    mouse(type, x, y) {
      const move = { type: 'pointerMove', x: Math.round(x), y: Math.round(y) };
      const actions = type === 'move' ? [move] : type === 'down' ? [move, { type: 'pointerDown', button: 0 }] : [{ type: 'pointerUp', button: 0 }];
      return act({ type: 'pointer', id: 'mouse', actions });
    },
    key(type, key) {
      if (key !== 'Escape') throw new Error(`no key "${key}" here`);
      return act({ type: 'key', id: 'keys', actions: [{ type: type === 'down' ? 'keyDown' : 'keyUp', value: '\uE00C' }] });
    },
    async cover() {
      const { context: other } = await send('browsingContext.create', { type: 'tab' });
      await send('browsingContext.activate', { context: other });
      return () => send('browsingContext.close', { context: other });
    },
    errors: () => events.flatMap((e) => {
      if (e.method === 'log.entryAdded' && e.params.level === 'error') {
        const at = e.params.stackTrace?.callFrames.map((f) => `${f.functionName}@${f.url}:${f.lineNumber + 1}`).slice(0, 4).join(' < ');
        return [`${e.params.text ?? ''}${at ? ` (${at})` : ''}`];
      }
      // Chromium logs these as errors itself.
      if (e.method === 'network.responseCompleted' && e.params.response.status >= 400) return [`Failed to load resource: status ${e.params.response.status} ${e.params.request.url}`];
      if (e.method === 'network.fetchError' && !/NS_BINDING_ABORTED/.test(e.params.errorText)) return [`Failed to load resource: ${e.params.errorText} ${e.params.request.url}`];
      return [];
    }),
    warnings: () => logged('warn'),
    async threadStacks() { return ['Firefox: no thread stacks (run the same script in Chromium for them)']; },
    kill,
    // Asked to quit, so that the profile's storage is written out.
    async close() {
      send('browser.close').catch(() => {});
      await Promise.race([exited, sleep(10000)]);
      page.close(); kill('SIGKILL');
    },
  };
}

export function launch(kind, options) {
  if (!BROWSERS.includes(kind)) throw new Error(`no browser "${kind}": ${BROWSERS.join(' or ')}`);
  return (kind === 'firefox' ? firefox : chromium)(options);
}
