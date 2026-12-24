// Export and import of character files in the browser's private storage, which the game has
// mounted as /save: <player>/Diablo II/Save/<name>.d2s. The file is moved as it is.
const SIGNATURE = 0xaa55aa55;

async function folder(player) {
  let directory = await navigator.storage.getDirectory();
  for (const name of [player, 'Diablo II', 'Save']) directory = await directory.getDirectoryHandle(name, { create: true });
  return directory;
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

export function setUpSaves(player, running) {
  const dialog = document.getElementById('saves-dialog');
  const list = document.getElementById('saves-list');
  const note = document.getElementById('saves-note');
  const input = document.getElementById('saves-import');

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
    if (bytes.length < 64 || bytes.length > 1 << 20 || new DataView(bytes.buffer).getUint32(0, true) !== SIGNATURE) {
      throw new Error(`${file.name} is not a Diablo II character file.`);
    }
    // The game looks for the file under the character's name, which the file carries at byte 20.
    const name = new TextDecoder().decode(bytes.subarray(20, 36)).split('\0')[0];
    if (!/^[A-Za-z][A-Za-z_-]{0,14}$/.test(name)) throw new Error(`${file.name} carries no usable character name.`);
    const directory = await folder(player);
    const there = (await characters(player)).find((c) => c.name.toLowerCase() === `${name}.d2s`.toLowerCase());
    if (there && !confirm(`Replace the character ${name} in this browser?`)) return;
    const handle = await directory.getFileHandle(there?.name ?? `${name}.d2s`, { create: true });
    const out = await handle.createWritable();
    await out.write(bytes);
    await out.close();
    await show();
    note.textContent = `${name} is imported.`;
    if (running()) {
      const reload = Object.assign(document.createElement('button'), { type: 'button', textContent: 'Restart the game to see it' });
      reload.addEventListener('click', () => location.reload());
      note.append(' ', reload);
    }
  }

  document.getElementById('saves').addEventListener('click', () => {
    note.textContent = '';
    dialog.showModal();
    show().catch((e) => { note.textContent = `This browser gives the page no storage: ${e.message}`; });
  });
  document.getElementById('saves-close').addEventListener('click', () => dialog.close());
  input.addEventListener('change', () => {
    const [file] = input.files;
    input.value = '';
    if (file) take(file).catch((e) => { note.textContent = e.message; });
  });
}
