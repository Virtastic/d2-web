// Keeps the player's single-player characters on the server as well (saves-store.mjs), where the host
// has it so. The game plays from the browser's copy: before it starts, what is newer on the server is
// fetched; while it runs, each save it finishes is sent.
//
// For each file the page remembers the version both sides last had. The side that still has that one
// takes the other's; where both have changed, the player is asked. A server that cannot be reached
// costs nothing but the copy: the game goes on, and the next visit sends what is missing.
//
// Items move between a character and its stash pages (<name>.d2x), and through the shared stash
// between all characters, so files of different moments must not meet, or items are lost or doubled.
// A character and its pages are therefore one group, taken from one side. Once there is a shared stash
// it links all of them: when that was changed on a side whose files are not all taken, the whole of
// the other side is taken. What changes together is also sent and written together, all or none.
import { SAVED, describe, intact, itemsIn } from './savefile.mjs';
import { JOURNAL, commit, finish, folder, stage } from './saves.mjs';

const KNOWN = 'd2synced';
const WHOSE = 'd2syncedwith';
const EVERY = 5000;       // ms between two looks at the folder
const PATIENCE = 10000;   // ms for an answer
const SETTLE = 300;       // ms the files must lie still: the game writes a character, then its stash
const KEPT_ALIVE = 60000;  // bytes of a request that may outlive its page (the browser's limit is 64 KB)

const hex = (buffer) => [...new Uint8Array(buffer)].map((b) => b.toString(16).padStart(2, '0')).join('');
const hashOf = async (bytes) => hex(await crypto.subtle.digest('SHA-256', bytes));
function base64(bytes) {
  let text = '';
  for (let i = 0; i < bytes.length; i += 0x8000) text += String.fromCharCode(...bytes.subarray(i, i + 0x8000));
  return btoa(text);
}

const isShared = (name) => /\.sss$/i.test(name);
const isKey = (name) => /\.key$/i.test(name);
const isCharacter = (name) => /\.d2s$/i.test(name);
const isPages = (name) => /\.d2x$/i.test(name);
const stem = (name) => name.replace(/\.[^.]*$/, '').toLowerCase();
const groupOf = (name) => (isShared(name) ? 'shared' : isKey(name) ? name.toLowerCase() : stem(name));

// Which files stand or fall together: keys each alone; a character and its pages; and with a shared
// stash, everything.
function unitsOf(names) {
  const linked = names.some(isShared);
  const units = new Map();
  for (const name of names) {
    const id = isKey(name) ? name : linked ? '*' : stem(name);
    if (!units.has(id)) units.set(id, []);
    units.get(id).push(name);
  }
  return { linked, units: [...units.values()] };
}

function known() { try { return JSON.parse(localStorage.getItem(KNOWN)) ?? {}; } catch { return {}; } }
function share(name, hash) {
  const all = known();
  if (hash) all[name.toLowerCase()] = hash; else delete all[name.toLowerCase()];
  localStorage.setItem(KNOWN, JSON.stringify(all));
}
const baseOf = (name) => known()[name.toLowerCase()] ?? '';

