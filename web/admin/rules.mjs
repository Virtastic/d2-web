// The realm's rules: bans, new accounts, limits, its name and its numbers. A helper gets the bans.
import { $, ask, button, className, count, fillList, make, page, row, run, show, when } from './ui.mjs';

const BANDS = ['1–9', '10–29', '30–49', '50–69', '70–89', '90–99'];
const CHECKS = ['ladder-characters', 'hardcore-characters', 'classic-characters', 'ladder-games', 'hardcore-games', 'classic-games',
  'stash-pages', 'auto-gold', 'ladder-items', 'pandemonium-event', 'immunity-charms', 'terror-zones', 'tall-view'];
const VALUES = ['accounts-per-hour', 'max-games', 'max-players', 'stash-own-pages', 'stash-shared-pages', 'name', 'description'];
let rules = null;  // as the realm has them
let timer = 0;

const owner = () => page.state.me.role === 'owner';
const svg = (name, attributes) => {
  const e = document.createElementNS('http://www.w3.org/2000/svg', name);
  for (const [key, value] of Object.entries(attributes)) e.setAttribute(key, value);
  return e;
};

async function loadBans() {
  const said = await run(() => ask('bans', {}));
  if (!said) return;
  const ends = (t) => (t ? `until ${when(t * 1000)}` : 'until you unban them');
  show('bans-none', !said.bans.length);
  fillList('bans', said.bans.map((b) => row(b.account, [], [ends(b.until), b.reason && `Reason: ${b.reason}`], [
    button('Unban', `Unban ${b.account}`, () => run(() => ask('unban', { name: b.account })).then((s) => { if (s) loadBans(); })),
  ])));
  show('addresses-part', said.addresses.length > 0);
  fillList('addresses', said.addresses.map((a) => row(a.address, [], [`banned with ${a.account}, ${ends(a.until)}`], [
    button('Lift', `Lift the ban of ${a.address}`, () => run(() => ask('address-unban', { address: a.address })).then((s) => { if (s) loadBans(); })),
  ])));
  const more = [said.all > said.bans.length && `${said.all - said.bans.length} more bans`,
    said.allAddresses > said.addresses.length && `${said.allAddresses - said.addresses.length} more addresses`].filter(Boolean);
  $('bans-more').textContent = more.length ? `And ${more.join(' and ')} not shown here.` : '';
}

function chart(rows) {
  const most = Math.max(1, ...rows.map(([, n]) => n));
  return rows.map(([name, n, detail]) => {
    const item = make('li');
    const bar = svg('svg', { viewBox: '0 0 100 8', preserveAspectRatio: 'none', class: 'bar', 'aria-hidden': 'true' });
    bar.append(svg('rect', { width: (100 * n) / most, height: 8 }));
    item.append(make('span', name), bar, make('b', String(n)));
    if (detail) item.append(make('div', detail, 'quiet'));
    return item;
  });
}

function days(said) {
  const most = new Map(said.days);
  const values = Array.from({ length: 90 }, (_, i) => most.get(said.today - 89 + i) ?? 0);
  const top = Math.max(1, ...values);
  const graph = svg('svg', { viewBox: '0 0 90 40', preserveAspectRatio: 'none', class: 'days', role: 'img',
    'aria-label': `Most players online by day over the last 90 days, at most ${Math.max(0, ...values)}` });
  values.forEach((n, i) => {
    if (!n) return;
    const bar = svg('rect', { x: i + 0.1, y: 40 - (40 * n) / top, width: 0.8, height: (40 * n) / top });
    const title = svg('title', {});
    title.textContent = `${new Date((said.today - 89 + i) * 86400000).toLocaleDateString(undefined, { timeZone: 'UTC' })}: ${n}`;
    bar.append(title);
    graph.append(bar);
  });
  $('days').replaceChildren(graph);
  $('days-note').textContent = `The last 90 days up to today. The highest was ${count(Math.max(0, ...values), 'player', 'players')} at once.`;
}

