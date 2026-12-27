// The server itself: its state, restart, update, log, address, and closing for maintenance. What
// touches the machine is done by the keeper (selfhost/keeper); without one the page says the commands.
import { $, ask, bytes, confirm, fillList, make, note, page, row, run, show, span, tellAsked, when } from './ui.mjs';

const FIELDS = ['D2_PORT', 'D2_BIND', 'D2_URL', 'D2_REALM', 'D2_MAX_PER_IP', 'D2_HTTPS'];
const JOBS = { restart: 'Restart', update: 'Update', set: 'New settings' };
let info = null;  // what server-info last said
let running = false;  // a job
let timer = 0;
let shown = false;
let goes = '';  // where the page is after the job

const busy = () => {
  for (const id of ['srv-restart', 'srv-check', 'srv-update', 'srv-save']) $(id).disabled = running;
  if (!running) weigh();
};

async function load() {
  show('srv-looking', !info);  // measuring the memory takes Docker two seconds
  const said = await run(() => ask('server-info', {}));
  show('srv-looking', false);
  if (!said || !page.state || !shown) return;
  info = said;
  draw();
  if (info.keeper) poll();
}

function draw() {
  const { keeper, own, away } = info;
  const rows = [];
  const add = (name, ...details) => rows.push(row(name, [], details, []));
  const since = (t) => (t ? `running since ${when(t)} (${span(Math.max(0, (Date.now() - Date.parse(t)) / 1000))})` : '');
  const space = (d) => (d ? `${bytes(d.free)} free of ${bytes(d.total)}` : 'not known');
  if (keeper) {
    const part = (s) => (!s ? 'not installed' : !s.running ? 'stopped' : [s.health === 'unhealthy' ? 'not answering' : s.health === 'starting' ? 'starting' : since(s.since), s.restarts && `restarted by itself ${s.restarts} times`].filter(Boolean).join(', '));
    add('Version', keeper.version ?? 'built from the source');
    add('Web server', part(keeper.web), keeper.memory.web && `uses ${keeper.memory.web} of memory`);
    add('Battle.net realm', keeper.settings.D2_REALM === 'off' ? 'switched off' : part(keeper.realm), keeper.memory.realm && `uses ${keeper.memory.realm} of memory`);
    if (keeper.memory.host) add('Memory of the machine', space(keeper.memory.host));
    add('Disk space', space(keeper.disk));
    add('Size', `accounts and characters of the realm: ${keeper.accounts === null ? 'not known' : bytes(keeper.accounts)}`,
      `saved single-player characters: ${keeper.saves === null ? 'none' : bytes(keeper.saves)}`);
  } else {
    add('Web server', since(own.since));
    add('Battle.net realm', own.realm === null ? 'not part of this server' : own.realm ? 'answering' : 'not answering');
    add('Disk space', space(own.disk));
  }
  fillList('srv-state', rows);
  show('srv-away', Boolean(away));
  show('srv-kept', Boolean(keeper));
  show('srv-none', !keeper && !away && !page.state.server.keeper);
  closing();
  if (keeper) fill(keeper.settings);
}

function fill(settings) {
  for (const name of ['D2_PORT', 'D2_BIND', 'D2_URL', 'D2_MAX_PER_IP']) $(name).value = settings[name];
  $('D2_REALM').checked = settings.D2_REALM !== 'off';
  $('D2_REALM').disabled = !['on', 'off'].includes(settings.D2_REALM);
  $('D2_HTTPS').checked = settings.D2_HTTPS === 'on';
  weigh();
}

// What of the form differs from what the server does now.
function changes() {
  const now = info?.keeper?.settings;
  if (!now) return {};
  const wanted = Object.fromEntries(FIELDS.map((name) => [name, $(name).type === 'checkbox' ? ($(name).checked ? 'on' : 'off') : $(name).value.trim()]));
  if ($('D2_REALM').disabled) delete wanted.D2_REALM;
  return Object.fromEntries(Object.entries(wanted).filter(([name, value]) => value !== now[name]));
}

function after(changed) {
  const now = { ...info.keeper.settings, ...changed };
  if (now.D2_URL) return `${now.D2_URL.replace(/\/*$/, '/')}admin`;
  const here = now.D2_BIND === '127.0.0.1' ? 'localhost' : now.D2_BIND === '0.0.0.0' ? location.hostname : now.D2_BIND;
  return `http://${here}:${now.D2_PORT}/admin`;
}

// Says what saving will do to the players and to this page.
function weigh() {
  const changed = changes();
  const names = Object.keys(changed);
  const said = [];
  if (names.length) said.push('Everybody who is playing is disconnected, and this page is away for a moment.');
  if (changed.D2_REALM === 'off') said.push('Battle.net is switched off. Accounts and characters are kept.');
  if (changed.D2_BIND === '127.0.0.1' && !['localhost', '127.0.0.1', '[::1]'].includes(location.hostname)) {
    said.push('Only this computer can reach the server then: you lose this page from where you are.');
  }
  if (changed.D2_BIND === '0.0.0.0') said.push('Others can reach the server then. Unless you chose otherwise under Settings, only invited people get in.');
  if (changed.D2_HTTPS === 'on') said.push('HTTPS needs a web address that points at this machine, and its ports 80 and 443 free.');
  if (names.some((n) => ['D2_PORT', 'D2_BIND', 'D2_URL', 'D2_HTTPS'].includes(n))) {
    const to = after(changed);
    if (to !== `${location.origin}${location.pathname}`) said.push(`Afterwards this page is at ${to}. If it asks, run "d2-host admin" on the server for a new link.`);
  }
  $('srv-warn').textContent = said.join(' ');
  show('srv-warn', said.length > 0);
  $('srv-save').disabled = running || !names.length;
}