// Says of each differing file of a unit which side's goes on, in file.act: 'push' this browser's,
// 'pull' the server's, 'drop' this browser's, or 'leave' it alone.
// file: { name, group, bytes, mine, theirs, gone, past, base }, the hashes '' where there is none.
async function decide(files, linked, ask) {
  for (const f of files) f.act = f.mine === f.theirs ? 'same' : null;

  // Cut short by a crash, or not this game's: the server's is taken, with all that goes with it.
  const damaged = files.filter((f) => f.bytes && !intact(f.name, f.bytes));
  if (damaged.length) {
    for (const f of damaged) f.act = 'leave';
    if (damaged.some((f) => f.theirs)) {
      for (const f of files) if (f.act !== 'same') f.act = f.theirs || f.gone === f.mine ? 'pull' : 'leave';
      return;
    }
  }

  // Pages of no character: left behind by one that was deleted.
  for (const f of files) {
    if (f.act === 'same' || !isPages(f.name)) continue;
    if (!files.some((c) => isCharacter(c.name) && stem(c.name) === stem(f.name) && (c.mine || c.theirs))) f.act = 'drop';
  }
  const rest = files.filter((f) => f.act === null);
  // This browser's is an older one of the server's, even where the page does not remember it: a
  // browser that is killed can lose the last it wrote down.
  const older = (list) => list.some((f) => f.mine) && list.every((f) => !f.mine || (f.theirs && f.past.includes(f.mine)));
  if (older(rest)) {
    for (const f of rest) f.act = 'pull';
    return;
  }
  for (const f of rest) {
    f.here = f.mine !== '' && f.mine !== f.base;
    f.there = f.theirs !== f.base && (f.theirs !== '' || Boolean(f.gone));
  }
  const groups = new Map();
  for (const f of rest) {
    if (!groups.has(f.group)) groups.set(f.group, []);
    groups.get(f.group).push(f);
  }
  for (const [id, group] of groups) {
    // Pages that a new character of an old name no longer has.
    const character = group.find((f) => isCharacter(f.name));
    for (const f of group) if (isPages(f.name) && !f.mine && f.base && character?.here) f.here = f.removed = true;
    if (id !== 'shared' && older(group)) for (const f of group) { f.here = false; f.there = true; }
  }
  // The server's characters were put back to an earlier time, from before there was this stash.
  if (linked && rest.some((f) => isCharacter(f.name) && f.there && f.theirs)) {
    for (const f of rest) if (isShared(f.name) && f.base && !f.theirs && !f.gone) f.there = f.rolledBack = true;
  }

  const changed = (group, side) => Boolean(group?.some((f) => f[side]));
  const take = (group, side) => { for (const f of group) f.act = side === 'here' ? 'push' : 'pull'; };
  const conflicts = [...groups].filter(([, g]) => changed(g, 'here') && changed(g, 'there'));
  const askable = conflicts.filter(([, g]) => !isKey(g[0].name));
  const shared = groups.get('shared');
  if (askable.length && linked && (changed(shared, 'here') || changed(shared, 'there'))) {
    // One question for all of it. What only the losing side changed stays, where that side left the
    // shared stash alone.
    const winner = await ask.set(rest.filter((f) => isCharacter(f.name) || isShared(f.name))) ? 'there' : 'here';
    const loser = winner === 'here' ? 'there' : 'here';
    const lost = changed(shared, loser);
    for (const [id, group] of groups) {
      take(group, !lost && !isKey(id) && changed(group, loser) && !changed(group, winner) ? loser : winner);
      for (const f of group) f.chosen = f.whole = true;
    }
  } else {
    for (const [, group] of conflicts) {
      const key = isKey(group[0].name);
      const character = files.find((f) => isCharacter(f.name) && f.group === group[0].group);
      // Deleted on the server and played here: it comes back.
      const side = key ? 'there' : !character?.theirs ? 'here' : await ask.one(character) ? 'there' : 'here';
      take(group, side);
      for (const f of group) f.chosen = true;
    }
  }
  for (const group of groups.values()) {
    if (group[0].act) continue;
    const [here, there] = [changed(group, 'here'), changed(group, 'there')];
    if (here !== there) take(group, here ? 'here' : 'there');
    else for (const f of group) f.act = f.mine ? 'push' : 'pull';
  }

  // A side that has no file of the name: whether that means the file is to go.
  for (const f of rest) {
    if (f.act === 'push' && !f.mine && !(f.removed || (f.chosen && f.there && f.theirs))) f.act = 'pull';
    if (f.act === 'pull' && !f.theirs) {
      const goes = f.gone || f.rolledBack || (f.chosen && f.here)
        || (isPages(f.name) && f.base && files.some((c) => isCharacter(c.name) && c.group === f.group && c.theirs));
      if (!goes) f.act = 'push';  // the server lost it
    }
  }
}

