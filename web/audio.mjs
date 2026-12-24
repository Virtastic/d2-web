// The page's end of the sound: an audio context, started by the first click or key, and the
// worklet that drains the game's ring. The page's thread only sets this up; no sample passes it.
const RATE = 22050;  // the game's mix rate: the browser converts to the device's

export function createAudio() {
  let context;
  try { context = new AudioContext({ sampleRate: RATE, latencyHint: 'interactive' }); }
  catch { context = new AudioContext(); }  // the worklet converts instead
  const module = context.audioWorklet.addModule(new URL('audio-worklet.js', import.meta.url));
  const gestures = ['pointerdown', 'pointerup', 'keydown', 'touchend'];
  const resume = () => { if (context.state !== 'running') context.resume(); };
  for (const type of gestures) window.addEventListener(type, resume, { capture: true });
  resume();  // where the browser lets a page play at once

  let words = null; let lead = 0;  // ms the pictures are shown early (video-sync.mjs)
  // A video waits its picture on its sound as it is heard, so the game is told how long the output
  // takes; browsers change their estimate as they play.
  const latency = () => (context.outputLatency || context.baseLatency || 0);
  const tell = () => {
    if (!words) return;
    Atomics.store(words, 4, context.state === 'running' ? 1 : 0);
    // Signed: negative when the pictures lead by more than the output takes.
    Atomics.store(words, 6, Math.round(latency() * 1e6 - lead * 1e3));
  };
  setInterval(tell, 500);
  context.addEventListener('statechange', tell);

  return {
    context,
    underruns: () => (words ? Atomics.load(words, 5) : 0),
    setVideoLead(ms) { lead = ms; tell(); },
    // How much of a video's sound has been heard, in ms; null with none playing.
    videoHeardMs() {
      const rate = words ? Atomics.load(words, 7) >>> 0 : 0;
      if (!rate || context.state !== 'running') return null;
      return (Atomics.load(words, 9) >>> 0) * 1000 / rate - latency() * 1000;
    },
    // memory is the game's shared memory, address the ring in it. Its static address stays put
    // when the memory grows.
    async attach(memory, address) {
      await module;
      words = new Int32Array(memory.buffer, address, 16);
      const node = new AudioWorkletNode(context, 'd2audio', {
        numberOfInputs: 0, outputChannelCount: [2], processorOptions: { memory: memory.buffer, address },
      });
      node.connect(context.destination);
      tell();
    },
  };
}
