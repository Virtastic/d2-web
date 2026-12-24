# Diablo II 1.14d for the browser, drawn with WebGPU, and its servers.
#
# The game, wasm64 (cmake/wasm-docker.sh runs a command in the builder image):
#   cmake/wasm-docker.sh cmake -S . -B build-wasm -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake
#   cmake/wasm-docker.sh cmake --build build-wasm --target d2_modern
#
# The dedicated server and the Battle.net realm, native programs for the host:
#   cmake -S . -B build-server -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/linux-clang.cmake -DOPEND2_SERVER=ON
#   ninja -C build-server d2host d2realm
# There is no native game.

cmake_minimum_required(VERSION 3.24)
project(OpenD2 LANGUAGES C CXX ASM)

option(OPEND2_COVERAGE
    "Instrument every unit for source coverage (clang: -fprofile-instr-generate -fcoverage-mapping). OpenD2/tools/coverage.sh runs the tests and reports per module. Not for release." OFF)
if(OPEND2_COVERAGE)
    add_compile_options(-fprofile-instr-generate -fcoverage-mapping)
    add_link_options(-fprofile-instr-generate)
else()
    # File names in the programs start at this folder, so a build is the same wherever it is made
    # and does not carry the builder's own paths. The coverage report needs the full ones.
    add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:-ffile-prefix-map=${CMAKE_SOURCE_DIR}/=>")
endif()

# A checked build of the servers and the test programs, never a release:
#   asan    AddressSanitizer and UndefinedBehaviorSanitizer on every unit and test program
#           (OpenD2/tools/sanitize.sh runs the tests under them)
#   ubsan   UndefinedBehaviorSanitizer alone
set(OPEND2_CHECKED "OFF" CACHE STRING "Checked build, never a release: OFF, asan or ubsan")
set(D2_CHECKED_VALUES OFF asan ubsan)
set_property(CACHE OPEND2_CHECKED PROPERTY STRINGS ${D2_CHECKED_VALUES})
if(NOT OPEND2_CHECKED IN_LIST D2_CHECKED_VALUES)
    message(FATAL_ERROR "OPEND2_CHECKED=${OPEND2_CHECKED}: expected OFF, asan or ubsan")
endif()
set(D2_SANITIZE "")
if(OPEND2_CHECKED STREQUAL "asan")
    set(D2_SANITIZE "address,undefined")
elseif(OPEND2_CHECKED STREQUAL "ubsan")
    set(D2_SANITIZE "undefined")
endif()
if(D2_SANITIZE)
    # Every report is logged and the run goes on (the runtime's halt_on_error decides).
    # alignment is off: the records of the archives, the saves and the network are packed, and an unaligned load is no defect on x86 or arm64. OpenD2/tools/sanitize-ignore.txt names
    # the functions that read past an object on purpose (a word-at-a-time scan).
    set(D2_SANITIZE_FLAGS -fsanitize=${D2_SANITIZE} -fno-omit-frame-pointer
        -fsanitize-recover=all -fno-sanitize=alignment
        -fsanitize-ignorelist=${CMAKE_SOURCE_DIR}/OpenD2/tools/sanitize-ignore.txt)
    add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:${D2_SANITIZE_FLAGS}>")
    add_link_options("-fsanitize=${D2_SANITIZE}")
    if(D2_SANITIZE MATCHES "address")
        # Fog's pools carve many blocks from one allocation, where AddressSanitizer sees no
        # bounds between them: take every Fog block from malloc instead (Fog/Memory.cpp).
        add_compile_definitions(OPEND2_SANITIZE_MALLOC=1)
    endif()
endif()

# Debug only: check the sprite cache's lists after every change (Source/D2CMP/Src/SpriteCacheCheck.h).
option(D2_SPRITECACHE_CHECK "Verify the sprite cache's lists after each change; abort at the first bad one" OFF)
if(D2_SPRITECACHE_CHECK)
    add_compile_definitions(D2_SPRITECACHE_CHECK=1)
endif()

if(NOT D2_LINUX_MODERN)
    message(FATAL_ERROR "Configure with -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake (the game) or cmake/linux-clang.cmake (the servers)")
endif()
include("${CMAKE_SOURCE_DIR}/cmake/linux-modern.cmake")
