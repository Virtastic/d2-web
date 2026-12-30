#!/usr/bin/env node
// Who may open a hosted server: the invitations, the cookie one is exchanged for, and the
// commands selfhost/d2-host runs. The host's own way in, to the admin page, works the same.
//
//   node web/access.mjs invite <name> | invites | uninvite <name> | admin [off]
//
// Kept in D2_ACCESS_DIR: "key" signs the cookies, invites/<name> holds one invitation (its id and
// the hash of its secret, never the secret), used/<name> when it was last used, "admin" the same
// for the admin page's link, people/ and sessions/ who has a password and who is signed in there,
// "url" the address the server was started for. The commands only
// add and remove files and the server reads them at each request, so the two need no lock and an
// invitation ends at once.
import { createHash, createHmac, randomBytes, scrypt, timingSafeEqual } from 'node:crypto';
import { linkSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { writeFile } from 'node:fs/promises';
import { join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { promisify } from 'node:util';
import { network, playerAddress, plain } from './bridge.mjs';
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

// Wrong codes, counted by address; wrong passwords also by name.
export function limiter(now, most = WRONG) {
  const wrong = new Map();  // address -> times of its wrong codes
  function waiting(address) {
    const times = (wrong.get(address) ?? []).filter((t) => now() - t < WINDOW_MS);
    if (times.length) wrong.set(address, times); else wrong.delete(address);
    return times.length >= most;
  }
  function back(address) {
    const times = wrong.get(address);
    times?.pop();
    if (times?.length === 0) wrong.delete(address);
  }
  // Whether there is no room for one more. What is over is cleared then, once a second at most.
  let cleared = -Infinity;
  function crowded(address) {
    if (wrong.has(address) || wrong.size < ADDRESSES) return false;
    if (now() - cleared >= 1000) {
      cleared = now();
      for (const known of [...wrong.keys()]) waiting(known);
    }
    return wrong.size >= ADDRESSES;
  }
  function count(address) {
    if (wrong.has(address)) wrong.get(address).push(now());
    else if (!crowded(address)) wrong.set(address, [now()]);
  }
  // A full table of running limits takes nobody new, as the realm's does. Where a right answer
  // cannot be guessed, only waiting() is asked: strangers who fill the table shut nobody out.
  const refusing = (address) => waiting(address) || crowded(address);
  return { count, refusing, waiting, back };
}

// A posted text, no longer than `most` bytes; null when it is, or does not arrive.
export const body = async (req, most = BODY) => (await bytes(req, most))?.toString('utf8').trim() ?? null;

export function bytes(req, most, patience = 10000) {
  return new Promise((done) => {
    if (Number(req.headers['content-length'] ?? 0) > most) return done(null);
    const parts = [];
    let size = 0;
    const slow = setTimeout(() => done(null), patience);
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

// The admin page's link: a new one ends the last, and every browser that opened it. Once somebody
// has a password it works once.
export function makeAdmin(dir) {
  folders(dir);
  const code = randomBytes(16).toString('base64url');
  replace(join(dir, 'admin'), JSON.stringify({ id: randomBytes(9).toString('base64url'), hash: sha256(code).toString('hex'), made: new Date().toISOString() }));
  return code;
}

// Passwords. Two are worked out at once and no more: the others of the four threads that do it
// also read the files players ask for.
const KDF = { N: 32768, r: 8, p: 1, maxmem: 64 << 20 };
const derive = promisify(scrypt);
const AT_ONCE = 2;
const QUEUE = 16;
let hashing = 0;
const queued = [];

// null when too many are waiting already.
async function hashed(password, salt) {
  if (hashing < AT_ONCE) hashing++;
  else if (queued.length < QUEUE) await new Promise((ok) => queued.push(ok));
  else return null;
  try { return await derive(password.normalize('NFC'), salt, 32, KDF); } finally {
    const next = queued.shift();
    if (next) next(); else hashing--;
  }
}

const HOUR = 3600 * 1000;
const UNUSED = 7 * 24 * HOUR;
const CONFIRMED = 5 * 60 * 1000;
const LINKED = 15 * 60 * 1000;
const SESSIONS = 20;  // of one person at once
const PEOPLE = 50;
const PLACES = 5;  // the addresses somebody last signed in from: strangers' wrong passwords do not shut those out
const NAMED = 30;  // wrong passwords for one name, from anywhere: one address alone cannot use them up
const HOST = 'host';  // who comes in by the link; no person has this name
export const ROLES = ['owner', 'helper'];
export const SHORTEST = 12;
const LONGEST = 256;

const unfit = (password) => {
  if (typeof password !== 'string' || [...password].length < SHORTEST) return `A password has at least ${SHORTEST} characters.`;
  return password.length > LONGEST ? `A password has at most ${LONGEST} characters.` : null;
};
const lower = (name) => (typeof name === 'string' ? name.trim().toLowerCase() : '');
const BUSY = [503, { error: 'The server is busy checking passwords. Try again in a moment.' }];
const WAIT = [429, { error: 'Too many tries. Wait a few minutes.' }];
export const FULL = [429, { error: 'That is as much as one person may do in an hour. Go on in the next.' }];

// Who may use the admin page: the people with a password, in people/<name>.json, and whoever has
// the link. A browser that is let in holds a random id; sessions/<its hash> says whose it is.
// record(who, what, address, failed) is the record of who did what, and full(who) whether it takes
// no more of somebody this hour.
export function adminGate(dir, { fronts = [], log = () => {}, record = () => {}, full = () => false, now = Date.now } = {}) {
  const { mark, sign } = seal(dir);
  const cookie = `d2admin-${mark}`;
  const links = limiter(now);
  const addresses = limiter(now);
  const signedIn = limiter(now);  // by session, for a password asked again
  const homes = limiter(now);  // by name and address, of those who signed in from there before
  const known = limiter(now, NAMED);
  const unknown = limiter(now, NAMED);  // apart, so that made-up names cannot fill the table of real ones
  const nobody = randomBytes(16);
  for (const sub of ['people', 'sessions']) mkdirSync(join(dir, sub), { recursive: true, mode: 0o700 });

  const json = (...path) => { try { return JSON.parse(readFileSync(join(dir, ...path), 'utf8')); } catch { return null; } };
  const link = () => json('admin');
  // What was done with the link that stands: "spent", it lets nobody in again; "past", the
  // cookies of 1.1.3 it made no longer do.
  const marked = (what, id) => { try { return readFileSync(join(dir, what), 'utf8') === id; } catch { return false; } };
  const set = (what, id) => replace(join(dir, what), id);

  const person = (name) => (NAME.test(name) && name !== HOST ? json('people', `${name}.json`) : null);
  const people = () => readdirSync(join(dir, 'people')).filter((f) => f.endsWith('.json')).sort()
    .flatMap((f) => {
      const name = f.slice(0, -5);
      const p = person(name);
      return p ? [{ name, role: p.role, made: p.made, given: Boolean(p.given) }] : [];
    });
  const owners = () => people().filter((p) => p.role === 'owner').length;

  const sessions = () => readdirSync(join(dir, 'sessions')).filter((f) => !f.includes('.'));
  const forget = (id) => rmSync(join(dir, 'sessions', id), { force: true });
  const drop = (name) => { for (const id of sessions()) if (json('sessions', id)?.name === name) forget(id); };
  const over = (s) => !s || now() - s.made >= MONTH * 1000 || now() - s.used >= UNUSED;

  const taken = (req, value, age) => `${cookie}=${value}; Path=/admin; Max-Age=${age}; HttpOnly; SameSite=Strict${https(req, fronts) ? '; Secure' : ''}`;

  // A new session, and its cookie. of: what ends it when it changes, a password's salt or a link's id.
  function start(req, name, of, freshFor) {
    const mine = [];
    for (const id of sessions()) {
      const s = json('sessions', id);
      if (over(s)) forget(id);
      else if (s.name === name) mine.push({ id, used: s.used });
    }
    mine.sort((a, b) => b.used - a.used).slice(SESSIONS - 1).forEach((s) => forget(s.id));
    const token = randomBytes(32).toString('base64url');
    const id = sha256(token).toString('hex');
    replace(join(dir, 'sessions', id), JSON.stringify({ name, of, made: now(), used: now(), fresh: now() + freshFor }));
    const p = person(name);
    const from = network(playerAddress(req, fronts));
    if (p && p.places?.[0] !== from) {
      const places = [from, ...(p.places ?? []).filter((a) => a !== from)].slice(0, PLACES);
      replace(join(dir, 'people', `${name}.json`), JSON.stringify({ ...p, places }));
    }
    return { id, cookie: taken(req, token, MONTH) };
  }

  function session(value) {
    const id = sha256(value).toString('hex');
    const s = json('sessions', id);
    if (!s) return null;
    const p = s.name === HOST ? null : person(s.name);
    const stands = s.name === HOST ? link()?.id === s.of : p?.salt === s.of;
    if (over(s) || !stands) { forget(id); return null; }
    if (now() - s.used >= HOUR) replace(join(dir, 'sessions', id), JSON.stringify({ ...s, used: now() }));
    return { id, name: s.name, role: p ? p.role : 'owner', fresh: now() < s.fresh, password: Boolean(p), given: Boolean(p?.given) };
  }

  // The cookie 1.1.3 gave for its link, "id.expires.signature": good until somebody has a password.
  // No invitation's name begins with "!", so an invitation's cookie never reads as this one.
  function old(value) {
    const [id, expires, signed, ...more] = value.split('.');
    if (!signed || more.length || !same(Buffer.from(signed), Buffer.from(sign(`!admin.${id}.${expires}`)))) return null;
    if (!(now() / 1000 < Number(expires)) || link()?.id !== id || marked('past', id) || people().length) return null;
    return { name: HOST, role: 'owner', fresh: now() - (Number(expires) - MONTH) * 1000 < LINKED, password: false, given: false };
  }

  // Who asks, or null. current() asks again, after something that may have changed it.
  function claims(req) {
    let tried = 0;
    for (const value of cookies(req, cookie)) {
      const found = value.includes('.') ? old(value) : session(value);
      if (found) return { ...found, address: playerAddress(req, fronts), req, current: () => claims(req) };
      if (++tried === 4) break;
    }
    return null;
  }

  function redeem(req, code) {
    const address = playerAddress(req, fronts);
    if (links.waiting(network(address))) return { status: 429 };
    const made = link();
    if (!made || !same(sha256(code), Buffer.from(made.hash, 'hex')) || marked('spent', made.id)) {
      if (links.refusing(network(address))) return { status: 429 };
      links.count(network(address));
      log(`a wrong admin code from ${address}`);
      record(HOST, 'tried an admin link that does not work', address, true);
      return { status: 403 };
    }
    if (people().length) set('spent', made.id);  // one use, once there are passwords
    log(`the admin page was opened from ${address}`);
    record(HOST, 'signed in with the admin link', address);
    return { status: 204, cookie: start(req, HOST, made.id, LINKED).cookie };
  }

  // Whether this is the password of that name: { name, person }, or { no: [status, said] }. Every
  // try is counted before the work, and a right one is taken off again. session: the one that asks,
  // of somebody who is in already. Such a one, and one who signed in from there before, has a count
  // of their own: whatever strangers try, for that name or from many addresses, they get in.
  async function check(address, said, password, session = null) {
    const name = lower(said).slice(0, 64);
    const found = person(name);
    const from = network(address);
    const counts = session ? [[signedIn, session]]
      : found?.places?.includes(from) ? [[homes, `${name} ${from}`]]
        : [[addresses, from], [found ? known : unknown, name]];
    if (counts.some(([tries, whose]) => tries.refusing(whose))) return { no: WAIT };
    for (const [tries, whose] of counts) tries.count(whose);
    const back = () => { for (const [tries, whose] of counts) tries.back(whose); };
    const salt = found ? Buffer.from(found.salt, 'hex') : nobody;
    const hash = await hashed(typeof password === 'string' ? password : '', salt);
    if (!hash) { back(); return { no: BUSY }; }
    // The password may have changed, or its person gone, while this was worked out.
    const still = found && person(name);
    if (still && still.salt === found.salt && same(hash, Buffer.from(still.hash, 'hex'))) { back(); return { name, person: still }; }
    return { wrong: found ? name : null, no: [403, { error: 'That name and password do not match.' }] };
  }

  // Answers [status, said, headers].
  async function login(req, name, password) {
    const address = playerAddress(req, fronts);
    const found = await check(address, name, password);
    if (found.no) {
      // What was typed for a name may be a password: only a name that exists is written down.
      if (found.wrong !== undefined) {
        log(`a failed sign-in to the admin page from ${address}`);
        record(found.wrong ?? '?', 'failed to sign in', address, true);
      }
      return found.no;
    }
    if (full(found.name)) return FULL;
    record(found.name, 'signed in', address);
    const before = claims(req)?.id;
    if (before) forget(before);
    return [200, {}, { 'Set-Cookie': start(req, found.name, found.person.salt, CONFIRMED).cookie }];
  }

  async function confirm(me, password) {
    if (!me.password) {
      return [403, { error: 'There is no password for this sign-in. Set one on the Admins tab, or open a new link from "d2-host admin".' }];
    }
    const found = await check(me.address, me.name, password, me.id);
    if (found.no) {
      if (found.wrong !== undefined) record(me.name, 'gave a wrong password', me.address, true);
      return found.wrong === undefined ? found.no : [403, { error: 'That is not your password.' }];
    }
    const s = json('sessions', me.id);
    if (!me.current() || !s) return [401, {}];
    replace(join(dir, 'sessions', me.id), JSON.stringify({ ...s, fresh: now() + CONFIRMED }));
    return [200, {}];
  }

  async function write(name, role, password, more = {}) {
    const salt = randomBytes(16);
    const hash = await hashed(password, salt);
    return hash && { role, salt: salt.toString('hex'), hash: hash.toString('hex'), made: new Date(now()).toISOString(), ...more };
  }

  // One's own password; with the link, that of an owner who is new or lost theirs.
  // Answers [status, said, headers], and ends every other session of that person.
  async function setPassword(me, { password, old: present, name: said }) {
    const bad = unfit(password);
    if (bad) return [400, { error: bad }];
    if (full(me.name)) return FULL;
    const byLink = me.name === HOST;
    const name = byLink ? lower(said ?? 'admin') : me.name;
    if (byLink) {
      if (!NAME.test(name) || name === HOST) return [400, { error: 'A name is 1 to 32 letters, digits, "-" or "_", and starts with a letter or digit. "host" is taken.' }];
      if (person(name) && person(name).role !== 'owner') return [409, { error: 'That is a helper’s name. Choose another.' }];
      if (people().length && !me.fresh) return [403, { error: 'The link was opened a while ago: run "d2-host admin" and open the new one.' }];
      if (!person(name) && people().length >= PEOPLE) return [409, { error: 'There are too many people here already.' }];
    } else {
      const found = await check(me.address, name, present, me.id);
      if (found.no) return found.wrong === undefined ? found.no : [403, { error: 'The present password is not right.' }];
    }
    const next = await write(name, 'owner', password);
    if (!next) return BUSY;
    if (!me.current()) return [401, {}];
    const before = person(name);
    if (before) Object.assign(next, { role: before.role, made: before.made });
    replace(join(dir, 'people', `${name}.json`), JSON.stringify(next));
    if (byLink) {
      const id = link()?.id;
      if (id) set('spent', id);
      drop(HOST);
    }
    drop(name);
    record(me.name, byLink ? `set the password of ${name}` : 'changed their password', me.address);
    return [200, {}, { 'Set-Cookie': start(me.req, name, next.salt, CONFIRMED).cookie }];
  }

  // A new person, with a password that is told once, to be passed on.
  async function add(me, said, role) {
    const name = lower(said);
    if (!NAME.test(name) || name === HOST) return [400, { error: 'A name is 1 to 32 letters, digits, "-" or "_", and starts with a letter or digit. "host" is taken.' }];
    if (!ROLES.includes(role)) return [400, { error: 'Somebody is an owner or a helper.' }];
    if (!people().length) return [409, { error: 'Set your own password first.' }];
    if (people().length >= PEOPLE) return [409, { error: 'There are too many people here already.' }];
    const password = randomBytes(12).toString('base64url');
    const next = await write(name, role, password, { given: true });
    if (!next) return BUSY;
    if (me.current()?.role !== 'owner') return [403, { error: 'Only an owner of this server may do that.' }];
    if (!create(join(dir, 'people', `${name}.json`), JSON.stringify(next))) return [409, { error: `${name} is here already.` }];
    return [200, { name, password }];
  }

  // role: what that person becomes, or null to remove them. Never the last owner.
  function change(said, role) {
    const name = lower(said);
    const found = person(name);
    if (!found) return [404, { error: 'There is nobody of that name.' }];
    if (role !== null && !ROLES.includes(role)) return [400, { error: 'Somebody is an owner or a helper.' }];
    if (found.role === 'owner' && role !== 'owner' && owners() < 2) return [409, { error: 'That is the last owner. Make another one first.' }];
    if (role === null) {
      rmSync(join(dir, 'people', `${name}.json`), { force: true });
      drop(name);
    } else replace(join(dir, 'people', `${name}.json`), JSON.stringify({ ...found, role }));
    return [200, {}];
  }

  // Ends this session, or all of this person's. Answers the headers that take the cookie back.
  function logout(me, everywhere) {
    if (me.id) forget(me.id);
    if (everywhere) drop(me.name);
    const id = link()?.id;
    if (me.name === HOST && id && (everywhere || !me.id)) set('past', id);
    record(me.name, everywhere ? 'signed out everywhere' : 'signed out', me.address);
    return { 'Set-Cookie': taken(me.req, '', 0) };
  }

  return { claims, redeem, login, confirm, setPassword, people, add, change, logout };
}

// The server's side. fronts: the trusted proxies (see bridge.mjs, playerAddress).
export function gate(dir, { fronts = [], log = () => {}, now = Date.now } = {}) {
  const { mark, sign } = seal(dir);
  const cookie = `d2invite-${mark}`;
  const { count, refusing, waiting } = limiter(now);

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

  // Every invitation, read again when one came or went: a flood of wrong codes costs no files. A
  // folder changed within the last second may change again without its time showing it.
  let every = null;
  function entries() {
    const { ino, mtimeMs } = statSync(join(dir, 'invites'), { throwIfNoEntry: false }) ?? {};
    if (ino === undefined) return [];  // a restore puts another in its place
    if (!every || every.ino !== ino || every.mtimeMs !== mtimeMs || every.at - mtimeMs < 1000) {
      const at = Date.now();
      every = { ino, mtimeMs, at, list: names(dir).flatMap((name) => {
        const entry = read(dir, name);
        return entry ? [{ name, id: entry.id, hash: Buffer.from(entry.hash, 'hex') }] : [];
      }) };
    }
    return every.list;
  }

  // The answer to a code: { status, cookie? }. Every wrong one looks alike.
  function redeem(req, code) {
    const address = playerAddress(req, fronts);
    if (waiting(address)) return { status: 429 };
    const hash = sha256(code);
    let found = null;
    for (const entry of entries()) if (same(hash, entry.hash)) found = entry;  // every one is compared, found or not
    if (!found) {
      if (refusing(address)) return { status: 429 };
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
    console.log('server. Once somebody has a password it works one time; "admin" makes a new one, "admin off" ends it.\n');
    console.log(link('admin', makeAdmin(dir)));
  } else if (what === 'admin' && name === 'off' && !more.length) {
    rmSync(join(dir, 'admin'), { force: true });
    console.log('No link opens the admin page now; passwords still do. "admin" makes a new link.');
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
