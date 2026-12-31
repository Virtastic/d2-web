// Light that falls from each fire and spell by itself (the "fires" enhancement), in the full-colour
// scene. The game sends the lights on each picture (Source/D2WebGpu, D2WebGpu.h, 17). A small picture
// of where they fall and from which side is drawn first (LAMPS_WGSL), and the scene's shader reads it
// for every pixel (LIGHTS_WGSL, called from scene-wgsl.mjs).
//
// It only raises the light the game has: what that leaves dark stays as it is. Near a light it goes
// over full. By day, and wherever the room is bright of itself, the lights fade out.

export const LIGHT_WORDS = 7;
export const MOST_LIGHTS = 32;  // the strongest of them
const SLOTS = 40;               // and those on their way out
export const LAMPS_BYTES = 16 + SLOTS * 32;
export const LAMP_SCALE = 4;    // game pixels to one of the small picture, each way
const FADE_MS = 200;
const JUMP = 64;                // game pixels: further in a tick is another light, or another place
const KEPT_BY = 1.15;           // one that has a place keeps it until another is this much stronger
const MONSTER = 1;              // eD2UnitType
const GREY = 24;                // a monster's light of no colour is for seeing it by, not a fire

// How much the lights show in a room of this light of its own (0 to 255). Outdoors the game has 128
// at dawn and dusk, 255 at noon and down to 64 at night.
export function showing(ambient) {
  const t = Math.min(1, Math.max(0, (ambient - 150) / 80));
  return 1 - t * t * (3 - 2 * t);
}

// The lights of a record (from word w): x, y, rx, ry in game pixels.
export function readLights(words, w) {
  const lights = [];
  const night = showing(words[w + 1]);
  for (let i = 0, at = w + 2; night > 0 && i < words[w]; i++, at += LIGHT_WORDS) {
    const colour = words[at + 4];
    const [r, g, b, type] = [colour & 255, (colour >> 8) & 255, (colour >> 16) & 255, colour >>> 24];
    const [most, least] = [Math.max(r, g, b), Math.min(r, g, b)];
    if (!most || (type === MONSTER && most - least < GREY)) continue;
    lights.push({ key: `${type}:${words[at + 5]}`, x: (words[at] | 0) / 8, y: (words[at + 1] | 0) / 8,
      rx: words[at + 2] / 8, ry: words[at + 3] / 8, r: r / most, g: g / most, b: b / most,
      strength: (words[at + 6] / 255) * (most / 255) * night });
  }
  return lights;
}

// The lights from picture to picture: where each was a tick before, and which of them are drawn.
export function createLightList() {
  let before = new Map();    // of the picture before: key -> place
  const weights = new Map(); // key -> how much of it shows, 0 to 1
  let at = null;
  return {
    // lights: a new picture's. moved: from the floor's place there to its place a tick before, for
    // a light that was not in that picture.
    next(lights, moved = null) {
      for (const l of lights) {
        const was = before.get(l.key);
        const near = was && Math.abs(was.x - l.x) < JUMP && Math.abs(was.y - l.y) < JUMP;
        l.wasX = near ? was.x : l.x + (moved?.[0] ?? 0);
        l.wasY = near ? was.y : l.y + (moved?.[1] ?? 0);
      }
      before = new Map(lights.map((l) => [l.key, { x: l.x, y: l.y }]));
      return lights;
    },
    // Writes the shader's uniform (LAMPS_WGSL): the strongest lights, each as far in as it has come,
    // still of its way from where it was still to go. Gives how many there are.
    fill(into, lights, still, width, height, now) {
      const step = at === null ? 1 : Math.min(1, Math.max(0, now - at) / FADE_MS);
      const fresh = at === null || now - at > 4 * FADE_MS;
      at = now;
      const score = (l) => l.strength * l.rx * (weights.get(l.key) > 0.5 ? KEPT_BY : 1);
      const ranked = lights.map((l) => [score(l), l]).sort((a, b) => b[0] - a[0] || (a[1].key < b[1].key ? -1 : 1));
      const live = new Set();
      let n = 0;
      const put = (l, weight) => {
        const o = 4 + n * 8;
        into[o] = l.x + (l.wasX - l.x) * still;
        into[o + 1] = l.y + (l.wasY - l.y) * still;
        into[o + 2] = 1 / l.rx;
        into[o + 3] = 1 / l.ry;
        into[o + 4] = l.r;
        into[o + 5] = l.g;
        into[o + 6] = l.b;
        into[o + 7] = l.strength * weight;
        n++;
      };
      ranked.forEach(([, l], rank) => {
        live.add(l.key);
        const had = weights.get(l.key) ?? (fresh ? 1 : 0);
        const weight = rank < MOST_LIGHTS ? Math.min(1, had + step) : Math.max(0, had - step);
        weights.set(l.key, weight);
        if (weight > 0 && n < SLOTS) put(l, weight);
      });
      for (const key of weights.keys()) if (!live.has(key)) weights.delete(key);
      into[0] = width;
      into[1] = height;
      into[2] = n;
      into[3] = LAMP_SCALE;
      return n;
    },
  };
}

