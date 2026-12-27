// The admin page's hold on the Battle.net realm: who is online, the accounts and the news. The
// realm does it all; this passes the questions on (realm-admin.mjs).
import { askRealm, oneByte } from './realm-admin.mjs';

const NEWS = 500;  // letters: the realm's limit (Admin.cpp)
const MESSAGE = 200;  // letters (AdminPlayers.cpp)
const FONT = 'The game’s font lacks some of these letters. It has those of Western European languages, and no emoji or curly quotes.';
const sleep = (ms) => new Promise((go) => { setTimeout(go, ms); });

export function realmPart({ control, realm }) {
  if (!control) return { state: () => ({ players: false }) };
  const of = (name) => String(name ?? '');
  // A character in a game is stored as it leaves, a moment after it is told to: asked again until then.
  async function whenFree(still, ...words) {
    for (let i = 0; ; i++) {
      const [code, said] = await realm(...words);
      if (!said.busy) return [code, said];
      if (i === 20) return [409, { error: still }];
      await sleep(250);
    }
  }
  const whom = ({ account, name }) => (name ? `the character ${name} of ${account}` : `the account ${account}`);

  return {
    state: () => ({ players: true }),
    posts: {
      // The page asks for this every few seconds: a realm that is away is an answer, not an error.
      online: { role: 'helper', async act() { try { return [200, await askRealm(control, 'state')]; } catch { return [200, { away: true }]; } } },
      accounts: { role: 'helper',
        act: ({ from, query, banned }) => realm('accounts', Math.max(0, Math.trunc(Number(from)) || 0), of(query).slice(0, 32), banned ? 1 : 0) },
      kick: { role: 'helper', act: ({ name }) => realm('kick', of(name)), record: ({ name }) => `kicked ${name}` },
      ban: { role: 'helper',
        act({ name, address, minutes, reason }) {
          if (!oneByte(of(reason))) return [400, { error: 'The game’s font lacks some letters of the reason: no emoji or curly quotes.' }];
          const lasts = Math.max(0, Math.trunc(Number(minutes)) || 0);
          const why = of(reason).trim();
          return realm('ban', of(name), address ? 1 : 0, ...(lasts || why ? [lasts, why] : []));
        },
        record: ({ name, minutes }, { address }) => `banned ${name}${address ? ' and their address' : ''}${minutes > 0 ? ` for ${Math.trunc(minutes)} minutes` : ''}` },
      unban: { role: 'helper', act: ({ name }) => realm('unban', of(name)), record: ({ name }) => `ended the ban of ${name}` },
      reset: { role: 'helper', act: ({ name }) => realm('reset', of(name)), record: ({ name }) => `made a password code for ${name}` },
      delete: { again: true,
        act: ({ name }) => whenFree('A character of this account is still leaving its game. Try again in a moment.', 'delete', of(name)),
        record: ({ name }) => `deleted the account ${name}` },
      character: { role: 'helper', act: ({ name, character }) => realm('character', of(name), of(character)) },
      'character-delete': { again: true,
        act: ({ name, character }) => whenFree('The character is still leaving its game. Try again in a moment.', 'character-delete', of(name), of(character)),
        record: ({ name, character }) => `deleted the character ${character} of ${name}` },
      bin: { role: 'helper', act: ({ from }) => realm('bin', Math.max(0, Math.trunc(Number(from)) || 0)) },
      'bin-restore': { again: true, act: ({ id }) => realm('bin-restore', of(id)), record: (asked, said) => `brought back ${whom(said)}` },
      'bin-delete': { again: true, act: ({ id }) => realm('bin-delete', of(id)), record: (asked, said) => `deleted for good ${whom(said)}` },
      'game-end': { act: ({ game }) => realm('game-end', of(game)), record: ({ game }) => `ended the game ${game}` },
      message: { role: 'helper',
        act({ text }) {
          const line = of(text).trim();
          if (!line || line.length > MESSAGE) return [400, { error: `A message has 1 to ${MESSAGE} letters.` }];
          if (/[\r\n]/.test(line)) return [400, { error: 'A message is one line.' }];
          if (!oneByte(line)) return [400, { error: FONT }];
          return realm('message', line);
        },
        record: ({ text }) => `sent everyone the message: ${of(text).trim()}` },
      'account-make': {
        act: ({ name, password }) => (oneByte(of(password)) ? realm('account-make', of(name), of(password))
          : [400, { error: 'A password has letters, digits and signs, without spaces.' }]),
        record: ({ name }) => `made the account ${name}` },
      news: { role: 'helper',
        act({ text }) {
          const news = of(text).replaceAll('\r\n', '\n');
          if (news.length > NEWS) return [400, { error: `The news can have ${NEWS} letters.` }];
          if (!oneByte(news)) return [400, { error: FONT }];
          return realm('news', news);
        },
        record: () => 'changed the news' },
    },
  };
}
