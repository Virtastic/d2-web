// The realm's accounts, each with its characters; a look at one of them; and the bin of what was
// deleted.
import { $, ask, button, confirm, count, fillList, hero, line, make, page, reveal, row, run, show, tellAsked, when } from './ui.mjs';
import { confirmBan, confirmKick } from './players.mjs';

const PAGE = 50;  // accounts or things in the bin, as the realm sends them (Admin.cpp, AdminPlayers.cpp)
const ACTS = 5, DIFFICULTIES = ['Normal', 'Nightmare', 'Hell'];
const SLOTS = ['', 'Head', 'Neck', 'Body', 'Right hand', 'Left hand', 'Right ring', 'Left ring', 'Belt', 'Feet', 'Hands', 'Second right hand', 'Second left hand'];
const QUALITIES = ['', 'poor', '', 'superior', 'magic', 'set', 'rare', 'unique', 'crafted', 'tempered'];
let shown = { from: 0, query: '', banned: false };
let binFrom = 0;
const owner = () => page.state?.me?.role === 'owner';

async function load() {
  show('make', owner());
  loadBin();
  const said = await run(() => ask('accounts', shown));
  if (!said) return;
  if (!said.accounts.length && shown.from) { shown.from = Math.max(0, shown.from - PAGE); load(); return; }
  const all = !shown.query && !shown.banned;
  $('found').textContent = !said.all ? 'There are no accounts yet. Players make their own in the game, under Battle.net.'
    : all ? count(said.all, 'account', 'accounts') : `${said.found || 'None'} of ${count(said.all, 'account', 'accounts')}`;
  show('pages', said.found > PAGE);
  $('before').disabled = !shown.from;
  $('after').disabled = shown.from + PAGE >= said.found;
  fillList('account-list', said.accounts.map(account));
}

function account(a) {
  const item = row(a.name, [a.online && 'online', a.banned && 'banned'], [], [
    a.online && button('Kick', `Kick ${a.name}`, () => confirmKick(a.name, load)),
    button('Reset password', `Reset the password of ${a.name}`, () => confirmReset(a.name)),
    a.banned ? button('Unban', `Unban ${a.name}`, async () => { if (await run(() => ask('unban', { name: a.name }))) load(); })
      : button('Ban', `Ban ${a.name}`, () => confirmBan(a.name, load)),
    owner() && button('Delete', `Delete ${a.name}`, () => confirmDelete(a.name, a.characters.length)),
  ]);
  const text = item.querySelector('.text');
  for (const c of a.characters) {
    const one = make('div', '', 'hero quiet');
    one.append(make('span', hero(c)), button('Look', `Look at ${c.name} of ${a.name}`, () => look(a.name, c.name)));
    text.append(one);
  }
  text.append(make('div', a.characters.length ? `${count(a.characters.length, 'character', 'characters')}, last saved ${when(a.played * 1000)}` : 'no characters', 'quiet'));
  return item;
}

// What a save says of a character.
export function sheet(c) {
  const lines = [];
  if (c.game) lines.push(`In the game ${c.game} now. What is shown is what was saved last.`);
  lines.push(`Last saved ${when(c.saved * 1000)}`);
  if (!c.played) return [...lines, 'Made, and not played yet.'];
  const beaten = Math.min(Math.floor(c.beaten / (c.expansion ? ACTS : ACTS - 1)), DIFFICULTIES.length);
  if (c.difficulty >= 0) lines.push(`Was last in Act ${c.act + 1} on ${DIFFICULTIES[c.difficulty]}`);
  lines.push(beaten ? `Has finished ${DIFFICULTIES.slice(0, beaten).join(', ')}` : 'Has finished no difficulty yet');
  lines.push(`Experience ${c.experience.toLocaleString()}`);
  lines.push(`Gold ${c.gold.toLocaleString()}, and ${c.stash.toLocaleString()} in the stash`);
  lines.push(`${count(c.carried, 'other item', 'other items')} in the inventory, belt and stash`);
  return lines;
}
export const worn = (item) => `${SLOTS[item.slot] ?? 'Worn'}: ${item.code}${[QUALITIES[item.quality], item.ethereal && 'ethereal',
  item.socketed && 'socketed', item.runeword && 'runeword'].filter(Boolean).map((w) => `, ${w}`).join('')}`;

