// The shaders that draw the game's scene (renderer.mjs). The scene is drawn in one of two ways:
//
// In palette indices, as the software renderer draws it and equal to it pixel for pixel. A blend
// looks its result up in the game's 256-colour tables, so it needs what lies under it: the backdrop,
// a copy of the scene. The game's side puts the draws in an order that needs few copies
// (wgStream.cpp, Level).
//
// In full colour: the light is not in 32 steps, a blend is the graphics hardware's, and a texel
// between two others is their mean. What the blends and the light come to is what the game's tables
// were made from: level l of the light is (l + 1) / 32 of the colour, the first three blends are a
// quarter, a half and three quarters, the fourth adds.
//
// Everything in front of the scene is one pass however many draws there are.
import { LIGHTS_WGSL } from './lights.mjs';

const TRIANGLE = /* wgsl */ `
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}`;

const VIEW = /* wgsl */ `
struct View {
  size: vec2f,    // the game's picture
  detail: vec2f,  // scene pixels a game pixel, across and down
  // For what moves in a kept frame (flag 0x8000): how much of the way from its place a tick ago is
  // still to go, whether it may stand between whole pixels, how far the mouse has gone since it was
  // drawn, and what the tiles that are not four corners are cut to (left, right, bottom).
  left: f32,
  fine: f32,
  mouse: vec2f,
  clip: vec3f,
  water: f32,     // full colour: 0 none, else 1 + the seconds that the water has been moving
};`;

// One draw is one instance of a strip of four corners (Source/D2WebGpu/Src/wgStream.h, Instance).
const DRAW = VIEW + /* wgsl */ `
@group(0) @binding(0) var<uniform> view: View;
@group(0) @binding(1) var atlas: texture_2d_array<u32>;
@group(0) @binding(2) var tables: texture_2d<u32>;
@group(0) @binding(3) var backdrop: texture_2d<u32>;
@group(0) @binding(4) var colours: texture_2d<f32>;
// The pages of enlarged pictures (enlarge.mjs, CHUNKS).
@group(0) @binding(10) var fine0: texture_2d_array<u32>;
@group(0) @binding(11) var fine1: texture_2d_array<u32>;
@group(0) @binding(12) var fine2: texture_2d_array<u32>;
@group(0) @binding(13) var fine3: texture_2d_array<u32>;
@group(0) @binding(14) var fine4: texture_2d_array<u32>;
@group(0) @binding(15) var fine5: texture_2d_array<u32>;
@group(0) @binding(16) var fine6: texture_2d_array<u32>;
@group(0) @binding(17) var fine7: texture_2d_array<u32>;

// How large the draw's picture is where it lies: 1 in the atlas, 2 or 4 in a page.
// In two bits a size leaves free, none being over 2048.
fn enlarged(size: u32) -> i32 { return 1 << ((size >> 12u) & 3u); }
fn extent_of(size: u32) -> vec2u { return vec2u(size & 0xfffu, (size >> 16u) & 0xfffu); }
// The corner of the draw's picture there. A page's places are even, and kept in halves.
fn lies(v: u32, size: u32) -> vec2i { return place(v) * select(2, 1, enlarged(size) == 1); }
// A texel of the draw's picture, by its size's word; layer is the atlas's, or the page.
fn fetch(size: u32, layer: i32, at: vec2i) -> vec2u {
  if (enlarged(size) == 1) { return textureLoad(atlas, at, layer, 0).rg; }
  let both = in_page(layer, at);
  // A picture in one channel alone: its index, and 0 where nothing is. 3: a picture whose edges are
  // mixed (ENLARGE_WGSL), of which this is the texel's main colour.
  let plane = (size >> 14u) & 3u;
  if (plane == 0u) { return both; }
  let index = both[select(plane - 1u, 0u, plane == 3u)];
  return vec2u(index, min(index, 1u));
}
fn in_page(layer: i32, at: vec2i) -> vec2u {
  switch layer {
    case 0: { return textureLoad(fine0, at, 0, 0).rg; }
    case 1: { return textureLoad(fine1, at, 0, 0).rg; }
    case 2: { return textureLoad(fine2, at, 0, 0).rg; }
    case 3: { return textureLoad(fine3, at, 0, 0).rg; }
    case 4, 5: { return textureLoad(fine4, at, layer - 4, 0).rg; }
    case 6, 7: { return textureLoad(fine5, at, layer - 6, 0).rg; }
    case 8, 9, 10, 11: { return textureLoad(fine6, at, layer - 8, 0).rg; }
    default: { return textureLoad(fine7, at, layer - 12, 0).rg; }
  }
}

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
  // How far the draw stands from the whole pixels of its record (not four corners).
  @location(6) @interpolate(flat) shift: vec2f,
};

fn pair(v: u32) -> vec2i {
  let s = bitcast<i32>(v);
  return vec2i(extractBits(s, 0u, 16u), extractBits(s, 16u, 16u));
}
// Where the picture is in its layer; the bits above are flags.
fn place(v: u32) -> vec2i { return vec2i(i32(v & 0x7ffu), i32((v >> 16u) & 0x7ffu)); }
// How far the draw stands from its whole pixel.
fn nudge(v: u32) -> vec2f { return vec2f(f32((v >> 11u) & 7u), f32((v >> 27u) & 7u)) / 8.0; }
// The same with what is left of its way to its place in a kept frame. a: the record's fourth word,
// before: its seventeenth.
fn shifted(a: u32, before: u32) -> vec2f {
  if ((a & 0x80000000u) != 0u) { return nudge(a) + view.mouse; }
  let by = nudge(a) + vec2f(pair(before)) / 8.0 * view.left;
  return select(by, floor(by + 0.5), view.fine < 0.5 || (a & 0x40000000u) != 0u);
}

@vertex fn vs(@builtin(vertex_index) i: u32, @location(0) a: vec4u, @location(1) b: vec4u, @location(2) c: vec4u,
              @location(3) d: vec4u, @location(4) e: vec4u) -> Out {
  return corner(i, a, b, c, d, e);
}
fn corner(i: u32, a: vec4u, b: vec4u, c: vec4u, d: vec4u, e: vec4u) -> Out {
  let lo = pair(a.x);
  let hi = pair(a.y);
  let moves = (b.y & 32768u) != 0u;
  var shift = nudge(a.w);
  // The whole pixels the draw touches.
  var at = vec2f(vec2i(select(lo.x, hi.x, (i & 1u) != 0u), select(lo.y, hi.y, (i & 2u) != 0u)));
  if (moves) {
    shift = shifted(a.w, e.x);
    at += select(floor(shift), ceil(shift), vec2<bool>((i & 1u) != 0u, (i & 2u) != 0u));
  }
  var uvl = vec3f();
  var tint = vec3f();
  if ((b.y & 16384u) != 0u) {
    shift = vec2f();
    var corners = array<u32, 4>(a.x, a.y, a.z, b.z);
    var texels = array<u32, 4>(c.z, c.w, d.x, d.y);
    at = vec2f(pair(corners[i]));
    if (moves) {
      // Tiles that meet have a corner in common, now and a tick ago, and so on the way too.
      var before = array<u32, 4>(e.x, e.y, e.z, e.w);
      at = mix(at, vec2f(pair(before[i])), view.left);
      if (view.fine < 0.5) { at = floor(at + 0.5); }
    }
    at *= select(1.0, 0.125, (a.w & 16384u) != 0u);
    uvl = vec3f(vec2f(pair(texels[i])), f32((c.y >> (8u * i)) & 255u));
    let five = (select(d.z, d.w, i > 1u) >> (16u * (i & 1u))) & 65535u;
    tint = vec3f(f32(five & 31u) / 31.0, f32((five >> 5u) & 63u) / 63.0, f32(five >> 11u) / 31.0);
  }
  return Out(vec4f(at.x * 2.0 / view.size.x - 1.0, 1.0 - at.y * 2.0 / view.size.y, 0.0, 1.0), a, b, c, uvl, d, tint, shift);
}

// Whether a game pixel is past the edge that the tiles which are not four corners end at. Those that
// do not move were cut before.
fn past_edge(v: Out, p: vec2f) -> bool {
  let kind = (v.b.y >> 20u) & 15u;
  return (v.b.y & 0xc000u) == 0x8000u && kind >= 3u && kind <= 6u && (p.x < view.clip.x || p.x >= view.clip.y || p.y >= view.clip.z);
}

fn entry(row: u32, column: u32) -> u32 {
  return textureLoad(tables, vec2i(i32(column), i32(row)), 0).r;
}
fn colour(word: u32) -> vec3f { return unpack4x8unorm(word).rgb; }
`;

