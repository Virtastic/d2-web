import assert from 'node:assert/strict';
import test from 'node:test';
import { PRESETS, createSettings, named } from './enhance.mjs';
import { LOWEST, createGovernor, detailFor, lessened, levelMemory } from './quality.mjs';

function store() {
  const kept = {};
  return { kept, getItem: (k) => kept[k] ?? null, setItem: (k, v) => { kept[k] = v; } };
}
const card = (name, storage) => levelMemory(storage, () => name);

test('a level that has held is where the next visit starts, and higher is tried from there', () => {
  const storage = store();
  const slow = (level) => (level < 3 ? 0.5 : 0.02);  // at 3 it keeps up, with nothing over
  const first = createGovernor(card('a', storage));
  first.reset('1920x1080');
  run(first, { now: 1000 }, 120, slow);  // past the first try upward, which fails
  assert.equal(first.level, 3);
  const again = createGovernor(card('a', storage));
  again.reset('1920x1080');
  assert.equal(again.level, 3);
  again.reset('2560x1440');
  assert.equal(again.level, 0);  // another size is learned by itself
  const other = createGovernor(card('b', storage));
  other.reset('1920x1080');
  assert.equal(other.level, 0);  // and another card
  again.reset('1920x1080');
  run(again, { now: 1000 }, 120, () => 0);
  assert.equal(again.level, 0);
  assert.equal(card('a', storage).get('1920x1080'), 0);  // and that is kept
});

test('a level learned in a short busy time is not kept', () => {
  const storage = store();
  const governor = createGovernor(card('a', storage));
  governor.reset('s');
  const state = { now: 1000 };
  run(governor, state, 12, () => 0.5);
  assert.ok(governor.level > 0);
  run(governor, state, 60, () => 1, { moves: false });  // then it stands still
  assert.equal(card('a', storage).get('s'), 0);
});

test('a card between two levels, which holds neither for long, is learned too', () => {
  const storage = store();
  const governor = createGovernor(card('a', storage));
  governor.reset('s');
  // Too slow above 4; at 4 all is well, so 3 is tried every twenty seconds and fails.
  run(governor, { now: 1000 }, 150, (level) => (level < 4 ? 0.5 : 0));
  assert.equal(card('a', storage).get('s'), 4);
});

test('what is kept may be nonsense, full or refused', () => {
  const memory = card('a', { getItem: () => '{"card":"a","levels":[["s",99]]}', setItem: () => { throw new Error('full'); } });
  assert.equal(memory.get('s'), 0);
  memory.set('s', 2);
  assert.equal(card('a', { getItem: () => 'x' }).get('s'), 0);
  const storage = store();
  const many = card('a', storage);
  for (let i = 0; i < 12; i++) many.set(`s${i}`, 1);
  assert.equal(JSON.parse(storage.kept.d2quality).levels.length, 8);
  assert.equal(many.get('s11'), 1);
});

const V = PRESETS.enhanced;
// Runs the governor for some seconds on a card that misses this share of the refreshes at a level.
function run(governor, state, seconds, missed, { v = V, refreshMs = 1000 / 60, moves = true } = {}) {
  const levels = new Set();
  for (const end = state.now + seconds * 1000; state.now < end;) {
    state.now += refreshMs;
    state.owed = (state.owed ?? 0) + missed(governor.level);
    const passedOver = state.owed >= 1;
    if (passedOver) state.owed--;
    levels.add(governor.feed({ now: state.now, refreshMs, moves, passedOver }, v));
  }
  return levels;
}

test('each step gives something up, and the last leaves the game\'s own picture', () => {
  assert.deepEqual(lessened(V, 0), V);
  const lowest = lessened(V, LOWEST);
  assert.equal(lowest.colour, false);
  assert.equal(lowest.detail, 1);
  assert.equal(lowest.light, V.light);      // the game's own
  assert.equal(lowest.contrast, V.contrast);  // costs nothing
});

