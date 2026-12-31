// Draws the game's finished frames with WebGPU. The game leaves each one in shared memory
// (Source/Win32Posix/WebHost.cpp, whose layout this reads): 8-bit pixels and 256 palette
// words, or 32-bit pixels for a cutscene.
//
// Two passes. The first turns the frame into colours at its own size, one texel a pixel: that
// texture is the picture the software renderer made, exactly. The second scales it into the
// canvas where the game's window layer says, as its scaling setting asks.

import { NO_ADAPTER, findAdapter } from './adapter.mjs';
import { TONE_WGSL, createEnhancer, createSettings, createTimer, toneValues } from './enhance.mjs';
import { placed } from './shape.mjs';
import { createVideoSync } from './video-sync.mjs';

export const FRESH = 4;
export const IN_FLIGHT = 2;  // presentations the GPU may be behind by
export const HEAD_WORDS = 16;       // before the slots
export const SLOT_HEAD_WORDS = 16;  // before a slot's palette
export const PALETTE_WORDS = 256;
export const TONE_WORD = 10;        // in the head: WebHost_SetTone's (enhance.mjs, toneValues)

const FRAME_WGSL = /* wgsl */ `
@group(0) @binding(0) var indexed: texture_2d<u32>;
@group(0) @binding(1) var palette: texture_2d<f32>;
@group(0) @binding(2) var direct: texture_2d<f32>;
@group(0) @binding(3) var<uniform> depth: vec4u;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let at = vec2i(p.xy);
  if (depth.x == 8u) {
    return vec4f(textureLoad(palette, vec2i(i32(textureLoad(indexed, at, 0).r), 0), 0).rgb, 1.0);
  }
  return vec4f(textureLoad(direct, at, 0).rgb, 1.0);
}`;

// The scale pass's uniforms: the picture (width x height) into x, y, w, h of the canvas as the
// window layer's scaling mode asks, and the game's gamma and contrast (the head's TONE_WORD).
export function viewValues(x, y, w, h, width, height, mode, tone = 0) {
  const blocks = Math.max(1, Math.floor(Math.min(w / width, h / height)));
  const whole = w === width * blocks && h === height * blocks;
  const nearest = mode === 1 || (mode === 0 && whole);
  return new Float32Array([x, y, w, h, width, height, mode === 2 ? 1 : blocks, nearest ? 1 : 0, ...toneValues(tone)]);
}

// Adds a sample to a list of at most 125 (five seconds of game frames) and gives their mean.
export function mean(samples, value) {
  samples.push(value);
  if (samples.length > 125) samples.shift();
  return samples.reduce((a, b) => a + b, 0) / samples.length;
}

// Frames a second over the last five seconds of frame times (ms).
export function rate(times) {
  const since = performance.now() - 5000;
  const recent = times.filter((t) => t >= since);
  return recent.length < 2 ? 0 : (recent.length - 1) * 1000 / (recent[recent.length - 1] - recent[0]);
}

// For measuring only (drive.mjs --offscreen, ?offscreen=1): the last pass goes into a texture and
// not the canvas, so what the browser takes to show a canvas is not in the figures.
const OFFSCREEN = new URLSearchParams(globalThis.location?.search).has('offscreen');
let spare = null;
export function frameTexture(device, context, canvas, format) {
  if (!OFFSCREEN) return context.getCurrentTexture();
  if (spare?.device !== device || spare.texture.width !== canvas.width || spare.texture.height !== canvas.height) {
    spare?.texture.destroy();
    spare = { device, texture: device.createTexture({ size: [canvas.width, canvas.height], format,
      usage: GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC }) };
  }
  return spare.texture;
}

// The median and the longest time (ms) from one frame to the next, over the same five seconds.
export function spread(times) {
  const since = performance.now() - 5000;
  const recent = times.filter((t) => t >= since);
  const gaps = recent.slice(1).map((t, i) => t - recent[i]).sort((a, b) => a - b);
  return gaps.length ? { median: gaps[gaps.length >> 1], worst: gaps[gaps.length - 1] } : null;
}

