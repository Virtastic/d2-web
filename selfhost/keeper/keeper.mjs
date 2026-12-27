// The keeper: the one container of an installation that may talk to Docker. It listens on a Unix
// socket that only the web server shares, and takes a fixed list of requests (rules.mjs), one for
// each connection: a line of words, a JSON answer.
//
//   D2_HOME          the installation, mounted at its own path
//   D2_NAME          the Compose project
//   D2_UID, D2_GID, D2_DOCKER_GID   who the jobs run as
//   D2_KEEPER_SOCKET where to listen                                  /keeper/keeper.sock
import { chmodSync, readFileSync, rmSync, statfsSync } from 'node:fs';
import { createServer } from 'node:net';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { VERSION, containers, installed, readJob, run, settings, writeJob } from './common.mjs';
import { fetchText } from './job.mjs';
import { LINE, answer, conflict, parse, redact } from './rules.mjs';

const CONNECTIONS = 8;
const PATIENCE = 5000;
const LOCAL = /^http:\/\/(localhost|127\.0\.0\.1)(:[0-9]{1,5})?(\/[A-Za-z0-9._~/-]*)?$/;

export function keeper({ env = process.env, exec = run, fetching = fetchText } = {}) {
  const home = env.D2_HOME;
  const name = env.D2_NAME || 'd2-selfhost';
  const jobName = `${name}-keeper-job`;
  const self = env.HOSTNAME;
  let starting = false;
  let swept = false;

  const docker = (args, options) => exec('docker', args, { timeout: 8000, ...options });
  const busyNow = async () => starting || (await docker(['ps', '-a', '-q', '--filter', `name=^${jobName}$`])).out.trim() !== '';

  async function inspect(id) {
    const { code, out } = await docker(['inspect', id]);
    return code ? null : JSON.parse(out)[0];
  }

  // The keeper's own image, which the jobs are run from: by its name, since a build of the same
  // version can take the id this container was made from away.
  async function own() {
    const found = await inspect(self);
    if (!found) throw new Error('the keeper cannot find its own container');
    return found.Config.Image;
  }

  // Images of keepers that updates left behind, once, when no job needs one.
  async function sweep() {
    if (swept || await busyNow()) return;
    swept = true;
    const tag = await own();
    const { out } = await docker(['image', 'ls', '--format', '{{.Repository}}:{{.Tag}}', `${name}-keeper`]);
    for (const image of out.split('\n')) {
      if (image !== tag && VERSION.test(image.slice(image.indexOf(':') + 1))) await docker(['image', 'rm', image]);
    }
  }

  async function service(which) {
    const [id] = await containers(exec, name, which);
    const found = id && await inspect(id);
    if (!found) return null;
    return { id, running: found.State.Running, health: found.State.Health?.Status ?? null, since: found.State.StartedAt, restarts: found.RestartCount };
  }

  // The kilobytes of a folder, measured where it is mounted.
  async function used(container, folder) {
    if (!container?.running) return null;
    const { code, out } = await docker(['exec', container.id, 'du', '-sk', folder], { timeout: 6000 });
    return code ? null : Number.parseInt(out, 10) * 1024;
  }

  function disk(path) {
    try {
      const { bavail, blocks, bsize } = statfsSync(path);
      return { free: bavail * bsize, total: blocks * bsize };
    } catch { return null; }
  }

  async function memory(all) {
    const mine = {};
    const ids = all.filter(([, s]) => s?.running);
    if (ids.length) {
      const { code, out } = await docker(['stats', '--no-stream', '--format', '{{.ID}} {{.MemUsage}}', ...ids.map(([, s]) => s.id)], { timeout: 6000 });
      for (const [which, s] of code ? [] : ids) {
        const line = out.split('\n').find((l) => l && s.id.startsWith(l.split(' ')[0]));
        if (line) mine[which] = line.split(' ')[1];
      }
    }
    let host = null;
    try {
      const text = readFileSync('/proc/meminfo', 'utf8');
      const kb = (field) => Number(new RegExp(`^${field}:\\s+(\\d+)`, 'm').exec(text)?.[1]) * 1024;
      host = { free: kb('MemAvailable'), total: kb('MemTotal') };
    } catch { /* not there */ }
    return { ...mine, host };
  }

  const requests = {
    async state() {
      const [web, realm] = await Promise.all([service('web'), service('realm')]);
      const kept = settings(home);
      const [mem, accounts, saves] = await Promise.all([memory([['web', web], ['realm', realm]]), used(realm, '/accounts'), used(web, '/access/saves')]);
      sweep().catch(() => {});
      const shown = (s) => s && { running: s.running, health: s.health, since: s.since, restarts: s.restarts };
      return { version: installed(home), web: shown(web), realm: shown(realm), memory: mem, disk: disk('/keeper') ?? disk(home), accounts, saves,
        settings: { D2_PORT: kept.D2_PORT || '8080', D2_BIND: kept.D2_BIND || '127.0.0.1', D2_URL: kept.D2_URL || '', D2_REALM: kept.D2_REALM || 'on',
          D2_MAX_PER_IP: kept.D2_MAX_PER_IP || '8', D2_HTTPS: kept.D2_HTTPS || 'off' } };
    },

    async logs(which, lines) {
      const [id] = await containers(exec, name, which);
      if (!id) return { lines: [] };
      const { code, out } = await docker(['logs', '--tail', String(lines), id]);
      if (code) return { error: 'The log could not be read.' };
      return { lines: redact(out).split('\n').filter(Boolean).slice(-lines).map((l) => l.slice(0, 500)) };
    },

    async 'check-update'() {
      const url = (settings(home).D2_PACKAGE_URL ?? '').replace(/\/+$/, '');
      const local = LOCAL.test(url);
      if (!local && !/^https:\/\/[!-~]+$/.test(url)) return { error: 'This installation does not remember an address to get updates from.' };
      // This machine's own localhost is reached from its network only.
      const get = local
        ? async (address) => {
          const { code, out } = await docker(['run', '--rm', '--network', 'host', '--read-only', '--cap-drop', 'ALL', '--security-opt', 'no-new-privileges',
            '--entrypoint', 'node', await own(), '/app/job.mjs', 'fetch', address]);
          if (code) throw new Error(out);
          return out;
        }
        : fetching;
      let script;
      try { script = await get(`${url}/install.sh`); } catch { return { error: 'The address updates come from did not answer.' }; }
      const latest = /^ {2}local version='([0-9]{8}-[0-9a-f]{8})'/m.exec(script)?.[1];
      if (!latest) return { error: 'What that address holds is not a release of this server.' };
      const version = installed(home);
      let notes = '';
      if (latest !== version) {
        try { notes = (await get(`${url}/notes.txt`)).slice(0, 8000).replace(/\r/g, ''); } catch { /* a release without notes */ }
      }
      return { version, latest, newer: latest !== version, notes };
    },

    async job() {
      const job = readJob(home);
      if (job?.state === 'running' && !await busyNow()) {
        const again = readJob(home);  // it may just have ended
        if (again?.state === 'running') Object.assign(again, { state: 'failed', message: 'The job stopped before it was done, perhaps because the machine restarted.' });
        return { job: again, log: tail() };
      }
      return { job, log: job ? tail() : [] };
    },

    restart: () => launch('restart', []),
    update: () => launch('update', []),
    async set(changes) {
      const wrong = conflict({ ...settings(home), ...changes });
      return wrong ? { error: wrong } : launch('set', Object.entries(changes).flat(), changes);
    },
  };

  function tail() {
    try { return readFileSync(join(home, 'job.log'), 'utf8').split('\n').filter(Boolean).slice(-60); } catch { return []; }
  }

  async function launch(kind, args, changes) {
    if (!installed(home)) return { error: 'This server was not installed from a package: do that on the server itself.' };
    const busy = { error: 'Something is being done already. Wait until it is finished.', busy: true };
    if (starting) return busy;
    starting = true;
    try {
      const there = async () => (await docker(['ps', '-a', '-q', '--filter', `name=^${jobName}$`])).out.trim() !== '';
      if (await there()) {
        if (readJob(home)?.state === 'running') return busy;
        // Done, and not yet taken away: Docker may need a moment for that.
        await docker(['rm', '-f', jobName]);
        for (let waited = 0; await there(); waited += 250) {
          if (waited >= 6000) return busy;
          await new Promise((ok) => { setTimeout(ok, 250); });
        }
      }
      const image = await own();
      const local = LOCAL.test((settings(home).D2_PACKAGE_URL ?? '').replace(/\/+$/, ''));
      const network = kind !== 'update' ? 'none' : local ? 'host' : 'bridge';
      const job = { kind, state: 'running', step: 'Starting', started: new Date().toISOString(), from: installed(home), changes };
      writeJob(home, job);
      const user = `${process.getuid?.() ?? env.D2_UID}:${process.getgid?.() ?? env.D2_GID}`;
      const group = /^[0-9]+$/.test(env.D2_DOCKER_GID ?? '') ? ['--group-add', env.D2_DOCKER_GID] : [];
      const passed = ['D2_HOME', 'D2_NAME', 'D2_UID', 'D2_GID', 'D2_DOCKER_GID', 'D2_DOCKER_SOCK', 'D2_KEEPER_USER'].flatMap((n) => (env[n] ? ['-e', `${n}=${env[n]}`] : []));
      const { code, out } = await docker(['run', '-d', '--rm', '--no-healthcheck', '--name', jobName, '--user', user, ...group, '--volumes-from', self,
        '--network', network, '--read-only', '--tmpfs', '/tmp', '--cap-drop', 'ALL', '--security-opt', 'no-new-privileges',
        // The image's labels would make this one of the installation's containers.
        ...['project', 'service', 'version', 'oneoff'].flatMap((l) => ['--label', `com.docker.compose.${l}=`]),
        ...passed, '--entrypoint', 'node', image, '/app/job.mjs', kind, ...args], { timeout: 30000 });
      if (code) {
        writeJob(home, { ...job, state: 'failed', message: 'Docker did not start the job.' });
        console.log(`keeper: the job did not start: ${redact(out).trim()}`);
        return { error: 'Docker did not start the job.' };
      }
      console.log(`keeper: ${kind} ${args.join(' ')}`);
      return { job };
    } finally { starting = false; }
  }

  return async (line) => {
    const asked = parse(line);
    if (asked.error) return asked;
    try { return await requests[asked.verb](...asked.args); } catch (error) {
      console.log(`keeper: ${asked.verb}: ${redact(error.message)}`);
      return { error: 'The keeper could not do that: see its log.' };
    }
  };
}

