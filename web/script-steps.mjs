// Whether a run got to the end of its script (Win32Posix/UserScript.cpp), from the script and the
// page's log. A run cut short by --secs is not a pass, however clean it was up to there.

// Steps that take a moment and are over. Any other verb waits for the game, and a last step that
// waits says nothing of how it ended: such a script needs "end", "exit" or "quit" after it.
const momentary = new Set(['move', 'down', 'up', 'click', 'key', 'type', 'shot', 'state', 'mark', 'timeout', 'look', 'items', 'presets']);

// Null when the script was gone through, else what it was at.
export function cutShort(script, log) {
  const steps = script.split('\n').map((l) => /^\s*\d+\s+(\S+)/.exec(l)?.[1]).filter(Boolean);
  if (!steps.length || log.some((l) => /script: END|script \d+ ms: (exit|quit)/.test(l))) return null;
  const done = log.map((l) => /script \d+ ms: (.*)/.exec(l)?.[1]).filter((l) => l !== undefined);
  if (done.length >= steps.length && momentary.has(steps.at(-1))) return null;
  return `The run ended before its script: step ${done.length} of ${steps.length}, ${done.at(-1)?.trim() ?? 'none begun'}`;
}
