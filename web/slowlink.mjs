#!/usr/bin/env node
// A slow link on this machine, for measurements: a TCP proxy that holds every byte for half a
// round trip each way and lets the server's bytes through at the link's rate, shared by all
// connections. It limits the workers' requests too, which the browser's own network emulation
// does not promise. --jitter holds each chunk up to that much longer, the order kept. Not
// modelled: TCP's slow start, loss and TLS.
//
//   node web/slowlink.mjs --to <port> [--port 8140] [--rtt 50] [--mbit 50] [--jitter 0]
import { connect, createServer } from 'node:net';
import { fileURLToPath } from 'node:url';

const SLICE = 16 * 1024;
const HIGH = 256 * 1024;  // bytes on their way down a connection before its server is paused

// rtt in ms, mbit of 0 for no limit. onRequest(method, path, range) sees each request line;
// onBytes(n) the server's bytes as they arrive at the browser.
export async function startLink({ to, port = 0, rtt = 0, mbit = 0, jitter = 0, onRequest, onBytes }) {
  const perMs = mbit * 1000 / 8;  // bytes a millisecond
  let free = 0;  // when the link has sent all it was given
  const sockets = new Set();
  const server = createServer((down) => {
    const up = connect(to, '127.0.0.1');
    for (const s of [down, up]) { sockets.add(s); s.setNoDelay(true); s.on('close', () => sockets.delete(s)); }
    // Each direction's chunks leave in order, so one timer chain a direction keeps them so.
    const lane = (out) => {
      const queue = [];
      let timer = null;
      const run = () => {
        timer = null;
        const now = performance.now();
        while (queue.length && queue[0].at <= now + 0.5) queue.shift().send();
        if (queue.length) timer = setTimeout(run, queue[0].at - now);
        else if (out.ending) out.end();
      };
      return (at, send) => {
        queue.push({ at, send });
        timer ??= setTimeout(run, Math.max(0, at - performance.now()));
      };
    };
    const toServer = lane(up);
    const toBrowser = lane(down);
    let head = '';
    down.on('data', (chunk) => {
      if (onRequest) {
        head += chunk.toString('latin1');
        for (let end; (end = head.indexOf('\r\n\r\n')) >= 0;) {
          const request = head.slice(0, end); head = head.slice(end + 4);
          const [method, path] = request.split(' ', 2);
          onRequest(method, path, /\nrange:\s*bytes=(\S+)/i.exec(request)?.[1] ?? '');
        }
      }
      if (!rtt) { up.write(chunk); return; }
      toServer(performance.now() + rtt / 2 + Math.random() * jitter, () => up.write(chunk));
    });
    let held = 0;
    up.on('data', (chunk) => {
      if (!rtt && !mbit) { onBytes?.(chunk.length); down.write(chunk); return; }
      for (let i = 0; i < chunk.length; i += SLICE) {
        const piece = chunk.subarray(i, i + SLICE);
        const now = performance.now();
        free = Math.max(free, now) + (perMs ? piece.length / perMs : 0);
        held += piece.length;
        toBrowser(free + rtt / 2 + Math.random() * jitter, () => {
          held -= piece.length;
          onBytes?.(piece.length);
          down.write(piece);
          if (held < HIGH) up.resume();
        });
      }
      if (held >= HIGH) up.pause();
    });
    up.on('end', () => { down.ending = true; toBrowser(performance.now() + rtt / 2, () => {}); });
    down.on('end', () => up.end());
    up.on('error', () => down.destroy());
    down.on('error', () => up.destroy());
    down.on('close', () => up.destroy());
  });
  await new Promise((ok) => { server.listen(port, '127.0.0.1', ok); });
  return {
    port: server.address().port,
    close() { server.close(); for (const s of sockets) s.destroy(); },
  };
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : fallback; };
  const link = await startLink({ to: Number(option('to')), port: Number(option('port', 8140)),
    rtt: Number(option('rtt', 50)), mbit: Number(option('mbit', 50)), jitter: Number(option('jitter', 0)) });
  console.log(`http://localhost:${link.port}/`);
}
