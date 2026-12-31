// Enhancements of the picture: the passes between a finished picture at the game's size (or, for
// the GPU scene, a whole multiple of it) and the canvas. Used by both presenters (present.mjs,
// scene.mjs). With everything off nothing here runs and the presenters draw as they always have.
//
// Nothing is shown that the game did not draw: black stays black, and no pass looks outside the
// picture. The one exception is "air" (air.mjs), which is off: a mist over what is drawn.
import { airPipes, createAir } from './air.mjs';
import { createPipeCache } from './pipes.mjs';
import { lessened } from './quality.mjs';

// light: the game's coloured light, which the WebGPU renderer takes (renderer.mjs); it is the game's own
// picture, so it is on unless turned off.
// colour, sprites, hdr: the renderer's as well. The scene drawn in full colour instead of the game's 256,
// so that light falls off smoothly and blends are exact; every sprite at twice its size, or four times
// from 1440p up, enlarged once, which needs a scene detail over 1; and light that adds up to more than
// white shown as such on a display that can.
// shadows, contact, relief: what full colour makes possible. Shadows with a soft edge; with those, ground
// that is darker close to what stands on it; and light that comes from somewhere, so that the side of a
// thing towards a fire is the brighter one.
// figures: the colours of people, monsters and things run into each other where they are alike, instead
// of in steps as large as the game's pixels (sprites that are enlarged only).
// air: the atmosphere (air.mjs), the renderer's too; in no preset.
// water: rivers and ponds ripple and catch the light there (full colour; scene-wgsl.mjs).
// fit: full colour's scene has the pixels it is shown with, "detail" being the most of them to a game's;
// over: twice as many where that would be under one and a half, for smoother edges.
// auto: less of them while the graphics card cannot keep up (quality.mjs).
// edges: an enlarged sprite's edges are mixed from both sides, not taken from one (sprites).
// crisp: text and panels keep the game's own pixels (sprites).
// fires: light falls from each fire and spell by itself, where the game has light (colour; lights.mjs).
// halo: the glow reaches further out, in several steps (bloom).
// peak: how bright the brightest is on a display with hdr, white being 1.
// vision: colours moved to where they can be told apart: 1 protan, 2 deutan, 3 tritan.
export const OFF = { auto: true, upscale: false, sharpen: 0, detail: 1, fit: false, over: false, bloom: 0, crt: false, brightness: 1, contrast: 1, saturation: 1,
  light: true, colour: false, sprites: false, hdr: false, shadows: false, contact: false, relief: false, figures: false, air: 0, water: false,
  edges: false, crisp: false, fires: false, halo: false, peak: 1.6, vision: 0 };
export const PRESETS = {
  original: OFF,
  sharp: { ...OFF, upscale: true, sharpen: 0.4 },
  enhanced: { ...OFF, colour: true, sprites: true, hdr: true, shadows: true, contact: true, relief: true, figures: true, fires: true, water: true, detail: 4, fit: true, over: true,
    upscale: true, sharpen: 0.2, bloom: 0.5, contrast: 1.05, saturation: 1.05 },
};
export const LIMITS = { sharpen: [0, 1], detail: [1, 4], bloom: [0, 1], brightness: [0.7, 1.4], contrast: [0.8, 1.3], saturation: [0, 1.5], air: [0, 1],
  peak: [1, 3], vision: [0, 3] };

function clean(from) {
  const out = { ...OFF };
  for (const [name, value] of Object.entries(from ?? {})) {
    if (!(name in OFF)) continue;
    if (typeof OFF[name] === 'boolean') out[name] = value === true;
    else if (Number.isFinite(value)) out[name] = Math.min(LIMITS[name][1], Math.max(LIMITS[name][0], value));
  }
  out.detail = Math.round(out.detail);
  out.vision = Math.round(out.vision);
  return out;
}

// "enhanced", "sharp,crt", "upscale,sharpen=0.5,x3,bloom": presets first, then single choices.
export function named(list) {
  let out = { ...OFF, auto: false };  // a test draws what it asked for
  const { auto } = out;
  for (const part of list.split(',').map((p) => p.trim()).filter(Boolean)) {
    const [name, value] = part.split('=');
    if (name in PRESETS) out = { ...out, ...PRESETS[name], auto };
    else if (/^x[123]$/.test(name)) out = { ...out, detail: Number(name[1]), fit: false };
    else if (name in OFF) out[name] = typeof OFF[name] === 'boolean' ? value !== '0' : Number(value ?? 0.5);
    else console.warn(`enhance: "${name}" is not known`);
  }
  return clean(out);
}

