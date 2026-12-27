// Adding the game files in the browser: one file after the other, in pieces that go on where they
// stopped (admin-files.mjs). The setup and the settings each show it; there is one queue.
import { $, ask, bytes, confirm, fillList, page, row, run, show, span } from './ui.mjs';

const PIECE = 4 * 2 ** 20;
const TRIES = 6;
const STALL_MS = 60000;

let queue = [];  // { name, file, stamp, sent, state: 'waiting' | 'sending' | 'done' | 'wrong', text }
let running = false;
let problem = '';
let marks = [];  // [time, bytes sent] of the last half minute, for the time left
const views = new Set();

const draw = () => { for (const view of views) view(); };
export const uploading = () => running;

async function state() {
  const { said } = await ask('state').catch(() => ({ said: {} }));
  if (said.locked) page.locked();
  else if (said.me && page.state) page.state = said;
}

class Stop extends Error {}
const sleep = (ms) => new Promise((done) => { setTimeout(done, ms); });

// XMLHttpRequest, for it says how far a piece has got.
function put(url, piece, progress) {
  return new Promise((done) => {
    const x = new XMLHttpRequest();
    let stall;
    const moved = () => { clearTimeout(stall); stall = setTimeout(() => x.abort(), STALL_MS); };
    x.open('PUT', url);
    x.upload.addEventListener('progress', (e) => { moved(); progress(e.loaded); });
    x.addEventListener('loadend', () => {
      clearTimeout(stall);
      let said = {};
      try { said = JSON.parse(x.responseText); } catch { /* no answer, or a proxy's page */ }
      done({ status: x.status, said });
    });
    x.setRequestHeader('Content-Type', 'application/octet-stream');
    x.send(piece);
    moved();
  });
}

// Where to go on, from the server: { at, id }, or { done }.
async function start({ name, file, stamp }) {
  const asked = () => ask('file-start', { name, size: file.size, stamp });
  let answer = await asked();
  // Replacing a good file wants the password again.
  if (answer.said.again) {
    const said = await run(asked, (text) => { problem = text; });
    if (!said) throw new Stop(problem || 'Not replaced: the password was not entered.');
    return said;
  }
  if (answer.status === 401) { page.locked(); throw new Stop(''); }
  if (answer.status === 200) return answer.said;
  if (answer.said.busy || !answer.said.error) return null;  // to be asked again
  throw new Stop(answer.said.error);
}

async function send(item) {
  const { file } = item;
  let from = null;
  let tries = 0;
  const again = async (text) => {
    if (++tries > TRIES) throw new Stop(text);
    from = null;
    await sleep(tries * 2000);
  };
  item.state = 'sending';
  for (;;) {
    if (!from) {
      from = await start(item).catch((e) => { if (e instanceof Stop) throw e; return null; });
      if (!from) { await again('The server did not answer.'); continue; }
      if (from.done) break;
      item.sent = from.at;
    }
    const { at, id } = from;
    const { status, said } = await put(`admin/file/${item.name}?at=${at}&id=${id}`, file.slice(at, at + PIECE), (loaded) => { item.sent = at + loaded; draw(); });
    if (status === 200) {
      tries = 0;
      if (said.done) break;
      from.at = said.at;
      item.sent = said.at;
      draw();
    } else if (status === 401) { page.locked(); throw new Stop(''); } else if (status === 422) {
      item.state = 'wrong';
      item.text = said.error;
      return;
    } else if (status === 409 && said.at !== undefined) from.at = said.at;
    else if (said.error && (said.taken || status === 507 || status === 500 && said.error !== 'server error')) throw new Stop(said.error);
    else await again('The connection was lost.');
  }
  item.state = 'done';
  item.sent = file.size;
}

async function pump() {
  if (running) return;
  running = true;
  problem = '';
  marks = [];
  draw();
  let item;
  while ((item = queue.find((i) => i.state === 'waiting' || i.state === 'sending'))) {
    try { await send(item); } catch (error) {
      problem = error instanceof Stop ? error.message : `${item.name} could not be read: choose it again.`;
      if (!(error instanceof Stop)) queue = queue.filter((i) => i !== item);
      break;
    }
    await state();
    if (!page.state) break;
    draw();
  }
  running = false;
  await state();
  if (page.state) draw();
}

addEventListener('beforeunload', (e) => { if (running) e.preventDefault(); });

