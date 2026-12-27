// The admin page's ladder and its seasons. The realm does it all (AdminSeason.cpp); what is done
// here before a season is ended now is the backup (admin-backups.mjs, ctx.backupNow).
import { askRealm, oneByte } from './realm-admin.mjs';

const LETTERS = 30;  // of a season's name (AdminSeason.cpp)
const of = (value) => String(value ?? '');
const whole = (value) => Math.max(0, Math.trunc(Number(value)) || 0);
const kind = (value) => whole(value) & 0x24;
const cls = (value) => (Number.isInteger(value) && value >= 0 && value <= 6 ? value : -1);
const badName = (name) => !name.trim() || name.length > LETTERS || !oneByte(name) || /[\x00-\x1f\x7f]/.test(name);
const NAME = [400, { error: `A season's name has 1 to ${LETTERS} letters, of those the game's font has.` }];

export function ladderPart(ctx) {
  const { control, realm, log } = ctx;
  if (!control) return {};

  return {
    posts: {
      ladder: { role: 'helper', act: (asked) => realm('ladder', kind(asked.kind), cls(asked.class), whole(asked.from)) },
      season: { role: 'helper', async act() {
        // Asked every few seconds while a season ends: a realm that is away is an answer.
        try { return [200, await askRealm(control, 'season')]; } catch { return [200, { away: true }]; }
      } },
      seasons: { role: 'helper', act: () => realm('seasons') },
      'season-standings': { role: 'helper',
        act: (asked) => realm('season-standings', whole(asked.id), kind(asked.kind), cls(asked.class), whole(asked.from)) },
      'ladder-off': { act: ({ name }) => realm('ladder-off', of(name)), record: ({ name }) => `took ${name} off the ladder` },
      'ladder-on': { act: ({ name }) => realm('ladder-on', of(name)), record: ({ name }) => `put ${name} back on the ladder` },
      'season-name': {
        act: ({ name }) => (badName(of(name)) ? NAME : realm('season-name', of(name))),
        record: ({ name }) => `named the season ${name}`,
      },
      'season-date': { again: true,
        act({ date, next }) {
          if (of(next) && badName(of(next))) return NAME;
          return realm('season-date', whole(date), of(next));
        },
        record: ({ date }) => (whole(date) ? `set the season to end on ${new Date(whole(date) * 1000).toISOString()}` : 'took back the season’s end date'),
      },
      'season-end': { again: true,
        async act({ next }) {
          if (badName(of(next))) return NAME;
          const [code, season] = await realm('season');
          if (code !== 200) return [code, season];
          if (season.changing) return [400, { error: 'The season is ending already.' }];
          // The backups part comes after this one (admin.mjs), so it is looked up now.
          try { await ctx.backupNow('season-end'); } catch (error) {
            log(`admin: no backup before the season's end (${error.code ?? error.message})`);
            return [500, { error: 'The backup could not be made, so the season was not ended. Is there room on the disk?' }];
          }
          return realm('season-end', of(next));
        },
        record: ({ next }) => `ended the season; the next is ${next}`,
      },
    },
  };
}
