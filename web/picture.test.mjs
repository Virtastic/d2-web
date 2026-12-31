import assert from 'node:assert/strict';
import test from 'node:test';
import { PRESETS, createSettings } from './enhance.mjs';
import { browserName, isPlain, readPicture, reportText, settingsFor, writePicture } from './picture.mjs';
import { createGaps } from './pace.mjs';

test('the browser is named with its major version', () => {
  assert.equal(browserName({ userAgentData: { brands: [{ brand: 'Not;A=Brand', version: '24' }, { brand: 'Chromium', version: '150' }, { brand: 'Microsoft Edge', version: '150' }] } }), 'Microsoft Edge 150');
  assert.equal(browserName({ userAgent: 'Mozilla/5.0 (X11; Linux) Gecko/20100101 Firefox/162.0' }), 'Firefox 162');
  assert.equal(browserName({ userAgent: 'Mozilla/5.0 (Macintosh) AppleWebKit/605 (KHTML, like Gecko) Version/26.1 Safari/605' }), 'Safari 26');
  assert.equal(browserName({}), 'unknown');
});

test('the report says what is known and leaves out what is not', () => {
  const bare = reportText({ browser: 'Firefox 162', canvas: [800, 600], look: 'enhanced', running: null, shown: null });
  assert.match(bare, /Graphics card: unknown/);
  assert.match(bare, /first picture after not yet/);
  assert.doesNotMatch(bare, /Quality level|New picture|Milliseconds|card time|Server/);
  const full = reportText({ version: 'abc', card: { vendor: 'v', architecture: 'a', description: 'never' }, browser: 'b', canvas: [1920, 1080],
    look: 'sharp', level: 2, lowest: 5, running: 2100, shown: 4000, answered: 23.4,
    stats: { refreshMs: 1000 / 60, moving: 1000, outrun: 10, passedOver: 40, gaps: [0, 0, 900, 0, 40, 0, 0, 1], levelChanges: 2, gpuMs: 3.21 } });
  for (const line of ['Graphics card: v, a', 'Refresh rate: 60 Hz', 'Quality level: 2 of 5 (0 is everything on), changed 2 times',
    'New picture while something moves: 95.0% of 1000 refreshes (game late 1.0%, graphics card behind 4.0%)',
    'under 9: 0, 9-13: 0, 13-18: 900', '100 and over: 1', '3.2 ms', 'after 2.1 s, first picture after 4.0 s', '23 ms']) assert.ok(full.includes(line), line);
  assert.doesNotMatch(full, /never|http|localhost/);
});

test('the gaps are from one new picture to the next, while something moves', () => {
  const counts = new Array(8).fill(0);
  const gaps = createGaps(counts);
  let now = 0; let pictures = 0;
  const refresh = (ms, moves, drawn) => { now += ms; gaps(now, moves, pictures); if (drawn) pictures++; };
  for (let i = 0; i < 11; i++) refresh(16.7, true, true);  // ten gaps of one refresh
  refresh(16.7, true, false);                              // one missed
  refresh(16.7, true, true);
  refresh(16.7, true, true);
  assert.deepEqual(counts, [0, 0, 10, 0, 1, 0, 0, 0]);
  refresh(16.7, false, false);                             // still: no gap across it
  assert.deepEqual(counts, [0, 0, 11, 0, 1, 0, 0, 0]);  // the last one, seen at the still refresh
  refresh(500, true, true);
  refresh(16.7, true, false);
  assert.deepEqual(counts, [0, 0, 11, 0, 1, 0, 0, 0]);
});

function storage(kept = {}) {
  return { kept, getItem: (k) => kept[k] ?? null, setItem: (k, v) => { kept[k] = v; } };
}
const chosenWith = (choice) => { const s = createSettings(); s.choose(settingsFor(choice)); return s.chosen; };

test('who has chosen nothing has the enhanced picture, whatever an earlier page kept', () => {
  const choice = readPicture(storage({ d2enhance: '{"colour":false}' }));
  assert.ok(isPlain(choice));
  assert.deepEqual(chosenWith(choice), PRESETS.enhanced);
  assert.deepEqual(readPicture(storage({ d2picture: 'not json' })), choice);
  assert.deepEqual(readPicture(storage({ d2picture: '{"look":"crt","vision":9,"peak":7,"crisp":"yes"}' })), choice);
});

test('the choices are kept and read again, and only the ones made', () => {
  const s = storage();
  writePicture(s, { look: 'sharp', crisp: null, peak: null, vision: 2 });
  assert.deepEqual(JSON.parse(s.kept.d2picture), { look: 'sharp', vision: 2 });
  assert.deepEqual(readPicture(s), { look: 'sharp', crisp: null, peak: null, vision: 2, quick: false });
  writePicture(s, { ...readPicture(s), quick: true });
  assert.equal(readPicture(s).quick, true);
  assert.equal(writePicture({ setItem: () => { throw new Error('full'); } }, readPicture(s)), false);
});

test('each look is its preset with the choices over it', () => {
  const none = { crisp: null, peak: null, vision: 0 };
  assert.deepEqual(chosenWith({ ...none, look: 'original' }), PRESETS.original);
  assert.deepEqual(chosenWith({ ...none, look: 'sharp' }), PRESETS.sharp);
  const v = chosenWith({ look: 'enhanced', crisp: true, peak: 2, vision: 1 });
  assert.deepEqual(v, { ...PRESETS.enhanced, crisp: true, peak: 2, vision: 1 });
});
