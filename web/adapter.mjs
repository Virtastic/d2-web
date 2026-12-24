// The graphics adapter, asked for more than once: a browser whose GPU process has only just started
// may answer the first request with none and the next one with the card.
const TRIES = 6;

export async function findAdapter(gpu = navigator.gpu, wait = (ms) => new Promise((r) => { setTimeout(r, ms); })) {
  if (!gpu) return null;
  for (let i = 1; ; i++) {
    const adapter = await gpu.requestAdapter({ powerPreference: 'high-performance' });
    if (adapter || i === TRIES) return adapter;
    await wait(250 * i);  // 3.75 s in all
  }
}

export const NO_ADAPTER = 'This browser gave the game no graphics adapter. Turn hardware acceleration on, update the graphics driver, or use a current Chrome, Edge or Firefox.';
