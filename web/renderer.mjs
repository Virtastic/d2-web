// The WebGPU renderer's page side. The game's thread records the frame into shared memory
// (Source/D2WebGpu, whose D2WebGpu.h gives the layout); this owns the device and draws it.
//
// The scene is a texture of palette indices at the game's resolution (red: the index; green: the
// class of the draw that wrote it). Every draw is one instanced quad that looks up an 8-bit picture
// and the game's tables; a draw that blends reads the backdrop, a copy of the scene the game asks
// for before the blend that needs it. A finished frame goes through the palette once, and the
// display's refresh scales it into the canvas.
//
// With the "colour" setting the scene is a texture of colours instead, and nothing is copied
// (scene-wgsl.mjs has both). The game changes over at the start of a frame (the mode command).
import { SCALE_WGSL, PAINT_WGSL, BARE_WIDTH, BARE_HEIGHT, loadPaintings, develop, viewValues, rate, spread, frameTexture, mean, IN_FLIGHT, FRESH, HEAD_WORDS, SLOT_HEAD_WORDS, PALETTE_WORDS, TONE_WORD } from './present.mjs';
import { NO_ADAPTER, findAdapter } from './adapter.mjs';
import { placed } from './shape.mjs';
import { createVideoSync } from './video-sync.mjs';
import { changesPicture, createEnhancer, createSettings, createTimer } from './enhance.mjs';
import { createEnlarger, PAGE_BINDING } from './enlarge.mjs';
import { GAP_EDGES, createGaps, createRefresh } from './pace.mjs';
import { createPipeCache } from './pipes.mjs';
import { LOWEST, createGovernor, detailFor, lessened, levelMemory } from './quality.mjs';
import { INSTANCE_BYTES, PUT, VIEW_BYTES, createScenePipes } from './scene-pipes.mjs';
import { createKept, left } from './kept.mjs';
import { DRIFT_PERIOD, STAND, standPipe } from './air.mjs';
import { LAMPS_BYTES, LAMP_SCALE, createLightList, readLights } from './lights.mjs';

const OP = { wrap: 0, scene: 1, picture: 2, table: 3, draws: 4, sync: 5, palette: 6, frame: 7, check: 8, submit: 9, read: 10, bare: 11, world: 12, held: 13, mode: 14, keep: 15, kept: 16, lights: 17 };
const HEADER_BYTES = 64;
const HEAD = { head: 0, tail: 1, framesDone: 2, readsDone: 3, epoch: 4, ringBytes: 5, framesShown: 6, wishes: 7, mouse: 8 };
const WISH = { colour: 1, fine: 2 };
const MODE_COLOUR = 1;
const GROUND = 8;  // game pixels to one of the picture of the ground's light
const FLOOR = 3;   // a draw's kind, in its flags (wgTable.cpp, Kind)
const INSTANCE_BUFFER_BYTES = 8 * 1024 * 1024;
const LAYER = 2048;
const LAYERS = 8;
const RESIZED_MS = 250;  // the canvas has had a size for so long before the scene is made for it
const TABLE_ROWS = 8192;
const KINDS = ['clear', 'fill', 'line', 'floor', 'wall', 'roof', 'tile shadow', 'image', 'shifted image', 'cropped image',
  'clipped image', 'unit shadow'];

async function openDevice() {
  const adapter = await findAdapter();
  if (!adapter) throw new Error(NO_ADAPTER);
  const features = adapter.features.has('timestamp-query') ? ['timestamp-query'] : [];
  const device = await adapter.requestDevice({ requiredFeatures: features });
  device.card = adapter.info;  // not every browser has it on the device
  return device;
}

