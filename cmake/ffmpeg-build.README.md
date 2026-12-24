# FFmpeg for the videos

The game's cinematics are Bink files. `OpenD2/x64/` decodes them with FFmpeg. In the browser
FFmpeg is linked statically, built by `ffmpeg-build.sh` from a source folder you supply. Neither its
source nor its libraries are part of this tree. One command configures the build and, the first time,
builds FFmpeg into `build-wasm/ffmpeg`:

    D2_FFMPEG_SRC=/path/to/ffmpeg-6.1.2 cmake/wasm-docker.sh cmake -S . -B build-wasm \
        -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake

Without the libraries and without `D2_FFMPEG_SRC` the game is built without videos: it says so when
configured, and every video is skipped.

## Version and licence

Built and tested with FFmpeg 6.1.2. FFmpeg is licensed under the GNU Lesser General Public License,
version 2.1 or later; the script configures no GPL or non-free part and stops if FFmpeg reports any
other licence. The licence text is copied to `<build folder>/ffmpeg/COPYING.LGPLv2.1`.

Because the linking is static, whoever hands out a build made this way must also hand out what the
LGPL asks: the licence, the FFmpeg source used (with this script, which is how it was configured),
and the means to relink the program against a changed FFmpeg.

Parts enabled: the `bink` and `smacker` demuxers; the `bink`, `binkaudio_dct`, `binkaudio_rdft`,
`smacker` and `smackaud` decoders; libavutil, libswscale and libswresample. No network, no
programs, no protocols, no assembly.