async function look(name, character) {
  const c = await run(() => ask('character', { name, character }));
  if (!c) return;
  $('look-title').textContent = c.name;
  $('look-kind').textContent = `${hero(c)}, on the account ${name}`;
  $('look-lines').replaceChildren(...sheet(c).map(line));
  show('look-damaged', c.damaged);
  show('look-gear', c.played && c.worn.length > 0);
  $('look-worn').replaceChildren(...c.worn.map((i) => line(worn(i))));
  show('look-delete', owner());
  $('look-delete').onclick = () => { $('look').close(); confirmDeleteCharacter(name, c.name); };
  if (!$('look').open) $('look').showModal();
}

function confirmDeleteCharacter(name, character) {
  confirm({ title: `Delete ${character}?`, button: 'Delete', after: load,
    text: `${character} is taken out of any game, saved, and put in the bin. It can be brought back for 30 days, as long as nobody has made a character of that name since.`,
    yes: async () => (await run(() => ask('character-delete', { name, character }), tellAsked)) && true });
}

function confirmDelete(name, characters) {
  confirm({ title: `Delete ${name}?`, button: 'Delete', name, after: load,
    text: `The account${characters ? ` and its ${count(characters, 'character', 'characters')}` : ''} go to the bin. Whoever is on it is disconnected. It can be brought back for 30 days.`,
    yes: async () => (await run(() => ask('delete', { name }), tellAsked)) && true });
}

async function loadBin() {
  const said = await run(() => ask('bin', { from: binFrom }));
  if (!said) return;
  if (!said.entries.length && binFrom) { binFrom = Math.max(0, binFrom - PAGE); loadBin(); return; }
  show('bin-none', !said.all);
  show('bin-pages', said.all > PAGE);
  $('bin-before').disabled = !binFrom;
  $('bin-after').disabled = binFrom + PAGE >= said.all;
  fillList('bin', said.entries.map((e) => {
    const what = e.name || `the account ${e.account}`;
    return row(e.name || e.account, [e.name ? 'character' : 'account'], [
      e.name && `of the account ${e.account}`,
      ...e.characters.map(hero),
      `Deleted ${when(e.deleted * 1000)}. Gone for good after ${when((e.deleted + said.days * 86400) * 1000)}.`,
    ], owner() ? [
      button('Bring back', `Bring back ${what}`, () => confirmRestore(e, what)),
      button('Delete for good', `Delete ${what} for good`, () => confirmForGood(e, what)),
    ] : []);
  }));
}

function confirmRestore(e, what) {
  const ended = e.ended && (e.name ? 'Its season has ended since, so it comes back as an ordinary character, not a ladder one.'
    : 'Characters whose season has ended since come back as ordinary ones, not ladder ones.');
  confirm({ title: `Bring back ${what}?`, button: 'Bring back', after: load,
    text: [e.name ? `It returns to the account ${e.account} as it was saved.` : 'The account returns with its password, e-mail address, friends and characters.',
      ended].filter(Boolean).join(' '),
    yes: async () => (await run(() => ask('bin-restore', { id: e.id }), tellAsked)) && true });
}

function confirmForGood(e, what) {
  confirm({ title: `Delete ${what} for good?`, button: 'Delete for good', after: load,
    text: 'This cannot be undone. Only a backup made before brings it back.',
    yes: async () => (await run(() => ask('bin-delete', { id: e.id }), tellAsked)) && true });
}

async function makeAccount() {
  const name = $('make-name').value.trim();
  $('made').textContent = '';
  if (!await run(() => ask('account-make', { name, password: $('make-password').value }))) return;
  $('make-name').value = '';
  $('make-password').value = '';
  await load();
  $('made').textContent = `The account ${name} is made. Give them the password yourself: it cannot be read here later.`;
}

