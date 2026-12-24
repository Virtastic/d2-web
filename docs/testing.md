# Testing

## In a browser

`web/drive.mjs` plays a script through the browser build in a headless browser and reports what happened: whether the
script ended, console errors, and with `-gpucheck` how many pixels the WebGPU frame and the software frame differ by.

```sh
node web/drive.mjs --mpq <MPQ folder> --script web/scripts/1-trade.txt --out <folder> --args "-seed 1234 -gpucheck"
```

`web/scripts/` is the play path: a new character, trade, loot and a level, waypoint, portal, saving and loading after a
reload, the Den of Evil, the shops, the stash and the camp. `--browser firefox` runs it in Firefox. The other options
are at the top of `web/drive.mjs`, and the script's own verbs at the top of `UserScript.cpp`.

`web/regress.mjs` compares runs. The same script twice, on one clock and one seed, must give 0 differing state records
and 0 differing frames. It needs a build configured with `-DOPEND2_LOCKSTEP=ON`:

```sh
node web/regress.mjs --mpq <MPQ folder> --out <folder>
```

The page's own tests run under Node: `node --test web/*.test.mjs`.

## The native test programs

They run under CTest. Those that need the game's tables read the 1.14d MPQs from `OPEND2_TEST_DATA_DIR`, which defaults
to `OPEND2_TEST_DATA_DIR` or `D2_MPQ_DIR` from the environment at configure time. Without them they say they skipped.

```sh
cmake -S . -B build-server -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/linux-clang.cmake \
      -DOPEND2_SERVER=ON -DOPEND2_TEST_DATA_DIR=<MPQ folder>
ninja -C build-server d2_tests
ctest --test-dir build-server --output-on-failure
```

|Test|What it checks|
|-|-|
|`opend2_engine_test`|the engine's functions and tables: items, monsters, quests, skills, map generation|
|`opend2_drlg_test`|the seam between the Barracks and the Outer Cloister, on the engine's own tables|
|`opend2_server_test`|the server library's API, and a client's join over TCP ([server-api.md](server-api.md))|
|`d2realm_test`|the realm: accounts, characters, chat and games|
|`d2_win32posix_test`, `d2_sockets_test`, `d2_smem_test`, ...|the platform layer|

`ctest -L unit` runs what needs no game data. Most of them also build for the browser and run under Node
(`cmake/wasm-tests.cmake`).

Some engine cases state what a data table holds. MPQs of another 1.14d edition can differ there.

### Under the sanitizers

`-DOPEND2_CHECKED=asan` puts AddressSanitizer and UndefinedBehaviorSanitizer on every unit, `ubsan` the second alone.
Build in a folder of its own, then:

```sh
ninja -C build-san d2_tests
OpenD2/tools/sanitize.sh build-san
```

A clean run prints no report file. `OpenD2/tools/{asan,ubsan}.supp` and `sanitize-ignore.txt` name what 1.14d itself
does, a line each. `OpenD2/tools/coverage.sh` prints line and function coverage per module.

## The engine tests

`OpenD2/Server/test/engine` is one program with doctest cases. `engine_test_main.cpp` starts the server library on the
MPQs and runs the cases on the server's thread from the first tick, so a case can call any engine function the server
calls. A game and its seeds are each case's own step: `EngineTest::CreateGame` in `engine_test.h`. A new test is a new
`.cpp` beside the others.

The program takes doctest's arguments: `-tc='sweep*'` runs one case, `-ltc` lists them, `-s` prints passing checks too.

### Item rolling

`itemroll_test.cpp` makes items with the functions the game server uses, from fixed seeds, and writes each as one line:
the case, a digest (code, quality, level, file index, affixes, flags, sockets, seeds, stats) and the save file's
bitstream in hex. The cases cover templates (53 base items by quality, level and seed), generation contexts, every 13th
treasure class at three amounts of magic find, and the sources of indestructible items.

The `sweep:` case compares every line with `itemroll.golden`, 5,002 lines recorded from the original 1.14d for the same
cases. On a difference it names the first line, the field, and for the bitstream the bit. Do not write that file again
to make a change pass: a different roll is a different game.

|Variable|Meaning|
|-|-|
|`OD2_ITEMROLL_GOLDEN`|the file the sweep compares with (CTest sets it)|
|`OD2_ITEMROLL_CASES`|the case file the sweep runs (CTest sets it)|
|`OD2_ITEMROLL_OUT`|write this run's lines there too|
|`OD2_ITEMROLL_CASES_OUT`|write the case matrix this build makes there|
|`OD2_ITEMROLL_TRACE=1`|print each case's key before it rolls, so a halt names its case|

### Map generation

`drlg_golden_test.cpp` generates every level of all five acts for 101 seeds and compares each with the original's: the
level's type, seed and rectangle, every room with its flags, tiles and neighbours, and the roads of the wilderness.
`drlg.golden` keeps one hash per seed and level, 13,736 in all, so a difference names the seed and the level.

|Variable|Meaning|
|-|-|
|`OD2_DRLG_GOLDEN`|`drlg.golden` (CTest sets it)|
|`OD2_DRLG_SEEDS=<n>`|only the first n seeds|
|`OD2_DRLG_OUT`|write this run's lines, one JSON object per level|
|`OD2_DRLG_JSONL`|compare with a file of such lines instead, down to the room and the field|
