import assert from 'node:assert/strict';
import test from 'node:test';
import { LAMPS_BYTES, LIGHT_WORDS, MOST_LIGHTS, createLightList, readLights } from './lights.mjs';

// A record as the game writes it (D2WebGpu.h, 17).
function record(lights, ambient = 100) {
  const words = new Uint32Array(2 + lights.length * LIGHT_WORDS);
  words.set([lights.length, ambient]);
  lights.forEach(({ x = 0, y = 0, rx = 100, ry = 50, rgb = [255, 128, 0], type = 2, id = 1, gamma = 255 }, i) => {
    words.set([x * 8, y * 8, rx * 8, ry * 8, rgb[0] | rgb[1] << 8 | rgb[2] << 16 | type << 24, id, gamma], 2 + i * LIGHT_WORDS);
  });
  return words;
}
const uniform = () => new Float32Array(LAMPS_BYTES / 4);
const many = (n) => readLights(record(Array.from({ length: n }, (_, id) => ({ id, rx: 50 + id }))), 0);

test('a record gives places in game pixels and colours with the strongest whole', () => {
  const [l] = readLights(record([{ x: -10, y: 20, rgb: [100, 50, 0] }]), 0);
  assert.deepEqual([l.x, l.y, l.rx, l.ry, l.r, l.g, l.b], [-10, 20, 100, 50, 1, 0.5, 0]);
});

test('a monster light of no colour is not a fire, an object one is', () => {
  const white = [255, 255, 255];
  assert.equal(readLights(record([{ type: 1, rgb: white }]), 0).length, 0);
  assert.equal(readLights(record([{ type: 2, rgb: white }]), 0).length, 1);
});

test('by day there are no lights, and towards it they fade', () => {
  assert.equal(readLights(record([{}], 255), 0).length, 0);
  const [night] = readLights(record([{}], 128), 0);
  const [dusk] = readLights(record([{}], 200), 0);
  assert.ok(dusk.strength > 0 && dusk.strength < night.strength);
});

test('a light moves from where it was, and a new one with the floor', () => {
  const list = createLightList();
  list.next(readLights(record([{ x: 100, id: 7 }]), 0));
  const next = list.next(readLights(record([{ x: 90, id: 7 }, { x: 300, id: 8 }]), 0), [10, 0]);
  assert.deepEqual(next.map((l) => l.wasX), [100, 310]);
  const into = uniform();
  list.fill(into, next, 0.5, 800, 600, 1000);
  const xs = [into[4], into[12]].sort((a, b) => a - b);
  assert.deepEqual(xs, [95, 305]);
});

test('a light that has jumped does not sweep over the picture', () => {
  const list = createLightList();
  list.next(readLights(record([{ x: 100 }]), 0));
  const [l] = list.next(readLights(record([{ x: 500 }]), 0));
  assert.equal(l.wasX, 500);
});

test('the strongest are kept, and one that drops out fades and does not vanish', () => {
  const list = createLightList();
  const into = uniform();
  assert.equal(list.fill(into, list.next(many(MOST_LIGHTS)), 0, 800, 600, 0), MOST_LIGHTS);
  const more = readLights(record([{ id: 99, rx: 500 }, ...Array.from({ length: MOST_LIGHTS }, (_, id) => ({ id, rx: 50 + id }))]), 0);
  const n = list.fill(into, list.next(more), 0, 800, 600, 50);
  assert.equal(n, MOST_LIGHTS + 1);
  const strengths = Array.from({ length: n }, (_, i) => into[4 + i * 8 + 7]);
  assert.ok(strengths.some((s) => s > 0 && s < 1), 'one is on its way');
  // After a while only the strongest are left.
  list.fill(into, more, 0, 800, 600, 150);
  assert.equal(list.fill(into, more, 0, 800, 600, 400), MOST_LIGHTS);
});
