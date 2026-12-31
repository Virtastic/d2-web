// The colour vision filter and the settings of the last pass (enhance.mjs).
import assert from 'node:assert/strict';
import { test } from 'node:test';
import { VISION, changesPicture, named, visionValues } from './enhance.mjs';

test('grey, black and white stay as they are', () => {
  for (const rows of VISION) {
    for (const row of rows) assert.ok(Math.abs(row[0] + row[1] + row[2] - 1) < 0.001, `${row}`);
  }
});

test('the matrix is laid out by columns', () => {
  assert.deepEqual(visionValues(1).slice(0, 4), [1, 0.7332, -0.8438, 0]);
  assert.deepEqual(visionValues(0), [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0]);
});

test('off and the usual peak leave the original picture alone', () => {
  assert.equal(changesPicture(named('original')), false);
  assert.equal(changesPicture(named('original,hdr,peak=2')), true);
  assert.equal(changesPicture(named('original,vision=2')), true);
  assert.equal(named('peak=9').peak, 3);
  assert.equal(named('vision=2').vision, 2);
});
