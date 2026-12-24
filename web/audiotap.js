// Injected by drive.mjs --audio before the page's own scripts: records everything connected to an
// AudioContext's destination, on the audio thread, so what is kept is what would be heard, and
// notes the context's frame at each line the game prints. d2audio.put() uploads both to /out/.
(() => {
  const tap = window.d2audio = { rate: 0, blocks: [], events: [], latency: null, states: [] };
  const RealContext = window.AudioContext;
  const connect = AudioNode.prototype.connect;
  const buses = new Map();
  let first = null;
  const source = `registerProcessor('d2tap', class extends AudioWorkletProcessor {
    constructor() { super(); this.n = 0; this.b = new Int16Array(4096); this.at = 0; }
    process(inputs) {
      if (this.n === 0) this.at = currentFrame;
      const [l, r] = [inputs[0][0], inputs[0][1] ?? inputs[0][0]];
      for (let i = 0; i < 128; i++) {
        this.b[this.n++] = l ? Math.max(-32768, Math.min(32767, Math.round(l[i] * 32767))) : 0;
        this.b[this.n++] = r ? Math.max(-32768, Math.min(32767, Math.round(r[i] * 32767))) : 0;
      }
      if (this.n === this.b.length) { this.port.postMessage({ at: this.at, b: this.b }); this.n = 0; }
      return true;
    }
  });`;

  function bus(context) {
    let node = buses.get(context);
    if (node) return node;
    node = context.createGain();
    buses.set(context, node);
    first ??= context;
    tap.rate = context.sampleRate;
    connect.call(node, context.destination);
    context.audioWorklet.addModule(URL.createObjectURL(new Blob([source], { type: 'text/javascript' }))).then(() => {
      const recorder = new AudioWorkletNode(context, 'd2tap', { channelCount: 2, channelCountMode: 'explicit', outputChannelCount: [2] });
      recorder.port.onmessage = ({ data }) => tap.blocks.push(data);
      connect.call(node, recorder);
      connect.call(recorder, context.destination);  // silent: the processor writes no output
    });
    return node;
  }

  AudioNode.prototype.connect = function (to, ...rest) {
    if (to instanceof AudioDestinationNode && to.context instanceof RealContext) return connect.call(this, bus(to.context), ...rest);
    return connect.call(this, to, ...rest);
  };

  const file = (samples, rate) => {
    const view = new DataView(new ArrayBuffer(44 + samples.length * 2));
    const text = (at, s) => { for (let i = 0; i < s.length; i++) view.setUint8(at + i, s.charCodeAt(i)); };
    text(0, 'RIFF'); view.setUint32(4, view.byteLength - 8, true); text(8, 'WAVEfmt '); view.setUint32(16, 16, true);
    view.setUint16(20, 1, true); view.setUint16(22, 2, true); view.setUint32(24, rate, true); view.setUint32(28, rate * 4, true);
    view.setUint16(32, 4, true); view.setUint16(34, 16, true); text(36, 'data'); view.setUint32(40, samples.length * 2, true);
    new Int16Array(view.buffer, 44).set(samples);
    return view.buffer;
  };

  for (const name of ['log', 'info']) {
    const write = console[name].bind(console);
    console[name] = (...args) => {
      const line = String(args[0]);
      if (/script \d+ ms|^dsound:/.test(line.replace('Win32Posix: ', ''))) {
        tap.events.push({ ms: performance.now(), frame: first ? Math.round(first.currentTime * first.sampleRate) : -1, line });
      }
      write(...args);
    };
  }

  tap.put = async () => {
    if (first) tap.latency = { base: first.baseLatency, output: first.outputLatency, state: first.state };
    const start = tap.blocks.length ? tap.blocks[0].at : 0;
    const end = tap.blocks.length ? tap.blocks.at(-1).at + 2048 : 0;
    const out = new Int16Array((end - start) * 2);
    for (const block of tap.blocks) out.set(block.b, (block.at - start) * 2);
    await fetch('/out/tap.wav', { method: 'PUT', body: file(out, tap.rate) });
    const events = tap.events.map((e) => ({ ...e, frame: e.frame < 0 ? -1 : e.frame - start }));
    await fetch('/out/events.json', { method: 'PUT', body: JSON.stringify({ rate: tap.rate, latency: tap.latency, events }) });
    return { rate: tap.rate, latency: tap.latency, frames: end - start, contexts: buses.size };
  };
})();
