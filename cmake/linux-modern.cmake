# The shared game code and the platform layer (Source/Win32Posix), for both toolchains:
# cmake/wasm-emscripten.cmake, the game for the browser, and cmake/linux-clang.cmake, the servers
# and the tests, native. Included from CMakeLists.txt.
#
# Targets:
#   d2_modern              the game ("opend2"), the browser build only, outside `all`.
#   d2_modern_objs, d2_uni_objs, d2_win32posix(_kernel)   what it is linked from.
#   d2host                 with OPEND2_SERVER: the dedicated server (cmake/linux-server.cmake).
#   the layer's unit tests (d2_win32posix_test, d2_sockets_test, d2_smem_test, ...).

# How the browser build's programs are linked: what the game ships with, and what its test
# programs (cmake/wasm-tests.cmake) are linked with too, so they test the same code.
if(D2_WEB)
    set(D2_WEB_CODEGEN_LINK_OPTIONS
        -O2 -g2 -sWASMFS -sFORCE_FILESYSTEM -sPROXY_TO_PTHREAD -sPTHREAD_POOL_SIZE=8
        -sSTACK_SIZE=8MB -sALLOW_MEMORY_GROWTH -sINITIAL_MEMORY=512MB -sMAXIMUM_MEMORY=4GB
        # The game calls through pointers of other signatures (a callback whose result
        # or spare arguments the caller ignores), which every native calling convention takes.
        # 20 is the most arguments a function in the table takes.
        -sEMULATE_FUNCTION_POINTER_CASTS "-sBINARYEN_EXTRA_PASSES=--pass-arg=max-func-params@20"
        # Nothing below 64 KB: Win32 takes a pointer under it for an atom or a resource number.
        -sGLOBAL_BASE=65536
        -Wno-pthreads-mem-growth -sASSERTIONS=1 -sSTACK_OVERFLOW_CHECK=1)
endif()

option(OPEND2_SERVER
    "Also build the dedicated server (d2host) from the server modules, every unit of it compiled with D2_TARGET_SERVER=1." OFF)

# char is signed. arm64 Linux makes it unsigned, and the game reads signed counts and offsets through char (the RLE blitters' runs, ...).
add_compile_options(-fsigned-char)
# The target axes reach every C++ and Objective-C++ unit, the ones that are not given d2_platform.h
# too (the Win32Posix layer reads only its own host headers): D2Arch.h detects them.
add_compile_options("$<$<COMPILE_LANGUAGE:CXX,OBJCXX>:SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/D2Arch.h>")

# The compiler's own flags.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    set(D2_LINUX_CC_FLAGS -Wno-write-strings -fmax-errors=0)
    set(D2_LINUX_SHORTEN_FLAGS)
else()
    set(D2_LINUX_CC_FLAGS -fpascal-strings -Wno-writable-strings -ferror-limit=0)
    set(D2_LINUX_SHORTEN_FLAGS -Wshorten-64-to-32)
endif()
# The game reads one record through another's type (Storm's list links as each element's own fields, 16-bit stores into 32-bit flags). An
# optimised build (-O2, both compilers) would reorder those accesses: SComp's Huffman tree then
# faults. At -O0 it changes nothing.
list(APPEND D2_LINUX_CC_FLAGS -fno-strict-aliasing)

if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(aarch64|arm64)$")
    set(D2_LINUX_ARCH ARM64)
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    set(D2_LINUX_ARCH X64)
elseif(D2_WEB)
    set(D2_LINUX_ARCH WASM64)
else()
    message(FATAL_ERROR "linux-modern: unsupported architecture ${CMAKE_SYSTEM_PROCESSOR} (x86_64 or aarch64)")
endif()

set(D2_MODERN_MODULES
    D2Common D2CMP D2Lang D2Game D2Client Fog Storm D2Win D2gfx D2Sound D2Net D2Launch D2Hell
    D2Multi D2MCPClient Bnclient Game)
