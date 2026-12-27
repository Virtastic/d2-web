// A realm that starts before its host has added the game files (Main.cpp):
//   D2_REALM_BIN=<d2realm> D2_MPQ=<folder with the 1.14d archives> node waiting.mjs
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { existsSync, mkdtempSync, rmSync, symlinkSync } from 'node:fs';
import { connect } from 'node:net';
import { tmpdir } from 'node:os';
import { join, resolve } from 'node:path';

const { D2_REALM_BIN: bin, D2_MPQ: mpq } = process.env;
const dir = mkdtempSync(join(tmpdir(), 'd2wait-'));
const sleep = (ms) => new Promise((ok) => { setTimeout(ok, ms); });
const listening = () => new Promise((done) => {
  const s = connect(6112, '127.0.0.1', () => { s.destroy(); done(true); });
  s.on('error', () => done(false));
});
const until = async (what, seconds = 90) => {
  for (let i = 0; i < seconds * 10; i++) {
    if (what()) return true;
    await sleep(100);
  }
  return false;
};
const MARK = '/tmp/d2realm.waiting';  // what the image's health check looks for

function realm(folder) {
  const child = spawn(resolve(bin), ['--mpq', folder, '--data', join(dir, 'accounts'), '--listen', '127.0.0.1']);
  let said = '';
  child.stdout.on('data', (d) => { said += d; });
  child.stderr.on('data', (d) => { said += d; });
  const exited = new Promise((ok) => { child.once('exit', (code) => ok(code)); });
  return { child, said: () => said, exited };
}

let one;
try {
  const folder = join(dir, 'empty');
  (await import('node:fs')).mkdirSync(folder);
  one = realm(folder);
  await sleep(5000);
  assert.equal(one.child.exitCode, null, one.said());
  assert.equal(one.said().match(/waiting for d2data\.mpq/g)?.length, 1, one.said());
  assert.ok(existsSync(MARK));
  assert.equal(await listening(), false);
  const asked = Date.now();
  one.child.kill('SIGTERM');
  assert.equal(await one.exited, 0, 'stops when told');
  assert.ok(Date.now() - asked < 2000 && !existsSync(MARK));
  console.log('ok - waits, says so once, and stops when told');

  one = realm(folder);
  await sleep(500);
  // Two of the three, one written as some discs have it, and one that is only half there.
  symlinkSync(join(mpq, 'd2data.mpq'), join(folder, 'd2data.mpq'));
  symlinkSync(join(mpq, 'patch_d2.mpq'), join(folder, 'Patch_D2.mpq'));
  symlinkSync(join(mpq, 'd2exp.mpq'), join(folder, 'd2exp.mpq.part'));
  await sleep(4000);
  assert.equal(await listening(), false);
  rmSync(join(folder, 'Patch_D2.mpq'));
  symlinkSync(join(mpq, 'patch_d2.mpq'), join(folder, 'patch_d2.mpq'));
  symlinkSync(join(mpq, 'd2exp.mpq'), join(folder, 'd2exp.mpq'));
  assert.ok(await until(() => /listening on 127\.0\.0\.1:6112/.test(one.said())), one.said());
  assert.ok(!existsSync(MARK));
  assert.equal(await listening(), true);
  console.log('ok - starts by itself when the three files are there');
} finally {
  one?.child.kill('SIGKILL');
  rmSync(dir, { recursive: true, force: true });
}
