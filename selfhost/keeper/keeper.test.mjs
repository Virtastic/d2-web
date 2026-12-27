// The keeper's requests, its socket and its jobs, with stand-ins in place of Docker and d2-host:
//   node --test selfhost/keeper/*.test.mjs
import assert from 'node:assert/strict';
import { randomBytes, randomInt } from 'node:crypto';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, statSync, symlinkSync, writeFileSync } from 'node:fs';
import { connect } from 'node:net';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { cleanEnv, job } from './job.mjs';
import { keeper, serve } from './keeper.mjs';
import { answer, conflict, parse, redact } from './rules.mjs';

const VERSION = '20261201-0123abcd';
const ID = 'a'.repeat(64);

function install(t, saved = 'D2_DATA=/mpq\nD2_PORT=8080\nD2_PACKAGE_URL=https://example.com/releases/\n') {
  const home = mkdtempSync(join(tmpdir(), 'd2keeper-'));
  t.after(() => rmSync(home, { recursive: true, force: true }));
  mkdirSync(join(home, 'versions', VERSION), { recursive: true });
  symlinkSync(`versions/${VERSION}`, join(home, 'current'));
  writeFileSync(join(home, 'settings'), saved);
  return home;
}

// Docker: every call is written down; a job is "running" once it was started.
function docker(calls, { busy = false, logs = '' } = {}) {
  let running = busy;
  return async (program, args) => {
    calls.push([program, ...args]);
    const ok = (out) => ({ code: 0, out });
    if (args[0] === 'run') { running = args.includes('-d'); return ok(`${ID}\n`); }
    if (args[0] === 'rm') running = false;
    if (args[0] === 'ps') return ok(args.some((a) => a.startsWith('name=')) ? (running ? `${ID}\n` : '') : `${ID}\n`);
    if (args[0] === 'inspect') return ok(JSON.stringify([{ Image: 'sha256:abc', Config: { Image: `d2-selfhost-keeper:${VERSION}` }, State: { Running: true, StartedAt: '2026-12-01T00:00:00Z' }, RestartCount: 0 }]));
    if (args[0] === 'logs') return ok(logs);
    if (args[0] === 'exec') return ok('12\t/x\n');
    return ok('');
  };
}

test('only the listed requests, each word checked', () => {
  for (const line of ['state', 'restart', 'check-update', 'update', 'job', 'logs web 1', 'logs realm 500',
    'set D2_PORT 9000', 'set D2_BIND 0.0.0.0 D2_URL https%3A%2F%2Fplay.example.com%2F', 'set D2_URL ', 'set D2_REALM off D2_MAX_PER_IP 4 D2_HTTPS off']) {
    assert.ok(!parse(line).error, line);
  }
  for (const line of ['', ' ', 'State', 'state now', 'shell', 'exec sh', '__proto__', 'constructor', 'toString', 'logs', 'logs web', 'logs web 0', 'logs web 501', 'logs web -1',
    'logs keeper 10', 'logs web 1 2', 'logs web;id 1', 'set', 'set D2_PORT', 'set D2_PORT 0', 'set D2_PORT 70000', 'set D2_PORT 80%0A', 'set D2_PORT 8o',
    'set D2_PORT 1 D2_PORT 2', 'set D2_DATA %2F', 'set D2_PACKAGE_URL https%3A%2F%2Fevil', 'set D2_NAME x', 'set D2_UID 0', 'set __proto__ x', 'set D2_BIND localhost',
    'set D2_BIND 010.0.0.1', 'set D2_BIND %3A%3A', 'set D2_URL ftp%3A%2F%2Fx', 'set D2_URL https%3A%2F%2Fuser%40host%2F', 'set D2_URL http%3A%2F%2Fx%2F%3Fa', 'set D2_URL http%3A%2F%2Fx%24(id)',
    'set D2_URL http%3A%2F%2Fx%0AD2_DATA%3D%2F', 'set D2_REALM evil.example.com', 'set D2_MAX_PER_IP 1001', 'set D2_HTTPS yes', 'set D2_PORT %', 'set D2_PORT %zz',
    'logs\tweb 1', 'state\u0000', `set D2_URL http%3A%2F%2F${'a'.repeat(3000)}`]) {
    assert.ok(parse(line).error, JSON.stringify(line));
  }
  assert.ok(conflict({ D2_HTTPS: 'on' }));
  assert.ok(conflict({ D2_HTTPS: 'on', D2_URL: 'https://192.0.2.1/' }));
  assert.ok(conflict({ D2_HTTPS: 'on', D2_URL: 'https://play.example.com:444/' }));
  assert.equal(conflict({ D2_HTTPS: 'on', D2_URL: 'https://play.example.com/' }), null);
  assert.equal(conflict({ D2_HTTPS: 'off' }), null);
});

