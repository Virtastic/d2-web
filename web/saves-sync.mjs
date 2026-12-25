// Keeps the player's single-player characters on the server as well (saves-store.mjs), where the host
// has it so. The game plays from the browser's copy: before it starts, what is newer on the server is
// fetched; while it runs, each save it finishes is sent.
//
// For each file the page remembers the version both sides last had. The side that still has that one
// takes the other's; where both have changed, the player is asked. A server that cannot be reached
// costs nothing but the copy: the game goes on, and the next visit sends what is missing.
import { SAVED, describe, whole } from './savefile.mjs';
import { folder, put } from './saves.mjs';

const SHARED = 'd2synced';
const WHOSE = 'd2syncedwith';
const EVERY = 5000;     // ms between two looks at the folder
const PATIENCE = 10000;  // ms for an answer

const hex = (buffer) => [...new Uint8Array(buffer)].map((b) => b.toString(16).padStart(2, '0')).join('');
const hashOf = async (bytes) => hex(await crypto.subtle.digest('SHA-256', bytes));

function shared() { try { return JSON.parse(localStorage.getItem(SHARED)) ?? {}; } catch { return {}; } }
function share(name, hash) {
  const all = shared();
  if (hash) all[name.toLowerCase()] = hash; else delete all[name.toLowerCase()];
  localStorage.setItem(SHARED, JSON.stringify(all));
}
const sharedOf = (name) => shared()[name.toLowerCase()] ?? '';

// url: of the server's /saves. choose({ name, here, there }): true when the player takes the server's
// version. tell(state): what the page can show, { ok, name, code }.
export function serverSaves(player, { url, choose, tell }) {
  const seen = new Map();    // file -> how it looked when it was last dealt with
  const missing = new Map();  // file -> looks at which it was not there
  const apart = new Set();   // changed on the server while this page is open
  const state = { ok: false, name: null, code: null };
  const report = (ok) => { state.ok = ok && !apart.size; tell(state); };

  const ask = (name, options = {}) => fetch(name ? `${url}/${name}` : url, { cache: 'no-store', signal: AbortSignal.timeout(PATIENCE), ...options });
  const ifMatch = (hash) => (hash ? { 'If-Match': `"${hash}"` } : {});

  async function files() {
    const found = new Map();
    for await (const [name, handle] of (await folder(player)).entries()) {
      if (handle.kind === 'file' && SAVED.test(name)) found.set(name.toLowerCase(), { name, handle });
    }
    return found;
  }
  const read = async (handle) => new Uint8Array(await (await handle.getFile()).arrayBuffer());
  const complete = (name, bytes) => bytes.length > 0 && (!/\.d2s$/i.test(name) || whole(bytes));

  // Sends a file over the version `over` of the server's.
  async function send(name, bytes, over) {
    const answer = await ask(name, { method: 'PUT', headers: { 'Content-Type': 'application/octet-stream', ...ifMatch(over) }, body: bytes, keepalive: true });
    if (answer.ok) { share(name, (await answer.json()).hash); return true; }
    if (answer.status !== 412) throw new Error(`${name} was not taken (${answer.status})`);
    const { hash } = await answer.json();
    if (hash !== await hashOf(bytes)) return false;
    share(name, hash);  // another tab was quicker with the same
    return true;
  }
  async function fetchFrom(name, as) {
    const answer = await ask(name);
    if (!answer.ok) throw new Error(`${name} cannot be read (${answer.status})`);
    const bytes = new Uint8Array(await answer.arrayBuffer());
    if (!complete(name, bytes)) throw new Error(`${name} did not arrive whole`);
    return { bytes, keep: async () => { await put(player, as ?? name, bytes); share(name, await hashOf(bytes)); } };
  }

  async function settle(here, there) {
    const name = here?.name ?? there.name;
    if (!here) { if (there.hash) await (await fetchFrom(there.name)).keep(); return; }
    const bytes = await read(here.handle);
    const mine = await hashOf(bytes);
    const last = sharedOf(name);
    if (there?.hash === mine) { share(name, mine); return; }
    if (there?.gone === mine && last === mine) {
      await (await folder(player)).removeEntry(here.name);
      share(name, null);
      return;
    }
    if (!complete(name, bytes)) {  // cut short by a crash, or not this game's
      if (there?.hash) await (await fetchFrom(there.name, here.name)).keep();
      return;
    }
    if (!there?.hash) { await send(name, bytes, ''); return; }
    if (there.hash === last) { await send(name, bytes, last); return; }
    const other = await fetchFrom(there.name, here.name);
    // This browser's is an older one of the server's, even where the page does not remember it: a
    // browser that is killed can lose the last it wrote down.
    const older = last === mine || there.past.includes(mine);
    const ours = !older && /\.d2s$/i.test(name)
      && !await choose({ name: name.replace(/\.d2s$/i, ''), here: describe(bytes), there: describe(other.bytes) });
    if (ours) await send(name, bytes, there.hash); else await other.keep();
  }

  // Before the game starts.
  async function begin() {
    let ok = true;
    try {
      const answer = await ask('');
      if (!answer.ok) throw new Error(`the server answered ${answer.status}`);
      const said = await answer.json();
      Object.assign(state, { name: said.name ?? null, code: said.code ?? null });
      // Another player's characters than the last time: nothing has been shared with these yet.
      if (localStorage.getItem(WHOSE) !== said.id) {
        localStorage.removeItem(SHARED);
        localStorage.setItem(WHOSE, said.id);
      }
      const there = new Map(said.files.map((f) => [f.name.toLowerCase(), f]));
      const here = await files();
      for (const name of new Set([...here.keys(), ...there.keys()])) {
        try { await settle(here.get(name), there.get(name)); } catch (e) { ok = false; console.warn(`Characters on the server: ${e.message}`); }
      }
    } catch (e) { ok = false; console.warn(`Characters on the server: ${e.message}`); }
    report(ok);
    watch();
  }

  let looking = null;
  const look = () => (looking ??= once().finally(() => { looking = null; }));
  async function once() {
    let ok = true;
    const here = await files().catch(() => null);
    if (!here) return;
    for (const [key, { name, handle }] of here) {
      missing.delete(key);
      if (apart.has(key)) continue;
      try {
        const file = await handle.getFile();
        const looks = `${file.lastModified}:${file.size}`;
        if (seen.get(key) === looks) continue;
        const bytes = new Uint8Array(await file.arrayBuffer());
        if (!complete(name, bytes)) continue;  // being written: at the next look
        const last = sharedOf(name);
        if (await hashOf(bytes) !== last && !await send(name, bytes, last)) apart.add(key);
        seen.set(key, looks);
      } catch (e) {
        if (e.name === 'NotFoundError' || e.name === 'NotReadableError') continue;  // the game is at it
        ok = false;
      }
    }
    // Deleted in the game, once it is gone at two looks: only what this page has itself seen there. A
    // browser that cleared its storage has deleted no character.
    for (const key of [...seen.keys()]) {
      if (here.has(key)) continue;
      missing.set(key, (missing.get(key) ?? 0) + 1);
      if (missing.get(key) < 2) continue;
      try {
        const answer = await ask(key, { method: 'DELETE', headers: ifMatch(sharedOf(key)) });
        if (!answer.ok && answer.status !== 412) throw new Error(String(answer.status));
        share(key, null);
        seen.delete(key);
        missing.delete(key);
      } catch { ok = false; }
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
