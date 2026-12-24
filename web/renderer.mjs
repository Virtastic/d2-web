// The WebGPU renderer's page side. The game's thread records the frame into shared memory
// (Source/D2WebGpu, whose D2WebGpu.h gives the layout); this owns the device and draws it.
//
// The scene is a texture of palette indices at the game's resolution (red: the index; green: the
// class of the draw that wrote it). Every draw is one instanced quad that looks up an 8-bit
// picture and the game's tables; a draw that blends reads the backdrop, a copy of the scene the
// game asks for before the blend that needs it. A finished frame goes through the palette once,
// and the display's refresh scales it into the canvas.
import { SCALE_WGSL, PAINT_WGSL, BARE_WIDTH, BARE_HEIGHT, loadPaintings, develop, viewValues, rate, spread, frameTexture, mean, IN_FLIGHT, FRESH, HEAD_WORDS, SLOT_HEAD_WORDS, PALETTE_WORDS } from './present.mjs';
import { NO_ADAPTER, findAdapter } from './adapter.mjs';
import { placed } from './shape.mjs';
import { createVideoSync } from './video-sync.mjs';
import { createEnhancer, createSettings } from './enhance.mjs';

const OP = { wrap: 0, scene: 1, picture: 2, table: 3, draws: 4, sync: 5, palette: 6, frame: 7, check: 8, submit: 9, read: 10, bare: 11, world: 12, held: 13 };
const HEADER_BYTES = 64;
const HEAD = { head: 0, tail: 1, framesDone: 2, readsDone: 3, epoch: 4, ringBytes: 5, framesShown: 6 };
const INSTANCE_BYTES = 64;
const INSTANCE_BUFFER_BYTES = 8 * 1024 * 1024;
const LAYER = 2048;
const LAYERS = 8;
const TABLE_ROWS = 8192;
const KINDS = ['clear', 'fill', 'line', 'floor', 'wall', 'roof', 'tile shadow', 'image', 'shifted image', 'cropped image',
  'clipped image', 'unit shadow'];