test('no code and no password leaves in a log line', () => {
  const code = 'Zk3_q9aB-cDeFgHiJkLmNo';
  const reset = 'K7PQ2MZXWA';
  const out = redact([`link http://x/invite#${code}`, `admin#${code}`, `a wrong code ${code}`, `Reset code for anna: ${reset}`, `it was ${reset}`, 'password=hunter2', 'code: 12345'].join('\n'));
  for (const secret of [code, reset, 'hunter2', '12345']) assert.ok(!out.includes(secret), secret);
  for (const plain of ['#3 anna: wrong password', 'admin: reset code for anna', 'saved Sorceressone: 1234 bytes', 'listening on 0.0.0.0:6112', 'sha-256 build 0123456789abcdef']) {
    assert.equal(redact(plain), plain);
  }
  assert.equal(answer({ a: 'Grüße ☃' }), '{"a":"Gr\\u00fc\\u00dfe \\u2603"}\n');
});

const send = (path, data) => new Promise((done, fail) => {
  const socket = connect(path);
  const parts = [];
  socket.on('data', (d) => parts.push(d));
  socket.on('error', (e) => (['EPIPE', 'ECONNRESET'].includes(e.code) ? done(Buffer.concat(parts).toString()) : fail(e)));
  socket.on('close', () => done(Buffer.concat(parts).toString()));
  socket.write(data);
  socket.end();
});

test('whatever is sent to the socket, Docker is only asked for the listed things', async (t) => {
  const home = install(t);
  const calls = [];
  const path = join(home, 'keeper.sock');
  const handle = keeper({ env: { D2_HOME: home, HOSTNAME: 'me' }, exec: docker(calls), fetching: async () => { throw new Error('none'); } });
  const server = await serve(path, handle);
  t.after(() => server.close());
  assert.equal(statSync(path).mode & 0o077, 0);
  const words = ['state', 'logs', 'restart', 'update', 'set', 'job', 'check-update', 'web', 'realm', 'D2_PORT', 'D2_DATA', 'D2_URL', '/', '..', '-v', '--privileged', '$(id)', ';', '|', '`x`',
    '%00', '%0A', '%', '80', '-1', '9999999', 'docker', 'sh', '-c', '', ' ', 'http://evil/', '__proto__', 'D2_PACKAGE_URL'];
  for (let i = 0; i < 1500; i++) {
    let data;
    if (i % 5 === 0) data = randomBytes(randomInt(1, 5000));
    else if (i % 5 === 1) data = `${'x'.repeat(randomInt(2000, 9000))}\n`;
    else data = `${Array.from({ length: randomInt(1, 6) }, () => words[randomInt(words.length)]).join(' ')}\n${words[randomInt(words.length)]}\n`;
    const said = await send(path, data);
    if (said) assert.doesNotThrow(() => JSON.parse(said));
  }
  assert.ok((await send(path, 'state\n')).includes(VERSION));
  // Whatever got through: only docker, only these commands, and nothing of the caller's in a job but checked values.
  for (const [program, verb, ...rest] of calls) {
    assert.equal(program, 'docker');
    assert.ok(['ps', 'inspect', 'logs', 'stats', 'exec', 'run', 'image', 'rm'].includes(verb), verb);
    if (verb === 'rm') assert.deepEqual(rest, ['-f', 'd2-selfhost-keeper-job']);
    if (verb === 'exec') assert.deepEqual(rest.slice(1, 3), ['du', '-sk']);
    if (verb === 'run') {
      const kind = rest.slice(rest.indexOf('/app/job.mjs') + 1);
      assert.ok(!parse(kind.map(encodeURIComponent).join(' ')).error, kind.join(' '));
      assert.ok(rest.includes('--cap-drop') && !rest.includes('--privileged') && !rest.includes('-v'));
    }
  }
});

