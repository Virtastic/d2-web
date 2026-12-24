// Win32Posix in the browser: how the archives under /mpq are read from the server. It takes the place
// of Emscripten's own fetch backend (libwasmfs_fetch.js), which asks for whole 1 MiB pieces one
// after another and forgets them with the page. The game's reads are answered with the same bytes;
// only what is asked of the server differs:
//   - pieces of D2A_BLOCK bytes, each asked for once, whoever else wants it meanwhile;
//   - a file read in order is read ahead of, further the longer it goes on;
//   - an archive's header and its two tables are asked for before the game gets to them, and so is
//     what a game is known to read on its way to the camp (WebArchiveWarm.js), a few pieces at once;
//   - where the address names the archives' version (web/host.mjs) the pieces are kept in the
//     browser (IndexedDB) for the next visit, and dropped when the version changes.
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

    const files = new Map();    // address -> the file, or its promise
    const pointers = new Set();  // the backend's files
    let store = null;           // a promise for { has, get, put } once the version is known
    const heard = new BroadcastChannel('d2-reads');  // the waits, for whoever measures them
    let page = null;            // the channel to the page
    let given = null;           // a promise for its answer: name -> File or address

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
        const flush = () => {
          const batch = queue; queue = [];
          try {
            const t = db.transaction('blocks', 'readwrite', { durability: 'relaxed' });
            for (const [key, data] of batch) t.objectStore('blocks').put(data, key);
            t.onabort = () => { room = 0; for (const [key] of batch) keys.delete(key); };
          } catch (_e) {
            room = 0;
          }
        };
        return {
          has: (key) => keys.has(key),
          get: (key) => done(db.transaction('blocks').objectStore('blocks').get(key)).catch(() => undefined),
          forget: (key) => keys.delete(key),
          put(key, data) {
            if (room < data.byteLength || keys.has(key)) return;
            room -= data.byteLength;
            keys.add(key);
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
          if (data) { f.blocks[b] = new Uint8Array(data); return; }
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
          f.blocks[b] = new Uint8Array(piece);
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
          const f = { size: local.size, local, blocks: [], pending: new Map(), streams: [], store: null, key: `${name}:` };
          await want(f, 0, 0);
          wantTables(f);
          return f;
        }
        url = local;
      }
      const version = /\/mpq\/([0-9a-f]{16})\//.exec(url)?.[1];
      if (version) store ??= openStore(version);
      const kept = await store;
      const f = { url, size: 0, blocks: [], pending: new Map(), streams: [], store: kept,
        key: `${url.slice(url.lastIndexOf('/') + 1).toLowerCase()}:${D2A_BLOCK}:` };
      const size = kept?.has(`${f.key}size`) && await kept.get(`${f.key}size`);
      f.size = size ? new Float64Array(size)[0] : 0;
      if (f.size) {
        await want(f, 0, 0);
      } else {
        // One request for the size and the header together.
        const { data, range } = await request(url, 0, D2A_BLOCK - 1, kept ? 'no-store' : 'default');
        f.size = Number(/\/(\d+)$/.exec(range ?? '')?.[1]);
        if (!f.size) throw new Error('no size');
        f.blocks[0] = new Uint8Array(data);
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

    // The known reads of the way to the camp, in their order. A block the game asks for first is
    // loaded then and passed over here.
    async function warm(archives) {
      let next = 0;
      const one = async () => {
        while (next < d2aWarm.runs.length) {
          const [index, first, count] = d2aWarm.runs[next++];
          const [name, size] = d2aWarm.archives[index];
          const file = archives.get(name);
          if (file === undefined) continue;
          try {
            const f = await fileOf(file);
            if (f.size === size) await want(f, first, first + count - 1, 'low');
          } catch (_e) {
            archives.delete(name);  // the game's own read will say what is wrong
          }
        }
      };
      await Promise.all(Array.from({ length: D2A_WARMERS }, one));
    }

    // The first use of one archive starts all of them: the game opens them one after another.
    let started = false;
    function startOthers() {
      if (started) return;
      started = true;
      const archives = new Map();  // name in lower case -> the backend's file
      for (const file of pointers) {
        const url = UTF8ToString(__wasmfs_fetch_get_file_url(file)).toLowerCase();
        if (!url.endsWith('.mpq')) continue;
        archives.set(url.slice(url.lastIndexOf('/') + 1), file);
        fileOf(file).catch(() => {});
      }
      warm(archives);
    }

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
        try {
          startOthers();
          const f = await fileOf(file);
          length = Math.min(length, f.size - offset);
          if (length <= 0) return 0;
          const first = Math.floor(offset / D2A_BLOCK);
          const last = Math.floor((offset + length - 1) / D2A_BLOCK);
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
          }
          return length;
        } catch (failed) {
          return failed.status === 404 ? -{{{ cDefs.ENOENT }}} : -{{{ cDefs.EBADF }}};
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
