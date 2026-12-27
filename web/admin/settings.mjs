// Where the game files come from and the files themselves, who gets in, where characters are saved,
// the invitations and the news.
import { $, ask, button, copy, fillList, line, note, page, row, run, show, when } from './ui.mjs';
import { filesWidget } from './files.mjs';

const widget = filesWidget('gamefiles', { all: true, after: () => { if (page.state) { hostable(); weigh(); } } });

const radio = (name, value) => document.querySelector(`#choices input[name="${name}"]${value === undefined ? ':checked' : `[value="${value}"]`}`);
const picked = (name) => radio(name)?.value;
const pick = (name, value) => { radio(name, value).checked = true; };
const accessNow = () => (page.state.access === 'open' && !page.state.decided.access ? '' : page.state.access);

// What the answers mean, and whether there is anything to save.
function weigh() {
  const { state } = page;
  const assets = picked('assets');
  const access = picked('access');
  show('caution', assets === 'hosted' && access === 'open');
  show('cut', assets === 'own' && state.assets === 'hosted');
  show('out', access === 'invited' && state.access === 'open');
  $('save').disabled = assets === state.assets && access === accessNow() && picked('saves') === state.saves;
}

// Hosting the files needs all of them.
function hostable() {
  const { state } = page;
  const missing = state.assets !== 'hosted' && state.missing.length > 0;
  radio('assets', 'hosted').disabled = missing;
  show('missing', missing);
  $('missing').querySelector('ul').replaceChildren(...state.missing.map(line));
  show('missing-add', state.upload);
  show('missing-put', !state.upload);
  show('waiting', state.ready === false);
}

function fill() {
  const { state } = page;
  pick('assets', state.assets);
  pick('saves', state.saves);
  pick('access', accessNow());
  hostable();
}

function draw() {
  const { state } = page;
  show('saves', Boolean(state.kept));
  show('here', accessNow() === '');
  show('gamefiles', Boolean(state.upload));
  show('news-part', state.players);
  $('about').textContent = `Players open ${state.url}. ${state.realm ? 'Battle.net play is on.' : 'Battle.net play is off.'}`;
  show('unused', state.access !== 'invited');
  fillList('list', state.invites.map(({ name, made, used }) => {
    const end = button('Remove', `Remove ${name}`, () => {
      if (end.textContent === 'Remove') {
        end.textContent = 'Remove for good?';
        end.setAttribute('aria-label', `Remove ${name} for good?`);
        return;
      }
      run(() => ask('uninvite', { name })).then((said) => { if (said) { page.state = said; if ($('whose').textContent === name) show('link', false); draw(); } });
    });
    return row(name, [], [`made ${when(made)}, last used ${when(used)}`], [end]);
  }));
  widget.draw();
  weigh();
}

let newsWas = '';
async function loadNews() {
  if ($('news-text').value !== newsWas) return;  // being written
  const { said } = await ask('online', {}).catch(() => ({ said: {} }));
  if (said.news === undefined || $('news-text').value !== newsWas) return;
  $('news-text').value = said.news;
  newsWas = $('news-text').value;
}

async function save(e) {
  e.preventDefault();
  const { state } = page;
  if (!state) return;
  const wanted = { assets: picked('assets'), access: picked('access') };
  const changes = {};
  if (wanted.assets !== state.assets) changes.D2_ASSETS = wanted.assets;
  if (wanted.access && wanted.access !== accessNow()) changes.D2_ACCESS = wanted.access;
  // Written down only where it is not what the server does by itself.
  const usual = wanted.assets === 'hosted' ? 'server' : 'browser';
  if (state.kept && picked('saves') !== (state.savesSaid ?? usual)) changes.D2_SAVES = picked('saves');
  if (!Object.keys(changes).length) return;
  $('save').disabled = true;
  const said = await run(() => ask('settings', changes));
  if (!page.state) return;
  if (said) {
    page.state = said;
    fill();
    draw();
    if (said.players) loadNews();
    $('saved').textContent = 'Saved. It is in effect now.';
  } else weigh();
}

