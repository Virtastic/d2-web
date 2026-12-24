// Drains the game's sound ring (Win32Posix/WebAudio.cpp, which has the layout) on the audio thread,
// and plays a video's own sound over it, read from the game's memory as the video's clock.
const MOVIE_FRAMES = 1 << 18;

registerProcessor('d2audio', class extends AudioWorkletProcessor {
  constructor({ processorOptions: { memory, address } }) {
    super();
    // 0 rate, frames, write, read, running, underruns, latency; 7 video: rate, write, read, end, underruns
    this.words = new Int32Array(memory, address, 16);
    this.frames = Atomics.load(this.words, 1) || 8192;
    this.samples = new Float32Array(memory, address + 64, this.frames * 2);
    this.movie = new Int16Array(memory, address + 64 + this.frames * 8, MOVIE_FRAMES * 2);
    this.phase = 0;  // between the frame at "read" and the next, when the rates differ
    this.moviePhase = 0;
    this.started = false;
    this.movieStarted = false;
  }

  process(inputs, outputs) {
    const [left, right = left] = outputs[0];
    const rate = Atomics.load(this.words, 0) >>> 0;
    const step = rate ? rate / sampleRate : 1;
    const write = Atomics.load(this.words, 2) >>> 0;
    let read = Atomics.load(this.words, 3) >>> 0;
    let held = (write - read) >>> 0;
    const mask = this.frames - 1;
    let i = 0;
    for (; i < left.length && held > (this.phase ? 1 : 0); i++) {
      const a = (read & mask) * 2, b = ((read + 1) & mask) * 2;
      const f = this.phase;
      left[i] = f ? this.samples[a] + (this.samples[b] - this.samples[a]) * f : this.samples[a];
      right[i] = f ? this.samples[a + 1] + (this.samples[b + 1] - this.samples[a + 1]) * f : this.samples[a + 1];
      this.phase += step;
      const whole = Math.floor(this.phase);
      this.phase -= whole;
      const taken = Math.min(whole, held);
      read = (read + taken) >>> 0;
      held -= taken;
    }
    if (i === left.length) this.started = true;
    else if (this.started && rate) Atomics.add(this.words, 5, 1);
    Atomics.store(this.words, 3, read | 0);
    Atomics.notify(this.words, 3);
    this.video(left, right);
    return true;
  }

  video(left, right) {
    const rate = Atomics.load(this.words, 7) >>> 0;
    if (!rate) { this.movieStarted = false; this.moviePhase = 0; return; }
    const step = rate / sampleRate;
    const write = Atomics.load(this.words, 8) >>> 0;
    const from = Atomics.load(this.words, 9) >>> 0;
    let read = from;
    let held = (write - read) >>> 0;
    const mask = MOVIE_FRAMES - 1;
    let i = 0;
    for (; i < left.length && held > 0; i++) {
      const a = (read & mask) * 2, b = held > 1 ? ((read + 1) & mask) * 2 : a;
      const f = this.moviePhase;
      left[i] += (this.movie[a] + (this.movie[b] - this.movie[a]) * f) / 32768;
      right[i] += (this.movie[a + 1] + (this.movie[b + 1] - this.movie[a + 1]) * f) / 32768;
      this.moviePhase += step;
      const whole = Math.floor(this.moviePhase);
      this.moviePhase -= whole;
      const taken = Math.min(whole, held);
      read = (read + taken) >>> 0;
      held -= taken;
    }
    if (i === left.length) this.movieStarted = true;
    else if (this.movieStarted && !Atomics.load(this.words, 10)) Atomics.add(this.words, 11, 1);
    // Not stored over a video opened meanwhile.
    Atomics.compareExchange(this.words, 9, from | 0, read | 0);
  }
});
