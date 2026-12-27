// One job, in a container of its own, so that replacing the keeper does not end it:
//
//   node job.mjs restart | update | set <name> <value>...
//   node job.mjs fetch <address>      prints what is there (check-update, for this machine's own)
//
// Its progress is <home>/job.json and what the programs said <home>/job.log.
import { appendFileSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { containers, installed, readJob, replace, run, settings, writeJob } from './common.mjs';
import { conflict, parse, redact } from './rules.mjs';

const LOG = 256 * 1024;  // bytes of job.log at most
const HEALTH_MS = 120000;

// What d2-host is run with: nothing of the keeper's own environment but who and where. The rest
// it reads from the settings it remembered.
export function cleanEnv(env, more = {}) {
  const kept = {};
  for (const name of ['PATH', 'D2_HOME', 'D2_NAME', 'D2_UID', 'D2_GID', 'D2_DOCKER_GID', 'D2_DOCKER_SOCK', 'D2_KEEPER_USER']) {
    if (env[name]) kept[name] = env[name];
  }
  return { ...kept, HOME: '/tmp', DOCKER_CONFIG: '/tmp/docker', ...more };
}

export async function job(kind, changes, { env = process.env, exec = run, sleep = (ms) => new Promise((ok) => { setTimeout(ok, ms); }) } = {}) {
  const home = env.D2_HOME;
  const name = env.D2_NAME || 'd2-selfhost';
  const log = join(home, 'job.log');
  const state = { ...readJob(home), kind, state: 'running' };
  let size = 0;
  writeFileSync(log, '', { mode: 0o600 });
  const save = () => writeJob(home, state);
  const say = (text) => {
    const line = `${redact(text).slice(0, 500)}\n`;
    if (size < LOG) { size += line.length; appendFileSync(log, line); }
  };
  const step = (text) => { state.step = text; say(`-- ${text}`); save(); };
  // The last thing d2-host said is where the job is.
  let said = [];
  const heard = (text) => {
    say(text);
    if (!text.startsWith('d2-host:')) return;
    said = [...said, redact(text.slice(8).trim()).slice(0, 300)].slice(-4);
    state.step = said.at(-1);
    save();
  };
  const host = async (args, more) => {
    said = [];
    let why = '';
    const { code } = await exec('bash', [join(home, 'd2-host'), ...args], { env: cleanEnv(env, more),
      line: (text) => { heard(text); if (/^(d2-host:|error|Error)/.test(text)) why = redact(text.replace(/^d2-host: /, '')).slice(0, 300); } });
    return { ok: code === 0, why };
  };

  async function restart() {
    for (const [service, what] of [['realm', 'the Battle.net realm'], ['web', 'the web server']]) {
      const ids = await containers(exec, name, service);
      if (!ids.length) continue;
      step(`Restarting ${what}`);
      const { code, out } = await exec('docker', ['restart', ...ids], { timeout: 90000 });
      if (code) { say(out); return [false, `${what} could not be restarted.`]; }
      for (const id of ids) {
        for (let waited = 0; ; waited += 1000) {
          const { out: now } = await exec('docker', ['inspect', '-f', '{{if .State.Health}}{{.State.Health.Status}}{{else}}{{.State.Status}}{{end}}', id], { timeout: 8000 });
          if (['healthy', 'running'].includes(now.trim())) break;
          if (waited >= HEALTH_MS) return [false, `${what} did not come back: see its log.`];
          await sleep(1000);
        }
      }
    }
    return [true, 'Restarted.'];
  }

  async function update() {
    state.from = installed(home);
    step('Getting the newest version');
    // A rootless Docker runs this as its own root: the server's user must be remembered, so that
    // going back to the old version does not take that for root.
    if (process.getuid?.() === 0) remember(home, env);
    const { ok, why } = await host(['update']);
    state.to = installed(home);
    if (!ok) return [false, `The update did not work. ${why}`];
    return [true, state.to === state.from ? 'This is the newest version already.' : `Updated to version ${state.to}.`];
  }

  async function set() {
    const wrong = conflict({ ...settings(home), ...changes });
    if (wrong) return [false, wrong];
    step('Starting with the new settings');
    const { ok, why } = await host(['start'], changes);
    if (ok) return [true, 'The new settings are in effect.'];
    // Nothing was written down: d2-host remembers only what started.
    step('Going back to the old settings');
    const back = await host(['start']);
    return [false, `The new settings did not start. ${why} ${back.ok ? 'The old settings are in effect again.'
      : 'The old settings did not start either: see "d2-host logs" on the server.'}`];
  }

  save();
  let done;
  try {
    done = await { restart, update, set }[kind]();
  } catch (error) {
    say(error.stack ?? error.message);
    done = [false, 'The job stopped: see its log.'];
  }
  const [ok, message] = done;
  Object.assign(state, { state: ok ? 'done' : 'failed', message: message.replace(/\s+/g, ' ').trim(), ended: new Date().toISOString() });
  delete state.step;
  say(`-- ${state.message}`);
  save();
  return state;
}

function remember(home, env) {
  const known = settings(home);
  const more = ['D2_UID', 'D2_GID'].filter((n) => !known[n] && /^[0-9]+$/.test(env[n] ?? ''));
  if (more.length) replace(join(home, 'settings'), Object.entries({ ...known, ...Object.fromEntries(more.map((n) => [n, env[n]])) }).map(([n, v]) => `${n}=${v}\n`).join(''));
}

export async function fetchText(url, most = 1 << 17) {
  const secure = url.startsWith('https:');
  const answer = await fetch(url, { signal: AbortSignal.timeout(4500) });
  if (!answer.ok) throw new Error(`the server answered ${answer.status}`);
  if (secure && !answer.url.startsWith('https:')) throw new Error('sent on to an address without https');
  const parts = [];
  let size = 0;
  for await (const part of answer.body) {
    size += part.length;
    if (size > most) throw new Error('too long');
    parts.push(part);
  }
  return Buffer.concat(parts).toString('utf8');
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const [kind, ...args] = process.argv.slice(2);
  if (kind === 'fetch') {
    process.stdout.write(await fetchText(args[0]));
  } else {
    // The keeper checked the request, and it is checked once more.
    const asked = parse([kind, ...args.map(encodeURIComponent)].join(' '));
    if (asked.error || !['restart', 'update', 'set'].includes(asked.verb)) process.exit(2);
    await job(asked.verb, asked.args[0]);
  }
}