export default {
  id: 'settings', title: 'Settings', on: () => true, role: 'owner',
  html: `
    <p id="waiting" class="warn" hidden>Game files are missing, so players only see that the server is being set up.</p>
    <form id="choices">
      <fieldset id="assets">
        <legend>Where do the game files come from?</legend>
        <label><input type="radio" name="assets" value="hosted">
          <span><b>This server hosts them</b>
          Players open the page and play. The game reads your .mpq files from this server, so whoever gets in can also download them.</span></label>
        <label><input type="radio" name="assets" value="own">
          <span><b>Players bring their own</b>
          Each player picks the files of their own copy on the title screen. The files stay on their computer; this server hands out only the 1.14d patch and the title screen's pictures.</span></label>
        <div id="missing" class="warn" hidden>
          <p>This server cannot host the files yet:</p>
          <ul></ul>
          <p id="missing-add">Add them under Game files below.</p>
          <p id="missing-put">Put them in the game folder and reload this page.</p>
        </div>
      </fieldset>

      <fieldset id="access">
        <legend>Who may play here?</legend>
        <label id="here"><input type="radio" name="access" value="">
          <span><b>Only this computer</b>
          Nobody else gets in until you choose one of the others.</span></label>
        <label><input type="radio" name="access" value="invited">
          <span><b>People I invite</b>
          Each person gets a link of their own, which you can end at any time. You need one too, to play.</span></label>
        <label><input type="radio" name="access" value="open">
          <span><b>Anyone who has the address</b>
          No invitation is asked for.</span></label>
      </fieldset>

      <fieldset id="saves">
        <legend>Where are single-player characters saved?</legend>
        <label><input type="radio" name="saves" value="server">
          <span><b>On this server</b>
          And in the player's own browser. They can play on in another one: invited players open their invitation there, others need the link under Characters in the game.</span></label>
        <label><input type="radio" name="saves" value="browser">
          <span><b>Only in the player's browser</b>
          Clearing it deletes them. What this server has already stays here.</span></label>
      </fieldset>

      <p id="caution" class="warn" hidden>Hosted files and no invitations: anyone who finds the address can download your game files. Let players bring their own, or invite people.</p>
      <p id="cut" class="warn" hidden>Players who are in a game now lose the files it reads, and have to reload the page.</p>
      <p id="out" class="warn" hidden>Players who are in without an invitation are disconnected.</p>
      <div class="row">
        <button type="submit" id="save">Save</button>
        <span id="saved" class="saved" role="status"></span>
      </div>
    </form>

    <div id="gamefiles">
      <h2>Game files</h2>
      <p>Choosing a file that is here already replaces it.</p>
      ${widget.html}
    </div>

    <div id="people">
      <h2>Invitations</h2>
      <p id="unused" hidden>This server asks nobody for an invitation at the moment.</p>
      <form id="invite" class="row">
        <input id="name" maxlength="32" autocomplete="off" spellcheck="false" aria-label="Name" placeholder="Name, for example anna">
        <button type="submit">Create link</button>
      </form>
      <div id="link" hidden>
        <p>The link for <b id="whose"></b>. It is shown only now: send it to them privately.</p>
        <div class="row"><input id="url" readonly aria-label="Invitation link"><button type="button" id="copy">Copy</button></div>
      </div>
      <ul id="list" class="list"></ul>
    </div>

    <div id="news-part">
      <h2>News</h2>
      <form id="news">
        <p id="news-help">Players read this on Battle.net, beside the chat. Left empty, it is the standard welcome.</p>
        <textarea id="news-text" rows="5" maxlength="500" aria-label="News" aria-describedby="news-help"></textarea>
        <div class="row"><button type="submit">Save news</button><span id="news-saved" class="saved" role="status"></span></div>
      </form>
    </div>
    <p id="about"></p>`,
  start() {
    widget.start();
    // Unless the host has said where characters are saved, it goes with where the files come from.
    $('assets').addEventListener('change', () => { if (!page.state.savesSaid && page.state.kept) pick('saves', picked('assets') === 'hosted' ? 'server' : 'browser'); });
    $('choices').addEventListener('change', weigh);
    $('choices').addEventListener('submit', save);
    $('invite').addEventListener('submit', async (e) => {
      e.preventDefault();
      const name = $('name').value.trim();
      const said = await run(() => ask('invite', { name }));
      if (!said) return;
      page.state = said;
      $('name').value = '';
      $('whose').textContent = name;
      $('url').value = `${said.url.replace(/\/*$/, '/')}invite#${said.code}`;
      $('copy').textContent = 'Copy';
      show('link', true);
      draw();
    });
    $('copy').addEventListener('click', () => copy('url', 'copy', note));
    $('news').addEventListener('submit', async (e) => {
      e.preventDefault();
      const said = await run(() => ask('news', { text: $('news-text').value }));
      if (!said) return;
      newsWas = $('news-text').value;
      $('news-saved').textContent = 'Saved. Players see it the next time they log on.';
    });
  },
  // A server that waits for its files opens here.
  first: (state) => state.ready === false,
  open() { fill(); draw(); if (page.state.players) loadNews(); },
};