// A canvas read back into a buffer, as a PNG.
export async function develop({ out, row, width, height, format, resolve, reject }) {
  try {
    await out.mapAsync(GPUMapMode.READ);
    const got = new Uint8Array(out.getMappedRange());
    const image = new ImageData(width, height);
    if (format === 'rgba16float') {
      // More than white is cut off at white: a PNG has no more.
      const half = new Float16Array(got.buffer, got.byteOffset, got.byteLength / 2);
      for (let y = 0; y < height; y++) {
        for (let x = 0; x < width * 4; x++) image.data[y * width * 4 + x] = Math.round(Math.min(1, Math.max(0, half[y * row / 2 + x])) * 255);
      }
    }
    const red = format.startsWith('bgra') ? 2 : 0;
    for (let y = 0; y < height && format !== 'rgba16float'; y++) {
      for (let x = 0; x < width; x++) {
        const from = y * row + x * 4; const to = (y * width + x) * 4;
        image.data[to] = got[from + red]; image.data[to + 1] = got[from + 1]; image.data[to + 2] = got[from + 2 - red];
        image.data[to + 3] = 255;
      }
    }
    out.destroy();
    const sheet = new OffscreenCanvas(width, height);
    sheet.getContext('2d').putImageData(image, 0, 0);
    resolve(await sheet.convertToBlob());
  } catch (e) { reject(e); }
}

export const SCALE_WGSL = /* wgsl */ `
struct View { rect: vec4f, size: vec2f, blocks: f32, nearest: f32, tone: vec4f };
@group(0) @binding(0) var picture: texture_2d<f32>;
@group(0) @binding(1) var smooth_: sampler;
@group(0) @binding(2) var<uniform> view: View;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let at = (p.xy - view.rect.xy) / view.rect.zw;
  let texel = at * view.size;
  // The picture as whole blocks of view.blocks pixels, sampled linearly: only a block's edge mixes.
  let seam = floor(texel + 0.5);
  let edge = seam + clamp((texel - seam) * view.blocks, vec2f(-0.5), vec2f(0.5));
  let near = textureLoad(picture, vec2i(clamp(texel, vec2f(0.0), view.size - 1.0)), 0);
  let blend = textureSampleLevel(picture, smooth_, select(edge, texel, view.blocks < 1.5) / view.size, 0.0);
  let inside = all(at >= vec2f(0.0)) && all(at < vec2f(1.0));
  let c = select(vec4f(0.0, 0.0, 0.0, 1.0), select(blend, near, view.nearest > 0.5), inside);
  return vec4f(toned(c.rgb, view.tone), 1.0);
}` + TONE_WGSL;

// In place of the scale pass while a menu with a painting is up: the painting over the whole canvas,
// and on it only what the game drew over its own background (each pixel that is no longer the bare
// background's). Scaled as above, the four pixels round a point each with its own share.
export const PAINT_WGSL = /* wgsl */ `
struct View { rect: vec4f, size: vec2f, blocks: f32, nearest: f32, tone: vec4f, origin: vec2f, scale: vec2f };
@group(0) @binding(0) var picture: texture_2d<f32>;
@group(0) @binding(1) var smooth_: sampler;
@group(0) @binding(2) var<uniform> view: View;
@group(0) @binding(3) var painting: texture_2d<f32>;
@group(0) @binding(4) var indexed: texture_2d<u32>;
@group(0) @binding(5) var bare: texture_2d<u32>;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
fn painted(p: vec2f) -> vec3f {
  let texel = (p - view.rect.xy) / view.rect.zw * view.size;
  let far = (view.origin + texel * view.scale) / vec2f(textureDimensions(painting));
  let within = all(far >= vec2f(0.0)) && all(far < vec2f(1.0));
  return select(vec3f(0.0), textureSampleLevel(painting, smooth_, far, 0.0).rgb, within);
}
fn drawn(at: vec2i) -> vec4f {
  if (any(at < vec2i(0)) || any(at >= vec2i(view.size))) { return vec4f(0.0); }
  if (textureLoad(indexed, at, 0).r == textureLoad(bare, at, 0).r) { return vec4f(0.0); }
  return vec4f(textureLoad(picture, at, 0).rgb, 1.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  // The painting has more pixels than the canvas: four samples a pixel.
  let under = (painted(p.xy + vec2f(-0.25, -0.25)) + painted(p.xy + vec2f(0.25, -0.25)) +
               painted(p.xy + vec2f(-0.25, 0.25)) + painted(p.xy + vec2f(0.25, 0.25))) / 4.0;
  let texel = (p.xy - view.rect.xy) / view.rect.zw * view.size;
  if (view.nearest > 0.5) {
    let over = drawn(vec2i(floor(texel)));
    return vec4f(toned(over.rgb + under * (1.0 - over.a), view.tone), 1.0);
  }
  let seam = floor(texel + 0.5);
  let edge = seam + clamp((texel - seam) * view.blocks, vec2f(-0.5), vec2f(0.5));
  let point = select(edge, texel, view.blocks < 1.5) - 0.5;
  let at = vec2i(floor(point));
  let part = point - floor(point);
  let over = mix(mix(drawn(at), drawn(at + vec2i(1, 0)), part.x),
                 mix(drawn(at + vec2i(0, 1)), drawn(at + vec2i(1, 1)), part.x), part.y);
  return vec4f(toned(over.rgb + under * (1.0 - over.a), view.tone), 1.0);
}` + TONE_WGSL;

