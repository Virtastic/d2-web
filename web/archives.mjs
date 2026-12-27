// Checks the host's folder of game archives and says in plain words what is missing or wrong.
import { readdirSync, realpathSync, statSync } from 'node:fs';
import { join } from 'node:path';
import { openArchive } from './mpq.mjs';

// Each archive with a file only the right one is expected to hold.
export const ARCHIVES = [
  { name: 'd2data.mpq', holds: 'data\\global\\palette\\ACT1\\pal.dat' },
  { name: 'd2char.mpq', holds: 'data\\global\\chars\\BA\\LG\\BALGlitTNhth.dcc' },
  { name: 'd2sfx.mpq', holds: 'data\\global\\sfx\\cursor\\button.wav' },
  { name: 'd2speech.mpq', holds: 'data\\local\\sfx\\Common\\Barbarian\\Bar_needmana.wav' },
  { name: 'd2music.mpq', holds: 'data\\global\\music\\Act1\\town1.wav' },
  { name: 'd2exp.mpq', holds: 'data\\global\\chars\\AI\\LG\\AILGlitTNhth.dcc' },
  { name: 'd2xmusic.mpq', holds: 'data\\global\\music\\Act5\\xtown.wav' },
  { name: 'd2xtalk.mpq', holds: 'data\\local\\sfx\\Act1\\Assassin\\ass_act1_entry_jail.wav' },
  { name: 'd2video.mpq', holds: 'data\\local\\video\\New_Bliz640x480.bik', optional: true },
  // Not optional: without it the game asks for the expansion disc for ever (D2WinArchive.cpp).
  { name: 'd2xvideo.mpq', holds: 'data\\local\\video\\eng\\d2x_intro_640x292.bik' },
  { name: 'patch_d2.mpq', holds: 'data\\IAmExpansion' },  // what the expansion's patcher writes
];

// What the server itself reads: the realm (Server/ServerData.cpp) and the title page's art. Enough
// where the players bring their own copy.
export const SERVER_ARCHIVES = ['d2data.mpq', 'd2exp.mpq', 'patch_d2.mpq'];

const DCC = 'data\\global\\chars\\AI\\LG\\AILGlitTNhth.dcc';
// In the expansion's 1.14d patch and not in its 1.13c one. The size says nothing: the 1.14d file is
// 2 MB as the patcher packs it and 20 MB unpacked.
const SINCE_114 = 'data\\local\\MacUI\\DEU\\d2resources.rsrc';

// Which archive a file is by what it holds, the patch first: it may hold the others' files too.
function likeness(archive) {
  return ['patch_d2.mpq', ...ARCHIVES.map((a) => a.name)].find((name) => archive.has(ARCHIVES.find((a) => a.name === name).holds));
}

// One file against the name it has or is to have: {}, or { error } or { warning } that call it `found`.
export function checkArchive(path, name, found = name) {
  const { holds } = ARCHIVES.find((a) => a.name === name);
  let archive;
  try {
    archive = openArchive(path);
    // The classic (non-expansion) 1.14d patcher leaves a one-direction Assassin graphic in its patch.
    const head = name === 'patch_d2.mpq' ? archive.head(DCC, 3) : null;
    if (head && head.length === 3 && head[2] === 1) {
      return { wrong: true, error: `${found} was made by the classic (non-expansion) 1.14d patcher: with it the Assassin and the Druid crash the game. `
        + 'Patch a Lord of Destruction installation to 1.14d and use its patch_d2.mpq.' };
    }
    if (!archive.has(holds)) {
      if (name === 'patch_d2.mpq') {
        return { error: `${found} is not the expansion's patch: patch a Lord of Destruction installation to 1.14d and use its patch_d2.mpq.` };
      }
      const other = likeness(archive);
      return { error: `${found} is not the right archive: it does not hold what ${name} holds (was another file renamed to it?).`
        + (other ? ` It looks like ${other}.` : '') };
    }
    if (name === 'patch_d2.mpq' && !archive.has(SINCE_114)) {
      return { warning: `${found} looks older than 1.14d: with an older patch the game may fail.` };
    }
    return {};
  } catch (e) {
    return { error: e.code ? `${found} cannot be read (${e.code}): check that the server's user may read it.` : `${found} ${e.message}.` };
  } finally {
    archive?.close();
  }
}

// only: the names to look for, every archive without it.
// { files: Map of lower-case name to { path, size, mtimeMs }, errors: [], warnings: [] }
export function checkArchives(folder, only) {
  const files = new Map(); const errors = []; const warnings = [];
  let entries;
  try { entries = readdirSync(folder); } catch (e) {
    return { files, warnings, errors: [`The game folder ${folder} cannot be read (${e.code}). Mount the folder that holds your .mpq files.`] };
  }
  for (const { name, optional } of ARCHIVES.filter((a) => !only || only.includes(a.name))) {
    const found = entries.find((f) => f.toLowerCase() === name);
    const complain = (text) => (optional ? warnings : errors).push(text);
    if (!found) {
      complain(optional ? `${name} is not there: its videos will not play.` : `${name} is missing.`);
      continue;
    }
    let path; let info;
    try {
      path = realpathSync(join(folder, found));
      info = statSync(path);
    } catch {
      complain(`${found} cannot be opened. If it is a link, it points outside the mounted folder: copy the file itself in.`);
      continue;
    }
    const { error, warning, wrong } = checkArchive(path, name, found);
    // A patch of the classic patcher stops the server even where nothing else of the patch would.
    if (error) (wrong ? errors.push.bind(errors) : complain)(error);
    else files.set(name, { path, size: info.size, mtimeMs: info.mtimeMs });
    if (warning) warnings.push(warning);
  }
  return { files, errors, warnings };
}