// Of what was chosen, the game's files the server is to get; all: also those it does not ask for now.
function choose(chosen, all) {
  const { files, free } = page.state;
  const wanted = new Map(files.filter((f) => all || f.need || f.optional && page.state.assets === 'hosted').map((f) => [f.name, f]));
  const found = new Map();
  const strange = [];
  // The nearest of two of one name: a folder may hold older copies further down.
  const depth = (f) => (f.path ?? f.file.webkitRelativePath ?? '').split('/').length;
  for (const one of [...chosen].sort((a, b) => depth(a) - depth(b))) {
    const name = one.file.name.toLowerCase();
    if (!files.some((f) => f.name === name)) strange.push(one.file.name);
    else if (wanted.has(name) && !found.has(name)) found.set(name, one.file);
  }
  const items = [...found].map(([name, file]) => ({ name, file, stamp: String(file.lastModified), sent: 0, state: 'waiting', text: '' }));
  const note = !items.length && strange.length ? `Not one of the game's files: ${strange.slice(0, 5).join(', ')}${strange.length > 5 ? ' and more' : ''}.`
    : !items.length ? 'None of the files that are asked for is among these.' : '';
  // The setup leaves what is there already; in the settings it is a new copy of the file.
  const fresh = all ? items : items.filter((i) => wanted.get(i.name).size === null);
  const replaced = fresh.filter((i) => wanted.get(i.name).size !== null);
  const begin = () => {
    const names = new Set(fresh.map((i) => i.name));
    const together = [...queue.filter((i) => !names.has(i.name) && i.state !== 'done'), ...fresh];
    const order = files.map((f) => f.name);
    together.sort((a, b) => order.indexOf(a.name) - order.indexOf(b.name));
    const need = together.reduce((sum, i) => {
      const half = files.find((f) => f.name === i.name).half;
      return sum + (i.state === 'wrong' ? 0 : i.file.size - (half?.size === i.file.size ? half.at : 0));
    }, 0);
    if (need > free) {
      problem = `There is not enough room on the server: these files need ${bytes(need)}, and ${bytes(free)} is free.`;
      draw();
      return;
    }
    queue = together;
    pump();
  };
  if (!fresh.length) {
    problem = note || (items.length ? 'Those files are here already.' : '');
    draw();
    return;
  }
  if (!replaced.length) { begin(); return; }
  const cut = replaced.some((i) => page.state.archives.includes(i.name));
  const realm = page.state.realm && replaced.some((i) => ['d2data.mpq', 'd2exp.mpq', 'patch_d2.mpq'].includes(i.name));
  confirm({
    title: replaced.length === 1 ? `Replace ${replaced[0].name}?` : `Replace ${replaced.length} files?`,
    text: [`${replaced.map((i) => i.name).join(', ')}: the file on the server stays until the new one is complete and checked.`,
      cut ? 'Then players who are in a game lose the file it reads, and have to reload the page.' : '',
      realm ? 'The Battle.net realm reads the new file after its next restart.' : ''].filter(Boolean).join(' '),
    button: 'Replace',
    yes: () => { begin(); return true; },
  });
}

// Every file in what was dropped, folders and all.
async function dropped(data) {
  const roots = [...data.items].map((i) => i.webkitGetAsEntry?.()).filter(Boolean);
  if (!roots.length) return [...data.files].map((file) => ({ file, path: file.name }));
  const found = [];
  async function walk(entry, depth) {
    if (entry.isFile) {
      const file = await new Promise((ok, bad) => { entry.file(ok, bad); });
      found.push({ file, path: entry.fullPath });
    } else if (depth < 4) {
      const reader = entry.createReader();
      for (;;) {
        const some = await new Promise((ok, bad) => { reader.readEntries(ok, bad); });
        if (!some.length) break;
        for (const one of some) await walk(one, depth + 1);
      }
    }
  }
  for (const root of roots) await walk(root, 0);
  return found;
}

const percent = (at, of) => `${Math.floor(at / of * 100)}%`;

function describe(file, item) {
  if (item?.state === 'sending') return `${running ? 'adding' : 'stopped'}: ${percent(item.sent, item.file.size)} of ${bytes(item.file.size)}`;
  if (item?.state === 'waiting') return `waiting, ${bytes(item.file.size)}`;
  if (item?.state === 'wrong') return item.text;
  if (file.wrong) return file.wrong;
  const half = file.half && `half here (${percent(file.half.at, file.half.size)}): choose it again to go on`;
  if (file.size !== null) return [`on the server, ${bytes(file.size)}`, file.note, half].filter(Boolean).join('. ');
  return half || (file.optional ? 'not there: without it its videos do not play' : 'not there yet');
}

