#!/usr/bin/env node
// Makes a test character: takes a character the game itself saved (a new one of any class but the
// Druid and the Assassin) and rewrites it so it stands in the town of an act, strong enough to finish it. The
// game loads the file through its normal load; nothing else is changed.
//
//   node web/scripts/make-character.mjs <base.d2s> <out.d2s> --act <1..5> [--name <name>]
//     [--keys <skill ids>] [--left <skill id>] [--right <skill id>] [--gold <n>] [--unid]
//     [--str <n>]   her strength (200): with little of it a weapon takes several blows for a kill
//
// drive.mjs --d2s <out.d2s> puts it in the save folder; --keep-saves fetches a base character.
//
// Layout: D2Game/Player/PlayerSave2.cpp (SaveHeader, SaveQuests, SaveWaypoints, SaveNPC, SaveStats,
// SaveSkills), the checksum of Fog/Save.cpp, items as D2Common/Items/Items.cpp writes them. Normal
// difficulty only. The stat widths are ItemStatCost.txt's "CSvBits"; decoding the base character
// with them has to end exactly at the skill section, or the tool stops.
import { readFileSync, writeFileSync } from 'node:fs';

const [from, to] = process.argv.slice(2);
const option = (name, fallback) => { const i = process.argv.indexOf(`--${name}`); return i > 0 ? process.argv[i + 1] : fallback; };
const act = Number(option('act', 1));
const fail = (why) => { console.error(`make-character: ${why}`); process.exit(1); };
if (!from || !to || !(act >= 1 && act <= 5)) fail('usage: <base.d2s> <out.d2s> --act <1..5> [--name <name>]');

const save = readFileSync(from);
const HEADER = 0x14f; const QUESTS = HEADER; const WAYPOINTS = QUESTS + 0x12a; const NPCS = WAYPOINTS + 0x50; const STATS = NPCS + 0x34;
if (save.readUInt32LE(0) !== 0xaa55aa55 || save.readUInt32LE(4) !== 0x60) fail('not a 1.14d character file');
if (save.readUInt32LE(QUESTS) !== 0x216f6f57 || save.readUInt16LE(WAYPOINTS) !== 0x5357 || save.readUInt16LE(STATS) !== 0x6667) fail('unexpected sections');
// Amazon, Sorceress, Necromancer, Paladin or Barbarian: 30 skills each, in that order from id 6.
// (The Druid and the Assassin are numbered from 221, not after the Barbarian.)
const CLASSES = ['Amazon', 'Sorceress', 'Necromancer', 'Paladin', 'Barbarian'];
const kind = save[0x28];
if (kind >= CLASSES.length) fail(`the base character has to be one of: ${CLASSES.join(', ')}`);
const FIRST_SKILL = 6 + 30 * kind;

// ---- bits, least significant first, as Fog's bit buffer writes them ----
const getBits = (buf, at, n) => { let v = 0; for (let i = 0; i < n; i++) v += ((buf[(at + i) >> 3] >> ((at + i) & 7)) & 1) * 2 ** i; return v; };
const setBits = (buf, at, n, v) => {
  for (let i = 0; i < n; i++) {
    const mask = 1 << ((at + i) & 7);
    if (Math.floor(v / 2 ** i) % 2) buf[(at + i) >> 3] |= mask; else buf[(at + i) >> 3] &= ~mask;
  }
};

// ---- stats: 9 bits of id, then the value; 0x1ff ends ----
const WIDTH = [10, 10, 10, 10, 10, 8, 21, 21, 21, 21, 21, 21, 7, 32, 25, 25];
const stats = new Map();
let bit = (STATS + 2) * 8;
for (;;) {
  const id = getBits(save, bit, 9); bit += 9;
  if (id === 0x1ff) break;
  if (id >= WIDTH.length) fail(`stat ${id} in the base character`);
  stats.set(id, getBits(save, bit, WIDTH[id])); bit += WIDTH[id];
}
const SKILLS = Math.ceil(bit / 8);
if (save.readUInt16LE(SKILLS) !== 0x6669) fail('the stat section does not end at the skills');
const ITEMS = SKILLS + 2 + 30;
if (save.readUInt16LE(ITEMS) !== 0x4d4a) fail('no item list after the skills');