// What is wanted (chosen) and what of it is in use (value): less while quality.mjs says so. A player
// has "enhanced" until they choose otherwise (choose); asked is a test's list.
export function createSettings(asked = null) {
  const chosen = asked === null ? PRESETS.enhanced : named(asked);
  const settings = {
    chosen,
    value: chosen,
    level: 0,
    version: 1,
    choose(to) {
      settings.chosen = clean(to);
      settings.value = lessened(settings.chosen, settings.level);
      settings.version++;
    },
    lessen(level) {
      if (level === settings.level) return;
      settings.level = level;
      settings.value = lessened(settings.chosen, level);
      settings.version++;
    },
  };
  return settings;
}

export const changesPicture = (v) => v.upscale || v.sharpen > 0 || v.detail > 1 || v.bloom > 0 || v.crt ||
  v.brightness !== 1 || v.contrast !== 1 || v.saturation !== 1 || v.air > 0 || v.vision > 0 ||
  (v.hdr && v.peak !== OFF.peak);  // the peak is the last pass's to apply

// The game's own Gamma (55 to 255, 155 by default) and Contrast (0 to 100) options, as the game leaves them
// (WebHost_SetTone: gamma | contrast << 8, 0 where they change nothing), in the four numbers toned() takes.
// The curve is the one the original loaded into the display (Fog, FillArrayWithRandomInts, which builds the
// gamma ramps of its hardware renderers): "contrast" parts in a hundred of the line x * gamma / 100 and the
// rest of x to the power 100 / gamma. Its own default already raised the picture by 1.55, so here the curve
// is taken of x / 1.55: the defaults leave the picture as drawn, and either slider moves from there.
export function toneValues(word) {
  if (!word) return [0, 0, 0, 0];
  const gamma = word & 255;
  const contrast = Math.min((word >> 8) & 255, 99) / 99;  // the menu sends the slider's place, 0 to 99
  return [gamma / 155, contrast, 100 / gamma, 100 / 155];
}

export const TONE_WGSL = /* wgsl */ `
fn toned(c: vec3f, t: vec4f) -> vec3f {
  if (t.x <= 0.0) { return c; }
  let low = clamp(c, vec3f(0.0), vec3f(1.0));
  let curve = select(pow(low * t.w, vec3f(t.z)), vec3f(0.0), low <= vec3f(0.0));
  return mix(curve, min(low * t.x, vec3f(1.0)), t.y) + (c - low) * t.x;
}`;

const QUAD = /* wgsl */ `
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}`;

// The glow's source, at half the game's size. With the GPU scene it is what the game drew
// additively, as far as it can still be seen; otherwise only what is bright, in the world.
const BRIGHT_WGSL = QUAD + /* wgsl */ `
@group(0) @binding(0) var source: texture_2d<f32>;
@group(0) @binding(1) var world: texture_2d<f32>;
@group(0) @binding(2) var added: texture_2d<f32>;
@group(0) @binding(3) var pick: sampler;
@group(0) @binding(4) var<uniform> how: vec4f;  // has the world, has the additive draws, source pixels to a game pixel
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let size = vec2f(textureDimensions(source));
  let uv = p.xy / ceil(size / how.z / 2.0 - 0.01);
  var sum = vec3f(0.0);
  for (var k = 0; k < 4; k++) {
    let at = vec2i(clamp(uv * size + (vec2f(f32(k & 1), f32(k >> 1)) - 0.5) * how.z, vec2f(0.0), size - 1.0));
    var c = textureLoad(source, at, 0).rgb;
    // Where the finished picture is no longer the world's, a panel or text lies over it.
    if (how.x > 0.5 && any(abs(c - textureLoad(world, at, 0).rgb) > vec3f(0.002))) { continue; }
    if (how.y > 0.5) {
      c = min(c, textureSampleLevel(added, pick, (vec2f(at) + 0.5) / size, 0.0).rgb);
      c *= smoothstep(0.15, 0.55, max(c.r, max(c.g, c.b)));
    } else {
      // By brightness, warm light more than grey stone or snow.
      let high = max(c.r, max(c.g, c.b));
      let low = min(c.r, min(c.g, c.b));
      c *= smoothstep(0.62, 0.95, high) * (0.25 + 0.75 * smoothstep(0.15, 0.6, (high - low) / max(high, 0.001)));
    }
    sum += c;
  }
  return vec4f(sum / 4.0, 1.0);
}`;

