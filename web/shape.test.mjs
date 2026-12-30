import assert from 'node:assert/strict';
import test from 'node:test';
import { HEIGHTS, heightFor, placed, settle, widthFor } from './shape.mjs';

test('fit takes the window\'s shape, in fours, within 800 and 1400', () => {
  assert.equal(widthFor('fit', 1280, 720), 1064);
  assert.equal(widthFor('fit', 2560, 1080), 1400);
  assert.equal(widthFor('fit', 1024, 768), 800);
  assert.equal(widthFor('fit', 600, 900), 800);
  assert.equal(widthFor('fit', 0, 0), 800);
});

test('a kept choice does not follow the window', () => {
  for (const [w, h] of [[1280, 720], [2560, 1080], [1024, 768]]) {
    assert.equal(widthFor('800', w, h), 800);
    assert.equal(widthFor('1068', w, h), 1068);
  }
  assert.equal(widthFor('5000', 800, 600), 1400);
  assert.equal(widthFor('nonsense', 1280, 720), 800);
});

test('a higher view is one of the heights offered, and its width goes with it', () => {
  for (const [kept, lines] of [[undefined, 600], [null, 600], ['', 600], ['nonsense', 600], ['600', 600],
    ['720', 720], ['800', 600], ['900', 600], ['5000', 600]]) {
    assert.equal(heightFor(kept), lines, String(kept));
    assert.ok(HEIGHTS.includes(lines));
  }
  assert.equal(widthFor('fit', 1280, 720, 720), 1232);
  assert.equal(widthFor('fit', 2560, 1080, 720), 1232);
  assert.equal(widthFor('fit', 1024, 768, 720), 960);
  assert.equal(widthFor('800', 1280, 720, 720), 960);   // the kept width keeps its shape
  assert.equal(widthFor('1068', 1280, 720, 720), 1232);
  assert.equal(widthFor('fit', 1280, 720, 600), widthFor('fit', 1280, 720));
});

test('a frame stays where the game put it, and is fitted again when the canvas has another size', () => {
  assert.deepEqual(placed(0, 0, 1064, 600, 1064, 600), [0, 0, 1064, 600]);
  assert.deepEqual(placed(0, 1, 1277, 720, 1277, 721), [0, 1, 1277, 720]);  // an odd line left over
  assert.deepEqual(placed(238, 0, 800, 600, 1277, 600), [238, 0, 800, 600]);
  assert.deepEqual(placed(100, 60, 1600, 1200, 1800, 1320), [100, 60, 1600, 1200]);  // whole pixels only
  assert.deepEqual(placed(0, 0, 1064, 600, 1915, 1080), [0, 0, 1915, 1080]);
  assert.deepEqual(placed(0, 0, 800, 600, 1915, 1080), [237, 0, 1440, 1080]);
  assert.deepEqual(placed(0, 0, 1400, 600, 1024, 768), [0, 164, 1024, 439]);
  assert.deepEqual(placed(0, 0, 0, 0, 1915, 1080), [0, 0, 1915, 1080]);
});

test('the shape is taken once the window has been still for a quarter second', () => {
  let now = 0; let next = 1; const timers = new Map();
  const clock = { setTimeout: (fn, ms) => { timers.set(next, { fn, at: now + ms }); return next++; },
    clearTimeout: (id) => timers.delete(id) };
  const pass = (ms) => {
    now += ms;
    for (const [id, t] of [...timers]) if (t.at <= now) { timers.delete(id); t.fn(); }
  };
  let taken = 0;
  const changed = settle(() => taken++, 250, clock);
  changed(); pass(249);
  assert.equal(taken, 0);
  changed(); pass(249);  // another change starts the wait again
  assert.equal(taken, 0);
  pass(1);
  assert.equal(taken, 1);
  pass(1000);
  assert.equal(taken, 1);
});
