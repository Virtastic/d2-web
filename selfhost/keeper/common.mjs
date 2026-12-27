// What the keeper and its jobs share: running a program, and the files of the installation.
import { spawn } from 'node:child_process';
import { randomBytes } from 'node:crypto';
import { readFileSync, readlinkSync, renameSync, writeFileSync } from 'node:fs';
import { basename, join } from 'node:path';

const MOST = 1 << 20;  // bytes of a program's output that are kept, the last ones

// Runs a program with these arguments, never through a shell. { code, out }: out is both of its
// streams. line(text) is told each line as it comes.
export function run(program, args, { env = process.env, timeout = 0, line } = {}) {
  return new Promise((done) => {
    const child = spawn(program, args, { env, stdio: ['ignore', 'pipe', 'pipe'], timeout, killSignal: 'SIGKILL' });
    let out = '';
    for (const stream of [child.stdout, child.stderr]) {
      let half = '';
      stream.setEncoding('utf8');
      stream.on('data', (text) => {
        out = (out + text).slice(-MOST);
        if (!line) return;
        const lines = (half + text).split('\n');
        half = lines.pop().slice(-4096);
        lines.forEach(line);
      });
      stream.on('end', () => { if (half) line?.(half); });
    }
    child.on('error', (error) => done({ code: -1, out: error.message }));
    child.on('close', (code) => done({ code: code ?? -1, out }));
  });
}

// The settings d2-host remembers. Read, never run.
export function settings(home) {
  const found = {};
  let text = '';
  try { text = readFileSync(join(home, 'settings'), 'utf8'); } catch { /* none yet */ }
  for (const line of text.split('\n')) {
    const at = line.indexOf('=');
    if (at > 0 && /^D2_[A-Z_]+$/.test(line.slice(0, at))) found[line.slice(0, at)] = line.slice(at + 1);
  }
  return found;
}

export const VERSION = /^[0-9]{8}-[0-9a-f]{8}$/;

// The installed version, or null: what "current" points at.
export function installed(home) {
  try {
    const version = basename(readlinkSync(join(home, 'current')));
    return VERSION.test(version) ? version : null;
  } catch { return null; }
}

export function replace(path, content) {
  const half = `${path}.${randomBytes(6).toString('hex')}.tmp`;
  writeFileSync(half, content, { mode: 0o600, flag: 'wx' });
  renameSync(half, path);
}

export const readJob = (home) => {
  try { return JSON.parse(readFileSync(join(home, 'job.json'), 'utf8')); } catch { return null; }
};
export const writeJob = (home, job) => replace(join(home, 'job.json'), JSON.stringify(job));

// The containers of one service of the installation, running or not.
export async function containers(exec, name, service) {
  const { code, out } = await exec('docker', ['ps', '-a', '-q', '--no-trunc', '--filter', `label=com.docker.compose.project=${name}`,
    '--filter', `label=com.docker.compose.service=${service}`], { timeout: 8000 });
  return code ? [] : out.split('\n').filter((id) => /^[0-9a-f]{64}$/.test(id));
}
