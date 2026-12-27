// What every tab of the admin page is made with: elements, requests, and the one dialog that asks
// before something is done.
export const $ = (id) => document.getElementById(id);
export const show = (id, on) => { $(id).hidden = !on; };

export const count = (n, one, many) => `${n} ${n === 1 ? one : many}`;
export const when = (t) => (t ? new Date(t).toLocaleString() : 'never');
export const span = (s) => (s < 60 ? 'less than a minute' : s < 3600 ? `${Math.floor(s / 60)} min`
  : s < 48 * 3600 ? `${Math.floor(s / 3600)} h ${Math.floor(s % 3600 / 60)} min` : `${Math.floor(s / 86400)} days`);
export const bytes = (n) => (n < 1e6 ? `${Math.ceil(n / 1e3)} kB` : n < 1e9 ? `${(n / 1e6).toFixed(1)} MB` : `${(n / 1e9).toFixed(1)} GB`);

const CLASSES = ['Amazon', 'Sorceress', 'Necromancer', 'Paladin', 'Barbarian', 'Druid', 'Assassin'];
export const className = (n) => CLASSES[n] ?? 'character';
// A character in one line.
export const hero = (c) => [`${c.name}, level ${c.level} ${className(c.class)}`, c.hardcore && 'hardcore', c.hardcore && c.died && 'dead',
  c.expansion === false && 'classic', c.ladder && 'ladder'].filter(Boolean).join(', ');

export const make = (tag, text = '', name = '') => {
  const e = document.createElement(tag);
  e.textContent = text;
  if (name) e.className = name;
  return e;
};
export const line = (text) => make('li', text);
export function button(text, label, act) {
  const b = make('button', text);
  b.type = 'button';
  b.setAttribute('aria-label', label);
  b.dataset.key = label;
  b.addEventListener('click', act);
  return b;
}
// New rows in place of the old, and the keyboard stays on the button it was on.
export function fillList(id, rows) {
  const key = $(id).contains(document.activeElement) ? document.activeElement.dataset.key : null;
  $(id).replaceChildren(...rows);
  if (key) [...$(id).querySelectorAll('button')].find((b) => b.dataset.key === key)?.focus();
}
// A line of a list: a name with its marks, details below, buttons beside.
export function row(name, marks, details, buttons) {
  const item = line('');
  const head = make('div', '', 'head');
  head.append(make('b', name), ...marks.filter(Boolean).map((m) => make('span', m, 'mark')));
  const text = make('div', '', 'text');
  text.append(head, ...details.filter(Boolean).map((d) => make('div', d, 'quiet')));
  const acts = make('div', '', 'acts');
  acts.append(...buttons.filter(Boolean));
  item.append(text, acts);
  return item;
}

export const note = (text) => { $('note').textContent = text; };

export async function ask(path, what) {
  const answer = await fetch(`admin/${path}`, what === undefined ? { cache: 'no-store' }
    : { method: 'POST', headers: { 'Content-Type': 'text/plain' }, body: typeof what === 'string' ? what : JSON.stringify(what), cache: 'no-store' });
  const text = await answer.text();
  let said = {};
  try { said = JSON.parse(text); } catch { /* an empty answer, or a proxy's page */ }
  return { status: answer.status, said };
}

// What the page shows (GET admin/state), and what to do when the session has ended (app.mjs).
export const page = { state: null, locked: () => {} };

// Runs one request and answers what it said, or null: what fails is told, a session that ended
// asks for the way in again, and an action that wants the password once more gets it.
export async function run(work, tell = note) {
  tell('');
  for (const e of document.querySelectorAll('.saved')) e.textContent = '';
  try {
    for (;;) {
      const { status, said } = await work();
      if (status === 401 || said.locked) { page.locked(); return null; }
      if (status === 200) return said;
      if (said.again) {
        if (await password()) continue;
        return null;
      }
      tell([said.error ?? `The server answered with an error (${status}).`, ...said.list ?? []].join(' '));
      return null;
    }
  } catch { tell('The server did not answer. Try again.'); }
  return null;
}

// The password again, for what cannot be undone. True once the server has taken it.
let entered = null;
function password() {
  $('again-word').value = '';
  $('again-note').textContent = '';
  $('again').showModal();
  return new Promise((done) => { entered = done; });
}

export async function copy(from, by, tell = note) {
  $(from).select();
  try { await navigator.clipboard.writeText($(from).value); $(by).textContent = 'Copied'; } catch { tell('Copying was refused. The text is selected: copy it with Ctrl+C.'); }
}

// Asks before something is done: { title, text, button, yes }. name: has to be typed first.
// check: a box to tick, with warn(on) for a line below it. yes(ticked) is run with tellAsked for
// its errors; what it answers closes the dialog when it is true, and stays with null.
let question = null;
export const tellAsked = (text) => { $('ask-note').textContent = text; };
export function confirm(what) {
  question = what;
  $('ask-title').textContent = what.title;
  $('ask-text').textContent = what.text;
  $('ask-check').checked = false;
  show('ask-box', Boolean(what.check));
  $('ask-box-text').textContent = what.check ?? '';
  show('ask-warn', false);
  $('typed').value = '';
  show('ask-name', Boolean(what.name));
  $('ask-name-text').textContent = what.name ? `Type ${what.name} to go on` : '';
  show('ask-code', false);
  show('ask-yes', true);
  $('ask-yes').textContent = what.button;
  $('ask-yes').disabled = Boolean(what.name);
  $('ask-no').textContent = 'Cancel';
  tellAsked('');
  if (!$('ask').open) $('ask').showModal();
}
// The open dialog shows a secret that is shown only once.
export function reveal(title, text, secret) {
  $('ask-title').textContent = title;
  $('ask-text').textContent = text;
  $('reset-code').value = secret;
  $('copy-code').textContent = 'Copy';
  show('ask-box', false);
  show('ask-name', false);
  show('ask-code', true);
  show('ask-yes', false);
  $('ask-no').textContent = 'Close';
}

export function startUi() {
  $('typed').addEventListener('input', () => { $('ask-yes').disabled = $('typed').value.trim().toLowerCase() !== question.name.toLowerCase(); });
  $('ask-check').addEventListener('change', () => {
    const text = question.warn?.($('ask-check').checked);
    $('ask-warn').textContent = text || '';
    show('ask-warn', Boolean(text));
  });
  $('ask-no').addEventListener('click', () => $('ask').close());
  $('ask-form').addEventListener('submit', async (e) => {
    e.preventDefault();
    if (!question || $('ask-yes').disabled || $('ask-yes').hidden) return;
    const { yes, after } = question;
    $('ask-yes').disabled = true;
    const done = await yes($('ask-check').checked);
    $('ask-yes').disabled = false;
    if (done && $('ask').open) $('ask').close();
    if (page.state && done !== null) after?.();
  });
  $('copy-code').addEventListener('click', () => copy('reset-code', 'copy-code', tellAsked));
  $('ask').addEventListener('close', () => { $('reset-code').value = ''; question = null; });

  const end = (ok) => { const done = entered; entered = null; $('again-word').value = ''; done?.(ok); };
  $('again-no').addEventListener('click', () => $('again').close());
  $('again').addEventListener('close', () => end(false));
  $('again-form').addEventListener('submit', async (e) => {
    e.preventDefault();
    const { status, said } = await ask('confirm', { password: $('again-word').value }).catch(() => ({ status: 0, said: {} }));
    if (status === 200) { end(true); $('again').close(); return; }
    if (status === 401) { $('again').close(); page.locked(); return; }
    $('again-note').textContent = said.error ?? 'The server did not answer. Try again.';
  });
}
