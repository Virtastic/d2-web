// The server's backups: one a day by itself, those made by hand, and putting one back.
//
// A backup is one tar file in D2_ACCESS_DIR/backups, "<time>-<why>.tar", with the folders
//   realm/    the Battle.net accounts and characters, as the realm gives them
//   saves/    the single-player characters (saves-store.mjs)
//   access/   the invitations and the settings
// The cookies' key, the admins with their passwords and their sessions are left out: whoever holds
// a backup, or sends one in, gets no way into the admin page by it.
import {
  closeSync, createReadStream, existsSync, fsyncSync, mkdirSync, openSync, readdirSync, readFileSync, renameSync, rmSync,
  statfsSync, statSync, writeFileSync, writeSync,
} from 'node:fs';
import { dirname, join } from 'node:path';
import { BadTar, END, entries, entry } from './admin-tar.mjs';
import { backup, restore } from './realm-admin.mjs';
import { SAVED, STASH, mostOf, wholeStash } from './savefile.mjs';
import { VALUES, replace } from './settings.mjs';

const DAY = 24 * 3600 * 1000;
const DAILY = 7;
const WEEKLY = 4;
const OTHERS = 30 * DAY;           // by hand, before a restore or a season's end, sent in
const OLD = 2 * DAY;               // the page warns when the last good one is older
const LARGEST = 1024 ** 3;         // of a file sent in, as the realm takes it
const PIECE = 8 * 1024 * 1024;
const SPARE = 32 * 1024 * 1024;    // left free on the disk
const LOOK = 10 * 60 * 1000;
const NAME = /^(\d{4}-\d\d-\d\dT)(\d\d)-(\d\d)-(\d\d\.\d{3}Z)-([a-z]+(?:-[a-z]+)*)\.tar$/;
const INVITED = /^[A-Za-z0-9][A-Za-z0-9_-]{0,31}$/;  // as access.mjs has a name
const PLAYER = /^[0-9a-f]{32}$/;
const SWAPPED = ['saves', 'invites', 'used'];

// A sentence for the host.
export class Refusal extends Error {}
const refuse = (text) => { throw new Refusal(text); };

