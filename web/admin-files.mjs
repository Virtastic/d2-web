// The game files a host adds in the browser, where the game folder is the installation's own
// (D2_UPLOADS=on), and how far the first setup has come (setup.json in the access folder).
//
//   POST admin/file-start {name, size, stamp}   -> { at, id }: how much of it is here already
//   PUT  admin/file/<name>?at=<n>&id=<id>       -> the next piece; { at }, and { done } with the last
//
// Until it is whole and checked a file is <name>.part, which nothing reads.
import { randomBytes } from 'node:crypto';
import { existsSync, readdirSync, readFileSync, renameSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { open } from 'node:fs/promises';
import { join } from 'node:path';
import { replace } from './settings.mjs';

const PIECE = 8 * 2 ** 20;
const LEAST = 32;  // bytes: an archive's header
const MOST = 2 ** 30;  // bytes: the largest of them is below half of it
const SPARE = 64 * 2 ** 20;  // left free on the disk for what the server writes besides
const STALE_MS = 10000;  // a piece that has sent nothing this long is a lost connection's
const IDLE_MS = 60000;
const QUESTIONS = ['access'];  // of the setup, those whose answer may leave no other trace

const size = (path) => statSync(path, { throwIfNoEntry: false })?.size ?? null;
const amount = (n) => (n < 1e9 ? `${Math.ceil(n / 1e6)} MB` : `${(n / 1e9).toFixed(1)} GB`);

export function filesPart({ dir, host, send, record }) {
  const uploads = host?.uploads;
  const json = (req, res, code, what, more = {}) => send(req, res, code, 'application/json', Buffer.from(JSON.stringify(what)), { 'Cache-Control': 'no-store', ...more });

  // A server that ran before there was a setup to go through has been set up.
  const kept = join(dir, 'setup.json');
  if (!existsSync(kept)) replace(kept, JSON.stringify({ done: Boolean(host?.existed), answered: [] }));
  const setup = () => {
    try { return { done: false, answered: [], ...JSON.parse(readFileSync(kept, 'utf8')) }; } catch { return { done: false, answered: [] }; }
  };

  const names = new Map((uploads?.archives ?? []).map((a) => [a.name, a]));
  const writing = new Map();  // name -> the piece being written: { req, at, done }
  const finished = new Map();  // name -> "size:stamp" of what was taken last
  const part = (name) => join(uploads.dir, `${name}.part`);
  const meta = (name) => {
    try { return JSON.parse(readFileSync(`${part(name)}.json`, 'utf8')); } catch { return null; }
  };
  const forget = (name) => { for (const path of [part(name), `${part(name)}.json`]) rmSync(path, { force: true }); };
  const entries = () => { try { return readdirSync(uploads.dir); } catch { return []; } };

  // The file of that name in the folder, however it is written there: { size, error, warning } or null.
  function there(name) {
    const found = entries().find((f) => f.toLowerCase() === name);
    if (!found) return null;
    const path = join(uploads.dir, found);
    const bytes = size(path);
    return bytes === null ? null : { size: bytes, ...uploads.check(path, name, found) };
  }

  function files() {
    const own = host.state().assets === 'own';
    return uploads.archives.map(({ name, optional }) => {
      const file = there(name);
      const half = meta(name);
      return { name, need: own ? uploads.server.includes(name) : !optional, optional: Boolean(optional),
        size: file && !file.error ? file.size : null, wrong: file?.error ?? null, note: file?.warning ?? null,
        half: half ? { size: half.size, at: size(part(name)) ?? 0 } : null };
    });
  }

  const full = (need) => `There is not enough room on the server: this needs ${amount(need)}, and ${amount(uploads.free())} is free.`;

  async function start(asked, me) {
    if (!uploads) return [400, { error: 'This server takes no game files here: its folder was named when it was installed.' }];
    const name = String(asked.name ?? '').toLowerCase();
    if (!names.has(name)) return [400, { error: `"${String(asked.name).slice(0, 64)}" is not one of the game's files.` }];
    const whole = asked.size;
    if (!Number.isInteger(whole) || whole < LEAST || whole > MOST) return [400, { error: `${name} cannot have that size: is it the right file, and all of it?` }];
    const stamp = String(asked.stamp ?? '').slice(0, 64);
    // An answer that was lost on the way: the file is in already.
    const old = there(name);
    if (finished.get(name) === `${whole}:${stamp}` && old?.size === whole) return [200, { done: true }];
    if (old && !old.error && !me.fresh) return [403, { again: true }];
    const busy = writing.get(name);
    if (busy) {
      if (Date.now() - busy.at < STALE_MS) return [409, { error: `${name} is being added from another window at the moment.`, busy: true }];
      busy.req.destroy();
      await busy.done;
    }
    const half = meta(name);
    let at = half?.size === whole && half.stamp === stamp ? size(part(name)) ?? 0 : 0;
    if (at > whole) at = 0;
    const id = randomBytes(9).toString('base64url');
    try {
      if (!at) forget(name);
      if (uploads.free() - (whole - at) < SPARE) return [507, { error: full(whole - at) }];
      if (!at) writeFileSync(part(name), '', { mode: 0o644 });
      replace(`${part(name)}.json`, JSON.stringify({ size: whole, stamp, id }));
    } catch (error) {
      if (error.code === 'ENOSPC') return [507, { error: 'The server’s disk is full. Make room, then go on.' }];
      if (['EACCES', 'EPERM', 'EROFS'].includes(error.code)) return [500, { error: `The server cannot write into its game folder (${error.code}).` }];
      throw error;
    }
    return [200, { at, id }];
  }

  async function write(req, from, at, lock) {
    const file = await open(part(from), 'r+');
    const idle = setTimeout(() => req.destroy(), IDLE_MS);
    let pos = at;
    try {
      // Left whole on an error, so that the browser can still be told what it was.
      for await (const chunk of req.iterator({ destroyOnReturn: false })) {
        idle.refresh();
        lock.at = Date.now();
        for (let done = 0; done < chunk.length;) done += (await file.write(chunk, done, chunk.length - done, pos + done)).bytesWritten;
        pos += chunk.length;
      }
    } finally {
      clearTimeout(idle);
      await file.close();
    }
    return pos;
  }

  // The whole file is here: checked before it takes the place of anything.
  async function take(name, { size: whole, stamp }, me) {
    const { error, warning } = uploads.check(part(name), name, name);
    // A patch older than the game is as wrong as another file.
    if (error || warning) {
      forget(name);
      return [422, { error: error ?? warning }];
    }
    const replaced = Boolean(there(name));
    for (const other of entries()) if (other !== name && other.toLowerCase() === name) rmSync(join(uploads.dir, other), { force: true });
    renameSync(part(name), join(uploads.dir, name));
    rmSync(`${part(name)}.json`, { force: true });
    finished.set(name, `${whole}:${stamp}`);
    record(me, `${replaced ? 'replaced' : 'added'} the game file ${name}`);
    await host.refresh();
    return [200, { done: true }];
  }

  async function piece(req, res, path, me) {
    // What is refused is read and thrown away, so that the browser gets the answer.
    const answer = (code, what, more) => { req.resume(); return json(req, res, code, what, more); };
    const name = path.toLowerCase();
    if (!uploads || !names.has(name)) return answer(404, { error: 'That is not one of the game’s files.' });
    const length = Number(req.headers['content-length'] ?? NaN);
    if (!Number.isInteger(length) || length < 0) return answer(411, { error: 'The server did not understand.' }, { Connection: 'close' });
    if (length > PIECE) return answer(413, { error: 'That piece is too long.' }, { Connection: 'close' });
    const asked = new URL(req.url, 'http://host').searchParams;
    const half = meta(name);
    const have = half && size(part(name));
    if (!half || have === null) return answer(409, { restart: true });
    if (asked.get('id') !== half.id) return answer(409, { error: `${name} is being added from another window.`, taken: true });
    if (writing.has(name)) return answer(409, { busy: true });
    const at = Number(asked.get('at') ?? NaN);
    if (at !== have) return answer(409, { at: have });
    if (at + length > half.size) return answer(400, { error: `${name} got longer than it was said to be.` });
    let release;
    const lock = { req, at: Date.now(), done: new Promise((ok) => { release = ok; }) };
    writing.set(name, lock);
    try {
      let pos;
      try { pos = await write(req, name, at, lock); } catch (error) {
        if (req.destroyed) return res.destroy();  // the connection's loss: the browser asks where to go on
        if (error.code === 'ENOSPC') return answer(507, { error: 'The server’s disk is full. Make room, then go on.' }, { Connection: 'close' });
        throw error;
      }
      if (pos < half.size) return json(req, res, 200, { at: pos });
      return json(req, res, ...await take(name, half, me));
    } finally {
      writing.delete(name);
      release();
    }
  }

  return {
    state: (me) => (me.role === 'owner' ? { setup: setup(), upload: Boolean(uploads), ...uploads && { files: files(), free: uploads.free() } } : {}),
    posts: {
      'file-start': { act: start },
      'setup-step': {
        act({ step }) {
          if (!QUESTIONS.includes(step)) return [400, { error: 'The server did not understand.' }];
          const now = setup();
          replace(kept, JSON.stringify({ ...now, answered: [...new Set([...now.answered, step])] }));
          return [200, {}];
        },
      },
      'setup-done': {
        act() {
          replace(kept, JSON.stringify({ ...setup(), done: true }));
          return [200, {}];
        },
        record: () => 'finished the setup',
      },
    },
    raws: { 'PUT file': { act: piece } },
  };
}
