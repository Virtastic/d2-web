# OpenD2

**Play Diablo II: Lord of Destruction 1.14d in your browser.** The game is C++ built to 64-bit WebAssembly and drawn with
WebGPU, with a dedicated game server and a Battle.net realm that anyone can host. By [Virtastic](https://virtastic.app).

[Website](https://opend2.com) · [Play](https://play.opend2.com) · [Discord](https://discord.gg/PzFfDkbSue) ·
[Issues](https://github.com/Virtastic/d2-web/issues) · [YouTube](https://www.youtube.com/@Virtastic-Apps) ·
[Patreon](https://www.patreon.com/virtastic) · [Ko-fi](https://ko-fi.com/virtastic)

![The game in a browser window](docs/screenshots/camp.png)

**Bring your own game.** There is no game data and no Blizzard program here. You need your own, legally owned copy of
Diablo II with Lord of Destruction. On the page you choose the folder it is in; the files are read in your browser and
stay on your computer.

> **What to expect.** All seven classes start and play, alone or together on a realm, with sound, music, saves and a
> wide view that fits the window. Nobody has yet played it through all five acts, so expect to find bugs, and please
> [report them](https://github.com/Virtastic/d2-web/issues). Weak graphics cards and phones are little tested.

## What it adds to the original

- **The picture:** drawn at your screen's own size and refresh rate, with finer figures, soft shadows, moving water,
  and fires and spells that light what is around them. It eases off by itself where the graphics card cannot keep up.
  The Picture button in the page's menu has the choices, the original look and colours for colour blindness among them.
- **Terror Zones:** once a character has beaten Baal, every 30 minutes another group of areas has monsters of that
  character's level, which give a quarter more experience. On unless switched off.
- **Off unless switched on:** more stash pages with a shared stash, gold picked up by walking over it, a loot filter, the
  ladder's items and the Pandemonium Event in every game, and six rare charms that break monsters' immunities. In single
  player you choose on the page; on a realm the host does, but the loot filter is always the player's own.

## What you need to play

- A browser with WebGPU on a computer: a current Chrome, Edge or other Chromium browser, or a current Firefox where
  WebGPU is on.
- The game's `.mpq` files, with the expansion. On play.opend2.com any patch level will do, because the server supplies
  the 1.14d patch. To host or build, you need a copy patched to 1.14d.
- Files from Diablo II: Resurrected do not work.

## Host it

Page and realm together, with one line on a Linux machine:

```sh
curl -fsSL https://opend2.com/install | bash
```

It prints a link to your admin page. There you choose a password, send in your game files and say who may play. The same
page runs the server afterwards: players and characters, the ladder and its seasons, chat channels, bans, backups,
restarts and updates.

Players make accounts on your realm, and their realm characters are kept on your server; so are their single-player
characters when it hosts the game files. What the line does, a public address with HTTPS and every setting:
[selfhost/README.md](selfhost/README.md).

## Build it

With Docker, Node.js 22 or later, and nothing else:

```sh
cmake/wasm-docker.sh cmake -S . -B build-wasm -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake
cmake/wasm-docker.sh cmake --build build-wasm -j 6 --target d2_modern
node web/serve.mjs --mpq /path/to/your/mpq-folder
```

Then open `http://localhost:8114/web/`. More in [docs/building.md](docs/building.md).

## Where things are

|Path|What|
|-|-|
|`Source/`|the game, module by module|
|`Source/D2WebGpu/`|the WebGPU renderer's side of the game|
|`Source/Win32Posix/`|the platform layer: files, threads, window, input, sound, sockets|
|`web/`|the page, the WebGPU renderer, the local server, and `drive.mjs`, which plays a script in a browser|
|`web/scripts/`|the play path: trade, loot, waypoint, portal, the Den, saves, the camp|
|`OpenD2/Server/`|the dedicated server, the server library, the realm and their tests|
|`OpenD2/Replay/`|the state records that compare two runs|
|`selfhost/`|the images, the package and the installer|
|`docs/`|[building](docs/building.md), [testing](docs/testing.md), [layout](docs/layout.md), [the server library](docs/server-api.md)|

The browser build is the game. The servers are native Linux programs built from the same source. Where the code leaves
the original game's behaviour on purpose, such as a check on what a client sends, a comment says so.

[CONTRIBUTING.md](CONTRIBUTING.md) says how to help, [SECURITY.md](SECURITY.md) how to report a vulnerability.

## The version before this one

Until December 2026 this repository held a different engine, for Diablo II 1.13c. It is in the history, up to release
v0.1.104. Its accounts and saved characters do not carry over.

## License

OpenD2 is under the [GNU AGPL v3](LICENSE) or later. The source it started from came under the MIT License, whose
notice is in [LICENSE.MIT](LICENSE.MIT) and stays with every copy. [NOTICE](NOTICE) lists the parts that keep their own
licenses. None of this gives anybody rights in Diablo II itself, which belongs to Blizzard Entertainment.

Diablo and Blizzard Entertainment are trademarks of Blizzard Entertainment, Inc. This project is not affiliated with or
endorsed by Blizzard.