// The menu backgrounds the game reports (WebHost.cpp has the same list), from 1.
const BACKGROUNDS = ['trademarkscreenexp', 'gameselectscreenexp', 'characterselectscreenexp', 'charactercreationscreenexp',
  'creditsbckgexpand'];
export const BARE_WIDTH = 800; export const BARE_HEIGHT = 600;  // the bare background, at the end of a slot
const WORLD_BYTES = 1232 * 720;                // the world (WebHost.cpp's aWorld), before it

// The paintings the folder's manifest names, into paintings[n] by the number the game reports:
// { view, s, sy, ox, oy }, the 800x600 frame's (0, 0) at the painting's (ox, oy) and one of its
// pixels s by sy of the painting's.
export async function loadPaintings(device, folder, paintings) {
  const list = await (await fetch(new URL('manifest.json', folder))).json();
  await Promise.all(BACKGROUNDS.map(async (name, i) => {
    const entry = list[name];
    if (!entry) return;
    const image = await createImageBitmap(await (await fetch(new URL(entry.file, folder))).blob());
    const texture = device.createTexture({ size: [image.width, image.height], format: 'rgba8unorm',
      usage: GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST | GPUTextureUsage.RENDER_ATTACHMENT });
    device.queue.copyExternalImageToTexture({ source: image }, { texture }, [image.width, image.height]);
    image.close();
    paintings[i + 1] = { sy: entry.s, ...entry, view: texture.createView() };
  }));
}

