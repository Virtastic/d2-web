// The player's characters: their files in the browser's private storage, which the game has mounted
// as /save (<player>/Diablo II/Save/<name>.d2s), and the page's dialog about them, with export and
// import. A file is moved as it is.
import { characterName } from './savefile.mjs';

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

async function characters(player) {
  const found = [];
  for await (const [name, handle] of (await folder(player)).entries()) {
    if (handle.kind === 'file' && /\.d2s$/i.test(name)) found.push({ name, handle });
  }
  return found.sort((a, b) => a.name.localeCompare(b.name));
}

function download(name, blob) {
  const link = Object.assign(document.createElement('a'), { href: URL.createObjectURL(blob), download: name });
  link.click();
  setTimeout(() => URL.revokeObjectURL(link.href), 10000);
}

// Which of two versions of a character goes on: true for the server's. Escape is no answer.
export function chooseVersion({ name, here, there }) {
  const dialog = document.getElementById('saves-choice');
  const say = ({ level, saved }) => `level ${level}, saved ${saved.toLocaleString()}`;
  document.getElementById('saves-choice-name').textContent = `Two versions of ${name}`;
  document.getElementById('saves-choice-there').textContent = `Server: ${say(there)}`;
  document.getElementById('saves-choice-here').textContent = `This browser: ${say(here)}`;
  return new Promise((done) => {
    dialog.returnValue = '';
    dialog.onclose = () => { if (dialog.returnValue) done(dialog.returnValue === 'there'); else dialog.showModal(); };
    dialog.showModal();
  });
}

// Answers shown(state): what the server has of the characters, as saves-sync.mjs tells it.
export function setUpSaves(player, running) {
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
    const found = await characters(player);
    list.replaceChildren(...found.map(({ name, handle }) => {
      const item = document.createElement('li');
      const button = Object.assign(document.createElement('button'), { type: 'button', textContent: 'Export' });
      button.addEventListener('click', async () => {
        try { download(name, new Blob([await (await handle.getFile()).arrayBuffer()])); } catch (e) { note.textContent = `Cannot read ${name}: ${e.message}`; }
      });
      item.append(name.replace(/\.d2s$/i, ''), button);
      return item;
    }));
    if (!found.length) list.textContent = 'None yet.';
  }

  async function take(file) {
    const bytes = new Uint8Array(await file.arrayBuffer());
    if (bytes.length > 1 << 20 || !characterName(bytes)) throw new Error(`${file.name} is not a Diablo II character file.`);
    // The game looks for the file under the character's name.
    const name = characterName(bytes);
    const there = (await characters(player)).find((c) => c.name.toLowerCase() === `${name}.d2s`.toLowerCase());
    if (there && !confirm(`Replace the character ${name}?`)) return;
    await put(player, there?.name ?? `${name}.d2s`, bytes);
    await show();
    note.textContent = `${name} is imported.`;
    if (running()) {
      const reload = Object.assign(document.createElement('button'), { type: 'button', textContent: 'Restart the game to see it' });
      reload.addEventListener('click', () => location.reload());
      note.append(' ', reload);
    }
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
    const [file] = input.files;
    input.value = '';
    if (file) take(file).catch((e) => { note.textContent = e.message; });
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