// Half the size again, then a Gaussian in two directions.
const BLUR_WGSL = QUAD + /* wgsl */ `
@group(0) @binding(0) var source: texture_2d<f32>;
@group(0) @binding(1) var pick: sampler;
@group(0) @binding(2) var<uniform> step_: vec4f;  // one source texel, and the direction
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let scale = select(1.0, 2.0, step_.z + step_.w == 0.0);
  let uv = p.xy * scale * step_.xy;
  if (scale > 1.5) { return textureSampleLevel(source, pick, uv, 0.0); }
  let d = step_.xy * step_.zw;
  var sum = textureSampleLevel(source, pick, uv, 0.0) * 0.227;
  sum += (textureSampleLevel(source, pick, uv + d * 1.385, 0.0) + textureSampleLevel(source, pick, uv - d * 1.385, 0.0)) * 0.316;
  sum += (textureSampleLevel(source, pick, uv + d * 3.231, 0.0) + textureSampleLevel(source, pick, uv - d * 3.231, 0.0)) * 0.070;
  return sum;
}`;

// "halo": in place of the blur above, the source halved again and again and brought back up, each size
// mixed into the next, in sixteen bits a channel. The mix keeps the sum of the light as it was: the
// glow reaches further and is fainter close by, and adds none to the picture.
export const HALO_LEVELS = 4;  // below the half size one of the source
const HALO_DOWN_WGSL = QUAD + /* wgsl */ `
@group(0) @binding(0) var source: texture_2d<f32>;
@group(0) @binding(1) var pick: sampler;
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let texel = 1.0 / vec2f(textureDimensions(source));
  let uv = p.xy * 2.0 * texel;
  var sum = textureSampleLevel(source, pick, uv, 0.0) * 4.0;
  for (var k = 0; k < 4; k++) {
    sum += textureSampleLevel(source, pick, uv + (vec2f(f32(k & 1), f32(k >> 1)) * 2.0 - 1.0) * texel, 0.0);
  }
  return sum / 8.0;
}`;
const HALO_UP_WGSL = QUAD + /* wgsl */ `
@group(0) @binding(0) var high: texture_2d<f32>;
@group(0) @binding(1) var low: texture_2d<f32>;
@group(0) @binding(2) var pick: sampler;
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let uv = p.xy / vec2f(textureDimensions(high));
  let d = 1.0 / vec2f(textureDimensions(low));
  var sum = vec4f(0.0);
  for (var y = -1; y <= 1; y++) {
    for (var x = -1; x <= 1; x++) {
      sum += textureSampleLevel(low, pick, uv + vec2f(f32(x), f32(y)) * d, 0.0) * f32((2 - abs(x)) * (2 - abs(y))) / 16.0;
    }
  }
  return mix(textureLoad(high, vec2i(p.xy), 0), sum, 0.6);
}`;

// "vision": colours a colour blind player sees alike are moved apart, in light and not in the display's
// numbers. What the eye loses (the colour less what a simulator, Machado 2009 at full strength, leaves of
// it) is put into the channels it still has; the shares were searched for the item names' colours. Rows.
export const VISION = [
  [[1, 0, 0], [0.7332, 0.1611, 0.1057], [-0.8438, 1.1007, 0.7431]],       // protan
  [[1, 0, 0], [0.6327, 0.1394, 0.228], [-0.6209, 0.8177, 0.8032]],        // deutan
  [[1.0019, 0.2765, -0.2784], [0.0784, 1.0692, -0.1476], [0, 0, 1]],      // tritan
];
// As a shader's mat3x3f lies in a buffer: by columns, each in four numbers.
export const visionValues = (vision) => {
  const m = VISION[vision - 1] ?? [[1, 0, 0], [0, 1, 0], [0, 0, 1]];
  return [0, 1, 2].flatMap((column) => [m[0][column], m[1][column], m[2][column], 0]);
};