// enhance: a test's list of enhancements (enhance.mjs), else what a player has. timing: the
// passes are timed on the GPU, where the adapter can.
export async function createPresenter(canvas, { onLost, enhance = null, timing = false } = {}) {
  if (!navigator.gpu) throw new Error('This browser has no WebGPU.');
  const adapter = await findAdapter();
  if (!adapter) throw new Error(NO_ADAPTER);
  const device = await adapter.requestDevice(timing && adapter.features.has('timestamp-query') ? { requiredFeatures: ['timestamp-query'] } : {});
  const stats = { drawn: 0, taken: 0, errors: [], adapter: adapter.info?.vendor ?? '', fps: 0, executeMs: 0 };
  const times = []; const spentMs = []; const gpuMs = [];
  device.addEventListener('uncapturederror', (e) => { stats.errors.push(e.error.message); console.error('WebGPU:', e.error.message); });
  // The page never destroys the device itself: however it went, nothing more can be drawn.
  device.lost.then((info) => {
    console.error('WebGPU device lost:', info.reason, info.message);
    onLost?.(`The graphics device was lost (${info.message || info.reason}). Reload the page to continue.`);
  });

  const context = canvas.getContext('webgpu');
  const format = navigator.gpu.getPreferredCanvasFormat();
  // COPY_SRC: the presented frame is read back by the checks.
  context.configure({ device, format, alphaMode: 'opaque', usage: GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC });

  const pipeline = (code, target) => {
    const module = device.createShaderModule({ code });
    return device.createRenderPipeline({
      layout: 'auto', vertex: { module, entryPoint: 'vs' },
      fragment: { module, entryPoint: 'fs', targets: [{ format: target }] },
    });
  };
  const framePipe = pipeline(FRAME_WGSL, 'bgra8unorm');
  const scalePipe = pipeline(SCALE_WGSL, format);
  const timer = createTimer(device, stats);
  const enhancer = createEnhancer(device, format, createSettings(enhance), timer);
  const uniform = (size) => device.createBuffer({ size, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
  const depthBuffer = uniform(16);
  const viewBuffer = uniform(48);
  const sampler = device.createSampler({ magFilter: 'linear', minFilter: 'linear' });
  const upload = GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST;
  const palette = device.createTexture({ size: [PALETTE_WORDS, 1], format: 'bgra8unorm', usage: upload });

  const paintings = [];
  let paint = null;  // { pipe, view, bare }, made with the first painting
  async function loadBackgrounds(folder) {
    paint = { pipe: pipeline(PAINT_WGSL, format), view: uniform(64),
      bare: device.createTexture({ size: [BARE_WIDTH, BARE_HEIGHT], format: 'r8uint', usage: upload }) };
    await loadPaintings(device, folder, paintings);
  }

  let sized = null;
  function forSize(width, height) {
    if (sized && sized.width === width && sized.height === height) return sized;
    for (const t of sized ? [sized.indexed, sized.direct, sized.picture, ...sized.extra] : []) t.destroy();
    const texture = (fmt, usage) => device.createTexture({ size: [width, height], format: fmt, usage });
    const indexed = texture('r8uint', upload);
    const direct = texture('bgra8unorm', upload);
    const picture = texture('bgra8unorm', GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC);
    sized = {
      width, height, indexed, direct, picture, extra: [], world: null, bare: null, hasWorld: false,
      // Another 8-bit picture of the frame's palette as colours, for the enhancements.
      colours(w, h) {
        const from = texture2(w, h, 'r8uint', upload);
        const to = texture2(w, h, 'bgra8unorm', GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.RENDER_ATTACHMENT);
        this.extra.push(from, to);
        const group = device.createBindGroup({ layout: framePipe.getBindGroupLayout(0), entries: [
          { binding: 0, resource: from.createView() }, { binding: 1, resource: palette.createView() },
          { binding: 2, resource: direct.createView() }, { binding: 3, resource: { buffer: depthBuffer } }] });
        return { from, view: to.createView(), convert(encoder) {
          const pass = encoder.beginRenderPass({ timestampWrites: timer.writes('palette'),
            colorAttachments: [{ view: this.view, loadOp: 'clear', storeOp: 'store' }] });
          pass.setPipeline(framePipe); pass.setBindGroup(0, group); pass.draw(3); pass.end();
        } };
      },
      frameGroup: device.createBindGroup({ layout: framePipe.getBindGroupLayout(0), entries: [
        { binding: 0, resource: indexed.createView() }, { binding: 1, resource: palette.createView() },
        { binding: 2, resource: direct.createView() }, { binding: 3, resource: { buffer: depthBuffer } }] }),
      scaleGroup: device.createBindGroup({ layout: scalePipe.getBindGroupLayout(0), entries: [
        { binding: 0, resource: picture.createView() }, { binding: 1, resource: sampler },
        { binding: 2, resource: { buffer: viewBuffer } }] }),
      paintGroups: new Map(),
      paintGroup(painting) {
        if (!this.paintGroups.has(painting)) {
          this.paintGroups.set(painting, device.createBindGroup({ layout: paint.pipe.getBindGroupLayout(0), entries: [
            { binding: 0, resource: picture.createView() }, { binding: 1, resource: sampler },
            { binding: 2, resource: { buffer: paint.view } }, { binding: 3, resource: painting.view },
            { binding: 4, resource: indexed.createView() }, { binding: 5, resource: paint.bare.createView() }] }));
        }
        return this.paintGroups.get(painting);
      },
    };
    return sized;
  }

  const texture2 = (width, height, fmt, usage) => device.createTexture({ size: [width, height], format: fmt, usage });

  let memory = null; let base = 0; let front = 2; let have = false; let check = null; let look = null;
  let refreshes = 0; let reading = false; let stopped = false;
  let inFlight = 0;  // presentations the GPU has not finished
  let refreshed = 0; let finished = null;  // when the last refresh came and the last one finished
  let drawnWidth = 0; let drawnHeight = 0; let drawnChoice = '';  // as of the last draw
  let video = false;  // the last frame drawn was a video's: none is queued behind another
  let sync = null;

  // The colours the software renderer's own conversion gives, for the check below.
  function expected(slot, width, height, depth, bytes, words) {
    const out = new Uint32Array(width * height);
    if (depth === 8) {
      const pal = words.subarray(slot + SLOT_HEAD_WORDS, slot + SLOT_HEAD_WORDS + PALETTE_WORDS);
      const at = (slot + SLOT_HEAD_WORDS + PALETTE_WORDS) * 4;
      for (let i = 0; i < out.length; i++) out[i] = pal[bytes[at + i]] | 0xff000000;
    } else {
      const at = slot + SLOT_HEAD_WORDS + PALETTE_WORDS;
      for (let i = 0; i < out.length; i++) out[i] = words[at + i] | 0xff000000;
    }
    return out;
  }

  function draw() {
    if (stopped) return;
    requestAnimationFrame(draw);
    refreshes++;
    refreshed = performance.now();
    // A game that closes its window leaves a canvas of no size: there is nothing to draw into.
    // Nor while the GPU is behind: requestAnimationFrame does not always wait for it, and every
    // frame queued would be shown that much later, seconds in the end. The frame stays in the
    // mailbox, and the newest one is taken when there is room.
    if (!memory || !canvas.width || !canvas.height || inFlight >= (video ? 1 : IN_FLIGHT)) return;
    const buffer = memory.buffer;
    const slotWords = new Uint32Array(buffer, base, HEAD_WORDS)[3] / 4;
    const words = new Uint32Array(buffer, base, HEAD_WORDS + 3 * slotWords);
    const bytes = new Uint8Array(buffer, base, words.length * 4);
    let fresh = false;
    if (Atomics.load(words, 0) & FRESH) {
      front = Atomics.exchange(words, 0, front) & 3;
      Atomics.add(words, 1, 1);
      Atomics.notify(new Int32Array(buffer, base, 2), 1);
      stats.taken++;
      fresh = have = true;
    }
    // The canvas keeps what was last drawn: only a new frame, a new size (which clears it), another
    // choice of enhancements or a painting just loaded needs drawing, or a screen() waiting for one.
    const tone = words[TONE_WORD];
    const choice = `${enhancer.settings.version} ${Object.keys(paintings).length} ${tone}`;
    if (!have || (!fresh && !look && choice === drawnChoice && canvas.width === drawnWidth && canvas.height === drawnHeight)) return;
    drawnWidth = canvas.width; drawnHeight = canvas.height; drawnChoice = choice;
    const began = performance.now();
    const slot = HEAD_WORDS + front * slotWords;
    const ints = new Int32Array(buffer, base + slot * 4, SLOT_HEAD_WORDS);
    // A video picture's stamp (WebHost_VideoSend), in the slot head's aReserved.
    const stamp = fresh && ints[11] ? Array.from(ints.subarray(11, 15), (v) => v >>> 0) : null;
    const [width, height, depth, mode] = ints;
    video = depth === 32;
    const s = forSize(width, height);
    const painting = depth === 8 && width === BARE_WIDTH && height === BARE_HEIGHT ? paintings[ints[9]] : undefined;
    const encoder = device.createCommandEncoder();
    if (fresh) {
      const pixels = (slot + SLOT_HEAD_WORDS + PALETTE_WORDS) * 4;
      device.queue.writeBuffer(depthBuffer, 0, new Uint32Array([depth, 0, 0, 0]));
      if (depth === 8) {
        // From the game's memory itself: the upload is done with its bytes when it returns.
        device.queue.writeTexture({ texture: palette }, bytes, { offset: (slot + SLOT_HEAD_WORDS) * 4 }, [PALETTE_WORDS, 1]);
        device.queue.writeTexture({ texture: s.indexed }, bytes, { offset: pixels, bytesPerRow: width }, [width, height]);
      } else {
        device.queue.writeTexture({ texture: s.direct }, bytes, { offset: pixels, bytesPerRow: width * 4 }, [width, height]);
      }
      const pass = encoder.beginRenderPass({ timestampWrites: timer.writes('palette'),
        colorAttachments: [{ view: s.picture.createView(), loadOp: 'clear', storeOp: 'store' }] });
      pass.setPipeline(framePipe); pass.setBindGroup(0, s.frameGroup); pass.draw(3); pass.end();
      // The world as it stood before panels and text, which the game keeps while asked.
      s.hasWorld = enhancer.wantsWorld() && ints[10] === width * height;
      if (s.hasWorld) {
        s.world ??= s.colours(width, height);
        const slotBytes = slotWords * 4;
        const at = slot * 4 + slotBytes - BARE_WIDTH * BARE_HEIGHT - WORLD_BYTES;
        device.queue.writeTexture({ texture: s.world.from }, bytes, { offset: at, bytesPerRow: width }, [width, height]);
        s.world.convert(encoder);
      }
      Atomics.store(words, 4, enhancer.wantsWorld() ? 1 : 0);
    }
    const view = viewValues(...placed(...ints.subarray(4, 8), canvas.width, canvas.height), width, height, mode, tone);
    const target = context.getCurrentTexture().createView();
    const bareAt = (slot + slotWords) * 4 - BARE_WIDTH * BARE_HEIGHT;
    const bareRows = { offset: bareAt, bytesPerRow: BARE_WIDTH };
    if (enhancer.active()) {
      if (painting) {
        s.bare ??= s.colours(BARE_WIDTH, BARE_HEIGHT);
        device.queue.writeTexture({ texture: s.bare.from }, bytes, bareRows, [BARE_WIDTH, BARE_HEIGHT]);
        s.bare.convert(encoder);
      }
      enhancer.draw(encoder, {
        source: s.picture.createView(), size: [width, height], game: [width, height],
        world: s.hasWorld ? s.world.view : null, view, target, tone: toneValues(tone), painting: painting && { ...painting, bare: s.bare.view },
      });
    } else {
      const pass = encoder.beginRenderPass({ timestampWrites: timer.writes('scale'),
        colorAttachments: [{ view: target, loadOp: 'clear', clearValue: [0, 0, 0, 1], storeOp: 'store' }] });
      if (painting) {
        device.queue.writeTexture({ texture: paint.bare }, bytes, bareRows, [BARE_WIDTH, BARE_HEIGHT]);
        device.queue.writeBuffer(paint.view, 0, new Float32Array([...view, painting.ox, painting.oy, painting.s, painting.sy]));
        pass.setPipeline(paint.pipe); pass.setBindGroup(0, s.paintGroup(painting));
      } else {
        device.queue.writeBuffer(viewBuffer, 0, view);
        pass.setPipeline(scalePipe); pass.setBindGroup(0, s.scaleGroup);
      }
      pass.draw(3); pass.end();
    }

    let read = null;
    if (check && fresh) {
      const row = Math.ceil(width * 4 / 256) * 256;
      const out = device.createBuffer({ size: row * height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      encoder.copyTextureToBuffer({ texture: s.picture }, { buffer: out, bytesPerRow: row }, [width, height]);
      read = { out, row, want: expected(slot, width, height, depth, bytes, words), serial: words[slot + 8], ...check };
      check = null;
      reading = true;
      // And the canvas itself, where it is the game's own size.
      if (canvas.width === width && canvas.height === height && !painting) {
        read.canvas = device.createBuffer({ size: row * height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
        encoder.copyTextureToBuffer({ texture: context.getCurrentTexture() }, { buffer: read.canvas, bytesPerRow: row }, [width, height]);
      }
    }
    let seen = null;
    if (look) {
      const texture = context.getCurrentTexture();
      const row = Math.ceil(texture.width * 4 / 256) * 256;
      const out = device.createBuffer({ size: row * texture.height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      encoder.copyTextureToBuffer({ texture }, { buffer: out, bytesPerRow: row }, [texture.width, texture.height]);
      seen = { out, row, width: texture.width, height: texture.height, format, ...look };
      look = null;
    }
    const timed = timer.resolve(encoder);
    device.queue.submit([encoder.finish()]);
    timed();
    if (seen) develop(seen);
    stats.drawn++;
    const sent = performance.now();
    inFlight++;
    device.queue.onSubmittedWorkDone().finally(() => {
      inFlight--;
      finished = performance.now();
      stats.gpuMs = mean(gpuMs, finished - sent);
      if (stamp) sync?.(stamp);
    });
    if (fresh) {
      stats.executeMs = mean(spentMs, sent - began);
      times.push(began);
      if (times.length > 600) times.shift();
      stats.fps = rate(times);
    }
    if (read) finish(read, width, height);
  }

  async function finish({ out, row, want, serial, canvas: shownOn, resolve, reject }, width, height) {
    try {
      await out.mapAsync(GPUMapMode.READ);
      const got = new Uint32Array(out.getMappedRange());
      let differing = 0;
      const colours = new Set();
      const picture = new Uint32Array(width * height);
      for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
          const v = got[y * row / 4 + x];
          picture[y * width + x] = v;
          colours.add(v);
          if (v !== want[y * width + x]) differing++;
        }
      }
      out.destroy();
      let canvasDiffering;
      if (shownOn) {
        await shownOn.mapAsync(GPUMapMode.READ);
        const on = new Uint32Array(shownOn.getMappedRange());
        canvasDiffering = 0;
        // picture's words are B G R A; the canvas's may be R G B A.
        const turn = format === 'bgra8unorm' ? (v) => v : (v) => ((v & 0xff00ff00) | (v >>> 16 & 255) | (v & 255) << 16) >>> 0;
        for (let y = 0; y < height; y++) for (let x = 0; x < width; x++) if (turn(on[y * row / 4 + x]) !== picture[y * width + x]) canvasDiffering++;
        shownOn.destroy();
      }
      resolve({ serial, width, height, differing, colours: colours.size, canvasDiffering, picture });
    } catch (e) { reject(e); }
    reading = false;
  }

  requestAnimationFrame(draw);
  return {
    stats, device, context, format, loadBackgrounds, enhancer, timer, paintings,
    attach(wasmMemory, address) { memory = wasmMemory; base = address; },
    // The sound of a video being played, to measure its picture against (video-sync.mjs).
    listen(heardMs, setLead) { stats.videos = []; sync = createVideoSync(stats.videos, heardMs, setLead); },
    // Draws nothing more: the game has closed.
    stop() { stopped = true; },
    // How far the frames have got, for a test that finds none: presented by the game, taken by the
    // page, the display refreshes it has had and the time since the last, the presentations the
    // GPU still has and the time since it finished one, and how far a verify() is.
    where: () => ({ presented: memory ? Atomics.load(new Uint32Array(memory.buffer, base, 3), 2) : 0, taken: stats.taken,
      refreshes, sinceRefreshMs: Math.round(performance.now() - refreshed), inFlight,
      sinceGpuDoneMs: finished && Math.round(performance.now() - finished),
      check: check ? 'waiting for a new frame' : reading ? 'reading it back' : 'none' }),
    // The next frame read back from the GPU and compared with the software conversion of the same
    // frame: { width, height, differing, colours, picture (BGRA words) }.
    verify: () => new Promise((resolve, reject) => { check = { resolve, reject }; }),
    // The canvas as the player sees it, read back from the GPU: a PNG. A browser without a display
    // gives a blank canvas to anything that photographs the page.
    screen: () => new Promise((resolve, reject) => { look = { resolve, reject }; }),
  };
}
