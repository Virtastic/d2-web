#!/usr/bin/env bash
# Builds the few parts of FFmpeg the Bink and Smacker videos need, as static libraries, from a
# source folder of your own. Run on the host; see cmake/ffmpeg-build.README.md.
#
#   FFMPEG_SRC=<ffmpeg source folder> cmake/ffmpeg-build.sh     -> build-wasm/ffmpeg/
#
# The source folder is only read: a copy of it is configured and built, in the builder image
# (cmake/wasm-docker.sh). Configure the game again afterwards. D2_FFMPEG_OUT names another output
# folder, D2_JOBS sets the compile jobs (6).
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
src="${FFMPEG_SRC:-}"
if [ -z "$src" ] || [ ! -x "$src/configure" ]; then
    echo "ffmpeg-build: set FFMPEG_SRC to an FFmpeg source folder (no configure in '$src')." >&2
    echo "ffmpeg-build: without it the game builds with video stubs and skips every cinematic." >&2
    exit 1
fi
out="${D2_FFMPEG_OUT:-$root/build-wasm/ffmpeg}"
jobs="${D2_JOBS:-6}"

# Only what this script writes: the folder may be one the builder named.
rm -rf "$out/src" "$out/lib" "$out/include"
mkdir -p "$out/src"
# The copy leaves out anything an earlier in-tree build left in the source folder.
tar -C "$src" -cf - --exclude='.git' --exclude='*.o' --exclude='*.a' --exclude='*.d' --exclude='*.so*' \
    --exclude='./config.h' --exclude='./config.asm' --exclude='./config_components.h' \
    --exclude='./config_components.asm' --exclude='./ffbuild/config.mak' --exclude='./ffbuild/config.sh' \
    --exclude='./ffbuild/config.log' --exclude='./libavutil/avconfig.h' --exclude='./libavutil/ffversion.h' \
    --exclude='./libavcodec/bsf_list.c' --exclude='./libavcodec/codec_list.c' \
    --exclude='./libavcodec/parser_list.c' --exclude='./libavformat/demuxer_list.c' \
    --exclude='./libavformat/muxer_list.c' --exclude='./libavformat/protocol_list.c' . | tar -C "$out/src" -xf -

# No assembly: plain C for wasm.
configure=(./configure "--prefix=$out" --disable-everything --disable-autodetect --disable-programs
    --disable-doc --disable-network --disable-avdevice --disable-avfilter --disable-postproc
    --disable-asm --disable-stripping --disable-debug --enable-static --disable-shared --enable-pthreads
    --enable-avformat --enable-avcodec --enable-swscale --enable-swresample
    --enable-demuxer=bink,smacker --enable-decoder=bink,binkaudio_dct,binkaudio_rdft,smacker,smackaud)

# -m64 -pthread as cmake/wasm-emscripten.cmake compiles the game.
configure+=(--enable-cross-compile --target-os=none --arch=x86_32 --cc=emcc --cxx=em++ --ld=emcc
    --ar=emar --ranlib=emranlib --nm=/emsdk/upstream/bin/llvm-nm
    '--extra-cflags=-m64 -pthread' '--extra-ldflags=-m64 -pthread')
# Inside the builder image (the game's configure step) there is nothing to wrap.
if command -v emcc >/dev/null; then run=(); else run=("$root/cmake/wasm-docker.sh"); fi

"${run[@]}" sh -c 'cd "$1" && shift && "$@"' sh "$out/src" "${configure[@]}" >"$out/configure.log" 2>&1 ||
    { tail -20 "$out/configure.log" "$out/src/ffbuild/config.log" >&2; exit 1; }
grep '^License' "$out/configure.log"
if ! grep -q '^License: LGPL' "$out/configure.log"; then
    echo "ffmpeg-build: the configured licence is not the LGPL" >&2
    exit 1
fi
"${run[@]}" sh -c 'make -C "$1" -j"$2" && make -C "$1" install' sh "$out/src" "$jobs" >"$out/make.log" 2>&1 ||
    { tail -30 "$out/make.log" >&2; exit 1; }
cp "$out/src/COPYING.LGPLv2.1" "$out/"
cat "$out/src/VERSION" >"$out/VERSION" 2>/dev/null || cat "$out/src/RELEASE" >"$out/VERSION"
echo "ffmpeg-build: FFmpeg $(cat "$out/VERSION") in $out"