export const INDEXED_WGSL = DRAW + /* wgsl */ `
// The pixel's index, what it was before a blend took what lies under into it, and where it is in
// the draw's light.
struct Pixel { index: u32, source: u32, column: i32, row: i32 };

fn draw(v: Out) -> Pixel {
  // A sprite's texel and the light are a game pixel's; a quad's texel (the perspective view) and
  // what lies under a blend are the scene pixel's.
  let point = v.position.xy / view.detail - v.shift;
  if (past_edge(v, v.position.xy / view.detail)) { discard; }
  let p = vec2i(floor(point));
  let whole = vec2i(floor(v.shift));
  let flags = v.b.y;
  let origin = pair(v.a.z);
  let upward = (flags & 32u) != 0u;
  let k = select(p.y - origin.y, origin.y - p.y, upward);
  var column = p.x - origin.x + select(0, k, (flags & 64u) != 0u);
  var row = bitcast<i32>(v.b.z) + k * select(1, 2, (flags & 16u) != 0u);
  // How far into its texel the point is, for an atlas that has more than one there.
  var within = fract(point);
  if (upward) { within.y = 1.0 - within.y; }
  let quad = (flags & 16384u) != 0u;
  if (quad) {
    column = i32(floor(v.uvl.x));
    row = i32(floor(v.uvl.y));
    within = fract(v.uvl.xy);
  }
  var t = flags >> 24u;
  var run = 0;
  if ((flags & 512u) != 0u) {
    let extent = vec2i(extent_of(v.b.x));
    if (column < 0 || row < 0 || column >= extent.x || row >= extent.y) { discard; }
    let texels = enlarged(v.b.x);
    let texel = fetch(v.b.x, i32(flags & 15u),
      lies(v.a.w, v.b.x) + vec2i(column, row) * texels + vec2i(within * f32(texels)));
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
    let edge = select(0, i32(view.size.x) / 2, (flags & 4096u) != 0u);
    lightColumn -= max(0, edge - (p.x + whole.x - run));
  }
  if ((flags & 8192u) != 0u) { lightRow -= max(0, -origin.y - whole.y); }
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

// With the light's colour: another target takes what it takes from each channel, mixed into what
// is there by as much of the pixel as this draw makes.
struct Lit { @location(0) at: vec2u, @location(1) tint: vec4f };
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

// The scene's indices through the frame's palette; "added": only what the screen blend (draw mode 3,
// the class's low four bits) wrote and nothing has covered, the glow's source (enhance.mjs).
const finished = (what) => TRIANGLE + /* wgsl */ `
@group(0) @binding(0) var scene: texture_2d<u32>;
@group(0) @binding(1) var palette: texture_2d<f32>;
@group(0) @binding(2) var tint: texture_2d<f32>;
fn colour(at: vec2i) -> vec3f {
  let drawn = textureLoad(scene, at, 0);
  ${what}
  return textureLoad(palette, vec2i(i32(drawn.r), 0), 0).rgb;
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  return vec4f(colour(vec2i(p.xy)), 1.0);
}
@fragment fn lit(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let at = vec2i(p.xy);
  return vec4f(colour(at) * (1.0 - textureLoad(tint, at, 0).rgb), 1.0);
}`;
export const PALETTE_WGSL = finished('');
export const ADDED_WGSL = finished('if ((drawn.g & 15u) != 3u) { return vec3f(0.0); }');

// Full colour. The colour is written as what the draw adds and how much of what is there it covers,
// which one blend state does for all but the multiplying blend.
const STEEP = 'const STEEPEST = 0.7;  // the slope a tile\'s second channel can say at most\n';
export const COLOUR_WGSL = STEEP + DRAW + LIGHTS_WGSL + /* wgsl */ `
@group(0) @binding(5) var ground: texture_2d<f32>;
@group(0) @binding(6) var smooth_: sampler;
// The shadows' mask, for a wall's foot; nothing in it where there is none.
@group(0) @binding(8) var walled_: texture_2d<f32>;
struct Drawn { rgb: vec3f, cover: f32, adds: bool };

// The light's intensity at a place in the draw, 0 to 255.
fn brightness(v: Out, texel: vec2f) -> f32 {
  if ((v.b.y & 16384u) != 0u) { return v.uvl.z; }
  let steps = vec2f(pair(v.c.w));
  let top = vec2f(f32(bitcast<i32>(v.c.y)), f32(bitcast<i32>(v.c.z)));
  let sides = (top + texel.y * steps) / select(16.0, 32.0, (v.b.y & 1024u) != 0u);
  return mix(sides.x, sides.y, texel.x / 32.0);
}
// What the light's colour takes from each channel there.
fn taken(v: Out, texel: vec2f) -> vec3f {
  if ((v.b.y & 16384u) != 0u) { return v.tint; }
  let across = clamp(texel.x / 32.0, 0.0, 1.0);
  let down = clamp(texel.y / 16.0, 0.0, 1.0);
  return mix(mix(colour(v.d.x), colour(v.d.w), down), mix(colour(v.d.y), colour(v.d.z), down), across);
}

