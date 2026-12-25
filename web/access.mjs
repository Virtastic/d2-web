#!/usr/bin/env node
// Who may open a hosted server: the invitations, the cookie one is exchanged for, and the
// commands selfhost/d2-host runs. The host's own way in, to the admin page, works the same.
//
//   node web/access.mjs invite <name> | invites | uninvite <name> | admin [off]
//
// Kept in D2_ACCESS_DIR: "key" signs the cookies, invites/<name> holds one invitation (its id and
// the hash of its secret, never the secret), used/<name> when it was last used, "admin" the same
// for the admin page's one link, "url" the address the server was started for. The commands only
// add and remove files and the server reads them at each request, so the two need no lock and an
// invitation ends at once.
import { createHash, createHmac, randomBytes, timingSafeEqual } from 'node:crypto';
import { linkSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { writeFile } from 'node:fs/promises';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { playerAddress, plain } from './bridge.mjs';
import { replace, withChoices } from './settings.mjs';

const YEAR = 365 * 24 * 3600;  // seconds
const MONTH = 30 * 24 * 3600;
const NAME = /^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/;
const WRONG = 10;  // wrong codes from one address in WINDOW_MS, as the realm counts passwords
const WINDOW_MS = 5 * 60 * 1000;
const ADDRESSES = 4096;  // addresses with wrong codes remembered at once
const BODY = 512;
const SWEEP_MS = 500;

const sha256 = (text) => createHash('sha256').update(text).digest();
const same = (a, b) => a.length === b.length && timingSafeEqual(a, b);

export const accessDir = () => resolve(process.env.D2_ACCESS_DIR || 'd2-access');

const loopback = (address) => /^(localhost|::1|\[::1\]|127(\.\d{1,3}){3})$/i.test(address);

// "invited" or "open", and whether the host said so.
export function accessMode(env) {
  const said = env.D2_ACCESS;
  if (said) {
    if (said !== 'invited' && said !== 'open') throw new Error(`D2_ACCESS is "${said}": it is "invited" or "open".`);
    return { mode: said, said: true };
  }
  const reachable = !loopback(env.D2_BIND || env.D2_LISTEN || '127.0.0.1') || Boolean(env.D2_TRUSTED_PROXY);
  return { mode: reachable ? 'invited' : 'open', said: false };
}

// Whether a request is this machine's own browser's. A server nobody chose to open answers no
// other: a proxy on this machine that puts it on the internet names another host, or whom it
// asks for. (One that does neither cannot be told apart: the README says to set D2_ACCESS.)
export function fromHere({ headers }) {
  for (const name of ['x-forwarded-for', 'x-forwarded-host', 'x-forwarded-proto', 'x-real-ip', 'forwarded', 'via']) {
    if (headers[name] !== undefined) return false;
  }
  try {
    const { hostname } = new URL(`http://${headers.host}`);
    return loopback(hostname) || hostname.endsWith('.localhost');
  } catch { return false; }
}

function folders(dir) {
  for (const sub of ['', 'invites', 'used']) mkdirSync(join(dir, sub), { recursive: true, mode: 0o700 });
}

// Makes a file that is not there yet, whole or not at all; false when it is there.
function create(path, content) {
  const half = `${path}.${randomBytes(6).toString('hex')}.tmp`;  // no invitation's name has a dot
  writeFileSync(half, content, { mode: 0o600, flag: 'wx' });
  try { linkSync(half, path); return true; } catch (error) {
    if (error.code !== 'EEXIST') throw error;
    return false;
  } finally { rmSync(half); }
}

function read(dir, name) {
  try { return JSON.parse(readFileSync(join(dir, 'invites', name), 'utf8')); } catch { return null; }
}

const names = (dir) => {
  try { return readdirSync(join(dir, 'invites')).filter((n) => NAME.test(n)).sort(); } catch { return []; }
};

// Answers the code, the only time it exists outside the person's link.
export function invite(dir, name) {
  if (!NAME.test(name)) throw new Error('A name is 1 to 32 letters, digits, "-" or "_", and starts with a letter or digit.');
  folders(dir);
  const code = randomBytes(16).toString('base64url');
  const made = create(join(dir, 'invites', name), JSON.stringify({
    id: randomBytes(9).toString('base64url'), hash: sha256(code).toString('hex'), made: new Date().toISOString() }));
  if (!made) throw new Error(`${name} is already invited: "uninvite ${name}" first for a new link.`);
  rmSync(join(dir, 'used', name), { force: true });
  return code;
}

export function uninvite(dir, name) {
  if (!NAME.test(name) || !read(dir, name)) return false;
  rmSync(join(dir, 'invites', name), { force: true });
  rmSync(join(dir, 'used', name), { force: true });
  return true;
}

export function invites(dir) {
  return names(dir).map((name) => {
    let used = null;
    try { used = readFileSync(join(dir, 'used', name), 'utf8'); } catch { /* never */ }
    return { name, made: read(dir, name)?.made ?? null, used };
  });
}

// What signs the cookies, and the mark in their names: cookies ignore ports, so two servers on one
// machine need names of their own.
export function seal(dir) {
  folders(dir);
  create(join(dir, 'key'), randomBytes(32).toString('hex'));
  const key = Buffer.from(readFileSync(join(dir, 'key'), 'utf8').trim(), 'hex');
  if (key.length !== 32) throw new Error(`${join(dir, 'key')} is not a key: remove it, and everybody opens their link again.`);
  return { mark: sha256(key).toString('hex').slice(0, 8), sign: (text) => createHmac('sha256', key).update(text).digest('base64url') };
}

// The values a request's cookies of one name have.
export function* cookies(req, name) {
  for (const part of String(req.headers.cookie ?? '').split(';')) {
    const at = part.indexOf('=');
    if (part.slice(0, at).trim() === name) yield part.slice(at + 1).trim();
  }
}

export const https = (req, fronts) => fronts.includes(plain(req.socket.remoteAddress))
  && String(req.headers['x-forwarded-proto'] ?? '').split(',').pop().trim() === 'https';

// Wrong codes, counted by address.
export function limiter(now) {
  const wrong = new Map();  // address -> times of its wrong codes
  function waiting(address) {
    const times = (wrong.get(address) ?? []).filter((t) => now() - t < WINDOW_MS);
    if (times.length) wrong.set(address, times); else wrong.delete(address);
    return times.length >= WRONG;
  }
  function count(address) {
    if (!wrong.has(address) && wrong.size >= ADDRESSES) {
      for (const known of [...wrong.keys()]) waiting(known);
    }
    if (wrong.has(address)) wrong.get(address).push(now());
    else if (wrong.size < ADDRESSES) wrong.set(address, [now()]);
  }
  // A full table of running limits takes nobody new, as the realm's does.
  const refusing = (address) => waiting(address) || (!wrong.has(address) && wrong.size >= ADDRESSES);
  return { count, refusing };
}

// A posted text, no longer than `most` bytes; null when it is, or does not arrive.
export const body = async (req, most = BODY) => (await bytes(req, most))?.toString('utf8').trim() ?? null;

export function bytes(req, most) {
  return new Promise((done) => {
    if (Number(req.headers['content-length'] ?? 0) > most) return done(null);
    const parts = [];
    let size = 0;
    const slow = setTimeout(() => done(null), 10000);
    req.on('data', (part) => {
      size += part.length;
      if (size > most) { req.pause(); clearTimeout(slow); done(null); } else parts.push(part);
    });
    req.on('end', () => { clearTimeout(slow); done(Buffer.concat(parts)); });
    req.on('error', () => { clearTimeout(slow); done(null); });
  });
}

// Whether a post comes from this server's own page: another site's must not use up a player's
// tries from their own browser.
export function ourPage({ headers: { origin, host } }) {
  if (origin === undefined) return true;
  try { return new URL(origin).host === host; } catch { return false; }  // "null"
}

// The admin page's one link: a new one ends the last, and every browser that opened it.
export function makeAdmin(dir) {
  folders(dir);
  const code = randomBytes(16).toString('base64url');
  replace(join(dir, 'admin'), JSON.stringify({ id: randomBytes(9).toString('base64url'), hash: sha256(code).toString('hex'), made: new Date().toISOString() }));
  return code;
}

export function adminGate(dir, { fronts = [], log = () => {}, now = Date.now } = {}) {
  const { mark, sign } = seal(dir);
  const cookie = `d2admin-${mark}`;
  const { count, refusing } = limiter(now);
  const link = () => { try { return JSON.parse(readFileSync(join(dir, 'admin'), 'utf8')); } catch { return null; } };
  // No invitation's name begins with "!", so an invitation's cookie never reads as this one.
  const text = (id, expires) => `!admin.${id}.${expires}`;

  function claims(req) {
    for (const value of cookies(req, cookie)) {
      const [id, expires, signed, ...more] = value.split('.');
      if (!signed || more.length || !same(Buffer.from(signed), Buffer.from(sign(text(id, expires))))) continue;
      if (now() / 1000 < Number(expires) && link()?.id === id) return true;
    }
    return false;
  }

  function redeem(req, code) {
    const address = playerAddress(req, fronts);
    if (refusing(address)) return { status: 429 };
    const made = link();
    if (!made || !same(sha256(code), Buffer.from(made.hash, 'hex'))) {
      count(address);
      log(`a wrong admin code from ${address}`);
      return { status: 403 };
    }
    const expires = Math.floor(now() / 1000) + MONTH;
    log(`the admin page was opened from ${address}`);
    return { status: 204, cookie: `${cookie}=${made.id}.${expires}.${sign(text(made.id, expires))}; Path=/admin; Max-Age=${MONTH}; HttpOnly; SameSite=Strict${https(req, fronts) ? '; Secure' : ''}` };
  }

  return { claims, redeem };
}

// The server's side. fronts: the trusted proxies (see bridge.mjs, playerAddress).
export function gate(dir, { fronts = [], log = () => {}, now = Date.now } = {}) {
  const { mark, sign } = seal(dir);
  const cookie = `d2invite-${mark}`;
  const { count, refusing } = limiter(now);

  const touched = new Map();  // name -> when its last use was written down
  function used(name) {
    const at = now();
    if (at - (touched.get(name) ?? 0) < 60000) return;
    touched.set(name, at);
    writeFile(join(dir, 'used', name), new Date(at).toISOString(), { mode: 0o600 }).catch((e) => log(`last use not written: ${e.message}`));
  }

  // Asked at every archive range: one stat, and the file read only when it is another one.
  const ids = new Map();  // name -> { ino, changed, id }
  function idOf(name) {
    const file = statSync(join(dir, 'invites', name), { throwIfNoEntry: false });
    if (!file) return undefined;
    let known = ids.get(name);
    if (!known || known.ino !== file.ino || known.changed !== file.ctimeMs) {
      known = { ino: file.ino, changed: file.ctimeMs, id: read(dir, name)?.id };
      ids.set(name, known);
    }
    return known.id;
  }
  const holds = ({ name, id, expires }) => now() / 1000 < expires && idOf(name) === id;

  // The invitation a request's cookie stands for, or null.
  function claims(req) {
    for (const value of cookies(req, cookie)) {
      const fields = value.split('.');
      if (fields.length !== 4) continue;
      const [name, id, expires, signed] = fields;
      if (!same(Buffer.from(signed), Buffer.from(sign(`${name}.${id}.${expires}`)))) continue;
      const found = { name, id, expires: Number(expires) };
      if (!NAME.test(name) || !holds(found)) continue;
      used(name);
      return found;
    }
    return null;
  }

  // What is open for an invitation (a response, a game connection) ends when it does.
  const open = new Map();  // socket or response -> claims
  function hold(found, what) {
    open.set(what, found);
    what.once('close', () => open.delete(what));
  }
  setInterval(() => {
    for (const [what, found] of open) {
      if (holds(found)) continue;
      log(`closed a connection of ${found.name}, whose invitation ended`);
      open.delete(what);
      what.destroy();
    }
  }, SWEEP_MS).unref();

  // The answer to a code: { status, cookie? }. Every wrong one looks alike.
  function redeem(req, code) {
    const address = playerAddress(req, fronts);
    if (refusing(address)) return { status: 429 };
    const hash = sha256(code);
    let found = null;
    for (const name of names(dir)) {  // every one is compared, found or not
      const entry = read(dir, name);
      if (entry && same(hash, Buffer.from(entry.hash, 'hex'))) found = { name, id: entry.id };
    }
    if (!found) {
      count(address);
      log(`a wrong invitation code from ${address}`);
      return { status: 403 };
    }
    const text = `${found.name}.${found.id}.${Math.floor(now() / 1000) + YEAR}`;
    used(found.name);
    log(`${found.name} opened their invitation from ${address}`);
    return { status: 204, cookie: `${cookie}=${text}.${sign(text)}; Path=/; Max-Age=${YEAR}; HttpOnly; SameSite=Strict${https(req, fronts) ? '; Secure' : ''}` };
  }

  return { claims, hold, redeem, count: () => names(dir).length };
}

function command([what, name, ...more]) {
  const dir = accessDir();
  const link = (page, code) => {
    let url = process.env.D2_URL;
    try { url ||= readFileSync(join(dir, 'url'), 'utf8').trim(); } catch { /* never started */ }
    return `  ${(url || 'http://localhost:8080/').replace(/\/*$/, '/')}${page}#${code}\n`;
  };
  if (what === 'admin' && !name) {
    console.log('The admin page. The link is shown this once and is yours alone: who has it can change this');
    console.log('server until "admin" makes a new one or "admin off" ends it.\n');
    console.log(link('admin', makeAdmin(dir)));
  } else if (what === 'admin' && name === 'off' && !more.length) {
    rmSync(join(dir, 'admin'), { force: true });
    console.log('Nobody can open the admin page now. "admin" makes a new link.');
  } else if (what === 'invite' && name && !more.length) {
    const code = invite(dir, name);
    console.log(`Invitation for ${name}. The link is shown this once; who has it is in until "uninvite ${name}".\n`);
    console.log(link('invite', code));
    if (accessMode(withChoices(process.env, dir)).mode === 'open') {
      console.log('Note: with these settings the server is open to anyone who reaches it. D2_ACCESS=invited closes it.');
    }
  } else if (what === 'invites' && !name) {
    const list = invites(dir);
    const when = (t) => (t ? `${t.slice(0, 16).replace('T', ' ')} UTC` : 'never');
    if (!list.length) console.log('Nobody is invited.');
    for (const i of list) console.log(`${i.name.padEnd(32)}  made ${when(i.made)}  last used ${when(i.used)}`);
  } else if (what === 'uninvite' && name && !more.length) {
    if (!uninvite(dir, name)) throw new Error(`${name} is not invited.`);
    console.log(`${name} is no longer invited.`);
  } else {
    throw new Error('use: invite <name> | invites | uninvite <name> | admin [off]');
  }
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  try { command(process.argv.slice(2)); } catch (error) {
    console.error(`d2-host: ${error.message}`);
    process.exit(1);
  }
}
