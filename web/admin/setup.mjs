// The first time: one question after the other until the server can be played on. What has been
// answered is the server's to know, so that a reload, or another browser, goes on where it was.
import { $, ask, copy, note, page, run, show } from './ui.mjs';
import { filesWidget, uploading } from './files.mjs';

const STEPS = ['password', 'assets', 'files', 'access', 'done'];
const LEADS = {
  password: 'First, a password for this page. It takes the place of the link you came with.',
  assets: 'Where should the game files come from? You can change this later.',
  files: 'Now the game files: the .mpq files of your own Diablo II: Lord of Destruction, patched to 1.14d.',
  access: 'Last question: who may play here? You can change this later.',
  done: 'Your server is ready.',
};
const FOCUS = { password: 'setup-password', assets: null, files: 'setup-choose', access: null, done: 'finish' };

let step = null;
const widget = filesWidget('setup', { after: () => ready() });

const picked = (name) => document.querySelector(`#setup input[name="${name}"]:checked`)?.value;
const pick = (name, value) => { document.querySelector(`#setup input[name="${name}"][value="${value}"]`).checked = true; };
const missing = (state) => (state.files ?? []).filter((f) => f.need && f.size === null);

// The first question that has no answer yet.
function next(state) {
  // With admins already there, whoever came by the link sets or resets a password on their tab.
  if (state.me.password === false && !state.people?.length) return 'password';
  if (!state.decided.assets) return 'assets';
  if (state.upload && (missing(state).length || !state.ready)) return 'files';
  if (!state.decided.access && !state.setup.answered.includes('access')) return 'access';
  return 'done';
}

// The files' step can be left once they are all here.
function ready() {
  const { state } = page;
  if (!state || step !== 'files') return;
  const left = missing(state);
  const waiting = $('files-next').disabled;
  $('files-next').disabled = left.length > 0 || !state.ready || uploading();
  $('files-left').textContent = !left.length ? (uploading() ? 'The rest is on its way.' : 'All the files are here.') : `Still needed: ${left.map((f) => f.name).join(', ')}`;
  show('files-back', !state.ready && !uploading());
  // The last file is in: Enter goes on.
  if (waiting && !$('files-next').disabled) $('files-next').focus();
}

function render(to) {
  const { state } = page;
  step = to;
  for (const name of STEPS) show(`step-${name}`, name === step);
  page.setup({ title: step === 'done' ? 'Done' : 'Set up your server', lead: LEADS[step] });
  note('');
  if (step === 'assets') {
    const lacking = !state.upload && state.missing.length > 0;
    document.querySelector('#setup input[value="hosted"]').disabled = lacking;
    show('setup-lacking', lacking);
    pick('assets', lacking ? 'own' : state.assets);
  }
  if (step === 'files') widget.draw();
  if (step === 'access') {
    // Staying closed to everybody else is only an answer while nothing has opened the server.
    const local = state.access === 'open' && !state.decided.access;
    show('setup-here', local);
    pick('setup-access', local ? '' : state.access);
    $('setup-caution').hidden = !(state.assets === 'hosted' && picked('setup-access') === 'open');
  }
  if (step === 'done') {
    $('play-url').value = state.url;
    $('copy-play').textContent = 'Copy';
    show('first-invite', state.access === 'invited');
    show('local-only', state.access === 'open' && !state.decided.access);
  }
  const radio = step === 'assets' || step === 'access' ? document.querySelector(`#step-${step} input:checked`) : null;
  (radio ?? $(step === 'done' && state.access === 'invited' ? 'first-name' : FOCUS[step]))?.focus();
}

const advance = () => render(next(page.state));

// One answer to the server, and on to the next question.
async function answer(work) {
  const said = await run(work);
  if (!said || !page.state) return;
  const state = await run(() => ask('state'));
  if (!state) return;
  page.state = state;
  advance();
}

const submit = (id, act) => $(id).addEventListener('submit', (e) => { e.preventDefault(); if (page.state) act(); });

