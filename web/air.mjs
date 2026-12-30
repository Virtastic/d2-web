// The "Atmosphere" choice (enhance.mjs): the air above fires wavers, embers rise from them, a thin mist
// drifts low over the ground outdoors, and dust hangs in the light indoors. Made only once it is chosen.
//
// A small picture of what stands where is drawn before the scene (standPipe, renderer.mjs): what is
// no floor, and where a flame burns. The finished picture goes into a texture of the canvas's size,
// and one pass from there to the canvas adds it all. That pass alone is drawn again while the picture
// stands. Black stays black, and where the finished picture is no longer the world's (a panel, text,
// the pointer) nothing is touched.
//
// The mist is placed by the camera's place in the world, which the game sends with a frame outdoors.
// The embers and the dust go by how far the floor has moved since (renderer.mjs), indoors too.

import { INSTANCE_BYTES } from './scene-pipes.mjs';
import { COLOUR_WGSL } from './scene-wgsl.mjs';

const EVERY_MS = 32;    // 30 a second at most, while the picture stands
const STANDS_MS = 48;   // without a new frame: longer than one of the game's ticks, which move it themselves
const PERIOD = 8192;    // game pixels after which the mist repeats
export const STAND = 4;  // game pixels to one of the picture of what stands
const EMBER_CELL = 32;  // game pixels: one place a flame can throw embers from
const DUST_CELL = 96;   // and one a mote of dust can be in
export const DRIFT_PERIOD = 12288;  // a whole number of both

// ---- what stands where, drawn from the scene's own instances
// Red: no floor. Green: how much of it is a flame: a sprite drawn in no light, or embers, told by
// colour. Light that is only added stands nowhere.
const STAND_WGSL = COLOUR_WGSL + /* wgsl */ `
@vertex fn stand_vs(@builtin(vertex_index) i: u32, @location(0) a: vec4u, @location(1) b: vec4u, @location(2) c: vec4u,
                    @location(3) d: vec4u, @location(4) e: vec4u) -> Out {
  var out = corner(i, a, b, c, d, e);
  let kind = (b.y >> 20u) & 15u;
  // Tiles and sprites; no fills, lines (the rain) or shadows.
  if (kind < 3u || kind == 6u || kind > 10u) { out.position = vec4f(2.0, 2.0, 0.0, 1.0); }
  return out;
}
// Orange and yellow of a flame, or the deep red of embers. Ground, skin and gold are none of these.
fn flame(c: vec3f) -> bool {
  return (c.r > 0.6 && c.r - c.b > 0.35) || (c.r > 0.3 && c.g < c.r * 0.45 && c.b < c.r * 0.45);
}
@fragment fn stand_fs(v: Out) -> @location(0) vec4f {
  let kind = (v.b.y >> 20u) & 15u;
  let texel = texel_at(v);
  let right = dpdx(texel);
  let down = dpdy(texel);
  if (past_edge(v, v.position.xy / view.detail)) { discard; }
  let picture = (v.b.y & 512u) != 0u;
  if (picture && look(v, texel).g == 0u) { discard; }
  let blend = v.c.x & 0xffffu;
  let sprite = kind > 6u;
  if (sprite && blend != 0xffffu && blend > 3u) { discard; }
  var warm = 0.0;
  // A figure or a thing is drawn by the light around it, a flame is not.
  if (sprite && picture && (v.b.y & 128u) == 0u && (v.a.w & 0x8000u) == 0u) {
    // Four places of the sixteen game pixels: a speck of gold on a figure does not come to a flame.
    for (var i = 0; i < 4; i++) {
      let away = vec2f(f32(i & 1), f32(i >> 1)) * 2.0 - 1.0;
      let found = look(v, texel + (right * away.x + down * away.y) * 0.25);
      if (found.g != 0u && flame(ink(found.r, v))) { warm += 0.25; }
    }
  }
  return vec4f(select(1.0, 0.0, kind == 3u), warm, 0.0, 1.0);
}`;

