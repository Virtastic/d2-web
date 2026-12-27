// The ladder and its seasons.
import { $, ask, button, className, confirm, count, fillList, make, page, row, run, show, tellAsked, when } from './ui.mjs';

const PAGE = 50;  // rows, as the realm sends them (AdminSeason.cpp)
const KINDS = [[0x20, 'Expansion'], [0, 'Classic'], [0x24, 'Expansion, hardcore'], [0x04, 'Classic, hardcore']];
let shown = { season: 0, kind: 0x20, class: -1, from: 0 };  // season 0: the one being played
let season = null;
let timer = 0;

const owner = () => page.state?.me.role === 'owner';
const day = (seconds) => when(seconds * 1000);

async function standings() {
  const { season: id, ...what } = shown;
  const said = await run(() => (id ? ask('season-standings', { id, ...what }) : ask('ladder', what)));
  if (!said) return;
  if (!said.rows.length && shown.from) { shown.from = Math.max(0, shown.from - PAGE); standings(); return; }
  $('ladder-found').textContent = said.found ? count(said.found, 'character', 'characters')
    : !id && season?.changing ? 'The board is empty while the season ends.' : 'Nobody is on this board.';
  show('ladder-pages', said.found > PAGE);
  $('ladder-before').disabled = !shown.from;
  $('ladder-after').disabled = shown.from + PAGE >= said.found;
  fillList('ladder-list', said.rows.map((c) => row(`${c.rank}. ${c.name}`, [c.died && 'dead'],
    [`Level ${c.level} ${className(c.class)}, ${c.experience.toLocaleString()} experience`],
    [!id && owner() && button('Take off', `Take ${c.name} off the ladder`, () => put('ladder-off', c.name))])));
}

async function put(what, name) {
  if (await run(() => ask(what, { name }))) await load();
}

async function past() {
  const said = await run(() => ask('seasons', {}));
  if (!said) return;
  $('ladder-season').replaceChildren(...[{ id: 0, name: 'This season' }, ...said.seasons].map((s) => {
    const option = make('option', s.id ? `${s.name}, ended ${day(s.ended)}` : s.name);
    option.value = s.id;
    return option;
  }));
  $('ladder-season').value = shown.season;
}

// The season, and while it ends again in two seconds; the lists when it has.
async function load() {
  clearTimeout(timer);
  const said = await run(() => ask('season', {}));
  if (!said) return;
  if (said.away) {
    $('season-line').textContent = 'The Battle.net realm is not answering. It may be starting.';
    timer = setTimeout(load, 5000);
    return;
  }
  const was = season;
  season = said;
  $('season-line').textContent = said.changing
    ? `The season is ending${said.all ? `: ${said.done} of ${count(said.all, 'account', 'accounts')} done` : ''}.`
    : `${said.name}${said.started ? `, since ${day(said.started)}` : ''}${said.date ? `. Ends on ${day(said.date)}` : ''}.`;
  show('season-trouble', Boolean(said.trouble));
  $('season-trouble').textContent = !said.trouble ? ''
    : said.changing ? `${said.trouble} It is tried again every few seconds. Look at the server’s disk: it may be full.${said.stuck
      ? ' If it cannot be mended, restore everything from a backup made before the season ended, on the Backups tab: that stops the change and brings the old season back.' : ''}`
      : said.trouble;
  show('season-owner', owner() && !said.changing);
  show('season-planned', Boolean(said.date));
  $('season-plan-line').textContent = said.date ? `This season ends by itself on ${day(said.date)}. The next is called ${said.next}.` : '';
  if (document.activeElement !== $('season-name')) $('season-name').value = said.name;
  if (!$('season-next').value || was?.id !== said.id) $('season-next').value = `Season ${said.id + 1}`;
  show('off-box', said.off.length > 0);
  fillList('off-list', said.off.map((c) => row(c.name, [], [`account ${c.account}`],
    [owner() && button('Put back', `Put ${c.name} back on the ladder`, () => put('ladder-on', c.name))])));
  if (!was || was.id !== said.id || was.changing !== said.changing) await past();
  if (said.changing) timer = setTimeout(load, 2000);
  await standings();
}

