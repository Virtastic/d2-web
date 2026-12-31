// Automatic quality: the picture's enhancements, less of them while the graphics card cannot keep up,
// and all of them again when it can. What costs the most for the least to see goes first. The
// choices themselves are kept as they are (enhance.mjs, createSettings).

const STEPS = [
  (v) => ({ detail: Math.min(v.detail, 2), over: false }),
  () => ({ relief: false, contact: false, fires: false }),
  () => ({ shadows: false, bloom: 0, halo: false, air: 0, water: false }),
  () => ({ detail: 1, sprites: false, edges: false }),
  () => ({ colour: false, hdr: false, upscale: false, sharpen: 0, crt: false }),
];
export const LOWEST = STEPS.length;

// Scene pixels to a game pixel for the choices v, where the canvas shows a game pixel on `shown` of its own.
export function detailFor(v, shown) {
  if (!v.fit) return v.detail;
  return v.over && shown < 1.5 ? 2 : Math.min(Math.max(shown, 1), v.detail);
}

// The choices with the first `level` steps taken.
export function lessened(v, level) {
  let out = v;
  for (const step of STEPS.slice(0, level)) out = { ...out, ...step(out) };
  return out;
}

// The next level down (1) or up (-1) at which the picture is another; the same one if there is none.
function next(v, level, way) {
  const now = JSON.stringify(lessened(v, level));
  for (let l = level + way; l >= 0 && l <= LOWEST; l += way) {
    if (JSON.stringify(lessened(v, l)) === now) continue;
    // Up to the least level that gives that picture.
    while (l > 0 && JSON.stringify(lessened(v, l - 1)) === JSON.stringify(lessened(v, l))) l--;
    return l;
  }
  return level;
}

const WINDOW_MS = 2000;      // what one judgement is made over
const SETTLE_MS = 1500;      // after a change, for new textures and pipelines
const RAISE_AFTER_MS = 20000;
const LONGEST_MS = 600000;   // between two tries at a level that was too much

// A picture missed now and then is seen as a stutter long before the rate is low. One bad moment is
// none (new textures, a new area): it is a stutter when most of the last judgements had some.
const STUTTER = 0.012;       // of the refreshes: from about two in a judgement
const JUDGED = 5; const UNEVEN = 4;
const STUTTER_LOWEST = 3;    // the detail and the colours are not given up for it
const STUTTER_RAISE_AFTER_MS = 120000;

// For the next visit: the level most of the last judgements were made at, once there are enough, so
// that a short busy time teaches nothing. A card between two levels goes back and forth and holds
// neither for long, and it is a try upward that does not last which is outnumbered.
const LEARNED_FROM = 15;  // judgements: half a minute with something on the move
const LEARNED_OF = 45;
const KEPT_KEY = 'd2quality';
const KEPT_MOST = 8;  // canvas sizes and looks

// The levels kept in the browser, for one graphics card: another one starts anew.
export function levelMemory(storage, card) {
  const read = () => {
    try {
      const kept = JSON.parse(storage.getItem(KEPT_KEY));
      if (kept?.card === card()) return new Map(kept.levels);
    } catch { /* none, or not ours */ }
    return new Map();
  };
  return {
    get(key) {
      const level = read().get(key);
      return Number.isInteger(level) && level > 0 && level <= LOWEST ? level : 0;
    },
    set(key, level) {
      const levels = read();
      if ((levels.get(key) ?? 0) === level) return;
      levels.delete(key);
      if (level) levels.set(key, level);
      try {
        storage.setItem(KEPT_KEY, JSON.stringify({ card: card(), levels: [...levels].slice(-KEPT_MOST) }));
      } catch { /* it is learned again next time */ }
    },
  };
}

// Fed at every refresh: whether something on the screen moves, and whether the GPU was too far behind
// for a new picture. Gives the level to use. memory: levelMemory's, or none.
export function createGovernor(memory = null) {
  let level = 0;
  let from = null; let last = null; let moving = 0; let passed = 0;
  let good = 0; let quiet = 0;
  let raised = null;            // when the last step up was
  let patience = RAISE_AFTER_MS;
  let judged = [];              // the last judgements at this level: the share missed, and if it is a stutter
  let before = null;            // the level the first step down for a stutter was taken from, and its share
  let bearUntil = 0;            // there is no more to gain for a stutter
  let size = null; let recent = [];  // what the level is kept under, and those of the last judgements
  // The most common of them; of two as common, the one that gives up more.
  const usual = () => recent.reduce((best, l) => {
    const by = recent.filter((r) => r === l).length - recent.filter((r) => r === best).length;
    return by > 0 || (by === 0 && l > best) ? l : best;
  });
  const restart = (now) => { from = now; moving = 0; passed = 0; };
  const change = (to, now) => { level = to; good = 0; judged = []; quiet = now + SETTLE_MS; };
  const share = () => judged.reduce((sum, j) => sum + j.share, 0) / judged.length;
  function lower(to, now) {
    // It was tried too soon: longer until the next time.
    if (raised !== null && now - raised < 15000) patience = Math.min(patience * 3, LONGEST_MS);
    raised = null;
    change(to, now);
  }
  function stutters(v, now) {
    const to = next(v, level, 1);
    if (to !== level && to <= STUTTER_LOWEST) {
      before ??= { level, share: share() };
      lower(to, now);
      // Every try would be a stutter again.
      patience = Math.max(patience, STUTTER_RAISE_AFTER_MS);
    } else {
      bearUntil = now + LONGEST_MS;
      // No better for it: it is not the enhancements that stutter, and they come back.
      if (before && share() > 0.6 * before.share) change(before.level, now);
      before = null;
    }
  }
  return {
    get level() { return level; },
    // Another choice, or another size of the picture (key): judged anew, from the level kept for it.
    reset(key = null) {
      size = key;
      level = key === null ? 0 : memory?.get(key) ?? 0;
      from = last = raised = before = null; good = bearUntil = 0; judged = []; recent = []; patience = RAISE_AFTER_MS;
    },
    feed({ now, refreshMs, moves, passedOver }, v) {
      // A hidden tab has no refreshes: what is between two of them far apart is no measure.
      if (from === null || now - last > 250) { restart(now); quiet = Math.max(quiet, now + SETTLE_MS); }
      last = now;
      if (now < quiet) { restart(now); return level; }
      if (moves) { moving++; if (passedOver) passed++; }
      if (now - from < WINDOW_MS) return level;
      const enough = moving >= 30;
      // Sixty a second is what is asked of any display; a faster one gets what the card has over.
      const rate = enough ? (1 - passed / moving) * 1000 / refreshMs : null;
      const wanted = Math.min(60, 1000 / refreshMs);
      const spent = now - from; const missed = passed;
      restart(now);
      if (!enough) return level;
      recent.push(level);
      if (recent.length > LEARNED_OF) recent.shift();
      if (recent.length >= LEARNED_FROM && size !== null) memory?.set(size, usual());
      if (rate < 0.85 * wanted) {
        good = 0; before = null;  // more than a stutter
        const to = next(v, level, 1);
        if (to !== level) lower(to, now);
        return level;
      }
      judged.push({ share: 1 - rate / wanted, uneven: missed > 1 && rate < (1 - STUTTER) * wanted });
      if (judged.length > JUDGED) judged.shift();
      if (now >= bearUntil && judged.filter((j) => j.uneven).length >= UNEVEN) {
        stutters(v, now);
      } else if (rate > 0.97 * wanted) {
        good += spent;
        if (level > 0 && good >= patience) {
          change(next(v, level, -1), now);
          raised = now; before = null; bearUntil = 0;
        }
      }
      return level;
    },
  };
}
