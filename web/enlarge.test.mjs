import test from 'node:test';
import assert from 'node:assert/strict';

globalThis.GPUTextureUsage ??= { TEXTURE_BINDING: 4, COPY_DST: 2, RENDER_ATTACHMENT: 16 };
const { createEnlarger, findRoom, oneByte, skyline, takeRoom } = await import('./enlarge.mjs');

const texture = () => ({ createView: () => ({}), destroy() {} });
const device = { createTexture: texture, queue: { writeTexture() {} }, limits: {} };
const WORDS = 20;

function enlarger(times) {
  const it = createEnlarger(device, texture(), 4, WORDS);
  it.palette(new Uint8Array(1024).fill(200));
  it.choose(times);
  it.arrived(1, 34, 50, 20, 30);
  return it;
}
// A draw of the picture above, with every flag there is room for beside its place.
const draw = (flags = 0) => {
  const words = new Uint32Array(WORDS).fill(7);
  words[3] = (34 | 50 << 16 | flags) >>> 0;
  words[4] = 20 | 30 << 16;
  words[5] = 512 | 1;
  return words;
};

test('without the choice the draws stay as they are', () => {
  assert.equal(enlarger(0).patch(draw(), 0, 1), null);
});

test('an enlarged picture is pointed at and the flags beside its place and size stay', () => {
  for (const times of [2, 4]) {
    const flags = 0xf800f800 | 0;  // text's, the cursor's, the light's and the nudges
    const got = enlarger(times).patch(draw(flags), 0, 1);
    assert.equal(got[3] & 0xf800f800, flags);
    assert.equal(1 << ((got[4] >>> 12) & 3), times);
    assert.equal(got[4] & 0xfff, 20);
    assert.equal(got[4] >>> 16, 30);
    assert.deepEqual([...got.slice(6)], [...draw().slice(6)]);
  }
});

// Takes pictures until none fits, and gives where each went.
function fill(lines, sizes, size) {
  const placed = [];
  for (const [w, h] of sizes) {
    const at = findRoom(lines, w, h, size);
    if (!at) continue;
    for (const line of lines) takeRoom(line, at.x, at.y, w, h);
    placed.push({ x: at.x, y: at.y, w, h });
  }
  return placed;
}
const overlap = (a, b) => a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
// Sprite-like sizes from a fixed series.
function sizes(count) {
  let seed = 7;
  const next = (n) => (seed = (seed * 48271) % 2147483647) % n;
  return Array.from({ length: count }, () => [4 * (8 + next(60)), 4 * (8 + next(90))]);
}

test('pictures keep apart and inside the page, and fill most of it', () => {
  const placed = fill([skyline(2048)], sizes(2000), 2048);
  for (const [i, a] of placed.entries()) {
    assert.ok(a.x >= 0 && a.y >= 0 && a.x + a.w <= 2048 && a.y + a.h <= 2048);
    for (const b of placed.slice(i + 1)) assert.ok(!overlap(a, b));
  }
  const used = placed.reduce((sum, p) => sum + p.w * p.h, 0) / 2048 ** 2;
  assert.ok(used > 0.85, `${used}`);
});

test('a skyline covers the width, without two stretches of one height side by side', () => {
  const line = skyline(100);
  for (const [x, y, w, h] of [[0, 0, 30, 10], [30, 0, 30, 10], [60, 0, 40, 5], [20, 10, 50, 4]]) takeRoom(line, x, y, w, h);
  assert.deepEqual(line, [{ x: 0, y: 10, w: 20 }, { x: 20, y: 14, w: 50 }, { x: 70, y: 5, w: 30 }]);
});

test('a place in two channels is above what either holds', () => {
  const lines = [skyline(100), skyline(100)];
  takeRoom(lines[0], 0, 0, 100, 10);
  takeRoom(lines[1], 0, 0, 100, 40);
  assert.equal(findRoom(lines, 10, 10, 100).y, 40);
  assert.equal(findRoom([lines[0]], 10, 10, 100).y, 10);
  assert.equal(findRoom(lines, 10, 61, 100), null);
});

test('one byte says enough only where nothing covered has index 0 and there are no runs', () => {
  assert.equal(oneByte(new Uint8Array([5, 1, 0, 0, 9, 0]), 0, 3), true);
  assert.equal(oneByte(new Uint8Array([0, 1]), 0, 1), false);
  assert.equal(oneByte(new Uint8Array([5, 2]), 0, 1), false);
  assert.equal(oneByte(new Uint8Array([9, 9, 5, 1]), 2, 1), true);
});

test('two pictures of one channel share a place, one that needs both has its own', () => {
  const it = createEnlarger(device, texture(), 4, WORDS);
  it.palette(new Uint8Array(1024).fill(200));
  it.choose(4);
  const data = new Uint8Array(20 * 30 * 2).fill(1);
  it.arrived(1, 0, 0, 20, 30, data, 0);
  it.arrived(1, 20, 0, 20, 30, data, 0);
  it.arrived(1, 40, 0, 20, 30, new Uint8Array(20 * 30 * 2).fill(2), 0);
  const got = [0, 20, 40].map((x) => {
    const words = draw();
    words[3] = x;
    const out = it.patch(words, 0, 1);
    return { at: out[3] & 0x07ff07ff, plane: out[4] >>> 14 & 3 };
  });
  assert.deepEqual(got.map((g) => g.plane), [1, 2, 0]);
  assert.equal(got[0].at, got[1].at);
  assert.notEqual(got[2].at, got[0].at);
});

test('crisp leaves text, and what follows the world, in the game\'s own pixels', () => {
  const it = enlarger(0);
  assert.equal(it.choose(4, false, { crisp: true }), true);
  it.arrived(1, 34, 50, 20, 30);
  assert.equal(it.patch(draw(), 0, 1)[4] >>> 12 & 3, 2);
  assert.equal(it.patch(draw(0x40000000), 0, 1)[4] >>> 12 & 3, 0);
  it.worldDrawn();
  assert.equal(it.patch(draw(), 0, 1)[4] >>> 12 & 3, 0);
  it.frameEnded();
  assert.equal(it.patch(draw(), 0, 1)[4] >>> 12 & 3, 2);
});

test('mixed edges are for the world\'s sprites, which then take both channels', () => {
  const it = createEnlarger(device, texture(), 4, WORDS);
  it.palette(new Uint8Array(1024).fill(200));
  it.choose(4, true, { edges: true });
  it.arrived(1, 34, 50, 20, 30, new Uint8Array(20 * 30 * 2).fill(1), 0);
  const plane = (flags) => it.patch(draw(flags), 0, 1)[4] >>> 14 & 3;
  assert.equal(plane(), 1);  // no world yet, as in a menu
  it.worldDrawn();
  it.frameEnded();
  assert.equal(plane(), 3);  // enlarged again, mixed
  it.worldDrawn();
  assert.equal(plane(), 3);  // and it stays so
});

test('another size says so, the same does not', () => {
  const it = enlarger(2);
  assert.equal(it.choose(2), false);
  assert.equal(it.choose(4), true);
});