const next = () => $('season-next').value.trim();
const COST = 'Every ladder character becomes an ordinary one and keeps everything it has. Players in ladder games are saved and put out, and no ladder game can be made until it is done. The final standings are kept. This cannot be taken back.';

function end() {
  confirm({ title: `End ${season.name}?`, button: 'End the season', name: season.name, after: load,
    text: `${COST} A backup is made first.`,
    yes: async () => (await run(() => ask('season-end', { next: next() }), tellAsked)) && true });
}

function plan() {
  const date = Math.floor(new Date($('season-when').value).getTime() / 1000);
  if (!(date * 1000 > Date.now())) { $('note').textContent = 'Choose a date and time that are still to come.'; return; }
  confirm({ title: `End ${season.name} on ${day(date)}?`, button: 'Set the date', name: season.name, after: load,
    text: `On that day the season ends by itself. ${COST} The server keeps a copy of every character it changes.`,
    yes: async () => (await run(() => ask('season-date', { date, next: next() }), tellAsked)) && true });
}

export default {
  id: 'ladder', title: 'Ladder', on: (state) => state.players,
  html: `
    <p id="season-line" role="status"></p>
    <p id="season-trouble" class="warn" role="alert" hidden></p>
    <div class="row">
      <select id="ladder-season" aria-label="Season"></select>
      <select id="ladder-kind" aria-label="Kind of character"></select>
      <select id="ladder-class" aria-label="Class"></select>
    </div>
    <p id="ladder-found" class="quiet" role="status"></p>
    <ul id="ladder-list" class="list"></ul>
    <div class="row" id="ladder-pages" hidden>
      <button type="button" id="ladder-before">Previous</button>
      <button type="button" id="ladder-after">Next</button>
    </div>
    <div id="off-box" hidden>
      <h2>Taken off the ladder</h2>
      <p class="quiet">Left off the board, here and in the game. They are still ladder characters and play as before.</p>
      <ul id="off-list" class="list"></ul>
    </div>
    <div id="season-owner" hidden>
      <h2>End the season</h2>
      <p>Ladder characters become ordinary ones and keep everything. Players in ladder games are saved and put out. The final standings stay on this page.</p>
      <label class="plain stack"><span>Name of the next season</span><input id="season-next" maxlength="30" autocomplete="off"></label>
      <div class="row"><button type="button" id="season-now">End the season now</button></div>
      <label class="plain stack"><span>Or end it by itself on</span><input id="season-when" type="datetime-local"></label>
      <div class="row"><button type="button" id="season-plan">Set this date</button></div>
      <div id="season-planned" hidden>
        <p id="season-plan-line"></p>
        <div class="row"><button type="button" id="season-unplan">Take the date back</button></div>
      </div>
      <h2>Name of this season</h2>
      <form id="season-rename" class="row">
        <input id="season-name" maxlength="30" autocomplete="off" aria-label="Name of this season">
        <button type="submit">Rename</button>
      </form>
    </div>`,
  start() {
    const options = (id, list) => $(id).replaceChildren(...list.map(([value, text]) => {
      const option = make('option', text);
      option.value = value;
      return option;
    }));
    options('ladder-kind', KINDS);
    options('ladder-class', [[-1, 'All classes'], ...[0, 1, 2, 3, 4, 5, 6].map((n) => [n, className(n)])]);
    for (const [id, what] of [['ladder-season', 'season'], ['ladder-kind', 'kind'], ['ladder-class', 'class']]) {
      $(id).addEventListener('change', () => { shown = { ...shown, [what]: Number($(id).value), from: 0 }; standings(); });
    }
    $('ladder-before').addEventListener('click', () => { shown.from = Math.max(0, shown.from - PAGE); standings(); });
    $('ladder-after').addEventListener('click', () => { shown.from += PAGE; standings(); });
    $('season-now').addEventListener('click', end);
    $('season-plan').addEventListener('click', plan);
    $('season-unplan').addEventListener('click', async () => { if (await run(() => ask('season-date', { date: 0 }))) load(); });
    $('season-rename').addEventListener('submit', async (e) => {
      e.preventDefault();
      if (await run(() => ask('season-name', { name: $('season-name').value.trim() }))) { $('season-name').blur(); season = null; load(); }
    });
  },
  open() { season = null; load(); },
  close: () => clearTimeout(timer),
};