// The pipeline's name and how it is described (pipes.mjs).
export const standPipe = (device, drawLayout) => ['air stand', () => {
  const module = device.createShaderModule({ code: STAND_WGSL });
  return { layout: device.createPipelineLayout({ bindGroupLayouts: [drawLayout] }),
    primitive: { topology: 'triangle-strip' },
    vertex: { module, entryPoint: 'stand_vs', buffers: [{ arrayStride: INSTANCE_BYTES, stepMode: 'instance',
      attributes: [0, 1, 2, 3, 4].map((i) => ({ shaderLocation: i, offset: i * 16, format: 'uint32x4' })) }] },
    fragment: { module, entryPoint: 'stand_fs', targets: [{ format: 'rgba8unorm' }] } };
}];

// ---- the passes over the finished picture

const QUAD = /* wgsl */ `
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}`;

// A quarter of the game's size. Red: warm light drawn here, as far as it can still be seen, or a
// flame. Green: how light the world is here.
const SOURCE_WGSL = QUAD + /* wgsl */ `
@group(0) @binding(0) var world: texture_2d<f32>;
@group(0) @binding(1) var added: texture_2d<f32>;
@group(0) @binding(2) var<uniform> how: vec4f;  // source pixels to a game pixel
@group(0) @binding(3) var stand: texture_2d<f32>;
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let last = vec2i(textureDimensions(world)) - 1;
  var heat = 0.0;
  var light = 0.0;
  for (var k = 0; k < 4; k++) {
    let game = (floor(p.xy) + vec2f(f32(k & 1), f32(k >> 1)) * 0.5 + 0.25) * 4.0;
    let at = clamp(vec2i(game * how.x), vec2i(0), last);
    let c = textureLoad(world, at, 0).rgb;
    let a = min(textureLoad(added, at, 0).rgb, c);
    heat = max(heat, smoothstep(0.3, 0.7, a.r) * smoothstep(0.08, 0.3, a.r - a.b));
    // A flame is no lighter a place than well lit ground: it would show as a patch of mist.
    light += min(dot(c, vec3f(0.3, 0.5, 0.2)), 0.12);
  }
  // Torches and the camp's fire are not drawn as added light.
  let there = min(vec2i(p.xy), vec2i(textureDimensions(stand)) - 1);
  // Less than a spell's: a torch's flame is narrow.
  heat = max(heat, 0.45 * smoothstep(0.55, 0.8, textureLoad(stand, there, 0).g));
  return vec4f(heat, light / 4.0, 0.0, 1.0);
}`;

// The warmth carried upwards, the lightness spread wide, and in blue how high above the ground what
// shows here is: how far down the picture the floor begins.
const SPREAD_WGSL = QUAD + /* wgsl */ `
@group(0) @binding(0) var source: texture_2d<f32>;
@group(0) @binding(1) var pick: sampler;
@group(0) @binding(2) var stand: texture_2d<f32>;
const HIGH = 24;  // texels: higher is all the same
fn marked(at: vec2i) -> bool {
  return textureLoad(stand, clamp(at, vec2i(0), vec2i(textureDimensions(stand)) - 1), 0).r > 0.5;
}
// A pinhole through a wall is the wall, or the mist would show there as a dot.
fn standing(at: vec2i) -> bool {
  return marked(at) || (marked(at - vec2i(1, 0)) && marked(at + vec2i(1, 0))) ||
    (marked(at - vec2i(0, 1)) && marked(at + vec2i(0, 1)));
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let size = vec2f(textureDimensions(source));
  var heat = 0.0;
  for (var k = 0; k < 16; k++) {
    let below = vec2f(0.0, f32(k));
    let v = max(textureSampleLevel(source, pick, (p.xy + below + vec2f(-0.8, 0.0)) / size, 0.0).r,
                textureSampleLevel(source, pick, (p.xy + below + vec2f(0.8, 0.0)) / size, 0.0).r);
    heat = max(heat, v * (1.0 - f32(k) / 16.0));
  }
  var light = 0.0;
  var all = 0.0;
  // Each between four texels, so that none is left out: a gap would repeat what is small and light.
  for (var y = -5; y <= 5; y++) {
    for (var x = -5; x <= 5; x++) {
      let away = vec2f(f32(x), f32(y));
      let share = (6.0 - abs(away.x)) * (6.0 - abs(away.y));
      light += share * textureSampleLevel(source, pick, (p.xy + 0.5 + away * 2.0) / size, 0.0).g;
      all += share;
    }
  }
  var high = 0;
  let at = vec2i(p.xy);
  if (standing(at)) {
    // Ground seen between legs or through a fence does not end the climb: a texel to each side.
    for (high = 1; high < HIGH; high++) {
      let below = at + vec2i(0, high);
      if (!standing(below) && !standing(below - vec2i(1, 0)) && !standing(below + vec2i(1, 0))) { break; }
    }
  }
  return vec4f(heat, light / all, f32(high) / f32(HIGH), 1.0);
}`;