// ---- the new values ----
const LEVEL = 60;
const [STR, ENE, DEX, VIT, STATPTS, NEWSKILLS, HP, MAXHP, MANA, MAXMANA, STAMINA, MAXSTAMINA, LVL, EXP, GOLD] = [...WIDTH.keys()];
const fixed = (n) => n * 256;  // life, mana and stamina are 8 bits of fraction
const set = [[STR, Number(option('str', 200))], [ENE, 600], [DEX, 100], [VIT, 600], [HP, fixed(4000)], [MAXHP, fixed(4000)], [MANA, fixed(4000)],
  [MAXMANA, fixed(4000)], [STAMINA, fixed(2000)], [MAXSTAMINA, fixed(2000)], [LVL, LEVEL],
  [GOLD, Number(option('gold', 10000))]];
for (const [id, v] of set) stats.set(id, v);
stats.delete(STATPTS); stats.delete(NEWSKILLS); stats.delete(EXP);
// The least experience of level 60 (Experience.txt, the row of level 59): with less, the game takes the
// level down to what the experience says at the character's first kill.
stats.set(EXP, 117_772_849);

const statBytes = Buffer.alloc(128);
let out = 0;
const put = (v, n) => { setBits(statBytes, out, n, v); out += n; };
for (const id of [...stats.keys()].sort((a, b) => a - b)) if (stats.get(id)) { put(id, 9); put(stats.get(id), WIDTH[id]); }
put(0x1ff, 9);

// ---- skills: a hard point count in each of the class's 30 ----
const skills = Buffer.alloc(30, 20);
// --keys <ids>: the skills on F1.. (skills.txt ids), in the right button. --left and --right: what
// the buttons hold at the start. By default the first of the keys is in both.
const keys = String(option('keys', `${FIRST_SKILL}`)).split(',').map(Number);
const left = Number(option('left', keys[0]));
const right = Number(option('right', keys[0]));

// ---- header ----
const header = Buffer.from(save.subarray(0, HEADER));
const name = option('name');
if (name) { header.fill(0, 0x14, 0x24); header.write(name.slice(0, 15), 0x14, 'latin1'); }
header[0x2b] = LEVEL;
header.writeUInt32LE((header.readUInt32LE(0x24) & ~1) >>> 0, 0x24);  // no longer a new character
// The hotkeys; the rest empty.
for (let i = 0; i < 16; i++) {
  header.writeUInt16LE(keys[i] ?? 0xffff, 0x38 + i * 4);
  header.writeInt16LE(-1, 0x38 + i * 4 + 2);
}
for (const [at, skill] of [[0x78, left], [0x7c, right], [0x80, left], [0x84, right]]) {
  header.writeInt16LE(skill, at);
  header.writeInt16LE(-1, at + 2);
}
header.fill(0, 0xa8, 0xab);
header[0xa8] = 0x80 | (act - 1);  // normal difficulty, this act's town

// ---- quests: 16 bits each; bit 0 is "done and rewarded" ----
const quests = Buffer.from(save.subarray(QUESTS, WAYPOINTS));
const NORMAL = 10;
const done = (q) => quests.writeUInt16LE(quests.readUInt16LE(NORMAL + q * 2) | 1, NORMAL + q * 2);
// Every quest of the acts behind, with the two that open the next one.
const ACT_QUESTS = [[0, 7], [8, 15], [16, 23], [24, 28], [35, 40]];
for (let a = 0; a < act - 1; a++) for (let q = ACT_QUESTS[a][0]; q <= ACT_QUESTS[a][1]; q++) done(q);
// Act 5: the Ancients are behind her (the Worldstone Keep waypoint needs it).
if (act === 5) for (const q of [35, 36, 37, 38, 39]) done(q);