// dir: the access folder. control: the realm's socket, or empty. characters: saves-store.mjs, or null.
export function keeper({ dir, control = '', characters = null, log = () => {}, now = Date.now }) {
  const folder = join(dir, 'backups');
  const staging = join(dir, 'restore-new');
  const aside = join(dir, 'restore-old');
  const journal = join(dir, 'restore.swap');
  mkdirSync(folder, { recursive: true, mode: 0o700 });
  for (const name of readdirSync(folder)) if (name.startsWith('.')) rmSync(join(folder, name), { force: true });
  swap();
  rmSync(staging, { recursive: true, force: true });

  let failed = null;  // why the last attempt did, until one does not
  let busy = 0;
  let last = Promise.resolve();
  // One thing at a time touches the backups.
  function alone(work) {
    busy++;
    const done = last.then(work).finally(() => { busy--; });
    last = done.catch(() => {});
    return done;
  }

  function list() {
    return readdirSync(folder).flatMap((name) => {
      const found = NAME.exec(name);
      if (!found) return [];
      const size = statSync(join(folder, name), { throwIfNoEntry: false })?.size;
      return size === undefined ? [] : [{ name, time: Date.parse(`${found[1]}${found[2]}:${found[3]}:${found[4]}`), why: found[5], size }];
    }).sort((a, b) => b.time - a.time);
  }
  const path = (name) => (list().some((b) => b.name === name) ? join(folder, name) : refuse('There is no such backup.'));
  function named(why) {
    for (let at = now(); ; at++) {
      const name = `${new Date(at).toISOString().replaceAll(':', '-')}-${why}.tar`;
      if (!existsSync(join(folder, name))) return name;
    }
  }
  const room = (need) => {
    const { bavail, bsize } = statfsSync(folder);
    if (bavail * bsize < need + SPARE) refuse('There is not enough room on the server’s disk.');
  };

  // 7 daily and the last of each of 4 weeks before those; the others for 30 days; the newest always.
  function rotate() {
    const all = list();
    const daily = all.filter((b) => b.why === 'daily');
    const weeks = new Set();
    const keep = new Set([all.find((b) => b.why !== 'uploaded'), ...daily.slice(0, DAILY)]);
    for (const b of daily.slice(DAILY)) {
      const week = Math.floor((b.time / DAY + 3) / 7);  // from Monday
      if (!weeks.has(week) && weeks.size < WEEKLY) { weeks.add(week); keep.add(b); }
    }
    for (const b of all) {
      if (keep.has(b) || (b.why !== 'daily' && now() - b.time < OTHERS)) continue;
      rmSync(join(folder, b.name), { force: true });
    }
  }

  // The realm's data folder and the saved characters come as tars of their own: by way of a file.
  async function take(fd, prefix, fill) {
    const part = join(folder, '.part');
    const to = openSync(part, 'w', 0o600);
    try {
      await fill(to);
      writeFileSync(fd, entry(`${prefix}/`));
      for await (const e of entries(part)) writeFileSync(fd, entry(`${prefix}/${e.name}`, e.data, e.time));
    } finally {
      closeSync(to);
      rmSync(part, { force: true });
    }
  }

  async function write(why, { realm = true } = {}) {
    room(2 * (list()[0]?.size ?? 0));
    const half = join(folder, '.half');
    const fd = openSync(half, 'w', 0o600);
    try {
      try {
        if (control && realm) {
          await take(fd, 'realm', (to) => backup(control, { write: (p) => { writeFileSync(to, p); return true; } }, () => {}));
        }
        if (characters) {
          await take(fd, 'saves', async (to) => { for (const p of characters.tar()) writeFileSync(to, p); });
        }
        writeFileSync(fd, entry('access/'));
        const file = (name) => {
          try { writeFileSync(fd, entry(`access/${name}`, readFileSync(join(dir, name)), statSync(join(dir, name)).mtimeMs / 1000)); } catch (error) {
            if (error.code !== 'ENOENT') throw error;  // ended meanwhile
          }
        };
        for (const sub of ['invites', 'used']) {
          writeFileSync(fd, entry(`access/${sub}/`));
          for (const name of existsSync(join(dir, sub)) ? readdirSync(join(dir, sub)).sort() : []) if (INVITED.test(name)) file(`${sub}/${name}`);
        }
        file('settings.json');
        writeFileSync(fd, END);
        fsyncSync(fd);
      } finally { closeSync(fd); }
      // It counts once it reads back whole.
      for await (const e of entries(half)) void e;
      const name = named(why);
      renameSync(half, join(folder, name));
      sync(folder);
      log(`backup: ${name}, ${statSync(join(folder, name)).size} bytes`);
      rotate();
      return name;
    } finally { rmSync(half, { force: true }); }
  }

  const said = (error) => {
    if (error instanceof Refusal || error instanceof BadTar) return error.message;
    if (['ENOENT', 'ECONNREFUSED'].includes(error.code) && error.syscall === 'connect') return 'The Battle.net realm did not answer. It may be starting: try again in a moment.';
    return `It did not work (${error.code ?? error.message}).`;
  };
  async function attempt(why) {
    try {
      const name = await write(why);
      failed = null;
      return name;
    } catch (error) {
      if (failed !== said(error)) log(`backup: not made (${error.code ?? error.message})`);
      failed = said(error);
      throw error;
    }
  }
  const make = (why = 'manual') => alone(() => attempt(why));

  // The daily one, when it is due. Says nothing to anybody when it cannot be made: the next look
  // tries again, and the page warns once the last one is old.
  async function tick() {
    if (busy) return;
    const daily = list().find((b) => b.why === 'daily');
    if (daily && now() - daily.time < DAY - LOOK / 2) return;
    await make('daily').catch(() => {});
  }

  function state() {
    const all = list();
    const good = all.find((b) => b.why !== 'uploaded');
    return { list: all, stale: good ? now() - good.time > OLD : Boolean(failed), failed };
  }

  const remove = (name) => alone(() => rmSync(path(name)));

  // Reads a file through, whole or not at all, and says what is in it. With `to`, unpacks it
  // there: the invitations, settings and saves in folders, the realm's part as a tar of its own.
  async function read(file, to = null) {
    let layout = null;
    const parts = new Set();
    const realm = to && openSync(join(to, 'realm.tar'), 'w', 0o600);
    const other = () => refuse('The file holds something this server never writes. Nothing was changed.');
    const put = (name, data) => {
      if (!to) return;
      mkdirSync(dirname(join(to, name)), { recursive: true, mode: 0o700 });
      if (name.endsWith('/')) mkdirSync(join(to, name), { recursive: true, mode: 0o700 });
      else writeFileSync(join(to, name), data, { mode: 0o600, flag: 'wx' });
    };
    const json = (data) => { try { return JSON.parse(data.toString('utf8')); } catch { return other(); } };
    try {
      for await (const e of entries(file)) {
        // Also the two downloads of the page: the realm's folder alone, and the characters alone.
        layout ??= /^(realm|saves|access)\/$/.test(e.name) ? 'all' : e.name === 'accounts/' ? 'realm' : PLAYER.test(e.name.slice(0, -1)) ? 'saves' : other();
        const name = layout === 'all' ? e.name : `${layout}/${e.name}`;
        const [part, ...rest] = name.split('/');
        const inside = rest.join('/');
        if (part === 'realm') {
          parts.add('realm');
          if (inside && realm !== null) writeFileSync(realm, entry(inside, e.data, e.time));
        } else if (part === 'saves') {
          parts.add('saves');
          if (!inside) put('saves/');
          else {
            const [player, saved, ...more] = inside.split('/');
            if (!PLAYER.test(player) || more.length) other();
            if (saved) {
              const file = saved.replace(/\.(past|gone)$/, '');
              if (e.data.length > mostOf(file === saved ? file : '') || !(saved === 'who.json' || SAVED.test(file))) other();
              // A cut or damaged stash is never taken.
              if (file === saved && STASH.test(file) && !wholeStash(file, e.data)) refuse(`The stash file ${file} in it is damaged. Nothing was changed.`);
            }
            put(name, e.data);
          }
        } else if (part === 'access') {
          parts.add('access');
          const [sub, who, ...more] = inside.split('/');
          if (!inside) continue;
          if (inside === 'settings.json') json(e.data);
          else if ((sub !== 'invites' && sub !== 'used') || who === undefined || more.length || e.data.length > 512 || (who && !INVITED.test(who))) other();
          else if (who && sub === 'invites') {
            const said_ = json(e.data);
            if (typeof said_?.id !== 'string' || !/^[0-9a-f]{64}$/.test(said_.hash)) other();
          }
          put(inside, e.data);
        } else other();
      }
      if (realm !== null) writeFileSync(realm, END);
    } finally { if (realm !== null) closeSync(realm); }
    if (!parts.size) refuse('There is nothing in that file.');
    return parts;
  }

  // Puts what was unpacked in place, each folder by renames: a start after a crash finishes it.
  function swap(items) {
    if (items) {
      rmSync(aside, { recursive: true, force: true });
      mkdirSync(aside, { mode: 0o700 });
      replace(journal, JSON.stringify(items));
    } else if (!existsSync(journal)) return;
    for (const item of items ?? JSON.parse(readFileSync(journal, 'utf8'))) {
      if (!SWAPPED.includes(item) || !existsSync(join(staging, item))) continue;
      // One that is aside already: what is in place now was made since, empty, by the start.
      if (existsSync(join(aside, item))) rmSync(join(dir, item), { recursive: true, force: true });
      else if (existsSync(join(dir, item))) renameSync(join(dir, item), join(aside, item));
      renameSync(join(staging, item), join(dir, item));
    }
    sync(dir);
    rmSync(journal);
    rmSync(aside, { recursive: true, force: true });
    characters?.recount();
  }

  // what: 'all', 'account' or 'characters'. host: the settings' side of host.mjs. Answers notes
  // for the page; throws Refusal, and then nothing has changed.
  function putBack(name, what, account, host) {
    return alone(async () => {
      const file = path(name);
      if (!['all', 'account', 'characters'].includes(what)) refuse('Say what to restore.');
      if (what === 'account' && !/^[A-Za-z0-9_-]{2,15}$/.test(account)) refuse('Type the account’s name.');
      room(2 * statSync(file).size);
      rmSync(staging, { recursive: true, force: true });
      mkdirSync(staging, { mode: 0o700 });
      try {
        const parts = await read(file, staging);
        const notes = [];
        const realm = what !== 'characters' && control && parts.has('realm');
        if (what === 'account' && !realm) refuse('That backup, or this server, has no Battle.net accounts.');
        if (what === 'characters' && !(characters && parts.has('saves'))) refuse('That backup, or this server, has no single-player characters.');
        if (what === 'all' && parts.has('realm') && !control) notes.push('Battle.net is off on this server: its accounts were left out.');
        const before = async () => {
          try { await write('before-restore'); } catch (error) {
            // Single-player characters do not wait for a realm that is away.
            if (what !== 'characters') throw error;
            await write('before-restore', { realm: false });
          }
        };
        if (realm) {
          const tar = join(staging, 'realm.tar');
          const words = what === 'account' ? ['restore-account', account] : ['restore'];
          const answer = await restore(control, words, statSync(tar).size, createReadStream(tar), before);
          if (!answer.restored) refuse(answer.error ?? 'The realm did not restore it.');
        } else await before();
        if (what !== 'account') {
          const items = SWAPPED.filter((item) => (item === 'saves' ? characters : what === 'all') && existsSync(join(staging, item)));
          if (items.length) swap(items);
        }
        if (what === 'all') await settings(join(staging, 'settings.json'), host, notes);
        log(`backup: restored ${what} from ${name}`);
        return notes;
      } catch (error) {
        if (error instanceof Refusal) throw error;
        log(`backup: restore of ${name} failed (${error.code ?? error.message})`);
        throw new Refusal(said(error));
      } finally { if (!existsSync(journal)) rmSync(staging, { recursive: true, force: true }); }
    });
  }

  // The invitations a backup would bring in that do not work now. The page names them before
  // everything is restored: whoever made the file may have put one in for themselves, also under
  // the name of somebody invited, whose link of now it ends ("replaced").
  async function look(name) {
    const invites = [];
    const replaced = [];
    for await (const e of entries(path(name))) {
      const who = /^access\/invites\/(.+)$/.exec(e.name)?.[1];
      if (!who || !INVITED.test(who)) continue;
      const hash = (text) => { try { return JSON.parse(text).hash; } catch { return null; } };
      let present = null;
      try { present = hash(readFileSync(join(dir, 'invites', who), 'utf8')); } catch { /* none of that name */ }
      if (hash(e.data.toString('utf8')) !== present) (present === null ? invites : replaced).push(who);
    }
    return { invites, replaced };
  }

  // The restored choices take effect as if they were made on the page now, but for those that would
  // let in more people than now, or give them the game files: only the host makes those.
  const WIDER = {
    D2_ACCESS: ['open', 'The backup had the server open to everybody. It still lets in only the invited: change that under Settings.'],
    D2_ASSETS: ['hosted', 'In the backup the server gave players the game files. They still bring their own: change that under Settings.'],
  };
  async function settings(file, host, notes) {
    if (!host || !existsSync(file)) return;
    const kept = JSON.parse(readFileSync(file, 'utf8')) ?? {};
    const state_ = host.state();
    const is = { D2_ASSETS: state_.assets, D2_ACCESS: state_.access, D2_SAVES: state_.saves };
    const changes = {};
    for (const [key, values] of Object.entries(VALUES)) {
      const value = kept[key]?.value;
      if (!values.includes(value) || value === is[key]) continue;
      if (WIDER[key]?.[0] === value) notes.push(WIDER[key][1]);
      else changes[key] = value;
    }
    if (!Object.keys(changes).length) return;
    try { await host.apply(changes); } catch (error) {
      if (!error.unready) throw error;
      notes.push('The settings were left as they are: the game folder is not ready for those in the backup.');
    }
  }

  // One piece of a file the host sends; the last one is read through and then listed.
  let receiving = false;
  async function upload(req, at, size) {
    const half = join(folder, '.upload');
    if (!Number.isSafeInteger(at) || !Number.isSafeInteger(size) || at < 0 || size <= at) return [400, { error: 'The server did not understand.' }];
    if (size > LARGEST) return [413, { error: 'The file is larger than 1 GB.' }];
    if (receiving) return [409, { error: 'Another file is being sent.' }];
    receiving = true;
    let fd = null;
    try {
      if (!at) room(size);
      else if (statSync(half, { throwIfNoEntry: false })?.size !== at) return [409, { error: 'The file did not arrive in order. Send it again.' }];
      fd = openSync(half, at ? 'r+' : 'w', 0o600);
      let end = at;
      for await (const part of req) {
        if (end + part.length > Math.min(size, at + PIECE)) return [413, { error: 'That piece is too large.' }];
        for (let done = 0; done < part.length;) done += writeSync(fd, part, done, part.length - done, end + done);
        end += part.length;
      }
      if (end < size) return [200, { at: end }];
      closeSync(fd);
      fd = null;
      return await alone(async () => {
        try {
          await read(half);
          const name = named('uploaded');
          renameSync(half, join(folder, name));
          rotate();
          return [200, { at: end, name }];
        } finally { rmSync(half, { force: true }); }
      });
    } catch (error) {
      if (!(error instanceof Refusal) && !(error instanceof BadTar)) throw error;
      return [400, { error: error.message }];
    } finally {
      if (fd !== null) closeSync(fd);
      receiving = false;
    }
  }

  return { list, state, path, make, tick, remove, look, restore: putBack, upload, said };
}