async function loadNumbers() {
  clearTimeout(timer);
  const said = await run(() => ask('numbers', {}));
  if (!said || $('rules').hidden) return;
  const all = said.characters.map((bands) => bands.reduce((a, b) => a + b, 0));
  $('totals').textContent = `${count(said.accounts, 'account', 'accounts')}, ${said.online} online now`
    + (said.counted ? `, ${count(all.reduce((a, b) => a + b, 0), 'character', 'characters')}.` : '. The characters are being counted.');
  show('counted', Boolean(said.counted));
  if (said.counted) {
    fillList('classes', chart(all.map((n, i) => [className(i), n])));
    fillList('levels', chart(BANDS.map((band, i) => [`Level ${band}`, said.characters.reduce((sum, bands) => sum + bands[i], 0)])));
  }
  days(said);
  if (said.counting) timer = setTimeout(loadNumbers, 1500);
}

function fill() {
  $('accounts-closed').checked = rules.accounts === 'closed';
  $('accounts-open').checked = rules.accounts === 'open';
  for (const name of CHECKS) $(`rule-${name}`).checked = rules[name] === '1';
  for (const name of VALUES) $(`rule-${name}`).value = rules[name];
}

async function loadRules() {
  const said = await run(() => ask('rules', {}));
  if (!said) return;
  rules = said.rules;
  fill();
}

async function save(e) {
  e.preventDefault();
  if (!rules) return;
  const wanted = { accounts: $('accounts-closed').checked ? 'closed' : 'open' };
  for (const name of CHECKS) wanted[name] = $(`rule-${name}`).checked ? '1' : '0';
  for (const name of VALUES) wanted[name] = $(`rule-${name}`).value;
  wanted.name = wanted.name.trim();
  const changes = Object.fromEntries(Object.entries(wanted).filter(([name, value]) => value !== rules[name]));
  if (!Object.keys(changes).length) { $('rules-saved').textContent = 'Nothing was changed.'; return; }
  const said = await run(() => ask('rules-set', changes));
  if (!said) return;
  rules = said.rules;
  fill();
  $('rules-saved').textContent = 'Saved. It is in effect now.';
}

const check = (name, text) => `<label class="plain"><input type="checkbox" id="rule-${name}"> <span>${text}</span></label>`;
const field = (name, text, attributes) => `<label class="plain stack"><span>${text}</span><input id="rule-${name}" ${attributes}></label>`;

