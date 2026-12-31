// The button that keeps the whole game in the browser (keep.mjs), with the reader played by the test.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { once } from 'node:events';
import { keepNote, setUpKeep } from './keep.mjs';

function button() {
  const it = new EventTarget();
  it.textContent = 'Keep the whole game here';
  it.click = () => it.dispatchEvent(new Event('click'));
  return it;
}

test('the note says how far it is, that it is done, and why it is not', () => {
  assert.equal(keepNote({ done: 512e6, total: 2009e6 }), '0.5 of 2.0 GB. You can play on meanwhile.');
  assert.match(keepNote({ done: 2009e6, total: 2009e6, finished: true }), /^All of/);
  assert.match(keepNote({ failed: 'no room' }), /no room/);
  assert.match(keepNote({ failed: 'short' }), /press again/);
});

test('nothing is asked for until the game runs, then a press starts it and another stops it', async (t) => {
  const reader = new BroadcastChannel('d2-keep');
  t.after(() => reader.close());
  const asked = [];
  reader.onmessage = ({ data }) => asked.push(data);
  const it = button(); const note = { textContent: '' };
  let running = false;
  setUpKeep(it, note, () => running);

  it.click();
  assert.match(note.textContent, /still loading/);
  running = true;
  it.click();
  assert.equal(it.textContent, 'Stop');
  while (asked.length < 1) await once(reader, 'message');
  it.click();
  assert.equal(it.textContent, 'Keep the whole game here');
  while (asked.length < 2) await once(reader, 'message');
  assert.deepEqual(asked, [{ keep: true }, { stop: true }]);
});

test('when all is kept the button is as before', async (t) => {
  const reader = new BroadcastChannel('d2-keep');
  t.after(() => reader.close());
  const it = button(); const note = { textContent: '' };
  setUpKeep(it, note, () => true);
  const asked = once(reader, 'message');
  it.click();
  await asked;
  reader.postMessage({ done: 5, total: 5, finished: true });
  while (it.textContent === 'Stop') await new Promise((ok) => { setTimeout(ok, 5); });
  assert.match(note.textContent, /^All of/);
});
