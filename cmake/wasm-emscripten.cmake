# The browser build: the POSIX build (cmake/linux-modern.cmake) compiled to wasm64 by Emscripten.
#
#   cmake -S . -B build-wasm -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake
#   cmake --build build-wasm --target d2_modern
#
# wasm64, not wasm32: the tree's 64-bit branches are the maintained ones off Windows, and the
# pointer-carrying records there already have their 64-bit layouts.
# The game keeps its blocking main loop, so main() runs on a pthread (PROXY_TO_PTHREAD, set with
# the link in linux-modern.cmake) and the page's own thread stays free to present and take input.

set(D2_LINUX_MODERN ON CACHE BOOL "The POSIX build (cmake/linux-modern.cmake)" FORCE)
set(D2_WEB ON CACHE BOOL "The browser build" FORCE)
set(OPEND2_FFMPEG_INCLUDE "/nonexistent" CACHE PATH "No FFmpeg in the browser build" FORCE)

if(NOT DEFINED ENV{EMSDK})
    message(FATAL_ERROR "wasm-emscripten: EMSDK is not set (source emsdk_env.sh)")
endif()

# -O2: unoptimised wasm is several times slower and its frames several times deeper. The original's
# methods test `this` for null, which an optimiser may otherwise take as never true.
set(CMAKE_C_FLAGS_INIT   "-m64 -pthread -O2 -fno-delete-null-pointer-checks")
set(CMAKE_CXX_FLAGS_INIT "-m64 -pthread -O2 -fno-delete-null-pointer-checks")
set(CMAKE_ASM_FLAGS_INIT "-m64 -pthread")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-m64 -pthread")

include("$ENV{EMSDK}/upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake")
set(CMAKE_SYSTEM_PROCESSOR wasm64)
set(CMAKE_SIZEOF_VOID_P 8)

# CMake knows no rescanned link group for wasm-ld, which needs none: the server's module
# libraries (cmake/server-library.cmake) are named in one.
set(CMAKE_CXX_LINK_GROUP_USING_RESCAN "LINKER:--start-group" "LINKER:--end-group")
set(CMAKE_CXX_LINK_GROUP_USING_RESCAN_SUPPORTED TRUE)
# The same file links the server library's own units into one object, outside CMake's flags.
set(D2_CROSS_LINK_FLAGS -m64 -pthread)
# The tests that are node scripts run where CTest does (cmake/tests.cmake), not in the builder image.
set(OPEND2_NODE node CACHE FILEPATH "Node.js, for the TypeScript tools")