// enhance: a test's list of enhancements (enhance.mjs), else what a player has. check: the
// frames are compared with the software renderer's. timing: the passes are timed (stats.passes).
export async function createRenderer(canvas, { onLost, enhance = null, check: checking = false, timing: timed = false } = {}) {
  const settings = createSettings(enhance);
  // The light's colour (the "light" setting). Not in a check run: the software renderer draws the
  // light's intensity only.
  const colouredLight = (v) => v.light && !checking;
  let enhancer = null;
  let device = await openDevice();
  const context = canvas.getContext('webgpu');
  // The canvas's format: eight bits a channel, or for a display brighter than white (HDR) sixteen.
  const plainFormat = navigator.gpu.getPreferredCanvasFormat();
  let format = plainFormat;
  // Not every browser has the second (Firefox: bugzilla 1834395).
  const canBeBright = (() => {
    try {
      context.configure({ device, format: 'rgba16float' });
      return true;
    } catch {
      return false;
    }
  })();
  // A test's list of enhancements has it whatever the display is.
  const brightDisplay = () => canBeBright && (enhance !== null || matchMedia('(dynamic-range: high)').matches);
  const stats = { drawn: 0, frames: 0, instances: 0, batches: 0, syncs: 0, pictures: 0, tableRows: 0, submits: 0,
    executeMs: 0, gpuMs: null, fps: 0, errors: [], checkedFrames: 0, differingFrames: 0, differingPixels: 0, classes: {},
    light: null, scene: null, refreshMs: null, keptFrames: 0, plainWorlds: 0, lateMs: null,
    // Refreshes with something on the move; of those, the ones without a new picture because the
    // movement was at its end and the next tick not here, and because the GPU was behind.
    moving: 0, outrun: 0, passedOver: 0,
    // For the page's report (picture-menu.mjs).
    gaps: new Array(GAP_EDGES.length + 1).fill(0), levelChanges: 0 };
  if (checking) {
    console.info('renderer: the coloured light is off in this check: the software renderer it compares with has none');
  }
  const drawTimes = []; const times = []; const spentMs = []; const gpuSamples = []; const doneSamples = []; const recordSamples = [];

  let gpu;  // everything made from the device
  let paintFolder = null;  // the menus' paintings, loaded again into a new device
  let paintings = [];
  let scene = null;  // { width, height, texture, view, backdrop, front, frontView, group, scaleGroup, painted }
  let view = null;   // where the last frame goes on the canvas
  let palette = null;
  let inColour = false;  // the game's draws are for the full-colour scene
  let place = null;      // the camera's place of the last frame, for the atmosphere
  let adrift = null;     // how far the floor has moved, for the same
  // The lights (lights.mjs): of the frame arriving, and of a picture that is not kept.
  const lightList = createLightList();
  const lampValues = new Float32Array(LAMPS_BYTES / 4);
  let arrivingLights = [];
  let plainLights = [];
  let worldPast = false;  // panels and text are lit by nothing

  // What the scene is to be made for; another choice takes effect with a new one.
  function wanted(width, height) {
    const v = settings.value;
    const shown = shownAs(width, height);
    const least = Math.min(shown[0] / width, shown[1] / height);
    // "Finer sprites" is at four times where the canvas has more than two of its pixels to one of the
    // game's (1440p and up), with the scene at three times at least to show it if it is not the canvas's
    // own size. A graphics card that cannot keep up (quality.mjs) has it at twice.
    const sprites = v.sprites && v.detail > 1;
    const large = !settings.level && least > 2.1;
    const times = !sprites ? 0 : large ? 4 : 2;
    const fit = v.fit && inColour;
    let n = fit ? detailFor(v, least) : Math.min(v.detail, 3);
    if (!fit && times === 4) n = 3;
    // At the canvas's own size to the pixel, which is not quite as many across as down.
    const size = fit && n === least ? shown : [Math.round(width * n), Math.round(height * n)];
    return { size, times, colour: inColour, ...drawnWith(v, inColour) };
  }
  // The pixels of the canvas that a picture of the game's is shown on. While a window is being sized
  // those of before, or every step of it would make the scene anew.
  let steady = { key: '', since: 0, shown: null };
  function shownAs(width, height) {
    const now = performance.now();
    const at = view && scene?.width === width && scene.height === height && scene.done
      ? placed(...view.slice(0, 4), canvas.width, canvas.height).slice(2)
      : [width, height].map((v) => Math.round(v * Math.min(canvas.width / width, canvas.height / height)));
    const key = `${width}x${height}`;
    if (steady.key !== key || !steady.shown) steady = { key, asked: `${at}`, since: now, shown: at };
    if (steady.asked !== `${at}`) Object.assign(steady, { asked: `${at}`, since: now });
    if (now - steady.since >= RESIZED_MS) steady.shown = at;
    return steady.shown;
  }
  // What of it decides how the scene is drawn.
  function drawnWith(v, colour) {
    return { lit: colouredLight(v), glow: colour && wantsAdded(v), bright: colour && v.hdr && brightDisplay(),
      soft: colour && v.shadows, shaped: colour && v.relief, figures: colour && v.figures, crisp: v.crisp,
      edges: colour && v.edges, fires: colour && v.fires,
      // For a bright display, whose picture is in sixteen bits anyway, the last pass gets the scene's own
      // colours: how far above white they go is its setting.
      raw: colour && v.hdr && brightDisplay() && changesPicture(v) };
  }
  // The additive draws by themselves: for the glow and for the air above fires.
  const wantsAdded = (v = settings.value) => v.bloom > 0 || v.air > 0;

  // What the player's choices will draw a game with is made while the title screen is up, and after
  // that what they come down to on a slow graphics card.
  let preparedFor = null;
  async function prepare() {
    const { chosen } = settings;
    preparedFor = chosen;
    for (let level = 0; level <= (chosen.auto ? LOWEST : 0); level++) {
      const v = lessened(chosen, level);
      const { pipes, enlarger } = gpu;
      const as = drawnWith(v, v.colour);
      await Promise.all([v.colour && !checking && pipes.prepare(as), enhancer.prepare(v, as.bright ? 'rgba16float' : plainFormat),
        v.colour && v.air > 0 && gpu.cache.ready(...standPipe(device, pipes.drawLayout)), v.sprites && v.detail > 1 && enlarger.prepare()]);
      if (preparedFor !== chosen) return;
    }
  }
  // The camera's place, outdoors (wgStream.cpp, WebGpu_Place), and the way from there to the tick before's.
  const placeAt = (w) => {
    const [x, y, kind, shift, beforeX, beforeY] = Array.from(words.subarray(w, w + 6), (v) => v | 0);
    return kind ? { x: x / 8, y: y / 8, tilted: kind === 2, shift, beforeX: beforeX / 8, beforeY: beforeY / 8 } : null;
  };

  function build() {
    const module = (code) => device.createShaderModule({ code });
    const texture = (size, textureFormat, usage) => device.createTexture({ size, format: textureFormat, usage });
    const loaded = GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST;
    const values = (size) => device.createBuffer({ size, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
    const F = GPUShaderStage.FRAGMENT;
    const layout = (...entries) => device.createBindGroupLayout({ entries: entries.map((e, binding) => ({ binding, visibility: F, ...e })) });
    const picture = { texture: {} }; const indices = { texture: { sampleType: 'uint' } };
    // The passes that end on the canvas, in whichever format it has.
    const onCanvas = (code, bindGroupLayout) => {
      const shader = module(code); const made = {};
      return { layout: bindGroupLayout, get: () => (made[format] ??= device.createRenderPipeline({
        layout: device.createPipelineLayout({ bindGroupLayouts: [bindGroupLayout] }), vertex: { module: shader, entryPoint: 'vs' },
        fragment: { module: shader, entryPoint: 'fs', targets: [{ format }] } })) };
    };
    const atlas = texture([LAYER, LAYER, LAYERS], 'rg8uint', loaded);
    const cache = createPipeCache(device);
    gpu = {
      cache,
      pipes: createScenePipes(device, cache),
      scale: onCanvas(SCALE_WGSL, layout(picture, { sampler: {} }, { buffer: {} })),
      paint: onCanvas(PAINT_WGSL, layout(picture, { sampler: {} }, { buffer: {} }, picture, indices, indices)),
      paintView: values(64),
      drawView: values(VIEW_BYTES),
      kept: createKept(device, INSTANCE_BYTES),
      viewValues: values(48),
      instances: device.createBuffer({ size: INSTANCE_BUFFER_BYTES, usage: GPUBufferUsage.VERTEX | GPUBufferUsage.COPY_DST }),
      atlas,
      enlarger: createEnlarger(device, atlas, LAYERS, INSTANCE_BYTES / 4, cache),
      tables: texture([256, TABLE_ROWS], 'r8uint', loaded),
      palette: texture([256, 1], 'bgra8unorm', loaded),
      // In place of the backdrop, which full colour does not read.
      noIndices: texture([1, 1], 'rg8uint', loaded).createView(),
      noColours: texture([1, 1], 'rgba8unorm', loaded).createView(),
      groundView: values(VIEW_BYTES), maskView: values(VIEW_BYTES), shadeView: values(16), lampValues: values(LAMPS_BYTES),
      sampler: device.createSampler({ magFilter: 'linear', minFilter: 'linear' }),
      queries: device.features.has('timestamp-query') && !timed ? device.createQuerySet({ type: 'timestamp', count: 2 }) : null,
      timings: [],
      // One for what draws the scene and one for what draws the canvas: they are encoded side by side.
      sceneTimer: timed ? createTimer(device, stats) : null,
      canvasTimer: timed ? createTimer(device, stats) : null,
    };
    stats.atlas = gpu.enlarger.stats;  // the enlarged pictures: pages, megabytes
    configure(false);
    enhancer = createEnhancer(device, plainFormat, settings, { writes: (name) => gpu.canvasTimer?.writes(name) }, cache);
    preparedFor = null;
    device.onuncapturederror = (e) => { stats.errors.push(e.error.message); console.error('WebGPU:', e.error.message); };
    device.lost.then(recover);
    if (palette) {
      device.queue.writeTexture({ texture: gpu.palette }, palette, { bytesPerRow: 1024 }, [256, 1]);
      gpu.enlarger.palette(palette);
    }
  }

  let bright = null;
  function configure(on) {
    bright = on;
    format = on ? 'rgba16float' : plainFormat;
    context.configure({ device, format, alphaMode: 'opaque', toneMapping: { mode: on ? 'extended' : 'standard' },
      usage: GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC });
  }

  let memory = null; let base = 0; let bytes; let words; let ints;
  function views() {
    if (bytes?.buffer === memory.buffer) return;
    bytes = new Uint8Array(memory.buffer);
    words = new Uint32Array(memory.buffer);
    ints = new Int32Array(memory.buffer);
  }

  // A lost device: a new one, and the game is told to send its pictures and tables again.
  async function recover(info) {
    console.warn(`WebGPU: the device was lost (${info.reason}): ${info.message}`);
    try {
      device = await openDevice();
      encoder = null; pass = null; scene = null; offset = 0; timing = false; movie = null;
      build();
      paintings = [];
      if (paintFolder) loadPaintings(device, paintFolder, paintings).catch((e) => console.error('WebGPU backgrounds:', e.message));
      views();
      Atomics.add(words, base / 4 + HEAD.epoch, 1);
    } catch (e) {
      onLost?.(`The graphics device was lost and could not be opened again (${e.message}). Reload the page.`);
    }
  }

  let encoder = null; let pass = null; let offset = 0; let timing = false;
  function open() { return (encoder ??= device.createCommandEncoder()); }
  function endPass() { pass?.end(); pass = null; }
  function submit() {
    endPass();
    // Before the draws that use what it makes.
    const ahead = gpu.enlarger.commands(() => gpu.sceneTimer?.writes('enlarge'));
    if (encoder || ahead) {
      const taken = encoder && gpu.sceneTimer?.resolve(encoder);
      device.queue.submit([...(ahead ? [ahead.commands] : []), ...(encoder ? [encoder.finish()] : [])]);
      ahead?.sent();
      taken?.();
      stats.submits++;
    }
    encoder = null;
    offset = 0;
  }

  // For a pass of the scene: the time of the frame's first is its beginning.
  function timedAs(name) {
    const timestampWrites = gpu.sceneTimer?.writes(name)
      ?? (gpu.queries && !timing ? { querySet: gpu.queries, beginningOfPassWriteIndex: 0 } : undefined);
    timing ||= !!(gpu.queries && timestampWrites);
    return timestampWrites && { timestampWrites };
  }

  function beginPass(instances) {
    pass = open().beginRenderPass({ colorAttachments: scene.targets.map((target) => ({ view: target, loadOp: 'load', storeOp: 'store' })),
      ...timedAs('scene') });
    pass.setBindGroup(0, scene.group);
    pass.setVertexBuffer(0, instances);
    scene.put = null;
  }

  // Draws from the first instance on, in stretches put the same way: the end of each, and in the top
  // bits how. early: what was drawn before the scene for it (drawEarly).
  function drawRuns(instances, first, runs, early = null) {
    if (!pass) beginPass(instances);
    let from = 0;
    for (const run of runs) {
      const end = run & 0x3fffffff;
      // A shadow is as any other draw unless they are softened, all at once where the last one stands.
      const put = run >>> 30 === PUT.shadow && !early?.shadows ? PUT.over : run >>> 30;
      if (put === PUT.shadow) {
        if (first + from === early.last) shade();
        from = end;
        continue;
      }
      const lamps = !!scene.fires && !worldPast;
      const how = put | (early?.ground ? 4 : 0) | (lamps ? 8 : 0);
      if (how !== scene.put) {
        pass.setPipeline(scene.colour ? gpu.pipes.coloured(put, scene.lit, scene.glow, !!early?.ground, scene.figures, lamps) : gpu.pipes.indexed(scene.lit));
        scene.put = how;
      }
      pass.draw(4, end - from, 0, first + from);
      from = end;
    }
    stats.instances += from;
    stats.batches++;
  }

  // The shadows' mask over the scene so far.
  function shade() {
    const pipeline = gpu.pipes.shade(scene.glow);
    scene.shadeGroup ??= bind(pipeline.getBindGroupLayout(0), [scene.maskView, gpu.sampler, { buffer: gpu.shadeView }]);
    pass.setPipeline(pipeline);
    pass.setBindGroup(0, scene.shadeGroup);
    pass.draw(3);
    pass.setBindGroup(0, scene.group);
    scene.put = null;
  }

  // Two small pictures of a kept frame's world, for what is drawn after them: the light on the ground
  // and the shadows that lie on it (scene-wgsl.mjs). Gives which there are.
  function drawEarly(frame, steps, viewWords) {
    const world = steps.findIndex(([name]) => name === 'world');
    const air = scene.colour && settings.value.air > 0;
    if (!air && scene.stand) { scene.stand.texture.destroy(); scene.stand = null; }
    scene.stood = false;
    if (world < 0 || !(air || scene.shaped || scene.soft)) return null;
    const draws = steps.slice(0, world).filter(([name]) => name === 'draws');
    if (air) drawStand(frame, draws, viewWords);
    const early = { ground: scene.shaped, shadows: false, last: -1 };
    const small = (target, buffer, group, detail, pipeline, name) => {
      device.queue.writeBuffer(buffer, 0, viewWords.with(2, detail).with(3, detail));
      const p = open().beginRenderPass({ colorAttachments: [{ view: target, loadOp: 'clear', storeOp: 'store' }], ...timedAs(name) });
      p.setPipeline(pipeline); p.setBindGroup(0, group); p.setVertexBuffer(0, frame.buffer);
      return p;
    };
    if (scene.shaped) {
      const p = small(scene.groundView, gpu.groundView, scene.groundGroup, 1 / GROUND, gpu.pipes.ground(), 'ground');
      for (const [, first, count] of draws) p.draw(4, count, 0, first);
      p.end();
      const slant = open().beginRenderPass({ colorAttachments: [{ view: scene.slantView, loadOp: 'clear', storeOp: 'store' }],
        ...timedAs('ground') });
      slant.setPipeline(gpu.pipes.slant());
      scene.slantGroup ??= bind(gpu.pipes.slant().getBindGroupLayout(0), [scene.groundView, gpu.sampler]);
      slant.setBindGroup(0, scene.slantGroup);
      slant.draw(3);
      slant.end();
    }
    if (scene.soft) {
      const found = [];
      for (const [, first, , runs] of draws) {
        let from = 0;
        for (const run of runs) {
          const end = run & 0x3fffffff;
          if (run >>> 30 === PUT.shadow) found.push([first + from, end - from]);
          from = end;
        }
      }
      // Empty when no shadow is in sight: then the ground at a wall's foot is not darkened (shade), and the
      // foot, which reads this mask, is not to be either.
      const p = small(scene.maskView, gpu.maskView, scene.maskGroup, 1, gpu.pipes.mask(), 'shadows');
      for (const [first, count] of found) p.draw(4, count, 0, first);
      const { contact } = settings.value;
      if (contact && found.length) {
        for (const pipe of [gpu.pipes.touching(), gpu.pipes.upright()]) {
          p.setPipeline(pipe);
          for (const [, first, count] of draws) p.draw(4, count, 0, first);
        }
      }
      p.end();
      if (found.length) {
        device.queue.writeBuffer(gpu.shadeView, 0, new Float32Array([scene.n, scene.m, contact ? 0.6 : 0, 0]));
        early.shadows = true;
        early.last = found.at(-1)[0];
      }
    }
    return early;
  }

  // What stands where and what burns, for the atmosphere (air.mjs): made only while that is chosen.
  function drawStand(frame, draws, viewWords) {
    const [wide, high] = [scene.width / STAND, scene.height / STAND];
    gpu.standView ??= device.createBuffer({ size: VIEW_BYTES, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
    if (!scene.stand) {
      const texture = device.createTexture({ size: [Math.ceil(wide), Math.ceil(high)], format: 'rgba8unorm',
        usage: GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.TEXTURE_BINDING });
      scene.made.push(texture);
      scene.stand = { texture, view: texture.createView() };
    }
    scene.standGroup ??= sceneGroup(gpu.standView);
    device.queue.writeBuffer(gpu.standView, 0, viewWords.with(2, 1 / STAND).with(3, 1 / STAND));
    const p = open().beginRenderPass({ colorAttachments: [{ view: scene.stand.view, loadOp: 'clear', storeOp: 'store' }],
      ...timedAs('stand') });
    p.setViewport(0, 0, wide, high, 0, 1);
    p.setPipeline(gpu.cache.get(...standPipe(device, gpu.pipes.drawLayout)));
    p.setBindGroup(0, scene.standGroup); p.setVertexBuffer(0, frame.buffer);
    for (const [, first, count] of draws) p.draw(4, count, 0, first);
    p.end();
    scene.stood = true;
  }

  // A part of the scene into the backdrop, where blends read.
  function copyUnder(x0, y0, x1, y1) {
    if (scene.colour || x1 <= x0 || y1 <= y0) return;
    endPass();
    const origin = [x0 * scene.n, y0 * scene.n];
    open().copyTextureToTexture({ texture: scene.texture, origin }, { texture: scene.backdrop, origin },
      [(x1 - x0) * scene.n, (y1 - y0) * scene.n]);
    stats.syncs++;
  }

  // Where the lights fall, for the draws that follow. still: of a kept frame's way.
  function drawLamps(lights, still = 0) {
    if (!scene?.fires) return;
    endPass();
    const count = lightList.fill(lampValues, lights, still, scene.width, scene.height, performance.now());
    stats.lights = count;
    device.queue.writeBuffer(gpu.lampValues, 0, lampValues);
    const pipeline = gpu.pipes.lamps();
    scene.lampGroup ??= bind(pipeline.getBindGroupLayout(0), [{ buffer: gpu.lampValues }]);
    const p = open().beginRenderPass({ colorAttachments: [{ view: scene.lampView, loadOp: 'clear', storeOp: 'store' }],
      ...timedAs('lamps') });
    p.setPipeline(pipeline);
    p.setBindGroup(0, scene.lampGroup);
    p.draw(3);
    p.end();
  }

  // The world is drawn and no panel or text yet: kept while an enhancement asks for it.
  function worldDrawn() {
    worldPast = true;
    if (!enhancer.wantsWorld()) return;
    endPass();
    worldTextures();
    finish(open(), scene.world.next, { writes: gpu.sceneTimer?.writes('world') });
    if (wantsAdded()) finish(open(), scene.world.addedNext, { added: true, writes: gpu.sceneTimer?.writes('added') });
    scene.seen = true;
  }

  // The full-screen background of a menu has just been drawn: the scene as it is now.
  function bareDrawn(background) {
    if (!scene.bare) return;
    endPass();
    if (scene.colour) finish(open(), scene.bare.createView());
    else open().copyTextureToTexture({ texture: scene.texture }, { texture: scene.bare }, scene.size);
    scene.marked = background;
  }

  // ---- the kept frame (kept.mjs)
  let plainDrawing = false;  // a frame that is not kept is part drawn
  let played = '';           // what the kept frame was last drawn with
  let cut = [0, 0, 0];       // what tiles are cut to
  const STEPS = { sync: copyUnder, world: worldDrawn, bare: bareDrawn };

  // The water's time (scene-wgsl.mjs, View.water): 0 without it, and it stands still for who asks
  // for less motion.
  const calm = matchMedia('(prefers-reduced-motion: reduce)');
  const waterAt = () => (!scene.colour || !settings.value.water ? 0 : 1 + (calm.matches ? 0 : performance.now() / 1000 % 64));
  const WATER_MS = 50;  // how often a standing picture with water is drawn again

  function play(frame, steps, { still = 0, fine = false, mouse = [0, 0] } = {}) {
    fitPages();
    const viewWords = new Float32Array([scene.width, scene.height, scene.n, scene.m, still, fine ? 1 : 0, ...mouse, ...cut, waterAt()]);
    device.queue.writeBuffer(gpu.drawView, 0, viewWords);
    drawLamps(frame.about?.lights ?? [], still);
    let early = drawEarly(frame, steps, viewWords);
    worldPast = false;
    for (const [name, ...of] of steps) {
      if (name === 'draws') drawRuns(frame.buffer, of[0], of[2], early);
      else STEPS[name](...of);
      if (name === 'world') early = null;  // the panels are lit by nothing
    }
    endPass();
  }

  // Draws the kept frame for a refresh, unless it would be the same picture again.
  function drawKept(now) {
    const frame = gpu.kept.shown;
    if (!frame || !scene || plainDrawing || gpu.kept.arriving?.spoilt) return;
    const { moves, fine, mouse, tick, late } = frame.about;
    const still = moves ? left(now, tick, late) : 0;
    views();
    const at = words[base / 4 + HEAD.mouse] | 0;
    // Water moves by itself.
    const water = frame.about.water && settings.value.water && !calm.matches ? Math.floor(now / WATER_MS) : 0;
    const key = `${stats.keptFrames} ${still} ${at} ${water}`;
    if (moves) stats.moving++;
    if (key === played && !scene.resize) {
      if (moves) stats.outrun++;
      return;
    }
    played = key;
    // Not while the next one is arriving, whose draws are made out for the scene as it is.
    if (!gpu.kept.arriving) fitChoice();
    if (!gpu.kept.shown) return;
    const { place: end } = frame.about;
    place = end && { ...end, x: end.x + still * end.beforeX, y: end.y + still * end.beforeY };
    const { drift } = frame.about;
    adrift = drift && { x: drift.x + still * drift.beforeX, y: drift.y + still * drift.beforeY };
    play(frame, frame.steps, { still, fine, mouse: [(at << 16 >> 16) - mouse[0], (at >> 16) - mouse[1]] });
    finishFrame(false);
  }

  // How far the camera has gone since a tick ago, by the first floor among count instances from word
  // w: the game says where the camera is only outdoors, and what hangs in the air (air.mjs) is to stay
  // where it is indoors too. Null: no floor here.
  function floorMoved(w, count) {
    for (let i = 0; i < count; i++, w += INSTANCE_BYTES / 4) {
      const flags = words[w + 5];
      if (((flags >>> 20) & 15) !== FLOOR) continue;
      if (!(flags & 0x8000)) return [0, 0];
      const from = words[w + 16] | 0;
      // Four corners: where the first was. Else by how much the whole draw stood off, in eighths.
      const now = flags & 0x4000 ? words[w] | 0 : 0;
      const scale = flags & 0x4000 && !(words[w + 3] & 0x4000) ? 1 : 0.125;
      return [((from << 16 >> 16) - (now << 16 >> 16)) * scale, ((from >> 16) - (now >> 16)) * scale];
    }
    return null;
  }
  let moved = null;                  // by the floor of the frame arriving
  const drifted = { x: 0, y: 0 };    // all of it, added up

  function endKept(w) {
    const frame = gpu.kept.arriving;
    const [x, y, width, height, mode, us, how, mouseX, mouseY, ...clip] = Array.from(words.subarray(w, w + 12), (v) => v | 0);
    stats.recordMs = mean(recordSamples, us / 1000);
    // Not aligned to its eight bytes in the ring.
    const tick = new Float64Array(bytes.slice((w + 12) * 4, (w + 14) * 4).buffer)[0] - performance.timeOrigin;
    view = [x, y, width, height, mode];
    cut = clip;
    let drift = null;
    if (moved) {
      drifted.x = (drifted.x + moved[0] + DRIFT_PERIOD) % DRIFT_PERIOD;
      drifted.y = (drifted.y + moved[1] + DRIFT_PERIOD) % DRIFT_PERIOD;
      drift = { ...drifted, beforeX: -moved[0], beforeY: -moved[1] };
    }
    const lights = lightList.next(arrivingLights, moved);
    arrivingLights = [];
    gpu.kept.end({ moves: !!(how & 1), fine: !!(how & 2), water: !!(how & 4), mouse: [mouseX, mouseY], tick, place: placeAt(w + 14), drift, lights }, performance.now());
    ({ place } = frame.about);
    ({ drift: adrift } = frame.about);
    stats.lateMs = frame.about.late;
    stats.keptFrames++;
    if (checking && !frame.spoilt && !document.hidden) checkKept(frame);
    if (frame.spoilt) {
      play(frame, frame.steps);
      finishFrame(false);
      gpu.kept.drop();
    } else if (document.hidden) {
      submit();
      device.queue.submit([]);  // or what was uploaded would be held until the tab is back
    }
  }

  function setScene(width, height) {
    submit();
    played = '';
    for (const t of scene?.made ?? []) t.destroy();
    const want = wanted(width, height);
    const { size, lit, times, colour, glow } = want;
    const [n, m] = [size[0] / width, size[1] / height];
    const made = [];
    const { RENDER_ATTACHMENT: DRAWN, TEXTURE_BINDING: READ, COPY_SRC: FROM, COPY_DST: TO } = GPUTextureUsage;
    const make = (textureFormat, usage) => {
      const t = device.createTexture({ size, format: textureFormat, usage });
      made.push(t);
      return t;
    };
    // A kept frame points at pages that are gone then.
    if (gpu.enlarger.choose(times, !!times && colour, want)) gpu.kept.drop();
    // front: the finished picture. frontFormat is also that of every copy of it.
    const frontFormat = want.bright ? 'rgba16float' : 'rgba8unorm';
    const texture = make(colour ? 'rgba16float' : 'rg8uint', DRAWN | FROM | READ);
    const front = make(frontFormat, DRAWN | READ);
    scene = { ...want, key: JSON.stringify(want), width, height, n, m, made, make, texture, view: texture.createView(),
      frontFormat, frontView: front.createView(), put: null, done: false };
    if (colour) {
      scene.added = glow ? make('rgba8unorm', DRAWN | READ) : null;
      scene.targets = [scene.view, ...(glow ? [scene.added.createView()] : [])];
    } else {
      scene.backdrop = make('rg8uint', READ | TO);
      // The light's colour, as what it takes from each channel, so that new is white.
      scene.tintView = lit ? make('rgba8unorm', DRAWN | READ).createView() : null;
      scene.targets = [scene.view, ...(lit ? [scene.tintView] : [])];
    }
    stats.light = lit ? 'on' : checking ? 'off: -gpucheck compares with the software renderer, which has none' : 'off';
    stats.scene = want;
    device.queue.writeBuffer(gpu.drawView, 0, new Float32Array([width, height, n, m, 0, 0, 0, 0, 0, 0, 0, 0]));
    // For the enhancements, made when first asked for: the picture before panels and text, and
    // the glow's source, of the frame being drawn and of the frame shown.
    scene.world = null; scene.seen = false; scene.marks = false;
    // A menu's painting: the bare background the frame drew, and for the frame shown, that and the
    // frame's indices (the scene itself is being drawn into again by then).
    scene.bare = null; scene.marked = 0; scene.painted = 0;
    scene.paint = { indexed: null, bare: null, group: null, colour: null, of: 0 };
    if (width === BARE_WIDTH && height === BARE_HEIGHT) {
      const copy = () => make(colour ? frontFormat : 'rg8uint', READ | TO | FROM | DRAWN);
      scene.bare = copy(); scene.paint.bare = copy();
      if (!colour) scene.paint.indexed = copy();
    }
    const small = (format, w, h) => {
      const t = device.createTexture({ size: [w, h], format, usage: DRAWN | READ });
      made.push(t);
      return t.createView();
    };
    if (want.shaped) {
      const [w, h] = [Math.ceil(width / GROUND), Math.ceil(height / GROUND)];
      scene.groundView = small('rgba8unorm', w, h);
      scene.slantView = small('rgba16float', w, h * 2);
    }
    if (want.soft) scene.maskView = small('rgba8unorm', width, height);
    // Twice as high: how much light, and below it from where (lights.mjs).
    if (want.fires) scene.lampView = small('rgba16float', Math.ceil(width / LAMP_SCALE), 2 * Math.ceil(height / LAMP_SCALE));
    makeGroups();
    scene.scaleGroup = bind(gpu.scale.layout, [scene.frontView, gpu.sampler, { buffer: gpu.viewValues }]);
  }

  function bind(layout, resources) {
    return device.createBindGroup({ layout, entries: resources.map((resource, binding) => ({ binding, resource })) });
  }

  // What the scene's draws read, the enlarger's pages as they are now: for the scene itself, and for
  // the two pictures drawn before it.
  function makeGroups() {
    scene.pages = gpu.enlarger.version;
    scene.group = sceneGroup(gpu.drawView, scene.slantView, scene.maskView);
    if (scene.shaped) scene.groundGroup = sceneGroup(gpu.groundView);
    if (scene.soft) scene.maskGroup = sceneGroup(gpu.maskView);
    scene.standGroup = null;  // made when next drawn
  }
  // walled: the shadows' mask, for the draws that are not into it.
  function sceneGroup(values, ground = gpu.noColours, walled = gpu.noColours) {
    const pages = gpu.enlarger.views().map((resource, i) => ({ binding: PAGE_BINDING + i, resource }));
    const [atlas, tables, palette] = [gpu.atlas.createView({ dimension: '2d-array' }), gpu.tables.createView(), gpu.palette.createView()];
    const under = scene.colour ? gpu.noIndices : scene.backdrop.createView();
    return device.createBindGroup({ layout: gpu.pipes.drawLayout, entries: [
      ...[{ buffer: values }, atlas, tables, under, palette, ground, gpu.sampler, scene.lampView ?? gpu.noColours, walled]
        .map((resource, binding) => ({ binding, resource })),
      ...pages] });
  }
  function fitPages() {
    if (scene.pages === gpu.enlarger.version) return;
    makeGroups();
    pass?.setBindGroup(0, scene.group);
  }

  // The draws at a place in the game's memory, as writeBuffer takes them: those bytes themselves, or
  // with enlarged pictures a copy that points at them.
  function instancesAt(p, count) {
    const patched = gpu.enlarger.patch(words, p / 4, count);
    return patched ? [new Uint8Array(patched.buffer, 0, patched.byteLength), 0, patched.byteLength] : [bytes, p, count * INSTANCE_BYTES];
  }

  // A new choice takes effect at a frame's first draw: the game redraws every frame.
  function fitChoice() {
    if (scene?.resize) setScene(scene.width, scene.height);
  }

  // The scene as it is now, as a finished picture into a view of its size. added: only the light
  // that was drawn (the glow's source).
  function finish(enc, into, { added = false, writes } = {}) {
    if (scene.colour) {
      if (added && !scene.added) return;
      const plain = added || !scene.bright;
      whole(enc, gpu.pipes.resolve(added ? 'rgba8unorm' : scene.frontFormat, !plain && !scene.raw, !added && scene.raw),[added ? scene.targets[1] : scene.view], into, writes);
    } else {
      whole(enc, gpu.pipes.finished(scene.lit, added), [scene.view, gpu.palette.createView(), scene.tintView], into, writes);
    }
  }

  // A pass over the whole of a view. A null resource is one the pipeline does not have.
  function whole(enc, pipeline, resources, into, writes) {
    const p = enc.beginRenderPass({ colorAttachments: [{ view: into, loadOp: 'clear', storeOp: 'store' }], ...(writes && { timestampWrites: writes }) });
    p.setPipeline(pipeline);
    p.setBindGroup(0, device.createBindGroup({ layout: pipeline.getBindGroupLayout(0),
      entries: resources.map((resource, binding) => ({ binding, resource })).filter((e) => e.resource) }));
    p.draw(3); p.end();
  }

  function worldTextures() {
    if (scene.world) return scene.world;
    const make = (textureFormat) => {
      const texture = scene.make(textureFormat, GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.RENDER_ATTACHMENT);
      return texture.createView();
    };
    scene.world = { next: make(scene.frontFormat), addedNext: make('rgba8unorm'), world: make(scene.frontFormat), added: make('rgba8unorm') };
    return scene.world;
  }

  // ---- the check against the software renderer
  let expected = null;  // { width, height, pixels } for the frame being drawn
  // found: what the count goes into.
  async function compare(buffer, row, { width, height, pixels }, found = stats) {
    const made = device;
    try {
      await buffer.mapAsync(GPUMapMode.READ);
      const got = new Uint8Array(buffer.getMappedRange());
      let differing = 0; let box = null;
      for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
          const i = y * row + x * 2;
          if (got[i] === pixels[y * width + x]) continue;
          differing++;
          const name = `${KINDS[got[i + 1] >> 4]} mode ${got[i + 1] & 15}`;
          found.classes[name] = (found.classes[name] ?? 0) + 1;
          box = box ? [Math.min(box[0], x), Math.min(box[1], y), Math.max(box[2], x), Math.max(box[3], y)] : [x, y, x, y];
        }
      }
      found.checkedFrames++;
      if (differing) {
        found.differingFrames++;
        found.differingPixels += differing;
        found.firstDiffering ??= { frame: stats.frames, pixels: differing, box };
      }
    } catch (e) {
      // A frame that was on its way when the device was lost has nothing to compare.
      const lost = await Promise.race([made.lost.then(() => true), new Promise((ok) => setTimeout(ok, 100, false))]);
      if (!lost) console.error('WebGPU check:', e.message);
    }
    buffer.destroy();
  }

  // The kept frame against the software renderer's picture of its tick: where the tick has everything
  // it is to be the same, but for a few pixels at an edge (what is about to come into view is drawn a
  // little before the tick has it) and a sprite whose finer picture was loaded since. Moved a whole
  // step back it is to be nearer the tick before than this tick is: the rest is what is animated,
  // the light, and what came into view.
  let ticks = [];  // the software renderer's pictures of this tick and the one before
  function checkKept(frame) {
    const [tick, before] = ticks;
    if (!tick || scene.n > 1 || scene.colour || tick.width !== scene.width || tick.height !== scene.height) return;
    const none = () => ({ checkedFrames: 0, differingFrames: 0, differingPixels: 0, classes: {} });
    const found = stats.kept ??= { standing: none(), movedBack: none(), notMoved: none() };
    const drawn = (still, want, into) => {
      play(frame, frame.steps, { still });
      const row = Math.ceil(scene.width * 2 / 256) * 256;
      const buffer = device.createBuffer({ size: row * scene.height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      open().copyTextureToBuffer({ texture: scene.texture }, { buffer, bytesPerRow: row }, [scene.width, scene.height]);
      submit();
      compare(buffer, row, want, into);
    };
    drawn(0, tick, found.standing);
    if (!frame.about.moves || before?.width !== tick.width || before.height !== tick.height) return;
    drawn(1, before, found.movedBack);
    drawn(0, before, found.notMoved);
    played = '';
  }

  // A tick's picture that is not shown (frames are drawn between ticks): only its check runs.
  function heldFrame() {
    ticks = expected ? [expected, ticks[0]] : [];
    // Its world is not the next shown frame's: that frame sends its own mark.
    if (scene) scene.seen = false;
    if (expected && scene && scene.n > 1) stats.notCompared = 'the scene is drawn at a higher detail';
    if (expected && scene && scene.n === 1 && expected.width === scene.width && expected.height === scene.height) {
      const row = Math.ceil(scene.width * 2 / 256) * 256;
      const buffer = device.createBuffer({ size: row * scene.height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      endPass();
      open().copyTextureToBuffer({ texture: scene.texture }, { buffer, bytesPerRow: row }, [scene.width, scene.height]);
      submit();
      compare(buffer, row, expected);
    }
    expected = null;
  }

  // Nothing is drawn while the tab is hidden; pictures, tables and the palette are still uploaded.
  // Chosen at a frame's first drawing, so that none is half drawn.
  let unseen = null;
  const hidden = () => (unseen ??= document.hidden);
  function unseenFrame() {
    expected = null;
    if (scene) { scene.seen = false; scene.marked = 0; }
    submit();
    device.queue.submit([]);  // or what was uploaded would be held until the tab is back
  }

  // The game waits on this count: at most two frames unfinished.
  function frameDone() {
    views();
    Atomics.add(words, base / 4 + HEAD.framesDone, 1);
    Atomics.notify(ints, base / 4 + HEAD.framesDone);
  }

  // counted: the game sent it to be drawn once, and waits for it.
  function finishFrame(counted = true) {
    endPass();
    // Every frame the game sent is counted, one without a scene too (before the first BeginScene).
    if (!scene) { frameDone(); return; }
    const enc = open();
    finish(enc, scene.frontView, { writes: gpu.sceneTimer?.writes('finish') ?? (timing ? { querySet: gpu.queries, endOfPassWriteIndex: 1 } : undefined) });
    // The world and the glow's source of the frame that is complete now.
    scene.marks = scene.seen;
    if (scene.seen) {
      const { next, addedNext, world, added } = scene.world;
      scene.world = { next: world, addedNext: added, world: next, added: addedNext };
      scene.seen = false;
    }
    let check = null;
    // At a higher detail the scene is not the software renderer's to compare with.
    if (expected && scene.n > 1) stats.notCompared = 'the scene is drawn at a higher detail';
    if (expected && scene.n === 1 && expected.width === scene.width && expected.height === scene.height) {
      const row = Math.ceil(scene.width * 2 / 256) * 256;
      const buffer = device.createBuffer({ size: row * scene.height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      enc.copyTextureToBuffer({ texture: scene.texture }, { buffer, bytesPerRow: row }, [scene.width, scene.height]);
      check = { buffer, row, want: expected };
    }
    expected = null;
    scene.painted = scene.marked;
    scene.marked = 0;
    if (scene.painted) {
      if (!scene.colour) enc.copyTextureToTexture({ texture: scene.texture }, { texture: scene.paint.indexed }, scene.size);
      enc.copyTextureToTexture({ texture: scene.bare }, { texture: scene.paint.bare }, scene.size);
    }
    scene.done = true;
    scene.resize = scene.key !== JSON.stringify(wanted(scene.width, scene.height));
    let timed = null;
    if (timing) {
      timed = gpu.timings.pop() ?? {
        resolve: device.createBuffer({ size: 16, usage: GPUBufferUsage.QUERY_RESOLVE | GPUBufferUsage.COPY_SRC }),
        read: device.createBuffer({ size: 16, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ }) };
      enc.resolveQuerySet(gpu.queries, 0, 2, timed.resolve, 0);
      enc.copyBufferToBuffer(timed.resolve, 0, timed.read, 0, 16);
      timing = false;
    }
    submit();
    // Of a kept frame, when the next one comes (OP.keep).
    if (counted) gpu.enlarger.frame();
    if (check) compare(check.buffer, check.row, check.want);
    if (timed) {
      const pool = gpu.timings;
      timed.read.mapAsync(GPUMapMode.READ).then(() => {
        const [from, to] = new BigUint64Array(timed.read.getMappedRange());
        if (to > from && to - from < 1_000_000_000n) stats.gpuMs = mean(gpuSamples, Number(to - from) / 1e6);
        timed.read.unmap();
        pool.push(timed);
      }).catch(() => {});
    }
    const sent = performance.now();
    device.queue.onSubmittedWorkDone().finally(() => {
      stats.doneMs = mean(doneSamples, performance.now() - sent);
      if (counted) frameDone();
    });
    stats.frames++;
    times.push(performance.now());
    if (times.length > 600) times.shift();
  }

  // One record at address p (after its head). Returns a promise when the next must wait.
  function execute(op, p, length) {
    const w = p / 4;
    switch (op) {
      case OP.scene:
        gpu.kept.drop();
        setScene(words[w], words[w + 1]);
        break;
      case OP.mode: {
        const colour = !!(words[w] & MODE_COLOUR);
        if (colour === inColour) break;
        inColour = colour;
        gpu.kept.drop();  // its records are for the other scene
        if (scene) setScene(scene.width, scene.height);
        break;
      }
      case OP.picture: {
        const [layer, x, y, width, height] = words.subarray(w, w + 5);
        device.queue.writeTexture({ texture: gpu.atlas, origin: [x, y, layer] },
          bytes, { offset: p + 20, bytesPerRow: width * 2 }, [width, height]);
        gpu.enlarger.arrived(layer, x, y, width, height, bytes, p + 20);
        stats.pictures++;
        break;
      }
      case OP.table: {
        const [row, rows] = words.subarray(w, w + 2);
        device.queue.writeTexture({ texture: gpu.tables, origin: [0, row] },
          bytes, { offset: p + 8, bytesPerRow: 256 }, [256, rows]);
        stats.tableRows += rows;
        break;
      }
      case OP.draws: {
        const count = words[w]; const runs = words[w + 1];
        const size = count * INSTANCE_BYTES;
        if (gpu.kept.arriving) {
          if (settings.value.air > 0 || scene?.fires) moved ??= floorMoved((p + 8 + runs * 4) / 4, count);
          const [from, at] = instancesAt(p + 8 + runs * 4, count);
          gpu.kept.draws(from, at, count, Array.from(words.subarray(w + 2, w + 2 + runs)));
          break;
        }
        if (hidden()) break;
        plainDrawing = true;
        fitChoice();
        if (!scene) break;
        if (offset + size > INSTANCE_BUFFER_BYTES) submit();
        // From the game's memory itself: the upload is done with its bytes when it returns, and the
        // ring's tail moves only after that.
        device.queue.writeBuffer(gpu.instances, offset, ...instancesAt(p + 8 + runs * 4, count));
        fitPages();
        drawRuns(gpu.instances, offset / INSTANCE_BYTES, words.subarray(w + 2, w + 2 + runs));
        offset += size;
        break;
      }
      case OP.sync:
        if (gpu.kept.arriving) gpu.kept.step('sync', ...words.subarray(w, w + 4));
        else if (scene && !hidden()) copyUnder(...words.subarray(w, w + 4));
        break;
      case OP.world:
        gpu.enlarger.worldDrawn();
        if (gpu.kept.arriving) gpu.kept.step('world');
        else if (scene && !hidden()) worldDrawn();
        break;
      case OP.lights: {
        const lights = readLights(words, w);
        // A kept frame's are drawn with it. Else they come after the world they are for, and light
        // the next one: a tick late, where nothing between ticks moves.
        if (gpu.kept.arriving) arrivingLights = lights;
        else plainLights = lightList.next(lights);
        break;
      }
      case OP.bare:
        if (gpu.kept.arriving) gpu.kept.step('bare', words[w]);
        else if (scene && !hidden()) bareDrawn(words[w]);
        break;
      case OP.keep:
        submit();
        // Once a tick, however often its picture is drawn. What the one on the screen shows may have
        // been moved to other pages by it: that one is not drawn again then.
        if (gpu.enlarger.frame()) gpu.kept.drop();
        gpu.kept.begin();
        moved = null;
        break;
      case OP.kept:
        gpu.enlarger.frameEnded();
        // None arriving: the device was lost on the way.
        if (gpu.kept.arriving && scene) endKept(w);
        frameDone();
        break;
      case OP.palette:
        submit();
        palette = bytes.slice(p, p + 1024);
        device.queue.writeTexture({ texture: gpu.palette }, palette, { bytesPerRow: 1024 }, [256, 1]);
        gpu.enlarger.palette(palette);
        break;
      case OP.check: {
        const [width, height] = words.subarray(w, w + 2);
        expected = { width, height, pixels: bytes.slice(p + 8, p + 8 + width * height) };
        break;
      }
      case OP.held:
        if (hidden()) unseenFrame(); else heldFrame();
        unseen = null;
        plainDrawing = false;
        break;
      case OP.frame:
        gpu.enlarger.frameEnded();
        gpu.kept.drop();
        plainDrawing = false;
        view = Array.from(words.subarray(w, w + 5), (v) => v | 0);
        // Panels and text are over; the next world is lit by what this one told.
        worldPast = false;
        if (scene && !hidden()) drawLamps(plainLights);
        plainLights = [];
        // What the game's thread took to record the frame, in us.
        stats.recordMs = mean(recordSamples, words[w + 5] / 1000);
        place = placeAt(w + 6);
        adrift = null;
        // The world with neither its shadows' mask nor the ground's light: there should be none (SmoothFrames.cpp).
        if (scene?.seen) stats.plainWorlds++;
        if (hidden()) { unseenFrame(); frameDone(); } else finishFrame();
        unseen = null;
        break;
      case OP.submit:
        // What was recorded so far may use what comes next is to be written over: the frame that is
        // on the screen, and with a 1 the one arriving, which is then drawn as it comes.
        gpu.kept.drop();
        if (gpu.kept.arriving && words[w] && scene && !document.hidden) play(gpu.kept.arriving, gpu.kept.spoil());
        submit();
        break;
      case OP.read:
        return readScene(words[w] + words[w + 1] * 2 ** 32).finally(() => {
          views();
          Atomics.add(words, base / 4 + HEAD.readsDone, 1);
          Atomics.notify(ints, base / 4 + HEAD.readsDone);
        });
      default:
        console.error(`renderer: command ${op} of ${length} bytes is not known`);
    }
    return null;
  }

  // The palette's entry nearest to a colour, for each five bits of red, green and blue.
  let nearest = null;
  function nearestIndex(r, g, b) {
    if (nearest?.palette !== palette) nearest = { palette, of: new Int16Array(32768).fill(-1) };
    const key = (r >> 3) << 10 | (g >> 3) << 5 | b >> 3;
    if (nearest.of[key] < 0) {
      let best = 0; let least = Infinity;
      for (let i = 0; i < 256; i++) {
        const d = (palette[i * 4 + 2] - r) ** 2 + (palette[i * 4 + 1] - g) ** 2 + (palette[i * 4] - b) ** 2;
        if (d < least) { least = d; best = i; }
      }
      nearest.of[key] = best;
    }
    return nearest.of[key];
  }

  // The scene's indices into the game's memory, rows packed. In full colour, the nearest there are.
  async function readScene(address) {
    if (!scene) return;
    const { width, height, n, m, size, colour } = scene;
    const each = colour ? 4 : 2;
    const row = Math.ceil(size[0] * each / 256) * 256;
    const buffer = device.createBuffer({ size: row * size[1], usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
    const made = device;
    endPass();
    let from = scene.texture;
    if (colour) {
      from = device.createTexture({ size, format: 'rgba8unorm', usage: GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC });
      whole(open(), gpu.pipes.resolve('rgba8unorm', false), [scene.view], from.createView());
    }
    open().copyTextureToBuffer({ texture: from }, { buffer, bytesPerRow: row }, size);
    submit();
    if (colour) from.destroy();
    try {
      await buffer.mapAsync(GPUMapMode.READ);
      const got = new Uint8Array(buffer.getMappedRange());
      views();
      for (let y = 0; y < height; y++) {
        // At a higher detail, the scene pixel in the middle of each game pixel.
        for (let x = 0; x < width; x++) {
          const at = Math.floor((y + 0.5) * m) * row + Math.floor((x + 0.5) * n) * each;
          bytes[address + y * width + x] = colour ? nearestIndex(got[at], got[at + 1], got[at + 2]) : got[at];
        }
      }
    } catch (e) {
      // As compare(): a read on its way when the device was lost is not an error.
      const lost = await Promise.race([made.lost.then(() => true), new Promise((ok) => setTimeout(ok, 100, false))]);
      if (!lost) console.error('WebGPU readback:', e.message);
    }
    buffer.destroy();
  }

  // A turn of the event loop: a message, which a hidden tab does not throttle as it does timers.
  const channel = new MessageChannel();
  let resume = null;
  channel.port1.onmessage = () => resume();
  const turn = () => new Promise((ok) => { resume = ok; channel.port2.postMessage(0); });

  // Executes what has been written, then sleeps until more is; the page's other work gets a turn
  // at the end of a frame.
  async function pump() {
    let spent = 0; let yielded = 0;
    for (;;) {
      views();
      const header = base / 4;
      const head = Atomics.load(words, header + HEAD.head) >>> 0;
      let tail = Atomics.load(words, header + HEAD.tail) >>> 0;
      const ringBytes = words[header + HEAD.ringBytes];
      let began = performance.now();
      while (tail !== head) {
        views();
        const at = tail & (ringBytes - 1);
        const from = base + HEADER_BYTES + at;
        const op = words[from / 4];
        let length = ringBytes - at;
        if (op !== OP.wrap) {
          length = words[from / 4 + 1];
          const waiting = execute(op, from + 8, length);
          if (waiting) await waiting;
        }
        tail = (tail + length) >>> 0;
        Atomics.store(words, header + HEAD.tail, tail);
        Atomics.notify(ints, header + HEAD.tail);
        if (op === OP.frame || op === OP.kept) {
          const now = performance.now();
          stats.executeMs = mean(spentMs, spent + now - began);
          spent = 0;
          began = now;
          if (now - yielded > 4) {
            await turn();
            began = yielded = performance.now();
          }
        }
      }
      spent += performance.now() - began;
      const wait = Atomics.waitAsync(ints, header + HEAD.head, head | 0);
      if (wait.async) await wait.value;
    }
  }

  // ---- the videos
  // A video's pictures are 32-bit frames the software driver presents (WebHost.cpp), in the
  // window layer's mailbox and not in the ring. The video is over at the next frame of the ring.
  //
  // The mailbox keeps only the newest picture, and the GPU's word that it has finished one can
  // come a second late while the pictures go on coming. So the page takes each one at a refresh,
  // whatever the GPU is doing, and shows them in turn. The sound is the clock: after a wait, those
  // too far behind it to be worth showing are passed over and counted (video-sync.mjs). The game
  // is not made to wait for the page: its thread also feeds the sound, and a page that is hidden or
  // has lost its device would then hold the video up.
  const WAITING = 4;  // pictures: more than the lateness allowed at any video's rate, with no sound to go by
  let mailbox = 0; let mailboxFront = 2; let sync = null;
  let movie = null;  // { texture, group, width, height, view, frames }: the video picture on screen
  let pictures = [];  // taken and not yet shown, oldest first
  let taking = null;  // the timer that empties the mailbox
  let heard = -Infinity;  // when it last held a video's picture

  function skipPicture() {
    const { stamp } = pictures.shift();
    if (stamp) sync?.skip(stamp);
  }

  // At a refresh, and on a timer as well: refreshes can be further apart than the pictures.
  function takeVideo() {
    fetchVideo();
    while (pictures.length && (pictures[0].frames !== stats.frames  // its video is over
      || pictures.length > WAITING
      || (pictures.length > 1 && pictures[0].stamp && sync?.tooLate(pictures[0].stamp)))) skipPicture();
    // The timer runs only while a video does: a refresh finds the first picture.
    if (performance.now() - heard < 1000) taking ??= setInterval(takeVideo, 15);
    else if (taking) { clearInterval(taking); taking = null; }
  }

  function fetchVideo() {
    if (!mailbox) return;
    const head = new Uint32Array(memory.buffer, mailbox, HEAD_WORDS);
    if (!(Atomics.load(head, 0) & FRESH)) return;
    mailboxFront = Atomics.exchange(head, 0, mailboxFront) & 3;
    Atomics.add(head, 1, 1);
    Atomics.notify(new Int32Array(memory.buffer, mailbox, 2), 1);
    const slot = mailbox + HEAD_WORDS * 4 + mailboxFront * head[3];
    const [width, height, depth, mode, x, y, w, h, , , , ...stamp] = new Int32Array(memory.buffer, slot, SLOT_HEAD_WORDS);
    if (depth !== 32) return;
    heard = performance.now();
    const at = slot + (SLOT_HEAD_WORDS + PALETTE_WORDS) * 4;
    pictures.push({ width, height, view: [x, y, w, h, mode], frames: stats.frames,
      pixels: new Uint8Array(memory.buffer).slice(at, at + width * height * 4),
      // WebHost_VideoSend's stamp, for video-sync.mjs.
      stamp: stamp[0] ? stamp.slice(0, 4).map((v) => v >>> 0) : null });
  }

  // The picture to show now, in its texture; null with none waiting.
  function nextPicture() {
    const next = pictures.shift();
    if (!next) return null;
    const { width, height } = next;
    if (movie?.width !== width || movie?.height !== height) {
      movie?.texture.destroy();
      const texture = device.createTexture({ size: [width, height], format: 'bgra8unorm',
        usage: GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST });
      movie = { texture, width, height, group: bind(gpu.scale.layout, [texture.createView(), gpu.sampler,
        { buffer: gpu.viewValues }]) };
    }
    device.queue.writeTexture({ texture: movie.texture }, next.pixels, { bytesPerRow: width * 4 }, [width, height]);
    movie.view = next.view;
    movie.frames = next.frames;
    return next;
  }

  // ---- the canvas
  let shown = 0; let look = null; let asked = null; let drawn = '';
  let stopped = false; let inFlight = 0; let refreshes = 0; let refreshed = 0; let finished = null;
  const videoTimes = [];
  const refreshMs = createRefresh();

  // What the game's thread is to know before its next frame (wgStream.cpp, nWishes).
  function tellGame(now) {
    views();
    const v = settings.value;
    if (preparedFor !== settings.chosen) prepare();
    stats.refreshMs = refreshMs(now);
    // Finer than a pixel only where the scene has places between them: at the game's own detail in
    // the game's own colours a draw stands on whole pixels, as ever.
    Atomics.store(words, base / 4 + HEAD.wishes, (v.colour && !checking ? WISH.colour : 0) | (v.colour || v.detail > 1 ? WISH.fine : 0));
  }

  // Less of the player's enhancements while the GPU is too slow for them (quality.mjs).
  const governor = createGovernor(levelMemory(globalThis.localStorage,
    () => `${device.card?.vendor} ${device.card?.architecture} ${device.card?.device} ${device.card?.description}`));
  let judged = '';
  const gap = createGaps(stats.gaps);
  function keepUp(now, moves, passedOver) {
    gap(now, moves, stats.drawn);
    const { chosen } = settings;
    if (!chosen.auto) { settings.lessen(0); return; }
    // Colour vision and HDR brightness cost nothing: the card's level is the same with them.
    const of = `${canvas.width}x${canvas.height} ${JSON.stringify({ ...chosen, vision: 0, peak: 0 })}`;
    if (of !== judged) { judged = of; governor.reset(of); settings.lessen(governor.level); }
    if (!stats.refreshMs) return;
    // At a size where the first step changes nothing it is passed over.
    const [width, height] = steady.key.split('x');
    const shown = steady.shown ? Math.min(steady.shown[0] / width, steady.shown[1] / height) : 0;
    const has = chosen.fit ? { ...chosen, detail: Math.min(Math.max(shown, 1), chosen.detail), over: chosen.over && shown < 1.5 } : chosen;
    const level = governor.feed({ now, refreshMs: stats.refreshMs, moves, passedOver }, has);
    if (level !== settings.level) {
      console.info(`renderer: enhancements at level ${level} of ${LOWEST} less (${stats.passedOver} of ${stats.moving} refreshes passed over so far)`);
      settings.lessen(level);
      stats.levelChanges++;
    }
  }

  // The canvas drawn by encode(encoder, its view), and what was asked about it.
  function show(encode, stamp) {
    const out = frameTexture(device, context, canvas, format);
    const enc = device.createCommandEncoder();
    encode(enc, out.createView());
    const taken = gpu.canvasTimer?.resolve(enc);
    let seen = null;
    if (look) {
      const row = Math.ceil(out.width * (format === 'rgba16float' ? 8 : 4) / 256) * 256;
      const buffer = device.createBuffer({ size: row * out.height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      enc.copyTextureToBuffer({ texture: out }, { buffer, bytesPerRow: row }, [out.width, out.height]);
      seen = { out: buffer, row, width: out.width, height: out.height, format, ...look };
      look = null;
    }
    device.queue.submit([enc.finish()]);
    taken?.();
    inFlight++;
    device.queue.onSubmittedWorkDone().finally(() => {
      inFlight--;
      finished = performance.now();
      if (stamp) sync?.(stamp);
    });
    stats.drawn++;
    if (seen) develop(seen);
    return out;
  }

  // One triangle over the canvas, black where the pipeline draws nothing.
  function cover(enc, target, pipeline, group) {
    const p = enc.beginRenderPass({ colorAttachments: [{ view: target, loadOp: 'clear', clearValue: [0, 0, 0, 1], storeOp: 'store' }],
      timestampWrites: gpu.canvasTimer?.writes('canvas') });
    p.setPipeline(pipeline.get()); p.setBindGroup(0, group); p.draw(3); p.end();
  }

  // The game's gamma and contrast (present.mjs, TONE_WORD), for the last pass.
  const toneWord = () => (mailbox ? Atomics.load(new Uint32Array(memory.buffer, mailbox, HEAD_WORDS), TONE_WORD) : 0);
  function scaled([x, y, w, h, mode], width, height) {
    return viewValues(...placed(x, y, w, h, canvas.width, canvas.height), width, height, mode, toneWord());
  }

  async function present(now) {
    if (stopped) return;
    requestAnimationFrame(present);
    refreshes++;
    refreshed = performance.now();
    tellGame(now);
    takeVideo();
    // As many in flight as of the game's frames: where the done signal takes longer to come than a
    // picture lasts, with one in flight the excess pictures would be passed over.
    if (canvas.width && canvas.height && inFlight < IN_FLIGHT) {
      const fresh = nextPicture();
      if (movie && movie.frames === stats.frames && (fresh || look)) {
        show((enc, target) => {
          device.queue.writeBuffer(gpu.viewValues, 0, scaled(movie.view, movie.width, movie.height));
          cover(enc, target, gpu.scale, movie.group);
        }, fresh?.stamp);
        if (fresh) { videoTimes.push(performance.now()); if (videoTimes.length > 600) videoTimes.shift(); stats.fps = rate(videoTimes); }
        shown = -1;  // the game's next frame is drawn again
        return;
      }
    }
    if (pictures.length || (movie && movie.frames === stats.frames)) return;
    // The canvas has no size before the game's window is made, or after it is gone. Nor is one
    // drawn into while the GPU is behind (present.mjs).
    if (!canvas.width || !canvas.height) return;
    const behind = inFlight >= IN_FLIGHT;
    keepUp(now, !!gpu.kept.shown?.about.moves, behind);
    if (behind) {
      if (gpu.kept.shown?.about.moves) { stats.moving++; stats.passedOver++; }
      return;
    }
    drawKept(now);
    // A standing picture is drawn again for another choice of enhancements or size of canvas.
    const choice = `${settings.version} ${canvas.width}x${canvas.height} ${toneWord()}`;
    const standing = stats.frames === shown && choice === drawn && !look && !asked;
    if (!view || !scene?.done || !stats.frames || (standing && !enhancer.animates(now))) return;
    shown = stats.frames; drawn = choice;
    if (scene.bright !== bright) configure(scene.bright);
    const [width, height] = scene.size;
    const values = scaled(view, width, height);
    const painting = paintings[scene.painted];
    const out = show((enc, target) => {
      if (enhancer.active() || (painting && scene.colour)) {
        let bare = null;
        if (painting) {
          if (scene.colour) {
            bare = scene.paint.bare.createView();
          } else {
            scene.paint.colour ??= scene.make('rgba8unorm', GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.RENDER_ATTACHMENT);
            bare = scene.paint.colour.createView();
            whole(enc, gpu.pipes.finished(false), [scene.paint.bare.createView(), gpu.palette.createView()], bare);
          }
        }
        enhancer.draw(enc, { source: scene.frontView, size: [width, height], game: [scene.width, scene.height],
          world: scene.marks ? scene.world.world : null, added: scene.marks ? scene.world.added : null, scene: true,
          view: values, target, format, bright, raw: scene.raw, tone: values.subarray(8, 12), painting: painting && { ...painting, bare },
          // What stands is of a world only: a menu has no floor.
          air: { canvas: [canvas.width, canvas.height], place, drift: adrift,
            stand: adrift && scene.stood ? scene.stand.view : null, again: standing } });
      } else if (painting) {
        if (scene.paint.of !== scene.painted) {
          scene.paint.of = scene.painted;
          scene.paint.group = bind(gpu.paint.layout, [scene.frontView, gpu.sampler,
            { buffer: gpu.paintView }, painting.view, scene.paint.indexed.createView(), scene.paint.bare.createView()]);
        }
        device.queue.writeBuffer(gpu.paintView, 0, new Float32Array([...values, painting.ox, painting.oy, painting.s, painting.sy]));
        cover(enc, target, gpu.paint, scene.paint.group);
      } else {
        device.queue.writeBuffer(gpu.viewValues, 0, values);
        cover(enc, target, gpu.scale, scene.scaleGroup);
      }
    });
    if (standing) return;  // no new frame was shown: only what moves in the atmosphere
    // The game draws its next frame between ticks only after this.
    views();
    Atomics.add(words, base / 4 + HEAD.framesShown, 1);
    drawTimes.push(performance.now());
    if (drawTimes.length > 600) drawTimes.shift();
    stats.shownFps = rate(drawTimes);  // frames put on the canvas, a second; fps is frames the game made
    stats.fps = rate(times);
    stats.frameMs = spread(times);
    if (asked) { asked({ serial: shown, width: scene.width, height: scene.height, canvas: `${out.width}x${out.height}`, differing: stats.differingPixels }); asked = null; }
  }

  build();
  return {
    stats,
    // As present.mjs's: the page's menu changes its settings.
    get enhancer() { return enhancer; },
    get device() { return device; },
    loadBackgrounds: async (folder) => { paintFolder = folder; await loadPaintings(device, folder, paintings); },
    attach(wasmMemory, address, videoAddress) {
      memory = wasmMemory; base = address; mailbox = videoAddress;
      pump().catch((e) => { console.error('renderer:', e); });
      requestAnimationFrame(present);
    },
    // The sound of a video being played, to measure its picture against (video-sync.mjs).
    listen(heardMs, setLead) { stats.videos = []; sync = createVideoSync(stats.videos, heardMs, setLead); },
    // The next frame presented. "differing" is the whole run's count against the software
    // renderer, in a check run.
    verify: () => new Promise((resolve) => { asked = resolve; shown = -1; }),
    // The canvas as the player sees it, read back from the GPU: a PNG.
    screen: () => new Promise((resolve, reject) => { look = { resolve, reject }; }),
    // As present.mjs's.
    stop() { stopped = true; clearInterval(taking); },
    where: () => ({ presented: stats.frames, taken: shown, refreshes,
      sinceRefreshMs: Math.round(performance.now() - refreshed), inFlight,
      sinceGpuDoneMs: finished && Math.round(performance.now() - finished) }),
  };
}
