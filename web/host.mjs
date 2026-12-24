#!/usr/bin/env node
// The server a host runs: the page, the wasm build and the host's own game archives. The
// development server is serve.mjs; this one is read-only and settled by the environment.
//
//   D2_DATA         folder with the .mpq files                          /data
//   D2_LISTEN       address to listen on                                127.0.0.1
//   D2_PORT         port                                                8080
//   D2_BUILD        folder with opend2.js and opend2.wasm             ../build-wasm
//   D2_GAME_SERVER  host:port of a game server for network play         off
//   D2_REALM        host of a Battle.net realm (d2realm): its ports     off
//                   6112, 6113 and 4000, the realm's games
//   D2_MAX_PER_IP   game connections one player's address may hold       8
//   D2_TRUSTED_PROXY  addresses of the TLS proxy in front, comma         none
//                   separated: X-Forwarded-For is read from these only
//   D2_BACKGROUNDS  folder with the paintings beside the wide view's
//                   menus (manifest.json and its pictures)              off
//   D2_ASSETS       "hosted": the players read the game folder's archives   hosted
//                   from this server. "own": each player chooses the files of
//                   their own copy, which never leave their computer; of the
//                   folder only the patch is served, and the title page's art,
//                   and it needs only d2data, d2exp and patch_d2
//   D2_ACCESS       "invited" (only who holds an invitation, access.mjs) or "open".
//                   Unset: open while D2_BIND (or D2_LISTEN) is a loopback address and
//                   there is no D2_TRUSTED_PROXY, invited otherwise
//   D2_ACCESS_DIR   folder with the invitations and the cookies' key     d2-access
//   D2_URL          the address players open, for invitation links       http://localhost:<port>/
//
//   --check         only check the game folder
import { createHash } from 'node:crypto';
import { createReadStream, existsSync, readdirSync, readFileSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:http';
import { basename, dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { pipeline } from 'node:stream/promises';
import { brotliCompressSync, constants, gzipSync } from 'node:zlib';
import { accessDir, accessMode, fromHere, gate } from './access.mjs';
import { SERVER_ARCHIVES, checkArchives } from './archives.mjs';
import { doorArt } from './door-art.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const env = (name, fallback) => process.env[name] || fallback;
const say = (text) => console.log(`d2-host: ${text}`);

const assets = env('D2_ASSETS', 'hosted');
if (assets !== 'hosted' && assets !== 'own') {
  say(`D2_ASSETS is "hosted" or "own", not "${assets}"`);
  process.exit(1);
}
const data = resolve(env('D2_DATA', '/data'));
const checked = checkArchives(data, assets === 'own' ? SERVER_ARCHIVES : undefined);
for (const w of checked.warnings) say(`note: ${w}`);
if (checked.errors.length) {
  say(`the game folder is not ready (${data} in the server):`);
  for (const e of checked.errors) say(`  - ${e}`);
  process.exit(1);
}
say(`game folder ready: ${[...checked.files.keys()].join(', ')}`);
if (process.argv.includes('--check')) process.exit(0);
// What a browser may read of the folder.
const served = new Map([...checked.files].filter(([name]) => assets === 'hosted' || name === 'patch_d2.mpq'));
if (assets === 'own') say('players choose their own game files: of the folder only patch_d2.mpq is served.');

const build = resolve(env('D2_BUILD', join(here, '..', 'build-wasm')));
const TYPES = { html: 'text/html; charset=utf-8', css: 'text/css; charset=utf-8', js: 'text/javascript; charset=utf-8',
  mjs: 'text/javascript; charset=utf-8', wasm: 'application/wasm', json: 'application/json', jpg: 'image/jpeg', png: 'image/png', txt: 'text/plain; charset=utf-8' };

// The page's files, held in memory with their compressed forms. Their address carries a hash of
// all of them, so a browser keeps them for good and an update is a new address.
// The page's modules are every one that is not the server's or a test's, so a new one needs no list.
const app = new Map();
const digest = createHash('sha256');
const SERVER_SIDE = ['access.mjs', 'archives.mjs', 'audio-report.mjs', 'bridge.mjs', 'door-art.mjs', 'drive.mjs', 'host.mjs', 'linktime.mjs', 'mpq.mjs', 'serve.mjs',
  'slowlink.mjs', 'warm-list.mjs'];
const pageFiles = [...readdirSync(here).filter((f) => /(?<!\.test)\.(mjs|css)$/.test(f) && !SERVER_SIDE.includes(f)), 'audio-worklet.js'].sort();
const doorFiles = readdirSync(join(here, 'door'), { recursive: true }).filter((f) => /(?<!\.test)\.(mjs|js|wasm)$/.test(f)).sort();
for (const [path, file] of [
  ...pageFiles.map((f) => [`web/${f}`, join(here, f)]),
  ...doorFiles.map((f) => [`web/door/${f}`, join(here, 'door', f)]),
  ...readdirSync(join(here, 'freeres')).filter((f) => f.endsWith('.dc6')).sort().map((f) => [`web/freeres/${f}`, join(here, 'freeres', f)]),
  ...['opend2.js', 'opend2.wasm'].map((f) => [`build/${f}`, join(build, f)]),
  ...paintings(),
]) add(path, readFileSync(file));
if (assets === 'own') {
  for (const [name, body] of await doorArt(['patch_d2.mpq', 'd2exp.mpq', 'd2data.mpq'].map((f) => checked.files.get(f).path))) add(`door-art/${name}`, body);
}
function add(path, body) {
  digest.update(path).update(body);
  app.set(path, { body, type: TYPES[path.split('.').pop()] ?? 'application/octet-stream' });
}
// Only the pictures the manifest names, and only from its own folder.
function paintings() {
  const folder = process.env.D2_BACKGROUNDS && resolve(process.env.D2_BACKGROUNDS);
  if (!folder || !existsSync(join(folder, 'manifest.json'))) return [];
  const files = Object.values(JSON.parse(readFileSync(join(folder, 'manifest.json'), 'utf8'))).map((entry) => basename(entry.file));
  return ['manifest.json', ...new Set(files)].map((f) => [`backgrounds/${f}`, join(folder, f)]);
}
for (const entry of app.values()) {
  // Quality 9: the higher ones take seconds at every start for a tenth less.
  entry.br = brotliCompressSync(entry.body, { params: {
    [constants.BROTLI_PARAM_QUALITY]: 9, [constants.BROTLI_PARAM_SIZE_HINT]: entry.body.length } });
  entry.gzip = gzipSync(entry.body, { level: 9 });
}
const version = digest.digest('hex').slice(0, 16);

// The archives' address changes when any of them does: a browser must never join old ranges to new.
const dataVersion = createHash('sha256')
  .update([...served].map(([n, f]) => `${n}:${f.size}:${f.mtimeMs}`).join('|')).digest('hex').slice(0, 16);

// Network play: slots the other services fill. A browser has no TCP, so both are reached
// through a WebSocket bridge (bridge.mjs) when that part is in the package.
const targets = {};
if (process.env.D2_GAME_SERVER) targets[4000] = process.env.D2_GAME_SERVER;
const realm = process.env.D2_REALM;
if (realm) {
  if (targets[4000]) say('D2_GAME_SERVER is not used: with a realm, port 4000 is the realm\'s games.');
  for (const port of [6112, 6113, 4000]) targets[port] = `${realm}:${port}`;
}
const options = {
  proxyPorts: realm ? [6112, 6113] : [],  // d2realm is told each player's address
  limits: { 4000: Number(env('D2_MAX_PER_IP', 8)) },
  fronts: env('D2_TRUSTED_PROXY', '').split(',').map((a) => a.trim()).filter(Boolean),
};

// Who may come in. Closed to the uninvited, everything below the plain page asks for the cookie.
let access;
try { access = accessMode(process.env); } catch (error) { say(error.message); process.exit(1); }
const invited = access.mode === 'invited'
  ? gate(accessDir(), { fronts: options.fronts, log: say }) : null;
// For the link "d2-host invite" prints, which it does on an open server too.
try {
  writeFileSync(join(accessDir(), 'url'), env('D2_URL', `http://localhost:${env('D2_PORT', 8080)}/`));
} catch (error) {
  if (invited) throw error;  // an open server needs no folder for invitations
}
if (invited) {
  options.admit = (req, socket) => {
    const claims = invited.claims(req);
    if (claims) invited.hold(claims, socket);
    return Boolean(claims);
  };
}
// Open only because nobody said otherwise: open to this machine, and to nobody a proxy brings.
let toldOfProxy = false;
function unasked(req) {
  if (invited || access.said || fromHere(req)) return false;
  if (!toldOfProxy) {
    toldOfProxy = true;
    say('refused a request that came through a proxy or under another name than localhost: set D2_ACCESS=invited, or D2_ACCESS=open to let anyone in.');
  }
  return true;
}
if (!invited) options.admit = (req) => !unasked(req);
const invitePage = readFileSync(join(here, 'invite.html'));
const inviteStyle = readFileSync(join(here, 'invite.css'));
const inviteScript = createHash('sha256').update(/<script>([^]*)<\/script>/.exec(invitePage)[1]).digest('base64');
const bridge = existsSync(join(here, 'bridge.mjs')) ? (await import('./bridge.mjs')).bridge : null;
if (!targets[4000]) say('network play is off: no game server is set (D2_GAME_SERVER).');
if (!targets[6112]) say('Battle.net is off: no realm is set (D2_REALM).');
if (!bridge && Object.keys(targets).length) say('network play is off: this package does not yet include the WebSocket transport.');

const config = JSON.stringify({ assets, data: `mpq/${dataVersion}`, archives: [...served.keys()],
  doorArt: `v/${version}/door-art/`,
  wasmBytes: app.get('build/opend2.wasm').body.length,
  backgrounds: app.has('backgrounds/manifest.json') && `v/${version}/backgrounds/` });
const index = Buffer.from(readFileSync(join(here, 'index.html'), 'utf8')
  .replace('<head>', `<head>\n<base href="v/${version}/web/">\n<meta name="d2-config" content="${config.replaceAll('&', '&amp;').replaceAll('"', '&quot;')}">`));

const HEADERS = {
  'Cross-Origin-Opener-Policy': 'same-origin',
  'Cross-Origin-Embedder-Policy': 'require-corp',
  'Cross-Origin-Resource-Policy': 'same-origin',
  'Content-Security-Policy': "default-src 'none'; script-src 'self' 'wasm-unsafe-eval'; worker-src 'self' blob:; "
    + "style-src 'self'; img-src 'self' data: blob:; connect-src 'self'; base-uri 'self'; form-action 'none'; frame-ancestors 'none'",
  'X-Content-Type-Options': 'nosniff',
  'Referrer-Policy': 'no-referrer',
};

function send(req, res, code, type, body, extra = {}) {
  res.writeHead(code, { ...HEADERS, 'Content-Type': type, 'Content-Length': body.length, ...extra });
  res.end(req.method === 'HEAD' ? undefined : body);
}
const text = (req, res, code, message, extra) => send(req, res, code, TYPES.txt, Buffer.from(message), { 'Cache-Control': 'no-store', ...extra });

async function archive(req, res, name) {
  const file = served.get(name.toLowerCase());
  if (!file) return text(req, res, 404, 'not found\n');
  const headers = { ...HEADERS, 'Content-Type': 'application/octet-stream', 'Accept-Ranges': 'bytes',
    'Cache-Control': 'private, max-age=31536000, immutable', ETag: `"${dataVersion}-${file.size.toString(16)}"` };
  let start = 0; let end = file.size - 1; let code = 200;
  const range = /^bytes=(\d+)-(\d*)$/.exec(req.headers.range ?? '');
  if (range && req.method === 'GET') {
    start = Number(range[1]);
    end = Math.min(end, range[2] ? Number(range[2]) : end);
    if (start > end) return text(req, res, 416, '', { 'Content-Range': `bytes */${file.size}` });
    headers['Content-Range'] = `bytes ${start}-${end}/${file.size}`;
    code = 206;
  }
  headers['Content-Length'] = end - start + 1;
  res.writeHead(code, headers);
  if (req.method === 'HEAD') return res.end();
  await pipeline(createReadStream(file.path, { start, end }), res);
}

const plainPage = (req, res, code) => send(req, res, code, TYPES.html, invitePage, { 'Cache-Control': 'no-store',
  'Content-Security-Policy': `default-src 'none'; script-src 'sha256-${inviteScript}'; style-src 'self'; img-src data:; `
    + "connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" });

// A code posted by the plain page; an empty one asks only whether this browser is in already.
async function enter(req, res) {
  // Another site's page must not use up a player's tries from their own browser.
  const { origin, host } = req.headers;
  let ours = origin === undefined;
  try { ours ||= new URL(origin).host === host; } catch { /* "null" */ }
  if (!ours) return text(req, res, 403, 'refused\n', { Connection: 'close' });
  const code = await invited.body(req);
  if (code === null) return text(req, res, 413, 'too long\n', { Connection: 'close' });
  if (!code) return text(req, res, 200, invited.claims(req) ? 'yes' : 'no');
  const answer = invited.redeem(req, code);
  return text(req, res, answer.status, '', answer.cookie && { 'Set-Cookie': answer.cookie });
}

// Answers whether the request has been dealt with: without a cookie only the plain page, its
// style and the code it posts are served. /healthz also answers this machine's own probe.
function refused(req, res, path) {
  if (path === '/invite.css') { send(req, res, 200, TYPES.css, inviteStyle, { 'Cache-Control': 'no-cache' }); return true; }
  if (path === '/invite') { plainPage(req, res, 200); return true; }
  const claims = invited.claims(req);
  if (claims) { invited.hold(claims, res); return false; }
  const probe = path === '/healthz' && /^(::1|(::ffff:)?127\.)/.test(req.socket.remoteAddress ?? '') && !req.headers['x-forwarded-for'];
  if (probe) return false;
  if (path === '/' || path === '/index.html') plainPage(req, res, 401);
  else text(req, res, 401, 'an invitation is needed\n');
  return true;
}

const server = createServer(async (req, res) => {
  let path = '';
  try {
    // Emscripten's fetch file system asks with a doubled slash before an archive's name.
    path = new URL(req.url, 'http://host').pathname.replace(/\/+/g, '/');
    if (invited && req.method === 'POST' && path === '/invite') return await enter(req, res);
    if (req.method !== 'GET' && req.method !== 'HEAD') return text(req, res, 405, 'not allowed\n', { Allow: 'GET, HEAD' });
    if (invited && refused(req, res, path)) return;
    if (unasked(req)) return text(req, res, 403, 'This server is not set up for visitors yet: its host has to choose who gets in (D2_ACCESS).\n');
    // A link made for a closed server, followed to an open one.
    if (path === '/invite') return text(req, res, 302, '', { Location: './' });
    if (path === '/' || path === '/index.html') return send(req, res, 200, TYPES.html, index, { 'Cache-Control': 'no-cache' });
    if (path === '/healthz') return text(req, res, 200, 'ok\n');
    if (path === '/favicon.ico') return send(req, res, 204, TYPES.txt, Buffer.alloc(0));
    if (path.startsWith(`/mpq/${dataVersion}/`)) return await archive(req, res, path.slice(dataVersion.length + 6));
    const entry = path.startsWith(`/v/${version}/`) && app.get(path.slice(version.length + 4));
    if (!entry) return text(req, res, 404, 'not found\n');
    const accept = String(req.headers['accept-encoding'] ?? '');
    const coding = ['br', 'gzip'].find((c) => new RegExp(`\\b${c}\\b`).test(accept));
    return send(req, res, 200, entry.type, coding ? entry[coding] : entry.body, {
      // Behind the gate, no cache that others share may keep it.
      'Cache-Control': `${invited ? 'private' : 'public'}, max-age=31536000, immutable`, Vary: 'Accept-Encoding',
      ...(coding && { 'Content-Encoding': coding }) });
  } catch (error) {
    // A player who leaves in the middle of a read is not the server's trouble.
    // The path only: what somebody puts in a query is theirs.
    if (error.code !== 'ERR_STREAM_PREMATURE_CLOSE') say(`${req.method} ${path}: ${error.message}`);
    if (!res.headersSent) text(req, res, 500, 'server error\n'); else res.destroy();
  }
});
if (bridge && Object.keys(targets).length) bridge(server, targets, (t) => say(`bridge: ${t}`), options);

const listen = env('D2_LISTEN', '127.0.0.1');
const port = Number(env('D2_PORT', 8080));
server.listen(port, listen, () => {
  say(`listening on ${listen}:${port} (build ${version})`);
  const first = 'invite somebody with: selfhost/d2-host invite <name>';
  if (invited) {
    const why = access.said ? '' : ' (D2_ACCESS is not set and the server can be reached from outside this machine)';
    say(`access: invited only${why}. ${invited.count() ? `Invitations: ${invited.count()}.` : `Nobody is invited yet: ${first}`}`);
  } else {
    say(`access: open to anyone who reaches this address${access.said ? '' : ' (this machine only); D2_ACCESS=invited closes it'}.`);
  }
});
for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => process.exit(0));
