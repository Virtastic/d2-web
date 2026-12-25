// The WebSocket-to-TCP bridge the browser build connects through: the payload bytes of one
// WebSocket are one TCP connection's, both ways, as they are. It reads and changes none of them.
// Where asked to, it puts one line of its own before them, naming the player's address.
//
// A request for /net/<port> goes to the one target configured for that port; there is no way
// to ask it for any other address.
import { createHash } from 'node:crypto';
import { createConnection, isIP } from 'node:net';

const GUID = '258EAFA5-E914-47DA-95CA-C5AB0DC85B11';
const MAX_MESSAGE = 1 << 16;
const STALL_MS = 15000;
// A browser whose network is gone says nothing, and nothing closes: without a question of our own
// the realm would hold its account until its idle limit (15 minutes). So each browser is pinged,
// the WebSocket's own ping, which the browser answers by itself whatever its page is doing; one
// that has sent nothing for DEAD_MS is gone, and its TCP connection is closed as for a browser
// that left. Ending the silent one is preferred to letting a new logon push an old one out: it
// needs no password to be trusted to kick anyone, and it frees the chat logon, the realm
// connection and the seat in a game by the ordinary leave, which saves the character first.
// Four pings in a row have to stay unanswered: a network that is away for some ten seconds, as one
// that changes its access point, still finds its game.
const PING_MS = 5000;
const DEAD_MS = 20000;

function frame(payload, opcode = 0x2) {
  const n = payload.length;
  let head;
  if (n < 126) head = Buffer.from([0x80 | opcode, n]);
  else if (n < 0x10000) { head = Buffer.from([0x80 | opcode, 126, n >> 8, n & 0xff]); }
  else { head = Buffer.alloc(10); head[0] = 0x80 | opcode; head[1] = 127; head.writeBigUInt64BE(BigInt(n), 2); }
  return Buffer.concat([head, payload]);
}

// Client frames out of a stream that splits and joins them as it likes. A browser's are always
// masked; an unmasked or oversized one throws, before its payload is waited for.
function parser() {
  let buf = Buffer.alloc(0);
  return (chunk) => {
    buf = Buffer.concat([buf, chunk]);
    const frames = [];
    for (;;) {
      if (buf.length < 2) break;
      const opcode = buf[0] & 0x0f;
      let n = buf[1] & 0x7f; let at = 2;
      if (!(buf[1] & 0x80)) throw new Error('unmasked frame');
      if (n === 126) { if (buf.length < 4) break; n = buf.readUInt16BE(2); at = 4; }
      else if (n === 127) { if (buf.length < 10) break; n = Number(buf.readBigUInt64BE(2)); at = 10; }
      if (n > MAX_MESSAGE) throw new Error('oversized frame');
      if (buf.length < at + 4 + n) break;
      const data = Buffer.from(buf.subarray(at + 4, at + 4 + n));
      for (let i = 0; i < n; i++) data[i] ^= buf[at + (i & 3)];
      buf = buf.subarray(at + 4 + n);
      frames.push({ opcode, data });
    }
    return frames;
  };
}

// A page of another site must not reach the game server through this one. A request with no
// Origin is not a browser's; "null" and anything else that is not an address are refused.
function foreign(origin, host) {
  if (origin === undefined) return false;
  try { return new URL(origin).host !== host; } catch { return true; }
}

export const plain = (address) => String(address ?? '').replace(/^::ffff:(?=\d+\.)/, '');

// The player's address. Behind a TLS proxy named in `fronts` it is the last entry of
// X-Forwarded-For, the one that proxy wrote; from anyone else the header is not read.
export function playerAddress(req, fronts) {
  const peer = plain(req.socket.remoteAddress);
  if (!fronts.includes(peer)) return peer;
  const said = plain(String(req.headers['x-forwarded-for'] ?? '').split(',').pop().trim());
  return isIP(said) ? said : peer;
}

// Whom a limit counts: an IPv4 address, or the /64 a player has of IPv6 (d2realm's Guesser).
export function network(address) {
  if (isIP(address) !== 6) return address;
  const [head, tail] = address.split('::').map((s) => (s ? s.split(':') : []));
  const groups = tail ? [...head, ...Array(Math.max(0, 8 - head.length - tail.length)).fill('0'), ...tail] : head;
  return `${groups.slice(0, 4).map((g) => parseInt(g, 16).toString(16)).join(':')}/64`;
}

// The PROXY protocol's version 1 line: it tells the service whose connection this is.
function proxyLine(from, fromPort, tcp) {
  const v6 = isIP(from) === 6;
  const to = v6 ? '::1' : (isIP(plain(tcp.remoteAddress)) === 4 ? plain(tcp.remoteAddress) : '0.0.0.0');
  return `PROXY ${v6 ? 'TCP6' : 'TCP4'} ${from} ${to} ${fromPort || 0} ${tcp.remotePort}\r\n`;
}

