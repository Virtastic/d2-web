// The "Loot" dialog: the choices of loot.mjs, applied at once, and what the game said of the filter.
import { MAX_BYTES, bytesOf, summary } from './loot.mjs';

const NAMES = { tidy: 'Tidy', strict: 'Strict' };

export function setUpLoot(button, loot) {
  const dialog = document.getElementById('loot-dialog');
  const gold = document.getElementById('loot-gold');
  const choice = document.getElementById('loot-filter');
  const text = document.getElementById('loot-text');
  const copy = document.getElementById('loot-copy');
  const importing = document.getElementById('loot-import-label');
  const input = document.getElementById('loot-import');
  const note = document.getElementById('loot-note');
  const rules = document.getElementById('loot-rules');
  const trouble = document.getElementById('loot-trouble');
  let typing = null;  // a change of the text waiting for a pause

  function report() {
    const { rules: count, trouble: lines } = summary(loot.said);
    rules.textContent = loot.settings.filter === 'off' ? ''
      : count !== null ? `The game uses ${count} ${count === 1 ? 'rule' : 'rules'}.` : 'The game reads the filter once a character is in a game.';
    trouble.replaceChildren(...lines.map((line) => Object.assign(document.createElement('li'), { textContent: line })));
  }

  async function show() {
    const { filter } = loot.settings;
    gold.checked = loot.gold;
    choice.value = filter;
    const built = filter in NAMES;
    text.hidden = filter === 'off';
    copy.hidden = !built;
    importing.hidden = filter !== 'own';
    text.readOnly = built;
    report();
    if (filter === 'own') text.value = loot.settings.own;
    if (!built) return;
    text.value = '';
    try {
      const shown = await loot.builtIn(filter);
      if (loot.settings.filter === filter) text.value = shown;
    } catch (e) { note.textContent = e.message; }
  }

  async function change(to) {
    note.textContent = '';
    try {
      if (!await loot.change(to)) note.textContent = 'This browser would not keep the choice: it holds until the page is loaded again.';
    } catch (e) { note.textContent = e.message; }
  }

  // The text as typed, unless it is what is already in use.
  function typed() {
    clearTimeout(typing);
    typing = null;
    if (loot.settings.filter === 'own' && text.value !== loot.settings.own) change({ own: text.value });
  }

  const replaces = (own) => !loot.settings.own.trim() || loot.settings.own === own || confirm('Replace your own filter?');

  gold.addEventListener('change', () => change({ gold: gold.checked }));
  choice.addEventListener('change', () => {
    typed();
    change({ filter: choice.value });
    show();
  });
  text.addEventListener('input', () => {
    clearTimeout(typing);
    note.textContent = bytesOf(text.value) > MAX_BYTES ? 'A filter can be 256 KB at most. This one is not used.' : '';
    typing = setTimeout(typed, 800);
  });
  text.addEventListener('change', typed);
  copy.addEventListener('click', async () => {
    try {
      const own = await loot.builtIn(loot.settings.filter);
      if (!replaces(own)) return;
      change({ filter: 'own', own });
      show();
    } catch (e) { note.textContent = e.message; }
  });
  input.addEventListener('change', async () => {
    const [file] = input.files;
    input.value = '';
    if (!file) return;
    const tooLarge = `${file.name} is larger than 256 KB, so it was not imported.`;
    if (file.size > MAX_BYTES) { note.textContent = tooLarge; return; }
    const own = (await file.text()).replace(/\r\n?/g, '\n');
    // Bytes that are not UTF-8 grow as they are read.
    if (bytesOf(own) > MAX_BYTES) { note.textContent = tooLarge; return; }
    if (!replaces(own)) return;
    await change({ own });
    show();
  });
  // SDL listens to the whole window and takes the keys for the game: what is typed here stays here.
  for (const type of ['keydown', 'keypress', 'keyup']) dialog.addEventListener(type, (event) => event.stopPropagation());
  dialog.addEventListener('close', typed);
  button.addEventListener('click', () => {
    note.textContent = '';
    dialog.showModal();
    show();
  });
  document.getElementById('loot-close').addEventListener('click', () => dialog.close());
  loot.onSaid = report;
}