const AIR = /* wgsl */ `
struct Air {
  rect: vec4f, game: vec2f, camera: vec2f,  // camera: WebGpu_Place's x and y
  time: f32, amount: f32, mist: f32, waver: f32,
  tilted: f32, shift: f32,
  drift: vec2f,  // how far the floor has moved, for what hangs in the air
  embers: f32, dust: f32,
  canvas: vec2f,  // its size, which rect is in
};
@group(0) @binding(1) var source: texture_2d<f32>;
@group(0) @binding(2) var world: texture_2d<f32>;
@group(0) @binding(5) var<uniform> air: Air;

fn covered(game: vec2f) -> bool {
  let size = vec2i(textureDimensions(source));
  let at = clamp(vec2i(game / air.game * vec2f(size)), vec2i(0), size - 1);
  return any(abs(textureLoad(source, at, 0).rgb - textureLoad(world, at, 0).rgb) > vec3f(0.002));
}
`;

const COMPOSE_WGSL = QUAD + AIR + /* wgsl */ `
@group(0) @binding(0) var picture: texture_2d<f32>;
@group(0) @binding(3) var field: texture_2d<f32>;
@group(0) @binding(4) var pick: sampler;

fn hash(at: vec2i) -> f32 {
  var v = vec2u(at & vec2i(31)) * vec2u(1597334673u, 3812015801u);
  let n = (v.x ^ v.y) * 1597334673u;
  return f32(n >> 8u) / 16777216.0;
}
fn noise(p: vec2f) -> f32 {
  let i = vec2i(floor(p));
  let f = smoothstep(vec2f(0.0), vec2f(1.0), fract(p));
  return mix(mix(hash(i), hash(i + vec2i(1, 0)), f.x), mix(hash(i + vec2i(0, 1)), hash(i + vec2i(1, 1)), f.x), f.y);
}

// The point of the ground a pixel of the game's picture shows: across, and down, where a pixel of
// height is two of ground. In the perspective view it is the projection (wgPerspective.cpp) undone.
fn ground(game: vec2f) -> vec2f {
  if (air.tilted < 0.5) { return (game + air.camera) * vec2f(1.0, 2.0); }
  let high = game.y - (air.game.y * 0.5 - 32.0);
  let down = 3000.0 * high / (1060.55 + 0.6122 * high);
  let scale = 3072000.0 / (3000.0 - 0.6122 * down);
  let across = (game.x - air.game.x * 0.5 - air.shift) * 1048576.0 / (scale * 724.0);
  return air.camera + vec2f(across, down) * 0.7071;
}

@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let plain = textureLoad(picture, vec2i(p.xy), 0);
  let at = (p.xy - air.rect.xy) / air.rect.zw;
  if (any(at < vec2f(0.0)) || any(at >= vec2f(1.0))) { return plain; }
  let game = at * air.game;
  if (covered(game)) { return plain; }
  let here = textureSampleLevel(field, pick, at, 0.0).rgb;
  var c = plain.rgb;
  let place = ground(game);
  if (air.waver > 0.0 && here.r > 0.02) {
    let far = vec2f(sin(place.y * 0.09 + air.time * 7.0 + sin(place.x * 0.07 + air.time * 2.3) * 2.0),
                    0.5 * sin(place.x * 0.13 - air.time * 5.0 + place.y * 0.045)) *
              (min(here.r * 1.5, 1.0) * air.amount * 1.6);
    // What lies over the world is not pulled into it.
    if (!covered(game + far)) {
      c = textureSampleLevel(picture, pick, (p.xy + far * air.rect.zw / air.game) / vec2f(textureDimensions(picture)), 0.0).rgb;
    }
  }
  if (air.mist > 0.0) {
    let spot = place / 256.0;
    let thick = noise(spot + vec2f(air.time * 0.05, air.time * 0.02)) * 0.65 +
                noise(spot * 2.0 - vec2f(air.time * 0.07, -air.time * 0.03)) * 0.35;
    let light = clamp(here.g * 9.0, 0.0, 1.0);
    // It lies low: a wall, a tree or a figure stands in it with its foot.
    let low = mix(1.0, 0.1, smoothstep(0.04, 0.7, here.b));
    // By the light around: a dark blade of grass in a lit place has the mist over it as well.
    let much = smoothstep(0.25, 0.95, thick) * air.amount * 0.6 * low * light * smoothstep(0.004, 0.03, here.g);
    c = mix(c, vec3f(0.46, 0.50, 0.55) * (0.4 + 0.6 * light), much);
  }
  return vec4f(c, plain.a);
}`;