// The widget, under ids that begin with p. all: a file that is there may be replaced. after(): after each change.
export function filesWidget(p, { all = false, after = () => {} } = {}) {
  const view = () => {
    const files = page.state?.files;
    if (!files || !$(`${p}-list`)) return;
    const shown = files.filter((f) => all || f.need || f.optional && page.state.assets === 'hosted');
    fillList(`${p}-list`, shown.map((f) => {
      const item = queue.find((i) => i.name === f.name && i.state !== 'done');
      const bad = item?.state === 'wrong' || !item && f.wrong;
      return row(f.name, [bad && 'wrong', !bad && !item && f.size !== null && 'there', f.optional && 'optional', all && !f.need && !f.optional && 'only to host'],
        [describe(f, item)], []);
    }));
    const left = queue.filter((i) => i.state === 'waiting' || i.state === 'sending');
    const batch = queue.filter((i) => i.state !== 'wrong');
    const whole = batch.reduce((sum, i) => sum + i.file.size, 0);
    const sent = batch.reduce((sum, i) => sum + i.sent, 0);
    show(`${p}-all`, running);
    $(`${p}-all`).value = whole ? sent / whole : 0;
    let status = '';
    if (running) {
      const now = Date.now();
      if (!marks.length || now - marks.at(-1)[0] > 1000) marks.push([now, sent]);
      while (marks.length > 2 && now - marks[0][0] > 30000) marks.shift();
      const rate = marks.length > 1 ? (sent - marks[0][1]) / ((now - marks[0][0]) / 1000) : 0;
      status = `${bytes(sent)} of ${bytes(whole)}${rate > 0 ? `, about ${span((whole - sent) / rate)} left` : ''}. Keep this page open.`;
    }
    $(`${p}-status`).textContent = status;
    $(`${p}-problem`).textContent = problem;
    show(`${p}-problem`, Boolean(problem));
    show(`${p}-resume`, !running && left.length > 0);
    after();
  };

  return {
    html: `
      <div id="${p}-drop" class="drop">
        <p>Drop your game files here, or the whole folder of the game.</p>
        <div class="row"><button type="button" id="${p}-choose">Choose files</button><button type="button" id="${p}-folder">Choose a folder</button></div>
        <input type="file" id="${p}-input" multiple hidden>
        <input type="file" id="${p}-directory" webkitdirectory hidden>
      </div>
      <progress id="${p}-all" max="1" hidden aria-label="All files"></progress>
      <p id="${p}-status" class="quiet"></p>
      <p id="${p}-problem" class="warn" role="alert" hidden></p>
      <button type="button" id="${p}-resume" hidden>Go on</button>
      <ul id="${p}-list" class="list"></ul>`,
    start() {
      views.add(view);
      for (const [button, input] of [['choose', 'input'], ['folder', 'directory']]) {
        $(`${p}-${button}`).addEventListener('click', () => $(`${p}-${input}`).click());
        $(`${p}-${input}`).addEventListener('change', () => {
          const chosen = [...$(`${p}-${input}`).files].map((file) => ({ file }));
          $(`${p}-${input}`).value = '';
          if (chosen.length) choose(chosen, all);
        });
      }
      const drop = $(`${p}-drop`);
      // A file that misses the box must not take the page's place.
      addEventListener('dragover', (e) => { if (drop.offsetParent && e.dataTransfer.types.includes('Files')) e.preventDefault(); });
      addEventListener('drop', async (e) => {
        if (!drop.offsetParent || !e.dataTransfer.types.includes('Files')) return;
        e.preventDefault();
        drop.classList.remove('over');
        const chosen = await dropped(e.dataTransfer);
        if (chosen.length) choose(chosen, all);
      });
      drop.addEventListener('dragover', () => drop.classList.add('over'));
      drop.addEventListener('dragleave', (e) => { if (!drop.contains(e.relatedTarget)) drop.classList.remove('over'); });
      $(`${p}-resume`).addEventListener('click', () => pump());
    },
    draw: view,
  };
}
