// A TCP forwarder that can stop carrying anything without closing anything:
// what a player's lost network looks like to the server. For tests only; loopback only.
import { createConnection, createServer } from 'node:net';

export async function blackhole(toPort) {
  const sockets = [];
  let cut = false;
  const server = createServer((near) => {
    const far = createConnection({ host: '127.0.0.1', port: toPort });
    sockets.push(near, far);
    for (const [from, to] of [[near, far], [far, near]]) {
      from.on('data', (d) => { if (!cut) to.write(d); });
      from.on('end', () => { if (!cut) to.end(); });
      from.on('error', () => { if (!cut) to.destroy(); });
    }
  });
  await new Promise((ok) => server.listen(0, '127.0.0.1', ok));
  return {
    url: `http://127.0.0.1:${server.address().port}/`,
    cut: () => { cut = true; },
    close: () => { server.close(); for (const s of sockets) s.destroy(); },
  };
}