function sync(folder) {
  const fd = openSync(folder, 'r');
  try { fsyncSync(fd); } finally { closeSync(fd); }
}

export function backupsPart(ctx) {
  const { control, characters, log, record, send, host, all } = ctx;
  const kept = keeper(ctx);
  // For the others of the page: resolves to the file's name, throws when there is no backup.
  ctx.backupNow = kept.make;
  setTimeout(kept.tick, 60 * 1000).unref();
  setInterval(kept.tick, LOOK).unref();

  // One that fails midway breaks the connection: the browser then says that the file is not whole.
  async function download(res, what, write) {
    const begin = () => res.writeHead(200, { 'Cache-Control': 'no-store', 'Content-Type': 'application/x-tar', 'X-Content-Type-Options': 'nosniff',
      'Content-Disposition': `attachment; filename="opend2-${what}.tar"` });
    try {
      await write(begin);
      res.end();
    } catch (error) {
      log(`admin: the backup failed (${error.code ?? error.message})`);
      if (res.headersSent) res.destroy();
      else res.writeHead(503, { 'Cache-Control': 'no-store', 'Content-Type': 'text/plain' }).end('The Battle.net realm did not answer.\n');
    }
  }
  async function send_(res, parts) {
    for await (const part of parts) {
      if (!res.write(part)) await new Promise((go) => { res.once('drain', go); res.once('close', go); });
      if (res.destroyed) return;
    }
  }
  const today = () => new Date().toISOString().slice(0, 10);
  const json = (req, res, code, what) => send(req, res, code, 'application/json', Buffer.from(JSON.stringify(what)),
    { 'Cache-Control': 'no-store', ...(code !== 200 && { Connection: 'close' }) });
  // What fails is a sentence on the page.
  const answer = async (me, work) => {
    try {
      const notes = await work();
      return [200, { ...all(me), notes: Array.isArray(notes) ? notes : [] }];
    } catch (error) { return [409, { error: kept.said(error) }]; }
  };

  return {
    state: (me) => (me.role === 'owner' ? { backups: kept.state() } : {}),
    posts: {
      'backup-now': { act: (asked, me) => answer(me, async () => { await kept.make('manual'); }), record: () => 'made a backup' },
      'backup-delete': {
        again: true,
        act: ({ name }, me) => answer(me, () => kept.remove(String(name))),
        record: ({ name }) => `deleted the backup ${name}`,
      },
      'backup-look': { async act({ name }) {
        try { return [200, await kept.look(String(name))]; } catch (error) { return [409, { error: kept.said(error) }]; }
      } },
      'backup-restore': {
        again: true,
        act: ({ name, what, account }, me) => answer(me, () => kept.restore(String(name), String(what), String(account ?? ''), host)),
        record: ({ name, what, account }) => `restored ${what === 'account' ? `the account ${account}` : what === 'all' ? 'everything' : 'the single-player characters'} from ${name}`,
      },
    },
    raws: {
      'PUT backup-upload': { async act(req, res, rest, me) {
        const asked = new URL(req.url, 'http://host').searchParams;
        const [code, said] = await kept.upload(req, Number(asked.get('at') ?? NaN), Number(asked.get('size') ?? NaN));
        if (said.name) record(me, `sent in the backup ${said.name}`);
        json(req, res, code, said);
      } },
      'GET backup-download': { async act(req, res, rest, me) {
        let file;
        try { file = kept.path(rest); } catch { return json(req, res, 404, { error: 'There is no such backup.' }); }
        record(me, `downloaded the backup ${rest}`);
        const stream = createReadStream(file);
        return download(res, `backup-${rest.slice(0, -4)}`, async (begin) => { begin(); await send_(res, stream); });
      } },
      ...(control && { 'GET backup': { act(req, res, rest, me) {
        record(me, 'downloaded the accounts');
        return download(res, `accounts-${today()}`, (begin) => backup(control, res, begin));
      } } }),
      ...(characters && { 'GET characters': { act(req, res, rest, me) {
        record(me, 'downloaded the single-player characters');
        return download(res, `characters-${today()}`, async (begin) => { begin(); await send_(res, characters.tar()); });
      } } }),
    },
  };
}
