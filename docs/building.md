# Building

There are two builds of one source tree: the game, for the browser, and the servers with the tests, native on Linux.

## The game

```sh
cmake/wasm-docker.sh cmake -S . -B build-wasm -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake
cmake/wasm-docker.sh cmake --build build-wasm -j 6 --target d2_modern
```

`cmake/wasm-docker.sh` runs a command in Emscripten's image with the tree mounted, as you, so no compiler is needed on
the machine. Docker fetches the image the first time, and the first build fetches SDL3's source. Allow 8 GB of memory
and 5 GB of disk. The result is `build-wasm/opend2.js` and `build-wasm/opend2.wasm`.

|Variable|Meaning|
|-|-|
|`D2_WASM_IMAGE`|another builder image; the default is `emscripten/emsdk:6.0.5`. One with Ninja lets you add `-G Ninja`|
|`D2_FFMPEG_SRC`|an FFmpeg 6.1.2 source folder, for the videos. Without it the build has none. See [ffmpeg-build.README.md](../cmake/ffmpeg-build.README.md)|

## Crash reports

The browser's copy of the program carries no function names, so a stack trace from it reads `wasm-function[1234]`.
`build-wasm/opend2.js.symbols`, written by the same link, has one `index:name` a line:

```sh
grep '^1234:' build-wasm/opend2.js.symbols | c++filt
```

The names belong to that one build. Keep the file for as long as the build is out; `selfhost/pack` puts it beside the
package as `d2-host-<version>.symbols`. Functions named `byn$fpcast-emu$...` are the call adapters, one for the function
named after them.

Options for the configure step:

|Option|Meaning|
|-|-|
|`-DOPEND2_LOCKSTEP=ON`|links the state records in, for comparing two runs ([testing.md](testing.md))|
|`-DD2_SPRITECACHE_CHECK=ON`|checks the sprite cache's lists after each change and stops at the first bad one|

## Run it

```sh
node web/serve.mjs --mpq /path/to/your/mpq-folder
```

Then open `http://localhost:8114/web/`. The page has to come from a server that sends the cross-origin isolation headers
threads need, as `web/serve.mjs` and `web/host.mjs` do.

- `/web/?door` is the page where players choose their own game files, as a public server shows it.
- `/web/?args=-software` draws with the software renderer, which is the reference the WebGPU picture is checked
  against. `-gpucheck` draws with both and reports every differing pixel.

## The servers

`d2host` is the dedicated game server and `d2realm` the Battle.net realm. They need clang, CMake and Ninja or Make, and
no SDL.

```sh
cmake -S . -B build-server -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/linux-clang.cmake -DOPEND2_SERVER=ON
ninja -C build-server d2host d2realm
```

`D2_CLANG_SUFFIX=-18` picks `clang-18`. The server is also a library with a C API: [server-api.md](server-api.md).

|Option|Meaning|
|-|-|
|`-DOPEND2_SERVER=ON`|the servers, the library and their tests|
|`-DOPEND2_TEST_DATA_DIR=<folder>`|the MPQs for the tests that need the game's tables|
|`-DOPEND2_CHECKED=asan`|AddressSanitizer and UndefinedBehaviorSanitizer; `ubsan` for the second alone|
|`-DOPEND2_COVERAGE=ON`|coverage of the test programs (`OpenD2/tools/coverage.sh`)|
