// A headless browser at a self-host server (selfhost/d2-host) that a test
// drives a step at a time: each step is a line appended to the game's script (Win32Posix/
// UserScript.cpp), so it is real input and the state verbs' own answers, and the test waits for
// each to be done. A step that does not finish in time throws: a browser that stalls fails.
//
//   D2_REALM_URL   the server's page (default http://localhost:8080/)
//   D2_OUT         folder for frames and logs (default ./realm-out)
//   D2_STACK       the Compose project, for the realm's log (default d2-selfhost)
//   D2_BROWSER     the players' browser, chromium (default) or firefox (web/drive-browser.mjs)
import { execFileSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';
import { launch } from '../../../../web/drive-browser.mjs';

export const URL_ = (process.env.D2_REALM_URL ?? 'http://localhost:8080/').replace(/\/*$/, '/');
export const OUT = resolve(process.env.D2_OUT ?? 'realm-out');
export const STACK = process.env.D2_STACK ?? 'd2-selfhost';
export const sleep = (ms) => new Promise((r) => { setTimeout(r, ms); });
mkdirSync(OUT, { recursive: true });
const t0 = Date.now();
export const say = (text) => console.log(`[${((Date.now() - t0) / 1000).toFixed(1)}s] ${text}`);
const players = new Set();
// However the test ends, a crash of its own or timeout(1) included, no browser outlives it
// (drive-browser.mjs sees to that).
for (const signal of ['SIGINT', 'SIGTERM', 'SIGHUP']) process.on(signal, () => process.exit(1));

export const realmLog = () => execFileSync('docker', ['logs', `${STACK}-realm-1`], { encoding: 'utf8', maxBuffer: 1 << 26, stdio: ['ignore', 'pipe', 'pipe'] });
export const webLog = () => execFileSync('docker', ['logs', `${STACK}-web-1`], { encoding: 'utf8', maxBuffer: 1 << 26, stdio: ['ignore', 'pipe', 'pipe'] });

// Waits until the realm's log has `count` lines matching pattern after its first `from` characters.
export async function realmSays(pattern, { from = 0, count = 1, secs = 60 } = {}) {
  const until = Date.now() + secs * 1000;
  for (;;) {
    const found = realmLog().slice(from).split('\n').filter((l) => pattern.test(l));
    if (found.length >= count) return found;
    if (Date.now() > until) throw new Error(`the realm did not say ${pattern} within ${secs} s (${found.length}/${count})`);
    await sleep(500);
  }
}

export class Player {
  // link: an invitation link, for a server closed to the uninvited.
  // gold, loot: the player wants automatic gold pickup; the text of a loot filter.
  constructor(name, { url = URL_, args = '', link = '', browser = process.env.D2_BROWSER || 'chromium', gold = false, loot = null } = {}) {
    this.gold = gold; this.loot = loot;
    this.name = name; this.url = url; this.args = args; this.link = link; this.kind = browser; this.marks = 0; this.read = 0;
  }

  // The browser alone, on an empty page.
  async launch() {
    this.dir = join(OUT, this.name);
    mkdirSync(this.dir, { recursive: true });
    this.profile = mkdtempSync(join(tmpdir(), 'd2-realm-'));
    const env = { ...process.env }; delete env.DISPLAY; delete env.WAYLAND_DISPLAY;
    // Firefox takes a server's own certificate through its session, not a switch.
    this.page = await launch(this.kind, { profile: this.profile, env, detached: true, timeout: 20000,
      args: this.kind === 'chromium' ? ['--ignore-certificate-errors'] : [] });
    players.add(this);
    return this;
  }

  async start() {
    await this.launch();
    const { page } = this;
    await page.navigate(`${this.url}${this.link ? 'invite' : 'healthz'}`);
    for (let i = 0; i < 40; i++) {
      await sleep(500);
      if (await page.evaluate('navigator.gpu?.requestAdapter().then((a) => !!a)').catch(() => false)) break;
    }
    await page.viewport(800, 601);
    await page.preload(`window.d2test = ${JSON.stringify({ args: this.args, script: '0 timeout 90\n', skipBootVideos: true, gold: this.gold, loot: this.loot })}; if (self.origin !== 'null') localStorage.setItem('d2wide', '800');`);
    if (this.link) await page.navigate('about:blank');
    await page.navigate(this.link || this.url);
    // A link's page moves on to the game by itself: an ask made as it moves fails and is repeated.
    await this.until(() => this.line(/script \/script\.txt: \d+ steps/).catch((e) => { if (this.link) return null; throw e; }), 120, 'the game to start');
    return this;
  }

  // The game's log lines not yet looked at are kept; line() finds one among all of them.
  async log() { return this.page.evaluate('window.d2 ? { log: d2.log, failure: d2.failure, exited: d2.exited, messages: d2.messages } : null'); }

  async line(pattern, from = 0) {
    const state = await this.log();
    if (!state) return null;
    if (state.failure) throw new Error(`${this.name}: the page failed: ${state.failure}`);
    return state.log.slice(from).find((l) => pattern.test(l)) ?? null;
  }

  async lines(pattern, from = 0) { return ((await this.log())?.log ?? []).slice(from).filter((l) => pattern.test(l)); }
  async mark() { return (await this.log()).log.length; }

  async until(test, secs, what) {
    const until = Date.now() + secs * 1000;
    for (;;) {
      const v = await test();
      if (v) return v;
      if (Date.now() > until) throw new Error(`${this.name}: waited ${secs} s for ${what}`);
      await sleep(250);
    }
  }

  // Runs script lines, in order, and returns the log lines they made. A failed verb throws.
  async do(steps, { secs = 120, wait = true } = {}) {
    const from = await this.mark();
    const mark = `mark-${++this.marks}`;
    const text = [...[steps].flat(), mark].map((s) => `+0 ${s}\n`).join('');
    await this.page.evaluate(`d2.module.FS.writeFile('/script.txt', new TextEncoder().encode(${JSON.stringify(text)}), { flags: 'a' })`);
    if (!wait) return [];
    await this.until(async () => {
      const failed = await this.line(/script: FAIL/, from);
      if (failed) { await this.shot('fail'); throw new Error(`${this.name}: ${failed}`); }
      return this.line(new RegExp(`script \\d+ ms: ${mark}\\b`), from);
    }, secs, `"${[steps].flat().join('; ')}"`);
    return (await this.log()).log.slice(from);
  }

  // A click on the game's picture, and time for the menu to answer.
  async click(x, y, ms = 1000, button = '') { await this.do(`click ${x} ${y} ${button}`); await sleep(ms); }
  async type(text, ms = 500) { await this.do(`type ${text}`); await sleep(ms); }
  async key(name, ms = 500) { await this.do(`key ${name}`); await sleep(ms); }

  async shot(name) {
    const data = await this.page.evaluate(`Promise.race([d2.presenter.screen().then((body) => new Promise((ok) => {
      const r = new FileReader(); r.onload = () => ok(r.result.split(',')[1]); r.readAsDataURL(body); })),
      new Promise((ok) => setTimeout(() => ok(null), 8000))])`).catch(() => null);
    if (data) writeFileSync(join(this.dir, `${name}.png`), Buffer.from(data, 'base64'));
    return !!data;
  }

  // The colour at a point of the picture as it is now.
  async pixel(x, y) {
    return this.page.evaluate(`d2.presenter.screen().then(createImageBitmap).then((b) => {
      const c = new OffscreenCanvas(b.width, b.height).getContext('2d'); c.drawImage(b, 0, 0);
      return [...c.getImageData(${x}, ${y}, 1, 1).data].slice(0, 3); })`);
  }

  // Page errors and the game's own message boxes.
  async errors() {
    return [...this.page.errors(), ...(await this.log())?.messages ?? []];
  }

  // The browser and every process of it, at once: no goodbye from the page.
  kill() {
    if (!this.page) return;
    this.page.kill('SIGKILL');
    this.page = null;
    players.delete(this);
    setTimeout(() => rmSync(this.profile, { recursive: true, force: true, maxRetries: 5, retryDelay: 200 }), 500);
  }

  // Stops with what the run left behind: the log, a last frame, and the errors.
  async close() {
    if (!this.page) return [];
    let errors = [];
    try {
      await this.shot('last');
      writeFileSync(join(this.dir, 'log.txt'), ((await this.log())?.log ?? []).join('\n'));
      errors = await this.errors();
    } catch (error) { errors = [String(error)]; }
    this.kill();
    return errors;
  }
}

// Runs a test: closes every browser, prints what each said wrong, and exits 1 on any failure.
export async function run(name, body) {
  let failed = null;
  try { await body(); } catch (error) { failed = error; }
  for (const p of [...players]) {
    if (failed) await p.shot('at-failure').catch(() => {});
    const errors = await p.close();
    if (errors.length) { say(`${p.name} errors: ${errors.slice(0, 6).join(' | ')}`); failed ??= new Error(`${p.name} had errors`); }
  }
  await sleep(1000);
  say(failed ? `FAIL ${name}: ${failed.message}` : `PASS ${name}`);
  process.exit(failed ? 1 : 0);
}