set(D2_MODERN_SOURCES)
foreach(m IN LISTS D2_MODERN_MODULES)
    file(GLOB_RECURSE _m_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false
        "${CMAKE_SOURCE_DIR}/Source/${m}/*.cpp")
    list(APPEND D2_MODERN_SOURCES ${_m_sources})
    if(EXISTS "${CMAKE_SOURCE_DIR}/Source/globals/${m}.cpp")
        list(APPEND D2_MODERN_SOURCES "${CMAKE_SOURCE_DIR}/Source/globals/${m}.cpp")
    endif()
endforeach()
list(APPEND D2_MODERN_SOURCES "${CMAKE_SOURCE_DIR}/Source/globals/globals.cpp")
list(APPEND D2_MODERN_SOURCES "${CMAKE_SOURCE_DIR}/OpenD2/d2_static_init.cpp")

list(REMOVE_DUPLICATES D2_MODERN_SOURCES)
list(SORT D2_MODERN_SOURCES)

file(GLOB_RECURSE _modern_headers CONFIGURE_DEPENDS LIST_DIRECTORIES false
    "${CMAKE_SOURCE_DIR}/Source/*.h")
list(FILTER _modern_headers EXCLUDE REGEX
    "^${CMAKE_SOURCE_DIR}/Source/(Win32Posix|D2Uni)/")
set(D2_MODERN_INCLUDE_DIRS "${CMAKE_SOURCE_DIR}")
foreach(h IN LISTS _modern_headers)
    get_filename_component(_dir "${h}" DIRECTORY)
    list(APPEND D2_MODERN_INCLUDE_DIRS "${_dir}")
endforeach()
list(REMOVE_DUPLICATES D2_MODERN_INCLUDE_DIRS)

# -g and no -O, -fwrapv, d2_platform.h forced ahead of every unit and the warnings.
function(d2_modern_game_setup _target)
    set_target_properties(${_target} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS ON)
    target_include_directories(${_target} PRIVATE ${D2_MODERN_INCLUDE_DIRS})
    target_compile_definitions(${_target} PRIVATE D2_TARGET_CLIENT=1)
    target_compile_options(${_target} PRIVATE
        -g -fwrapv ${D2_LINUX_CC_FLAGS}
        ${D2_LINUX_SHORTEN_FLAGS} -Wno-ignored-attributes -Wno-deprecated-declarations
        "SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h"
        -Werror=implicit-function-declaration)
endfunction()

add_library(d2_modern_objs OBJECT EXCLUDE_FROM_ALL ${D2_MODERN_SOURCES})
d2_modern_game_setup(d2_modern_objs)
if(D2_WEB)
    # Built with -O2 (cmake/wasm-emscripten.cmake). Each of these defines an inline function other
    # units call, which an optimised build drops once its own calls are inlined.
    set_source_files_properties(
        "${CMAKE_SOURCE_DIR}/Source/D2Game/Objects/ObjectsMode.cpp"
        "${CMAKE_SOURCE_DIR}/Source/D2Game/Quests/QUESTS.cpp"
        "${CMAKE_SOURCE_DIR}/Source/D2Game/Skills/SkillsServer.cpp"
        PROPERTIES COMPILE_OPTIONS -fno-inline)
endif()

