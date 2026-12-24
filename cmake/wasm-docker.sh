#!/usr/bin/env bash
# Runs a command in the Emscripten builder image with the tree mounted at its own path, as the
# calling user, keeping Emscripten's library cache and ccache under build-wasm/.
#
#   cmake/wasm-docker.sh cmake -S . -B build-wasm -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake
#   cmake/wasm-docker.sh cmake --build build-wasm --target d2_modern
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
image="${D2_WASM_IMAGE:-emscripten/emsdk:6.0.5}"
mkdir -p "$root/build-wasm/.ccache"
run=(docker run --rm -u "$(id -u):$(id -g)" -v "$root:$root" -w "$root"
    -e HOME="$root/build-wasm" -e CCACHE_DIR="$root/build-wasm/.ccache"
    -e EM_CACHE="$root/build-wasm/.emcache")
# The videos' FFmpeg source, wherever it is kept: the configure step builds from it (cmake/ffmpeg-build.sh).
if [ -n "${D2_FFMPEG_SRC:-}" ]; then
    [ -x "$D2_FFMPEG_SRC/configure" ] || { echo "wasm-docker: D2_FFMPEG_SRC has no FFmpeg configure: $D2_FFMPEG_SRC" >&2; exit 2; }
    ffmpeg="$(cd "$D2_FFMPEG_SRC" && pwd)"
    run+=(-v "$ffmpeg:$ffmpeg:ro" -e D2_FFMPEG_SRC="$ffmpeg")
fi
if [ ! -d "$root/build-wasm/.emcache" ]; then
    "${run[@]}" "$image" cp -r /emsdk/upstream/emscripten/cache "$root/build-wasm/.emcache"
fi
# Mounted over the image's own cache: its emscripten config names that path and ignores EM_CACHE.
exec "${run[@]}" -v "$root/build-wasm/.emcache:/emsdk/upstream/emscripten/cache" "$image" "$@"
