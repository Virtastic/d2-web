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
