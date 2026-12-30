// Gold pickup and the loot filter on the page's side (loot.mjs), and the built-in filters.
//   node --test web/loot.test.mjs
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { MAX_BYTES, createLoot, readSettings, summary } from './loot.mjs';

const storage = (value) => {
  const kept = new Map(value === undefined ? [] : [['d2loot', value]]);
  return { kept, getItem: (key) => kept.get(key) ?? null, setItem: (key, v) => kept.set(key, v), now: () => JSON.parse(kept.get('d2loot')) };
};

// The made program: what is done to it, in order. Its writeFile appends, as WasmFS's does.
function program() {
  const memory = new SharedArrayBuffer(64);
  const word = () => new Uint32Array(memory)[8];
  const done = [];
  const files = new Map([['/loot.txt', 'what was there']]);
  return { done, word, wasmMemory: { buffer: memory }, _WebHost_Shared: () => 0n,
    FS: {
      writeFile: (path, bytes) => files.set(path, (files.get(path) ?? '') + new TextDecoder().decode(bytes)),
      rename: (from, path) => {
        done.push({ path, text: files.get(from), word: word() });
        files.set(path, files.get(from));
        files.delete(from);
      },
    } };
}

async function start(loot, made = program()) {
  const env = {};
  const files = [];
  await loot.prepare();
  loot.start(env, { createDataFile: (folder, name, bytes, read, write) => files.push({ path: folder + name, text: new TextDecoder().decode(bytes), write }) });
  await loot.attach(made);
  return { env, files, made };
}

const builtIns = async (name) => `// ${name}`;

test('a setting that is missing or broken falls back to its default, each by itself', () => {
  const none = { gold: null, filter: 'off', own: '' };
  for (const value of [undefined, '', 'not json', 'null', '7', '[]', '{"gold":"yes","filter":"loud","own":3}']) {
    assert.deepEqual(readSettings(storage(value)), none, String(value));
  }
  assert.deepEqual(readSettings(storage('{"gold":false,"filter":"nope","own":"x"}')), { gold: false, filter: 'off', own: 'x' });
  assert.deepEqual(readSettings(storage(JSON.stringify({ filter: 'strict', own: 'x'.repeat(MAX_BYTES + 1) }))), { ...none, filter: 'strict' });
  assert.deepEqual(readSettings({ getItem: () => { throw new Error('no storage'); } }), none);
});

test('gold not chosen is the host’s default, and a choice goes before it', async () => {
  assert.equal(createLoot({ storage: storage() }).gold, false);
  assert.equal(createLoot({ storage: storage(), hostGold: true }).gold, true);
  assert.equal(createLoot({ storage: storage('{"gold":false}'), hostGold: true }).gold, false);
  // Choosing a filter does not choose gold.
  const kept = storage();
  await createLoot({ storage: kept, hostGold: true, load: builtIns }).change({ filter: 'tidy' });
  assert.deepEqual(kept.now(), { filter: 'tidy', own: '' });
});

test('the game starts with the file, then the word', async () => {
  const off = await start(createLoot({ storage: storage(), load: builtIns }));
  assert.deepEqual(off.files, [{ path: '/loot.txt', text: '', write: true }]);
  assert.equal(off.env.D2_AUTO_GOLD, '1', 'the game may offer the pickup: the word says whether it is wanted');
  assert.equal(off.made.word(), 2);
  assert.deepEqual(off.made.done, []);
  const tidy = await start(createLoot({ storage: storage('{"gold":true,"filter":"tidy"}'), load: builtIns }));
  assert.equal(tidy.files[0].text, '// tidy');
  assert.equal(tidy.made.word(), 3);
});