test('one job at a time, and what is started', async (t) => {
  const home = install(t);
  const calls = [];
  const handle = keeper({ env: { D2_HOME: home, HOSTNAME: 'me', D2_UID: '1000', D2_GID: '1000', D2_DOCKER_GID: '954' }, exec: docker(calls) });
  assert.equal((await handle('set D2_HTTPS on')).error.includes('HTTPS'), true);
  const [first, second] = await Promise.all([handle('set D2_PORT 9000'), handle('restart')]);
  assert.equal(first.job.kind, 'set');
  assert.ok(second.busy);
  assert.ok((await handle('update')).busy);
  const run = calls.find((c) => c[1] === 'run');
  assert.deepEqual(run.slice(run.indexOf('--network'), run.indexOf('--network') + 2), ['--network', 'none']);
  assert.deepEqual(run.slice(-5), [`d2-selfhost-keeper:${VERSION}`, '/app/job.mjs', 'set', 'D2_PORT', '9000']);
  assert.ok(run.includes('com.docker.compose.project='));
  assert.equal((await handle('job')).job.state, 'running');
  const logs = await keeper({ env: { D2_HOME: home, HOSTNAME: 'me' }, exec: docker([], { logs: 'one\nadmin#abc\n' }) })('logs web 500');
  assert.deepEqual(logs.lines, ['one', 'admin#[removed]']);
  // A job whose container is gone did not finish.
  const gone = await keeper({ env: { D2_HOME: home, HOSTNAME: 'me' }, exec: docker([]) })('job');
  assert.equal(gone.job.state, 'failed');
});

test('check-update reads the release, and asks only the remembered address', async (t) => {
  const home = install(t);
  const asked = [];
  const fetching = async (url) => { asked.push(url); return url.endsWith('.sh') ? "main() {\n  local version='20261231-ffffffff' url\n}" : 'better'; };
  const said = await keeper({ env: { D2_HOME: home }, exec: docker([]), fetching })('check-update');
  assert.deepEqual(said, { version: VERSION, latest: '20261231-ffffffff', newer: true, notes: 'better' });
  assert.deepEqual(asked, ['https://example.com/releases/install.sh', 'https://example.com/releases/notes.txt']);
  writeFileSync(join(home, 'settings'), 'D2_PACKAGE_URL=http://example.com/\n');
  assert.ok((await keeper({ env: { D2_HOME: home }, exec: docker([]), fetching })('check-update')).error);
});

test('settings that do not start are taken back', async (t) => {
  const home = install(t);
  const ran = [];
  const exec = async (program, args, { env, line }) => {
    ran.push([args.slice(1), env.D2_PORT]);
    if (env.D2_PORT) { line('Error response from daemon: port is already allocated'); return { code: 1, out: '' }; }
    line('d2-host: play at http://localhost:8080/');
    return { code: 0, out: '' };
  };
  const done = await job('set', { D2_PORT: '22' }, { env: { D2_HOME: home, D2_PORT: '1', D2_DATA: '/x' }, exec });
  assert.deepEqual(ran, [[['start'], '22'], [['start'], undefined]]);
  assert.equal(done.state, 'failed');
  assert.match(done.message, /did not start\. .*port is already allocated The old settings are in effect again\./);
  assert.match(readFileSync(join(home, 'job.log'), 'utf8'), /Going back/);
  assert.deepEqual(cleanEnv({ D2_HOME: '/h', D2_DATA: '/d', D2_PORT: '1', SECRET: 'x' }, { D2_PORT: '2' }), { D2_HOME: '/h', HOME: '/tmp', DOCKER_CONFIG: '/tmp/docker', D2_PORT: '2' });
  const updated = await job('update', undefined, { env: { D2_HOME: home }, exec: async (p, a, { line }) => { line('d2-host: the update failed: version x is running as before.'); return { code: 1, out: '' }; } });
  assert.match(updated.message, /did not work\. the update failed: version x is running as before/);
});