test('the scene has the pixels it is shown with, twice the game\'s on a small canvas while the card has time', () => {
  const at = (shown, level = 0) => detailFor(lessened(V, level), shown);
  assert.deepEqual([1.2, 1.8, 2.4, 3.6, 5].map((shown) => at(shown)), [2, 1.8, 2.4, 3.6, 4]);
  assert.deepEqual([0.8, 1.2, 1.8, 2.4].map((shown) => at(shown, 1)), [1, 1.2, 1.8, 2]);
  assert.equal(at(2.4, 4), 1);
  assert.equal(detailFor(named('enhanced,x3'), 1.8), 3);  // a test has what it asks for
});

test('a card that keeps up is left alone', () => {
  const governor = createGovernor();
  assert.deepEqual([...run(governor, { now: 1000 }, 60, () => 0.005)], [0]);
});

test('a light stutter that goes on is lessened too, as far as it takes', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  run(governor, state, 30, (level) => (level < 3 ? 0.03 : 0));
  assert.equal(governor.level, 3);
});

test('what helps against a stutter is kept, also where some of it stays', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  run(governor, state, 45, (level) => [0.12, 0.12, 0.08, 0.04][level]);
  assert.equal(governor.level, 3);
});

test('after a stutter it is seldom tried again, and all of it is back when the card has time', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  const slow = (level) => (level < 2 ? 0.03 : 0);
  run(governor, state, 30, slow);  // two steps down
  assert.equal(governor.level, 2);
  assert.deepEqual([...run(governor, state, 85, slow)], [2]);
  let changes = 0; let before = governor.level;
  for (let i = 0; i < 900; i++) { run(governor, state, 1, slow); if (governor.level !== before) { changes++; before = governor.level; } }
  assert.ok(changes > 0 && changes <= 6, `${changes} changes in fifteen minutes`);
  run(governor, state, 1300, () => 0);  // a try for each of the two steps
  assert.equal(governor.level, 0);
});

test('a bad moment is no stutter', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  for (let i = 0; i < 6; i++) {
    assert.deepEqual([...run(governor, state, 3, () => 0.08)], [0]);
    assert.deepEqual([...run(governor, state, 9, () => 0)], [0]);
  }
});

test('a stutter that is not the enhancements\' costs none of them, and the detail and colours stay', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  const seen = run(governor, state, 60, () => 0.05);
  assert.ok(Math.max(...seen) <= 3, `${[...seen]}`);
  assert.equal(governor.level, 0);
  assert.deepEqual([...run(governor, state, 300, () => 0.05)], [0]);
  // A card that falls far behind is still helped.
  run(governor, state, 25, (level) => (level < 4 ? 0.5 : 0));
  assert.equal(governor.level, 4);
});

test('a slow card goes down to where it keeps up, and stays', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  run(governor, state, 25, (level) => (level < 3 ? 0.5 : 0));
  assert.equal(governor.level, 3);
});

test('it is tried again, less and less often where that fails', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  const slow = (level) => (level < 3 ? 0.5 : 0);
  run(governor, state, 20, slow);
  let changes = 0; let before = governor.level;
  for (let i = 0; i < 600; i++) { run(governor, state, 1, slow); if (governor.level !== before) { changes++; before = governor.level; } }
  assert.ok(changes > 0 && changes <= 10, `${changes} changes in ten minutes`);
});

test('all of it is back when the card has time again', () => {
  const governor = createGovernor(); const state = { now: 1000 };
  run(governor, state, 40, () => 0.5);
  assert.equal(governor.level, LOWEST);
  run(governor, state, 200, () => 0);
  assert.equal(governor.level, 0);
});

test('a fast display is not held to its own rate', () => {
  const governor = createGovernor();
  run(governor, { now: 1000 }, 30, () => 0.5, { refreshMs: 1000 / 144 });
  assert.equal(governor.level, 0);  // 72 a second
});

test('a player has the enhanced picture, whatever an earlier page kept, and a test what it asks for', () => {
  assert.deepEqual(createSettings().chosen, PRESETS.enhanced);
  assert.equal(createSettings().chosen.auto, true);
  assert.equal(createSettings().chosen.air, 0);
  assert.deepEqual(createSettings('original').chosen, { ...PRESETS.original, auto: false });
});

test('a still picture is no measure', () => {
  const governor = createGovernor();
  run(governor, { now: 1000 }, 30, () => 1, { moves: false });
  assert.equal(governor.level, 0);
});
