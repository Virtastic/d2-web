// The admin page: the way in, and one tab after the other. A tab is a module with
//   id, title    its section's id and its button
//   html         what is in the section, put there once
//   on(state)    whether this server has it; role: 'owner' keeps it from helpers
//   start()      once, after html is there
//   open()       each time it is looked at, and close() when it no longer is
//   first(state) whether it has to be gone through before anything else: a setup
import { $, ask, note, page, run, show, startUi } from './ui.mjs';
import setup from './setup.mjs';
import players from './players.mjs';
import accounts from './accounts.mjs';
import ladder from './ladder.mjs';
import channels from './channels.mjs';
import rules from './rules.mjs';
import settings from './settings.mjs';
import backups from './backups.mjs';
import server from './server.mjs';
import people from './people.mjs';

const TABS = [setup, players, accounts, ladder, channels, rules, settings, backups, server, people];
let tab = null;

const mine = () => TABS.filter((t) => t.on(page.state) && (t.role !== 'owner' || page.state.me.role === 'owner'));

page.locked = () => {
  page.state = null;
  tab?.close?.();
  tab = null;
  for (const d of document.querySelectorAll('dialog[open]')) d.close();
  page.setup(null);
  $('lead').textContent = 'For the people who run this server.';
  show('signin', true);
  show('tabs', false);
  for (const t of TABS) show(t.id, false);
};

// A setup has the page to itself, under a title of its own.
page.setup = (what) => {
  $('title').textContent = what?.title ?? 'Your server';
  $('lead').textContent = what?.lead ?? '';
  show('tabs', !what && Boolean(page.state));
};

function go(to) {
  tab?.close?.();
  tab = to;
  note('');
  show('signin', false);
  page.setup(null);
  $('tabs').replaceChildren(...mine().map((t) => {
    const b = document.createElement('button');
    b.type = 'button';
    b.textContent = t.title;
    b.setAttribute('aria-current', String(t === tab));
    b.addEventListener('click', () => { go(t); [...$('tabs').children].find((c) => c.textContent === t.title)?.focus(); });
    return b;
  }));
  for (const t of TABS) show(t.id, t === tab);
  tab.open?.();
}

async function load() {
  const said = await run(() => ask('state'));
  if (!said) return;
  page.state = said;
  const all = mine();
  go(all.find((t) => t.first?.(said)) ?? all[0]);
}

async function enter(text) {
  const code = text.slice(text.lastIndexOf('#') + 1).trim();
  if (!code) return;
  note('Checking');
  try {
    const { status } = await ask('enter', code);
    if (status === 204) { await load(); return; }
    page.locked();
    note(status === 429 ? 'Too many tries. Wait a few minutes.' : 'That link does not work, or was used already. "d2-host admin" prints a new one.');
  } catch { page.locked(); note('The server did not answer. Try again.'); }
}

async function login(e) {
  e.preventDefault();
  note('Checking');
  try {
    const { status, said } = await ask('login', { name: $('login-name').value, password: $('login-word').value });
    if (status === 200) { $('login-word').value = ''; await load(); return; }
    note(said.error ?? 'The server did not answer. Try again.');
  } catch { note('The server did not answer. Try again.'); }
}

// The secret leaves the address, and the history, before anything else happens.
function fromAddress() {
  const { hash } = location;
  if (!hash) return false;
  history.replaceState(null, '', location.pathname + location.search);
  enter(hash);
  return true;
}

for (const t of TABS) {
  const section = document.createElement('section');
  section.id = t.id;
  section.hidden = true;
  section.innerHTML = t.html;  // the module's own text, and nobody's else
  $('sections').append(section);
}
startUi();
for (const t of TABS) t.start?.();
$('login').addEventListener('submit', login);
$('enter').addEventListener('submit', (e) => { e.preventDefault(); enter($('code').value); $('code').value = ''; });
addEventListener('hashchange', fromAddress);
if (!fromAddress()) load();