test('a change while the game runs writes the file, then the word with the next version', async () => {
  const loot = createLoot({ storage: storage(), load: builtIns });
  const { made } = await start(loot);
  await loot.change({ filter: 'strict' });
  await loot.change({ gold: true });
  await loot.change({ filter: 'own', own: 'ItemDisplay[hp1]: é' });
  await loot.change({ filter: 'off' });
  // Each file is written while the word still holds the version before it.
  assert.deepEqual(made.done, [
    { path: '/loot.txt', text: '// strict', word: 2 },
    { path: '/loot.txt', text: '// strict', word: 4 },
    { path: '/loot.txt', text: 'ItemDisplay[hp1]: é', word: 7 },
    { path: '/loot.txt', text: '', word: 9 },
  ]);
  assert.equal(made.word(), (5 << 1) | 1);
});

test('a choice made while the game loads is the one it gets', async () => {
  const loot = createLoot({ storage: storage(), load: builtIns });
  await loot.prepare();
  loot.start({}, { createDataFile() {} });
  await loot.change({ filter: 'tidy' });
  const made = program();
  await loot.attach(made);
  assert.deepEqual(made.done, [{ path: '/loot.txt', text: '// tidy', word: 0 }]);
  assert.equal(made.word(), 2);
});

test('a filter over 256 KB is refused and nothing changes', async () => {
  const kept = storage();
  const loot = createLoot({ storage: kept });
  const { made } = await start(loot);
  // Two bytes a letter.
  assert.throws(() => loot.change({ own: 'é'.repeat(MAX_BYTES / 2 + 1) }), /256 KB/);
  assert.equal(loot.settings.own, '');
  assert.equal(kept.kept.size, 0);
  assert.equal(made.word(), 2);
  await loot.change({ filter: 'own', own: 'é'.repeat(MAX_BYTES / 2) });
  assert.equal(made.done.length, 1);
});

test('a built-in filter that cannot be loaded is no filter, and storage that refuses is said', async (t) => {
  t.mock.method(console, 'warn', () => {});
  const full = { getItem: () => '{"filter":"tidy"}', setItem: () => { throw new Error('full'); } };
  const loot = createLoot({ storage: full, load: async () => { throw new Error('gone'); } });
  const { files } = await start(loot);
  assert.equal(files[0].text, '');
  assert.equal(await loot.change({ gold: true }), false);
});

test('a test run is told nothing, and keeps nothing of the player’s', async () => {
  const kept = storage('{"gold":true,"filter":"own","own":"x"}');
  const { env, files, made } = await start(createLoot({ storage: kept, hostGold: true, test: { gold: false, filter: null } }));
  assert.deepEqual([env, files, made.done, made.word()], [{}, [], [], 0]);
});

test('a test run gets what it asks for and no more', async () => {
  const filter = await start(createLoot({ storage: storage(), hostGold: true, test: { gold: false, filter: 'ItemDisplay[hp1]:' } }));
  assert.equal(filter.files[0].text, 'ItemDisplay[hp1]:');
  assert.deepEqual([filter.env, filter.made.word()], [{}, 2]);
  const gold = await start(createLoot({ storage: storage(), test: { gold: true, filter: null } }));
  assert.equal(gold.env.D2_AUTO_GOLD, '1');
  assert.equal(gold.made.word(), 3);
  await assert.rejects(createLoot({ storage: storage(), test: { filter: 'x'.repeat(MAX_BYTES + 1) } }).prepare(), /256 KB/);
});

test('the game’s lines about the filter are those since the last change', async () => {
  const loot = createLoot({ storage: storage() });
  await start(loot);
  for (const line of ['script 1 ms: end', 'loot: line 12: "FOO" is not known', 'loot: 34 rules']) loot.heard(line);
  assert.deepEqual(summary(loot.said), { rules: 34, trouble: ['line 12: "FOO" is not known'] });
  await loot.change({ gold: true });
  assert.deepEqual(summary(loot.said), { rules: null, trouble: [] });
});

