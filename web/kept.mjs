// The kept frame: one game tick's picture, which the game sends once (Source/D2WebGpu/Src/wgStream.h,
// KeepBegin) and the page draws at every refresh of the display, everything that moves on its way
// from where it was a tick ago to where it is. So the movement goes on whatever the game's thread is
// busy with, and a frame costs that thread nothing.
//
// Two of them: the one on the screen and the one arriving. What a frame is made of is a list of
// steps, played into a render pass each time: ['draws', first instance, count, runs], or a command
// of the ring that falls between two draws (a copy for the blends, the mark after the world).
const TICK_MS = 40;
const FIRST_BYTES = 2 * 1024 * 1024;

// How much of a tick's movement is still to go at a time: 1 when the tick has just been, 0 once the
// next is due. late: how long a tick's picture takes to get here, which the movement stands back by
// so that it does not stop short of the next one.
export function left(now, tick, late) {
  return Math.min(1, Math.max(0, 1 - (now - tick - late) / TICK_MS)) * (motion.quick ? QUICK : 1);
}

// "Quick response" (the Picture dialog): so much of the way behind, so half as far behind the newest
// tick. Half a tick's movement then happens at once as the tick's picture comes, which is less even.
// It never goes past where the game has a thing.
export const motion = { quick: false };
const QUICK = 0.5;

// The usual longest time from a tick to its picture, over the last ones. A single slow one is not
// waited for by all that follow.
export function createLateness() {
  const last = [];
  return (ms) => {
    last.push(Math.min(Math.max(ms, 0), TICK_MS / 2));
    if (last.length > 32) last.shift();
    const sorted = last.slice().sort((a, b) => a - b);
    return sorted[Math.floor((sorted.length - 1) * 0.9)];
  };
}

export function createKept(device, instanceBytes) {
  const make = (size) => device.createBuffer({ size,
    usage: GPUBufferUsage.VERTEX | GPUBufferUsage.COPY_DST | GPUBufferUsage.COPY_SRC });
  const blank = () => ({ buffer: make(FIRST_BYTES), used: 0, steps: [], about: null, spoilt: false });
  const both = [blank(), blank()];
  let arriving = null;
  const lateness = createLateness();
  const kept = {
    shown: null,  // the frame there is to draw
    get arriving() { return arriving; },
    begin() {
      arriving = both[0] === kept.shown ? both[1] : both[0];
      Object.assign(arriving, { used: 0, steps: [], about: null, spoilt: false });
    },
    // Instances out of the game's memory. runs: as in the ring, copied.
    draws(bytes, from, count, runs) {
      const size = count * instanceBytes;
      while (arriving.used + size > arriving.buffer.size) grow(arriving);
      device.queue.writeBuffer(arriving.buffer, arriving.used, bytes, from, size);
      arriving.steps.push(['draws', arriving.used / instanceBytes, count, runs]);
      arriving.used += size;
    },
    step(...step) { arriving.steps.push(step); },
    // Gives the steps so far, which are to be drawn now and cannot be again: what they use is about
    // to be written over.
    spoil() {
      const { steps } = arriving;
      arriving.steps = [];
      arriving.spoilt = true;
      return steps;
    },
    // about: { view, moves, fine, mouse, clip, tick }, tick by performance.now().
    end(about, now) {
      arriving.about = about;
      about.late = lateness(now - about.tick);
      kept.shown = arriving;
      arriving = null;
    },
    // What the frame on the screen uses is about to be written over, or another picture follows.
    drop() { kept.shown = null; },
  };
  function grow(frame) {
    const wider = make(frame.buffer.size * 2);
    const encoder = device.createCommandEncoder();
    encoder.copyBufferToBuffer(frame.buffer, 0, wider, 0, frame.used);
    device.queue.submit([encoder.finish()]);
    frame.buffer.destroy();
    frame.buffer = wider;
  }
  return kept;
}