// The place in the picture, its texels whole numbers apart.
fn texel_at(v: Out) -> vec2f {
  let flags = v.b.y;
  if ((flags & 16384u) != 0u) { return v.uvl.xy; }
  let point = v.position.xy / view.detail - v.shift;
  let origin = vec2f(pair(v.a.z));
  var k = point.y - origin.y;
  if ((flags & 32u) != 0u) { k = origin.y + 1.0 - point.y; }
  var texel = vec2f(point.x - origin.x, f32(bitcast<i32>(v.b.z)) + k * select(1.0, 2.0, (flags & 16u) != 0u));
  if ((flags & 64u) != 0u) { texel.x += floor(k); }
  return texel;
}
fn inside(v: Out, texel: vec2f) -> bool {
  return all(texel >= vec2f(0.0)) && all(texel < vec2f(extent_of(v.b.x)));
}
// The picture's texel there, and whether there is one.
fn look(v: Out, texel: vec2f) -> vec2u {
  if (!inside(v, texel)) { return vec2u(0u); }
  return fetch(v.b.x, i32(v.b.y & 15u), lies(v.a.w, v.b.x) + vec2i(texel * f32(enlarged(v.b.x))));
}

// ---- water (wgStream.h, kWater; wgTable.cpp, DecodeWater)
//
// A floor tile with water is drawn from the image of the whole tile, so that a ripple can take its
// texels from across the blocks. The block that is drawn is cut out of it: a diamond of 32 x 15.

fn watery(v: Out) -> bool { return (v.b.x & 0x10000000u) != 0u && (v.b.y & 512u) != 0u; }
// Where the block lies in the tile's image; (0, 0) for every other draw.
fn block_of(v: Out) -> vec2f {
  if (!watery(v) || (v.b.y & 16384u) != 0u) { return vec2f(0.0); }
  let which = v.b.y >> 24u;
  return vec2f(f32(which % 9u) * 16.0, f32(which / 9u) * 8.0);
}
fn in_block(at: vec2f) -> bool {
  let row = floor(at.y);
  let half = 2.0 * min(row, 14.0 - row) + 2.0;
  let column = floor(at.x);
  return row >= 0.0 && row <= 14.0 && column >= 16.0 - half && column < 16.0 + half;
}
// How much water a texel of the tile's image has, 0 to 3.
fn wetness(v: Out, texel: vec2f) -> u32 { return look(v, texel).g >> 6u; }

// A wave with k crests across the tile's image, which moves at speed turns in 64 seconds. With k.x + k.y
// even it runs on from tile to tile, wherever they stand, so it needs no place in the world.
fn wave(at: vec2f, k: vec2f, speed: f32, time: f32) -> f32 {
  return sin(6.2831853 * (dot(at, k / vec2f(160.0, 80.0)) + speed * time / 64.0));
}
// The texel whose colour stands at a place this moment: one of the water's, or the place's own.
fn rippled(v: Out, texel: vec2f, level: u32) -> vec2f {
  let t = view.water - 1.0;
  let by = vec2f(wave(texel, vec2f(5.0, 3.0), 20.0, t) + 0.6 * wave(texel, vec2f(3.0, -7.0), 29.0, t),
                 0.6 * wave(texel, vec2f(-2.0, 8.0), 17.0, t)) * vec2f(1.3, 1.0) * (f32(level) / 3.0);
  if (wetness(v, texel + by) != 0u) { return texel + by; }
  if (wetness(v, texel - by) != 0u) { return texel - by; }
  return texel;
}
// The broken reflection: thin strokes that lie along the water, bend, and come and go.
fn glint(at: vec2f) -> f32 {
  let t = view.water - 1.0;
  let bend = 0.35 * wave(at, vec2f(3.0, 1.0), 13.0, t) + 0.25 * wave(at, vec2f(-5.0, 1.0), -19.0, t);
  let crest = sin(6.2831853 * (dot(at, vec2f(1.0, 9.0) / vec2f(160.0, 80.0)) + 26.0 * t / 64.0 + bend));
  let broken = wave(at, vec2f(6.0, 2.0), 17.0, t) + wave(at, vec2f(-4.0, 4.0), -23.0, t) + wave(at, vec2f(1.0, -3.0), 9.0, t);
  return pow(max(crest, 0.0), 6.0) * smoothstep(0.2, 1.8, broken);
}

// ---- two small pictures that are drawn before the scene, for what follows in it

// The light that falls on the ground: its floors and roofs alone, at an eighth of the game's size.
@vertex fn floors(@builtin(vertex_index) i: u32, @location(0) a: vec4u, @location(1) b: vec4u, @location(2) c: vec4u,
                  @location(3) d: vec4u, @location(4) e: vec4u) -> Out {
  var out = corner(i, a, b, c, d, e);
  let kind = (b.y >> 20u) & 15u;
  if ((kind != 3u && kind != 5u) || (b.y & 128u) == 0u) { out.position = vec4f(2.0, 2.0, 0.0, 1.0); }
  return out;
}
@fragment fn lit_ground(v: Out) -> @location(0) vec4f {
  let at = texel_at(v) - block_of(v);
  return vec4f(clamp((brightness(v, at) + 4.5) / 256.0, 0.0, 1.0) * (1.0 - taken(v, at)), 1.0);
}