// The small picture: the upper half has the light that falls at each place on the ground, its colour
// times how much (rgb) and how much (a); the lower half has from which side it comes.
export const LAMPS_WGSL = /* wgsl */ `
struct Lamp { at: vec4f, colour: vec4f };
struct Lamps { size: vec2f, count: f32, scale: f32, lamp: array<Lamp, ${SLOTS}> };
@group(0) @binding(0) var<uniform> all: Lamps;
@vertex fn vs(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32((i << 1u) & 2u) * 2.0 - 1.0, 1.0 - f32(i & 2u) * 2.0, 0.0, 1.0);
}
@fragment fn fs(@builtin(position) p: vec4f) -> @location(0) vec4f {
  let half_ = ceil(all.size.y / all.scale);
  let lower = p.y > half_;
  let at = vec2f(p.x, select(p.y, p.y - half_, lower)) * all.scale;
  var sum = vec4f(0.0);
  var from_ = vec2f(0.0);
  for (var i = 0; i < i32(all.count); i++) {
    let l = all.lamp[i];
    let d = (at - l.at.xy) * l.at.zw;
    let far = dot(d, d);
    if (far >= 1.0) { continue; }
    let much = (1.0 - far) * (1.0 - far) * l.colour.a;
    sum += vec4f(l.colour.rgb, 1.0) * much;
    // On the ground, which is twice as deep as it looks. Right under it there is no side.
    let way = (l.at.xy - at) * vec2f(1.0, 2.0);
    from_ += way / max(length(way), 24.0) * much;
  }
  return select(sum, vec4f(from_, 0.0, 0.0), lower);
}`;

// The light on a pixel of the draw v: "game" is what the game's own says, colour and all.
export const LIGHTS_WGSL = /* wgsl */ `
override fires: bool = false;
@group(0) @binding(7) var lamps: texture_2d<f32>;
const DARK = 0.12;       // the game's light below this is dark: nothing is changed there
const BOOST = 0.6;       // how much a light's middle raises the light there
const TOP = 1.35;        // and no further than this
const SIDE = 0.9;        // more on the side of a figure that faces it, less on the other
const AWAY = 0.22;       // and how much darker that other side
const WARM = 0.25;       // how much of the light's colour the lit place takes on
const WALL_DOWN = 32.0;  // game pixels from a wall's pixel down to about the ground under it

fn firelit(v: Out, game: vec3f) -> vec3f {
  let texel = texel_at(v);
  // A game pixel's step in the picture.
  let right = dpdx(texel) * view.detail.x;
  let down = dpdy(texel) * view.detail.y;
  let flags = v.b.y;
  let kind = (flags >> 20u) & 15u;
  // What the game does not light (text, spells themselves, panels), roofs, and shadows.
  if (((flags & 128u) == 0u && (v.a.w & 0x8000u) == 0u) || kind == 5u || kind == 6u || kind == 11u) { return game; }
  // Nothing where the game has it dark.
  let strongest = max(game.r, max(game.g, game.b));
  let gate = smoothstep(DARK, 2.0 * DARK, strongest);
  if (gate <= 0.0) { return game; }
  var at = v.position.xy / view.detail;
  let figure = kind >= 7u;
  if (figure) {
    let quad = (flags & 16384u) != 0u;
    at.y = f32(pair(select(v.a.z, v.a.x, quad)).y) * select(1.0, 0.125, quad && (v.a.w & 16384u) != 0u);
  } else if (kind == 4u) {
    at.y += WALL_DOWN;
  }
  let half_ = 0.5 / f32(textureDimensions(lamps).y / 2u);
  let uv = vec2f(at.x / view.size.x, clamp(at.y / view.size.y, half_, 1.0 - half_) * 0.5);
  let fall = textureSampleLevel(lamps, smooth_, uv, 0.0);
  if (fall.a < 0.004) { return game; }
  let colour = fall.rgb / fall.a;
  // Lights that overlap add up without ever making a flat disc. Behind a wall the game's own light is
  // lower, its torches' not reaching there, and so is what is added.
  let much = (1.0 - exp(-1.6 * fall.a)) * gate * mix(0.25, 1.0, smoothstep(0.45, 0.9, strongest));
  var side = 0.0;
  if (figure && (flags & 512u) != 0u) {
    let from_ = textureSampleLevel(lamps, smooth_, uv + vec2f(0.0, 0.5), 0.0).xy / fall.a;
    // Which way the figure's surface turns, from where its outline is near and further off.
    var out_ = vec2f(0.0);
    for (var i = 0; i < 2; i++) {
      let reach = select(8.0, 3.0, i == 0);
      out_ += vec2f(covers(v, texel - right * reach) - covers(v, texel + right * reach),
                    covers(v, texel - down * reach) - covers(v, texel + down * reach)) * 0.5;
    }
    side = clamp(dot(out_, from_ * vec2f(1.0, 0.5)), -1.0, 1.0);
  }
  var lit = game * mix(vec3f(1.0), colour, WARM * much) * (1.0 - AWAY * much * max(-side, 0.0));
  lit *= vec3f(1.0) + colour * (BOOST * much * max(1.0 + SIDE * side, 0.0));
  return min(lit, max(game, vec3f(TOP)));
}
fn covers(v: Out, texel: vec2f) -> f32 { return select(0.0, 1.0, look(v, texel).g != 0u); }
`;