// targets: { <port the game asks for>: '<host>:<port>' }. stallMs: how long either side may
// take nothing of what waits for it before the connection is closed. proxyPorts: the ports
// whose service is told the player's address by a PROXY line before the game's first byte.
// limits: { <port>: connections one address may hold at once }. fronts: see playerAddress.
// admit(req, socket): false refuses the upgrade; true may keep the socket to close it later.
// refusalMs: a refusal is logged when it is first seen from an address, then at most once in
// this time with a count of the rest, so a flood cannot fill the disk.
export function bridge(server, targets, log = () => {}, { stallMs = STALL_MS, proxyPorts = [], limits = {}, fronts = [], pingMs = PING_MS, deadMs = DEAD_MS, refusalMs = 60000, admit = () => true } = {}) {
  const held = new Map();  // '<port> <address>' -> its open connections
  const refusals = new Map();  // the line -> how many more since it was last written
  const refuse = (who, why) => {
    let line = `refused ${who}: ${why}`;
    if (!refusals.has(line) && refusals.size >= 1000) line = `refused other addresses: ${why}`;
    if (refusals.has(line)) refusals.set(line, refusals.get(line) + 1);
    else { refusals.set(line, 0); log(line); }
  };
  setInterval(() => {
    for (const [line, more] of refusals) {
      if (!more) { refusals.delete(line); continue; }
      log(`${line}, ${more} more since the last line`);
      refusals.set(line, 0);
    }
  }, refusalMs).unref();
  server.on('upgrade', (req, socket, early) => {
    socket.on('error', () => socket.destroy());  // first: a peer may reset at any point
    // Ends the socket, and destroys it if the peer does not take the end.
    const finish = (last) => {
      if (socket.destroyed || socket.writableEnded) return;
      socket.end(last);
      const cut = setTimeout(() => socket.destroy(), stallMs);
      socket.once('close', () => clearTimeout(cut));
    };
    if (!admit(req, socket)) {
      socket.resume();
      finish('HTTP/1.1 401 Unauthorized\r\nConnection: close\r\nContent-Length: 0\r\n\r\n');
      return;
    }
    const port = /^\/net\/(\d+)$/.exec(req.url ?? '')?.[1];
    const key = req.headers['sec-websocket-key'];
    const target = port && Object.hasOwn(targets, port) ? targets[port] : null;
    if (!target || !key || foreign(req.headers.origin, req.headers.host)) {
      refuse(playerAddress(req, fronts), 'not a game connection');
      socket.resume();
      finish('HTTP/1.1 404 Not Found\r\nConnection: close\r\nContent-Length: 0\r\n\r\n');
      return;
    }
    const from = playerAddress(req, fronts);
    const counted = `${port} ${network(from)}`;
    if (Object.hasOwn(limits, port)) {
      if ((held.get(counted) ?? 0) >= limits[port]) {
        refuse(from, `too many connections to port ${port}`);
        socket.resume();
        finish('HTTP/1.1 429 Too Many Requests\r\nConnection: close\r\nContent-Length: 0\r\n\r\n');
        return;
      }
      held.set(counted, (held.get(counted) ?? 0) + 1);
      socket.once('close', () => { if (held.get(counted) > 1) held.set(counted, held.get(counted) - 1); else held.delete(counted); });
    }
    const at = target.lastIndexOf(':');
    const tcp = createConnection({ host: target.slice(0, at), port: Number(target.slice(at + 1)) });
    tcp.on('error', (e) => { log(`/net/${port}: ${e.message}`); socket.destroy(); });
    socket.on('close', () => tcp.destroy());
    socket.setNoDelay(true);
    tcp.setNoDelay(true);

    // Backpressure: what one side does not take stops the reading of the other.
    const stalls = new Map();  // the side written to -> its timer
    const write = (to, from, bytes) => {
      if (to.destroyed || to.writableEnded || to.write(bytes) || stalls.has(to)) return;
      from.pause();
      const resume = () => { clearTimeout(stalls.get(to)); stalls.delete(to); from.resume(); };
      stalls.set(to, setTimeout(() => {
        log(`/net/${port}: stalled, closed`);
        socket.destroy();
        tcp.destroy();
      }, stallMs));
      to.once('drain', resume);
      to.once('close', resume);
    };
    const close = () => {
      finish(frame(Buffer.alloc(0), 0x8));
      tcp.end();
    };

    // The handshake waits for the TCP connect, so a refused one is the game's refused connect.
    tcp.once('connect', () => {
      if (socket.destroyed) return;
      const accept = createHash('sha1').update(key + GUID).digest('base64');
      socket.write(`HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: ${accept}\r\n\r\n`);
      log(`/net/${port} -> ${target} for ${from}`);
      if (proxyPorts.includes(Number(port))) tcp.write(proxyLine(from, req.socket.remotePort, tcp));
      const parse = parser();
      let heard = Date.now();
      const pinging = setInterval(() => {
        if (socket.destroyed || socket.writableEnded) return;
        // While we are not reading the browser (backpressure), its silence says nothing.
        if (socket.isPaused()) heard = Date.now();
        if (Date.now() - heard > deadMs) {
          log(`/net/${port}: no answer from ${from}, closed`);
          socket.destroy();
          tcp.destroy();
          return;
        }
        socket.write(frame(Buffer.alloc(0), 0x9));
      }, pingMs);
      socket.once('close', () => clearInterval(pinging));
      const take = (chunk) => {
        heard = Date.now();
        let frames;
        try { frames = parse(chunk); } catch (e) { refuse(from, e.message); socket.destroy(); return; }
        for (const f of frames) {
          if (f.opcode === 0x8) close();
          else if (f.opcode === 0x9) write(socket, socket, frame(f.data, 0xa));
          else if (f.opcode <= 0x2) write(tcp, socket, f.data);  // a message's fragments are just more bytes
        }
      };
      if (early.length) take(early);
      socket.on('data', take);
      tcp.on('data', (data) => write(socket, tcp, frame(data)));
    });
    tcp.on('close', close);
    socket.on('end', close);
  });
}
