// What this server keeps: its backups, putting one back, and today's data as files to download.
import { $, ask, button, bytes, confirm, count, fillList, make, page, row, run, show, tellAsked, when } from './ui.mjs';

const PIECE = 8 * 1024 * 1024;
const WHY = { daily: 'daily', manual: 'by hand', 'before-restore': 'before a restore', 'season-end': 'before a season ended', uploaded: 'sent in' };
let chosen = null;  // the backup that is about to be restored

const picked = () => document.querySelector('input[name="backup-what"]:checked').value;
const take = (said) => {
  if (!said) return false;
  page.state = said;
  draw();
  return true;
};
const tellPage = (text) => { $('backup-done').textContent = text; };

let began = 0;  // when the present season did, in seconds
function choose(backup) {
  chosen = backup;
  show('backup-restore', Boolean(backup));
  if (!backup) return;
  began = 0;
  if (page.state.players) ask('season', {}).then(({ said }) => { began = said.started ?? 0; }, () => {});
  $('backup-which').textContent = `Restore from ${when(backup.time)} (${WHY[backup.why] ?? backup.why})`;
  document.querySelector('input[name="backup-what"][value="all"]').checked = true;
  $('backup-account').value = '';
  weigh();
  $('backup-restore').scrollIntoView({ block: 'nearest' });
}

function weigh() {
  show('backup-account-row', picked() === 'account');
  $('backup-go').disabled = picked() === 'account' && !$('backup-account').value.trim();
}

// A backup sent in is listed by when it came, not by when it was made.
function ended() {
  if (!began) return '';
  if (chosen.why === 'uploaded') return 'If a season has ended since it was made, its ladder characters of then come back as ordinary ones.';
  return chosen.time < (began + 1) * 1000 ? 'A season has ended since: characters that were on its ladder come back as ordinary ones.' : '';
}

const EFFECT = {
  all: () => ['Everything goes back to how it was then: accounts, characters, invitations and settings. What was made since is gone.',
    page.state.players ? 'Everybody on Battle.net is disconnected first; characters in a game are saved.' : ''],
  account: (name) => [`The account ${name} and its characters go back to how they were then. Only this player is disconnected.`, ended()],
  characters: () => ['All single-player characters kept on this server go back to how they were then. A character made since stays in its player’s browser and comes back at their next visit.'],
};

async function ask_() {
  const what = picked();
  const account = $('backup-account').value.trim();
  const { name, time } = chosen;
  let invited = '';
  if (what === 'all') {
    const said = await run(() => ask('backup-look', { name }));
    if (!said || chosen?.name !== name) return;
    invited = [
      said.invites.length && `These invitations do not work now and will again: ${said.invites.join(', ')}. If you do not know one of them, do not restore this file.`,
      said.replaced.length && `These people have another link now: ${said.replaced.join(', ')}. Theirs stops working and the one in this file works instead, for whoever has it. If you did not make this file yourself, do not restore it.`,
    ].filter(Boolean).join(' ');
  }
  confirm({
    title: `Restore from ${when(time)}?`,
    text: [...EFFECT[what](account), invited, 'What is there now is backed up first.'].filter(Boolean).join(' '),
    button: 'Restore',
    yes: async () => {
      tellAsked('Restoring. This can take a few minutes: leave the page open.');
      const said = await run(() => ask('backup-restore', { name, what, account }), tellAsked);
      if (!take(said)) return false;
      choose(null);
      tellPage(['Restored.', ...said.notes].join(' '));
      return true;
    },
  });
}

async function send(file) {
  tellPage('');
  const said = await run(async () => {
    for (let at = 0; ;) {
      tellPage(`Sending the file: ${Math.floor(at / file.size * 100)}%`);
      const answer = await fetch(`admin/backup-upload?at=${at}&size=${file.size}`, { method: 'PUT', body: file.slice(at, at + PIECE), cache: 'no-store' });
      const got = await answer.json().catch(() => ({}));
      if (answer.status !== 200 || got.name) return { status: answer.status, said: got };
      at = got.at;
    }
  });
  tellPage('');
  $('backup-file').value = '';
  if (!said) return;
  if (!take(await run(() => ask('state')))) return;
  tellPage('The file is here and in order. It is in the list: say below what to restore from it.');
  choose(page.state.backups.list.find((b) => b.name === said.name));
}