// Into the canvas. Coordinates: "texel" counts the source's pixels (the game's, or the scene's at a
// multiple of them).
const FINAL_WGSL = QUAD + TONE_WGSL + /* wgsl */ `
struct Look {
  rect: vec4f, size: vec2f, blocks: f32, nearest: f32,
  game: vec2f, upscale: f32, sharpen: f32,
  bloom: f32, crt: f32, brightness: f32, contrast: f32,
  saturation: f32, has_world: f32, has_paint: f32, peak: f32,  // peak: the brightest there is, white being 1
  paint: vec4f,  // where the picture's (0, 0) is on the painting, and one of its pixels there
  tone: vec4f,   // the game's gamma and contrast (toneValues)
  raw: f32,      // the source is the scene's own colours, not yet a picture's
  vision: f32,
  see: mat3x3f,  // visionValues
};
@group(0) @binding(0) var source: texture_2d<f32>;
@group(0) @binding(1) var world: texture_2d<f32>;
@group(0) @binding(2) var glow: texture_2d<f32>;
@group(0) @binding(3) var pick: sampler;
@group(0) @binding(4) var<uniform> look: Look;
@group(0) @binding(5) var painting: texture_2d<f32>;
@group(0) @binding(6) var bare: texture_2d<f32>;

// The scene's colours may add up to more than white: cut off there, or on a display that shows more,
// eased up to its peak.
fn limit(c: vec3f) -> vec3f {
  if (look.raw < 0.5) { return c; }
  if (look.peak <= 1.0) { return clamp(c, vec3f(0.0), vec3f(1.0)); }
  let room = look.peak - 1.0;
  return select(max(c, vec3f(0.0)), look.peak - room * exp((1.0 - c) / room), c > vec3f(1.0));
}

// A menu's painting, round and behind what the game drew over its own background (as present.mjs).
fn painted(p: vec2f) -> vec3f {
  let game = (p - look.rect.xy) / look.rect.zw * look.game;
  let far = (look.paint.xy + game * look.paint.zw) / vec2f(textureDimensions(painting));
  let within = all(far >= vec2f(0.0)) && all(far < vec2f(1.0));
  return select(vec3f(0.0), textureSampleLevel(painting, pick, far, 0.0).rgb, within);
}
fn drawn(at: vec2i) -> f32 {
  if (any(at < vec2i(0)) || any(at >= vec2i(look.size))) { return 0.0; }
  return select(0.0, 1.0, any(abs(textureLoad(source, at, 0).rgb - textureLoad(bare, at, 0).rgb) > vec3f(0.002)));
}
fn over(texel: vec2f, scale: f32) -> f32 {
  if (look.nearest > 0.5) { return drawn(vec2i(floor(texel))); }
  let seam = floor(texel + 0.5);
  let point = seam + clamp((texel - seam) * max(scale, 1.0), vec2f(-0.5), vec2f(0.5)) - 0.5;
  let at = vec2i(floor(point));
  let part = point - floor(point);
  return mix(mix(drawn(at), drawn(at + vec2i(1, 0)), part.x), mix(drawn(at + vec2i(0, 1)), drawn(at + vec2i(1, 1)), part.x), part.y);
}

fn load(at: vec2i) -> vec3f {
  return limit(textureLoad(source, clamp(at, vec2i(0), vec2i(look.size) - 1), 0).rgb);
}
fn sample(texel: vec2f) -> vec3f {
  return limit(textureSampleLevel(source, pick, texel / look.size, 0.0).rgb);
}
fn apart(a: vec3f, b: vec3f) -> f32 {
  let d = abs(a - b);
  return dot(d, vec3f(0.3, 0.5, 0.2));
}
fn covered(at: vec2i) -> bool {  // by a panel or text
  return look.has_world > 0.5 && any(abs(load(at) - limit(textureLoad(world, clamp(at, vec2i(0), vec2i(look.size) - 1), 0).rgb)) > vec3f(0.002));
}

// The source at a point, "scale" canvas pixels to a source pixel.
fn picture(texel: vec2f, scale: f32, plain: bool) -> vec3f {
  if (scale < 0.999) {
    // Fewer canvas pixels than the scene has: four samples over the pixel's own area.
    let q = 0.25 / scale;
    return (sample(texel + vec2f(-q, -q)) + sample(texel + vec2f(q, -q)) +
            sample(texel + vec2f(-q, q)) + sample(texel + vec2f(q, q))) / 4.0;
  }
  let at = vec2i(floor(texel));
  // A source pixel's own colour across it, mixed only over one canvas pixel at its edge.
  let seam = floor(texel + 0.5);
  var c = sample(seam + clamp((texel - seam) * scale, vec2f(-0.5), vec2f(0.5)));
  if (plain || scale < 1.2) { return c; }
  // The quarter of the pixel the point is in, and the three neighbours that meet its corner. Where
  // the two beside it are alike and this pixel differs from both, an edge runs across the corner:
  // it is drawn as a straight diagonal in place of a step.
  let f = texel - floor(texel) - 0.5;
  let s = vec2i(select(-1, 1, f.x >= 0.0), select(-1, 1, f.y >= 0.0));
  let e = load(at);
  let h = load(at + vec2i(s.x, 0));
  let v = load(at + vec2i(0, s.y));
  let d = load(at + s);
  let beside = apart(h, v);
  let across = min(apart(e, h), apart(e, v));
  // A one pixel diagonal line through this pixel is left whole.
  let line = apart(e, d) < 0.06 && across > 0.1;
  if (beside < 0.09 && across > 0.12 && beside * 2.0 < across && !line) {
    let cut = clamp((abs(f.x) + abs(f.y) - 0.5) * scale * 0.7 + 0.5, 0.0, 1.0);
    c = mix(c, (h + v) * 0.5, cut);
  }
  return c;
}

@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let at = (p.xy - look.rect.xy) / look.rect.zw;
  let painting_up = look.has_paint > 0.5;
  if (!painting_up && (any(at < vec2f(0.0)) || any(at >= vec2f(1.0)))) { return vec4f(0.0, 0.0, 0.0, 1.0); }
  let texel = at * look.size;
  let near = vec2i(clamp(texel, vec2f(0.0), look.size - 1.0));
  let scale = look.rect.z / look.size.x;
  let ui = covered(near);
  var c: vec3f;
  if (look.upscale > 0.5) {
    c = picture(texel, scale, ui);
  } else if (scale < 0.999) {
    c = picture(texel, scale, true);
  } else {
    // As the plain scale pass.
    let seam = floor(texel + 0.5);
    let edge = seam + clamp((texel - seam) * look.blocks, vec2f(-0.5), vec2f(0.5));
    c = select(sample(select(edge, texel, look.blocks < 1.5)), load(near), look.nearest > 0.5);
  }
  if (look.sharpen > 0.0) {
    // Against the neighbours a source pixel away, and never past the brightest or darkest of them,
    // which is what keeps edges from ringing.
    let l = sample(texel + vec2f(-1.0, 0.0));
    let r = sample(texel + vec2f(1.0, 0.0));
    let u = sample(texel + vec2f(0.0, -1.0));
    let d = sample(texel + vec2f(0.0, 1.0));
    let low = min(c, min(min(l, r), min(u, d)));
    let high = max(c, max(max(l, r), max(u, d)));
    c = clamp(c + (c - (l + r + u + d) * 0.25) * look.sharpen * 1.2, low, high);
  }
  if (look.bloom > 0.0 && !ui) {
    let light = textureSampleLevel(glow, pick, at, 0.0).rgb * look.bloom * 1.6;
    c = c + light * max(vec3f(look.peak) - c, vec3f(0.0)) / look.peak;
  }
  if (painting_up) {
    let under = (painted(p.xy + vec2f(-0.25, -0.25)) + painted(p.xy + vec2f(0.25, -0.25)) +
                 painted(p.xy + vec2f(-0.25, 0.25)) + painted(p.xy + vec2f(0.25, 0.25))) / 4.0;
    c = mix(under, c, over(texel, scale));
  }
  // None of these lifts black.
  c = clamp(c * look.brightness, vec3f(0.0), vec3f(look.peak));
  if (look.contrast != 1.0) {
    let over = max(c - 1.0, vec3f(0.0));
    c = min(c, vec3f(1.0));
    let low = 0.5 * pow(2.0 * c, vec3f(look.contrast));
    let high = 1.0 - 0.5 * pow(2.0 - 2.0 * c, vec3f(look.contrast));
    c = select(high, low, c < vec3f(0.5)) + over;
  }
  // Under nothing in a channel is a colour outside sRGB, which a display brighter than white has.
  c = clamp(mix(vec3f(dot(c, vec3f(0.2126, 0.7152, 0.0722))), c, look.saturation), vec3f(select(0.0, -0.2, look.peak > 1.0)), vec3f(look.peak));
  if (look.crt > 0.5) {
    // A soft one: a dimmer gap between the game's lines, a faint colour mask, darker corners. No
    // curve, so the pointer stays where the picture shows it.
    let row = fract(at.y * look.game.y);
    let gap = 0.5 - 0.5 * cos(row * 6.2831853);
    let tall = look.rect.w / look.game.y;
    let lines = 1.0 - clamp((tall - 1.5) / 1.5, 0.0, 1.0) * 0.28 * (1.0 - gap) * (1.0 - 0.5 * max(c.r, max(c.g, c.b)));
    let column = u32(p.x) % 3u;
    let mask = vec3f(select(0.94, 1.06, column == 0u), select(0.94, 1.06, column == 1u), select(0.94, 1.06, column == 2u));
    let off = at - 0.5;
    c = c * lines * mask * (1.0 - 0.35 * dot(off, off) * dot(off, off) * 4.0) * 1.06;
  }
  if (look.vision > 0.5) {
    c = pow(clamp(look.see * pow(max(c, vec3f(0.0)), vec3f(2.2)), vec3f(0.0), vec3f(pow(look.peak, 2.2))), vec3f(1.0 / 2.2));
  }
  c = toned(c, look.tone);
  return vec4f(c, 1.0);
}`;