# The state records of a lockstep run (OpenD2/Replay/ReplayLockstep.cpp): the replay serializer
# linked into the game, for comparing one session between two builds. A development build only.
option(OPEND2_LOCKSTEP "Link the replay serializer into d2_modern, for lockstep comparisons between builds." OFF)
set(_lockstep_objs)
if(OPEND2_LOCKSTEP)
    file(GLOB _lockstep_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false
        "${CMAKE_SOURCE_DIR}/OpenD2/Replay/*.cpp" "${CMAKE_SOURCE_DIR}/OpenD2/Replay/generated/*.cpp")
    file(GLOB _lockstep_zstd CONFIGURE_DEPENDS LIST_DIRECTORIES false
        "${CMAKE_SOURCE_DIR}/3rdparty/zstd/common/*.c"
        "${CMAKE_SOURCE_DIR}/3rdparty/zstd/compress/*.c"
        "${CMAKE_SOURCE_DIR}/3rdparty/zstd/decompress/*.c")
    add_library(d2_lockstep_objs OBJECT EXCLUDE_FROM_ALL ${_lockstep_sources})
    d2_modern_game_setup(d2_lockstep_objs)
    add_library(d2_lockstep_zstd OBJECT EXCLUDE_FROM_ALL ${_lockstep_zstd})
    target_compile_definitions(d2_lockstep_zstd PRIVATE ZSTD_DISABLE_ASM=1 XXH_NAMESPACE=ZSTD_)
    target_compile_options(d2_lockstep_zstd PRIVATE -O2 -w)
    set(_lockstep_objs $<TARGET_OBJECTS:d2_lockstep_objs> $<TARGET_OBJECTS:d2_lockstep_zstd>)
endif()

file(GLOB _uni_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false "${CMAKE_SOURCE_DIR}/Source/D2Uni/Src/*.cpp")
if(D2_WEB)
    # The WebGPU renderer, built beside D2Uni, whose slots and settings it shares.
    file(GLOB _webgpu_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false "${CMAKE_SOURCE_DIR}/Source/D2WebGpu/Src/*.cpp")
    list(APPEND _uni_sources ${_webgpu_sources})
endif()