// The shadows, at the game's size: how dark, and how soft its edge is there. What stands high throws
// the softer edge. Where two meet the darker one counts, not both. And where a thing touches the ground:
// of a unit's shadow, what the lowest rows of its picture throw (the light ramp's place has the row
// that stands on the ground, wgTable.cpp, SetFoot).
@fragment fn shadows(v: Out) -> @location(0) vec4f {
  let texel = texel_at(v);
  if (past_edge(v, v.position.xy / view.detail) || look(v, texel).g == 0u) { discard; }
  let blend = v.c.x & 0xffffu;
  let dark = select(1.0, f32(blend) * 0.25, blend <= 3u);
  let unit = ((v.b.y >> 20u) & 15u) == 11u;
  let high = texel.y - f32(bitcast<i32>(v.c.x) >> 16u);
  return vec4f(dark, select(0.45, clamp(texel.y / 110.0, 0.0, 1.0), unit), select(0.0, 1.0, unit && high < 14.0), 0.0);
}
// A wall touches it along its lower edge: the wall itself, a little further down. What of that is not
// the ground's the wall is drawn over afterwards.
const BELOW = 4.0;
@vertex fn walls(@builtin(vertex_index) i: u32, @location(0) a: vec4u, @location(1) b: vec4u, @location(2) c: vec4u,
                 @location(3) d: vec4u, @location(4) e: vec4u) -> Out {
  var out = corner(i, a, b, c, d, e);
  out.position.y -= BELOW * 2.0 / view.size.y;
  out.shift.y += BELOW;
  if (((b.y >> 20u) & 15u) != 4u || (c.x & 0xffffu) != 0xffffu) { out.position = vec4f(2.0, 2.0, 0.0, 1.0); }
  return out;
}
@fragment fn touching(v: Out) -> @location(0) vec4f {
  if (look(v, texel_at(v)).g == 0u) { discard; }
  return vec4f(0.0, 0.0, 0.33, 0.0);  // a foot is small, and counts for more
}
// And where the walls are themselves (alpha, which nothing else in the mask writes).
@vertex fn uprights(@builtin(vertex_index) i: u32, @location(0) a: vec4u, @location(1) b: vec4u, @location(2) c: vec4u,
                    @location(3) d: vec4u, @location(4) e: vec4u) -> Out {
  var out = corner(i, a, b, c, d, e);
  if (((b.y >> 20u) & 15u) != 4u || (c.x & 0xffffu) != 0xffffu) { out.position = vec4f(2.0, 2.0, 0.0, 1.0); }
  return out;
}
@fragment fn upright(v: Out) -> @location(0) vec4f {
  if (look(v, texel_at(v)).g == 0u) { discard; }
  return vec4f(0.0, 0.0, 0.0, 1.0);
}
fn walled(at: vec2i) -> bool { return textureLoad(walled_, at, 0).a > 0.5; }
// How light a wall's pixel is beside the ground that meets it. That ground is darkened before the wall
// is drawn (SHADE), so the wall's lowest rows, and its rim, would stand out from it as a bright line.
// Its foot is where no wall at all is below: a join of two walls, or of a wall's blocks, has one there.
fn foot(at: vec2i) -> f32 {
  if (!walled(at) && !walled(at - vec2i(0, 1))) { return 1.0; }
  // Not a rope or a pole, which is thin: it would be darkened all along.
  if (!walled(at - vec2i(0, 3)) || (!walled(at - vec2i(3, 2)) && !walled(at - vec2i(-3, 2)))) { return 1.0; }
  if (!walled(at + vec2i(0, 1))) { return 0.65; }
  if (!walled(at + vec2i(0, 2))) { return 0.85; }
  return 1.0;
}

// Light that has a direction: the side of a thing that faces where the ground is brighter gets more of
// it, the other side less. Where the light is even nothing changes. The shape is the picture's own:
// a figure's outline, and light and dark within it. right, down: a game pixel's step in the picture.
// known: whether the slope along the picture was worked out before, and that is it (an enlarged tile's).
fn facing(v: Out, texel: vec2f, right: vec2f, down: vec2f, known: bool, along: vec2f) -> vec3f {
  let kind = (v.b.y >> 20u) & 15u;
  let tile = kind >= 3u && kind <= 5u;
  var foot = v.position.xy / view.detail;
  if (!tile) {
    // A figure is lit by the ground it stands on.
    let quad = (v.b.y & 16384u) != 0u;
    foot.y = f32(pair(select(v.a.z, v.a.x, quad)).y) * select(1.0, 0.125, quad && (v.a.w & 16384u) != 0u);
  }
  // How the light there changes to the right, and in the lower half of the picture down (SLANT_WGSL).
  let half_ = 1.0 / f32(textureDimensions(ground).y);
  let at = vec2f(foot.x / view.size.x, clamp(foot.y / view.size.y * 0.5, half_ * 0.5, 0.5 - half_ * 0.5));
  let across = textureSampleLevel(ground, smooth_, at, 0.0).rgb;
  let below = textureSampleLevel(ground, smooth_, at + vec2f(0.0, 0.5), 0.0).rgb;
  var slope = vec2f(dot(along, right), dot(along, down));
  if (!known) {
    let wide = select(1.6, 1.0, tile);
    var height: array<f32, 4>;
    var steps = array<vec2f, 4>(-right, right, -down, down);
    let own = look(v, texel);
    for (var i = 0; i < 4; i++) {
      var raw = look(v, texel + steps[i] * wide);
      var h = 0.0;
      if (raw.g == 0u && tile) { raw = own; }
      if (raw.g != 0u) { h = select(0.35, 0.0, tile) + dot(ink(raw.r, v), vec3f(0.3, 0.59, 0.11)); }
      height[i] = h;
    }
    slope = vec2f(height[1] - height[0], height[3] - height[2]);
  }
  return clamp(1.0 - slope.x * across - slope.y * below, vec3f(0.55), vec3f(1.7));
}

// The slope that an enlarged tile's texel says (sloped, in the enlarging shader).
fn slope_of(g: u32, water: bool) -> vec2f {
  let steps = select(7.0, 3.0, water);
  let code = select(g, g & 63u, water) - 1u;
  let wide = u32(2.0 * steps + 1.0);
  let to = (vec2f(vec2u(code / wide, code % wide)) - steps) / steps;
  return to * abs(to) * STEEPEST;
}

// A texel's colour, through the draw's remaps.
fn ink(index: u32, v: Out) -> vec3f {
  var t = index;
  let palette = v.b.w & 0xffffu;
  if (palette != 0xffffu) { t = entry(palette, t); }
  let shade = v.b.w >> 16u;
  if (shade != 0xffffu && (v.a.w & 0x8000u) == 0u) { t = entry(shade, t); }
  return textureLoad(colours, vec2i(i32(t), 0), 0).rgb;
}

// How much of a drop of rain, or of a flake of snow, is at a pixel (wgStream.h, kStreak).
fn streak(v: Out) -> f32 {
  let from_ = vec2f(pair(v.c.y)) + 0.5;
  let way = vec2f(pair(v.c.z)) + 0.5 - from_;
  let at = v.position.xy / view.detail - v.shift - from_;
  let long = length(way);
  let along = clamp(dot(at, way) / max(long * long, 0.01), 0.0, 1.0);
  let far = length(at - way * along);
  // The 256 colours show every drop whole; by day the game asks for half of one.
  let shows = 0.6 + 0.4 * f32(v.c.w & 255u) / 255.0;
  // A flake is round and has no edge; a drop is thin, and fades towards where it came from.
  // The game makes one of two short lines across each other, the longer the nearer it is.
  if ((v.c.w >> 16u) != 0u) { return shows * (1.0 - smoothstep(0.1, min(0.9 + 0.15 * long, 1.5), length(at - way * 0.5))); }
  // Where it meets the ground: a small splash.
  if (long == 0.0) { return shows * 0.8 * (1.0 - smoothstep(0.2, 1.0, far)); }
  return shows * clamp((0.5 - far) * view.detail.x + 0.5, 0.0, 1.0) * mix(0.15, 1.0, along);
}

