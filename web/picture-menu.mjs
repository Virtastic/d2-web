// The "Picture" dialog: the choices of picture.mjs, applied at once.
import { findAdapter } from './adapter.mjs';
import { motion } from './kept.mjs';
import { PEAKS, browserName, isPlain, readPicture, reportText, settingsFor, writePicture } from './picture.mjs';
import { LOWEST } from './quality.mjs';

// When the program was running and the first picture was up, for the report.
function startTimes(state) {
  const times = { running: null, shown: null };
  const waiting = setInterval(() => {
    if (times.running === null && state.module) times.running = performance.now();
    if (times.running !== null && state.presenter?.stats.drawn) times.shown = performance.now();
    if (times.shown !== null || state.failure) clearInterval(waiting);
  }, 250);
  return times;
}

async function report(state, choice, times) {
  const presenter = state.presenter;
  const canvas = document.getElementById('canvas');
  const card = presenter?.device?.card ?? presenter?.device?.adapterInfo ?? (await findAdapter().catch(() => null))?.info;
  const page = performance.getEntriesByType('navigation')[0];
  return reportText({
    // host.mjs names the page's folder by what is in it.
    version: /\/v\/([0-9a-f]{16})\//.exec(document.baseURI)?.[1],
    card, browser: browserName(navigator), canvas: [canvas.width, canvas.height],
    hdr: matchMedia('(dynamic-range: high)').matches, look: choice.look, quick: choice.quick,
    level: presenter?.enhancer.settings.level, lowest: LOWEST, stats: presenter?.stats, ...times,
    // Of the request made as the page was loaded: a round trip and the server's own time.
    answered: page?.transferSize ? page.responseStart - page.requestStart : null,
  });
}

// state: the page's (main.mjs), for the presenter once there is one. keep: false in a test run,
// which takes nothing kept.
export function setUpPicture(button, state, { keep }) {
  const dialog = document.getElementById('picture-dialog');
  const look = document.getElementById('picture-look');
  const crisp = document.getElementById('picture-crisp');
  const peak = document.getElementById('picture-peak');
  const peakRow = document.getElementById('picture-peak-row');
  const vision = document.getElementById('picture-vision');
  const note = document.getElementById('picture-note');
  const choice = keep ? readPicture(localStorage) : readPicture({ getItem: () => null });
  const settings = () => state.presenter?.enhancer.settings;
  const bright = matchMedia('(dynamic-range: high)');
  const text = document.getElementById('picture-report-text');
  const copy = document.getElementById('picture-copy');
  const times = startTimes(state);

  const movement = document.getElementById('picture-movement');
  function apply() {
    settings()?.choose(settingsFor(choice));
  }
  motion.quick = choice.quick;
  // The kept choice, as soon as there is something to give it to: before the game's first picture.
  if (!isPlain(choice)) {
    const waiting = setInterval(() => {
      if (state.failure) clearInterval(waiting);
      if (!settings()) return;
      clearInterval(waiting);
      apply();
    }, 50);
  }

  function show() {
    look.value = choice.look;
    // Both need the enhanced picture's sprites and colours.
    const enhanced = choice.look === 'enhanced';
    crisp.checked = choice.crisp ?? false;
    crisp.disabled = !enhanced;
    peak.value = String(choice.peak ?? PEAKS[1]);
    peak.disabled = !enhanced;
    peakRow.hidden = !bright.matches;
    vision.value = String(choice.vision);
    movement.value = choice.quick ? 'quick' : 'smooth';
  }

  function change(to) {
    Object.assign(choice, to);
    motion.quick = choice.quick;
    // Movement is the page's own: the enhancements stay as they are.
    if (!('quick' in to)) apply();
    note.textContent = writePicture(localStorage, choice) ? '' : 'This browser would not keep the choice: it holds until the page is loaded again.';
    show();
  }

  look.addEventListener('change', () => change({ look: look.value }));
  crisp.addEventListener('change', () => change({ crisp: crisp.checked }));
  peak.addEventListener('change', () => change({ peak: Number(peak.value) }));
  vision.addEventListener('change', () => change({ vision: Number(vision.value) }));
  movement.addEventListener('change', () => change({ quick: movement.value === 'quick' }));
  bright.addEventListener('change', show);
  // Shown first, and copied only when asked.
  document.getElementById('picture-report').addEventListener('click', async () => {
    text.value = await report(state, choice, times);
    text.hidden = copy.hidden = false;
    note.textContent = '';
  });
  copy.addEventListener('click', async () => {
    try {
      await navigator.clipboard.writeText(text.value);
      note.textContent = 'Copied.';
    } catch {
      text.select();
      note.textContent = 'This browser would not copy it: it is selected, to copy by hand.';
    }
  });
  // SDL listens to the whole window and takes the keys for the game: what is typed here stays here.
  for (const type of ['keydown', 'keypress', 'keyup']) dialog.addEventListener(type, (event) => event.stopPropagation());
  button.addEventListener('click', () => {
    note.textContent = '';
    text.hidden = copy.hidden = true;  // an old report is not this visit's any more
    show();
    dialog.showModal();
  });
  document.getElementById('picture-close').addEventListener('click', () => dialog.close());
  return { choice };
}