// Times passes where the adapter has timestamp queries (a test asks for it). stats.passes is
// { name: [milliseconds in all, passes timed] }.
export function createTimer(device, stats) {
  if (!device.features.has('timestamp-query')) return { writes: () => undefined, resolve: () => () => {} };
  const COUNT = 512;
  const set = device.createQuerySet({ type: 'timestamp', count: COUNT });
  let used = 0; let names = [];
  const free = [];
  stats.passes = {};
  return {
    writes(name) {
      if (used + 2 > COUNT) return undefined;
      names.push(name);
      used += 2;
      return { querySet: set, beginningOfPassWriteIndex: used - 2, endOfPassWriteIndex: used - 1 };
    },
    // Before the encoder is finished; the function returned is called after it is submitted.
    resolve(encoder) {
      if (!used) return () => {};
      const took = names; const count = used;
      names = []; used = 0;
      const slot = free.pop() ?? {
        from: device.createBuffer({ size: COUNT * 8, usage: GPUBufferUsage.QUERY_RESOLVE | GPUBufferUsage.COPY_SRC }),
        to: device.createBuffer({ size: COUNT * 8, usage: GPUBufferUsage.COPY_DST | GPUBufferUsage.MAP_READ }),
      };
      encoder.resolveQuerySet(set, 0, count, slot.from, 0);
      encoder.copyBufferToBuffer(slot.from, 0, slot.to, 0, count * 8);
      return () => slot.to.mapAsync(GPUMapMode.READ, 0, count * 8).then(() => {
        const at = new BigUint64Array(slot.to.getMappedRange(0, count * 8));
        took.forEach((name, i) => {
          const ns = Number(at[2 * i + 1] - at[2 * i]);
          if (ns < 0 || ns > 1e9) return;
          const sum = stats.passes[name] ??= [0, 0, 0];  // in all, passes, the longest
          sum[0] += ns / 1e6;
          sum[1]++;
          sum[2] = Math.max(sum[2], ns / 1e6);
        });
        slot.to.unmap();
        free.push(slot);
      }).catch(() => { /* the device is gone */ });
    },
  };
}

