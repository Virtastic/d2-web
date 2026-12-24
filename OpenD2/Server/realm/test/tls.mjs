// The server behind a TLS proxy: a small one of the test's own on loopback,
// with a certificate made for the run, which writes X-Forwarded-For as Caddy does (what the
// client sent, then the address it saw). Start the server with D2_TRUSTED_PROXY=<the address it
// sees this machine as> D2_ACCESS=open first (a trusted proxy closes the server otherwise). Checked: the page is cross-origin isolated and plays over wss;
// the player's address reaches the realm and both limits by address; a forged header from a
// peer that is not the proxy is not believed.
//
//   D2_REALM_URL=... D2_STACK=... D2_OUT=... node tls.mjs
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import { request } from 'node:http';
import { createServer, request as secureRequest } from 'node:https';
import { connect } from 'node:net';
import { join } from 'node:path';
import { OUT, Player, STACK, URL_, realmLog, realmSays, run, say, sleep, webLog } from './player.mjs';
import { createGame, inGame, makeAccount, makeCharacter, toBattleNet } from './menus.mjs';

const tag = [...Array(4)].map(() => 'abcdefghij'[Math.floor(Math.random() * 10)]).join('');
const port = Number(new URL(URL_).port);
// The address this proxy says it saw: each "player" of the test has its own, by header.
const SEEN = '203.0.113.7';

execFileSync('openssl', ['req', '-x509', '-newkey', 'rsa:2048', '-nodes', '-days', '1', '-subj', '/CN=localhost',
  '-keyout', join(OUT, 'key.pem'), '-out', join(OUT, 'cert.pem')], { stdio: 'ignore' });

const forwarded = (headers) => ({ ...headers,
  'x-forwarded-for': [headers['x-forwarded-for'], headers['x-test-address'] ?? SEEN].filter(Boolean).join(', ') });
const to = (req) => ({ host: '127.0.0.1', port, path: req.url, method: req.method, headers: forwarded(req.headers) });

const proxy = createServer({ key: readFileSync(join(OUT, 'key.pem')), cert: readFileSync(join(OUT, 'cert.pem')) }, (req, res) => {
  const out = request(to(req), (answer) => { res.writeHead(answer.statusCode, answer.headers); answer.pipe(res); });
  out.on('error', () => res.destroy());
  req.pipe(out);
});
const open = new Set();
proxy.on('upgrade', (req, socket, early) => {
  const far = connect(port, '127.0.0.1');
  open.add(far);
  far.on('error', () => socket.destroy());
  socket.on('error', () => far.destroy());
  socket.on('close', () => far.destroy());
  far.on('close', () => socket.destroy());
  const head = Object.entries(forwarded(req.headers)).map(([k, v]) => `${k}: ${v}\r\n`).join('');
  far.write(`${req.method} ${req.url} HTTP/1.1\r\n${head}\r\n`);
  far.write(early);
  socket.pipe(far);
  far.pipe(socket);
});
await new Promise((ok) => proxy.listen(0, '127.0.0.1', ok));
const secure = proxy.address().port;

// A WebSocket upgrade through the proxy, from the address given, saying the protocol byte and a
// keepalive to the realm, which logs a connection only from its first whole frame: the status
// line's code, and the socket to hold.
function upgrade(path, address, headers = {}) {
  return new Promise((ok, bad) => {
    const req = secureRequest({ host: '127.0.0.1', port: secure, path, rejectUnauthorized: false, headers: {
      Connection: 'Upgrade', Upgrade: 'websocket', 'Sec-WebSocket-Version': '13',
      'Sec-WebSocket-Key': 'dGhlIHNhbXBsZSBub25jZQ==', 'x-test-address': address, ...headers } });
    req.on('upgrade', (res, socket) => {
      socket.on('error', () => {});
      socket.write(Buffer.from([0x82, 0x85, 0, 0, 0, 0, 1, 0xff, 0, 4, 0]));
      ok({ code: res.statusCode, socket });
    });
    req.on('response', (res) => { res.resume(); ok({ code: res.statusCode }); });
    req.on('error', bad);
    req.end();
  });
}

await run('tls', async () => {
  const p = new Player('secure', { url: `https://127.0.0.1:${secure}/` });
  const from = realmLog().length;
  await p.start();
  const page = await p.page.evaluate('({ isolated: crossOriginIsolated, secure: isSecureContext, protocol: location.protocol })');
  say(`page: ${JSON.stringify(page)}`);
  if (!page.isolated || page.protocol !== 'https:') throw new Error('the page is not isolated through the proxy');
  await toBattleNet(p);
  await makeAccount(p, `tls${tag}`, `pw-${tag}-${Math.floor(Math.random() * 1e9)}`);
  await makeCharacter(p, `Tls${tag}`);
  await createGame(p, `s${tag}`);
  await inGame(p);
  await realmSays(new RegExp(` ${SEEN} connected to `), { from });
  say(`played over wss; the realm was told ${SEEN}`);
  await p.close();

  // A header the client made up: the proxy adds what it saw after it, and only that is read.
  let mark = realmLog().length;
  const forged = await upgrade('/net/6112', '198.51.100.20', { 'x-forwarded-for': '192.0.2.99' });
  await realmSays(/ 198\.51\.100\.20 connected to /, { from: mark, secs: 10 });
  forged.socket.destroy();

  // The realm's eight connections by address: the ninth from one is refused, another gets in.
  mark = realmLog().length;
  const held = [];
  for (let i = 0; i < 9; i++) held.push(await upgrade('/net/6112', '198.51.100.30'));
  await realmSays(/198\.51\.100\.30 refused: too many connections/, { from: mark, secs: 10 });
  const other = await upgrade('/net/6112', '198.51.100.31');
  await realmSays(/ 198\.51\.100\.31 connected to /, { from: mark, secs: 10 });
  const counted = realmLog().slice(mark).split('\n').filter((l) => / 198\.51\.100\.30 connected to /.test(l)).length;
  say(`realm: ${counted} connections from one address let in, the next refused, another address let in`);
  if (counted !== 8) throw new Error(`${counted} connections let in, not 8`);
  for (const h of [...held, other]) h.socket?.destroy();

  // A peer that is not the proxy: a container beside the server, with a forged header.
  mark = realmLog().length;
  const beside = webLog().length;
  execFileSync('docker', ['run', '--rm', '--network', `${STACK}_default`, '--entrypoint', 'node', `${STACK}:local`, '-e',
    `const s=require('net').connect(8080,'web',()=>s.write('GET /net/6112 HTTP/1.1\\r\\nHost: web\\r\\nConnection: Upgrade\\r\\nUpgrade: websocket\\r\\nSec-WebSocket-Key: dGhlIHNhbXBsZSBub25jZQ==\\r\\nX-Forwarded-For: 192.0.2.66\\r\\n\\r\\n'));`
    + `s.once('data',()=>{s.write(Buffer.from([0x82,0x85,0,0,0,0,1,0xff,0,4,0]));setTimeout(()=>process.exit(0),1000)})`], { timeout: 60000 });
  await sleep(1000);
  const told = webLog().slice(beside).split('\n').find((l) => /\/net\/6112 ->/.test(l));
  say(`a stranger's forged header: ${told}`);
  if (!told || told.includes('192.0.2.66') || realmLog().slice(mark).includes('192.0.2.66')) throw new Error('a forged X-Forwarded-For was believed');
  for (const s of open) s.destroy();
  proxy.close();
});
