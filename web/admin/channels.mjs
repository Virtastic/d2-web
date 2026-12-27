// The chat's channels: who is in which, asked again every few seconds while they are looked at.
import { $, ask, button, confirm, count, fillList, make, page, row, run, show, span, tellAsked } from './ui.mjs';

let timer = 0;
let open = false;
let asked = null;   // what the dialog with one field is for: { send(value) }
let said = null;    // the last answer about the channels

const owner = () => page.state.me.role === 'owner';
const post = (what, body, tell) => run(() => ask(what, body), tell);
const act = async (what, body) => { const done = await post(what, body); watch(); return done; };

async function watch() {
  clearTimeout(timer);
  if (!page.state || !open) return;
  if (!document.hidden) {
    let answer;
    try { answer = await ask('channels', {}); } catch { answer = { said: { away: true } }; }
    if (!page.state || !open) return;
    if (answer.status === 401) { page.locked(); return; }
    draw(answer.said);
  }
  clearTimeout(timer);
  timer = setTimeout(watch, 4000);
}

// The one field that moving and silencing need.
function field(what) {
  asked = what;
  $('chan-title').textContent = what.title;
  $('chan-text').textContent = what.text;
  $('chan-label').textContent = what.label;
  $('chan-value').type = what.type;
  $('chan-value').value = what.value;
  $('chan-value').setAttribute('list', what.list ?? '');
  $('chan-yes').textContent = what.button;
  $('chan-note').textContent = '';
  $('chan-ask').showModal();
}

const move = (user) => field({ title: `Move ${user.name}`, label: 'To the channel', type: 'text', value: '', list: 'chan-names', button: 'Move',
  text: 'They are told that you moved them. A channel nobody is in yet is made by moving somebody there.',
  send: (to) => post('channel-move', { name: user.account, to }, (t) => { $('chan-note').textContent = t; }) });

const silence = (account) => field({ title: `Silence ${account}`, label: 'For how many minutes', type: 'number', value: '10', button: 'Silence',
  text: 'They can read, but not talk in channels, whisper or emote, and they are told how long is left. Inside a game they can still talk with the others in it.',
  send: (minutes) => post('silence', { name: account, minutes: Number(minutes) }, (t) => { $('chan-note').textContent = t; }) });

const talk = (account) => act('silence', { name: account, minutes: 0 });

function throwOut(user, from) {
  const to = from.toLowerCase() === said.arrival.toLowerCase() ? 'The Void, where nobody sees or hears anybody' : `the channel ${said.arrival}`;
  confirm({ title: `Throw ${user.name} out?`, button: 'Throw out', after: watch, text: `They are put into ${to}. They can join ${from} again at once.`,
    yes: async () => (await post('channel-throw', { name: user.account }, tellAsked)) && true });
}

// The typed name is kept until it has been taken.
const done = () => { $('chan-other').value = ''; return true; };

function close(name, people) {
  confirm({ title: `Close ${name}?`, button: 'Close', after: watch,
    text: `Nobody can enter it until you open it again.${people ? ` The ${count(people, 'person', 'people')} in it now ${people === 1 ? 'is' : 'are'} moved to ${said.arrival}.` : ''}`,
    yes: async () => (await post('channel-close', { channel: name }, tellAsked)) && done() });
}

function arrive(name) {
  confirm({ title: `Arrive in ${name}?`, button: 'Choose it', after: watch,
    text: `People are put here when they enter the chat. When it is full (40 people), the next go to ${name}-2. Those who are in other channels now stay there.`,
    yes: async () => (await post('channel-arrival', { channel: name }, tellAsked)) && done() });
}

function user(u, channel) {
  return row(u.name, [u.helper && 'helper', u.silenced && `silenced for ${span(u.silenced)}`], [u.character || 'choosing a character'], [
    button('Move', `Move ${u.name}`, () => move(u)),
    button('Throw out', `Throw ${u.name} out of ${channel}`, () => throwOut(u, channel)),
    u.silenced ? button('Let talk', `Let ${u.account} talk`, () => talk(u.account)) : button('Silence', `Silence ${u.account}`, () => silence(u.account)),
  ]);
}

function channelRow(c) {
  const arrival = c.name.toLowerCase() === said.arrival.toLowerCase();
  const isVoid = c.name === 'The Void';
  const item = row(c.name, [arrival && 'people arrive here', c.closed && 'closed'], [
    c.users.length ? count(c.users.length, 'person', 'people') : 'Nobody is in it.'], owner() && !arrival && !isVoid ? [
    c.closed ? button('Open', `Open ${c.name}`, () => act('channel-open', { channel: c.name }))
      : button('Close', `Close ${c.name}`, () => close(c.name, c.users.length)),
    !c.closed && button('Arrive here', `People arrive in ${c.name}`, () => arrive(c.name)),
  ] : []);
  const inside = make('ul', '', 'list');
  inside.append(...c.users.map((u) => user(u, c.name)), ...c.banned.map((name) => row(name, ['banned from this channel'], [],
    [button('Let back in', `Let ${name} back into ${c.name}`, () => act('channel-unban', { channel: c.name, name }))])));
  if (inside.childElementCount) item.append(inside);
  return item;
}