const DRAW_WGSL = /* wgsl */ `
@group(0) @binding(0) var<uniform> size: vec4f;
@group(0) @binding(1) var atlas: texture_2d_array<u32>;
@group(0) @binding(2) var tables: texture_2d<u32>;
@group(0) @binding(3) var backdrop: texture_2d<u32>;

struct Out {
  @builtin(position) position: vec4f,
  @location(0) @interpolate(flat) a: vec4u,
  @location(1) @interpolate(flat) b: vec4u,
  @location(2) @interpolate(flat) c: vec4u,
  // A draw of four corners (flag 0x4000): texel column, row and the light's intensity.
  @location(3) uvl: vec3f,
  // The light's colour, as what it takes from each channel (wgStream.h, Instance::aMore): four
  // colours for a draw that is not four corners, else the corners' run together.
  @location(4) @interpolate(flat) d: vec4u,
  @location(5) tint: vec3f,
};

fn pair(v: u32) -> vec2i {
  let s = bitcast<i32>(v);
  return vec2i(extractBits(s, 0u, 16u), extractBits(s, 16u, 16u));
}

@vertex fn vs(@builtin(vertex_index) i: u32, @location(0) a: vec4u, @location(1) b: vec4u, @location(2) c: vec4u,
              @location(3) d: vec4u) -> Out {
  let lo = pair(a.x);
  let hi = pair(a.y);
  var at = vec2f(vec2i(select(lo.x, hi.x, (i & 1u) != 0u), select(lo.y, hi.y, (i & 2u) != 0u)));
  var uvl = vec3f();
  var tint = vec3f();
  if ((b.y & 16384u) != 0u) {
    var corners = array<u32, 4>(a.x, a.y, a.z, b.z);
    var texels = array<u32, 4>(c.z, c.w, d.x, d.y);
    at = vec2f(pair(corners[i]));
    uvl = vec3f(vec2f(pair(texels[i])), f32((c.y >> (8u * i)) & 255u));
    let five = (select(d.z, d.w, i > 1u) >> (16u * (i & 1u))) & 65535u;
    tint = vec3f(f32(five & 31u) / 31.0, f32((five >> 5u) & 63u) / 63.0, f32(five >> 11u) / 31.0);
  }
  return Out(vec4f(at.x * 2.0 / size.x - 1.0, 1.0 - at.y * 2.0 / size.y, 0.0, 1.0), a, b, c, uvl, d, tint);
}

fn entry(row: u32, column: u32) -> u32 {
  return textureLoad(tables, vec2i(i32(column), i32(row)), 0).r;
}

// The pixel's index, what it was before a blend took what lies under into it, and where it is in
// the draw's light.
struct Pixel { index: u32, source: u32, column: i32, row: i32 };

fn draw(v: Out) -> Pixel {
  // size.z: scene pixels a game pixel ("Scene detail"). A sprite's texel and the light are a
  // game pixel's; a quad's texel (the perspective view) and what lies under a blend are the
  // scene pixel's.
  let p = vec2i(v.position.xy) / i32(size.z);
  let flags = v.b.y;
  let origin = pair(v.a.z);
  let k = select(p.y - origin.y, origin.y - p.y, (flags & 32u) != 0u);
  var column = p.x - origin.x + select(0, k, (flags & 64u) != 0u);
  var row = bitcast<i32>(v.b.z) + k * select(1, 2, (flags & 16u) != 0u);
  let quad = (flags & 16384u) != 0u;
  if (quad) {
    column = i32(floor(v.uvl.x));
    row = i32(floor(v.uvl.y));
  }
  var t = flags >> 24u;
  var run = 0;
  if ((flags & 512u) != 0u) {
    let extent = vec2i(i32(v.b.x & 0xffffu), i32(v.b.x >> 16u));
    if (column < 0 || row < 0 || column >= extent.x || row >= extent.y) { discard; }
    let corner = vec2i(i32(v.a.w & 0xffffu), i32(v.a.w >> 16u));
    let texel = textureLoad(atlas, corner + vec2i(column, row), i32(flags & 15u), 0);
    if (texel.g == 0u) { discard; }
    run = i32(texel.g) - 1;
    // A unit's shadow takes the cel's shape and its own colour.
    if ((flags & 64u) == 0u) { t = texel.r; }
  }
  let palette = v.b.w & 0xffffu;
  let shade = v.b.w >> 16u;
  if (palette != 0xffffu) { t = entry(palette, t); }
  if (shade != 0xffffu) { t = entry(shade, t); }
  var lightColumn = column;
  var lightRow = row;
  if ((flags & 2048u) != 0u) {
    let edge = select(0, i32(size.x) / 2, (flags & 4096u) != 0u);
    lightColumn -= max(0, edge - (p.x - run));
  }
  if ((flags & 8192u) != 0u) { lightRow -= max(0, -origin.y); }
  if ((flags & 128u) != 0u && quad) {
    t = entry((v.c.x >> 16u) + u32(clamp(i32(v.uvl.z) >> 3u, 0, 31)), t);
  } else if ((flags & 128u) != 0u) {
    let shift = select(7u, 8u, (flags & 1024u) != 0u);
    let steps = pair(v.c.w);
    let i = (bitcast<i32>(v.c.y) + lightRow * steps.x) >> shift;
    let j = (bitcast<i32>(v.c.z) + lightRow * steps.y) >> shift;
    let level = clamp((32 * i + lightColumn * (j - i)) >> 5u, 0, 31);
    t = entry((v.c.x >> 16u) + u32(level), t);
  }
  let source = t;
  let blend = v.c.x & 0xffffu;
  if (blend != 0xffffu) {
    let under = textureLoad(backdrop, vec2i(v.position.xy), 0).r;
    t = select(entry(blend + under, t), entry(blend + t, under), (flags & 256u) != 0u);
  }
  return Pixel(t, source, lightColumn, lightRow);
}

@fragment fn fs(v: Out) -> @location(0) vec2u {
  return vec2u(draw(v).index, (v.b.y >> 16u) & 255u);
}

// With the light's colour: a second target takes what it takes from each channel, mixed into what
// is there by as much of the pixel as this draw makes.
@group(0) @binding(4) var colours: texture_2d<f32>;

struct Lit { @location(0) at: vec2u, @location(1) tint: vec4f };

fn colour(word: u32) -> vec3f { return unpack4x8unorm(word).rgb; }

@fragment fn lit(v: Out) -> Lit {
  let pixel = draw(v);
  let flags = v.b.y;
  let kind = (flags >> 20u) & 15u;
  let mode = (flags >> 16u) & 15u;
  var tint = v.tint;
  if ((flags & 16384u) == 0u) {
    let across = clamp(f32(pixel.column) / 32.0, 0.0, 1.0);
    let down = clamp(f32(pixel.row) / 16.0, 0.0, 1.0);
    tint = mix(mix(colour(v.d.x), colour(v.d.w), down), mix(colour(v.d.y), colour(v.d.z), down), across);
  }
  var share = 1.0;
  if ((v.c.x & 0xffffu) != 0xffffu) {
    if (kind == 6u || kind == 11u) {
      share = 0.0;  // a shadow darkens what is there
    } else if (kind >= 3u && kind <= 5u) {
      share = 0.5;  // a fading wall, roof or floor
    } else if (mode < 3u) {
      share = f32(mode + 1u) * 0.25;  // 25, 50 and 75 % opaque
    } else if (kind == 1u) {
      share = 0.0;  // a fill that remaps what is there
    } else {
      // The screen and its kin add light: as much as they are bright.
      let c = textureLoad(colours, vec2i(i32(pixel.source), 0), 0).rgb;
      share = max(c.r, max(c.g, c.b));
    }
  }
  return Lit(vec2u(pixel.index, (flags >> 16u) & 255u), vec4f(tint, share));
}`;

