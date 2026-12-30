// The player's characters: their files in the browser's private storage, which the game has mounted
// as /save (<player>/Diablo II/Save/<name>.d2s), and the page's dialog about them, with export and
// import. A file is moved as it is.
import { STASH, characterName, wholeStash } from './savefile.mjs';

// What is to be done of a change of several files. The game writes the same for a save that has stash
// pages in it (D2Game/Player/StashPages.cpp). No character's name has a digit.
export const JOURNAL = 'd2changes.json';

export async function folder(player) {
  let directory = await navigator.storage.getDirectory();
  for (const name of [player, 'Diablo II', 'Save']) directory = await directory.getDirectoryHandle(name, { create: true });
  return directory;
}

export async function put(player, name, bytes) {
  const handle = await (await folder(player)).getFileHandle(name, { create: true });
  const out = await handle.createWritable();
  await out.write(bytes);
  await out.close();
}

const readFile = async (directory, name) => new Uint8Array(await (await (await directory.getFileHandle(name)).getFile()).arrayBuffer());
const drop = async (directory, name) => {
  try { await directory.removeEntry(name); } catch (e) { if (e.name !== 'NotFoundError') throw e; }
};

// Changes several files all or none, also when the tab is closed in the middle: the new ones are
// staged beside them (stage), then commit writes down what is to be done and does it, and finish does
// what an earlier visit wrote down and did not get through.
export async function stage(player, writes) {
  for (const [name, bytes] of writes) await put(player, `${name}.staged`, bytes);
}

// replaced: [name, bytes] of files that give way, kept as <name>.replaced.
export async function commit(player, writes, removes, replaced = []) {
  for (const [name, bytes] of replaced) await put(player, `${name}.replaced`, bytes);
  if (!writes.length && !removes.length) return;
  await put(player, JOURNAL, new TextEncoder().encode(JSON.stringify({ writes, removes })));
  await finish(player);
}

export async function finish(player) {
  const directory = await folder(player);
  let plan = null;
  try { plan = JSON.parse(new TextDecoder().decode(await readFile(directory, JOURNAL))); } catch (e) { if (e.name !== 'NotFoundError') throw e; }
  if (plan) {
    for (const name of plan.writes) await put(player, name, await readFile(directory, `${name}.staged`));
    for (const name of plan.removes) await drop(directory, name);
    await drop(directory, JOURNAL);
  }
  const staged = [];
  for await (const [name] of directory.entries()) if (name.endsWith('.staged')) staged.push(name);
  for (const name of staged) await drop(directory, name);
}

async function entries(player) {
  const found = [];
  for await (const [name, handle] of (await folder(player)).entries()) if (handle.kind === 'file') found.push({ name, handle });
  return found.sort((a, b) => a.name.localeCompare(b.name));
}

const SHARED_NAMES = [['_LOD_SharedStashSave.sss', 'Shared stash'], ['_LOD_HC_SharedStashSave.sss', 'Shared stash, hardcore']];
const same = (a, b) => a.toLowerCase() === b.toLowerCase();

// What the dialog offers to export: rows of a label and buttons, each { text, save, handle }.
export async function exportable(player) {
  const found = await entries(player);
  const rows = [];
  const button = (text, save, file) => ({ text, save, handle: file.handle });
  for (const file of found) {
    if (!/\.d2s$/i.test(file.name)) continue;
    const name = file.name.replace(/\.d2s$/i, '');
    const pages = found.find((f) => same(f.name, `${name}.d2x`));
    rows.push({ label: name, buttons: [button('Export', file.name, file), ...(pages ? [button('Export stash pages', pages.name, pages)] : [])] });
  }
  for (const [saved, label] of SHARED_NAMES) {
    const file = found.find((f) => same(f.name, saved));
    if (file) rows.push({ label, buttons: [button('Export', saved, file)] });
  }
  for (const file of found) {
    const was = /^(.*)\.replaced$/i.exec(file.name)?.[1];
    if (was) rows.push({ label: `Replaced: ${was}`, buttons: [button('Export', was, file)] });
  }
  return rows;
}

