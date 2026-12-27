// Who may use this page, your own password, and the record of who did what.
import { $, ask, button, confirm, fillList, make, page, reveal, row, run, show, tellAsked, when } from './ui.mjs';

const PAGE = 50;  // lines of the record, as the server sends them
const LATER = 'd2later';  // the first password was put off, until the browser is closed
let shown = { from: 0, query: '' };

const me = () => page.state.me;
const mark = (said) => { page.state = said; draw(); };

function draw() {
  const { name, role, password, given } = me();
  const byLink = name === 'host';
  $('who').textContent = byLink ? 'You came in with the link from "d2-host admin".' : `Signed in as ${name}, ${role === 'owner' ? 'an owner' : 'a helper'}.`;
  $('word-title').textContent = password ? 'Your password' : 'Set a password';
  $('word-why').textContent = password
    ? (given ? 'Somebody else made your password. Choose your own.' : 'Changing it signs you out everywhere else.')
    : page.state.people?.length
      ? 'Choose a new password for an owner who lost theirs, or a name and password for a new owner.'
      : 'With a name and password you come back without the command line. At least 12 characters.';
  show('word-present', password);
  $('word-old').required = password;
  $('word-name').readOnly = password;
  if (password) $('word-name').value = name;
  else if (!$('word-name').value) $('word-name').value = 'admin';
  show('word-later', !password && !sessionStorage.getItem(LATER));
  $('word-save').textContent = password ? 'Change password' : 'Set password';
  show('owners', role === 'owner');
  if (role !== 'owner') return;
  fillList('people-list', (page.state.people ?? []).map((p) => row(p.name, [p.role, p.name === name && 'you'], [
    `added ${when(p.made)}`, p.given && 'has not chosen a password of their own yet',
  ], [
    button(p.role === 'owner' ? 'Make helper' : 'Make owner', `Make ${p.name} ${p.role === 'owner' ? 'a helper' : 'an owner'}`, () => confirmRole(p)),
    button('Remove', `Remove ${p.name}`, () => confirmRemove(p.name)),
  ])));
  show('people-new', Boolean(page.state.people?.length));
  show('people-first', !page.state.people?.length);
}

// Answers the new state; the page starts over when it is no longer what this person sees.
async function change(path, what) {
  const role = me().role;
  const said = await run(() => ask(path, what), tellAsked);
  if (!said) return null;
  if (said.me.role !== role) { location.reload(); return null; }
  mark(said);
  return said;
}

function confirmRole(p) {
  const to = p.role === 'owner' ? 'helper' : 'owner';
  confirm({ title: `Make ${p.name} ${to === 'owner' ? 'an owner' : 'a helper'}?`, button: 'Change', after: record,
    text: to === 'owner' ? 'An owner may do everything here, also remove you.' : 'A helper sees who plays, kicks, bans, resets passwords and writes the news.',
    yes: async () => (await change('people-role', { name: p.name, role: to })) && true });
}

function confirmRemove(name) {
  confirm({ title: `Remove ${name}?`, button: 'Remove', after: record,
    text: 'They are signed out at once and cannot come back.',
    yes: async () => (await change('people-remove', { name })) && true });
}

function confirmAdd() {
  const name = $('new-name').value.trim().toLowerCase();
  const role = $('new-role').value;
  confirm({ title: `Add ${name}?`, button: 'Add', after: record,
    text: role === 'owner' ? 'An owner may do everything here, also remove you.' : 'A helper sees who plays, kicks, bans, resets passwords and writes the news.',
    yes: async () => {
      const said = await change('people-add', { name, role });
      if (said) {
        $('new-name').value = '';
        reveal(`Password for ${said.name}`, 'It is shown only now: send it to them privately, with the address of this page. They can change it once they are in.', said.password);
      }
      return null;
    } });
}

async function record() {
  if (me().role !== 'owner') return;
  const said = await run(() => ask('record', shown));
  if (!said) return;
  if (!said.list.length && shown.from) { shown.from = Math.max(0, shown.from - PAGE); record(); return; }
  $('record-none').textContent = said.list.length ? '' : 'Nothing found.';
  show('record-pages', Boolean(shown.from || said.more));
  $('record-before').disabled = !shown.from;
  $('record-after').disabled = !said.more;
  fillList('record-list', said.list.map((e) => {
    const item = make('li');
    const text = make('div', '', 'text');
    text.append(make('div', `${e.who}: ${e.what}`), make('div', `${when(e.at)}, from ${e.from || 'unknown'}`, 'quiet'));
    item.append(text);
    return item;
  }));
}

