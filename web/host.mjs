#!/usr/bin/env node
// The server a host runs: the page, the wasm build and the host's own game archives. The
// development server is serve.mjs; this one is settled by the environment.
//
//   D2_DATA         folder with the .mpq files                          /data
//   D2_UPLOADS      "on": that folder is this server's own, and the host    off
//                   adds the files on the admin page. It starts without them
//                   then, telling players that it is being set up. Otherwise it
//                   is only read, and the server does not start without them
//   D2_LISTEN       address to listen on                                127.0.0.1
//   D2_PORT         port                                                8080
//   D2_BUILD        folder with opend2.js and opend2.wasm             ../build-wasm
//   D2_GAME_SERVER  host:port of a game server for network play         off
//   D2_CONTROL      the realm's socket for the admin page (d2realm --admin)  off
//   D2_KEEPER_SOCKET  the keeper's socket, for restart, update and address  off
//                   on the admin page (selfhost/keeper)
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
//   D2_ACCESS_DIR   folder with the invitations, the cookies' key, what  d2-access
//                   the host chose on the admin page, and the saves
//   D2_SAVES        where single-player characters are saved: "server", here and in the player's
//                   browser, or "browser", there only. Unset: "server" with D2_ASSETS=hosted,
//                   "browser" with "own". Here is the folder "saves" in D2_ACCESS_DIR
//                   (saves-store.mjs)
//   D2_STASH        "1": single-player characters have more stash pages and    0
//                   a shared stash, unless the player switches them off
//   D2_AUTO_GOLD    "1": single-player characters pick up the gold they      0
//                   walk over, unless the player switches it off
//   D2_LADDER_ITEMS "1": single-player games have the ladder's runewords,       0
//                   unless the player switches them off
//   D2_PANDEMONIUM  "1": single-player games have the Pandemonium Event,       0
//                   unless the player switches it off
//   D2_IMMUNITY_CHARMS "1": single-player games have the charms that break     0
//                   immunities, unless the player switches them off
//   D2_TERROR_ZONES "0": single-player games have no terror zones, unless      1
//                   the player switches them on
//   D2_USER_HEADER  the request header in which a sign-in in front of the    none
//                   server names the player; read from D2_TRUSTED_PROXY only
//   D2_URL          the address players open, for invitation links       http://localhost:<port>/
//
// D2_ASSETS, D2_ACCESS and D2_SAVES can be changed while the server runs, on its page /admin (admin.mjs);
// settings.mjs says which goes first, the page's choice or the environment.
//
//   --check         only check the game folder
import { createHash } from 'node:crypto';
import { createReadStream, existsSync, mkdirSync, readdirSync, readFileSync, statfsSync, statSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:http';
import { basename, dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { pipeline } from 'node:stream/promises';
import { brotliCompressSync, brotliDecompressSync, constants, gzipSync } from 'node:zlib';
import { accessDir, accessMode, body, fromHere, gate, ourPage } from './access.mjs';
import { maintenance } from './admin-server.mjs';
import { adminPages } from './admin.mjs';
import * as archives from './archives.mjs';
import { plain } from './bridge.mjs';
import { doorArt } from './door-art.mjs';
import { savesPages } from './saves-store.mjs';
import { VALUES, choose, withChoices } from './settings.mjs';
import { warm } from './warm.mjs';

const here = dirname(fileURLToPath(import.meta.url));
const env = (name, fallback) => process.env[name] || fallback;
const say = (text) => console.log(`d2-host: ${text}`);

let settings = withChoices(process.env, accessDir());  // the environment, and what the host chose on the page
const assetsOf = (from) => from.D2_ASSETS || 'hosted';
// A server that gives players the game keeps their characters too, unless its host says otherwise.
const savesOf = (from) => from.D2_SAVES || (assetsOf(from) === 'hosted' ? 'server' : 'browser');
for (const [name, value] of [['D2_ASSETS', assetsOf(settings)], ['D2_SAVES', savesOf(settings)]]) {
  if (VALUES[name].includes(value)) continue;
  say(`${name} is ${VALUES[name].map((v) => `"${v}"`).join(' or ')}, not "${value}"`);
  process.exit(1);
}
const data = resolve(env('D2_DATA', '/data'));
const look = (assets) => archives.checkArchives(data, assets === 'own' ? archives.SERVER_ARCHIVES : undefined);
const uploads = process.env.D2_UPLOADS === 'on' ? {
  dir: data, archives: archives.ARCHIVES, server: archives.SERVER_ARCHIVES, check: archives.checkArchive,
  free: () => { const disk = statfsSync(data); return disk.bavail * disk.bsize; },
} : null;
if (uploads) try { mkdirSync(data, { recursive: true }); } catch { /* the check says what is wrong with it */ }
const checked = look(assetsOf(settings));
for (const w of checked.warnings) say(`note: ${w}`);
if (checked.errors.length) {
  say(`the game folder is not ready (${data} in the server):`);
  for (const e of checked.errors) say(`  - ${e}`);
  if (!uploads) process.exit(1);
  say('add the files on the admin page: players are told that the server is being set up until then.');
} else say(`game folder ready: ${[...checked.files.keys()].join(', ')}`);
if (process.argv.includes('--check')) process.exit(0);
// Whether this server ran before: then its host has set it up (admin-files.mjs).
const existed = existsSync(join(accessDir(), 'key'));

const build = resolve(env('D2_BUILD', join(here, '..', 'build-wasm')));
const TYPES = { html: 'text/html; charset=utf-8', css: 'text/css; charset=utf-8', js: 'text/javascript; charset=utf-8',
  mjs: 'text/javascript; charset=utf-8', wasm: 'application/wasm', json: 'application/json', jpg: 'image/jpeg', png: 'image/png', txt: 'text/plain; charset=utf-8',
  filter: 'text/plain; charset=utf-8' };

// The page's files, held in memory with their compressed forms: "<hash>/<path>" -> file. The page's
// modules, the program and the paintings each have a hash of their own files in their address, so a
// browser keeps them for good and after an update fetches only the group that changed. The modules
// import each other relatively, so they are one group.
// The page's modules are every one that is not the server's or a test's, so a new one needs no list.
const app = new Map();
const SERVER_SIDE = ['access.mjs', 'archives.mjs', 'audio-report.mjs', 'bridge.mjs', 'door-art.mjs', 'drive.mjs', 'host.mjs', 'linktime.mjs',
  'mpq.mjs', 'realm-admin.mjs', 'saves-store.mjs', 'serve.mjs', 'settings.mjs', 'slowlink.mjs', 'stash-stand-in.mjs', 'warm-list.mjs', 'warm.mjs'];
const pageFiles = [...readdirSync(here).filter((f) => /(?<!\.test)\.(mjs|css)$/.test(f) && !SERVER_SIDE.includes(f) && !/^admin[.-]/.test(f)), 'audio-worklet.js'].sort();
const doorFiles = readdirSync(join(here, 'door'), { recursive: true }).filter((f) => /(?<!\.test)\.(mjs|js|wasm)$/.test(f)).sort();
const groups = {
  web: [
    ...pageFiles.map((f) => [`web/${f}`, join(here, f)]),
    ...doorFiles.map((f) => [`web/door/${f}`, join(here, 'door', f)]),
    ...readdirSync(join(here, 'freeres')).filter((f) => f.endsWith('.dc6')).sort().map((f) => [`web/freeres/${f}`, join(here, 'freeres', f)]),
    ...readdirSync(join(here, 'loot')).filter((f) => f.endsWith('.filter')).sort().map((f) => [`web/loot/${f}`, join(here, 'loot', f)]),
  ],
  build: ['opend2.js', 'opend2.wasm'].map((f) => [`build/${f}`, join(build, f)]),
  backgrounds: paintings(),
};
const versions = {};  // group -> its hash
for (const [group, list] of Object.entries(groups)) {
  const digest = createHash('sha256');
  const read = list.map(([path, file]) => {
    const content = readFileSync(file);
    digest.update(path).update(content);
    return { path, file, content };
  });
  versions[group] = digest.digest('hex').slice(0, 16);
  for (const { path, file, content } of read) add(`${versions[group]}/${path}`, content, readyBrotli(file, content));
}
function add(path, content, br) {
  // Quality 9: the higher ones take seconds at every start for a tenth less.
  app.set(path, { body: content, type: TYPES[path.split('.').pop()] ?? 'application/octet-stream',
    br: br ?? brotliCompressSync(content, { params: { [constants.BROTLI_PARAM_QUALITY]: 9, [constants.BROTLI_PARAM_SIZE_HINT]: content.length } }),
    gzip: gzipSync(content, { level: 9 }) });
}
// The package's copy, compressed once at quality 11 (selfhost/pack), if it is this file's: one left
// beside a build made since is not.
function readyBrotli(file, content) {
  try {
    const br = readFileSync(`${file}.br`);
    return brotliDecompressSync(br, { maxOutputLength: content.length }).equals(content) ? br : null;
  } catch { return null; }
}
// Only the pictures the manifest names, and only from its own folder.
function paintings() {
  const folder = process.env.D2_BACKGROUNDS && resolve(process.env.D2_BACKGROUNDS);
  if (!folder || !existsSync(join(folder, 'manifest.json'))) return [];
  const files = Object.values(JSON.parse(readFileSync(join(folder, 'manifest.json'), 'utf8'))).map((entry) => basename(entry.file));
  return ['manifest.json', ...new Set(files)].map((f) => [`backgrounds/${f}`, join(folder, f)]);
}
// Of everything at once, for the log and the admin page.
const version = createHash('sha256').update(Object.values(versions).join()).digest('hex').slice(0, 16);

// The characters saved here. Without a folder to write to they stay in the browsers.
const fronts = env('D2_TRUSTED_PROXY', '').split(',').map((a) => a.trim()).filter(Boolean);
const userHeader = env('D2_USER_HEADER', '').toLowerCase();
function who(req) {
  if (userHeader && fronts.includes(plain(req.socket.remoteAddress))) {
    const name = String(req.headers[userHeader] ?? '').trim().toLowerCase();
    if (name) return name.slice(0, 320);
  }
  return invited?.claims(req)?.name ?? null;
}
let characters = null;
try {
  characters = savesPages({ dir: join(accessDir(), 'saves'), accessDir: accessDir(), fronts, log: say, who, send });
} catch (error) {
  if (savesOf(settings) === 'server') say(`single-player characters are saved in the players' browsers only: there is no folder to keep them in (${error.code ?? error.message}).`);
}
const savesHere = (from) => Boolean(characters) && savesOf(from) === 'server';

// What depends on where the game files come from: the page, and what a browser may read of the
// folder. The archives' address changes when any of them does: a browser must never join old ranges
// to new. files: what checkArchives found. saves: whether the page sends the characters here.
async function offer(assets, files, saves) {
  const served = new Map([...files].filter(([name]) => assets === 'hosted' || name === 'patch_d2.mpq'));
  const hash = (from) => createHash('sha256').update([...from].map(([n, f]) => `${n}:${f.size}:${f.mtimeMs}`).join('|')).digest('hex').slice(0, 16);
  const dataVersion = hash(served);
  let art = false;
  if (assets === 'own') {
    const from = ['patch_d2.mpq', 'd2exp.mpq', 'd2data.mpq'].map((name) => [name, files.get(name)]);
    art = `door-art-${hash(from)}/`;
    if (!app.has(`${art}meta.json`)) for (const [name, content] of await doorArt(from.map(([, f]) => f.path))) add(art + name, content);
  }
  const config = JSON.stringify({ assets, saves, stash: process.env.D2_STASH === '1', ladder: process.env.D2_LADDER_ITEMS === '1',
    pandemonium: process.env.D2_PANDEMONIUM === '1', charms: process.env.D2_IMMUNITY_CHARMS === '1', terror: process.env.D2_TERROR_ZONES !== '0', autoGold: process.env.D2_AUTO_GOLD === '1', data: `mpq/${dataVersion}`, archives: [...served.keys()],
    doorArt: art && `v/${art}`,
    build: `v/${versions.build}/build/`,
    wasmBytes: app.get(`${versions.build}/build/opend2.wasm`).body.length,
    backgrounds: app.has(`${versions.backgrounds}/backgrounds/manifest.json`) && `v/${versions.backgrounds}/backgrounds/` });
  const index = Buffer.from(readFileSync(join(here, 'index.html'), 'utf8')
    .replace('<head>', `<head>\n<base href="v/${versions.web}/web/">\n<meta name="d2-config" content="${config.replaceAll('&', '&amp;').replaceAll('"', '&quot;')}">`)
    // The program's address is its own: from the modules' folder, two up and into its hash.
    .replace('src="../build/opend2.js"', `src="../../${versions.build}/build/opend2.js"`));
  if (assets === 'own') say('players choose their own game files: of the folder only patch_d2.mpq is served.');
  return { assets, saves, files, served, dataVersion, index };
}
// null while the game files are not all here.
let offered = checked.errors.length ? null : await offer(assetsOf(settings), checked.files, savesHere(settings));
// The files of earlier offers a page opened before a change may go on reading: address -> archives.
const addresses = new Map(offered ? [[offered.dataVersion, offered.served]] : []);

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
  fronts,
};

// Who may come in. Closed to the uninvited, everything below the plain page asks for the cookie.
let access;
try { access = accessMode(settings); } catch (error) { say(error.message); process.exit(1); }
const url = env('D2_URL', `http://localhost:${env('D2_PORT', 8080)}/`);
let door = null;  // the invitations
let admin = null;
const closed = maintenance(accessDir(), send);  // the admin page's "closed for maintenance"
try {
  door = gate(accessDir(), { fronts: options.fronts, log: say });
  admin = adminPages({ dir: accessDir(), fronts: options.fronts, log: say, host: { state, apply, refresh, existed, uploads, closed }, send,
    control: env('D2_CONTROL', ''), characters, keeper: env('D2_KEEPER_SOCKET', '') });
  writeFileSync(join(accessDir(), 'url'), url);  // for the links "d2-host invite" and "admin" print
} catch (error) {
  if (access.mode === 'invited') throw error;  // an open server needs no folder for invitations
  say(`no admin page: ${accessDir()} cannot be written (${error.code ?? error.message}).`);
  admin = null;
}
let invited = access.mode === 'invited' ? door : null;
const strangers = new Set();  // connections let in without an invitation
options.admit = (req, socket) => {
  if (!closed.admit(socket)) return false;
  if (!invited) {
    if (unasked(req)) return false;
    strangers.add(socket);
    socket.once('close', () => strangers.delete(socket));
    return true;
  }
  const claims = invited.claims(req);
  if (claims) invited.hold(claims, socket);
  return Boolean(claims);
};

// What the admin page shows.
function state() {
  return { assets: offered?.assets ?? assetsOf(settings), access: access.mode, url, realm: Boolean(process.env.D2_REALM), version,
    // Whether anybody has decided: until then the page asks.
    decided: { assets: Boolean(settings.D2_ASSETS), access: access.said },
    // Where the characters are saved, the host's own word on it if there is one, and what is here.
    saves: (offered?.saves ?? savesHere(settings)) ? 'server' : 'browser', savesSaid: settings.D2_SAVES || null, kept: characters?.kept() ?? null,
    archives: [...offered?.served.keys() ?? []], missing: look('hosted').errors, ready: Boolean(offered) };
}

// Puts what the host chose on the admin page into effect, one change after the other.
let applying = Promise.resolve();
function inTurn(work) {
  const done = applying.then(work);
  applying = done.catch(() => {});
  return done;
}
function put(next) {
  // Files no longer offered are not read again, not even by a page that has them open.
  if (next.assets === 'own') addresses.clear();
  addresses.set(next.dataVersion, next.served);
  offered = next;
}
function apply(changes) {
  return inTurn(async () => {
    const next = { ...settings, ...changes };
    let offer_ = offered;
    if (assetsOf(next) !== offered?.assets) {
      const { files, errors } = look(assetsOf(next));
      // A server still waiting for its files may be told which it waits for.
      if (errors.length && (offered || !uploads)) throw Object.assign(new Error('the game folder is not ready'), { unready: errors });
      offer_ = errors.length ? null : await offer(assetsOf(next), files, savesHere(next));
    } else if (savesHere(next) !== offered.saves) offer_ = await offer(offered.assets, offered.files, savesHere(next));
    choose(accessDir(), changes);
    settings = next;
    if (offer_) put(offer_);
    access = accessMode(settings);
    invited = access.mode === 'invited' ? door : null;
    if (invited) for (const socket of strangers) socket.destroy();
  });
}
// A file was added or replaced. What is new has a new address; a page that reads the old one of
// a replaced file is refused from here on, and has to be loaded again.
function refresh() {
  return inTurn(async () => {
    for (const served of addresses.values()) {
      for (const [name, file] of served) {
        const now = statSync(file.path, { throwIfNoEntry: false });
        if (now?.size !== file.size || now.mtimeMs !== file.mtimeMs) served.delete(name);
      }
    }
    const { files, errors } = look(assetsOf(settings));
    if (errors.length) return;
    const waited = !offered;
    put(await offer(assetsOf(settings), files, savesHere(settings)));
    if (waited) say(`game folder ready: ${[...files.keys()].join(', ')}`);
  });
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
const invitePage = readFileSync(join(here, 'invite.html'));
const inviteStyle = readFileSync(join(here, 'invite.css'));
const inviteScript = createHash('sha256').update(/<script>([^]*)<\/script>/.exec(invitePage)[1]).digest('base64');
const bridge = existsSync(join(here, 'bridge.mjs')) ? (await import('./bridge.mjs')).bridge : null;
if (!targets[4000]) say('network play is off: no game server is set (D2_GAME_SERVER).');
if (!targets[6112]) say('Battle.net is off: no realm is set (D2_REALM).');
if (!bridge && Object.keys(targets).length) say('network play is off: this package does not yet include the WebSocket transport.');

const HEADERS = {
  'Cross-Origin-Opener-Policy': 'same-origin',
  'Cross-Origin-Embedder-Policy': 'require-corp',
  'Cross-Origin-Resource-Policy': 'same-origin',
  'Content-Security-Policy': "default-src 'none'; script-src 'self' 'wasm-unsafe-eval'; worker-src 'self' blob:; "
    + "style-src 'self'; img-src 'self' data: blob:; connect-src 'self'; base-uri 'self'; form-action 'none'; frame-ancestors 'none'",
  'X-Content-Type-Options': 'nosniff',
  'Referrer-Policy': 'no-referrer',
};

function send(req, res, code, type, content, extra = {}) {
  res.writeHead(code, { ...HEADERS, 'Content-Type': type, 'Content-Length': content.length, ...extra });
  res.end(req.method === 'HEAD' ? undefined : content);
}
const text = (req, res, code, message, extra) => send(req, res, code, TYPES.txt, Buffer.from(message), { 'Cache-Control': 'no-store', ...extra });

async function archive(req, res, dataVersion, name) {
  const file = addresses.get(dataVersion)?.get(name.toLowerCase());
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

// What players get while the game files are not all here.
const WAITING = Buffer.from(`<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="robots" content="noindex">
<meta http-equiv="refresh" content="20">
<title>Being set up</title>
<link rel="icon" href="data:,">
<link rel="stylesheet" href="invite.css">
</head>
<body>
<main>
  <h1>This server is being set up</h1>
  <p>Its host has not finished yet. This page looks again by itself.</p>
</main>
</body>
</html>
`);
function waiting(req, res, path) {
  if (path === '/healthz') return text(req, res, 200, 'ok\n');
  if (path === '/invite.css') return send(req, res, 200, TYPES.css, inviteStyle, { 'Cache-Control': 'no-cache' });
  if (path === '/favicon.ico') return send(req, res, 204, TYPES.txt, Buffer.alloc(0));
  return send(req, res, 503, TYPES.html, WAITING, { 'Cache-Control': 'no-store', 'Retry-After': '20' });
}

const plainPage = (req, res, code) => send(req, res, code, TYPES.html, invitePage, { 'Cache-Control': 'no-store',
  'Content-Security-Policy': `default-src 'none'; script-src 'sha256-${inviteScript}'; style-src 'self'; img-src data:; `
    + "connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" });

// A code posted by the plain page; an empty one asks only whether this browser is in already.
async function enter(req, res) {
  if (!ourPage(req)) return text(req, res, 403, 'refused\n', { Connection: 'close' });
  const code = await body(req);
  if (!invited) return text(req, res, 200, 'no');  // opened meanwhile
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
    if (admin && await admin(req, res, path)) return;
    if (closed.answer(req, res, path)) return;
    if (!offered) return waiting(req, res, path);
    if (invited && req.method === 'POST' && path === '/invite') return await enter(req, res);
    const saving = offered.saves && /^\/saves(\/|$)/.test(path);
    if (!saving && req.method !== 'GET' && req.method !== 'HEAD') return text(req, res, 405, 'not allowed\n', { Allow: 'GET, HEAD' });
    if (invited && refused(req, res, path)) return;
    if (unasked(req)) return text(req, res, 403, 'This server is not set up for visitors yet: its host has to choose who gets in (D2_ACCESS).\n');
    if (saving) return await characters.answer(req, res, path);
    // A link made for a closed server, followed to an open one.
    if (path === '/invite') return text(req, res, 302, '', { Location: './' });
    if (path === '/' || path === '/index.html') return send(req, res, 200, TYPES.html, offered.index, { 'Cache-Control': 'no-cache' });
    if (path === '/healthz') return text(req, res, 200, 'ok\n');
    if (path === '/favicon.ico') return send(req, res, 204, TYPES.txt, Buffer.alloc(0));
    const wanted = /^\/mpq\/([^/]+)\/(.+)$/.exec(path);
    if (wanted?.[2] === 'warm.json') return await warm(req, res, offered.assets === 'hosted' && addresses.get(wanted[1]), HEADERS);
    if (wanted) return await archive(req, res, wanted[1], wanted[2]);
    const entry = path.startsWith('/v/') && app.get(path.slice(3));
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
  say((offered?.saves ?? savesHere(settings)) ? 'single-player characters are saved here and in the players\' browsers.' : 'single-player characters are saved in the players\' browsers only.');
  if (admin) say('change who gets in and where the game files come from: selfhost/d2-host admin prints the link of your admin page.');
});
for (const signal of ['SIGINT', 'SIGTERM']) process.on(signal, () => process.exit(0));
