// The game's gamma and contrast as the page applies them (enhance.mjs, toneValues).
import assert from 'node:assert/strict';
import { test } from 'node:test';
import { toneValues } from './enhance.mjs';
import { viewValues } from './present.mjs';

// TONE_WGSL's toned(), for one channel.
const toned = (c, [gain, k, exp, pre]) => {
  if (gain <= 0) return c;
  const low = Math.min(1, Math.max(0, c));
  const curve = low > 0 ? (low * pre) ** exp : 0;
  return curve + (Math.min(low * gain, 1) - curve) * k + (c - low) * gain;
};
const word = (gamma, contrast) => gamma | (contrast << 8);

test('as the game leaves them nothing is changed', () => {
  assert.deepEqual(toneValues(0), [0, 0, 0, 0]);
  assert.deepEqual([...viewValues(0, 0, 800, 600, 800, 600, 0).slice(8)], [0, 0, 0, 0]);
});

test('black stays black and the curve never falls', () => {
  for (const [gamma, contrast] of [[55, 0], [55, 100], [155, 0], [155, 50], [255, 0], [255, 100]]) {
    const values = toneValues(word(gamma, contrast));
    assert.equal(toned(0, values), 0);
    let last = 0;
    for (let i = 1; i <= 255; i++) {
      const out = toned(i / 255, values);
      assert.ok(out >= last - 1e-9 && out <= 1 + 1e-9, `${gamma} ${contrast} at ${i}: ${out}`);
      last = out;
    }
  }
});

test('each slider moves the picture from the defaults, the way it is named', () => {
  assert.equal(toned(0.5, toneValues(word(155, 99))), 0.5);
  assert.ok(toned(0.5, toneValues(word(205, 99))) > 0.5);
  assert.ok(toned(0.5, toneValues(word(105, 99))) < 0.5);
  // Less contrast: the dark comes up and white comes down.
  const flat = toneValues(word(155, 0));
  assert.ok(toned(0.1, flat) > 0.1 && toned(1, flat) < 1);
});
