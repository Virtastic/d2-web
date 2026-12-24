// What a realm character's stored save holds, read from the server's
// accounts volume. Only the codes of the items: each item of a 1.14d save starts "JM", and its
// code is the four bytes 76 bits from there (flags 32, version 10, mode 3, body 4, column 4,
// row 4, page 3). The list headers are "JM" too and are passed over by their codes.
import { execFileSync } from 'node:child_process';
import { STACK } from './player.mjs';

export function savedSave(account, character) {
  return execFileSync('docker', ['exec', `${STACK}-realm-1`, 'cat', `/accounts/chars/${account.toLowerCase()}/${character.toLowerCase()}.d2s`], { maxBuffer: 1 << 20 });
}

export function savedItems(account, character) {
  const save = savedSave(account, character);
  const bits = (at, n) => { let v = 0; for (let i = 0; i < n; i++) v |= ((save[(at + i) >> 3] >> ((at + i) & 7)) & 1) << i; return v >>> 0; };
  const codes = [];
  for (let at = 0x14f; at + 14 <= save.length; at++) {
    if (save[at] !== 0x4a || save[at + 1] !== 0x4d) continue;
    const code = [0, 1, 2, 3].map((i) => String.fromCharCode(bits(at * 8 + 76 + 8 * i, 8))).join('');
    if (/^[a-z0-9]{3} $/.test(code)) codes.push(code.trim());
  }
  return codes;
}