// url: of the server's /saves. choose(two): true when the player takes the server's version, two being
// { name, here, there } of one character, or { set: true, here, there } with lists of what differs,
// characters and shared stashes, when the shared stash ties them together. tell(state): what the page
// can show, { ok, name, code }.
export function serverSaves(player, { url, choose, tell }) {
  const seen = new Map();     // file -> how it looked when it was last dealt with
  const missing = new Map();  // file -> looks at which it was not there
  const half = new Map();     // file -> looks at which it was not whole
  const apart = new Set();    // changed on the server while this page is open
  const state = { ok: false, name: null, code: null };
  const report = (ok) => { state.ok = ok && !apart.size; tell(state); };

  const ask = (name, options = {}, size = 0) => fetch(name ? `${url}/${name}` : url, { cache: 'no-store', signal: AbortSignal.timeout(PATIENCE + Math.ceil(size / 20)), ...options });
  const ifMatch = (hash) => (hash ? { 'If-Match': `"${hash}"` } : {});

  async function files() {
    const found = new Map();
    let writing = false;
    for await (const [name, handle] of (await folder(player)).entries()) {
      if (handle.kind !== 'file') continue;
      if (name === JOURNAL || /\.(d2x|sss)\.new$/i.test(name)) writing = true;  // the game is writing a stash
      if (SAVED.test(name)) found.set(name.toLowerCase(), { name, handle });
    }
    return { found, writing };
  }
  const read = async (handle) => new Uint8Array(await (await handle.getFile()).arrayBuffer());
  const looksOf = (file) => `${file.lastModified}:${file.size}`;

  // Sends a file over the version `over` of the server's.
  async function send(name, bytes, over) {
    const answer = await ask(name, { method: 'PUT', headers: { 'Content-Type': 'application/octet-stream', ...ifMatch(over) }, body: bytes, keepalive: bytes.length < KEPT_ALIVE }, bytes.length);
    if (answer.ok) return true;
    if (answer.status !== 412) throw new Error(`${name} was not taken (${answer.status})`);
    const { hash } = await answer.json();
    return hash === await hashOf(bytes);  // another tab was quicker with the same
  }

  // Sends what changed, { name, over, bytes } with no bytes for one to delete. Several go in one
  // request, which the server takes whole or not at all. False when the server has another version.
  async function push(changes) {
    if (changes.length === 1 && changes[0].bytes) return send(changes[0].name, changes[0].bytes, changes[0].over);
    const body = JSON.stringify({ files: changes.map(({ name, over, bytes }) => ({ name, over, data: bytes && base64(bytes) })) });
    const answer = await ask('', { method: 'PUT', headers: { 'Content-Type': 'application/json' }, body, keepalive: body.length < KEPT_ALIVE }, body.length);
    if (answer.status === 412) return false;
    if (!answer.ok) throw new Error(`${changes.map((c) => c.name).join(', ')} were not taken (${answer.status})`);
    return true;
  }

  // The server's file, as the version the list named: a newer one belongs to another moment.
  async function fetchFile(name, hash) {
    const answer = await ask(name);
    if (!answer.ok) throw new Error(`${name} cannot be read (${answer.status})`);
    const bytes = new Uint8Array(await answer.arrayBuffer());
    if (!intact(name, bytes) || await hashOf(bytes) !== hash) throw new Error(`${name} did not arrive whole`);
    return bytes;
  }

  async function settle(names, here, there, linked) {
    const list = [];
    for (const key of names) {
      const [mine, theirs] = [here.get(key), there.get(key)];
      const name = mine?.name ?? theirs.name;
      const bytes = mine ? await read(mine.handle) : null;
      list.push({ name, group: groupOf(key), bytes, mine: bytes ? await hashOf(bytes) : '', theirs: theirs?.hash ?? '', gone: theirs?.gone, past: theirs?.past ?? [], base: baseOf(name) });
    }
    const theirsOf = async (f) => (f.fetched ??= await fetchFile(f.name, f.theirs));
    await decide(list, linked, {
      one: async (f) => choose({ name: f.name.replace(/\.d2s$/i, ''), here: describe(f.bytes), there: describe(await theirsOf(f)) }),
      set: async (differing) => {
        const each = async (side) => {
          const said = [];
          for (const f of differing) {
            const bytes = side === 'here' ? f.bytes : f.theirs && await theirsOf(f);
            if (isShared(f.name)) said.push({ name: /_HC_/i.test(f.name) ? 'hardcore shared stash' : 'shared stash', items: bytes ? itemsIn(f.name, bytes) || 0 : 0 });
            else if (bytes) said.push({ name: f.name.replace(/\.d2s$/i, ''), ...describe(bytes) });
          }
          return said;
        };
        return choose({ set: true, here: await each('here'), there: await each('there') });
      },
    });

    const sends = [];
    const writes = [];
    const removes = [];
    const replaced = [];
    for (const f of list) {
      if (f.act === 'pull' && f.theirs) writes.push([f.name, await theirsOf(f)]);
      else if ((f.act === 'pull' || f.act === 'drop') && f.mine) removes.push(f.name);
      if (f.act === 'push') sends.push({ name: f.name, over: f.theirs, bytes: f.mine ? f.bytes : null });
      // Nothing of a side that lost a whole set is thrown away: the page lists the copies.
      if (f.act === 'pull' && f.mine && ((f.whole && f.here) || f.rolledBack)) replaced.push([f.name, f.bytes]);
      if (f.whole && f.act === 'push' && f.theirs && f.there) replaced.push([f.name, await theirsOf(f)]);
      if (f.act === 'drop' && f.mine) replaced.push([f.name, f.bytes]);
    }
    await stage(player, writes);
    if (sends.length && !await push(sends)) {
      for (const f of list) apart.add(f.name.toLowerCase());
      return false;
    }
    await commit(player, writes.map(([name]) => name), removes, replaced);
    for (const f of list) {
      if (f.act === 'same' || f.act === 'push') share(f.name, f.mine);
      else if (f.act === 'pull') share(f.name, f.theirs);
      else if (f.act === 'drop') share(f.name, '');
    }
    return true;
  }

  // Before the game starts.
  async function begin() {
    let ok = true;
    try {
      await finish(player);  // a change of several files that the last visit did not get through
      const answer = await ask('');
      if (!answer.ok) throw new Error(`the server answered ${answer.status}`);
      const said = await answer.json();
      Object.assign(state, { name: said.name ?? null, code: said.code ?? null });
      // Another player's characters than the last time: nothing has been shared with these yet.
      if (localStorage.getItem(WHOSE) !== said.id) {
        localStorage.removeItem(KNOWN);
        localStorage.setItem(WHOSE, said.id);
      }
      const there = new Map(said.files.map((f) => [f.name.toLowerCase(), f]));
      const { found: here } = await files();
      const { linked, units } = unitsOf([...new Set([...here.keys(), ...there.keys()])]);
      for (const names of units) {
        try { if (!await settle(names, here, there, linked)) ok = false; } catch (e) { ok = false; console.warn(`Characters on the server: ${e.message}`); }
      }
    } catch (e) { ok = false; console.warn(`Characters on the server: ${e.message}`); }
    report(ok);
    watch();
  }

  // Sends what the game has saved of one unit, once all of it is written. False when a file of it
  // stays unreadable.
  async function sendUnit(names, here, linked) {
    const changes = [];
    const deleted = [];
    const looked = new Map();
    let wait = false;
    let ok = true;
    for (const key of names) {
      const found = here.get(key);
      if (!found) {
        // Deleted in the game, once it is gone at two looks: only what this page has itself seen
        // there. A browser that cleared its storage has deleted no character. The shared stash is
        // never deleted: the next visit brings it back.
        if (!seen.has(key) || isShared(key)) continue;
        missing.set(key, (missing.get(key) ?? 0) + 1);
        if (missing.get(key) < 2) wait = true; else deleted.push({ key, name: seen.get(key).name });
        continue;
      }
      const file = await found.handle.getFile();
      const looks = looksOf(file);
      looked.set(key, looks);
      if (seen.get(key)?.looks === looks) continue;
      const bytes = new Uint8Array(await file.arrayBuffer());
      if (!intact(found.name, bytes)) {  // being written: at the next look
        half.set(key, (half.get(key) ?? 0) + 1);
        if (half.get(key) > 2) ok = false;
        wait = true;
        continue;
      }
      half.delete(key);
      const hash = await hashOf(bytes);
      if (hash === baseOf(found.name)) seen.set(key, { name: found.name, looks });
      else changes.push({ key, name: found.name, bytes, hash, looks, over: baseOf(found.name) });
    }
    if (wait) return ok;
    // A deleted character's pages go with it.
    const sent = changes.filter((c) => !isPages(c.name) || !deleted.some((d) => isCharacter(d.name) && stem(d.name) === stem(c.name)));
    if (!sent.length && !deleted.length) return ok;

    // A character whose stash is not written yet must not be sent with the old one.
    if (linked || names.some(isPages)) {
      await new Promise((done) => { setTimeout(done, SETTLE); });
      const again = await files();
      if (again.writing) return ok;
      for (const key of names) {
        const found = again.found.get(key);
        if ((found ? looksOf(await found.handle.getFile()) : undefined) !== looked.get(key)) return ok;
      }
    }

    const done = () => {
      for (const c of sent) { share(c.name, c.hash); seen.set(c.key, { name: c.name, looks: c.looks }); }
      for (const d of deleted) { share(d.name, ''); seen.delete(d.key); missing.delete(d.key); }
    };
    if (!sent.length && deleted.length === 1) {
      const [{ key, name }] = deleted;
      const answer = await ask(key, { method: 'DELETE', headers: ifMatch(baseOf(name)) });
      if (!answer.ok && answer.status !== 412) throw new Error(String(answer.status));
      done();
    } else if (await push([...sent, ...deleted.map((d) => ({ name: d.name, over: baseOf(d.name), bytes: null }))])) {
      done();
    } else {
      for (const c of [...sent, ...deleted]) apart.add(c.key);
    }
    return ok;
  }

  let looking = null;
  const look = () => (looking ??= once().finally(() => { looking = null; }));
  async function once() {
    let ok = true;
    const now = await files().catch(() => null);
    if (!now || now.writing) return;
    const here = now.found;
    for (const key of here.keys()) missing.delete(key);
    const { linked, units } = unitsOf([...new Set([...here.keys(), ...seen.keys()])]);
    for (const names of units) {
      // What is linked to a file that is apart would be sent without it: the next visit settles both.
      if (names.some((n) => apart.has(n)) || (linked && !isKey(names[0]) && [...apart].some((n) => !isKey(n)))) continue;
      try {
        if (!await sendUnit(names, here, linked)) ok = false;
      } catch (e) {
        if (e.name === 'NotFoundError' || e.name === 'NotReadableError') continue;  // the game is at it
        ok = false;
      }
    }
    report(ok);
  }
  function watch() {
    setInterval(look, EVERY);
    // A tab that is left may be closed next.
    document.addEventListener('visibilitychange', () => { if (document.hidden) look(); });
  }

  return { begin, look };
}

// The link another browser of the player's made: #characters=<code>. Answers what to say of it, or null.
export async function takeLink(url, sure) {
  const code = /^#characters=([\w-]+)$/.exec(location.hash)?.[1];
  if (!code) return null;
  history.replaceState(null, '', location.pathname + location.search);
  if (!sure()) return null;
  try {
    const answer = await fetch(url, { method: 'POST', body: code, cache: 'no-store', signal: AbortSignal.timeout(PATIENCE) });
    if (answer.ok) return null;
    return answer.status === 429 ? 'Too many tries. Wait a few minutes and open the link again.' : 'This link of a player’s characters does not work here.';
  } catch { return 'The server did not answer. Open the link again.'; }
}
