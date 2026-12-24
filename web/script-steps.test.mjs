import { test } from 'node:test';
import assert from 'node:assert/strict';
import { cutShort } from './script-steps.mjs';

const line = (ms, rest) => `Win32Posix: script ${ms} ms: ${rest}`;

test('a script that reached "end" or "exit" was gone through', () => {
  assert.equal(cutShort('100 travel 2\n200 end\n300 exit 0\n', [line(100, 'travel 2'), 'script: END']), null);
  assert.equal(cutShort('100 travel 2\n300 exit 0\n', [line(100, 'travel 2'), line(300, 'exit 0')]), null);
});

test('a script whose last step is over at once needs no "end"', () => {
  assert.equal(cutShort('# menu\n100 key Escape\n\n200 shot /shots/a.bmp\n', [line(100, 'key Escape'), line(201, 'shot /shots/a.bmp')]), null);
});

test('time that ran out in the middle of a script is a failure', () => {
  assert.match(cutShort('100 kill level 3\n200 travel 8\n300 end\n', [line(100, 'kill level 3')]), /step 1 of 3, kill level 3/);
  assert.match(cutShort('100 shot /shots/a.bmp\n', []), /step 0 of 1, none begun/);
});

test('a last step that waits for the game and has no "end" after it is a failure', () => {
  assert.match(cutShort('100 mark\n200 kill 25\n', [line(100, 'mark'), line(200, 'kill 25')]), /step 2 of 2, kill 25/);
});
