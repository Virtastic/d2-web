// Who is online, and the games: asked again every few seconds while they are looked at.
import { $, ask, button, confirm, count, fillList, hero, make, page, row, run, show, span, tellAsked } from './ui.mjs';

const DIFFICULTIES = ['Normal', 'Nightmare', 'Hell'];
let timer = 0;
let open = false;

async function watch() {
  clearTimeout(timer);
  if (!page.state || !open) return;
  if (!document.hidden) {
    let answer;
    try { answer = await ask('online', {}); } catch { answer = { said: { away: true } }; }
    if (!page.state || !open) return;
    if (answer.status === 401) { page.locked(); return; }
    draw(answer.said);
  }
  clearTimeout(timer);
  timer = setTimeout(watch, 4000);
}

function draw(said) {
  const here = Boolean(said.online);
  show('away', !here);
  show('live', here);
  if (!here) return;
  $('online-title').textContent = said.online.length ? `Online now: ${said.online.length}` : 'Online now';
  $('games-title').textContent = said.games.length ? `Games: ${said.games.length}` : 'Games';
  show('online-none', !said.online.length);
  show('games-none', !said.games.length);
  fillList('online', said.online.map((p) => row(p.account, [], [
    p.character ? hero(p.character) : 'choosing a character',
    `${p.game ? `in the game ${p.game}` : p.channel ? `in the channel ${p.channel}` : 'in the menus'}, for ${span(p.seconds)}, from ${p.address}`,
  ], [button('Kick', `Kick ${p.account}`, () => confirmKick(p.account, watch)), button('Ban', `Ban ${p.account}`, () => confirmBan(p.account, watch))])));
  fillList('games', said.games.map((g) => row(g.name, [g.private && 'password', g.hardcore && 'hardcore', !g.expansion && 'classic', g.ladder && 'ladder'], [
    g.description,
    `${DIFFICULTIES[g.difficulty] ?? ''}, ${g.players.length} of ${count(g.max, 'player', 'players')}, played for ${span(g.seconds)}`,
    ...g.players.map((p) => `${hero(p)}${p.account ? ` (${p.account})` : ''}`)],
  page.state.me.role === 'owner' ? [button('End game', `End the game ${g.name}`, () => confirmEnd(g.name, watch))] : [])));
}

function confirmEnd(game, after) {
  confirm({ title: `End the game ${game}?`, button: 'End game', after,
    text: 'Everybody in it is saved and put out of the game, and the game goes away. Their characters are kept.',
    yes: async () => (await run(() => ask('game-end', { game }), tellAsked)) && true });
}

async function send() {
  const text = $('message-text').value.trim();
  $('message-sent').textContent = '';
  if (!text) return;
  const said = await run(() => ask('message', { text }));
  if (!said) return;
  $('message-text').value = '';
  $('message-sent').textContent = said.chat + said.games
    ? `Sent to ${count(said.chat, 'player', 'players')} in chat and ${count(said.games, 'player', 'players')} in games.`
    : 'Nobody is in chat or in a game, so nobody got it.';
}

export function confirmKick(name, after) {
  confirm({ title: `Kick ${name}?`, button: 'Kick', after, text: 'They are disconnected, and their character is saved as it is. They can come back at once.',
    yes: async () => (await run(() => ask('kick', { name }), tellAsked)) && true });
}

export async function confirmBan(name, after) {
  const { said } = await ask('online', {}).catch(() => ({ said: {} }));
  const all = said.online ?? [];
  const here = all.find((p) => p.account.toLowerCase() === name.toLowerCase());
  const others = here ? all.filter((p) => p !== here && p.address === here.address).map((p) => p.account) : [];
  const [fields, minutes, reason] = banFields();
  confirm({ title: `Ban ${name}?`, button: 'Ban', after,
    text: 'They are disconnected and cannot log on to this account again until the ban ends. The account and its characters are kept.',
    check: here && `Also ban the address they play from, ${here.address}. Everybody in the same home, or behind the same proxy, has the same one.`,
    warn: (on) => on && others.length && `${others.join(', ')} ${others.length === 1 ? 'is' : 'are'} online from the same address and could not come back either.`,
    yes: async (address) => (await run(() => ask('ban', { name, address, minutes: Number(minutes.value), reason: reason.value }), tellAsked)) && true });
  $('ask-text').after(fields);
  $('ask').addEventListener('close', () => fields.remove(), { once: true });
}

const LENGTHS = [[0, 'until you unban them'], [60, 'one hour'], [1440, 'one day'], [10080, 'one week'], [43200, '30 days']];

// How long and why, in the dialog that asks.
function banFields() {
  document.querySelector('.ban-fields')?.remove();
  const fields = make('div', '', 'ban-fields');
  const minutes = document.createElement('select');
  minutes.id = 'ban-minutes';
  minutes.append(...LENGTHS.map(([value, text]) => new Option(text, value)));
  const reason = document.createElement('input');
  reason.id = 'ban-reason';
  reason.maxLength = 80;
  reason.autocomplete = 'off';
  for (const [text, input] of [['How long', minutes], ['Reason, which the player reads at logon (may be left empty)', reason]]) {
    const label = make('label', '', 'plain stack');
    label.append(make('span', text), input);
    fields.append(label);
  }
  return [fields, minutes, reason];
}

export default {
  id: 'players', title: 'Players', on: (state) => state.players,
  html: `
    <p id="away" class="warn" hidden>The Battle.net realm does not answer at the moment. This page keeps asking.</p>
    <div id="live">
      <form id="message">
        <h2>Message to everyone</h2>
        <div class="row">
          <input id="message-text" maxlength="200" autocomplete="off" aria-label="Message to everyone" placeholder="Restart in ten minutes">
          <button type="submit">Send</button>
        </div>
        <p class="quiet">Those in a chat channel or in a game see it at once. Those still in the menus do not.</p>
        <p id="message-sent" class="quiet" role="status"></p>
      </form>
      <h2 id="online-title">Online now</h2>
      <p id="online-none" class="quiet">Nobody is online.</p>
      <ul id="online" class="list"></ul>
      <h2 id="games-title">Games</h2>
      <p id="games-none" class="quiet">No game is running.</p>
      <ul id="games" class="list"></ul>
    </div>`,
  start() {
    document.addEventListener('visibilitychange', () => { if (!document.hidden) watch(); });
    $('message').addEventListener('submit', (e) => { e.preventDefault(); send(); });
  },
  open() { open = true; watch(); },
  close() { open = false; clearTimeout(timer); },
};
