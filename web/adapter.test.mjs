import assert from 'node:assert/strict';
import test from 'node:test';
import { findAdapter } from './adapter.mjs';

const card = { info: { vendor: 'a card' } };
const answers = (list) => { let asked = 0; return { requestAdapter: async () => list[asked++] ?? null, asked: () => asked }; };
const waits = [];
const wait = async (ms) => { waits.push(ms); };

test('an adapter that comes at the second ask is found', async () => {
  const gpu = answers([null, card]);
  assert.equal(await findAdapter(gpu, wait), card);
  assert.equal(gpu.asked(), 2);
});

test('one that is there is asked for once, and nothing is waited for', async () => {
  waits.length = 0;
  const gpu = answers([card]);
  assert.equal(await findAdapter(gpu, wait), card);
  assert.equal(gpu.asked(), 1);
  assert.deepEqual(waits, []);
});

test('none at all is given up on in under four seconds', async () => {
  waits.length = 0;
  assert.equal(await findAdapter(answers([]), wait), null);
  assert.ok(waits.reduce((a, b) => a + b, 0) < 4000);
  assert.equal(await findAdapter(null, wait), null);
});