// The scene's indices through the frame's palette.
const PALETTE_WGSL = /* wgsl */ `
@group(0) @binding(0) var scene: texture_2d<u32>;
@group(0) @binding(1) var palette: texture_2d<f32>;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  return vec4f(textureLoad(palette, vec2i(i32(textureLoad(scene, vec2i(p.xy), 0).r), 0), 0).rgb, 1.0);
}
@group(0) @binding(2) var tint: texture_2d<f32>;
@fragment fn lit(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let colour = textureLoad(palette, vec2i(i32(textureLoad(scene, vec2i(p.xy), 0).r), 0), 0).rgb;
  return vec4f(colour * (1.0 - textureLoad(tint, vec2i(p.xy), 0).rgb), 1.0);
}`;

async function openDevice() {
  const adapter = await findAdapter();
  if (!adapter) throw new Error(NO_ADAPTER);
  const features = adapter.features.has('timestamp-query') ? ['timestamp-query'] : [];
  return adapter.requestDevice({ requiredFeatures: features });
}

// What the screen blend (draw mode 3, the class's low four bits) wrote and nothing has covered:
// the glow's source (enhance.mjs's "added").
const ADDED_WGSL = /* wgsl */ `
@group(0) @binding(0) var scene: texture_2d<u32>;
@group(0) @binding(1) var palette: texture_2d<f32>;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let at = textureLoad(scene, vec2i(p.xy), 0);
  let colour = textureLoad(palette, vec2i(i32(at.r), 0), 0).rgb;
  return vec4f(select(vec3f(0.0), colour, (at.g & 15u) == 3u), 1.0);
}
@group(0) @binding(2) var tint: texture_2d<f32>;
@fragment fn lit(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let at = textureLoad(scene, vec2i(p.xy), 0);
  let colour = textureLoad(palette, vec2i(i32(at.r), 0), 0).rgb * (1.0 - textureLoad(tint, vec2i(p.xy), 0).rgb);
  return vec4f(select(vec3f(0.0), colour, (at.g & 15u) == 3u), 1.0);
}`;

