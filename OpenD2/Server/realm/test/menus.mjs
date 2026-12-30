// The 1.14d menus' own places, for a Player (player.mjs): from the start of
// the program to the lobby and into a game. Each step ends on something the realm says, so a
// browser that stops anywhere fails there.
import { realmLog, realmSays, say, sleep } from './player.mjs';

const here = () => realmLog().length;

// Past the splash screens to the main menu, then Battle.net.
export async function toBattleNet(p) {
  await sleep(4000);
  // A corner: it dismisses the title screen, which after some seconds has gone to the menu by
  // itself, where there is nothing there to press (the middle is "Single player").
  await p.click(780, 20, 2000);
  await p.click(400, 350, 8000);
}

export async function logOn(p, account, password) {
  const from = here();
  await p.click(403, 335);
  await p.type(account);
  await p.click(403, 388);
  await p.type(password);
  await p.click(400, 468, 2000);
  return from;
}

export async function makeAccount(p, account, password) {
  const from = here();
  await p.click(400, 554, 4000);
  await p.click(592, 496, 2000);
  await p.click(403, 335);
  await p.type(account);
  await p.click(403, 388);
  await p.type(password);
  await p.click(403, 442);
  await p.type(password);
  await p.click(690, 555, 3000);
  await p.click(590, 496, 6000);  // "please read"
  await realmSays(new RegExp(`account ${account}: made`), { from });
  await realmSays(new RegExp(`${account} logged on`, 'i'), { from });
  await sleep(4000);
  await skipEmail(p);
  await realmSays(new RegExp(`${account} on the realm`, 'i'), { from, secs: 90 });
  return from;
}

// The screen that asks a new account for an address: "don't register", then "continue".
export async function skipEmail(p) {
  await p.click(401, 555, 2000);
  await p.click(479, 395, 4000);
}

// From the character screen: a new character of a class, by its place on the screen.
export async function makeCharacter(p, name, at = [400, 330], { hardcore = false, ladder = true, expansion = true } = {}) {
  const from = here();
  await p.click(117, 498, 3000);
  await p.click(at[0], at[1], 2000);
  await p.type(name);
  // Expansion and ladder are ticked as the screen opens.
  if (!expansion) await p.click(326, 533);
  if (hardcore) await p.click(326, 553);
  if (!ladder) await p.click(326, 573);
  await p.click(690, 555, 3000);
  if (hardcore) await p.click(468, 322, 3000);  // "are you sure"
  await realmSays(new RegExp(`character ${name} .*made`), { from, secs: 60 });
  await sleep(3000);
  return from;
}

// From the character screen: the first character listed.
export async function chooseCharacter(p, name) {
  const from = here();
  await p.click(170, 120, 1000);
  await p.click(690, 555, 3000);
  await realmSays(new RegExp(`plays ${name}`), { from, secs: 60 });
  await sleep(3000);
  return from;
}

export async function createGame(p, game, { password = '', difficulty = 0, players = null } = {}) {
  const from = here();
  await p.click(592, 459, 2000);
  await p.click(522, 155);
  await p.type(game);
  if (password) { await p.click(522, 205); await p.type(password); }
  if (difficulty) await p.click([438, 563, 706][difficulty], 373);  // offered once she has got that far
  if (players !== null) for (let n = 4; n > players; n--) await p.click(688, 307, 300);  // it opens at 4
  await p.click(682, 421, 1000);
  return from;
}

export async function joinGame(p, game, { password = '' } = {}) {
  const from = here();
  await p.click(710, 459, 3000);
  await p.click(510, 142);
  await p.type(game);
  if (password) { await p.click(690, 142); await p.type(password); }  // beside the name
  await p.shot('join-screen');
  await p.click(680, 423, 1000);
  return from;
}

// The game's own menu: save and exit, back to the lobby.
export async function leaveGame(p, name) {
  const from = here();
  await p.key('Escape', 1500);
  await p.click(400, 280, 3000);
  await realmSays(new RegExp(`${name} left`), { from, secs: 60 });
  await sleep(4000);
}

export async function inGame(p, secs = 120) {
  await p.do('waitfor ingame', { secs });
  say(`${p.name} is in the game`);
}
