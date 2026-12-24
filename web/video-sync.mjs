// The page's meter for a video, and how far its picture is from its sound: each time the GPU
// finishes drawing a video picture, the picture's time in the video against the time of the sound
// being heard. Positive: the picture is ahead. The worst of each tenth of every video is kept.
//
// The game shows each picture when its sound is due, but the page puts it on the screen some time
// after that, a time only the page can measure. setLead tells the game to show them that much early.
//
// stamp is the game's (WebHost.h, WebHost_VideoSend): { the picture's time plus one, the video's
// length, its number among the pictures sent, when it was sent in tenths of a millisecond }. Beside
// the sync, each video gets: sent and onPage (pictures), late (more than 100 ms behind the sound,
// shown or not), skipped (of those, the ones not shown: the page went on to a newer picture),
// latestMs (the most any shown was), holdMs (the longest one picture stayed up), and the time from
// the game sending a picture to the GPU being done with it (sendMs, sendMaxMs). sent less onPage
// less skipped is what was lost without the page knowing.
//
// The function returned takes a picture that is on the page. tooLate(stamp) says whether one not yet
// shown is past showing, and skip(stamp) counts one passed over.
export const LATE_MS = 100;

export function createVideoSync(videos, heardMs, setLead, now = () => performance.timeOrigin + performance.now()) {
  let last = null; let lead = 0; let offs = null; let sends = null; let shownAt = 0;
  // The record of the video this picture is of, begun if it is a new one.
  function video(pictureMs, lengthMs) {
    if (!last || last.lengthMs !== lengthMs || pictureMs < last.atMs) {
      last = { lengthMs, atMs: 0, sent: 0, onPage: 0, late: 0, skipped: 0, latestMs: 0, holdMs: 0, sendMs: 0, sendMaxMs: 0,
        shown: 0, worstMs: 0, tenths: Array(10).fill(null), medians: Array(10).fill(null) };
      offs = Array.from({ length: 10 }, () => []);
      sends = [];
      shownAt = 0;
      videos.push(last);
    }
    return last;
  }

  const onPage = ([picture, lengthMs, number, sentAt]) => {
    const pictureMs = picture - 1;
    const heard = heardMs();
    // A frame that finishes after its video has closed meets the next one's sound.
    if (pictureMs < 0 || heard === null || !lengthMs || pictureMs - heard > 2000) return;
    const at = now();
    video(pictureMs, lengthMs).atMs = pictureMs;
    last.sent = Math.max(last.sent, number);
    last.onPage++;
    const send = ((Math.floor(at * 10) % 2 ** 32 - sentAt) >>> 0) / 10;
    sends.push(send);
    // The median is over a window: sorting every send of a long video at each picture is wasted.
    if (sends.length > 600) sends.shift();
    if (last.onPage % 24 === 1) last.sendMs = Math.round([...sends].sort((a, b) => a - b)[sends.length >> 1]);
    last.sendMaxMs = Math.max(last.sendMaxMs, Math.round(send));
    if (shownAt) last.holdMs = Math.max(last.holdMs, Math.round(at - shownAt));
    shownAt = at;
    // Until the first sound has reached the ear there is nothing to be apart from.
    if (heard <= 0) return;
    last.shown++;
    const off = Math.round(pictureMs - heard);
    if (-off > LATE_MS) last.late++;
    last.latestMs = Math.max(last.latestMs, -off);
    lead = Math.max(0, Math.min(1000, lead + 0.1 * -off));
    setLead(lead);
    last.leadMs = Math.round(lead);
    const tenth = Math.min(9, Math.floor(10 * pictureMs / lengthMs));
    if (last.tenths[tenth] === null || Math.abs(off) > Math.abs(last.tenths[tenth])) last.tenths[tenth] = off;
    if (Math.abs(off) > Math.abs(last.worstMs)) last.worstMs = off;
    offs[tenth].push(off);
    last.medians[tenth] = [...offs[tenth]].sort((a, b) => a - b)[offs[tenth].length >> 1];
  };

  onPage.tooLate = ([picture]) => {
    const heard = heardMs();
    return heard !== null && heard > 0 && heard - (picture - 1) > LATE_MS;
  };
  onPage.skip = ([picture, lengthMs, number]) => {
    if (picture < 1 || !lengthMs) return;
    const of = video(picture - 1, lengthMs);
    of.sent = Math.max(of.sent, number);
    of.skipped++;
    of.late++;
  };
  return onPage;
}