// Just outside the edge of a wall: the nearest texel of it within a scene pixel (wide: that in texels),
// and how much of the pixel it covers. The wall itself keeps its whole shape and has this beside it, so
// that walls that meet let nothing through between them.
fn rim(size: u32, layer: i32, corner: vec2i, last: vec2i, at: vec2f, wide: vec2f) -> vec3f {
  let here = floor(at);
  let part = at - here;
  // How far the four sides of the texel it is in are.
  var sides = array<f32, 4>(part.x, 1.0 - part.x, part.y, 1.0 - part.y);
  var ways = array<vec2f, 4>(vec2f(-1.0, 0.0), vec2f(1.0, 0.0), vec2f(0.0, -1.0), vec2f(0.0, 1.0));
  var best = vec3f(0.0);
  for (var i = 0; i < 8; i++) {
    let way = i & 3;
    let far = f32(i >> 2u);
    let share = 1.0 - (far + sides[way]) / select(wide.y, wide.x, way < 2);
    let there = vec2i(here + ways[way] * (far + 1.0));
    if (share <= best.z || any(there < vec2i(0)) || any(there > last)) { continue; }
    if (fetch(size, layer, corner + there).g != 0u) { best = vec3f(vec2f(there), share); }
  }
  return best;
}

// A figure's colour at a place, own being what its enlarged picture has there: run together with the
// game pixels round it as far as they are like it, so that a cheek or a cloak is one surface while the
// line where two of them meet stays as sharp as it is.
fn among(v: Out, layer: i32, corner: vec2i, texel: vec2f, texels: f32, extent: vec2f, own: vec3f) -> vec3f {
  let middle = texel - 0.5;
  let first = floor(middle);
  let part = middle - first;
  var sum = own * 0.15;
  var all_ = 0.15;
  for (var i = 0; i < 4; i++) {
    let step = vec2f(f32(i & 1), f32(i >> 1u));
    let at = clamp(first + step, vec2f(0.0), extent - 1.0);
    let found = fetch(v.b.x, layer, corner + vec2i((at + 0.5) * texels));
    if (found.g == 0u) { continue; }
    let there = ink(found.r, v);
    let far = there - own;
    let near = mix(1.0 - part, part, step);
    let share = near.x * near.y * exp(-dot(far, far) * LIKE);
    sum += there * share;
    all_ += share;
  }
  return sum / all_;
}
const LIKE = 32.0;
const LESSER = 0.3333;  // the second colour's share of a mixed texel (ENLARGE_WGSL)

fn draw(v: Out) -> Drawn {
  let flags = v.b.y;
  let kind = (flags >> 20u) & 15u;
  let quad = (flags & 16384u) != 0u;
  let texel = texel_at(v);
  let right = dpdx(texel) * view.detail.x;
  let down = dpdy(texel) * view.detail.y;
  if (past_edge(v, v.position.xy / view.detail)) { discard; }
  // The block of a water tile's image, for its own light; the texel the water shows there.
  let cut = block_of(v);
  var level = 0u;
  if (watery(v) && view.water > 0.0) { level = wetness(v, texel); }
  var seen = texel;

  var rgb = vec3f(0.0);
  var cover = 1.0;
  var along = vec2f(0.0);
  let known = enlarged(v.b.x) > 1 && kind >= 3u && kind <= 5u;
  let shadow = kind == 11u;  // a unit's: the cel's shape in black
  if ((flags & 512u) != 0u) {
    let extent = vec2f(extent_of(v.b.x));
    if (any(texel < vec2f(0.0)) || any(texel >= extent)) { discard; }
    if (watery(v) && !quad && !in_block(texel - cut)) { discard; }
    let corner = lies(v.a.w, v.b.x);
    let texels = f32(enlarged(v.b.x));
    let last = vec2i(extent * texels) - 1;
    let layer = i32(flags & 15u);
    // A tile meets its neighbours at its edge, where a mean with nothing would let through what is
    // behind them: its shape stays the texels'.
    let tile = kind >= 3u && kind <= 6u;
    var beside = vec3f(0.0);
    if (level > 0u) { seen = rippled(v, texel, level); }
    let at = seen * texels;
    // A texel's own colour over most of it, mixed over one scene pixel at its edge.
    let seam = floor(at + 0.5);
    let sharp = max(view.detail / texels, vec2f(1.0));
    let middle = seam + clamp((at - seam) * sharp, vec2f(-0.5), vec2f(0.5)) - 0.5;
    let first = floor(middle);
    let part = middle - first;
    cover = 0.0;
    // The texel the place is in, which is always one of the four; where water moves there is one.
    let nearest = clamp(vec2i(floor(at)) - vec2i(first), vec2i(0), vec2i(1));
    var filled = true;
    let mixed = texels > 1.0 && ((v.b.x >> 14u) & 3u) == 3u;
    for (var i = 0; i < 4; i++) {
      let step = vec2i(i & 1, i >> 1u);
      let share = select(1.0 - part.x, part.x, step.x == 1) * select(1.0 - part.y, part.y, step.y == 1);
      if (share < 0.004) { continue; }
      let here = corner + clamp(vec2i(first) + step, vec2i(0), last);
      if (mixed) {
        // Two colours, each through the draw's remaps; index 0 is nothing there.
        let two = in_page(layer, here);
        if (two.x != two.y) {
          let by = share * vec2f(1.0 - LESSER, LESSER) * vec2f(min(two, vec2u(1u)));
          cover += by.x + by.y;
          if (!shadow) { rgb += ink(two.x, v) * by.x + ink(two.y, v) * by.y; }
          continue;
        }
      }
      let found = fetch(v.b.x, layer, here);
      if (found.g == 0u) {
        if (all(step == nearest)) { filled = false; }
        continue;
      }
      cover += share;
      if (!shadow) { rgb += ink(found.r, v) * share; }
      if (shaped && known) { along += slope_of(found.g, watery(v)) * share; }
    }
    if (tile && !filled) {
      // A wall's edge is one against what is behind it, a floor's one to the next floor.
      if (kind != 4u || (flags & 8192u) != 0u) { discard; }
      beside = rim(v.b.x, layer, corner, last, at, max(vec2f(texels) / view.detail, vec2f(1.0)));
      if (beside.z < 0.02) { discard; }
      rgb = ink(fetch(v.b.x, layer, corner + vec2i(beside.xy)).r, v);
      along = vec2f(0.0);
      cover = 1.0;
    }
    if (cover < 0.02) { discard; }
    rgb /= cover;
    along /= cover;
    // Not text, which is there to be read (kWhole).
    if (figures && !tile && !shadow && texels > 1.0 && (v.a.w & 0x40000000u) == 0u) {
      rgb = among(v, layer, corner, texel, texels, extent, rgb);
    }
    cover = select(clamp((cover - 0.5) * 1.5 + 0.5, 0.0, 1.0), 1.0, tile);
    if (beside.z > 0.0) { cover = beside.z; }
  } else {
    rgb = ink(flags >> 24u, v);
    if ((flags & 64u) != 0u) {
      cover = streak(v);
      if (cover < 0.01) { discard; }
    }
  }

  let own = rgb;
  // The light, from an intensity of 0 to 255.
  var lamp = 1.0;
  if ((flags & 128u) != 0u) {
    lamp = clamp((brightness(v, texel - cut) + 4.5) / 256.0, 0.0, 1.0);
  } else if ((v.a.w & 0x8000u) != 0u) {
    lamp = clamp((f32(v.b.w >> 16u) + 4.5) / 256.0, 0.0, 1.0);
  }
  var hue = vec3f(1.0);
  if (tinted) { hue = 1.0 - taken(v, texel - cut); }
  if (fires) { rgb *= firelit(v, lamp * hue); }
  else { rgb *= lamp; rgb *= hue; }

  let blend = v.c.x & 0xffffu;
  if (shaped && !shadow && (flags & 512u) != 0u && (blend == 0xffffu || blend <= 3u)
    && ((flags & 128u) != 0u || (v.a.w & 0x8000u) != 0u)) {
    rgb *= facing(v, seen, right, down, known, along);
  }
  // The light that is there, caught on the crests: most near a fire, hardly any in the dark.
  if (level > 0u) {
    // Most where the water is painted bright already, and little at the shore.
    let deep = f32(level) / 3.0;
    let bright = min(0.35 + 5.0 * dot(own, vec3f(0.3, 0.5, 0.2)), 1.6);
    rgb += hue * vec3f(0.75, 0.88, 1.0) * (lamp * lamp * glint(texel) * 0.3 * deep * deep * bright);
  }
  if (kind == 4u && blend == 0xffffu) { rgb *= foot(vec2i(v.position.xy / view.detail)); }
  if (blend == 0xffffu || blend == 5u) { return Drawn(rgb * cover, cover, false); }
  if (blend <= 3u) {
    var share = f32(blend) * 0.25;
    if ((flags & 256u) != 0u) { share = 1.0 - share; }
    return Drawn(rgb * cover * share, cover * share, false);
  }
  if (blend == 4u) { return Drawn(rgb * cover, 0.0, true); }
  // As much as it is bright.
  let share = max(rgb.r, max(rgb.g, rgb.b)) * cover;
  return Drawn(rgb * share, share, true);
}
override tinted: bool = true;
override shaped: bool = false;
override figures: bool = false;

