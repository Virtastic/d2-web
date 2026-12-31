// The "Finer sprites" choice: the atlas's pictures at two or four times their size, each enlarged once,
// when it is first drawn, and kept in pages that are made as they are needed. A draw of a picture that
// is enlarged is pointed at its place in a page; one that is not (yet) keeps the plain atlas, so that
// nothing is ever missing. A page nothing has been drawn from for a while is emptied, and the last
// pages' memory given back when they are.
//
// A page's texels have two channels, as the atlas's: the colour's index, and whether it is covered (for
// a tile's, the column within its run). For most pictures the second says no more than an index of 0
// could, so two of those share a place, one in each channel. For the scene in full colour a tile's says
// instead which way its surface slopes there (scene-wgsl.mjs, sloped), worked out once with the rest.
import { createPipeCache } from './pipes.mjs';
import { ENLARGE_WGSL } from './scene-wgsl.mjs';

export const PAGE = 4096;  // texels a side: 32 MB
// The pages come in texture arrays of these many layers (scene-wgsl.mjs, fetch), 512 MB in all.
export const CHUNKS = [1, 1, 1, 1, 2, 2, 4, 4];
// The pages' first binding among what the scene's draws read (scene-wgsl.mjs).
export const PAGE_BINDING = 10;
const PAGES = CHUNKS.reduce((a, b) => a + b);
// Pages at four times; the others are left for what falls back to twice.
const PAGES_OF_FOUR = PAGES - 2;
// Enlarged texels made for one frame, after which the rest of the frame's new pictures stay plain.
export const BUDGET = 2 << 20;
const STALE = 600;  // frames without a draw after which a page is given up first
const SWEEP = 120;
const LIVE = 300;  // frames without a draw after which a picture is not moved when its page is emptied

const KIND_PICTURE = 512;  // wgStream.h, kPicture
const WATERY = 0x10000000;  // in the size's word: wgStream.h, kWater
const TILE = 1; const SLOPED = 2; const WATER = 4;  // what the enlarging pass is told (scene-wgsl.mjs, keep and sloped)
const WHOLE = 0x40000000;  // in the place's word: wgStream.h, kWhole (text)

// How full one channel of a page is: the height used across it, in stretches from left to right.
export const skyline = (width = PAGE) => [{ x: 0, y: 0, w: width }];

// The stretch that x lies in.
function first(line, x) {
  let lo = 0; let hi = line.length - 1;
  while (lo < hi) {
    const mid = (lo + hi + 1) >> 1;
    if (line[mid].x <= x) lo = mid;
    else hi = mid - 1;
  }
  return lo;
}

// The lowest place for a picture that is free in every one of these channels, the one with the least
// left empty under it among equals; or null.
export function findRoom(lines, width, height, size = PAGE) {
  let best = null;
  let limit = size - height;  // the highest a place may start
  for (const line of lines) {
    // No place starts before this: a stretch before it stands above the limit.
    let past = 0;
    for (let i = 0; i < line.length; i++) {
      const { x } = line[i];
      if (x + width > size) break;
      if (x < past) continue;
      let y = 0;
      for (const other of lines) {
        for (let j = other === line ? i : first(other, x); j < other.length && other[j].x < x + width; j++) {
          const s = other[j];
          if (s.y > y) y = s.y;
          if (y > limit) { past = s.x + s.w; break; }
        }
        if (y > limit) break;
      }
      if (y > limit) continue;
      let waste = 0;
      for (const other of lines) {
        for (let j = other === line ? i : first(other, x); j < other.length && other[j].x < x + width; j++) {
          const s = other[j];
          waste += (y - s.y) * (Math.min(s.x + s.w, x + width) - Math.max(s.x, x));
        }
      }
      if (!best || y < best.y || waste < best.waste) best = { x, y, waste };
      limit = best.y;
    }
  }
  return best;
}

// The picture's place in a channel is taken.
export function takeRoom(line, x, y, width, height) {
  const end = x + width;
  const out = [];
  const put = (from, top, w) => {
    const last = out[out.length - 1];
    if (last?.y === top) last.w += w;
    else out.push({ x: from, y: top, w });
  };
  for (const s of line) {
    const right = s.x + s.w;
    if (right <= x || s.x >= end) { put(s.x, s.y, s.w); continue; }
    if (s.x < x) put(s.x, s.y, x - s.x);
    if (s.x <= x) put(x, y + height, width);
    if (right > end) put(end, s.y, right - end);
  }
  line.length = 0;
  line.push(...out);
}

