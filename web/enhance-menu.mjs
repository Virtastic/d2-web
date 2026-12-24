// The "Enhancements" part of the page's menu: the choices of enhance.mjs, applied at once and kept
// in this browser.
import { LIMITS, OFF, PRESETS } from './enhance.mjs';

const TITLES = { original: 'Original', sharp: 'Sharp', enhanced: 'Enhanced', own: 'Your own' };
const SLIDERS = [['sharpen', 'Sharpness'], ['bloom', 'Glow'], ['brightness', 'Brightness'], ['contrast', 'Contrast'],
  ['saturation', 'Colour']];

const make = (tag, properties = {}, ...children) => {
  const node = Object.assign(document.createElement(tag), properties);
  node.append(...children);
  return node;
};
const row = (label, control) => make('label', {}, make('span', { textContent: label }), control);

// button opens the panel; scene: the GPU draws the scene itself, which detail and the light need.
export function setUpEnhancements(button, settings, { scene }) {
  const preset = make('select', { id: 'enhance-preset' },
    ...Object.entries(TITLES).map(([value, textContent]) => make('option', { value, textContent, disabled: value === 'own' })));
  const upscale = make('input', { type: 'checkbox', id: 'enhance-upscale' });
  const crt = make('input', { type: 'checkbox', id: 'enhance-crt' });
  const coloured = make('input', { type: 'checkbox', id: 'enhance-light' });
  const detail = make('select', { id: 'enhance-detail', disabled: !scene },
    ...[1, 2, 3].map((n) => make('option', { value: n, textContent: n === 1 ? 'Original' : `${n}×` })));
  const sliders = SLIDERS.map(([name, label]) => {
    const input = make('input', { type: 'range', id: `enhance-${name}`, min: LIMITS[name][0], max: LIMITS[name][1], step: 0.05 });
    input.addEventListener('input', () => change({ [name]: Number(input.value) }));
    return { name, label, input };
  });
  const panel = make('div', { id: 'enhance-panel', hidden: true },
    row('Preset', preset), row('Sharp scaling', upscale), row('Scene detail', detail),
    ...sliders.map(({ label, input }) => row(label, input)), row('Soft CRT', crt),
    ...(scene ? [row('Coloured light', coloured)] : []),
    ...(scene ? [] : [make('p', { textContent: 'Scene detail needs the GPU scene, which -software turns off.' })]));
  document.body.append(panel);

  const same = (a, b) => Object.keys(OFF).every((k) => a[k] === b[k]);
  function show() {
    const v = settings.value;
    preset.value = Object.keys(PRESETS).find((name) => same(PRESETS[name], v)) ?? 'own';
    upscale.checked = v.upscale;
    crt.checked = v.crt;
    coloured.checked = v.light;
    detail.value = v.detail;
    for (const { name, input } of sliders) input.value = v[name];
  }
  function change(to) { settings.set(to); show(); }
  preset.addEventListener('change', () => change(PRESETS[preset.value]));
  upscale.addEventListener('change', () => change({ upscale: upscale.checked }));
  crt.addEventListener('change', () => change({ crt: crt.checked }));
  detail.addEventListener('change', () => change({ detail: Number(detail.value) }));
  coloured.addEventListener('change', () => change({ light: coloured.checked }));
  show();

  const open = (is) => { panel.hidden = !is; button.setAttribute('aria-expanded', String(is)); };
  button.addEventListener('click', () => open(panel.hidden));
  return { close: () => open(false) };
}