// Embers that rise from flames, and dust: small squares, each with a place in the world by its cell,
// so that it stays there when the camera moves. Embers first, two to a cell, then the dust.
const MOTES_WGSL = AIR + /* wgsl */ `
@group(0) @binding(0) var heat: texture_2d<f32>;  // what SOURCE_WGSL gives
@group(0) @binding(3) var field: texture_2d<f32>;

struct Mote {
  @builtin(position) position: vec4f,
  @location(0) game: vec2f,
  @location(1) off: vec2f,  // from its middle, 1 at its edge
  @location(2) @interpolate(flat) colour: vec4f,
};
fn random(cell: vec2i, k: u32) -> f32 {
  var n = (u32(cell.x) * 1597334673u) ^ (u32(cell.y) * 3812015801u) ^ (k * 2654435769u);
  n = (n ^ (n >> 15u)) * 2246822519u;
  return f32((n ^ (n >> 13u)) >> 8u) / 16777216.0;
}
fn nothing() -> Mote { return Mote(vec4f(2.0, 2.0, 0.0, 1.0), vec2f(), vec2f(), vec4f()); }
fn cells(size: f32) -> vec2i { return vec2i(ceil(air.game / size)) + 2; }
fn cell_of(i: i32, size: f32) -> vec2i {
  let wide = cells(size).x;
  return vec2i(floor(air.drift / size)) + vec2i(i % wide, i / wide) - 1;
}
fn square(i: u32, at: vec2f, half: f32, colour: vec4f) -> Mote {
  let off = vec2f(f32(i == 1u || i == 2u || i == 4u), f32(i == 2u || i == 4u || i == 5u)) * 2.0 - 1.0;
  let game = at + off * half;
  let p = air.rect.xy + game / air.game * air.rect.zw;
  return Mote(vec4f(p.x / air.canvas.x * 2.0 - 1.0, 1.0 - p.y / air.canvas.y * 2.0, 0.0, 1.0), game, off, colour);
}

fn ember(i: u32, n: i32) -> Mote {
  let size = ${EMBER_CELL}.0;
  let cell = cell_of(n / 2, size);
  let corner = vec2f(cell) * size - air.drift;
  // Is there a flame in the cell, and where: the middle of what of it burns.
  var found = vec2f();
  var warm = 0.0;
  let last = vec2i(textureDimensions(heat)) - 1;
  for (var y = 0; y < 4; y++) {
    for (var x = 0; x < 4; x++) {
      let game = corner + (vec2f(f32(x), f32(y)) + 0.5) * size * 0.25;
      if (any(game < vec2f(0.0)) || any(game >= air.game)) { continue; }
      // A torch's flame comes to 0.45, a spell's to 1.
      let w = textureLoad(heat, min(vec2i(game / 4.0), last), 0).r;
      if (w >= 0.35) { found += game; warm += 1.0; }
    }
  }
  // Two places at least: a speck is no fire.
  if (warm < 2.0) { return nothing(); }
  let k = u32(n & 1);
  // Each has a life of its own, and comes from another place each time.
  let life = 1.6 + random(cell, k) * 1.4;
  let past = air.time / life + random(cell, k + 2u);
  let turn = u32(floor(past)) * 8u + k;
  let age = fract(past);
  if (random(cell, turn + 9u) < 0.45) { return nothing(); }
  let start = found / warm + vec2f(random(cell, turn + 17u) - 0.5, random(cell, turn + 25u) - 0.5) * vec2f(10.0, 6.0);
  let sway = sin(age * 7.0 + random(cell, turn) * 6.28) * 5.0 * age;
  let at = start + vec2f(sway, -(12.0 + 34.0 * random(cell, turn + 33u)) * age);
  let glow = smoothstep(0.0, 0.15, age) * (1.0 - age) * air.amount;
  return square(i, at, 1.4, vec4f(mix(vec3f(1.0, 0.75, 0.3), vec3f(0.9, 0.25, 0.05), age) * glow, 0.0));
}

fn dust(i: u32, n: i32) -> Mote {
  let size = ${DUST_CELL}.0;
  let cell = cell_of(n, size);
  if (random(cell, 40u) < 0.55) { return nothing(); }
  let slow = air.time * (0.08 + 0.08 * random(cell, 41u));
  let round = vec2f(sin(slow + random(cell, 42u) * 6.28), cos(slow * 0.7 + random(cell, 43u) * 6.28));
  let at = (vec2f(cell) + 0.2 + 0.6 * vec2f(random(cell, 44u), random(cell, 45u))) * size + round * 14.0 - air.drift;
  if (any(at < vec2f(0.0)) || any(at >= air.game)) { return nothing(); }
  // By the light there, and none in the dark.
  let light = textureLoad(field, min(vec2i(at / 4.0), vec2i(textureDimensions(field)) - 1), 0).g;
  let lit = smoothstep(0.02, 0.09, light) * air.amount * (0.6 + 0.4 * sin(slow * 5.0 + random(cell, 46u) * 6.28));
  // The last number says it is dust, which shows only on what is lit itself.
  return square(i, at, 1.1, vec4f(vec3f(0.85, 0.75, 0.58) * 0.4 * lit, 1.0));
}

@vertex fn vs(@builtin(vertex_index) i: u32, @builtin(instance_index) n: u32) -> Mote {
  let embers = u32(cells(${EMBER_CELL}.0).x * cells(${EMBER_CELL}.0).y) * 2u;
  if (n < embers) {
    if (air.embers < 0.5) { return nothing(); }
    return ember(i, i32(n));
  }
  if (air.dust < 0.5) { return nothing(); }
  return dust(i, i32(n - embers));
}
@fragment fn fs(m: Mote) -> @location(0) vec4f {
  if (any(m.game < vec2f(0.0)) || any(m.game >= air.game) || covered(m.game)) { discard; }
  var shows = 1.0 - smoothstep(0.3, 1.0, length(m.off));
  if (m.colour.a > 0.5) {
    let size = vec2i(textureDimensions(world));
    let under = textureLoad(world, clamp(vec2i(m.game / air.game * vec2f(size)), vec2i(0), size - 1), 0).rgb;
    shows *= smoothstep(0.01, 0.08, dot(under, vec3f(0.3, 0.5, 0.2)));
  }
  return vec4f(m.colour.rgb * shows, 0.0);
}`;