export default {
  id: 'setup', title: 'Setup', role: 'owner',
  on: (state) => Boolean(state.setup && !state.setup.done),
  first: (state) => Boolean(state.setup && !state.setup.done),
  html: `
    <form id="step-password" method="post" hidden>
      <label class="plain stack"><span>Your name</span><input id="setup-name" name="username" value="admin" maxlength="32" autocomplete="username" autocapitalize="none" spellcheck="false" required></label>
      <label class="plain stack"><span>Password, at least 12 characters</span><input id="setup-password" type="password" minlength="12" maxlength="256" autocomplete="new-password" required></label>
      <label class="plain stack"><span>The password once more</span><input id="setup-password-again" type="password" minlength="12" maxlength="256" autocomplete="new-password" required></label>
      <div class="row"><button type="submit">Next</button></div>
    </form>

    <form id="step-assets" hidden>
      <fieldset>
        <legend>Game files</legend>
        <label><input type="radio" name="assets" value="hosted">
          <span><b>This server hosts them</b>
          Players open the page and play. Whoever gets in can also download the files.</span></label>
        <label><input type="radio" name="assets" value="own">
          <span><b>Players bring their own</b>
          Each player picks the files of their own copy. This server needs three of the files itself, and hands out only the 1.14d patch.</span></label>
      </fieldset>
      <p id="setup-lacking" class="warn" hidden>The game folder of this server does not hold all the files, so it cannot host them.</p>
      <div class="row"><button type="submit">Next</button></div>
    </form>

    <form id="step-files" hidden>
      ${widget.html}
      <p id="files-left" class="quiet" role="status"></p>
      <div class="row"><button type="button" id="files-back">Back</button><button type="submit" id="files-next">Next</button></div>
    </form>

    <form id="step-access" hidden>
      <fieldset>
        <legend>Who may play here?</legend>
        <label id="setup-here"><input type="radio" name="setup-access" value="">
          <span><b>Only this computer, for now</b>
          Nobody else gets in until you choose one of the others.</span></label>
        <label><input type="radio" name="setup-access" value="invited">
          <span><b>People I invite</b>
          Each person gets a link of their own, which you can end at any time.</span></label>
        <label><input type="radio" name="setup-access" value="open">
          <span><b>Anyone who has the address</b>
          No invitation is asked for.</span></label>
      </fieldset>
      <p id="setup-caution" class="warn" hidden>Hosted files and no invitations: anyone who finds the address can download your game files.</p>
      <div class="row"><button type="submit">Next</button></div>
    </form>

    <div id="step-done" hidden>
      <p>Players open this address:</p>
      <div class="row"><input id="play-url" readonly aria-label="Address of the game"><button type="button" id="copy-play">Copy</button></div>
      <p id="local-only" class="quiet">For now it opens on this computer only.</p>
      <div id="first-invite">
        <p>Only people you invite get in, you too. Make the first invitation:</p>
        <form id="invite-first" class="row">
          <input id="first-name" maxlength="32" autocomplete="off" spellcheck="false" aria-label="Name" placeholder="Name, for example anna">
          <button type="submit">Create link</button>
        </form>
        <div id="first-link" hidden>
          <p>The link for <b id="first-whose"></b>. It is shown only now: send it to them privately.</p>
          <div class="row"><input id="first-url" readonly aria-label="Invitation link"><button type="button" id="copy-first">Copy</button></div>
        </div>
      </div>
      <form id="finish-form"><div class="row"><button type="submit" id="finish">Go to the admin page</button></div></form>
    </div>`,
  start() {
    widget.start();
    submit('step-password', () => {
      const [password, repeated, name] = [$('setup-password').value, $('setup-password-again').value, $('setup-name').value.trim()];
      if (password !== repeated) { note('The two passwords are not the same.'); $('setup-password-again').focus(); return; }
      answer(() => ask('password', { password, name }));
    });
    submit('step-assets', () => answer(() => ask('settings', { D2_ASSETS: picked('assets') })));
    submit('step-files', () => { if (!$('files-next').disabled) advance(); });
    $('files-back').addEventListener('click', () => render('assets'));
    $('step-access').addEventListener('change', () => { $('setup-caution').hidden = !(page.state.assets === 'hosted' && picked('setup-access') === 'open'); });
    submit('step-access', () => {
      const access = picked('setup-access');
      answer(() => (access ? ask('settings', { D2_ACCESS: access }) : ask('setup-step', { step: 'access' })));
    });
    $('invite-first').addEventListener('submit', async (e) => {
      e.preventDefault();
      const name = $('first-name').value.trim();
      if (!name) { $('finish').focus(); return; }
      const said = await run(() => ask('invite', { name }));
      if (!said) return;
      page.state = said;
      $('first-name').value = '';
      $('first-whose').textContent = name;
      $('first-url').value = `${said.url.replace(/\/*$/, '/')}invite#${said.code}`;
      $('copy-first').textContent = 'Copy';
      show('first-link', true);
      $('finish').focus();
    });
    $('copy-play').addEventListener('click', () => copy('play-url', 'copy-play', note));
    $('copy-first').addEventListener('click', () => copy('first-url', 'copy-first', note));
    submit('finish-form', async () => { if (await run(() => ask('setup-done', {}))) location.reload(); });
  },
  open() { advance(); },
};