@fragment fn fs(v: Out) -> @location(0) vec4f {
  let d = draw(v);
  return vec4f(d.rgb, d.cover);
}
// Beside it, what was added as light and nothing has covered since: the glow's source.
struct Glowing { @location(0) colour: vec4f, @location(1) added: vec4f };
@fragment fn glowing(v: Out) -> Glowing {
  let d = draw(v);
  return Glowing(vec4f(d.rgb, d.cover), vec4f(select(vec3f(0.0), d.rgb, d.adds), d.cover));
}
// The pipeline multiplies what is there by it.
@fragment fn multiply(v: Out) -> @location(0) vec4f {
  let d = draw(v);
  return vec4f(d.rgb + 1.0 - d.cover, 1.0);
}`;

// From the light on the ground (lit_ground), how much of itself it gains across a place: to the right,
// and in a second picture below the first, down.
export const SLANT_WGSL = TRIANGLE + /* wgsl */ `
@group(0) @binding(0) var ground: texture_2d<f32>;
@group(0) @binding(1) var smooth_: sampler;
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let size = vec2f(textureDimensions(ground));
  let lower = p.y > size.y;
  let at = vec2f(p.x, select(p.y, p.y - size.y, lower)) / size;
  let reach = vec2f(22.0, 13.0) / 8.0 / size;  // game pixels, eight to one here
  let here = textureSampleLevel(ground, smooth_, at, 0.0);
  let l = textureSampleLevel(ground, smooth_, at - vec2f(reach.x, 0.0), 0.0);
  let r = textureSampleLevel(ground, smooth_, at + vec2f(reach.x, 0.0), 0.0);
  let u = textureSampleLevel(ground, smooth_, at - vec2f(0.0, reach.y), 0.0);
  let d = textureSampleLevel(ground, smooth_, at + vec2f(0.0, reach.y), 0.0);
  // There is ground on all sides, or the edge of it would pass for the edge of a light.
  let there = smoothstep(0.9, 1.0, min(here.a, min(min(l.a, r.a), min(u.a, d.a))));
  let by = select(r.rgb - l.rgb, d.rgb - u.rgb, lower);
  return vec4f(3.0 * there * by / max(here.rgb, vec3f(0.06)), 1.0);
}`;

// The mask of the shadows over the scene, which is multiplied by it: a mean of what is round about, as
// wide as the softness there. The ground lies flat, so half as far up and down as across.
export const SHADE_WGSL = TRIANGLE + /* wgsl */ `
@group(0) @binding(0) var mask: texture_2d<f32>;
@group(0) @binding(1) var pick: sampler;
@group(0) @binding(2) var<uniform> detail: vec4f;  // scene pixels a mask's across and down, how dark where things touch the ground
fn around(i: i32) -> vec2f {
  let turn = f32(i) * 2.39996;
  return vec2f(cos(turn), sin(turn)) * sqrt((f32(i) + 0.5) / 16.0);
}
// The ground close to what stands on it gets less of the light from all sides.
fn touched(at: vec2f, flat_: vec2f) -> f32 {
  var close = 0.0;
  for (var i = 0; i < 16; i++) { close += textureSampleLevel(mask, pick, at + around(i) * 8.0 * flat_, 0.0).b; }
  return detail.z * smoothstep(0.0, 1.0, close * 2.5 / 16.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let one = 1.0 / vec2f(textureDimensions(mask));
  let at = p.xy / detail.xy * one;
  let flat_ = one * vec2f(1.0, 0.6);
  var soft = textureSampleLevel(mask, pick, at, 0.0).g;
  for (var i = 0; i < 6; i++) {
    let turn = f32(i) * 1.0472;
    soft = max(soft, textureSampleLevel(mask, pick, at + vec2f(cos(turn), sin(turn)) * 3.0 * flat_, 0.0).g);
  }
  var less = 0.0;
  if (detail.z > 0.0) { less = touched(at, flat_); }
  if (soft == 0.0 && less == 0.0) { discard; }
  let reach = mix(0.8, 4.5, soft);
  var dark = 0.0;
  for (var i = 0; i < 16; i++) { dark += textureSampleLevel(mask, pick, at + around(i) * reach * flat_, 0.0).r; }
  return vec4f(vec3f((1.0 - dark / 16.0) * (1.0 - less)), 1.0);
}`;

// A picture of the atlas at twice or four times its size, into its place in a page (enlarge.mjs).
// Each texel becomes a block, and where an edge cuts a corner of it the block takes the neighbour
// across the edge there: at twice by the edge test of Hyllian's xBR, at four by xBRZ's rules, which
// also find the slopes of one in two. Nothing is blended: it chooses among the texels that are there,
// so the result is indices still, and the game's remaps of colour go on working. It never looks
// outside its own picture. A tile keeps the texels' shape, so that tiles meet as they always have.
export const ENLARGE_WGSL = STEEP + /* wgsl */ `
@group(0) @binding(0) var atlas: texture_2d_array<u32>;
@group(0) @binding(1) var colours: texture_2d<f32>;
override times: u32 = 2u;
// For one channel of a page (enlarge.mjs): the index where covered and 0 where not, in both, of which
// the pipeline writes one.
override single: bool = false;
// A sprite whose edges are mixed, as xBRZ does: both channels are indices, 0 for nothing, the first
// for two thirds of the texel and the second for one. They are mixed when drawn, after the remaps of
// colour. Two that are the same are a texel as any other.
override mixed: bool = false;
fn index_of(raw: vec2u) -> u32 { return select(0u, raw.r, raw.g != 0u); }
fn solid(raw: vec2u) -> vec2u { if (mixed) { return vec2u(index_of(raw)); } return raw; }
fn packed(t: vec2u) -> vec2u { return select(t, vec2u(select(0u, t.r, t.g != 0u)), single); }
// Where it is in the atlas and how large (x | y << 16), and where in the page; the layer and, above
// it, whether it is a tile's (0x100), one with slopes (0x200), one with water (0x400).
struct Out { @builtin(position) position: vec4f, @location(0) @interpolate(flat) rect: vec4u };
fn pair(v: u32) -> vec2i { return vec2i(i32(v & 0xffffu), i32(v >> 16u)); }
@vertex fn vs(@builtin(vertex_index) i: u32, @location(0) rect: vec4u) -> Out {
  let size = pair(rect.y) * i32(times);
  let at = vec2f(pair(rect.z) + vec2i(select(0, size.x, (i & 1u) != 0u), select(0, size.y, (i & 2u) != 0u)));
  return Out(vec4f(at.x / 2048.0 - 1.0, 1.0 - at.y / 2048.0, 0.0, 1.0), rect);
}
struct Texel { raw: vec2u, colour: vec3f };
fn load(v: Out, at: vec2i) -> Texel {
  let origin = pair(v.rect.x);
  let raw = textureLoad(atlas, origin + clamp(at, vec2i(0), pair(v.rect.y) - 1), i32(v.rect.w & 255u), 0).rg;
  return Texel(raw, textureLoad(colours, vec2i(i32(raw.r), 0), 0).rgb);
}
// A tile's block keeps its own transparency, and its run (the green channel).
fn keep(v: Out, middle: Texel, chosen: Texel) -> vec2u {
  if ((v.rect.w & 0x100u) == 0u) { return chosen.raw; }
  if (middle.raw.g == 0u || chosen.raw.g == 0u) { return middle.raw; }
  return vec2u(chosen.raw.r, middle.raw.g);
}
fn apart(a: Texel, b: Texel) -> f32 {
  if (a.raw.g == 0u || b.raw.g == 0u) { return select(1.0, 0.0, a.raw.g == b.raw.g); }
  let d = a.colour - b.colour;
  return abs(dot(d, vec3f(0.3, 0.59, 0.11))) + 0.25 * (abs(d.r - d.g) + abs(d.b - d.g));
}
fn light_at(v: Out, at: vec2f, own: f32) -> f32 {
  let first = floor(at - 0.5);
  let part = at - 0.5 - first;
  var sum = 0.0;
  for (var i = 0; i < 4; i++) {
    let step = vec2f(f32(i & 1), f32(i >> 1u));
    let near = mix(1.0 - part, part, step);
    let t = load(v, vec2i(first + step));
    // Past the tile's edge the surface goes on as it is.
    sum += near.x * near.y * select(own, dot(t.colour, vec3f(0.3, 0.59, 0.11)), t.raw.g != 0u);
  }
  return sum;
}
// A tile's texel for full colour: in place of its run how much lighter it gets across it, to the right
// and down (slope_of, in the scene's shader, reads it): its shape, as far as light and dark tell it. A
// water tile keeps the two bits that say how much water there is, and has fewer steps.
fn sloped(v: Out, t: vec2u) -> vec2u {
  if ((v.rect.w & 0x200u) == 0u || t.g == 0u) { return t; }
  let at = (vec2f(vec2i(v.position.xy) - pair(v.rect.z)) + 0.5) / f32(times);
  let own = dot(load(v, vec2i(at)).colour, vec3f(0.3, 0.59, 0.11));
  let by = vec2f(light_at(v, at + vec2f(1.0, 0.0), own) - light_at(v, at - vec2f(1.0, 0.0), own),
                 light_at(v, at + vec2f(0.0, 1.0), own) - light_at(v, at - vec2f(0.0, 1.0), own));
  let water = (v.rect.w & 0x400u) != 0u;
  let steps = select(7.0, 3.0, water);
  let to = vec2u(round(sign(by) * sqrt(min(abs(by) / STEEPEST, vec2f(1.0))) * steps) + steps);
  let code = 1u + to.x * u32(2.0 * steps + 1.0) + to.y;
  return vec2u(t.r, select(code, (t.g & 0xc0u) | code, water));
}
@fragment fn twice(v: Out) -> @location(0) vec2u { return packed(sloped(v, twice_of(v))); }
fn twice_of(v: Out) -> vec2u {
  let fine = vec2i(v.position.xy) - pair(v.rect.z);
  let at = fine / 2;
  let s = (fine & vec2i(1)) * 2 - 1;  // the quarter: which way its corner points
  // The middle, the twelve round that corner.
  var steps = array<vec2i, 13>(vec2i(0, 0), vec2i(1, 0), vec2i(0, 1), vec2i(1, 1), vec2i(1, -1), vec2i(-1, 1), vec2i(0, -1),
    vec2i(-1, 0), vec2i(2, 0), vec2i(2, 1), vec2i(0, 2), vec2i(1, 2), vec2i(0, 0));
  var t: array<Texel, 13>;
  for (var k = 0; k < 12; k++) {
    t[k] = load(v, at + steps[k] * s);
  }
  let along = apart(t[0], t[4]) + apart(t[0], t[5]) + apart(t[3], t[10]) + apart(t[3], t[8]) + 4.0 * apart(t[2], t[1]);
  let over = apart(t[2], t[7]) + apart(t[2], t[11]) + apart(t[1], t[9]) + apart(t[1], t[6]) + 4.0 * apart(t[0], t[3]);
  if (along + 0.12 < over) {
    let right = apart(t[0], t[1]);
    let below = apart(t[0], t[2]);
    if (min(right, below) > 0.03) {
      var other = t[2];
      if (right <= below) { other = t[1]; }
      if (mixed) { return vec2u(index_of(other.raw), index_of(t[0].raw)); }
      return keep(v, t[0], other);
    }
  }
  return solid(t[0].raw);
}

// ---- four times: xBRZ (Zenju), choosing where it would blend

// The corner of a block that points to (+1, +1); "turn" quarter turns of the neighbourhood.
fn turned(d: vec2i, turn: i32) -> vec2i {
  switch turn & 3 {
    case 0: { return d; }
    case 1: { return vec2i(-d.y, d.x); }
    case 2: { return -d; }
    default: { return vec2i(d.y, -d.x); }
  }
}
var<private> around: array<Texel, 25>;
fn n(turn: i32, x: i32, y: i32) -> Texel {
  let at = turned(vec2i(x, y), turn);
  return around[(at.y + 2) * 5 + at.x + 2];
}
fn same(a: Texel, b: Texel) -> bool { return apart(a, b) < 0.001; }
fn alike(a: Texel, b: Texel) -> bool { return apart(a, b) < 0.1; }

// Whether an edge runs across the middle's corner that turn points to: 0 not, 1 it does, 2 clearly.
fn edge(turn: i32) -> i32 {
  let f = n(turn, 0, 0);
  let g = n(turn, 1, 0);
  let j = n(turn, 0, 1);
  let k = n(turn, 1, 1);
  if ((same(f, g) && same(j, k)) || (same(f, j) && same(g, k))) { return 0; }
  let rising = apart(n(turn, -1, 1), f) + apart(f, n(turn, 1, -1)) + apart(n(turn, 0, 2), k) + apart(k, n(turn, 2, 0)) + 4.0 * apart(j, g);
  let falling = apart(n(turn, -1, 0), j) + apart(j, n(turn, 1, 2)) + apart(n(turn, 0, -1), g) + apart(g, n(turn, 2, 1)) + 4.0 * apart(f, k);
  if (rising + 0.05 >= falling || same(f, g) || same(f, j)) { return 0; }
  return select(1, 2, 3.6 * rising < falling);
}

// Of a block's sixteen places, those a corner can take: the line's, by its slope, or the point's.
const FLAT = 0xe800u;   // one up in two along
const UPRIGHT = 0xc880u;
const BOTH = 0xe880u;
const DIAGONAL = 0xc800u;
const POINT = 0x8000u;
// Mixed, a shape (point, diagonal, flat, upright, both) has places that the other colour has whole,
// mostly, or in part: xBRZ's shares, to the nearest of 1, two thirds and one third.
const WHOLE = array<u32, 5>(0u, 0x8000u, 0xc000u, 0x8800u, 0xc800u);
const MOSTLY = array<u32, 5>(0x8000u, 0x0800u, 0x2800u, 0x4080u, 0x2080u);
const PARTLY = array<u32, 5>(0u, 0x4000u, 0x1400u, 0x0408u, 0x1408u);

@fragment fn four(v: Out) -> @location(0) vec2u { return packed(sloped(v, four_of(v))); }
fn four_of(v: Out) -> vec2u {
  let fine = vec2i(v.position.xy) - pair(v.rect.z);
  let at = fine / 4;
  let q = (fine & vec2i(3)) * 2 - 3;
  // The places of the block in each turn's frame; none of the four in the middle is ever taken.
  var bits = vec4u();
  var touched = false;
  for (var turn = 0; turn < 4; turn++) {
    let back = turned(q, 4 - turn);
    let place = (back + 3) / 2;
    bits[turn] = 1u << u32(place.y * 4 + place.x);
    touched = touched || (bits[turn] & select(BOTH, 0xfc88u, mixed)) != 0u;
  }
  let reach = select(BOTH, 0xfc88u, mixed);
  // Most texels have no edge there: a corner has one only where the middle differs from both the
  // neighbours beside it. Three reads say so, before the twenty five.
  let middle = load(v, at);
  if (!touched) { return solid(middle.raw); }
  touched = false;
  for (var turn = 0; turn < 4; turn++) {
    if ((bits[turn] & reach) == 0u) { continue; }
    if (all(load(v, at + turned(vec2i(1, 0), turn)).raw == middle.raw) ||
        all(load(v, at + turned(vec2i(0, 1), turn)).raw == middle.raw)) { bits[turn] = 0u; }
    else { touched = true; }
  }
  if (!touched) { return solid(middle.raw); }
  for (var y = -2; y <= 2; y++) {
    for (var x = -2; x <= 2; x++) {
      around[(y + 2) * 5 + x + 2] = load(v, at + vec2i(x, y));
    }
  }
  let e = around[12];
  var part = solid(e.raw);  // a corner's whole or mostly goes before another's in part
  var whole_ = WHOLE; var mostly = MOSTLY; var partly = PARTLY;
  for (var turn = 0; turn < 4; turn++) {
    let bit = bits[turn];
    if ((bit & reach) == 0u) { continue; }
    let blend = edge(turn);
    if (blend == 0) { continue; }
    let b = n(turn, 0, -1);
    let c = n(turn, 1, -1);
    let d = n(turn, -1, 0);
    let f = n(turn, 1, 0);
    let g = n(turn, -1, 1);
    let h = n(turn, 0, 1);
    let i = n(turn, 1, 1);
    var line = true;
    if (blend < 2) {
      // Not where another corner of the block has an edge of its own, nor round a single texel.
      if (edge(turn + 3) != 0 && !alike(e, g)) { line = false; }
      else if (edge(turn + 1) != 0 && !alike(e, c)) { line = false; }
      else if (alike(g, h) && alike(h, i) && alike(i, f) && alike(f, c) && !alike(e, i)) { line = false; }
    }
    var mask = POINT;
    var shape = 0;
    if (line) {
      let fg = apart(f, g);
      let hc = apart(h, c);
      let flat_ = 2.2 * fg <= hc && !same(e, g) && !same(d, g);
      let upright = 2.2 * hc <= fg && !same(e, c) && !same(b, c);
      mask = DIAGONAL;
      shape = 1;
      if (flat_) { mask = select(FLAT, BOTH, upright); shape = select(2, 4, upright); }
      else if (upright) { mask = UPRIGHT; shape = 3; }
    }
    var other = h;
    if (apart(e, f) <= apart(e, h)) { other = f; }
    if (mixed) {
      let there = index_of(other.raw);
      let own = index_of(e.raw);
      if ((bit & whole_[shape]) != 0u) { return vec2u(there); }
      if ((bit & mostly[shape]) != 0u) { return vec2u(there, own); }
      if ((bit & partly[shape]) != 0u) { part = vec2u(own, there); }
      continue;
    }
    if ((bit & mask) == 0u) { continue; }
    return keep(v, e, other);
  }
  return part;
}`;