export default {
  id: 'rules', title: 'Realm', on: (state) => state.players,
  html: `
    <div id="numbers">
      <h2>Numbers</h2>
      <p id="totals" class="quiet"></p>
      <div id="counted" hidden>
        <h3>Characters by class</h3>
        <ul id="classes" class="chart"></ul>
        <h3>Characters by level</h3>
        <ul id="levels" class="chart"></ul>
      </div>
      <h3>Most players online, by day</h3>
      <div id="days"></div>
      <p id="days-note" class="quiet"></p>
    </div>

    <h2>Bans</h2>
    <p id="bans-none" class="quiet">Nobody is banned. You ban somebody under Players or Accounts.</p>
    <ul id="bans" class="list"></ul>
    <div id="addresses-part" hidden>
      <h3>Banned addresses</h3>
      <p class="quiet">Nobody can connect from these. Lifting one leaves the account banned.</p>
      <ul id="addresses" class="list"></ul>
    </div>
    <p id="bans-more" class="quiet"></p>

    <form id="rules-form">
      <h2>Rules</h2>
      <p>What is there already stays: accounts, characters and running games are not touched.</p>
      <fieldset>
        <legend>New accounts</legend>
        <label><input type="radio" name="accounts" id="accounts-open" value="open"><span><b>Open</b>
          Anyone who gets to the game makes their own.</span></label>
        <label><input type="radio" name="accounts" id="accounts-closed" value="closed"><span><b>Closed</b>
          Nobody can make one in the game, and is told so. You make accounts for people under Accounts.</span></label>
        ${field('accounts-per-hour', 'New accounts from one address in an hour', 'type="number" min="1" max="1000" required')}
      </fieldset>
      <fieldset>
        <legend>Games</legend>
        ${field('max-games', 'Most games at once (0: no limit of yours)', 'type="number" min="0" max="1000" required')}
        ${field('max-players', 'Most players in one game (1 to 8)', 'type="number" min="1" max="8" required')}
        <p>Players may make new games of these kinds. A game that is refused says why in the chat.</p>
        ${check('ladder-games', 'Ladder')}
        ${check('hardcore-games', 'Hardcore')}
        ${check('classic-games', 'Classic (without the expansion)')}
      </fieldset>
      <fieldset>
        <legend>Characters</legend>
        <p>Players may make new characters of these kinds. For one that is not ticked, the game only says that the server rejected the character’s name.</p>
        ${check('ladder-characters', 'Ladder')}
        ${check('hardcore-characters', 'Hardcore')}
        ${check('classic-characters', 'Classic (without the expansion)')}
      </fieldset>
      <fieldset>
        <legend>Stash pages</legend>
        <p>Gives expansion characters more pages in the stash: pages of their own, and shared pages that all of an account’s characters can use. Softcore, hardcore and ladder characters each have their own shared pages. One character of an account can use them at a time, and a season’s ladder pages move to the others when it ends.</p>
        <p class="quiet">Players get it from their next game. Turning it off hides the pages and keeps everything on them.</p>
        ${check('stash-pages', 'More stash pages')}
        ${field('stash-own-pages', 'Pages of a character’s own (1 to 500)', 'type="number" min="1" max="500" required')}
        ${field('stash-shared-pages', 'Shared pages (1 to 500)', 'type="number" min="1" max="500" required')}
      </fieldset>
      <fieldset>
        <legend>Gold</legend>
        <p>Players who turn it on in their loot settings pick up gold by walking over it.</p>
        <p class="quiet">Players get it from their next game. Turning it off stops it for everybody at once.</p>
        ${check('auto-gold', 'Automatic gold pickup')}
      </fieldset>
      <fieldset>
        <legend>Ladder items and the Pandemonium Event</legend>
        <p>Some unique items, runewords and Horadric Cube recipes are only had in ladder games. Ticked, all games have them.</p>
        ${check('ladder-items', 'Ladder items in every game')}
        <p>The event, for ladder and other games alike: in Hell, the cube makes portals from Harrogath out of three keys, and then out of the three organs its bosses drop. Behind the last is Uber Tristram and the Hellfire Torch.</p>
        ${check('pandemonium-event', 'Pandemonium Event')}
        <p class="quiet">A change holds from the next time somebody joins a game. Items made until then stay.</p>
      </fieldset>
      <fieldset>
        <legend>Immunity charms</legend>
        <p>Not in the original game: six rare grand charms, one for each kind of damage. Whoever carries one can hurt monsters immune to that damage, and has a far worse resistance to it. In Hell, champions, uniques and bosses of the hardest areas and of Terror Zones drop them.</p>
        ${check('immunity-charms', 'Charms that break immunities')}
        <p class="quiet">A change holds from the next time somebody joins a game. Turned off, charms found until then stay but break nothing.</p>
      </fieldset>
      <fieldset>
        <legend>Terror Zones</legend>
        <p>Not in the original game: every 30 minutes, at the full and the half hour, another group of areas has monsters two levels above the player who made the game, who must have beaten Baal in that difficulty. They give a quarter more experience and drop items of their level. All games have the same zone, and players are told which in the chat.</p>
        ${check('terror-zones', 'Terror Zones')}
        <p class="quiet">A change holds from the next time somebody joins a game. Monsters already there stay as they are.</p>
      </fieldset>
      <fieldset>
        <legend>Taller view</legend>
        <p>Not in the original game: players may choose a view higher than 600 lines, and so see further. Off, everybody has 600.</p>
        ${check('tall-view', 'Allow the taller view')}
        <p class="quiet">A change holds from the next game a player enters.</p>
      </fieldset>
      <fieldset>
        <legend>The realm</legend>
        ${field('name', 'Name, as players see it in the game', 'maxlength="15" required autocomplete="off" spellcheck="false"')}
        <p class="quiet">Up to 15 letters, digits, spaces and - _ . '. Who is in the chat shows the old name until their next game.</p>
        ${field('description', 'Description, the first line of the news (may be left empty)', 'maxlength="100" autocomplete="off"')}
      </fieldset>
      <div class="row"><button type="submit">Save rules</button><span id="rules-saved" class="saved" role="status"></span></div>
    </form>`,
  start() { $('rules-form').addEventListener('submit', save); },
  open() {
    show('numbers', owner());
    show('rules-form', owner());
    loadBans();
    if (owner()) { loadRules(); loadNumbers(); }
  },
  close() { clearTimeout(timer); },
};