// Takes files a player chose: characters, their stash pages and the shared stashes. Nothing is
// written unless all of them are good. sure(question): the player's yes or no. Answers the names
// taken, or null when the player said no.
export async function importFiles(player, chosen, sure) {
  const found = await entries(player);
  const nameOf = (name) => found.find((f) => same(f.name, name))?.name;
  const characters = [];
  const stashes = [];
  for (const file of chosen) {
    const bytes = new Uint8Array(await file.arrayBuffer());
    if (STASH.test(file.name)) {
      const shared = SHARED_NAMES.find(([saved]) => same(saved, file.name))?.[0];
      if (!shared && !/^[a-z][a-z_-]{0,14}\.d2x$/i.test(file.name)) throw new Error(`${file.name} is not named like a stash file: <character>.d2x, or the shared stash’s own name.`);
      if (!wholeStash(file.name, bytes)) throw new Error(`${file.name} is cut or damaged, or not written by this game.`);
      stashes.push({ name: shared ?? file.name, shared: Boolean(shared), bytes });
    } else {
      if (bytes.length > 1 << 20 || !characterName(bytes)) throw new Error(`${file.name} is not a Diablo II character file.`);
      // The game looks for the file under the character's name.
      characters.push({ name: characterName(bytes), bytes });
    }
  }

  const writes = [];
  const removes = [];
  const taken = [];
  for (const { name, bytes } of characters) {
    const there = nameOf(`${name}.d2s`);
    const file = there ?? `${name}.d2s`;
    const pages = nameOf(`${name}.d2x`);
    const brought = stashes.some((s) => !s.shared && same(s.name, `${name}.d2x`));
    // Pages of another time, or of another character of this name, do not go with the new file.
    if (there && !sure(`Replace the character ${name}?${pages && !brought ? ' Its stash pages are removed: choose its .d2x file as well to keep pages with it.' : ''}`)) return null;
    if (pages && !brought) removes.push(pages);
    writes.push([file, bytes]);
    taken.push(name);
  }
  for (const stash of stashes) {
    const there = nameOf(stash.name);
    if (stash.shared) {
      if (there && !sure('Replace the shared stash? What is in it now is replaced for all your characters.')) return null;
      writes.push([there ?? stash.name, stash.bytes]);
    } else {
      const owner = stash.name.replace(/\.d2x$/i, '');
      const character = writes.find(([n]) => same(n, `${owner}.d2s`))?.[0] ?? nameOf(`${owner}.d2s`);
      if (!character) throw new Error(`There is no character ${owner}: import its .d2s file with these pages.`);
      if (there && !characters.some((c) => same(c.name, owner)) && !sure(`Replace the stash pages of ${owner}?`)) return null;
      writes.push([there ?? character.replace(/s$/i, 'x'), stash.bytes]);
    }
    taken.push(stash.name);
  }
  await stage(player, writes);
  await commit(player, writes.map(([name]) => name), removes);
  return taken;
}

// Whether the game gets one of single player's extras: the player's kept choice, else what the host
// set. forced: a test's.
export const wanted = (kept, host, forced = false) => forced || (kept === null || kept === undefined ? Boolean(host) : kept === '1');

function download(name, blob) {
  const link = Object.assign(document.createElement('a'), { href: URL.createObjectURL(blob), download: name });
  link.click();
  setTimeout(() => URL.revokeObjectURL(link.href), 10000);
}

// Which of two versions goes on: true for the server's. Escape is no answer. For one character,
// { name, here, there }; where the shared stash ties them together, { set: true, here, there } with
// what differs on each side: characters, and shared stashes with how many items they hold.
export function chooseVersion({ set, name, here, there }) {
  const dialog = document.getElementById('saves-choice');
  const say = ({ level, saved, items }) => (items === undefined ? `level ${level}, saved ${saved.toLocaleString()}` : `with ${items} ${items === 1 ? 'item' : 'items'}`);
  const list = (side) => side.map((c) => `${c.name} ${say(c)}`).join('; ') || 'none of these characters';
  document.getElementById('saves-choice-name').textContent = set ? 'Two versions of your characters and stash' : `Two versions of ${name}`;
  document.getElementById('saves-choice-what').textContent = set
    ? 'Both sides were played since they last met, and the shared stash ties your characters together. One side goes on as a whole, so that no item is lost or doubled. What is replaced can still be exported under Characters.'
    : 'This character was played on both sides since they last met. Which one goes on? The other is replaced.';
  document.getElementById('saves-choice-there').textContent = `Server: ${set ? list(there) : say(there)}`;
  document.getElementById('saves-choice-here').textContent = `This browser: ${set ? list(here) : say(here)}`;
  return new Promise((done) => {
    dialog.returnValue = '';
    dialog.onclose = () => { if (dialog.returnValue) done(dialog.returnValue === 'there'); else dialog.showModal(); };
    dialog.showModal();
  });
}