// ---- waypoints: all of normal difficulty's ----
const waypoints = Buffer.from(save.subarray(WAYPOINTS, NPCS));
waypoints.fill(0xff, 8 + 2, 8 + 6);
waypoints[8 + 6] = 0x7f;

// ---- items ----
let items = Buffer.from(save.subarray(ITEMS));
// An item in the list: "JM", 32 bits of flags, version 10, mode 3, body 4, x 4, y 4, page 3, code 32.
const CODE = 16 + 32 + 10 + 3 + 4 + 4 + 4 + 3;
const codeOf = (buf, at) => [0, 8, 16, 24].map((i) => String.fromCharCode(getBits(buf, at * 8 + CODE + i, 8))).join('');
const starts = [];
for (let at = 4; at + 14 < items.length; at++) if (items.readUInt16LE(at) === 0x4d4a) starts.push(at);
const count = items.readUInt16LE(2);
if (act === 2) {
  // The Horadric Staff the tomb's orifice takes: the starter's short staff under that code, in the pack.
  const index = starts.findIndex((at) => codeOf(items, at) === 'sst ');
  if (index < 0 || index >= count) fail('the base character has no short staff to copy');
  const end = starts[index + 1];
  const staff = Buffer.from(items.subarray(starts[index], end));
  setBits(staff, 16 + 32 + 10, 3, 0);      // stored, not worn
  setBits(staff, 16 + 32 + 13, 4, 0);      // no body location
  setBits(staff, 16 + 32 + 17, 4, 0);      // the pack's first column
  setBits(staff, 16 + 32 + 21, 4, 0);
  setBits(staff, 16 + 32 + 25, 3, 1);      // page 0, written as page + 1
  [...'hst '].forEach((c, i) => setBits(staff, CODE + i * 8, 8, c.charCodeAt(0)));
  items = Buffer.concat([items.subarray(0, 4), staff, items.subarray(4)]);
  items.writeUInt16LE(count + 1, 2);
}

if (process.argv.includes('--unid')) {
  // Something to identify without waiting for a monster to drop it: her staff again, in the pack's
  // first cell, with the identified flag (0x10) clear.
  const held = items.readUInt16LE(2);
  const found = [];
  // To the list's end: the last item stops at the corpse list's "JM".
  for (let at = 4; at + 4 <= items.length; at++) if (items.readUInt16LE(at) === 0x4d4a) found.push(at);
  const index = found.findIndex((at) => at + 14 < items.length && codeOf(items, at) === 'sst ');
  if (index < 0 || index >= held) fail('the base character has no short staff to copy');
  const staff = Buffer.from(items.subarray(found[index], found[index + 1]));
  setBits(staff, 16 + 4, 1, 0);
  setBits(staff, 16 + 32 + 10, 3, 0);      // stored, not worn
  setBits(staff, 16 + 32 + 13, 4, 0);
  setBits(staff, 16 + 32 + 17, 4, 0);
  setBits(staff, 16 + 32 + 21, 4, 0);
  setBits(staff, 16 + 32 + 25, 3, 1);      // page 0, written as page + 1
  items = Buffer.concat([items.subarray(0, 4), staff, items.subarray(4)]);
  items.writeUInt16LE(held + 1, 2);
}

const result = Buffer.concat([header, quests, waypoints, save.subarray(NPCS, STATS), Buffer.from([0x67, 0x66]),
  statBytes.subarray(0, Math.ceil(out / 8)), Buffer.from([0x69, 0x66]), skills, items]);
result.writeUInt32LE(result.length, 8);
result.writeUInt32LE(0, 12);
let sum = 0;
for (const byte of result) sum = (byte + (sum & 0x80000000 ? 1 : 0) + sum * 2) >>> 0;
result.writeUInt32LE(sum, 12);
writeFileSync(to, result);
console.log(`make-character: ${to}: a made character, level ${LEVEL} ${CLASSES[kind]} in act ${act}, ${result.length} bytes`);