function confirmReset(name) {
  confirm({ title: `Reset the password of ${name}?`, button: 'Make a code',
    text: 'This makes a one-time code, which they use to choose a new password. Their present password works until then.',
    yes: async () => {
      const said = await run(() => ask('reset', { name }), tellAsked);
      if (said) {
        reveal(`Code for ${name}`, 'It is shown only now: send it to them privately. In the game they open Battle.net, Account Settings, Change Password, and give the code as the old password. It works once, for 24 hours.', said.code);
      }
      return null;
    } });
}

export default {
  id: 'accounts', title: 'Accounts', on: (state) => state.players,
  html: `
    <form id="search" class="row">
      <input id="query" type="search" maxlength="15" autocomplete="off" spellcheck="false" aria-label="Account or character" placeholder="Account, or a character's whole name">
      <button type="submit">Search</button>
      <label class="plain"><input type="checkbox" id="only-banned"> Banned only</label>
    </form>
    <p id="found" class="quiet" role="status"></p>
    <ul id="account-list" class="list"></ul>
    <div class="row" id="pages" hidden>
      <button type="button" id="before">Previous</button>
      <button type="button" id="after">Next</button>
    </div>
    <form id="make" hidden>
      <h2>Make an account</h2>
      <div class="row">
        <input id="make-name" maxlength="15" autocomplete="off" autocapitalize="off" spellcheck="false" aria-label="Name of the new account" placeholder="Name">
        <input id="make-password" maxlength="12" autocomplete="off" autocapitalize="off" spellcheck="false" aria-label="Password of the new account" placeholder="Password, 4 to 12">
        <button type="submit">Make account</button>
      </div>
      <p id="made" class="quiet" role="status"></p>
    </form>
    <h2>Bin</h2>
    <p class="quiet">Deleted accounts and characters are kept here for 30 days.</p>
    <p id="bin-none" class="quiet">The bin is empty.</p>
    <ul id="bin" class="list"></ul>
    <div class="row" id="bin-pages" hidden>
      <button type="button" id="bin-before">Newer</button>
      <button type="button" id="bin-after">Older</button>
    </div>
    <dialog id="look" aria-labelledby="look-title">
      <h2 id="look-title"></h2>
      <p id="look-kind"></p>
      <p id="look-damaged" class="warn" hidden>Parts of this save could not be read.</p>
      <ul id="look-lines" class="plain-list"></ul>
      <div id="look-gear">
        <h3>Worn</h3>
        <ul id="look-worn" class="plain-list"></ul>
        <p class="quiet">Items are shown by the game's short code for their kind, such as cap or hax. Names and properties are not read.</p>
      </div>
      <div class="row end"><button type="button" id="look-delete">Delete</button><button type="button" id="look-close">Close</button></div>
    </dialog>`,
  start() {
    $('search').addEventListener('submit', (e) => { e.preventDefault(); shown = { ...shown, from: 0, query: $('query').value.trim() }; load(); });
    $('query').addEventListener('search', () => { if (!$('query').value && shown.query) { shown = { ...shown, from: 0, query: '' }; load(); } });
    $('only-banned').addEventListener('change', () => { shown = { ...shown, from: 0, banned: $('only-banned').checked }; load(); });
    $('before').addEventListener('click', () => { shown.from = Math.max(0, shown.from - PAGE); load(); });
    $('after').addEventListener('click', () => { shown.from += PAGE; load(); });
    $('bin-before').addEventListener('click', () => { binFrom = Math.max(0, binFrom - PAGE); loadBin(); });
    $('bin-after').addEventListener('click', () => { binFrom += PAGE; loadBin(); });
    $('make').addEventListener('submit', (e) => { e.preventDefault(); makeAccount(); });
    $('look-close').addEventListener('click', () => $('look').close());
  },
  open: load,
};
