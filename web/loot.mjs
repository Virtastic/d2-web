// Automatic gold pickup and the loot filter: the player's choices, kept in this browser, and handed to
// the game, which does the rest (D2Game/Player/AutoGold.cpp, D2Client/UI/LootRules.cpp). The page
// hands over text and a switch: /loot.txt in the game's file system (empty: no filter), then word 8
// of WebHost_Shared(), version << 1 | gold, which tells the game to read it.

export const MAX_BYTES = 256 * 1024;
export const CHOICES = ['off', 'tidy', 'strict', 'own'];
const KEY = 'd2loot';
const WORD = 8;
const SAID_MOST = 200;

export const bytesOf = (text) => new TextEncoder().encode(text).length;

// gold: null until the player has chosen, so that the host's default holds. Each value by itself.
export function readSettings(storage) {
  let kept = null;
  try { kept = JSON.parse(storage.getItem(KEY)); } catch { /* none, or not ours */ }
  return {
    gold: typeof kept?.gold === 'boolean' ? kept.gold : null,
    filter: CHOICES.includes(kept?.filter) ? kept.filter : 'off',
    own: typeof kept?.own === 'string' && bytesOf(kept.own) <= MAX_BYTES ? kept.own : '',
  };
}

function writeSettings(storage, { gold, filter, own }) {
  try {
    storage.setItem(KEY, JSON.stringify({ ...(gold !== null && { gold }), filter, own }));
    return true;
  } catch { return false; }
}

// The built-in filters lie beside this file.
async function fetchBuiltIn(name) {
  const response = await fetch(new URL(`loot/${name}.filter`, import.meta.url));
  if (!response.ok) throw new Error(`The ${name} filter cannot be loaded (${response.status}).`);
  return response.text();
}

// hostGold: the host's default for a player who has not chosen. test: null for a player; for a test
// run { gold, filter }, filter being its text or a function that answers it. A test run gets only
// what it asks for: with neither, the game is told nothing at all unless a choice is then changed.
export function createLoot({ storage, hostGold = false, test = null, load = fetchBuiltIn }) {
  const settings = test
    ? { gold: Boolean(test.gold), filter: test.filter === null || test.filter === undefined ? 'off' : 'own', own: '' }
    : readSettings(storage);
  let asked = test?.filter ?? null;
  let told = !test || Boolean(test.gold) || asked !== null;
  const builtIns = new Map();
  let module = null;
  let version = 0;
  let started = null;  // the text the game was started with
  let turn = Promise.resolve();

  const gold = () => settings.gold ?? Boolean(hostGold);

  async function builtIn(name) {
    if (!builtIns.has(name)) builtIns.set(name, await load(name));
    return builtIns.get(name);
  }

  // The text in use now. A built-in one that cannot be loaded is no filter.
  async function text() {
    if (settings.filter === 'off') return '';
    if (settings.filter === 'own') return settings.own;
    try { return await builtIn(settings.filter); } catch (e) { console.warn(e.message); return ''; }
  }

  let ready = '';

  // The file first, then the word with a new version: the game reads the file when the word changes.
  function tell(now) {
    if (now !== null) {
      // A new file renamed over the old one: WasmFS's writeFile appends to a file that is there, and
      // the game, reading meanwhile, gets a whole one.
      module.FS.writeFile('/loot.new', new TextEncoder().encode(now));
      module.FS.rename('/loot.new', '/loot.txt');
    }
    loot.said.length = 0;  // what the game says from here on is about this one
    version++;
    const words = new Uint32Array(module.wasmMemory.buffer, Number(module._WebHost_Shared()), WORD + 1);
    Atomics.store(words, WORD, ((version << 1) | (gold() ? 1 : 0)) >>> 0);
    loot.onSaid?.();
  }

  const loot = {
    settings,
    builtIn,
    said: [],
    onSaid: null,
    get gold() { return gold(); },

    // Before the game is made: the text, which preRun cannot wait for.
    async prepare() {
      if (typeof asked === 'function') asked = await asked();
      if (asked !== null) {
        if (bytesOf(asked) > MAX_BYTES) throw new Error('The test’s loot filter is larger than 256 KB.');
        settings.own = asked;
        asked = null;
      }
      ready = await text();
    },

    // In preRun: the file system takes files only this way before the program runs.
    start(env, FS) {
      // The game offers the pickup in single player only where this is set; the word says whether
      // the player wants it, and that can change while the game runs.
      if (test ? test.gold : true) env.D2_AUTO_GOLD = '1';
      if (!told) return;
      started = ready;
      FS.createDataFile('/', 'loot.txt', new TextEncoder().encode(ready), true, true);
    },

    // Right after the game is made.
    async attach(made) {
      if (!told) { module = made; return; }
      // A choice made while the game loaded is newer than the file it was started with.
      const now = await text();
      module = made;
      tell(now === started ? null : now);
    },

    // to: any of { gold, filter, own }. Answers false when it could not be kept in this browser.
    change(to) {
      if ('own' in to && bytesOf(to.own) > MAX_BYTES) throw new Error('A filter can be 256 KB at most.');
      Object.assign(settings, to);
      const kept = writeSettings(storage, settings);
      told = true;
      turn = turn.then(async () => {
        const now = await text();
        if (module) tell(now);
      }).catch((e) => console.warn(`Loot: ${e.message}`));
      return turn.then(() => kept);
    },

    // Every line of the game's log.
    heard(line) {
      if (!line.startsWith('loot: ') || loot.said.length >= SAID_MOST) return;
      loot.said.push(line.slice(6));
      loot.onSaid?.();
    },
  };
  return loot;
}

// What the dialog says of the game's lines: the number of rules, and what it could not read.
export function summary(said) {
  let rules = null;
  const trouble = [];
  for (const line of said) {
    const count = /^(\d+) rules?$/.exec(line);
    if (count) rules = Number(count[1]); else trouble.push(line);
  }
  return { rules, trouble };
}