// ---- the built-in filters ----
const WORDS = new Set(('AND OR NOT INF NMAG SUP MAG SET RARE UNI CRAFT NORM EXC ELT ETH ID RW WEAPON ARMOR HELM CHEST SHIELD GLOVES BOOTS '
  + 'BELT CIRC AXE MACE SWORD DAGGER THROWING JAV SPEAR POLEARM BOW XBOW STAFF WAND SCEPTER CLAW ORB JEWELRY CHARM JEWEL QUIVER POTION '
  + 'KEY SCROLL').split(' '));
const COUNTS = new Set('SOCK GOLD RUNE GEM ILVL CLVL DIFF QTY DEF ED RES FRES CRES LRES PRES LIFE MANA STR DEX FCR FHR FBR IAS FRW MFIND GFIND ALLSK'.split(' '));
// The item codes the built-in filters name.
const CODES = new Set('leg hp1 hp2 hp3 hp4 mp1 mp2 mp3 mp4 vps yps wms gps gpm gpl ops opm opl'.split(' '));

// Why a line is no rule, or null.
function wrong(line) {
  if (/^\s*(\/\/.*)?$/.test(line)) return null;
  const rule = /^ItemDisplay\[([^\]]*)\]:(.*)$/.exec(line);
  if (!rule) return 'not a rule';
  const [, condition, text] = rule;
  let depth = 0;
  const parts = condition.match(/\(|\)|!|<=|>=|[<>=~]|[A-Za-z0-9_-]+|\S/g) ?? [];
  for (let i = 0; i < parts.length; i++) {
    const part = parts[i];
    if (part === '(') depth++;
    else if (part === ')') { if (--depth < 0) return 'a bracket closes that was not opened'; } else if (part === '!') continue;
    else if (COUNTS.has(part) || /^STAT\d+$/.test(part)) {
      const [by, number] = [parts[i + 1], parts[i + 2]];
      if (!['=', '<', '>', '<=', '>=', '~'].includes(by) || !(by === '~' ? /^\d+-\d+$/ : /^\d+$/).test(number ?? '')) return `${part} wants a comparison`;
      i += 2;
    } else if (!WORDS.has(part) && !CODES.has(part)) return `"${part}" is not known`;
  }
  if (depth) return 'a bracket is not closed';
  return ['', ' show'].includes(text) ? null : 'a rule only shows or hides';
}

test('the checker knows a broken rule', () => {
  for (const line of ['ItemDisplay[(hp1]: x', 'ItemDisplay[hp1)]:', 'ItemDisplay[FOO]:', 'ItemDisplay[CLVL]:', 'ItemDisplay[hp1]: %PINK%', 'Display[hp1]:']) {
    assert.notEqual(wrong(line), null, line);
  }
  assert.equal(wrong('ItemDisplay[!ETH (ILVL~10-20 OR STAT31>5)]: show'), null);
});

for (const name of ['tidy', 'strict']) {
  test(`the ${name} filter reads whole, and hides nothing it must not`, () => {
    const lines = readFileSync(new URL(`loot/${name}.filter`, import.meta.url), 'utf8').split('\n');
    assert.deepEqual(lines.flatMap((line, i) => (wrong(line) ? [`${i + 1}: ${wrong(line)}`] : [])), []);
    const rules = lines.filter((line) => line.startsWith('ItemDisplay['));
    // What is never hidden is shown by rules that stand before the first one that hides.
    const first = rules.findIndex((line) => line.endsWith(']:'));
    const before = rules.slice(0, first).join(' ');
    for (const word of ['RUNE>0', 'SET', 'UNI', 'RARE', 'CRAFT', 'ETH', 'SOCK>0', 'JEWELRY', 'CHARM', 'JEWEL', 'GEM>0']) {
      assert.ok(new RegExp(`(\\[| OR )${word}( |\\])`).test(before), `${word} is shown first`);
    }
    // A young character in Normal: every rule that hides asks for a level, or for Hell.
    for (const line of rules.slice(first).filter((l) => l.endsWith(']:'))) assert.match(line, /CLVL>=\d/);
  });
}