// extras: { stash, ladder, pandemonium, charms, terror }, which of them the game was started with. Answers shown(state):
// what the server has of the characters, as saves-sync.mjs tells it.
export function setUpSaves(player, running, extras) {
  const dialog = document.getElementById('saves-dialog');
  const list = document.getElementById('saves-list');
  const note = document.getElementById('saves-note');
  const input = document.getElementById('saves-import');
  const open = document.getElementById('saves');
  const server = document.getElementById('saves-server');
  const elsewhere = document.getElementById('saves-elsewhere');
  const link = document.getElementById('saves-link');
  const copy = document.getElementById('saves-copy');

  async function show() {
    const rows = await exportable(player);
    list.replaceChildren(...rows.map(({ label, buttons }) => {
      const item = document.createElement('li');
      item.append(label, ...buttons.map(({ text, save, handle }) => {
        const button = Object.assign(document.createElement('button'), { type: 'button', textContent: text });
        button.addEventListener('click', async () => {
          try { download(save, new Blob([await (await handle.getFile()).arrayBuffer()])); } catch (e) { note.textContent = `Cannot read ${save}: ${e.message}`; }
        });
        return button;
      }));
      return item;
    }));
    if (!rows.length) list.textContent = 'None yet.';
  }

  // The game reads its files and its environment when it starts.
  function said(text) {
    note.textContent = text;
    if (!running()) return;
    const reload = Object.assign(document.createElement('button'), { type: 'button', textContent: 'Restart the game to see it' });
    reload.addEventListener('click', () => location.reload());
    note.append(' ', reload);
  }

  async function take(files) {
    const taken = await importFiles(player, files, (question) => confirm(question));
    if (!taken) return;
    await show();
    said(`${taken.join(', ')} imported.`);
  }

  for (const [name, on] of Object.entries(extras)) {
    const box = document.getElementById(`saves-${name}`);
    box.checked = on;
    box.addEventListener('change', () => {
      localStorage.setItem(`d2${name}`, box.checked ? '1' : '0');
      // A game that has not started yet has read nothing.
      if (running()) said('This changes when the game starts again.'); else location.reload();
    });
  }
  open.addEventListener('click', () => {
    note.textContent = '';
    dialog.showModal();
    show().catch((e) => { note.textContent = `This browser gives the page no storage: ${e.message}`; });
  });
  document.getElementById('saves-close').addEventListener('click', () => dialog.close());
  copy.addEventListener('click', async () => {
    link.select();
    try { await navigator.clipboard.writeText(link.value); copy.textContent = 'Copied'; } catch { note.textContent = 'Copying was refused. The text is selected: copy it with Ctrl+C.'; }
  });
  input.addEventListener('change', () => {
    const files = [...input.files];
    input.value = '';
    if (files.length) take(files).catch((e) => { note.textContent = e.message; });
  });

  return ({ ok, name, code }) => {
    open.textContent = ok ? 'Characters' : 'Characters (not on the server)';
    document.getElementById('saves-title').textContent = 'Your characters';
    server.hidden = false;
    server.textContent = !ok ? 'The server does not have the latest of these. They are safe in this browser, and are sent when it can be reached, or when you reload the page.'
      : `Saved on this server${name ? ` for ${name}` : ''} and in this browser.`;
    elsewhere.hidden = !code;
    if (code) link.value = `${new URL('.', location.href).href}#characters=${code}`;
  };
}
