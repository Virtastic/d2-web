// The player's choices of the "Picture" dialog (picture-menu.mjs), kept in this browser. What has not
// been chosen is the enhanced picture's own (enhance.mjs), so that a new default there reaches
// everybody who chose nothing. Keys of earlier pages ("d2enhance") are not read.
import { PRESETS } from './enhance.mjs';
import { GAP_EDGES } from './pace.mjs';

const KEY = 'd2picture';
export const LOOKS = ['enhanced', 'sharp', 'original'];
export const PEAKS = [1.3, 1.6, 2, 2.5];
export const VISIONS = [0, 1, 2, 3];  // off, protan, deutan, tritan

// crisp, peak: null until chosen.
export function readPicture(storage) {
  let kept = null;
  try { kept = JSON.parse(storage.getItem(KEY)); } catch { /* none, or not ours */ }
  return {
    look: LOOKS.includes(kept?.look) ? kept.look : 'enhanced',
    crisp: typeof kept?.crisp === 'boolean' ? kept.crisp : null,
    peak: PEAKS.includes(kept?.peak) ? kept.peak : null,
    vision: VISIONS.includes(kept?.vision) ? kept.vision : 0,
    quick: kept?.quick === true,  // movement: quick response (kept.mjs), else smooth
  };
}

export function writePicture(storage, choice) {
  try {
    storage.setItem(KEY, JSON.stringify(Object.fromEntries(Object.entries(choice).filter(([, v]) => v !== null))));
    return true;
  } catch { return false; }
}

// Whether the choice is the picture there is without one.
export const isPlain = ({ look, crisp, peak, vision }) => look === 'enhanced' && crisp === null && peak === null && vision === 0;

// What the enhancements are to be (enhance.mjs, choose).
export function settingsFor({ look, crisp, peak, vision }) {
  return { ...PRESETS[look], vision, ...(crisp !== null && { crisp }), ...(peak !== null && { peak }) };
}

// ---- the report a player can copy. Nothing in it says who or where they are, and nothing is sent.

// The browser and its major version, from navigator's userAgentData where there is one.
export function browserName({ userAgentData, userAgent = '' }) {
  const brands = userAgentData?.brands?.filter((b) => !/not.?a.?brand/i.test(b.brand)) ?? [];
  const brand = brands.find((b) => b.brand !== 'Chromium') ?? brands[0];
  if (brand) return `${brand.brand} ${brand.version}`;
  const found = /(Edg|Firefox|Chrome)\/(\d+)/.exec(userAgent) ?? /(Version)\/(\d+)[^ ]* .*Safari/.exec(userAgent);
  return found ? `${{ Edg: 'Edge', Version: 'Safari' }[found[1]] ?? found[1]} ${found[2]}` : 'unknown';
}

const seconds = (ms) => (ms === null ? 'not yet' : `${(ms / 1000).toFixed(1)} s`);
const share = (part, of) => `${(100 * part / of).toFixed(1)}%`;

// from: what the page knows, each null or missing where it does not. stats: the presenter's.
export function reportText({ version, card, browser, canvas, hdr, look, quick, level, lowest, stats = {}, running, shown, answered }) {
  const { refreshMs, moving, outrun, passedOver, gaps, levelChanges, gpuMs } = stats;
  const counted = gaps?.some((n) => n);
  const lines = [
    'OpenD2 report',
    `Page version: ${version ?? 'unknown'}`,
    `Graphics card: ${[card?.vendor, card?.architecture].filter(Boolean).join(', ') || 'unknown'}`,
    `Browser: ${browser}`,
    `Canvas: ${canvas[0]} x ${canvas[1]}`,
    `Refresh rate: ${refreshMs ? `${Math.round(1000 / refreshMs)} Hz` : 'unknown'}${hdr ? ', HDR display' : ''}`,
    `Look: ${look}, movement: ${quick ? 'quick response' : 'smooth'}`,
    level === undefined ? null : `Quality level: ${level} of ${lowest} (0 is everything on), changed ${levelChanges ?? 0} times`,
    moving ? `New picture while something moves: ${share(moving - outrun - passedOver, moving)} of ${moving} refreshes`
      + ` (game late ${share(outrun, moving)}, graphics card behind ${share(passedOver, moving)})` : null,
    counted ? `Milliseconds between pictures while something moves: ${gaps.map((n, i) => `${i === 0 ? `under ${GAP_EDGES[0]}`
      : i === GAP_EDGES.length ? `${GAP_EDGES[i - 1]} and over` : `${GAP_EDGES[i - 1]}-${GAP_EDGES[i]}`}: ${n}`).join(', ')}` : null,
    gpuMs ? `Graphics card time per picture: ${gpuMs.toFixed(1)} ms` : null,
    `Start: program running after ${seconds(running)}, first picture after ${seconds(shown)}`,
    answered ? `Server's first answer to the page: ${Math.round(answered)} ms` : null,
  ];
  return lines.filter(Boolean).join('\n');
}
