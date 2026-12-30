// The admin page's rules of the realm: bans, new accounts, limits, its name and its numbers. The
// realm does it all (AdminRules.cpp).
import { oneByte } from './realm-admin.mjs';

// What may be set, by the realm's names (Rules.h). It checks the values itself.
const RULES = ['accounts', 'accounts-per-hour', 'max-games', 'max-players', 'ladder-characters', 'hardcore-characters',
  'classic-characters', 'ladder-games', 'hardcore-games', 'classic-games', 'stash-pages', 'stash-own-pages',
  'stash-shared-pages', 'auto-gold', 'ladder-items', 'pandemonium-event', 'immunity-charms', 'terror-zones',
  'tall-view', 'name', 'description'];

export function rulesPart({ control, realm }) {
  if (!control) return {};
  return {
    posts: {
      rules: { act: () => realm('rules') },
      'rules-set': {
        act(asked) {
          const words = Object.entries(asked);
          if (!words.length || words.some(([name, value]) => !RULES.includes(name) || !['string', 'number'].includes(typeof value))) {
            return [400, { error: 'The server did not understand.' }];
          }
          if (words.some(([, value]) => !oneByte(String(value)))) {
            return [400, { error: 'The game’s font lacks some of these letters. It has those of Western European languages, and no emoji or curly quotes.' }];
          }
          return realm('rules-set', ...words.flat());
        },
        record: (asked) => `changed the realm’s rules: ${Object.entries(asked).map(([name, value]) => `${name} ${value || '(none)'}`).join(', ')}`,
      },
      bans: { role: 'helper', act: () => realm('bans') },
      'address-unban': { role: 'helper', act: ({ address }) => realm('address-unban', String(address ?? '').slice(0, 64)),
        record: ({ address }) => `lifted the ban of the address ${address}` },
      numbers: { act: () => realm('numbers') },
    },
  };
}
