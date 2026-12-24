// The in-game width at 600 lines (Source/Win32Posix/WideScreen.h) for a window's shape,
// and when a changed window's shape is taken.

// The width for the player's choice and the window: "fit" the window's own shape, a number that
// number; 800 to 1400, a multiple of 4.
export function widthFor(choice, width, height) {
  const asked = choice === 'fit' ? Math.round(width / height * 600) : Number(choice) || 800;
  return Math.min(1400, Math.max(800, (Number.isFinite(asked) ? asked : 800) & ~3));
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