// Whether a picture's second byte says no more than the first can: covered or not, and no covered
// texel has index 0.
export function oneByte(data, from, texels) {
  for (let i = from, end = from + texels * 2; i < end; i += 2) {
    const g = data[i + 1];
    if (g > 1 || (g === 1 && data[i] === 0)) return false;
  }
  return true;
}

// words: how many a draw has (wgStream.h, Instance).
export function createEnlarger(device, atlas, layers, words, cache = createPipeCache(device)) {
  const records = new Map();  // by the picture's place in the plain atlas
  const inLayer = Array.from({ length: layers }, () => []);
  const pages = [];
  const chunks = [];
  let factor = 0;  // 0, 2 or 4
  let slopes = false;  // tiles have their slopes in the second channel
  let crisp = false;  // text and what follows the world keep the game's own pixels
  let past = false;  // the frame's world is drawn: what follows is panels and text
  let edges = false;  // sprites of the world have mixed edges
  let had = false;  // the last frame had a world: a menu has none, and its text stays sharp
  let tick = 1; let budget = BUDGET; let version = 0;
  let thinning = false;
  let queue = [];  // enlargements asked for and not yet encoded
  let tools = null;  // the pipelines
  let patched = new Uint32Array(0);
  // The palette edges are found with: the brightest of late, since a picture that arrives while the
  // screen is faded to black has no edges in the palette of that moment.
  const ink = device.createTexture({ size: [256, 1], format: 'bgra8unorm', usage: GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.COPY_DST });
  let bright = 0; let used = 0;
  const none = device.createTexture({ size: [1, 1, 1], format: 'rg8uint', usage: GPUTextureUsage.TEXTURE_BINDING })
    .createView({ dimension: '2d-array' });
  const stats = { factor: 0, pages: 0, MB: 0, mostMB: 0, pictures: 0, fours: 0, ones: 0, fellBack: 0, plain: 0, worstTexels: 0, worstMs: 0 };
  let made = 0; let spentMs = 0;

  const key = (layer, x, y) => layer * 4194304 + y * 2048 + x;

  // What the pipelines are made from: of each its name and how it is described.
  function pipelines() {
    if (tools) return tools;
    const module = device.createShaderModule({ code: ENLARGE_WGSL });
    const layout = device.createBindGroupLayout({ entries: [
      { binding: 0, visibility: GPUShaderStage.FRAGMENT, texture: { sampleType: 'uint', viewDimension: '2d-array' } },
      { binding: 1, visibility: GPUShaderStage.FRAGMENT, texture: {} }] });
    const pipelineLayout = device.createPipelineLayout({ bindGroupLayouts: [layout] });
    // plane: 0 both channels, 1 the first alone, 2 the second, 3 both with mixed edges.
    const pipeline = (times, plane) => [`enlarge ${times} ${plane}`, () => ({
      layout: pipelineLayout, primitive: { topology: 'triangle-strip' },
      vertex: { module, entryPoint: 'vs', constants: { times }, buffers: [{ arrayStride: 16, stepMode: 'instance',
        attributes: [{ shaderLocation: 0, offset: 0, format: 'uint32x4' }] }] },
      fragment: { module, entryPoint: times === 4 ? 'four' : 'twice',
        constants: { single: plane === 1 || plane === 2 ? 1 : 0, mixed: plane === 3 ? 1 : 0 },
        targets: [{ format: 'rg8uint', writeMask: [3, 1, 2, 3][plane] }] } })];
    tools = { pipeline, group: device.createBindGroup({ layout, entries: [
      { binding: 0, resource: atlas.createView({ dimension: '2d-array' }) }, { binding: 1, resource: ink.createView() }] }) };
    return tools;
  }

  function measure() {
    stats.factor = factor;
    stats.pages = pages.length;
    stats.MB = chunks.reduce((sum, c) => sum + c.layers, 0) * PAGE * PAGE * 2 / 2 ** 20;
    stats.mostMB = Math.max(stats.mostMB, stats.MB);
    stats.pictures = 0; stats.fours = 0; stats.ones = 0;
    for (const page of pages) {
      stats.pictures += page.held.length;
      if (page.factor === 4) stats.fours += page.held.length;
      for (const rec of page.held) if (rec.one) stats.ones++;
    }
  }

  function grow() {
    let start = 0;
    let c = 0;
    while (start + CHUNKS[c] <= pages.length) start += CHUNKS[c++];
    if (c === chunks.length) {
      const texture = device.createTexture({ size: [PAGE, PAGE, CHUNKS[c]], format: 'rg8uint',
        usage: GPUTextureUsage.TEXTURE_BINDING | GPUTextureUsage.RENDER_ATTACHMENT });
      chunks.push({ texture, start, layers: CHUNKS[c], view: texture.createView({ dimension: '2d-array' }) });
      version++;
    }
    const chunk = chunks[c];
    const page = { index: pages.length, factor: 0, sky: [skyline(), skyline()], not: nothing(), used: tick, held: [],
      view: chunk.texture.createView({ dimension: '2d', baseArrayLayer: pages.length - chunk.start, arrayLayerCount: 1 }) };
    pages.push(page);
    measure();
    return page;
  }

  // The least size known not to fit, for a picture of both channels and for one of one.
  const nothing = () => [{ w: Infinity, h: Infinity }, { w: Infinity, h: Infinity }];

  function empty(page) {
    for (const rec of page.held) rec.times = 0;
    page.held = [];
    page.sky = [skyline(), skyline()];
    page.not = nothing();
    page.factor = 0;
  }

  // Gives up every page and its memory.
  function drop() {
    for (const page of pages) empty(page);
    for (const c of chunks) c.texture.destroy();
    pages.length = 0;
    chunks.length = 0;
    queue = [];
    version++;
    measure();
  }

  // A place in this page, or null. one: a picture that takes one channel, the lower of the two places.
  function onPage(page, width, height, one) {
    // What did not fit before will not fit now, nor anything as large: a full page is asked for
    // every new picture.
    const not = page.not[one ? 1 : 0];
    if (width >= not.w && height >= not.h) return null;
    let plane = 0;
    let at;
    if (one) {
      const first = findRoom([page.sky[0]], width, height);
      const second = findRoom([page.sky[1]], width, height);
      plane = second && (!first || second.y < first.y || (second.y === first.y && second.x < first.x)) ? 2 : 1;
      at = plane === 2 ? second : first;
    } else {
      at = findRoom(page.sky, width, height);
    }
    if (!at) {
      if (width * height < not.w * not.h) { not.w = width; not.h = height; }
      return null;
    }
    for (const [i, line] of page.sky.entries()) if (!plane || plane === i + 1) takeRoom(line, at.x, at.y, width, height);
    return { page, x: at.x, y: at.y, plane };
  }

  // Room for a picture at "times" its size, or null. The pages of this frame and the one before are
  // never taken: draws not yet submitted may read them.
  function room(times, width, height, one) {
    if (width > PAGE || height > PAGE) return null;
    for (const page of pages) {
      const at = page.factor === times && onPage(page, width, height, one);
      if (at) return at;
    }
    const full = times === 4 && pages.filter((p) => p.factor === 4).length >= PAGES_OF_FOUR;
    let page = full ? undefined : pages.find((p) => !p.factor && !p.closed);
    let oldest;
    for (const p of pages) {
      if (p.factor && p.used < tick - 1 && (!full || p.factor === 4) && (!oldest || p.used < oldest.used)) oldest = p;
    }
    // A page long left alone before more memory; one only lately drawn from after all of it.
    if (!page && oldest && oldest.used < tick - STALE) page = oldest;
    if (!page && !full && !thinning && pages.length < PAGES) page = grow();
    page ??= oldest;
    if (!page) return null;
    empty(page);
    page.factor = times;
    return onPage(page, width, height, one);
  }

  // A page is all pictures of one area and a few that stay in use: those few would keep its memory
  // for good. So a page of which little is still drawn is emptied, and what is still drawn made
  // again elsewhere, before the next draws: at most one page's worth of the budget a sweep.
  function thin() {
    const live = (page) => page.held.filter((rec) => rec.times && rec.seen > tick - LIVE);
    const texels = (recs) => recs.reduce((sum, r) => sum + r.w * r.h * r.times * r.times, 0);
    const bytes = (recs) => recs.reduce((sum, r) => sum + r.w * r.h * r.times * r.times * (r.one ? 1 : 2), 0);
    const whole = PAGE * PAGE * 2;
    const taken = pages.filter((p) => p.factor);
    const all = taken.reduce((sum, p) => sum + bytes(live(p)), 0);
    if (taken.length <= Math.ceil(all / (whole * 0.6)) + 1) return false;
    let most = BUDGET;
    let moving = false;
    // From the last: the pages before fill again, and the last memory comes free.
    for (let i = pages.length - 1; i >= 0; i--) {
      const page = pages[i];
      if (!page.factor) continue;
      const moved = live(page);
      const cost = texels(moved);
      if (bytes(moved) > whole * 0.35 || cost > most) continue;
      most -= cost;
      moving = true;
      empty(page);
      page.closed = true;  // or what comes out of it would go back into it
      thinning = true;  // no new memory for this
      for (const rec of moved) enlarge(rec, rec.tile);
      thinning = false;
    }
    for (const page of pages) page.closed = false;
    return moving;
  }

  // tile: 0 for any other picture, else the bits TILE, SLOPED and WATER.
  function enlarge(rec, tile) {
    let times = factor;
    // Mixed edges need the second channel for themselves (tiles keep their shape, and their runs).
    const mix = rec.edged && rec.byte && !tile;
    rec.one = rec.byte && !(tile & SLOPED) && !mix;
    let at = room(times, rec.w * times, rec.h * times, rec.one);
    if (!at && times === 4) {
      times = 2;
      at = room(times, rec.w * times, rec.h * times, rec.one);
      if (at) stats.fellBack++;
    }
    if (!at) { stats.plain++; return; }
    rec.times = times;
    rec.page = at.page;
    rec.atX = at.x;
    rec.atY = at.y;
    rec.plane = mix ? 3 : at.plane;
    rec.tile = tile;
    at.page.held.push(rec);
    at.page.used = tick;
    queue.push(rec);
    budget -= rec.w * rec.h * times * times;
    made += rec.w * rec.h * times * times;
  }

  return {
    stats,
    // Changes when the pages' views do.
    get version() { return version; },
    // The arrays of pages, one that is not made standing in as a texel.
    views: () => CHUNKS.map((_, i) => chunks[i]?.view ?? none),
    // sloped: with the tiles' slopes, for a scene in full colour. Gives whether that is another choice:
    // draws made out before must not be drawn again.
    choose(times, sloped = false, how = {}) {
      if (times === factor && sloped === slopes && !!how.crisp === crisp && !!how.edges === edges) return false;
      drop();
      factor = times;
      slopes = sloped;
      crisp = !!how.crisp;
      edges = !!how.edges;
      measure();
      return true;
    },
    // Where a frame's draws stand in it (wgStream.h: the world's mark, and the frame's end).
    worldDrawn() { past = true; },
    frameEnded() { had = past; past = false; },
    // The pipelines, made ahead.
    prepare() {
      const { pipeline } = pipelines();
      return Promise.all([2, 4].flatMap((times) => [0, 1, 2, 3].map((plane) => cache.ready(...pipeline(times, plane)))));
    },
    // A picture was written into the atlas, its texels at "from" in data. A layer that is used again
    // starts from its corner.
    arrived(layer, x, y, width, height, data, from) {
      if (x === 0 && y === 0) {
        for (const k of inLayer[layer]) {
          const rec = records.get(k);
          if (rec) rec.times = 0;  // its place in a page is dead until the page is emptied
          records.delete(k);
        }
        inLayer[layer] = [];
      }
      const k = key(layer, x, y);
      const one = !!data && oneByte(data, from, width * height);
      records.set(k, { layer, x, y, w: width, h: height, byte: one, one, edged: false, times: 0, page: null, atX: 0, atY: 0, plane: 0, tile: 0 });
      inLayer[layer].push(k);
    },
    // The frame's palette changed: 256 colours, 32 bits each. What was drawn with the one before
    // must have been submitted.
    palette(bytes) {
      let sum = 0;
      for (let i = 0; i < bytes.length; i++) if ((i & 3) !== 3) sum += bytes[i];
      if (sum < bright * 0.7 || !sum) return;
      bright = sum;
      device.queue.writeTexture({ texture: ink }, bytes, { bytesPerRow: 1024 }, [256, 1]);
      if (used && sum > used * 1.5) {  // enlarged again, where it is
        used = sum;
        queue = pages.flatMap((p) => p.held.filter((rec) => rec.times));
      }
      used ||= sum;
    },
    // The draws of a batch (words from "from", as many each as "words"), pointed at the enlarged pictures: a
    // copy, or null where the plain atlas is all there is.
    patch(memory, from, count) {
      if (!factor || !bright) return null;
      const began = performance.now();
      const length = count * words;
      if (patched.length < length) patched = new Uint32Array(length * 2);
      patched.set(memory.subarray(from, from + length));
      for (let i = 0; i < length; i += words) {
        const flags = patched[i + 5];
        if (!(flags & KIND_PICTURE)) continue;
        const place = patched[i + 3];
        const rec = records.get(key(flags & 15, place & 0x7ff, (place >>> 16) & 0x7ff));
        if (!rec) continue;
        // Panels come after the world; text in it (item labels) is marked.
        if (crisp && (past || place & WHOLE)) continue;
        if (edges && !rec.edged && had && !past && !(place & WHOLE)) {
          rec.edged = true;
          // Enlarged without, before the world was known: again, and its old place is left.
          if (rec.times && rec.byte && !rec.tile) {
            rec.page.held.splice(rec.page.held.indexOf(rec), 1);
            rec.times = 0;
          }
        }
        if (!rec.times) {
          if (budget <= 0) continue;
          const kind = (flags >>> 20) & 15;
          const tile = kind >= 3 && kind <= 6 ? TILE : 0;
          // A tile's shadow (6) is only a shape.
          enlarge(rec, tile && slopes && kind !== 6 ? tile | SLOPED | (patched[i + 4] & WATERY ? WATER : 0) : tile);
          if (!rec.times) continue;
        }
        rec.page.used = tick;
        rec.seen = tick;
        // The place in halves (both are even), the factor and the channel in two bits each of the
        // size, and the page as the layer (scene-wgsl.mjs, enlarged).
        patched[i + 3] = ((place & ~0x07ff07ff) | (rec.atX >> 1) | (rec.atY >> 1) << 16) >>> 0;
        patched[i + 4] |= (rec.times === 4 ? 2 : 1) << 12 | rec.plane << 14;
        patched[i + 5] = ((flags & ~15) | rec.page.index) >>> 0;
      }
      spentMs += performance.now() - began;
      return patched.subarray(0, length);
    },
    // What enlarges the pictures asked for: to be submitted before anything that draws them.
    commands(writes) {
      const wanted = queue.filter((rec) => rec.times);
      queue = [];
      if (!wanted.length || !bright) return null;
      const began = performance.now();
      const { group, pipeline } = pipelines();
      wanted.sort((a, b) => a.page.index - b.page.index || a.plane - b.plane);
      const buffer = device.createBuffer({ size: wanted.length * 16, usage: GPUBufferUsage.VERTEX, mappedAtCreation: true });
      new Uint32Array(buffer.getMappedRange()).set(wanted.flatMap((r) =>
        [r.x | r.y << 16, r.w | r.h << 16, r.atX | r.atY << 16, r.layer | r.tile << 8]));
      buffer.unmap();
      const encoder = device.createCommandEncoder();
      for (let from = 0; from < wanted.length;) {
        const page = wanted[from].page;
        const timestampWrites = writes?.();
        const pass = encoder.beginRenderPass({ colorAttachments: [{ view: page.view, loadOp: 'load', storeOp: 'store' }],
          ...(timestampWrites && { timestampWrites }) });
        pass.setBindGroup(0, group);
        pass.setVertexBuffer(0, buffer);
        // One pass a page, a draw for each channel's pictures.
        while (from < wanted.length && wanted[from].page === page) {
          const { plane } = wanted[from];
          let end = from;
          while (end < wanted.length && wanted[end].page === page && wanted[end].plane === plane) end++;
          pass.setPipeline(cache.get(...pipeline(page.factor, plane)));
          pass.draw(4, end - from, 0, from);
          from = end;
        }
        pass.end();
      }
      spentMs += performance.now() - began;
      return { commands: encoder.finish(), sent: () => buffer.destroy() };
    },
    // A frame is done with and submitted. Gives whether pictures it used are in another place now.
    frame() {
      stats.worstTexels = Math.max(stats.worstTexels, made);
      stats.worstMs = Math.max(stats.worstMs, spentMs);
      made = 0; spentMs = 0;
      budget = BUDGET;
      tick++;
      if (tick % 10 === 0) measure();
      if (tick % SWEEP || !pages.length) return false;
      for (const page of pages) if (page.factor && page.used < tick - STALE) empty(page);
      const moved = thin();
      budget = BUDGET;
      while (chunks.length && pages.slice(chunks[chunks.length - 1].start).every((p) => !p.factor)) {
        const chunk = chunks.pop();
        pages.length = chunk.start;
        chunk.texture.destroy();
        version++;
      }
      measure();
      return moved;
    },
  };
}
