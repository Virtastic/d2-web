// The pipelines that draw the scene (scene-wgsl.mjs), each made when it is first needed, or ahead
// of that (prepare).
import { CHUNKS, PAGE_BINDING } from './enlarge.mjs';
import { LAMPS_WGSL } from './lights.mjs';
import { RESOLVE_WGSL } from './resolve-wgsl.mjs';
import { ADDED_WGSL, COLOUR_WGSL, INDEXED_WGSL, PALETTE_WGSL, SHADE_WGSL, SLANT_WGSL } from './scene-wgsl.mjs';

export const INSTANCE_BYTES = 80;
export const VIEW_BYTES = 48;  // scene-wgsl.mjs, View
// How a stretch of draws is put over what is there: wgStream.h, Put.
export const PUT = { over: 0, multiply: 1, shadow: 2 };

const one = (dstFactor) => ({ srcFactor: 'one', dstFactor });
const PREMULTIPLIED = { color: one('one-minus-src-alpha'), alpha: one('one-minus-src-alpha') };
const TIMES = { color: { srcFactor: 'dst', dstFactor: 'zero' }, alpha: { srcFactor: 'zero', dstFactor: 'one' } };
const MIXED = { color: { srcFactor: 'src-alpha', dstFactor: 'one-minus-src-alpha' }, alpha: {} };
// The shadows' mask: the most of what is drawn at a pixel.
const MOST = { format: 'rgba8unorm', blend: { color: { ...one('one'), operation: 'max' }, alpha: { ...one('one'), operation: 'max' } } };

