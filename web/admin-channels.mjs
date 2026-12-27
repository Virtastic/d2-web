// The admin page's chat channels. The realm does it all (AdminChannels.cpp); this passes the
// questions on, and keeps what is no channel or account from it.
import { askRealm, oneByte } from './realm-admin.mjs';

const NAME = 31;                   // letters of a channel's name (Channels.h)
const MINUTES = 30 * 24 * 60;      // the longest silence

export function channelsPart({ control, realm }) {
  if (!control) return { state: () => ({ chat: false }) };
  const of = (name) => String(name ?? '');
  const bad = (error) => [400, { error }];
  // A channel somebody typed on the page.
  const channel = (value, then) => {
    const name = of(value).trim();
    if (!name || name.length > NAME) return bad(`A channel’s name has 1 to ${NAME} letters.`);
    // eslint-disable-next-line no-control-regex
    if (!oneByte(name) || /[\x00-\x1f\x7f]/.test(name)) return bad('The game’s font lacks some of these letters. It has those of Western European languages, and no emoji or curly quotes.');
    return then(name);
  };

  return {
    state: () => ({ chat: true }),
    posts: {
      // Asked every few seconds while it is looked at: a realm that is away is an answer.
      channels: { role: 'helper', async act() { try { return [200, await askRealm(control, 'channels')]; } catch { return [200, { away: true }]; } } },
      'channel-move': { role: 'helper', act: ({ name, to }) => channel(to, (c) => realm('channel-move', of(name), c)),
        record: ({ name, to }) => `moved ${name} to the channel ${to}` },
      'channel-throw': { role: 'helper', act: ({ name }) => realm('channel-throw', of(name)), record: ({ name }) => `threw ${name} out of their channel` },
      'channel-unban': { role: 'helper', act: ({ channel: c, name }) => channel(c, (x) => realm('channel-unban', x, of(name))),
        record: ({ channel: c, name }) => `let ${name} back into the channel ${c}` },
      'channel-close': { act: ({ channel: c }) => channel(c, (x) => realm('channel-close', x)), record: ({ channel: c }) => `closed the channel ${c}` },
      'channel-open': { act: ({ channel: c }) => channel(c, (x) => realm('channel-open', x)), record: ({ channel: c }) => `opened the channel ${c}` },
      'channel-arrival': { act: ({ channel: c }) => channel(c, (x) => realm('channel-arrival', x)), record: ({ channel: c }) => `made people arrive in the channel ${c}` },
      silence: { role: 'helper',
        act({ name, minutes }) {
          const n = Number(minutes);
          if (!Number.isInteger(n) || n < 0 || n > MINUTES) return bad('A silence lasts a whole number of minutes, at most 43200 (30 days).');
          return realm('silence', of(name), n);
        },
        record: ({ name, minutes }) => (Number(minutes) ? `silenced ${name} for ${Number(minutes)} minutes` : `ended the silence of ${name}`) },
      'chat-helper': { act: ({ name, on }) => realm('chat-helper', of(name), on ? 1 : 0),
        record: ({ name, on }) => (on ? `made ${name} a chat helper` : `${name} is no longer a chat helper`) },
    },
  };
}
