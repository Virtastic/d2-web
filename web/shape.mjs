// The in-game width (Source/Win32Posix/WideScreen.h) for a window's shape and the number of lines,
// and when a changed window's shape is taken.

// The lines a player may choose: 600, the original's, unless one of the others is asked for.
export const HEIGHTS = [600, 720];
export function heightFor(choice) {
  return HEIGHTS.includes(Number(choice)) ? Number(choice) : 600;
}

// The width for the player's choice and the window: "fit" the window's own shape, a number that
// number at 600 lines and as much wider at more; 800 to 1400 at 600 lines and to 1232 above, a
// multiple of 4. A wider or higher view would show beyond the rooms that are loaded (WideScreen.h).
export function widthFor(choice, width, height, lines = 600) {
  const asked = choice === 'fit' ? Math.round(width / height * lines) : Math.round((Number(choice) || 800) * lines / 600);
  const most = lines > 600 ? 1232 : 1400;
  return Math.min(most, Math.max(800, (Number.isFinite(asked) ? asked : 800) & ~3));
}

// Where a frame goes on the canvas. The game fits its picture into the middle of the canvas as that was
// when it drew (UserWindow.cpp's ClientFitPixels); a frame that still stands when the canvas has
// another size, as the loading picture does, is fitted into the new one. No size: the whole canvas.
export function placed(x, y, w, h, width, height) {
  if (w <= 0 || h <= 0) return [0, 0, width, height];
  if (Math.abs(2 * x + w - width) <= 1 && Math.abs(2 * y + h - height) <= 1) return [x, y, w, h];
  const times = Math.min(width / w, height / h);
  const [nw, nh] = [Math.round(w * times), Math.round(h * times)];
  return [(width - nw) >> 1, (height - nh) >> 1, nw, nh];
}

// "changed" is told of every change; "still" is called once none has come for that long.
export function settle(still, ms = 250, clock = globalThis) {
  let timer = null;
  return function changed() {
    if (timer !== null) clock.clearTimeout(timer);
    timer = clock.setTimeout(() => { timer = null; still(); }, ms);
  };
}
