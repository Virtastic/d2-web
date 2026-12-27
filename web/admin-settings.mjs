// The admin page's settings: where the game files come from, who gets in, where characters are
// saved, and the invitations.
import { invite, invites, uninvite } from './access.mjs';
import { choices } from './settings.mjs';

export function settingsPart({ dir, host, all }) {
  return {
    state: (me) => ({ ...host.state(), invites: me.role === 'owner' ? invites(dir) : [] }),
    posts: {
      settings: {
        async act(wanted, me) {
          const changes = choices(wanted);
          if (!changes) return [400, { error: 'These are not settings of this server.' }];
          // Throws { unready: [..] } when the game folder lacks what they need.
          try { await host.apply(changes); } catch (error) {
            if (!error.unready) throw error;
            return [409, { error: 'The game folder is not ready for that:', list: error.unready }];
          }
          return [200, all(me)];
        },
        record: (wanted) => Object.entries(wanted).map(([name, value]) => `${name}=${value}`).join(' '),
      },
      invite: {
        act({ name }, me) {
          let code;
          try { code = invite(dir, String(name ?? '')); } catch (error) {
            if (error.code) throw error;  // the disk's trouble, not the name's
            return [400, { error: error.message }];
          }
          return [200, { ...all(me), code }];
        },
        record: ({ name }) => `invited ${name}`,
      },
      uninvite: {
        act: ({ name }, me) => (uninvite(dir, String(name ?? '')) ? [200, all(me)] : [404, { error: 'That name is not invited.' }]),
        record: ({ name }) => `ended the invitation of ${name}`,
      },
    },
  };
}
