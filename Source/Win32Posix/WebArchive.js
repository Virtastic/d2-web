// Win32Posix in the browser: how the archives under /mpq are read from the server. It takes the place
// of Emscripten's own fetch backend (libwasmfs_fetch.js), which asks for whole 1 MiB pieces one
// after another and forgets them with the page. The game's reads are answered with the same bytes;
// only what is asked of the server differs:
//   - pieces of D2A_BLOCK bytes, each asked for once, whoever else wants it meanwhile;
//   - a file read in order is read ahead of, further the longer it goes on;
//   - an archive's header and its two tables are asked for before the game gets to them, and so is
//     what a game is known to read on its way to the camp (WebArchiveWarm.js), a few pieces at once;
//   - where the address names the archives' version (web/host.mjs) the pieces are kept in the
//     browser (IndexedDB) for the next visit, and dropped when the version changes;
//   - for archives of another size than the lists were traced on, the server says where the same
//     files lie in its own (web/warm.mjs);
//   - what the areas around the player need is fetched at low priority (not where the browser says
//     to save data), and all of it when the page asks (web/keep.mjs);
//   - only so much is held in memory: the least recently read pieces are dropped, and read again
//     from where they are kept, or asked of the server again where the browser keeps nothing.
// Where the address is "page:<id>/<name>" the page says what is behind each name (playersFiles in
// web/main.mjs): a file on the player's computer, read there the same way, or an address after all.
// It runs on the backend's own thread. The game's thread waits there for each read.
addToLibrary({
  _wasmfs_create_fetch_backend_js__deps: ['$wasmFS$backends', '_wasmfs_fetch_get_file_url', '$d2aWarm'],
  _wasmfs_create_fetch_backend_js: (backend) => {
    const D2A_BLOCK = 32 * 1024;            // web/warm-list.mjs has the same
    const D2A_AHEAD = 16;                   // blocks read ahead at most
    const D2A_WARMERS = 4;                  // of a browser's six connections to a host: two stay free
    const D2A_STREAMS = 8;                  // places in one file read in order at the same time
    const KEPT_MOST = 1024 * 1024 * 1024;   // and never more than a quarter of the browser's quota
    const KEPT_PREFIX = 'd2-archives-';
    // Held in memory, all archives together: less where the device says it has little.
    const device = navigator.deviceMemory;  // Chromium only, 8 at most
    let most = (!device ? 192 : device <= 2 ? 96 : device <= 4 ? 128 : 256) * 1024 * 1024;

    const files = new Map();    // address -> the file, or its promise
    const pointers = new Set();  // the backend's files
    let store = null;           // a promise for { has, get, put } once the version is known
    const heard = new BroadcastChannel('d2-reads');  // the waits, for whoever measures them
    let page = null;            // the channel to the page
    let given = null;           // a promise for its answer: name -> File or address

    const held = new Map();     // key of a block in memory -> [file, block], the least recently read first
    let bytes = 0; let peak = 0; let dropped = 0; let told = 0; let toldDropped = 0;

    // For whoever measures (web/linktime.mjs): every read and what is held, once asked for.
    const trace = new BroadcastChannel('d2-trace');
    let tracing = false;
    function tell() {
      if (!tracing || (Math.abs(bytes - told) < 512 * 1024 && dropped - toldDropped < 16)) return;
      told = bytes;
      toldDropped = dropped;
      trace.postMessage({ held: bytes, peak, dropped });
    }

    function hold(f, b, data) {
      const id = f.key + b;
      bytes += data.length - (f.blocks[b]?.length ?? 0);
      f.blocks[b] = data;
      held.delete(id);
      held.set(id, [f, b]);
      trim();
      peak = Math.max(peak, bytes);
      tell();
    }

    // A block that a read waits for is pinned until the read has its bytes: never dropped.
    function trim() {
      if (bytes <= most) return;
      for (const [id, [f, b]] of held) {
        if (f.pins.has(b)) continue;
        bytes -= f.blocks[b].length;
        delete f.blocks[b];
        held.delete(id);
        dropped++;
        if (bytes <= most) break;
      }
    }

    const newFile = (size, key, more) => ({ size, key, blocks: [], pending: new Map(),
      pins: new Map(), streams: [], store: null, ...more });

    function askPage(id) {
      page = new BroadcastChannel(`d2-files-${id}`);
      return new Promise((ok) => {
        page.onmessage = ({ data }) => { if (data.files) ok(data.files); };
        page.postMessage({ want: true });
      });
    }

    // The player's browser keeps what it can: any failure here only means asking the server again.
    async function openStore(version) {
      try {
        const name = KEPT_PREFIX + version;
        for (const other of (await indexedDB.databases?.()) ?? []) {
          if (other.name.startsWith(KEPT_PREFIX) && other.name !== name) indexedDB.deleteDatabase(other.name);
        }
        const done = (request) => new Promise((ok, bad) => { request.onsuccess = () => ok(request.result); request.onerror = () => bad(request.error); });
        const opening = indexedDB.open(name, 1);
        opening.onupgradeneeded = () => opening.result.createObjectStore('blocks');
        const db = await done(opening);
        db.onversionchange = () => db.close();
        const keys = new Set(await done(db.transaction('blocks').objectStore('blocks').getAllKeys()));
        const { quota = 0, usage = 0 } = (await navigator.storage?.estimate?.()) ?? {};
        // Saves share the quota: most of it stays free.
        let room = Math.min(Math.min(KEPT_MOST, quota / 4) - keys.size * D2A_BLOCK, quota - usage - 256 * 1024 * 1024);
        let queue = [];
        const unwritten = new Map();  // put, and not yet in the database
        let waiting = [];  // [how many may be left, whom to tell]
        const flush = () => {
          const batch = queue; queue = [];
          const over = (lost) => {
            if (lost) room = 0;
            for (const [key] of batch) { unwritten.delete(key); if (lost) keys.delete(key); }
            waiting = waiting.filter(([left, ok]) => unwritten.size > left || ok());
          };
          try {
            const t = db.transaction('blocks', 'readwrite', { durability: 'relaxed' });
            t.oncomplete = () => over(false);
            t.onabort = () => over(true);
            for (const [key, data] of batch) t.objectStore('blocks').put(data, key);
          } catch (_e) {
            over(true);
          }
        };
        return {
          has: (key) => keys.has(key),
          get: async (key) => unwritten.get(key)
            ?? done(db.transaction('blocks').objectStore('blocks').get(key)).catch(() => undefined),
          forget: (key) => keys.delete(key),
          count: () => keys.size,
          // Done once no more than so many blocks wait to be in the database.
          written: (left) => new Promise((ok) => { if (unwritten.size <= left) ok(); else waiting.push([left, ok]); }),
          // The player asked for all of it: only the saves' share of the quota is left free.
          roomForAll() { room = quota - usage - 256 * 1024 * 1024; },
          put(key, data) {
            if (room < data.byteLength || keys.has(key)) return;
            room -= data.byteLength;
            keys.add(key);
            unwritten.set(key, data);
            if (!queue.length) setTimeout(flush, 100);
            queue.push([key, data]);
          },
        };
      } catch (_e) {
        return null;
      }
    }

    // priority: 'low' for what nothing waits for yet.
    async function request(url, first, last, cache, priority = 'high') {
      for (let attempt = 0; ; attempt++) {
        try {
          const response = await fetch(url, { headers: { Range: `bytes=${first}-${last}` }, cache, priority });
          if (response.status !== 206) throw response;
          return { data: await response.arrayBuffer(), range: response.headers.get('Content-Range') };
        } catch (failed) {
          // A dropped connection is asked again; an answer that says no is final.
          if (attempt === 3 || (failed.status && failed.status < 500)) throw failed;
          await new Promise((ok) => setTimeout(ok, 250 << attempt));
        }
      }
    }

    // The blocks of [first, last] that are neither here nor on their way, loaded; and a promise for
    // all of them being here.
    function want(f, first, last, priority) {
      const waits = new Set();
      const claimed = [];
      last = Math.min(last, Math.ceil(f.size / D2A_BLOCK) - 1);
      for (let b = first; b <= last; b++) {
        if (f.blocks[b]) continue;
        if (f.pending.has(b)) waits.add(f.pending.get(b)); else claimed.push(b);
      }
      if (claimed.length) {
        const loading = load(f, claimed, priority).finally(() => { for (const b of claimed) f.pending.delete(b); });
        for (const b of claimed) f.pending.set(b, loading);
        waits.add(loading);
      }
      return Promise.all(waits);
    }

    async function load(f, blocks, priority) {
      const kept = f.store;
      const missing = [];
      await Promise.all(blocks.map(async (b) => {
        const key = f.key + b;
        if (kept?.has(key)) {
          const data = await kept.get(key);
          if (data) { hold(f, b, new Uint8Array(data)); return; }
          kept.forget(key);
        }
        missing.push(b);
      }));
      missing.sort((x, y) => x - y);
      const runs = [];
      for (const b of missing) {
        const run = runs[runs.length - 1];
        if (run && run[1] === b - 1) run[1] = b; else runs.push([b, b]);
      }
      await Promise.all(runs.map(async ([first, last]) => {
        const end = Math.min(f.size, (last + 1) * D2A_BLOCK) - 1;
        // Kept here, the browser's own cache would only hold it twice.
        const data = f.local ? await readLocal(f.local, first * D2A_BLOCK, end)
          : (await request(f.url, first * D2A_BLOCK, end, kept ? 'no-store' : 'default', priority)).data;
        if (data.byteLength !== end - first * D2A_BLOCK + 1) throw new Error('short');
        for (let b = first; b <= last; b++) {
          const piece = data.slice((b - first) * D2A_BLOCK, (b - first + 1) * D2A_BLOCK);
          hold(f, b, new Uint8Array(piece));
          kept?.put(f.key + b, piece);
        }
      }));
    }

    // An MPQ's hash and block tables sit where its header says: the game reads both right after it.
    function wantTables(f) {
      const head = f.blocks[0];
      if (!head || head.length < 32) return;
      const view = new DataView(head.buffer, head.byteOffset, head.length);
      if (view.getUint32(0, true) !== 0x1a51504d) return;
      for (const [at, count] of [[16, 24], [20, 28]]) {
        const from = view.getUint32(at, true);
        const length = view.getUint32(count, true) * 16;
        if (length && from + length <= f.size) want(f, Math.floor(from / D2A_BLOCK), Math.floor((from + length - 1) / D2A_BLOCK)).catch(() => {});
      }
    }

    // A file that was moved or changed since the player chose it: the page says so.
    async function readLocal(file, first, last) {
      try {
        return await file.slice(first, last + 1).arrayBuffer();
      } catch (failed) {
        page.postMessage({ unreadable: file.name });
        throw failed;
      }
    }

    async function openFile(url) {
      const [, id, name] = /^page:([^/]+)\/+(.+)$/.exec(url) ?? [];
      if (id) {
        const local = (await (given ??= askPage(id)))[name];
        if (!local) throw new Error('not given');
        if (typeof local !== 'string') {
          const f = newFile(local.size, `${name}:`, { local });
          await want(f, 0, 0);
          wantTables(f);
          return f;
        }
        url = local;
      }
      const version = /\/mpq\/([0-9a-f]{16})\//.exec(url)?.[1];
      if (version) store ??= openStore(version);
      const kept = await store;
      const f = newFile(0, `${url.slice(url.lastIndexOf('/') + 1).toLowerCase()}:${D2A_BLOCK}:`, { url, store: kept });
      const size = kept?.has(`${f.key}size`) && await kept.get(`${f.key}size`);
      f.size = size ? new Float64Array(size)[0] : 0;
      if (f.size) {
        await want(f, 0, 0);
      } else {
        // One request for the size and the header together.
        const { data, range } = await request(url, 0, D2A_BLOCK - 1, kept ? 'no-store' : 'default');
        f.size = Number(/\/(\d+)$/.exec(range ?? '')?.[1]);
        if (!f.size) throw new Error('no size');
        hold(f, 0, new Uint8Array(data));
        kept?.put(`${f.key}size`, new Float64Array([f.size]).buffer);
        kept?.put(`${f.key}0`, data);
      }
      wantTables(f);
      return f;
    }

    function fileOf(file) {
      const url = UTF8ToString(__wasmfs_fetch_get_file_url(file));
      let f = files.get(url);
      if (!f) {
        f = openFile(url);
        files.set(url, f);
        f.catch(() => files.delete(url));
      }
      return f;
    }

    let started = false;
    const archives = new Map();  // name in lower case -> the backend's file
    let warmed = null;           // done once the camp's list is in

    // The address the server's lists are asked under: the archives' own, where it names their
    // version and the server is where they are read from.
    function listsAt() {
      for (const file of archives.values()) {
        const url = UTF8ToString(__wasmfs_fetch_get_file_url(file));
        return !url.startsWith('page:') && /\/mpq\/[0-9a-f]{16}\//.test(url) ? url.slice(0, url.lastIndexOf('/') + 1) : null;
      }
      return null;
    }

    // The lists to read ahead from: the built-in ones where they were traced on these archives,
    // else the server's, made for its own.
    let lists = null;
    async function serverLists() {
      try {
        const at = listsAt();
        const response = at && await fetch(`${at}warm.json`, { cache: 'no-store', priority: 'low' });
        if (response?.ok) return await response.json();
      } catch (_e) { /* the built-in ones */ }
      return d2aWarm;
    }
    async function chooseLists() {
      const others = await Promise.all(d2aWarm.archives.map(async ([name, size]) => {
        const file = archives.get(name);
        const f = file !== undefined && await fileOf(file).catch(() => null);
        return f && !f.local && f.size !== size;
      }));
      return others.includes(true) ? serverLists() : d2aWarm;
    }

    // The known reads of the way to the camp, in their order. A block the game asks for first is
    // loaded then and passed over here.
    async function warm() {
      const list = await (lists ??= chooseLists());
      let next = 0;
      const one = async () => {
        while (next < list.runs.length) {
          const [index, first, count] = list.runs[next++];
          const [name, size] = list.archives[index];
          const file = archives.get(name);
          if (file === undefined) continue;
          try {
            const f = await fileOf(file);
            if (f.size === size) await want(f, first, first + count - 1, 'low');
          } catch (_e) { /* the game's own read will say what is wrong */ }
        }
      };
      await Promise.all(Array.from({ length: D2A_WARMERS }, one));
    }

    // The first use of one archive starts all of them: the game opens them one after another.
    function startOthers() {
      if (started) return;
      started = true;
      for (const file of pointers) {
        const url = UTF8ToString(__wasmfs_fetch_get_file_url(file)).toLowerCase();
        if (!url.endsWith('.mpq')) continue;
        archives.set(url.slice(url.lastIndexOf('/') + 1), file);
        fileOf(file).catch(() => {});
      }
      warmed = warm();
    }

    // Has the blocks of [first, end) that are neither here nor kept yet fetched.
    async function fetchAhead(f, first, end) {
      const lacks = (b) => !f.blocks[b] && !f.store?.has(f.key + b);
      for (let b = first; b < end; b++) {
        if (!lacks(b)) continue;
        let last = b;
        while (last + 1 < end && lacks(last + 1)) last++;
        await want(f, b, last, 'low');
        b = last;
      }
    }

    // What the areas around the player's need: the server's lists for its own archives, or the ones
    // built in. A file on the player's own computer needs none of it.
    let queue = [];
    let fetching = 0;
    let area = 0;
    async function fetcher() {
      fetching++;
      while (queue.length) {
        const [name, size, first, count] = queue.shift();
        try {
          const file = archives.get(name);
          if (file === undefined) continue;
          const f = await fileOf(file);
          if (!f.local && f.size === size) await fetchAhead(f, first, Math.min(first + count, Math.ceil(size / D2A_BLOCK)));
        } catch (_e) { /* the game's own read will say */ }
      }
      fetching--;
    }
    async function ahead(level) {
      area = level;
      if (!started || navigator.connection?.saveData) return;
      await warmed;
      const list = await lists;
      if (area !== level) return;  // gone on meanwhile
      queue = (list.next?.[level] ?? []).flatMap((to) => list.areas?.[to] ?? [])
        .map(([index, first, count]) => [...list.archives[index], first, count]);
      while (fetching < 2 && fetching < queue.length) fetcher();
    }
    new BroadcastChannel('d2-area').onmessage = ({ data }) => { ahead(data); };

    // All of every archive the server gives, kept for later visits, when the page asks.
    const keeping = new BroadcastChannel('d2-keep');
    let keep = null;  // the run that goes on
    async function keepAll(run) {
      startOthers();
      const far = (await Promise.all([...archives.values()].map(fileOf))).filter((f) => !f.local);
      if (far.some((f) => !f.store)) throw new Error('nothing can be kept here');
      const total = far.reduce((sum, f) => sum + f.size, 0);
      far[0]?.store.roomForAll();
      let done = 0;
      for (const f of far) {
        const blocks = Math.ceil(f.size / D2A_BLOCK);
        for (let b = 0; b < blocks; b += 32) {
          if (run.stopped) return;
          const end = Math.min(blocks, b + 32);
          await fetchAhead(f, b, end);
          for (let c = b; c < end; c++) {
            // One that is in memory only was read before there was room.
            if (!f.store.has(f.key + c) && f.blocks[c]) f.store.put(f.key + c, f.blocks[c].slice().buffer);
            if (!f.store.has(f.key + c)) throw new Error('no room');
          }
          // A server near by gives faster than the browser writes: no more than 16 MB wait for it.
          await f.store.written(512);
          done += Math.min(f.size, end * D2A_BLOCK) - b * D2A_BLOCK;
          keeping.postMessage({ done, total });
        }
      }
      // Kept is what is in the database, not what was handed to it.
      await far[0]?.store.written(0);
      for (const f of far) {
        for (let b = Math.ceil(f.size / D2A_BLOCK); b--;) if (!f.store.has(f.key + b)) throw new Error('no room');
      }
      keeping.postMessage({ done, total, finished: true });
    }
    keeping.onmessage = ({ data }) => {
      if (data.stop && keep) { keep.stopped = true; keep = null; }
      if (!data.keep || keep) return;
      const run = keep = { stopped: false };
      keepAll(run).catch((failed) => keeping.postMessage({ failed: failed.message || 'failed' }))
        .finally(() => { if (keep === run) keep = null; });
    };

    trace.onmessage = ({ data }) => {
      if (data.trace) { tracing = true; told = 0; }
      if (data.most) { most = data.most; trim(); }
    };

    // A read that goes on where an earlier one stopped has the blocks after it asked for too.
    function readAhead(f, first, last) {
      let at = f.streams.findIndex((s) => first >= s.next - 1 && first <= s.next + s.ahead);
      const stream = at < 0 ? { next: 0, ahead: 0 } : f.streams.splice(at, 1)[0];
      if (at >= 0 && last >= stream.next) stream.ahead = Math.min(D2A_AHEAD, Math.max(1, stream.ahead * 2));
      stream.next = last + 1;
      f.streams.unshift(stream);
      if (f.streams.length > D2A_STREAMS) f.streams.pop();
      if (!stream.ahead) return;
      // Asked for again only when half of it has been used, so that the requests stay large.
      let there = 0;
      while (there < stream.ahead && (f.blocks[last + 1 + there] || f.pending.has(last + 1 + there))) there++;
      if (there <= stream.ahead / 2) want(f, last + 1 + there, last + stream.ahead).catch(() => {});
    }

    wasmFS$backends[backend] = {
      allocFile: async (file) => { pointers.add(file); },
      freeFile: async (file) => { pointers.delete(file); },
      write: async () => -{{{ cDefs.EBADF }}},  // the archives are read only
      read: async (file, buffer, length, offset) => {
        if (offset < 0 || length <= 0) return 0;
        let f = null; let first = 0; let last = -1;
        try {
          startOthers();
          f = await fileOf(file);
          length = Math.min(length, f.size - offset);
          if (length <= 0) return 0;
          first = Math.floor(offset / D2A_BLOCK);
          last = Math.floor((offset + length - 1) / D2A_BLOCK);
          for (let b = first; b <= last; b++) f.pins.set(b, (f.pins.get(b) ?? 0) + 1);
          if (tracing) trace.postMessage({ file: f.key.split(':')[0], first, last });
          const asked = performance.now();
          const here = want(f, first, last);
          readAhead(f, first, last);
          await here;
          const waited = performance.now() - asked;
          // For web/linktime.mjs: how long a thread of the game stood here.
          if (waited > 2) heard.postMessage({ end: performance.timeOrigin + asked + waited, ms: waited, file: f.key.split(':')[0] });
          for (let b = first; b <= last; b++) {
            const from = Math.max(offset, b * D2A_BLOCK);
            const to = Math.min(offset + length, (b + 1) * D2A_BLOCK);
            HEAPU8.set(f.blocks[b].subarray(from - b * D2A_BLOCK, to - b * D2A_BLOCK), buffer + (from - offset));
            const id = f.key + b;
            held.delete(id);
            held.set(id, [f, b]);
          }
          return length;
        } catch (failed) {
          return failed.status === 404 ? -{{{ cDefs.ENOENT }}} : -{{{ cDefs.EBADF }}};
        } finally {
          for (let b = first; b <= last; b++) {
            const pins = f.pins.get(b) - 1;
            if (pins > 0) f.pins.set(b, pins); else f.pins.delete(b);
          }
          trim();
        }
      },
      getSize: async (file) => {
        try {
          startOthers();
          return (await fileOf(file)).size;
        } catch (_e) {
          return 0;
        }
      },
    };
  },
});
