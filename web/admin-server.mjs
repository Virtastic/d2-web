// The admin page's hold on the server itself, through the keeper (selfhost/keeper): this program
// has no way of its own to Docker. And closing the server for maintenance, which it does itself.
import { readFileSync, statfsSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { askRealm, askWithin } from './realm-admin.mjs';
import { closedMessage, close } from './settings.mjs';

const MESSAGE = 500;
const escape = (text) => text.replace(/[&<>"]/g, (c) => `&#${c.charCodeAt(0)};`);
const POLICY = "default-src 'none'; style-src 'self'; img-src data:; base-uri 'none'; form-action 'none'; frame-ancestors 'none'";

// The server closed for maintenance: host.mjs asks it at each request and each game connection.
// send: host.mjs's.
export function maintenance(dir, send) {
  let message = closedMessage(dir);
  const style = readFileSync(join(fileURLToPath(new URL('.', import.meta.url)), 'invite.css'));
  const players = new Set();  // the game connections there are

  return {
    get message() { return message; },
    set(text) {
      close(dir, text);
      message = text;
      if (message !== null) for (const socket of players) socket.destroy();
    },
    // Whether a game connection may be made.
    admit(socket) {
      if (message !== null) return false;
      players.add(socket);
      socket.once('close', () => players.delete(socket));
      return true;
    },
    // Whether the request is answered. The admin page is answered before; the health check, and the
    // characters a browser brings home, go on.
    answer(req, res, path) {
      if (message === null || path === '/healthz' || /^\/saves(\/|$)/.test(path)) return false;
      const headers = { 'Cache-Control': 'no-store', 'Retry-After': '600' };
      if (path === '/invite.css') send(req, res, 200, 'text/css; charset=utf-8', style, headers);
      else if (path === '/' || path === '/index.html' || path === '/invite') {
        const page = `<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">`
          + `<title>Closed for maintenance</title><link rel="icon" href="data:,"><link rel="stylesheet" href="invite.css"></head><body><main>`
          + `<h1>Closed for maintenance</h1>${message.split('\n').map((l) => `<p>${escape(l)}</p>`).join('')}</main></body></html>`;
        send(req, res, 503, 'text/html; charset=utf-8', Buffer.from(page), { ...headers, 'Content-Security-Policy': POLICY });
      } else send(req, res, 503, 'text/plain; charset=utf-8', Buffer.from('closed for maintenance\n'), headers);
      return true;
    },
  };
}

export function serverPart({ keeper, host, control, all, log }) {
  const began = Date.now() - process.uptime() * 1000;
  const closed = host?.closed;

  async function ask(...words) {
    if (!keeper) return [409, { error: 'This server has no keeper: do that on the server itself.' }];
    let said;
    // It runs programs before it answers, on a machine that may be busy.
    try { said = await askWithin(40000, keeper, ...words); } catch (error) {
      log(`admin: no answer from the keeper (${error.code ?? error.message})`);
      return [503, { error: 'The keeper did not answer. It may be starting: try again in a moment.' }];
    }
    return [said.error ? (said.busy ? 409 : 400) : 200, said];
  }
  const forward = (verb) => ({ act: () => ask(verb) });

  // What this program knows by itself, for a server without a keeper.
  async function own() {
    let realm = null;
    if (control) realm = await askRealm(control, 'state').then((s) => !s.error, () => false);
    let disk = null;
    try {
      const { bavail, blocks, bsize } = statfsSync(process.env.D2_ACCESS_DIR || 'd2-access');
      disk = { free: bavail * bsize, total: blocks * bsize };
    } catch { /* no folder */ }
    return { since: new Date(began).toISOString(), realm, disk };
  }

  return {
    state: () => ({ server: { keeper: Boolean(keeper), closed: closed?.message ?? null } }),
    posts: {
      'server-info': {
        async act() {
          const info = { closed: closed?.message ?? null, own: await own() };
          if (!keeper) return [200, info];
          const [code, said] = await ask('state');
          return [200, code === 200 ? { ...info, keeper: said } : { ...info, away: true }];
        },
      },
      'server-logs': { act: ({ service }) => ask('logs', service === 'realm' ? 'realm' : 'web', 500) },
      'server-job': forward('job'),
      'server-check': forward('check-update'),
      'server-restart': { ...forward('restart'), record: () => 'restarted the server' },
      'server-update': { ...forward('update'), again: true, record: (asked, said) => `started an update from version ${said.job?.from}` },
      'server-set': {
        again: true,
        async act(asked) {
          const words = Object.entries(asked).flatMap(([name, value]) => [name, String(value)]);
          return words.length && words.length <= 12 ? ask('set', ...words) : [400, { error: 'There is nothing to change.' }];
        },
        record: (asked) => `changed the server's settings: ${Object.entries(asked).map(([n, v]) => `${n}=${v}`).join(' ')}`,
      },
      'server-maintenance': {
        act({ closed: on, message }, me) {
          if (!closed) return [409, { error: 'This server cannot be closed from here.' }];
          if (typeof on !== 'boolean') return [400, { error: 'The server did not understand.' }];
          const text = String(message ?? '').replace(/\r/g, '').replace(/[^\n\x20-\x7e\u00a0-\uffff]/g, '').trim();
          if (text.length > MESSAGE) return [400, { error: `The message may have ${MESSAGE} characters.` }];
          closed.set(on ? text || 'This server is being looked after. Please come back later.' : null);
          return [200, all(me)];
        },
        record: ({ closed: on }) => (on ? 'closed the server for maintenance' : 'opened the server again'),
      },
    },
  };
}