function draw() {
  const { state } = page;
  const { list, stale, failed } = state.backups;
  show('backup-stale', stale);
  $('backup-stale').textContent = [list.some((b) => b.why !== 'uploaded') ? 'The last good backup is more than two days old.' : 'There is no backup yet.', failed].filter(Boolean).join(' ');
  $('backup-count').textContent = list.length ? `${count(list.length, 'backup', 'backups')}, ${bytes(list.reduce((sum, b) => sum + b.size, 0))} together.`
    : 'No backup yet. The first is made a minute after the server starts.';
  fillList('backup-list', list.map((backup) => {
    const at = when(backup.time);
    const down = make('a', 'Download', 'button');
    down.href = `admin/backup-download/${backup.name}`;
    down.download = '';
    down.setAttribute('aria-label', `Download the backup of ${at}`);
    down.dataset.key = `Download ${backup.name}`;
    return row(at, [WHY[backup.why] ?? backup.why], [bytes(backup.size)], [down,
      button('Restore', `Restore the backup of ${at}`, () => { tellPage(''); choose(backup); }),
      button('Delete', `Delete the backup of ${at}`, () => confirm({
        title: 'Delete this backup?', text: `The backup of ${at} is gone for good.`, button: 'Delete',
        yes: async () => take(await run(() => ask('backup-delete', { name: backup.name }), tellAsked)),
      }))]);
  }));
  if (chosen && !list.some((b) => b.name === chosen.name)) choose(null);
  show('backup-account-choice', state.players);
  show('backup-characters-choice', Boolean(state.kept));
  show('backup-realm', state.players);
  show('backup-kept', Boolean(state.kept?.characters));
  if (state.kept) $('backup-kept-count').textContent = `This server has ${count(state.kept.characters, 'character', 'characters')} of ${count(state.kept.players, 'player', 'players')}.`;
}

export default {
  id: 'backups', title: 'Backups', on: (state) => Boolean(state.backups), role: 'owner',
  html: `
    <p id="backup-stale" class="warn" hidden></p>
    <p>The server makes a backup every day: Battle.net accounts and characters, single-player characters, invitations and settings. Seven daily and four weekly ones are kept, others for 30 days.</p>
    <p>They lie on the same disk as the server, so download one now and then. They hold players’ e-mail addresses and what their passwords are checked against: keep them private.</p>
    <p>Admins, their passwords and the record are not in a backup, and restoring one never changes them.</p>
    <div class="row"><button type="button" id="backup-now">Back up now</button></div>
    <p id="backup-done" role="status"></p>
    <div id="backup-restore" hidden>
      <h2 id="backup-which"></h2>
      <label><input type="radio" name="backup-what" value="all"> <span><b>Everything</b>As the whole server was then.</span></label>
      <label id="backup-account-choice"><input type="radio" name="backup-what" value="account"> <span><b>One Battle.net account</b>With its characters. Nothing else changes.</span></label>
      <label id="backup-characters-choice"><input type="radio" name="backup-what" value="characters"> <span><b>Single-player characters</b>Nothing else changes.</span></label>
      <div class="row" id="backup-account-row"><input id="backup-account" aria-label="Name of the account" placeholder="Name of the account" autocomplete="off" autocapitalize="off" spellcheck="false" maxlength="15"></div>
      <div class="row end"><button type="button" id="backup-cancel">Cancel</button><button type="button" id="backup-go">Restore</button></div>
    </div>
    <p id="backup-count" class="quiet"></p>
    <ul id="backup-list" class="list"></ul>
    <h2>Restore from a file</h2>
    <p>A backup you downloaded from this or another server. Nothing changes until you say what to restore.</p>
    <div class="row"><input id="backup-file" type="file" accept=".tar" aria-label="Backup file"></div>
    <div id="backup-realm">
      <h2>Battle.net as it is now</h2>
      <p>Every account and character in one file.</p>
      <p><a class="button" href="admin/backup" download>Download backup</a></p>
    </div>
    <div id="backup-kept">
      <h2>Single-player characters as they are now</h2>
      <p id="backup-kept-count"></p>
      <p><a class="button" href="admin/characters" download>Download characters</a></p>
    </div>`,
  start() {
    $('backup-now').addEventListener('click', async () => {
      $('backup-now').disabled = true;
      tellPage('Making a backup.');
      const said = await run(() => ask('backup-now', {}));
      $('backup-now').disabled = false;
      tellPage(take(said) ? 'Backed up.' : '');
    });
    for (const input of document.querySelectorAll('input[name="backup-what"]')) input.addEventListener('change', weigh);
    $('backup-account').addEventListener('input', weigh);
    $('backup-cancel').addEventListener('click', () => choose(null));
    $('backup-go').addEventListener('click', ask_);
    $('backup-file').addEventListener('change', () => { if ($('backup-file').files[0]) send($('backup-file').files[0]); });
  },
  async open() {
    choose(null);
    tellPage('');
    draw();
    take(await run(() => ask('state')));
  },
};
