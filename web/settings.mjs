// What the host chose on the server's admin page (admin.mjs): where the game files come from
// (D2_ASSETS), who gets in (D2_ACCESS) and where single-player characters are saved (D2_SAVES). Kept
// in D2_ACCESS_DIR as settings.json.
//
// The last word counts. selfhost/d2-host says in D2_ASSETS_AT, D2_ACCESS_AT and D2_SAVES_AT when a
// setting was given on its command line (seconds); a choice on the page made after that goes before it.
import { randomBytes } from 'node:crypto';
import { mkdirSync, readFileSync, renameSync, rmSync, writeFileSync } from 'node:fs';
import { join } from 'node:path';

export const VALUES = { D2_ASSETS: ['hosted', 'own'], D2_ACCESS: ['invited', 'open'], D2_SAVES: ['server', 'browser'] };

// Puts a file in place of another, whole or not at all.
export function replace(path, content) {
  const half = `${path}.${randomBytes(6).toString('hex')}.tmp`;
  try {
    writeFileSync(half, content, { mode: 0o600, flag: 'wx' });
    renameSync(half, path);
  } finally { rmSync(half, { force: true }); }
}

function kept(dir) {
  try { return JSON.parse(readFileSync(join(dir, 'settings.json'), 'utf8')) ?? {}; } catch { return {}; }
}

// The message of a server closed for maintenance (admin-server.mjs), or null when it is open.
export function closedMessage(dir) {
  const message = kept(dir).maintenance?.value;
  return typeof message === 'string' ? message : null;
}

export function close(dir, message) {
  const file = kept(dir);
  file.maintenance = { value: message, at: Date.now() / 1000 };
  mkdirSync(dir, { recursive: true, mode: 0o700 });
  replace(join(dir, 'settings.json'), JSON.stringify(file));
}

// The environment with the page's choices in it.
export function withChoices(env, dir) {
  const all = { ...env };
  const file = kept(dir);
  for (const [name, values] of Object.entries(VALUES)) {
    const choice = file[name];
    if (values.includes(choice?.value) && choice.at > Number(env[`${name}_AT`] || 0)) all[name] = choice.value;
  }
  return all;
}

// The changes a request asks for, or null when they are not some of the settings above.
export function choices(wanted) {
  if (!wanted || typeof wanted !== 'object' || Array.isArray(wanted)) return null;
  const list = Object.entries(wanted);
  if (!list.length || !list.every(([name, value]) => Object.hasOwn(VALUES, name) && VALUES[name].includes(value))) return null;
  return Object.fromEntries(list);
}

export function choose(dir, changes) {
  const file = kept(dir);
  for (const [name, value] of Object.entries(changes)) file[name] = { value, at: Date.now() / 1000 };
  mkdirSync(dir, { recursive: true, mode: 0o700 });
  replace(join(dir, 'settings.json'), JSON.stringify(file));
}