// enhance: a test's choice of enhancements (enhance.mjs), else the player's kept one. check: the
// frames are compared with the software renderer's.
export async function createRenderer(canvas, { onLost, enhance = null, check: checking = false } = {}) {
  const settings = createSettings(enhance);
  // The light's colour (the "light" setting). Not in a check run: the software renderer draws the
  // light's intensity only.
  const colouredLight = () => settings.value.light && !checking;
  let enhancer = null;
  let device = await openDevice();
  const context = canvas.getContext('webgpu');
  const format = navigator.gpu.getPreferredCanvasFormat();
  const stats = { drawn: 0, frames: 0, instances: 0, batches: 0, syncs: 0, pictures: 0, tableRows: 0, submits: 0,
    executeMs: 0, gpuMs: null, fps: 0, errors: [], checkedFrames: 0, differingFrames: 0, differingPixels: 0, classes: {},
    light: null };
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

  function build() {
    const drawModule = device.createShaderModule({ code: DRAW_WGSL });
    const attribute = (shaderLocation) => ({ shaderLocation, offset: shaderLocation * 16, format: 'uint32x4' });
    const paletteModule = device.createShaderModule({ code: PALETTE_WGSL });
    const scaleModule = device.createShaderModule({ code: SCALE_WGSL });
    const pipe = (module, target, extra = {}) => device.createRenderPipeline({ layout: 'auto',
      vertex: { module, entryPoint: 'vs', ...extra.vertex }, fragment: { module, entryPoint: 'fs', targets: [{ format: target }] },
      ...(extra.primitive && { primitive: extra.primitive }) });
    const texture = (size, textureFormat, usage) => device.createTexture({ size, format: textureFormat, usage });
    const addedModule = device.createShaderModule({ code: ADDED_WGSL });
    const lit = (module) => device.createRenderPipeline({ layout: 'auto', vertex: { module, entryPoint: 'vs' },
      fragment: { module, entryPoint: 'lit', targets: [{ format: 'rgba8unorm' }] } });
    const loaded = GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST;
    const timed = device.features.has('timestamp-query');
    gpu = {
      draw: pipe(drawModule, 'rg8uint', {
        vertex: { buffers: [{ arrayStride: INSTANCE_BYTES, stepMode: 'instance', attributes: [0, 1, 2, 3].map(attribute) }] },
        primitive: { topology: 'triangle-strip' } }),
      paletted: pipe(paletteModule, 'rgba8unorm'),
      added: pipe(addedModule, 'rgba8unorm'),
      // The same three with the light's colour.
      drawLit: device.createRenderPipeline({ layout: 'auto', primitive: { topology: 'triangle-strip' },
        vertex: { module: drawModule, entryPoint: 'vs',
          buffers: [{ arrayStride: INSTANCE_BYTES, stepMode: 'instance', attributes: [0, 1, 2, 3].map(attribute) }] },
        fragment: { module: drawModule, entryPoint: 'lit', targets: [{ format: 'rg8uint' }, { format: 'rgba8unorm',
          blend: { color: { srcFactor: 'src-alpha', dstFactor: 'one-minus-src-alpha' }, alpha: {} } }] } }),
      palettedLit: lit(paletteModule),
      addedLit: lit(addedModule),
      scale: pipe(scaleModule, format),
      paint: pipe(device.createShaderModule({ code: PAINT_WGSL }), format),
      paintView: device.createBuffer({ size: 48, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST }),
      size:device.createBuffer({ size: 16, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST }),
      viewValues: device.createBuffer({ size: 32, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST }),
      instances: device.createBuffer({ size: INSTANCE_BUFFER_BYTES, usage: GPUBufferUsage.VERTEX | GPUBufferUsage.COPY_DST }),
      atlas: texture([LAYER, LAYER, LAYERS], 'rg8uint', loaded),
      tables: texture([256, TABLE_ROWS], 'r8uint', loaded),
      palette: texture([256, 1], 'bgra8unorm', loaded),
      sampler: device.createSampler({ magFilter: 'linear', minFilter: 'linear' }),
      queries: timed ? device.createQuerySet({ type: 'timestamp', count: 2 }) : null,
      timings: [],
    };
    context.configure({ device, format, alphaMode: 'opaque', usage: GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC });
    enhancer = createEnhancer(device, format, settings, { writes: () => undefined });
    device.onuncapturederror = (e) => { stats.errors.push(e.error.message); console.error('WebGPU:', e.error.message); };
    device.lost.then(recover);
    if (palette) device.queue.writeTexture({ texture: gpu.palette }, palette, { bytesPerRow: 1024 }, [256, 1]);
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
    if (encoder) { device.queue.submit([encoder.finish()]); stats.submits++; }
    encoder = null;
    offset = 0;
  }

  function beginPass() {
    const timestampWrites = gpu.queries && !timing ? { querySet: gpu.queries, beginningOfPassWriteIndex: 0 } : undefined;
    timing ||= !!timestampWrites;
    pass = open().beginRenderPass({ colorAttachments: [scene.view, ...(scene.tintView ? [scene.tintView] : [])]
      .map((target) => ({ view: target, loadOp: 'load', storeOp: 'store' })),
      ...(timestampWrites && { timestampWrites }) });
    pass.setPipeline(scene.tintView ? gpu.drawLit : gpu.draw);
    pass.setBindGroup(0, scene.group);
    pass.setVertexBuffer(0, gpu.instances);
  }

  function setScene(width, height) {
    submit();
    for (const t of scene ? [scene.texture, scene.tint, scene.backdrop, scene.front, scene.bare, scene.paint.indexed, scene.paint.bare,
      scene.paint.colour, ...(scene.world ? [scene.world.next, scene.world.addedNext, scene.world.world, scene.world.added] : [])] : []) t?.destroy();
    const n = settings.value.detail;
    const make = (textureFormat, usage) => device.createTexture({ size: [width * n, height * n], format: textureFormat, usage });
    const texture = make('rg8uint', GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC | GPUTextureUsage.TEXTURE_BINDING);
    const backdrop = make('rg8uint', GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST);
    const front = make('rgba8unorm', GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.TEXTURE_BINDING);
    device.queue.writeBuffer(gpu.size, 0, new Float32Array([width, height, n, 0]));
    const bind = (pipeline, resources) => device.createBindGroup({ layout: pipeline.getBindGroupLayout(0),
      entries: resources.map((resource, binding) => ({ binding, resource })) });
    scene = { width, height, n, texture, backdrop, front, view: texture.createView(), frontView: front.createView() };
    // For the enhancements, made when first asked for: the picture before panels and text, and
    // the glow's source, of the frame being drawn and of the frame shown.
    scene.world = null; scene.seen = false; scene.marks = false;
    // A menu's painting: the bare background the frame drew, and for the frame shown, that and the
    // frame's indices (the scene itself is being drawn into again by then).
    scene.bare = null; scene.marked = 0; scene.painted = 0;
    scene.paint = { indexed: null, bare: null, group: null, colour: null, of: 0 };
    if (width === BARE_WIDTH && height === BARE_HEIGHT) {
      const copy = () => make('rg8uint', GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST | GPUTextureUsage.COPY_SRC);
      scene.bare = copy(); scene.paint.indexed = copy(); scene.paint.bare = copy();
    }
    // The light's colour beside each pixel: what it takes from each channel, so that new is white.
    const lit = colouredLight();
    scene.tint = lit ? make('rgba8unorm', GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.TEXTURE_BINDING) : null;
    scene.tintView = scene.tint?.createView() ?? null;
    stats.light = lit ? 'on' : checking ? 'off: -gpucheck compares with the software renderer, which has none' : 'off';
    // The palette pass reads the scene itself, which the draw pipeline must not bind.
    scene.group = bind(lit ? gpu.drawLit : gpu.draw, [{ buffer: gpu.size }, gpu.atlas.createView({ dimension: '2d-array' }),
      gpu.tables.createView(), backdrop.createView(), ...(lit ? [gpu.palette.createView()] : [])]);
    scene.paletteGroup = null;
    scene.scaleGroup = bind(gpu.scale, [scene.frontView, gpu.sampler, { buffer: gpu.viewValues }]);
  }

  // A new choice of detail takes effect at a frame's first draw: the game redraws every frame.
  function fitDetail() {
    if (scene?.resize) setScene(scene.width, scene.height);
  }

  // The scene's indices as colours, into a view of its size. tint: the light's colour of the same.
  function colour(enc, pipeline, source, into, tint = null) {
    const p = enc.beginRenderPass({ colorAttachments: [{ view: into, loadOp: 'clear', storeOp: 'store' }] });
    p.setPipeline(pipeline);
    p.setBindGroup(0, device.createBindGroup({ layout: pipeline.getBindGroupLayout(0), entries: [
      { binding: 0, resource: source }, { binding: 1, resource: gpu.palette.createView() },
      ...(tint ? [{ binding: 2, resource: tint }] : [])] }));
    p.draw(3); p.end();
  }

  function worldTextures() {
    if (scene.world) return scene.world;
    const make = (usage) => device.createTexture({ size: [scene.width * scene.n, scene.height * scene.n], format: 'rgba8unorm',
      usage: GPUTextureUsage.TEXTURE_BINDING | usage });
    const next = make(GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC);
    const addedNext = make(GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.COPY_SRC);
    const world = make(GPUTextureUsage.COPY_DST);
    const added = make(GPUTextureUsage.COPY_DST);
    scene.world = { next, addedNext, world, added, nextView: next.createView(), addedNextView: addedNext.createView(),
      view: world.createView(), addedView: added.createView() };
    return scene.world;
  }

  // ---- the check against the software renderer
  let expected = null;  // { width, height, pixels } for the frame being drawn
  async function compare(buffer, row, { width, height, pixels }) {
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
          stats.classes[name] = (stats.classes[name] ?? 0) + 1;
          box = box ? [Math.min(box[0], x), Math.min(box[1], y), Math.max(box[2], x), Math.max(box[3], y)] : [x, y, x, y];
        }
      }
      stats.checkedFrames++;
      if (differing) {
        stats.differingFrames++;
        stats.differingPixels += differing;
        stats.firstDiffering ??= { frame: stats.frames, pixels: differing, box };
      }
    } catch (e) {
      // A frame that was on its way when the device was lost has nothing to compare.
      const lost = await Promise.race([made.lost.then(() => true), new Promise((ok) => setTimeout(ok, 100, false))]);
      if (!lost) console.error('WebGPU check:', e.message);
    }
    buffer.destroy();
  }

  // A tick's picture that is not shown (frames are drawn between ticks): only its check runs.
  function heldFrame() {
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

  function finishFrame() {
    endPass();
    // Every frame the game sent is counted, one without a scene too (before the first BeginScene).
    if (!scene) { frameDone(); return; }
    const enc = open();
    const paletted = scene.tintView ? gpu.palettedLit : gpu.paletted;
    scene.paletteGroup ??= device.createBindGroup({ layout: paletted.getBindGroupLayout(0), entries: [
      { binding: 0, resource: scene.view }, { binding: 1, resource: gpu.palette.createView() },
      ...(scene.tintView ? [{ binding: 2, resource: scene.tintView }] : [])] });
    const p = enc.beginRenderPass({ colorAttachments: [{ view: scene.frontView, loadOp: 'clear', storeOp: 'store' }],
      ...(timing && { timestampWrites: { querySet: gpu.queries, endOfPassWriteIndex: 1 } }) });
    p.setPipeline(paletted); p.setBindGroup(0, scene.paletteGroup); p.draw(3); p.end();
    // The world and the glow's source of the frame that is complete now.
    scene.marks = scene.seen;
    if (scene.seen) {
      const size = [scene.width * scene.n, scene.height * scene.n];
      enc.copyTextureToTexture({ texture: scene.world.next }, { texture: scene.world.world }, size);
      enc.copyTextureToTexture({ texture: scene.world.addedNext }, { texture: scene.world.added }, size);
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
      const size = [scene.width * scene.n, scene.height * scene.n];
      enc.copyTextureToTexture({ texture: scene.texture }, { texture: scene.paint.indexed }, size);
      enc.copyTextureToTexture({ texture: scene.bare }, { texture: scene.paint.bare }, size);
    }
    scene.resize = scene.n !== settings.value.detail || !!scene.tintView !== colouredLight();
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
    if (check) compare(check.buffer, check.row, check.want);
    if (timed) {
      const pool = gpu.timings;
      timed.read.mapAsync(GPUMapMode.READ).then(() => {
        const [from, to] = new BigUint64Array(timed.read.getMappedRange());
        if (to > from) stats.gpuMs = mean(gpuSamples, Number(to - from) / 1e6);
        timed.read.unmap();
        pool.push(timed);
      }).catch(() => {});
    }
    const sent = performance.now();
    device.queue.onSubmittedWorkDone().finally(() => {
      stats.doneMs = mean(doneSamples, performance.now() - sent);
      frameDone();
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
        setScene(words[w], words[w + 1]);
        break;
      case OP.picture: {
        const [layer, x, y, width, height] = words.subarray(w, w + 5);
        device.queue.writeTexture({ texture: gpu.atlas, origin: [x, y, layer] },
          bytes, { offset: p + 20, bytesPerRow: width * 2 }, [width, height]);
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
        if (hidden()) break;
        fitDetail();
        const count = words[w];
        const size = count * INSTANCE_BYTES;
        if (!scene) break;
        if (offset + size > INSTANCE_BUFFER_BYTES) submit();
        // From the game's memory itself: the upload is done with its bytes when it returns, and the
        // ring's tail moves only after that.
        device.queue.writeBuffer(gpu.instances, offset, bytes, p + 4, size);
        if (!pass) beginPass();
        pass.draw(4, count, 0, offset / INSTANCE_BYTES);
        offset += size;
        stats.instances += count;
        stats.batches++;
        break;
      }
      case OP.sync: {
        const [x0, y0, x1, y1] = words.subarray(w, w + 4);
        if (!scene || x1 <= x0 || y1 <= y0 || hidden()) break;
        endPass();
        const origin = [x0 * scene.n, y0 * scene.n];
        open().copyTextureToTexture({ texture: scene.texture, origin }, { texture: scene.backdrop, origin },
          [(x1 - x0) * scene.n, (y1 - y0) * scene.n]);
        stats.syncs++;
        break;
      }
      case OP.world:
        // The world is drawn and no panel or text yet: kept while an enhancement asks for it.
        if (!scene || !enhancer.wantsWorld() || hidden()) break;
        endPass();
        worldTextures();
        colour(open(), scene.tintView ? gpu.palettedLit : gpu.paletted, scene.view, scene.world.nextView, scene.tintView);
        colour(open(), scene.tintView ? gpu.addedLit : gpu.added, scene.view, scene.world.addedNextView, scene.tintView);
        scene.seen = true;
        break;
      case OP.bare:
        // The full-screen background of a menu has just been drawn: the scene as it is now.
        if (!scene?.bare || hidden()) break;
        endPass();
        open().copyTextureToTexture({ texture: scene.texture }, { texture: scene.bare }, [scene.width * scene.n, scene.height * scene.n]);
        scene.marked = words[w];
        break;
      case OP.palette:
        submit();
        palette = bytes.slice(p, p + 1024);
        device.queue.writeTexture({ texture: gpu.palette }, palette, { bytesPerRow: 1024 }, [256, 1]);
        break;
      case OP.check: {
        const [width, height] = words.subarray(w, w + 2);
        expected = { width, height, pixels: bytes.slice(p + 8, p + 8 + width * height) };
        break;
      }
      case OP.held:
        if (hidden()) unseenFrame(); else heldFrame();
        unseen = null;
        break;
      case OP.frame:
        view = Array.from(words.subarray(w, w + 5), (v) => v | 0);
        // The last word: what the game's thread took to record the frame, in us.
        stats.recordMs = mean(recordSamples, words[w + 5] / 1000);
        if (hidden()) { unseenFrame(); frameDone(); } else finishFrame();
        unseen = null;
        break;
      case OP.submit:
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

  // The scene's indices into the game's memory, rows packed.
  async function readScene(address) {
    if (!scene) return;
    const { width, height, texture, n } = scene;
    const row = Math.ceil(width * n * 2 / 256) * 256;
    const buffer = device.createBuffer({ size: row * height * n, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
    const made = device;
    endPass();
    open().copyTextureToBuffer({ texture }, { buffer, bytesPerRow: row }, [width * n, height * n]);
    submit();
    try {
      await buffer.mapAsync(GPUMapMode.READ);
      const got = new Uint8Array(buffer.getMappedRange());
      views();
      for (let y = 0; y < height; y++) {
        // At a higher detail, the scene pixel in the middle of each game pixel.
        for (let x = 0; x < width; x++) bytes[address + y * width + x] = got[(y * n + (n >> 1)) * row + (x * n + (n >> 1)) * 2];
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
        if (op === OP.frame) {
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
      movie = { texture, width, height, group: device.createBindGroup({ layout: gpu.scale.getBindGroupLayout(0), entries: [
        { binding: 0, resource: texture.createView() }, { binding: 1, resource: gpu.sampler },
        { binding: 2, resource: { buffer: gpu.viewValues } }] }) };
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

  // The canvas drawn by encode(encoder, its view), and what was asked about it.
  function show(encode, stamp) {
    const out = frameTexture(device, context, canvas, format);
    const enc = device.createCommandEncoder();
    encode(enc, out.createView());
    let seen = null;
    if (look) {
      const row = Math.ceil(out.width * 4 / 256) * 256;
      const buffer = device.createBuffer({ size: row * out.height, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ });
      enc.copyTextureToBuffer({ texture: out }, { buffer, bytesPerRow: row }, [out.width, out.height]);
      seen = { out: buffer, row, width: out.width, height: out.height, format, ...look };
      look = null;
    }
    device.queue.submit([enc.finish()]);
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
    const p = enc.beginRenderPass({ colorAttachments: [{ view: target, loadOp: 'clear', clearValue: [0, 0, 0, 1], storeOp: 'store' }] });
    p.setPipeline(pipeline); p.setBindGroup(0, group); p.draw(3); p.end();
  }

  function scaled([x, y, w, h, mode], width, height) {
    return viewValues(...placed(x, y, w, h, canvas.width, canvas.height), width, height, mode);
  }

  async function present() {
    if (stopped) return;
    requestAnimationFrame(present);
    refreshes++;
    refreshed = performance.now();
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
    // A standing picture is drawn again for another choice of enhancements or size of canvas.
    const choice = `${settings.version} ${canvas.width}x${canvas.height}`;
    if (!view || !scene || !stats.frames || !canvas.width || !canvas.height || inFlight >= IN_FLIGHT
      || (stats.frames === shown && choice === drawn && !look && !asked)) return;
    shown = stats.frames; drawn = choice;
    const width = scene.width * scene.n; const height = scene.height * scene.n;
    const values = scaled(view, width, height);
    const painting = paintings[scene.painted];
    const out = show((enc, target) => {
      if (enhancer.active()) {
        let bare = null;
        if (painting) {
          scene.paint.colour ??= device.createTexture({ size: [width, height], format: 'rgba8unorm',
            usage: GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.RENDER_ATTACHMENT });
          bare = scene.paint.colour.createView();
          colour(enc, gpu.paletted, scene.paint.bare.createView(), bare);
        }
        enhancer.draw(enc, { source: scene.frontView, size: [width, height], game: [scene.width, scene.height],
          world: scene.marks ? scene.world.view : null, added: scene.marks ? scene.world.addedView : null, scene: true,
          view: values, target, painting: painting && { ...painting, bare } });
      } else if (painting) {
        if (scene.paint.of !== scene.painted) {
          scene.paint.of = scene.painted;
          scene.paint.group = device.createBindGroup({ layout: gpu.paint.getBindGroupLayout(0), entries: [scene.frontView, gpu.sampler,
            { buffer: gpu.paintView }, painting.view, scene.paint.indexed.createView(), scene.paint.bare.createView()]
            .map((resource, binding) => ({ binding, resource })) });
        }
        device.queue.writeBuffer(gpu.paintView, 0, new Float32Array([...values, painting.ox, painting.oy, painting.s, painting.sy]));
        cover(enc, target, gpu.paint, scene.paint.group);
      } else {
        device.queue.writeBuffer(gpu.viewValues, 0, values);
        cover(enc, target, gpu.scale, scene.scaleGroup);
      }
    });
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