# ---- Win32Posix and the link ----
file(GLOB _posix_all CONFIGURE_DEPENDS LIST_DIRECTORIES false
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/*.cpp")
set(_posix_kernel ${_posix_all})
list(FILTER _posix_kernel INCLUDE REGEX "/Win32Posix/Kernel[^/]*\\.cpp$")
set(_posix_rest ${_posix_all})
list(FILTER _posix_rest EXCLUDE REGEX "/Win32Posix/Kernel[^/]*\\.cpp$")
# A script's verbs that look at the game's state: only the game itself has what they call.
set(_posix_game "${CMAKE_SOURCE_DIR}/Source/Win32Posix/ScriptGame.cpp")
list(REMOVE_ITEM _posix_rest "${_posix_game}")
set(_posix_system_only "${CMAKE_SOURCE_DIR}/Source/Win32Posix/SocketsBsd.cpp")
foreach(_src IN LISTS _posix_all)
    file(STRINGS "${_src}" _reads_host REGEX "#include \"Source/Win32Posix/Win32Posix(Host|KernelPriv)\\.h\"" LIMIT_COUNT 1)
    if(NOT _reads_host AND NOT _src IN_LIST _posix_system_only)
        set_source_files_properties("${_src}" PROPERTIES
            COMPILE_OPTIONS "-include;${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")
    endif()
endforeach()

function(d2_win32posix_setup _target)
    set_target_properties(${_target} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS ON)
    target_include_directories(${_target} PRIVATE "${CMAKE_SOURCE_DIR}")
    target_compile_definitions(${_target} PRIVATE D2_TARGET_CLIENT=1)
    target_compile_options(${_target} PRIVATE
        -g -fwrapv ${D2_LINUX_CC_FLAGS} ${D2_LINUX_SHORTEN_FLAGS} -Wno-ignored-attributes
        -Wno-deprecated-declarations -Werror=implicit-function-declaration)
endfunction()

add_library(d2_win32posix_kernel OBJECT EXCLUDE_FROM_ALL ${_posix_kernel})
d2_win32posix_setup(d2_win32posix_kernel)

find_package(Threads REQUIRED)

# FFmpeg built by cmake/ffmpeg-build.sh into this build folder is linked statically.
set(D2_FFMPEG_ROOT "${CMAKE_BINARY_DIR}/ffmpeg" CACHE PATH "Static FFmpeg from cmake/ffmpeg-build.sh")
set(_d2_ffmpeg_static)
# The browser build's videos: from D2_FFMPEG_SRC, an FFmpeg source folder, this step builds what is
# missing. Without either the game is built without videos; a source that does not build stops it.
if(D2_WEB AND NOT EXISTS "${D2_FFMPEG_ROOT}/lib/libavcodec.a")
    set(D2_FFMPEG_SRC "$ENV{D2_FFMPEG_SRC}" CACHE PATH "FFmpeg source folder for the videos" FORCE)
    if(D2_FFMPEG_SRC)
        message(STATUS "Building FFmpeg's Bink and Smacker parts from ${D2_FFMPEG_SRC}")
        execute_process(COMMAND ${CMAKE_COMMAND} -E env "FFMPEG_SRC=${D2_FFMPEG_SRC}" "D2_FFMPEG_OUT=${D2_FFMPEG_ROOT}"
            bash "${CMAKE_SOURCE_DIR}/cmake/ffmpeg-build.sh")
        if(NOT EXISTS "${D2_FFMPEG_ROOT}/lib/libavcodec.a")
            message(FATAL_ERROR "FFmpeg did not build from D2_FFMPEG_SRC=${D2_FFMPEG_SRC}: "
                "see cmake/ffmpeg-build.README.md.")
        endif()
    else()
        message(WARNING "No D2_FFMPEG_SRC: this build plays no videos (cmake/ffmpeg-build.README.md).")
    endif()
endif()
if(EXISTS "${D2_FFMPEG_ROOT}/lib/libavcodec.a")
    set(_d2_ffmpeg ON)
    foreach(_lib avformat avcodec swscale swresample avutil)
        list(APPEND _d2_ffmpeg_static "${D2_FFMPEG_ROOT}/lib/lib${_lib}.a")
    endforeach()
    message(STATUS "Bink and Smacker on FFmpeg, linked statically from ${D2_FFMPEG_ROOT}")
    set(_media_stubs)
else()
    message(STATUS "No FFmpeg (cmake/ffmpeg-build.sh): Bink and Smacker are stubs, every video is skipped")
    set(_media_stubs
        "${CMAKE_SOURCE_DIR}/3rdparty/modernstubs/bink_stub.cpp"
        "${CMAKE_SOURCE_DIR}/3rdparty/modernstubs/smack_stub.cpp")
endif()

add_library(d2_modern_link_deps OBJECT EXCLUDE_FROM_ALL
    ${_media_stubs}
    "${CMAKE_SOURCE_DIR}/3rdparty/modernstubs/crashy_posix.cpp"
    "${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_ijl.cpp")
d2_win32posix_setup(d2_modern_link_deps)
target_include_directories(d2_modern_link_deps PRIVATE ${D2_MODERN_INCLUDE_DIRS})
target_include_directories(d2_modern_link_deps SYSTEM PRIVATE "${CMAKE_SOURCE_DIR}/3rdparty/stb")
set_source_files_properties("${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_ijl.cpp" PROPERTIES COMPILE_OPTIONS -Wno-unused-function)

if(D2_WEB)
    # SDL3 is Emscripten's port.
    add_library(SDL3::SDL3 INTERFACE IMPORTED)
    set_target_properties(SDL3::SDL3 PROPERTIES
        INTERFACE_COMPILE_OPTIONS "--use-port=sdl3" INTERFACE_LINK_OPTIONS "--use-port=sdl3")
    set(SDL3_FOUND TRUE)
else()
    find_package(SDL3 CONFIG QUIET)
endif()
if(SDL3_FOUND)
    add_library(d2_uni_objs OBJECT EXCLUDE_FROM_ALL ${_uni_sources})
    d2_modern_game_setup(d2_uni_objs)
    target_link_libraries(d2_uni_objs PRIVATE SDL3::SDL3)
    if(_posix_rest)
        add_library(d2_win32posix OBJECT EXCLUDE_FROM_ALL ${_posix_rest})
        d2_win32posix_setup(d2_win32posix)
        target_link_libraries(d2_win32posix PRIVATE SDL3::SDL3)
        set(_posix_rest_objs $<TARGET_OBJECTS:d2_win32posix>)
    endif()
    if(_d2_ffmpeg)
        add_library(d2_modern_media OBJECT EXCLUDE_FROM_ALL
            "${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_bink.cpp"
            "${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_smack.cpp"
            "${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_media.cpp"
            "${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_ffmpeg.cpp"
            "${CMAKE_SOURCE_DIR}/OpenD2/x64/d2_pcmout.cpp")
        d2_win32posix_setup(d2_modern_media)
        target_include_directories(d2_modern_media SYSTEM PRIVATE "${D2_FFMPEG_ROOT}/include")
        target_compile_definitions(d2_modern_media PRIVATE D2_FFMPEG_STATIC)
        target_link_libraries(d2_modern_media PRIVATE SDL3::SDL3)
        set(_media_objs $<TARGET_OBJECTS:d2_modern_media>)
    endif()
    # The game is the browser's only; a host build has the test programs below.
    if(D2_WEB)
        add_library(d2_script_game OBJECT EXCLUDE_FROM_ALL "${_posix_game}")
        d2_win32posix_setup(d2_script_game)
        add_executable(d2_modern EXCLUDE_FROM_ALL $<TARGET_OBJECTS:d2_script_game>
            $<TARGET_OBJECTS:d2_modern_objs> $<TARGET_OBJECTS:d2_uni_objs> $<TARGET_OBJECTS:d2_win32posix_kernel>
            ${_posix_rest_objs} $<TARGET_OBJECTS:d2_modern_link_deps> ${_media_objs} ${_lockstep_objs})
        set_target_properties(d2_modern PROPERTIES OUTPUT_NAME "opend2")
        target_link_libraries(d2_modern PRIVATE ${_d2_ffmpeg_static} SDL3::SDL3
            Threads::Threads ${CMAKE_DL_LIBS} m)
        set_target_properties(d2_modern PROPERTIES ENABLE_EXPORTS ON)
        # The game's blocking main() on a pthread, the page's thread free for the canvas and input;
        # WasmFS for the archives (ranged fetches) and the saves (OPFS).
        # -g1 in place of the -g2 the test programs keep: no name section in the file the browser
        # loads (a seventh of it). The names go beside it instead, to opend2.js.symbols, one
        # "index:name" a line, for reading a trap's stack (docs/building.md).
        # Taken out of the list: a later -g1 does not undo -g2.
        set(_game_link_options ${D2_WEB_CODEGEN_LINK_OPTIONS})
        list(REMOVE_ITEM _game_link_options -g2)
        target_link_options(d2_modern PRIVATE ${_game_link_options} -g1 --emit-symbol-map
            # Quitting: WebHost.cpp's wrappers tell the page, which stops the threads.
            -Wl,--wrap=exit -Wl,--wrap=_exit
            -sENVIRONMENT=web,worker -sMODULARIZE -sEXPORT_NAME=createDiablo2
            -sEXPORTED_FUNCTIONS=_main,_WebHost_Shared,_WebAudio_Shared -sEXPORTED_RUNTIME_METHODS=wasmMemory,FS,ENV,PThread
            # How the archives are read from the server (in place of Emscripten's fetch backend).
            "--js-library=${CMAKE_SOURCE_DIR}/Source/Win32Posix/WebArchive.js"
            "--js-library=${CMAKE_SOURCE_DIR}/Source/Win32Posix/WebArchiveWarm.js")
        set_property(TARGET d2_modern APPEND PROPERTY LINK_DEPENDS
            "${CMAKE_SOURCE_DIR}/Source/Win32Posix/WebArchive.js"
            "${CMAKE_SOURCE_DIR}/Source/Win32Posix/WebArchiveWarm.js")
    endif()

    add_executable(d2_directsound_test EXCLUDE_FROM_ALL
        "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/DirectSoundTest.cpp"
        "${CMAKE_SOURCE_DIR}/Source/Win32Posix/DirectSound.cpp"
        $<TARGET_OBJECTS:d2_win32posix_kernel>)
    d2_win32posix_setup(d2_directsound_test)
    target_link_libraries(d2_directsound_test PRIVATE SDL3::SDL3 Threads::Threads ${CMAKE_DL_LIBS})
    set_source_files_properties("${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/DirectSoundTest.cpp" PROPERTIES
        COMPILE_OPTIONS "-include;${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")
else()
    message(STATUS "linux-modern: no SDL3; d2_directsound_test is not defined")
endif()

add_executable(d2_sockets_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/SocketsTest.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Sockets.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/SocketsBsd.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_sockets_test)
target_link_libraries(d2_sockets_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
set_source_files_properties("${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/SocketsTest.cpp" PROPERTIES
    COMPILE_OPTIONS "-include;${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")

add_executable(d2_win32posix_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/KernelTest.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_win32posix_test)
set_target_properties(d2_win32posix_test PROPERTIES ENABLE_EXPORTS ON)
target_link_libraries(d2_win32posix_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

add_executable(d2_mpqdir_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/MpqDirTest.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_mpqdir_test)
target_link_libraries(d2_mpqdir_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

add_executable(d2_smem_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/SMemTest.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Storm/Source/SMem.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Storm/Source/SMemOps.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_smem_test)
target_include_directories(d2_smem_test PRIVATE ${D2_MODERN_INCLUDE_DIRS})
target_compile_options(d2_smem_test PRIVATE
    "SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")
target_link_libraries(d2_smem_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

add_executable(d2_fogmem_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/FogMemoryTest.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Fog/Memory.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_fogmem_test)
target_include_directories(d2_fogmem_test PRIVATE ${D2_MODERN_INCLUDE_DIRS})
target_compile_options(d2_fogmem_test PRIVATE
    "SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")
target_link_libraries(d2_fogmem_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

file(GLOB _d2_scomp_codec_sources LIST_DIRECTORIES false
    "${CMAKE_SOURCE_DIR}/Source/Storm/3rdparty/zlib/*.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Storm/3rdparty/PKWARE/*.cpp")
add_executable(d2_scomp_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/SCompTest.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Runtime.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Storm/Source/SComp.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Storm/Source/SMem.cpp"
    "${CMAKE_SOURCE_DIR}/Source/Storm/Source/SMemOps.cpp"
    ${_d2_scomp_codec_sources}
    "${CMAKE_SOURCE_DIR}/Source/globals/Storm.cpp"
    "${CMAKE_SOURCE_DIR}/Source/globals/globals.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_scomp_test)
target_include_directories(d2_scomp_test PRIVATE ${D2_MODERN_INCLUDE_DIRS})
target_compile_options(d2_scomp_test PRIVATE
    "SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")
target_link_libraries(d2_scomp_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

add_executable(d2_win32posix_crt_test EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/CrtTest.cpp"
    $<TARGET_OBJECTS:d2_win32posix_kernel>)
d2_win32posix_setup(d2_win32posix_crt_test)
target_link_libraries(d2_win32posix_crt_test PRIVATE Threads::Threads ${CMAKE_DL_LIBS})

include("${CMAKE_SOURCE_DIR}/cmake/tests.cmake")
d2_add_layer_tests()

if(OPEND2_SERVER)
    include("${CMAKE_SOURCE_DIR}/cmake/linux-server.cmake")
endif()

if(D2_WEB)
    include("${CMAKE_SOURCE_DIR}/cmake/wasm-tests.cmake")
endif()
