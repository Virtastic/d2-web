// How long from one new picture to the next while something moves, counted by length for the page's
// report: under GAP_EDGES[0] ms, from it to under the next, and so on, and the longest ones last.
export const GAP_EDGES = [9, 13, 18, 25, 34, 50, 100];
const PAUSE_MS = 1000;  // a hidden tab or a video, not a gap

// Fed at every refresh with the number of pictures drawn so far; counts is added to.
export function createGaps(counts) {
  let drawn = null; let before = null; let last = null;
  return (now, moves, pictures) => {
    // A picture drawn since the refresh before was drawn at that one.
    if (drawn !== null && pictures !== drawn) {
      if (last !== null && before - last < PAUSE_MS) {
        const at = GAP_EDGES.findIndex((edge) => before - last < edge);
        counts[at < 0 ? GAP_EDGES.length : at]++;
      }
      last = before;
    }
    if (!moves) last = null;
    drawn = pictures;
    before = now;
  };
}

// The display's refresh, from the times requestAnimationFrame gives: the middle one of the last gaps,
// so that a missed refresh or a pause does not count. Null until there are enough.
export function createRefresh() {
  const gaps = [];
  let before = null;
  let value = null;
  return (now) => {
    if (before !== null && now > before) {
      gaps.push(now - before);
      if (gaps.length > 60) gaps.shift();
      if (gaps.length >= 20) value = gaps.slice().sort((a, b) => a - b)[gaps.length >> 1];
    }
    before = now;
    return value;
  };
}