// Follows the job, also while the server is being replaced and does not answer.
async function poll() {
  clearTimeout(timer);
  if (!page.state || !shown) return;
  let answer = null;
  try { answer = await ask('server-job', {}); } catch { /* the server is away */ }
  if (!page.state || !shown) return;
  if (answer?.status === 401) { page.locked(); return; }
  const job = answer?.status === 200 ? answer.said.job : undefined;
  if (job === undefined) {
    if (running) {
      $('srv-job-line').textContent = 'The server is not answering. That is expected while it restarts: still asking.';
      show('srv-goes', Boolean(goes) && goes !== `${location.origin}${location.pathname}`);
      $('srv-goes-link').href = goes;
      $('srv-goes-link').textContent = goes;
      timer = setTimeout(poll, 2000);
    }
    return;
  }
  const was = running;
  running = job?.state === 'running';
  show('srv-job', Boolean(job));
  show('srv-goes', false);
  if (job) {
    const what = JOBS[job.kind] ?? job.kind;
    $('srv-job-line').textContent = running ? `${what}: ${job.step ?? 'working'}` : `${what}, ${when(job.ended ?? job.started)}: ${job.message}`;
    $('srv-job').classList.toggle('warn', job.state === 'failed');
    $('srv-job-log').textContent = answer.said.log.join('\n');
  }
  busy();
  if (running) timer = setTimeout(poll, 2000);
  else if (was) {
    show('srv-reload', job.state === 'done' && job.kind === 'update');
    goes = '';
    load();
  }
}

async function start(path, what, then = () => {}) {
  const said = await run(() => ask(path, what), tellAsked);
  if (!said) return false;
  running = true;
  then();
  show('srv-job', true);
  $('srv-job').classList.remove('warn');
  $('srv-job-line').textContent = 'Starting';
  $('srv-job-log').textContent = '';
  show('srv-reload', false);
  busy();
  timer = setTimeout(poll, 500);
  return true;
}

async function check() {
  $('srv-check').disabled = true;
  $('srv-latest').textContent = 'Asking';
  show('srv-new', false);
  const said = await run(() => ask('server-check', {}));
  $('srv-check').disabled = running;
  if (!said) { $('srv-latest').textContent = ''; return; }
  $('srv-latest').textContent = said.newer ? `Version ${said.latest} is there. You have ${said.version ?? 'none'}.` : `You have the newest version, ${said.version}.`;
  if (!said.newer) return;
  show('srv-new', true);
  $('srv-notes').textContent = said.notes || 'This release has no notes.';
}

async function logs(service) {
  const said = await run(() => ask('server-logs', { service }));
  if (!said) return;
  show('srv-log', true);
  $('srv-log').textContent = said.lines.join('\n') || 'The log is empty.';
  $('srv-log').scrollTop = $('srv-log').scrollHeight;
}

function closing() {
  const message = page.state.server.closed;
  $('srv-close').textContent = message === null ? 'Close for maintenance' : 'Open again';
  $('srv-change').hidden = message === null;
  show('srv-closed', message !== null);
  if (message !== null && document.activeElement !== $('srv-message')) $('srv-message').value = message;
}

async function maintain(closed, tell) {
  const said = await run(() => ask('server-maintenance', { closed, message: $('srv-message').value }), tell);
  if (!said) return false;
  page.state = said;
  if (info) info.closed = said.server.closed;
  closing();
  return true;
}