// format: the canvas's, unless draw() is told another.
export function createEnhancer(device, format, settings, timer, cache = createPipeCache(device)) {
  const whole = (code, target, constants = {}) => () => {
    const module = device.createShaderModule({ code });
    return { layout: 'auto', vertex: { module, entryPoint: 'vs' },
      fragment: { module, entryPoint: 'fs', targets: [{ format: target }], constants } };
  };
  const BRIGHT = ['enhance bright', whole(BRIGHT_WGSL, 'rgba8unorm')];
  const BLUR = ['enhance blur', whole(BLUR_WGSL, 'rgba8unorm')];
  const final = (onto) => [`enhance final ${onto}`, whole(FINAL_WGSL, onto)];
  const HALO_DOWN = ['enhance halo down', whole(HALO_DOWN_WGSL, 'rgba16float')];
  const HALO_UP = ['enhance halo up', whole(HALO_UP_WGSL, 'rgba16float')];
  let halo = null;  // its textures, for one glow chain
  let pipes = null;  // made when something is first chosen
  const sampler = device.createSampler({ magFilter: 'linear', minFilter: 'linear' });
  const uniform = (size) => device.createBuffer({ size, usage: GPUBufferUsage.UNIFORM | GPUBufferUsage.COPY_DST });
  const usage = GPUTextureUsage.RENDER_ATTACHMENT | GPUTextureUsage.TEXTURE_BINDING;
  let none = null;    // stands in for the world, the additive draws and the glow
  let chain = null;   // the glow's textures, for one game size
  let atmosphere = null;  // air.mjs, once chosen

  function make() {
    pipes = { bright: cache.get(...BRIGHT), blur: cache.get(...BLUR), look: uniform(176), how: uniform(16) };
    none = device.createTexture({ size: [1, 1], format: 'rgba8unorm', usage }).createView();
  }

  function glowChain(width, height) {
    if (chain && chain.width === width && chain.height === height) return chain;
    chain?.textures.forEach((t) => t.destroy());
    const textures = [2, 4, 4].map((by) => device.createTexture({ size: [Math.ceil(width / by), Math.ceil(height / by)], format: 'rgba8unorm', usage }));
    const [half, quarter, other] = textures.map((t) => t.createView());
    const step = (texture, x, y) => {
      const buffer = uniform(16);
      device.queue.writeBuffer(buffer, 0, new Float32Array([1 / texture.width, 1 / texture.height, x, y]));
      return buffer;
    };
    const blur = (from, buffer) => device.createBindGroup({ layout: pipes.blur.getBindGroupLayout(0), entries: [
      { binding: 0, resource: from }, { binding: 1, resource: sampler }, { binding: 2, resource: { buffer } }] });
    chain = { width, height, textures, half, quarter, other,
      down: blur(half, step(textures[0], 0, 0)), across: blur(quarter, step(textures[1], 1, 0)), up: blur(other, step(textures[2], 0, 1)) };
    return chain;
  }

  // The glow's source (c.half) spread over HALO_LEVELS halvings and back to a quarter of the game's size.
  function haloed(encoder, c) {
    if (halo?.chain !== c) {
      halo?.textures.forEach((t) => t.destroy());
      const textures = [];
      const make = (level) => {
        const by = 2 << level;
        textures.push(device.createTexture({ size: [Math.ceil(c.width / by), Math.ceil(c.height / by)], format: 'rgba16float', usage }));
        return textures.at(-1).createView();
      };
      const downs = Array.from({ length: HALO_LEVELS }, (_, i) => make(i + 1));
      const ups = Array.from({ length: HALO_LEVELS - 1 }, (_, i) => make(i + 1));
      halo = { chain: c, textures, downs, ups };
    }
    const down = cache.get(...HALO_DOWN);
    halo.downs.forEach((view, i) => pass(encoder, 'halo-down', view, down, [i ? halo.downs[i - 1] : c.half, sampler]));
    let low = halo.downs[HALO_LEVELS - 1];
    for (let i = HALO_LEVELS - 2; i >= 0; i--) {
      pass(encoder, 'halo-up', halo.ups[i], cache.get(...HALO_UP), [halo.downs[i], low, sampler]);
      low = halo.ups[i];
    }
    return low;
  }

  // more: what else is drawn over it in the same pass.
  function pass(encoder, name, view, pipe, entries, more) {
    const p = encoder.beginRenderPass({ timestampWrites: timer.writes(name),
      colorAttachments: [{ view, loadOp: 'clear', clearValue: [0, 0, 0, 1], storeOp: 'store' }] });
    p.setPipeline(pipe);
    p.setBindGroup(0, Array.isArray(entries) ? device.createBindGroup({ layout: pipe.getBindGroupLayout(0),
      entries: entries.map((resource, binding) => ({ binding, resource })) }) : entries);
    p.draw(3);
    more?.(p);
    p.end();
  }

  return {
    settings,
    // What the choices v draw with, made ahead for a canvas of this format.
    prepare: (v, onto) =>(changesPicture(v) ? Promise.all([cache.ready(...BRIGHT), cache.ready(...BLUR), cache.ready(...final(onto)),
      ...(v.halo ? [cache.ready(...HALO_DOWN), cache.ready(...HALO_UP)] : []),
      ...(v.air > 0 ? Object.values(airPipes(device, onto)).map((pipe) => cache.ready(...pipe)) : [])]) : null),
    // Whether the presenter is to draw through here.
    active: () => changesPicture(settings.value),
    // Whether the game is to mark where its world ends and the panels begin.
    wantsWorld: () => settings.value.upscale || settings.value.bloom > 0 || settings.value.air > 0,
    // Whether the standing picture is to be drawn again, for what moves in it (draw with air.again).
    animates: (now) => settings.value.air > 0 && !!atmosphere?.due(now),
    // source: a view of the picture, size: its pixels; game: the game's size; world: the picture
    // before panels and text, or null; added: the additive draws, or null; scene: the picture is
    // the GPU scene's; view: viewValues()'s; target: the canvas's view; painting: a menu's
    // { view, ox, oy, s, sy, bare } (bare: the picture before anything was drawn over its background);
    // format: the target's; bright: it shows more than white; air: { canvas: its size, place: the
    // camera's in the world, or null, again: the picture is the one drawn last }.
    draw(encoder, args) {
      if (!pipes) make();
      const v = settings.value;
      const { source, size, game, world, added, scene, view, target, air, format: onto = format } = args;
      if (!(v.air > 0 && scene && world && added && air)) {
        atmosphere?.drop();
        this.picture(encoder, args);
        return;
      }
      (atmosphere ??= createAir(device, pass, cache)).draw(encoder, { ...air, source, world, added, size, game, target,
        rect: [view[0], view[1], view[2], view[3]], format: onto, amount: v.air },
        (into) => this.picture(encoder, { ...args, target: into }));
    },
    // The finished picture, as draw() takes it, without the atmosphere.
    picture(encoder, { source, size, game, world = null, added = null, scene = false, view, target, painting = null,
      format: onto = format, bright = false, tone = [0, 0, 0, 0], raw = false }) {
      const v = settings.value;
      let glow = none;
      // Without the GPU scene and without the world's mark there is no telling text from light.
      const bloom = v.bloom > 0 && (world || added) ? v.bloom : 0;
      if (bloom) {
        const c = glowChain(game[0], game[1]);
        device.queue.writeBuffer(pipes.how, 0, new Float32Array([world ? 1 : 0, scene && added ? 1 : 0, size[0] / game[0], 0]));
        pass(encoder, 'glow-bright', c.half, pipes.bright, [source, world ?? none, added ?? none, sampler, { buffer: pipes.how }]);
        if (v.halo) {
          glow = haloed(encoder, c);
        } else {
          pass(encoder, 'glow-down', c.quarter, pipes.blur, c.down);
          pass(encoder, 'glow-across', c.other, pipes.blur, c.across);
          pass(encoder, 'glow-up', c.quarter, pipes.blur, c.up);
          glow = c.quarter;
        }
      }
      device.queue.writeBuffer(pipes.look, 0, new Float32Array([
        view[0], view[1], view[2], view[3], size[0], size[1], view[6], view[7],
        game[0], game[1], v.upscale ? 1 : 0, v.sharpen,
        bloom, v.crt ? 1 : 0, v.brightness, v.contrast,
        v.saturation, world ? 1 : 0, painting ? 1 : 0, bright ? v.peak : 1,
        painting?.ox ?? 0, painting?.oy ?? 0, painting?.s ?? 1, painting?.sy ?? 1, ...tone, raw ? 1 : 0, v.vision ? 1 : 0, 0, 0,
        ...visionValues(v.vision)]));
      pass(encoder, 'final', target, cache.get(...final(onto)),[source, world ?? none, glow, sampler, { buffer: pipes.look },
        painting?.view ?? none, painting?.bare ?? none]);
    },
  };
}
