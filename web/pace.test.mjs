import assert from 'node:assert/strict';
import test from 'node:test';
import { createRefresh } from './pace.mjs';
import { createLateness, left, motion } from './kept.mjs';

test('the refresh is the middle gap: a pause does not count', () => {
  const refresh = createRefresh();
  let now = 0; let value = null;
  for (let i = 0; i < 40; i++) { now += i % 13 === 5 ? 90 : 7; value = refresh(now); if (i < 20) assert.equal(value, null); }
  assert.equal(value, 7);
});

test('a tick\'s movement goes from all of it to none in the time to the next tick', () => {
  assert.equal(left(1000, 1000, 0), 1);
  assert.equal(left(1010, 1000, 0), 0.75);
  assert.equal(left(1040, 1000, 0), 0);
  assert.equal(left(1300, 1000, 0), 0);   // a late tick: it stands where it is, never past it
  assert.equal(left(990, 1000, 0), 1);
  assert.equal(left(1015, 1000, 5), 0.75);
});

test('quick response stands half as far behind, and never past the newest tick', () => {
  motion.quick = true;
  try {
    assert.equal(left(1000, 1000, 0), 0.5);
    assert.equal(left(1020, 1000, 0), 0.25);
    assert.equal(left(1300, 1000, 0), 0);
  } finally { motion.quick = false; }
});

test('a single slow picture is not waited for by all that follow', () => {
  const lateness = createLateness();
  let late;
  for (let i = 0; i < 40; i++) late = lateness(i === 30 ? 18 : 3);
  assert.equal(late, 3);
  for (let i = 0; i < 32; i++) late = lateness(300);
  assert.equal(late, 20);
});