export function createScenePipes(device, cache) {
  const modules = new Map();
  const module = (name, code) => {
    if (!modules.has(name)) modules.set(name, device.createShaderModule({ code }));
    return modules.get(name);
  };
  // While preparing: what is asked for is made ahead and not given.
  let ahead = null;
  const keep = (name, describe) => (ahead ? void ahead.push(cache.ready(name, describe)) : cache.get(name, describe));

  const { VERTEX, FRAGMENT } = GPUShaderStage;
  const read = (sampleType, viewDimension = '2d') => ({ visibility: FRAGMENT, texture: { sampleType, viewDimension } });
  // One layout for every pipeline that draws the scene: they take turns within a pass.
  const drawLayout = device.createBindGroupLayout({ entries: [{ visibility: VERTEX | FRAGMENT, buffer: {} },
    read('uint', '2d-array'), read('uint'), read('uint'), read('float'), read('float'), { visibility: FRAGMENT, sampler: {} },
    read('float'),  // the lights' small picture (lights.mjs)
    read('float')]  // the shadows' mask, for where walls are
    .map((e, binding) => ({ binding, ...e }))
    .concat(CHUNKS.map((_, i) => ({ binding: PAGE_BINDING + i, ...read('uint', '2d-array') }))) });
  const layout = device.createPipelineLayout({ bindGroupLayouts: [drawLayout] });

  const drawer = (shader, entryPoint, targets, constants = {}, vertex = 'vs') => ({ layout,
    primitive: { topology: 'triangle-strip' },
    vertex: { module: shader, entryPoint: vertex, buffers: [{ arrayStride: INSTANCE_BYTES, stepMode: 'instance',
      attributes: [0, 1, 2, 3, 4].map((i) => ({ shaderLocation: i, offset: i * 16, format: 'uint32x4' })) }] },
    fragment: { module: shader, entryPoint, targets, constants } });
  const whole = (shader, entryPoint, targets, constants = {}) => ({ layout: 'auto',
    vertex: { module: shader, entryPoint: 'vs' }, fragment: { module: shader, entryPoint, targets, constants } });

  const pipes = {
    drawLayout,
    // The palette scene's. lit: with the light's colour as a second target.
    indexed: (lit) => keep(`indexed ${lit}`, () => drawer(module('indexed', INDEXED_WGSL), lit ? 'lit' : 'fs',
      [{ format: 'rg8uint' }, ...(lit ? [{ format: 'rgba8unorm', blend: MIXED }] : [])])),
    // The full-colour scene's, for a Put. glow: with what is added as light as a second target. shaped:
    // the light has a direction (it needs the ground's light). figures: their colours run into each other.
    // fires: each fire and spell casts its own light (lights.mjs).
    coloured: (put, lit, glow, shaped = false, figures = false, fires = false) => keep(`coloured ${put} ${lit} ${glow} ${shaped} ${figures} ${fires}`, () => {
      const shader = module('coloured', COLOUR_WGSL);
      const times = put === PUT.multiply;
      return drawer(shader, times ? 'multiply' : glow ? 'glowing' : 'fs',
        [{ format: 'rgba16float', blend: times ? TIMES : PREMULTIPLIED },
          ...(glow ? [times ? { format: 'rgba8unorm', writeMask: 0 } : { format: 'rgba8unorm', blend: PREMULTIPLIED }] : [])],
        { tinted: lit ? 1 : 0, shaped: shaped ? 1 : 0, figures: figures ? 1 : 0, fires: fires ? 1 : 0 });
    }),
    // Where the lights fall, ahead of the scene.
    lamps: () => keep('lamps', () => whole(module('lamps', LAMPS_WGSL), 'fs', [{ format: 'rgba16float' }])),
    // The ground's light and the shadows' mask, and that over the scene.
    ground: () => keep('ground', () => drawer(module('coloured', COLOUR_WGSL), 'lit_ground', [{ format: 'rgba8unorm' }], {}, 'floors')),
    slant: () => keep('slant', () => whole(module('slant', SLANT_WGSL), 'fs', [{ format: 'rgba16float' }])),
    mask: () => keep('mask', () => drawer(module('coloured', COLOUR_WGSL), 'shadows', [MOST])),
    touching: () => keep('touching', () => drawer(module('coloured', COLOUR_WGSL), 'touching', [MOST], {}, 'walls')),
    upright: () => keep('upright', () => drawer(module('coloured', COLOUR_WGSL), 'upright', [MOST], {}, 'uprights')),
    shade: (glow) => keep(`shade ${glow}`, () => whole(module('shade', SHADE_WGSL), 'fs',
      [{ format: 'rgba16float', blend: TIMES }, ...(glow ? [{ format: 'rgba8unorm', writeMask: 0 }] : [])])),
    // The palette scene as colours; added: only what was drawn as light.
    finished: (lit, added = false) => keep(`finished ${lit} ${added}`, () =>
      whole(module(`finished ${added}`, added ? ADDED_WGSL : PALETTE_WGSL), lit ? 'lit' : 'fs', [{ format: 'rgba8unorm' }])),
    // The full-colour scene as a finished picture. wide: for a display brighter than white. raw: the
    // colours as they are, for enhance.mjs.
    resolve: (format, wide, raw = false) => keep(`resolve ${format} ${wide} ${raw}`, () =>
      whole(module('resolve', RESOLVE_WGSL), 'fs', [{ format }], { wide: wide ? 1 : 0, raw: raw ? 1 : 0 })),
    // What a full-colour scene draws with, made ahead. want: as the renderer's wanted() gives it.
    prepare({ lit, glow, shaped, soft, bright, figures, fires, raw }) {
      ahead = [];
      for (const put of [PUT.over, PUT.multiply]) for (const light of new Set([false, shaped])) {
        for (const lamps of new Set([false, !!fires])) pipes.coloured(put, lit, glow, light, figures, lamps);
      }
      if (fires) pipes.lamps();
      if (shaped) { pipes.ground(); pipes.slant(); }
      if (soft) { pipes.mask(); pipes.touching(); pipes.upright(); pipes.shade(glow); }
      pipes.resolve('rgba8unorm', false);
      if (raw) pipes.resolve('rgba16float', false, true);
      else if (bright) pipes.resolve('rgba16float', true);
      const all = ahead;
      ahead = null;
      return Promise.all(all);
    },
  };
  return pipes;
}
