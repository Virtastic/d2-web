// Who may use the admin page, and the record of what they did. The passwords and sessions are
// access.mjs's (adminGate).
//
// The record is record/<yyyy-mm>.log in the access folder, one JSON line each, only ever added to.
// A file that is full becomes <yyyy-mm>.1.log, .2 and so on: nobody can push out what they did by
// doing more. What one person can add in an hour is limited instead.
import { appendFileSync, mkdirSync, readdirSync, renameSync, rmSync, statSync } from 'node:fs';
import { readFile } from 'node:fs/promises';
import { join } from 'node:path';

const KEPT_MS = 90 * 24 * 3600 * 1000;
const FILE_BYTES = 4 << 20;
const FAILED_AN_HOUR = 100;  // failed tries written down, of everybody together
const DONE_AN_HOUR = 600;  // things one person may do
const HOUR = 3600 * 1000;
const TEXT = 300;
const PAGE = 50;
const FILE = /^(\d{4}-\d\d)(?:\.(\d+))?\.log$/;

// What a name or a text holds must not start a line, or turn one around on the screen.
export const tidy = (text) => String(text).replace(/[\x00-\x1f\x7f-\x9f\u061c\u200e\u200f\u2028\u2029\u202a-\u202e\u2066-\u2069]/g, '?').slice(0, TEXT);

export function recordBook(dir, { log = () => {}, now = Date.now } = {}) {
  const folder = join(dir, 'record');
  const month = (t) => new Date(t).toISOString().slice(0, 7);
  let pruned = '';
  let hour = 0;
  let failures = 0;
  const done = new Map();  // who -> how much this hour
  function turn() {
    const current = Math.floor(now() / HOUR);
    if (current !== hour) { hour = current; failures = 0; done.clear(); }
  }
  // Whether somebody has done as much as the record takes of them this hour.
  const full = (who) => { turn(); return (done.get(who) ?? 0) >= DONE_AN_HOUR; };

  function prune() {
    if (pruned === month(now())) return;
    for (const name of readdirSync(folder)) {
      const found = FILE.exec(name);
      if (found && found[1] < month(now() - KEPT_MS)) rmSync(join(folder, name), { force: true });
    }
    pruned = month(now());
  }

  function add(who, what, from, failed = false) {
    turn();
    if (failed) {
      if (++failures > FAILED_AN_HOUR + 1) return;
      if (failures > FAILED_AN_HOUR) [who, what, from] = ['?', 'more failed tries this hour, not listed', ''];
    } else done.set(who, (done.get(who) ?? 0) + 1);
    const line = `${JSON.stringify({ at: now(), who: tidy(who), what: tidy(what), from: tidy(from) })}\n`;
    try {
      mkdirSync(folder, { recursive: true, mode: 0o700 });
      prune();
      const file = join(folder, `${month(now())}.log`);
      const size = statSync(file, { throwIfNoEntry: false })?.size ?? 0;
      if (size + Buffer.byteLength(line) > FILE_BYTES) {
        const last = Math.max(0, ...readdirSync(folder).map((n) => FILE.exec(n)).filter((f) => f?.[1] === month(now())).map((f) => Number(f[2] ?? 0)));
        renameSync(file, join(folder, `${month(now())}.${last + 1}.log`));
      }
      appendFileSync(file, line, { mode: 0o600 });
    } catch (error) { log(`the record was not written: ${error.message}`); }
  }

  // Newest first, PAGE at a time, those with query in the name, the deed or the address.
  async function read({ from = 0, query = '' } = {}) {
    let files = [];
    try { files = readdirSync(folder).map((n) => FILE.exec(n)).filter(Boolean); } catch { /* nothing yet */ }
    const part = (f) => (f[2] === undefined ? Infinity : Number(f[2]));  // the one without a number is written to now
    const names = files.sort((a, b) => (a[1] === b[1] ? (part(a) < part(b) ? 1 : -1) : a[1] < b[1] ? 1 : -1)).map((f) => f[0]);
    const wanted = query.toLowerCase();
    const list = [];
    let skip = from;
    for (const name of names) {
      const lines = (await readFile(join(folder, name), 'utf8').catch(() => '')).split('\n');
      for (let i = lines.length - 1; i >= 0; i--) {
        let entry;
        try { entry = JSON.parse(lines[i]); } catch { continue; }
        if (!(entry.at >= now() - KEPT_MS) || !`${entry.who}\n${entry.what}\n${entry.from}`.toLowerCase().includes(wanted)) continue;
        if (skip) skip--;
        else if (list.length === PAGE) return { list, more: true };
        else list.push(entry);
      }
    }
    return { list, more: false };
  }

  return { add, read, full };
}

export function peoplePart({ door, book, all }) {
  // The page's new state, for who asks as they are now; they may have removed themselves.
  const after = (me, said = {}) => {
    const still = me.current();
    return still ? { ...all(still), ...said } : { locked: true };
  };
  const changed = (me, [status, said, headers]) => [status, status === 200 ? after(me, said) : said, headers];

  return {
    state: (me) => (me.role === 'owner' ? { people: door.people() } : {}),
    posts: {
      password: {
        role: 'helper',
        async act(asked, me) {
          const [status, said, headers] = await door.setPassword(me, asked);
          if (status !== 200) return [status, said];
          // The session is a new one: what the page shows is that one's.
          const value = headers['Set-Cookie'].split(';')[0];
          const next = door.claims({ headers: { ...me.req.headers, cookie: value }, socket: me.req.socket });
          return [200, all(next), headers];
        },
      },
      confirm: { role: 'helper', act: ({ password }, me) => door.confirm(me, password) },
      logout: {
        role: 'helper',
        act: ({ everywhere }, me) => [200, { locked: true }, door.logout(me, everywhere === true)],
      },
      'people-add': {
        again: true,
        async act({ name, role }, me) { return changed(me, await door.add(me, name, role)); },
        record: ({ role }, said) => `added ${said.name} as ${role}`,
      },
      'people-role': {
        again: true,
        act: ({ name, role }, me) => changed(me, door.change(name, role)),
        record: ({ name, role }) => `made ${String(name).trim().toLowerCase()} ${role === 'owner' ? 'an owner' : 'a helper'}`,
      },
      'people-remove': {
        again: true,
        act: ({ name }, me) => changed(me, door.change(name, null)),
        record: ({ name }) => `removed ${String(name).trim().toLowerCase()}`,
      },
      record: {
        async act({ from, query }) {
          return [200, await book.read({ from: Number.isSafeInteger(from) && from > 0 ? from : 0,
            query: typeof query === 'string' ? query.slice(0, 64) : '' })];
        },
      },
    },
  };
}