// The socket: one line in, one answer out, and the connection ends.
export function serve(path, handle) {
  let open = 0;
  const server = createServer({ allowHalfOpen: true }, (socket) => {
    socket.on('error', () => {});
    if (++open > CONNECTIONS) socket.end(answer({ error: 'Too many requests at once.' }));
    socket.once('close', () => { open--; });
    if (open > CONNECTIONS) return socket.resume();
    let text = Buffer.alloc(0);
    let done = false;
    const slow = setTimeout(() => socket.destroy(), PATIENCE);
    const reply = async (line) => {
      done = true;
      clearTimeout(slow);
      socket.end(answer(await handle(line)));
      setTimeout(() => socket.destroy(), PATIENCE).unref();
    };
    socket.on('data', (part) => {
      if (done) return;
      text = Buffer.concat([text, part]);
      const at = text.indexOf(10);
      if (at >= 0 && at <= LINE) reply(text.subarray(0, at).toString('latin1'));
      else if (at >= 0 || text.length > LINE) reply('');
    });
    socket.on('end', () => { if (!done) socket.destroy(); });
    socket.once('close', () => clearTimeout(slow));
  });
  return new Promise((ok, bad) => {
    rmSync(path, { force: true });
    server.once('error', bad);
    const mask = process.umask(0o177);
    server.listen(path, () => {
      process.umask(mask);
      // A rootless Docker: the keeper is its root, the web server another of its users.
      if (process.getuid?.() === 0) chmodSync(path, 0o666);
      ok(server);
    });
  });
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const path = process.env.D2_KEEPER_SOCKET || '/keeper/keeper.sock';
  if (!process.env.D2_HOME) { console.log('keeper: D2_HOME is not set'); process.exit(1); }
  await serve(path, keeper());
  console.log(`keeper: listening on ${path}`);
  for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => process.exit(0));
}
