#!/usr/bin/env node
// Serves the browser build on this machine only.
//
//   node web/serve.mjs --mpq <folder with the .mpq files> [--port 8114] [--build build-wasm] [--out <folder>]
//     [--game <host:port>] [--delay <ms>] [--backgrounds <folder>]
//
//   /web/    the page            /build/  opend2.js and opend2.wasm
//   /mpq/    the archives, by byte ranges (names matched without case)
//   /out/    with --out: files a test page PUTs, and scripts it reads back
//   /backgrounds/  with --backgrounds: manifest.json and the paintings that continue the menus' sides
//   /door-art/  the pictures of the page where players choose their files (/web/?door)
//   /net/4000  with --game: a WebSocket joined to that game server (web/bridge.mjs)
import { bridge } from './bridge.mjs';
import { doorArt } from './door-art.mjs';
import { createServer } from 'node:http';
import { createReadStream, createWriteStream, readdirSync, statSync } from 'node:fs';
import { basename, dirname, extname, join, normalize, resolve, sep } from 'node:path';
import { fileURLToPath } from 'node:url';
import { pipeline } from 'node:stream/promises';

const here = dirname(fileURLToPath(import.meta.url));
const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : fallback; };
const mpq = option('mpq');
if (!mpq) { console.error('serve: --mpq <folder> is required'); process.exit(2); }
const out = option('out');
const delay = Number(option('delay', 0));  // ms added to every archive request
const backgrounds = option('backgrounds');
let art;  // made when first asked for
const roots = { web: here, ...(backgrounds && { backgrounds: resolve(backgrounds) }), build: resolve(here, '..', option('build', 'build-wasm')), mpq: resolve(mpq), ...(out && { out: resolve(out) }) };
const types = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.mjs': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css; charset=utf-8','.txt': 'text/plain; charset=utf-8' };

function find(root, path) {
  const file = normalize(join(roots[root], path));
  // The separator: a folder whose name merely starts with the root's is outside it.
  if (file !== roots[root] && !file.startsWith(roots[root] + sep)) return null;
  if (root !== 'mpq') return file;
  const name = basename(file).toLowerCase();
  const real = readdirSync(roots.mpq).find((f) => f.toLowerCase() === name);
  return real && name.endsWith('.mpq') ? join(roots.mpq, real) : null;
}

const server = createServer(async (req, res) => {
  const headers = {
    'Cross-Origin-Opener-Policy': 'same-origin', 'Cross-Origin-Embedder-Policy': 'require-corp',
    'Cross-Origin-Resource-Policy': 'same-origin', 'Cache-Control': 'no-store',
  };
  const send = (code, text = '') => { res.writeHead(code, headers); res.end(text); };
  try {
    // Another site can point its own name at 127.0.0.1 (DNS rebinding) and read as if it were this page.
    if (!/^(localhost|127\.0\.0\.1|\[::1\])(:\d+)?$/i.test(req.headers.host ?? '')) return send(403);
    const path =decodeURIComponent(new URL(req.url, 'http://localhost').pathname).replace(/\/+/g, '/');
    if (path === '/') { res.writeHead(302, { ...headers, Location: '/web/' }); return res.end(); }
    if (path === '/favicon.ico') return send(204);
    if (path === '/backgrounds/manifest.json' && !backgrounds) return send(200, '{}');
    if (path.startsWith('/door-art/')) {
      const body = (await (art ??= doorArt(['patch_d2.mpq', 'd2exp.mpq', 'd2data.mpq'].map((f) => find('mpq', f))))).get(path.slice(10));
      return send(body ? 200 : 404, body);
    }
    const [, root, rest] = /^\/(\w+)\/(.*)$/.exec(path) ?? [];
    const file = roots[root] && find(root, rest || 'index.html');
    if (!file) return send(404);
    if (root === 'mpq' && delay) await new Promise((r) => { setTimeout(r, delay); });  // a slow link, for tests
    if (req.method === 'PUT') {
      if (root !== 'out') return send(405);
      await pipeline(req, createWriteStream(file));
      return send(204);
    }
    if (req.method !== 'GET' && req.method !== 'HEAD') return send(405);
    let info;
    try { info = statSync(file); } catch { return send(404); }
    if (!info.isFile()) return send(404);
    headers['Content-Type'] = types[extname(file)] ?? 'application/octet-stream';
    headers['Accept-Ranges'] = 'bytes';
    let start = 0; let end = info.size - 1; let code = 200;
    const range = /^bytes=(\d+)-(\d*)$/.exec(req.headers.range ?? '');
    if (range && req.method === 'GET') {
      start = Number(range[1]);
      end = Math.min(end, range[2] ? Number(range[2]) : end);
      if (start > end) { headers['Content-Range'] = `bytes */${info.size}`; return send(416); }
      headers['Content-Range'] = `bytes ${start}-${end}/${info.size}`;
      code = 206;
    }
    headers['Content-Length'] = info.size === 0 ? 0 : end - start + 1;
    res.writeHead(code, headers);
    if (req.method === 'HEAD' || info.size === 0) return res.end();
    await pipeline(createReadStream(file, { start, end }), res);
  } catch (error) {
    if (!res.headersSent) send(500, String(error.message)); else res.destroy();
  }
});
if (option('game')) bridge(server, { 4000: option('game') }, (text) => console.log(`bridge: ${text}`));
const port = Number(option('port', 8114));
server.listen(port, '127.0.0.1', () => console.log(`http://localhost:${port}/web/`));