export default {
  id: 'server', title: 'Server', on: () => true, role: 'owner',
  html: `
    <div id="srv-job" hidden>
      <p id="srv-job-line" role="status"></p>
      <p id="srv-goes" hidden>If this page does not come back, it is at <a id="srv-goes-link"></a></p>
      <details><summary>What it said</summary><pre id="srv-job-log" class="srv-pre"></pre></details>
      <p><button type="button" id="srv-reload" hidden>Reload the page</button></p>
    </div>
    <p id="srv-away" class="warn" hidden>The keeper does not answer. It may be starting: look at this tab again in a moment.</p>
    <h2>State</h2>
    <p id="srv-looking" role="status" hidden>Looking. This takes a few seconds.</p>
    <ul id="srv-state" class="list"></ul>

    <div id="srv-none" hidden>
      <h2>Restart, update and settings</h2>
      <p>This server has no keeper, so this is done on the machine it runs on, with <code>d2-host</code> from the folder the installer named:</p>
      <ul>
        <li>Restart: <code>d2-host stop</code> and then <code>d2-host start</code></li>
        <li>Update: <code>d2-host update</code></li>
        <li>Another port: <code>D2_PORT=9000 d2-host start</code></li>
        <li>Another listen address: <code>D2_BIND=0.0.0.0 d2-host start</code></li>
        <li>Another web address: <code>D2_URL=https://play.example.com/ d2-host start</code></li>
        <li>Battle.net off: <code>D2_REALM=off d2-host start</code></li>
        <li>Connections per player: <code>D2_MAX_PER_IP=4 d2-host start</code></li>
        <li>The logs: <code>d2-host logs</code></li>
      </ul>
      <p>To do all that from this page, run <code>D2_KEEPER=on d2-host start</code> on the server.</p>
      <p class="warn">This starts a third container, the keeper, which controls Docker on that machine. Whoever controls Docker can do anything on the machine. The web server still cannot: it may only ask the keeper for the jobs of this page. But whoever gets into this admin page can use them.</p>
    </div>

    <div id="srv-kept" hidden>
      <div class="row"><button type="button" id="srv-restart">Restart</button></div>

      <h2>Update</h2>
      <div class="row"><button type="button" id="srv-check">Check for an update</button></div>
      <p id="srv-latest" role="status"></p>
      <div id="srv-new" hidden>
        <pre id="srv-notes" class="srv-pre"></pre>
        <div class="row"><button type="button" id="srv-update">Update now</button></div>
      </div>

      <h2>Address</h2>
      <form id="srv-form">
        <label class="plain stack"><span>Port</span><input id="D2_PORT" inputmode="numeric" maxlength="5" autocomplete="off"></label>
        <label class="plain stack"><span>Listen address: 127.0.0.1 for this computer only, 0.0.0.0 for everybody who can reach it</span><input id="D2_BIND" maxlength="15" autocomplete="off" spellcheck="false"></label>
        <label class="plain stack"><span>Web address players open, for invitation links. Empty: worked out from the port</span><input id="D2_URL" maxlength="200" autocomplete="off" spellcheck="false" placeholder="https://play.example.com/"></label>
        <label class="plain"><input type="checkbox" id="D2_HTTPS"> <span>Get an HTTPS certificate for the web address by itself</span></label>
        <label class="plain"><input type="checkbox" id="D2_REALM"> <span>Battle.net realm</span></label>
        <label class="plain stack"><span>Game connections from one player's address</span><input id="D2_MAX_PER_IP" inputmode="numeric" maxlength="4" autocomplete="off"></label>
        <p id="srv-warn" class="warn" hidden></p>
        <div class="row"><button type="submit" id="srv-save">Save and restart</button></div>
      </form>

      <h2>Logs</h2>
      <div class="row"><button type="button" id="srv-log-web">Web server</button><button type="button" id="srv-log-realm">Battle.net realm</button></div>
      <pre id="srv-log" class="srv-pre" tabindex="0" aria-label="Log" hidden></pre>
    </div>

    <h2>Maintenance</h2>
    <p id="srv-closed" class="warn" hidden>The server is closed. Players see your message and nobody gets into a game.</p>
    <label class="plain stack"><span>Message players see while it is closed</span><textarea id="srv-message" rows="3" maxlength="500"></textarea></label>
    <div class="row"><button type="button" id="srv-close">Close for maintenance</button><button type="button" id="srv-change" hidden>Save message</button></div>`,
  start() {
    $('srv-reload').addEventListener('click', () => location.reload());
    $('srv-restart').addEventListener('click', () => confirm({ title: 'Restart the server?',
      text: 'Everybody who is playing is disconnected. Characters are saved. This page is away for a moment.', button: 'Restart',
      yes: () => start('server-restart', {}) }));
    $('srv-check').addEventListener('click', check);
    $('srv-update').addEventListener('click', () => confirm({ title: 'Update the server?',
      text: 'Everybody who is playing is disconnected. If the new version does not start, the old one is put back.', button: 'Update',
      yes: () => start('server-update', {}) }));
    $('srv-form').addEventListener('input', weigh);
    $('srv-form').addEventListener('change', weigh);
    $('srv-form').addEventListener('submit', (e) => {
      e.preventDefault();
      const changed = changes();
      if (!Object.keys(changed).length) return;
      weigh();
      confirm({ title: 'Restart with these settings?', text: `${$('srv-warn').textContent} If they do not start, the old ones come back.`, button: 'Restart',
        yes: () => { const to = after(changed); return start('server-set', changed, () => { goes = to; }); } });
    });
    $('srv-log-web').addEventListener('click', () => logs('web'));
    $('srv-log-realm').addEventListener('click', () => logs('realm'));
    $('srv-close').addEventListener('click', () => {
      if (page.state.server.closed !== null) { maintain(false, note); return; }
      confirm({ title: 'Close for maintenance?', text: 'Everybody who is playing is disconnected at once. Players see your message until you open the server again. This page stays.',
        button: 'Close', yes: () => maintain(true, tellAsked) });
    });
    $('srv-change').addEventListener('click', () => maintain(true, note));
  },
  open() {
    shown = true;
    closing();
    load();
  },
  close() {
    shown = false;
    clearTimeout(timer);
  },
};
