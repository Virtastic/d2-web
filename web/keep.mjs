// "Keep the whole game in this browser": asks the thread that reads the archives (WebArchive.js) to
// fetch all that the server gives of them. Nothing of it happens on the page's thread.
//
// onProgress gets { done, total } in bytes, the last with finished: true, or { failed: why }.
// Answers with what stops it; what was fetched stays kept.
export function keepWholeGame(onProgress, channel = new BroadcastChannel('d2-keep')) {
  channel.onmessage = ({ data }) => {
    onProgress(data);
    if (data.finished || data.failed) channel.close();
  };
  channel.postMessage({ keep: true });
  return () => { channel.postMessage({ stop: true }); channel.close(); };
}

const WHY = {
  'no room': 'This browser has no room for all of it. What was fetched is kept.',
  'nothing can be kept here': 'This browser keeps nothing here, as in a private window.',
};

// What the note beside the button says of an answer.
export function keepNote({ done, total, finished, failed }) {
  if (failed) return WHY[failed] ?? 'The server stopped answering. What was fetched is kept: press again to go on.';
  if (finished) return 'All of the game’s files are kept in this browser.';
  return `${(done / 1e9).toFixed(1)} of ${(total / 1e9).toFixed(1)} GB. You can play on meanwhile.`;
}

// The button: starts it, and stops it while it runs. ready: whether the game's program runs yet.
export function setUpKeep(button, note, ready) {
  const start = button.textContent;
  let stop = null;
  const idle = () => { stop = null; button.textContent = start; };
  button.addEventListener('click', () => {
    if (stop) {
      stop();
      idle();
      note.textContent = 'Stopped. What was fetched is kept.';
      return;
    }
    if (!ready()) { note.textContent = 'The game is still loading: try again in a moment.'; return; }
    // Asks the browser not to clear it when the disk runs short; it may say no.
    navigator.storage?.persist?.().catch(() => {});
    button.textContent = 'Stop';
    note.textContent = 'Starting.';
    stop = keepWholeGame((answer) => {
      note.textContent = keepNote(answer);
      if (answer.finished || answer.failed) idle();
    });
  });
}