// The passes' pipelines, onto a canvas of this format: of each its name and how it is described.
export function airPipes(device, format) {
  const pipe = (name, code, target) => [name, () => {
    const module = device.createShaderModule({ code });
    return { layout: 'auto', vertex: { module, entryPoint: 'vs' }, fragment: { module, entryPoint: 'fs', targets: [target] } };
  }];
  const add = { srcFactor: 'one', dstFactor: 'one' };
  return {
    source: pipe('air source', SOURCE_WGSL, { format: 'rg8unorm' }),
    spread: pipe('air spread', SPREAD_WGSL, { format: 'rgba8unorm' }),
    compose: pipe(`air ${format}`, COMPOSE_WGSL, { format }),
    // Added to what is there.
    motes: pipe(`air motes ${format}`, MOTES_WGSL, { format, blend: { color: add, alpha: add } }),
  };
}

// pass(encoder, name, view, pipeline, entries, more): enhance.mjs's. cache: pipes.mjs.
export function createAir(device, pass, cache) {
  const sampler = device.createSampler({ magFilter: 'linear', minFilter: 'linear' });
  const uniform = (size) => device.createBuffer({ size, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
  const how = uniform(16); const values = uniform(80);
  const still = matchMedia('(prefers-reduced-motion: reduce)');
  const usage = GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.TEXTURE_BINDING;
  // In place of the picture of what stands, where a frame has none: all floor.
  const nowhere = device.createTexture({ size: [1, 1], format: 'rgba8unorm', usage }).createView();
  let fields = null;   // the two quarter-size textures
  let under = null;    // the finished picture, at the canvas's size
  let kept = null;     // what the last pass to the canvas reads
  let drawn = -Infinity;
  let fresh = -Infinity;  // when a new frame was last drawn

  const texture = (had, width, height, format) => {
    if (had?.texture.width === width && had.texture.height === height && had.texture.format === format) return had;
    had?.texture.destroy();
    const made = device.createTexture({ size: [width, height], format, usage });
    return { texture: made, view: made.createView() };
  };

  function compose(encoder, target, now) {
    const { rect, game, place, drift, stand, amount, format } = kept;
    const time = still.matches ? 0 : now / 1000 % 3600;
    device.queue.writeBuffer(values, 0, new Float32Array([...rect, ...game,
      ...(place ? [place.x, place.y].map((v) => ((v % PERIOD) + PERIOD) % PERIOD) : [0, 0]), time, amount, place ? 1 : 0,
      still.matches ? 0 : 1, place?.tilted ? 1 : 0, place?.shift ?? 0,
      ...(drift ? [drift.x, drift.y] : [0, 0]),
      // Embers that do not rise are only dots: none then. Dust is for indoors.
      drift && !still.matches ? 1 : 0, drift && !place ? 1 : 0, under.texture.width, under.texture.height]));
    const pipes = airPipes(device, format);
    const air = cache.get(...pipes.compose);
    const mote = cache.get(...pipes.motes);
    const bound = (of, entries) => device.createBindGroup({ layout: of.getBindGroupLayout(0),
      entries: entries.map(([binding, resource]) => ({ binding, resource })) });
    const uniforms = { buffer: values };
    pass(encoder, 'air', target, air,
      [under.view, kept.source, kept.world, fields[1].view, sampler, uniforms], drift && ((p) => {
        const count = (size) => (Math.ceil(game[0] / size) + 2) * (Math.ceil(game[1] / size) + 2);
        p.setPipeline(mote);
        p.setBindGroup(0, bound(mote, [[0, fields[0].view], [1, kept.source], [2, kept.world], [3, fields[1].view], [5, uniforms]]));
        p.draw(6, count(EMBER_CELL) * 2 + count(DUST_CELL));
      }));
    drawn = now;
  }

  return {
    // Whether the standing picture is due to be drawn again.
    due: (now) => kept !== null && !still.matches && !document.hidden &&
      now - fresh >= STANDS_MS && now - drawn >= EVERY_MS,
    // The frame now drawn has no atmosphere: what was kept, and the textures, go.
    drop() {
      kept = null;
      for (const t of [under, ...(fields ?? [])]) t?.texture.destroy();
      under = fields = null;
    },
    // finish(view): draws the finished picture, of the canvas's size and format. again: only what
    // moves is drawn, over the finished picture as it was. stand: the picture of what stands, or
    // null; drift: how far the floor has moved, or null.
    draw(encoder, { source: front, world, added, size, game, rect, canvas, format, amount, place, drift, stand, again, target }, finish) {
      const now = performance.now();
      if (again && kept) return compose(encoder, target, now);
      under = texture(under, canvas[0], canvas[1], format);
      finish(under.view);
      const [wide, high] = [Math.ceil(game[0] / 4), Math.ceil(game[1] / 4)];
      fields = [texture(fields?.[0], wide, high, 'rg8unorm'), texture(fields?.[1], wide, high, 'rgba8unorm')];
      device.queue.writeBuffer(how, 0, new Float32Array([size[0] / game[0], 0, 0, 0]));
      const standing = stand ?? nowhere;
      const { source, spread } = airPipes(device, format);
      pass(encoder, 'air-source', fields[0].view, cache.get(...source), [world, added, { buffer: how }, standing]);
      pass(encoder, 'air-spread', fields[1].view, cache.get(...spread), [fields[0].view, sampler, standing]);
      kept = { source: front, world, rect, game, place, drift: stand && drift, stand: standing, amount, format };
      fresh = now;
      return compose(encoder, target, now);
    },
  };
}