function draw(now) {
  const here = Boolean(now.channels);
  show('chan-away', !here);
  show('chan-live', here);
  if (!here) return;
  said = now;
  fillList('chan-list', now.channels.map(channelRow));
  $('chan-names').replaceChildren(...now.channels.filter((c) => !c.closed).map((c) => { const o = make('option'); o.value = c.name; return o; }));
  show('silenced-none', !now.silenced.length);
  fillList('silenced', now.silenced.map((s) => row(s.account, [], [`for ${span(s.seconds)} more`],
    [button('Let talk', `Let ${s.account} talk`, () => talk(s.account))])));
  show('helpers-none', !now.helpers.length);
  fillList('helpers', now.helpers.map((name) => row(name, [], [],
    [owner() && button('Remove', `${name} is no longer a helper`, () => act('chat-helper', { name, on: false }))])));
  show('chan-owner', owner());
  show('helper-add', owner());
}

export default {
  id: 'channels', title: 'Channels', on: (state) => state.chat,
  html: `
    <p id="chan-away" class="warn" hidden>The Battle.net realm does not answer at the moment. This page keeps asking.</p>
    <div id="chan-live">
      <h2>Channels</h2>
      <p class="quiet">Who is in which chat channel now. Somebody you throw out goes to the channel people arrive in, and from that one to The Void, where nobody sees or hears anybody.</p>
      <ul id="chan-list" class="list"></ul>
      <form id="chan-owner">
        <p class="quiet">To close a channel, or to have people arrive in one, that is not listed here:</p>
        <div class="row">
          <input id="chan-other" maxlength="31" autocomplete="off" spellcheck="false" aria-label="Name of a channel" placeholder="Name of a channel">
          <button type="submit" value="close">Close it</button>
          <button type="submit" value="arrival">People arrive there</button>
        </div>
      </form>
      <h2>Silenced</h2>
      <p id="silenced-none" class="quiet">Nobody is silenced.</p>
      <ul id="silenced" class="list"></ul>
      <form id="silence-add" class="row">
        <input id="silence-name" maxlength="15" autocomplete="off" autocapitalize="off" spellcheck="false" aria-label="Account to silence" placeholder="Account">
        <button type="submit">Silence</button>
      </form>
      <h2>Chat helpers</h2>
      <p class="quiet">A helper can type /kick name, /ban name and /unban name in the game’s chat, for the channel they are in. /ban keeps somebody out of that channel only, not out of their account. A helper cannot do this to another helper, and the others see them marked as an operator.</p>
      <p id="helpers-none" class="quiet">Nobody is a chat helper.</p>
      <ul id="helpers" class="list"></ul>
      <form id="helper-add" class="row">
        <input id="helper-name" maxlength="15" autocomplete="off" autocapitalize="off" spellcheck="false" aria-label="Account to make a chat helper" placeholder="Account">
        <button type="submit">Make a helper</button>
      </form>
    </div>
    <datalist id="chan-names"></datalist>
    <dialog id="chan-ask" aria-labelledby="chan-title">
      <form id="chan-form">
        <h2 id="chan-title"></h2>
        <p id="chan-text"></p>
        <label class="plain stack"><span id="chan-label"></span><input id="chan-value" min="1" max="43200" autocomplete="off" spellcheck="false" required></label>
        <p id="chan-note" class="warn" role="alert"></p>
        <div class="row end"><button type="button" id="chan-no">Cancel</button><button type="submit" id="chan-yes"></button></div>
      </form>
    </dialog>`,
  start() {
    document.addEventListener('visibilitychange', () => { if (!document.hidden) watch(); });
    $('chan-no').addEventListener('click', () => $('chan-ask').close());
    $('chan-ask').addEventListener('close', () => { asked = null; });
    $('chan-form').addEventListener('submit', async (e) => {
      e.preventDefault();
      $('chan-yes').disabled = true;
      const done = asked && await asked.send($('chan-value').value);
      $('chan-yes').disabled = false;
      if (done) { $('chan-ask').close(); watch(); }
    });
    $('chan-owner').addEventListener('submit', (e) => {
      e.preventDefault();
      const name = $('chan-other').value.trim();
      if (!name) return;
      if (e.submitter?.value === 'arrival') arrive(name);
      else close(name, said?.channels.find((c) => c.name.toLowerCase() === name.toLowerCase())?.users.length ?? 0);
    });
    $('silence-add').addEventListener('submit', (e) => {
      e.preventDefault();
      const name = $('silence-name').value.trim();
      if (name) silence(name);
    });
    $('helper-add').addEventListener('submit', async (e) => {
      e.preventDefault();
      const name = $('helper-name').value.trim();
      if (name && await act('chat-helper', { name, on: true })) $('helper-name').value = '';
    });
  },
  open() { open = true; watch(); },
  close() { open = false; clearTimeout(timer); },
};