async function save(e) {
  e.preventDefault();
  const { password } = me();
  if ($('word-new').value !== $('word-twice').value) { $('word-note').textContent = 'The two new passwords differ.'; return; }
  const said = await run(() => ask('password', password ? { password: $('word-new').value, old: $('word-old').value }
    : { password: $('word-new').value, name: $('word-name').value }), (text) => { $('word-note').textContent = text; });
  if (!said) return;
  for (const id of ['word-old', 'word-new', 'word-twice']) $(id).value = '';
  mark(said);
  $('word-note').textContent = 'Saved.';
  record();
}

async function logout(everywhere) {
  if (await run(() => ask('logout', { everywhere }))) page.locked();
}

export default {
  id: 'admins', title: 'Admins', on: () => true,
  // While the setup runs it asks for the password itself (setup.mjs).
  first: (state) => (!state.setup || state.setup.done) && !state.me.password && !sessionStorage.getItem(LATER),
  html: `
    <p id="who"></p>
    <div class="row">
      <button type="button" id="sign-out">Log out</button>
      <button type="button" id="sign-out-all">Log out everywhere</button>
    </div>
    <form id="word" method="post">
      <h2 id="word-title"></h2>
      <p id="word-why"></p>
      <label class="plain stack"><span>Name</span><input id="word-name" name="username" autocomplete="username" autocapitalize="none" spellcheck="false" maxlength="32" required></label>
      <label class="plain stack" id="word-present"><span>Present password</span><input id="word-old" type="password" autocomplete="current-password" maxlength="256"></label>
      <label class="plain stack"><span>New password</span><input id="word-new" type="password" autocomplete="new-password" minlength="12" maxlength="256" required></label>
      <label class="plain stack"><span>The new password again</span><input id="word-twice" type="password" autocomplete="new-password" minlength="12" maxlength="256" required></label>
      <div class="row"><button type="submit" id="word-save"></button><button type="button" id="word-later">Later</button></div>
      <p id="word-note" role="alert"></p>
    </form>
    <div id="owners">
      <h2>Who may use this page</h2>
      <p>Owners may do everything. Helpers see who plays, kick, ban, reset passwords and write the news.</p>
      <p id="people-first" class="quiet">Set your own password first, then you can add others.</p>
      <ul id="people-list" class="list"></ul>
      <form id="people-new" class="row">
        <input id="new-name" maxlength="32" autocomplete="off" autocapitalize="none" spellcheck="false" required aria-label="Name of the new person" placeholder="Name">
        <select id="new-role" aria-label="Role"><option value="helper">Helper</option><option value="owner">Owner</option></select>
        <button type="submit">Add</button>
      </form>
      <h2>Record</h2>
      <p>Who did what here, for the last 90 days.</p>
      <form id="record-search" class="row">
        <input id="record-query" type="search" maxlength="64" autocomplete="off" spellcheck="false" aria-label="Search the record" placeholder="A name">
        <button type="submit">Search</button>
      </form>
      <p id="record-none" class="quiet" role="status"></p>
      <ul id="record-list" class="list"></ul>
      <div class="row" id="record-pages" hidden>
        <button type="button" id="record-before">Newer</button>
        <button type="button" id="record-after">Older</button>
      </div>
    </div>`,
  start() {
    $('word').addEventListener('submit', save);
    $('word-later').addEventListener('click', () => { sessionStorage.setItem(LATER, '1'); location.reload(); });
    $('sign-out').addEventListener('click', () => logout(false));
    $('sign-out-all').addEventListener('click', () => logout(true));
    $('people-new').addEventListener('submit', (e) => { e.preventDefault(); confirmAdd(); });
    $('record-search').addEventListener('submit', (e) => { e.preventDefault(); shown = { from: 0, query: $('record-query').value.trim() }; record(); });
    $('record-query').addEventListener('search', () => { if (!$('record-query').value && shown.query) { shown = { from: 0, query: '' }; record(); } });
    $('record-before').addEventListener('click', () => { shown.from = Math.max(0, shown.from - PAGE); record(); });
    $('record-after').addEventListener('click', () => { shown.from += PAGE; record(); });
  },
  open() {
    for (const id of ['word-old', 'word-new', 'word-twice']) $(id).value = '';
    $('word-note').textContent = '';
    draw();
    record();
  },
};
