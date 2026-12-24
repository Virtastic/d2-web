# The game server as a library: opend2_server, with the C API of
# OpenD2/Server/include/opend2/server.h and nothing else exported.
#
# Included by cmake/linux-server.cmake after it defined:
#   D2_SERVER_LIB_PLATFORM_SOURCES  sources the platform adds to the library's own units
#   D2_SERVER_LIB_GROUP             the module libraries, linked as one rescanned group
#   D2_SERVER_LIB_SYSTEM_LIBS       what the platform links after them
#   D2_SERVER_LIB_SETUP             a function that sets a target's compile options (optional)
#   D2_SERVER_LIB_COMPILE_LIBS      libraries the units take compile settings from (optional)
#
# Targets:
#   opend2_server_objs     the library's own units (the API, the realm bridge, the server row)
#   opend2_server_native   its plain C units on the system's own headers (the IPv6 front)
#   opend2_server          the shared library (.so)
#   opend2_server_static   libopend2_server.a: the units as one object, then every module
#                             archive's members, in one archive
#   opend2_server_test     the C test with a fake realm (OpenD2/Server/test)
#   opend2_drlg_test       map generation checks that need the tables (OpenD2/Server/test)
#   d2host                    the default host, linked against the static library
#
#   ninja opend2_server opend2_server_static d2host opend2_server_test

set(D2_SERVER_LIB_DIR "${CMAKE_SOURCE_DIR}/OpenD2/Server")
set(D2_SERVER_LIB_SYMBOLS "${D2_SERVER_LIB_DIR}/opend2_server.syms")

file(GLOB _srvlib_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false "${D2_SERVER_LIB_DIR}/*.cpp")
list(SORT _srvlib_sources)
if(OPEND2_SERVER_HOST)
    list(FILTER _srvlib_sources EXCLUDE REGEX "/Server/ServerHost\\.cpp$")
    list(APPEND _srvlib_sources "${OPEND2_SERVER_HOST}")
endif()
add_library(opend2_server_objs OBJECT EXCLUDE_FROM_ALL ${_srvlib_sources} ${D2_SERVER_LIB_PLATFORM_SOURCES})
if(D2_SERVER_LIB_SETUP)
    cmake_language(CALL ${D2_SERVER_LIB_SETUP} opend2_server_objs)
endif()
if(D2_SERVER_LIB_COMPILE_LIBS)
    target_link_libraries(opend2_server_objs PRIVATE ${D2_SERVER_LIB_COMPILE_LIBS})
endif()
set_target_properties(opend2_server_objs PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_compile_definitions(opend2_server_objs PRIVATE OD2_SERVER_BUILD=1)
target_include_directories(opend2_server_objs PRIVATE "${CMAKE_SOURCE_DIR}")

# The library's C units: built on the system's own headers, without the Win32 surface the other
# units are compiled against (the IPv6 front needs the system's IPv6 socket records).
file(GLOB _srvlib_native_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false "${D2_SERVER_LIB_DIR}/*.c")
add_library(opend2_server_native OBJECT EXCLUDE_FROM_ALL ${_srvlib_native_sources})
set_target_properties(opend2_server_native PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(opend2_server_native PRIVATE "${CMAKE_SOURCE_DIR}")

# The exported names, one per line, for the linkers' export lists.
file(STRINGS "${D2_SERVER_LIB_SYMBOLS}" _srvlib_exports REGEX "^rd_")

# ---- the shared library ----
add_library(opend2_server SHARED EXCLUDE_FROM_ALL $<TARGET_OBJECTS:opend2_server_objs>
    $<TARGET_OBJECTS:opend2_server_native>)
set_target_properties(opend2_server PROPERTIES OUTPUT_NAME opend2_server LINKER_LANGUAGE CXX
    VERSION 1 SOVERSION 1)
# A name added to the list re-runs the configure, which writes the export lists from it, and
# relinks the library with them.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${D2_SERVER_LIB_SYMBOLS}")
set_property(TARGET opend2_server APPEND PROPERTY LINK_DEPENDS "${D2_SERVER_LIB_SYMBOLS}")
string(JOIN "," _srvlib_group ${D2_SERVER_LIB_GROUP})
target_link_libraries(opend2_server PRIVATE "$<LINK_GROUP:RESCAN,${_srvlib_group}>" ${D2_SERVER_LIB_SYSTEM_LIBS})
set(_srvlib_map "${CMAKE_CURRENT_BINARY_DIR}/opend2_server.map")
file(WRITE "${_srvlib_map}" "{\n  global:\n    od2_*;\n  local:\n    *;\n};\n")
# The C++ runtime is linked in, the unwinder is not: the engine's threads end in ExitThread,
# which is pthread_exit, whose forced unwind runs in the system's libgcc_s. A private copy
# of the unwinder (-static-libgcc) would then be handed libgcc_s's frames and abort.
target_link_options(opend2_server PRIVATE "LINKER:--version-script=${_srvlib_map}" "LINKER:--no-undefined"
    -static-libstdc++)

# ---- the static library ----
# libopend2_server.a: the library's own units partially linked (-r) into one object, so a
# host that references any od2_* function also gets every static initialiser they carry, then
# every member of the module archives beside it. One archive, which the linkers rescan on their
# own, so a host needs no link group. The engine's names stay global in it: only the shared
# library limits its exports to the API.
set(_srvlib_static_dir "${CMAKE_CURRENT_BINARY_DIR}/opend2_server_static")
set(_srvlib_core "${_srvlib_static_dir}/opend2_server_core.o")
set(_srvlib_archive "${CMAKE_CURRENT_BINARY_DIR}/libopend2_server.a")
set(_srvlib_group_files)
foreach(_lib IN LISTS D2_SERVER_LIB_GROUP)
    list(APPEND _srvlib_group_files "$<TARGET_FILE:${_lib}>")
endforeach()
set(_srvlib_mri "${_srvlib_static_dir}/combine.mri")
set(_srvlib_mri_libs)
foreach(_lib IN LISTS D2_SERVER_LIB_GROUP)
    string(APPEND _srvlib_mri_libs "ADDLIB $<TARGET_FILE:${_lib}>\n")
endforeach()
file(GENERATE OUTPUT "${_srvlib_mri}"
    CONTENT "CREATE ${_srvlib_archive}\nADDMOD ${_srvlib_core}\n${_srvlib_mri_libs}SAVE\nEND\n")
set(_srvlib_combine "${CMAKE_AR}" -M < "${_srvlib_mri}")
# A cross compiler needs its target and its linker for the partial link as well (the toolchain
# file cmake/linux-cross-clang.cmake sets D2_CROSS_LINK_FLAGS).
set(_srvlib_partial_flags ${D2_CROSS_LINK_FLAGS})
if(CMAKE_CXX_COMPILER_TARGET)
    list(PREPEND _srvlib_partial_flags "${CMAKE_CXX_COMPILE_OPTIONS_TARGET}${CMAKE_CXX_COMPILER_TARGET}")
endif()
add_custom_command(OUTPUT "${_srvlib_archive}"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${_srvlib_static_dir}"
    COMMAND "${CMAKE_CXX_COMPILER}" ${_srvlib_partial_flags} -r -nostdlib -o "${_srvlib_core}" "$<TARGET_OBJECTS:opend2_server_objs>"
        "$<TARGET_OBJECTS:opend2_server_native>"
    COMMAND "${CMAKE_COMMAND}" -E rm -f "${_srvlib_archive}"
    COMMAND ${_srvlib_combine}
    # The objects themselves, not only the target: an object library has no file of its own,
    # so naming it alone would not rebuild the archive when one of its units changes.
    DEPENDS opend2_server_objs "$<TARGET_OBJECTS:opend2_server_objs>" opend2_server_native
        "$<TARGET_OBJECTS:opend2_server_native>" ${D2_SERVER_LIB_GROUP}
    COMMAND_EXPAND_LISTS
    COMMENT "Linking the static server library")
add_custom_target(opend2_server_static DEPENDS "${_srvlib_archive}")

# What a host links with the static library: the archive, then the system libraries.
add_library(opend2_server_a STATIC IMPORTED GLOBAL)
set_target_properties(opend2_server_a PROPERTIES IMPORTED_LOCATION "${_srvlib_archive}"
    INTERFACE_INCLUDE_DIRECTORIES "${D2_SERVER_LIB_DIR}/include"
    INTERFACE_COMPILE_DEFINITIONS OD2_SERVER_STATIC=1)
target_link_libraries(opend2_server_a INTERFACE ${D2_SERVER_LIB_SYSTEM_LIBS})
add_dependencies(opend2_server_a opend2_server_static)

# ---- d2host, the default host ----
add_executable(d2host EXCLUDE_FROM_ALL "${D2_SERVER_LIB_DIR}/d2host/d2host.c")
set_target_properties(d2host PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(d2host PRIVATE opend2_server_a)
set_target_properties(d2host PROPERTIES BUILD_RPATH "$ORIGIN" INSTALL_RPATH "$ORIGIN")

# ---- the test: the same C program against each library ----
add_executable(opend2_server_test EXCLUDE_FROM_ALL "${D2_SERVER_LIB_DIR}/test/server_test.c")
set_target_properties(opend2_server_test PROPERTIES LINKER_LANGUAGE CXX)
target_link_libraries(opend2_server_test PRIVATE opend2_server_a)
# The static test reaches an engine function by its C++ name (the halt scenario).
target_compile_definitions(opend2_server_test PRIVATE OD2_TEST_STATIC_LIBRARY=1)
add_executable(opend2_server_test_shared EXCLUDE_FROM_ALL "${D2_SERVER_LIB_DIR}/test/server_test.c")
target_include_directories(opend2_server_test_shared PRIVATE "${D2_SERVER_LIB_DIR}/include")
target_link_libraries(opend2_server_test_shared PRIVATE opend2_server)
target_link_libraries(opend2_server_test PRIVATE Threads::Threads)
target_link_libraries(opend2_server_test_shared PRIVATE Threads::Threads)
# ---- map generation checks on the engine's own tables (skipped without the MPQs) ----
# It reads the modules' internal headers, so it needs the platform's compile settings.
if(D2_SERVER_LIB_SETUP)
    add_executable(opend2_drlg_test EXCLUDE_FROM_ALL "${D2_SERVER_LIB_DIR}/test/drlg_test.cpp")
    cmake_language(CALL ${D2_SERVER_LIB_SETUP} opend2_drlg_test)
    target_include_directories(opend2_drlg_test PRIVATE "${CMAKE_SOURCE_DIR}" "${D2_SERVER_LIB_DIR}/include")
    target_link_libraries(opend2_drlg_test PRIVATE opend2_server_a)

    # zstd (3rdparty/zstd, BSD licence): the replay log's compression (OpenD2/Replay/ReplayLog.h).
    # Optimised whatever the build type: an unoptimised zstd makes reading a long log slow.
    file(GLOB _zstd_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false
        "${CMAKE_SOURCE_DIR}/3rdparty/zstd/common/*.c"
        "${CMAKE_SOURCE_DIR}/3rdparty/zstd/compress/*.c"
        "${CMAKE_SOURCE_DIR}/3rdparty/zstd/decompress/*.c")
    add_library(opend2_zstd STATIC EXCLUDE_FROM_ALL ${_zstd_sources})
    target_compile_definitions(opend2_zstd PRIVATE ZSTD_DISABLE_ASM=1 XXH_NAMESPACE=ZSTD_)
    target_compile_options(opend2_zstd PRIVATE -O2 -w)
    # Rewrites a replay log in the current format and checks it reads back the same
    # (Replay::ConvertLog): opend2_replay_convert <from> <to>.
    add_executable(opend2_replay_convert EXCLUDE_FROM_ALL
        "${CMAKE_SOURCE_DIR}/OpenD2/Replay/convert/ReplayConvert.cpp"
        "${CMAKE_SOURCE_DIR}/OpenD2/Replay/ReplayLog.cpp")
    target_compile_features(opend2_replay_convert PRIVATE cxx_std_17)
    target_include_directories(opend2_replay_convert PRIVATE "${CMAKE_SOURCE_DIR}")
    target_link_libraries(opend2_replay_convert PRIVATE opend2_zstd)

    # ---- the engine tests: doctest cases on the engine's own tables (test/engine) ----
    # The cases sit in test/engine and, filed by the module they test, its subdirectories.
    file(GLOB_RECURSE _engine_test_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false "${D2_SERVER_LIB_DIR}/test/engine/*.cpp")
    # The replay serializer and its generated schema (OpenD2/Replay), which the replay case
    # records and replays a game with.
    file(GLOB _replay_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false
        "${CMAKE_SOURCE_DIR}/OpenD2/Replay/*.cpp" "${CMAKE_SOURCE_DIR}/OpenD2/Replay/generated/*.cpp")
    add_executable(opend2_engine_test EXCLUDE_FROM_ALL ${_engine_test_sources} ${_replay_sources})
    cmake_language(CALL ${D2_SERVER_LIB_SETUP} opend2_engine_test)
    target_include_directories(opend2_engine_test PRIVATE "${CMAKE_SOURCE_DIR}" "${D2_SERVER_LIB_DIR}/include")
    set_source_files_properties("${D2_SERVER_LIB_DIR}/test/engine/engine_test_main.cpp" PROPERTIES
        COMPILE_DEFINITIONS DOCTEST_CONFIG_IMPLEMENT)
    # The C++ library and doctest ahead of the Win32 surface (test/engine/engine_test_prelude.h):
    # the setup's forced d2_platform.h moves behind the prelude.
    get_target_property(_engine_test_opts opend2_engine_test COMPILE_OPTIONS)
    list(FILTER _engine_test_opts EXCLUDE REGEX "d2_platform\\.h")
    list(APPEND _engine_test_opts
        "SHELL:-include ${D2_SERVER_LIB_DIR}/test/engine/engine_test_prelude.h"
        "SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h")
    set_property(TARGET opend2_engine_test PROPERTY COMPILE_OPTIONS "${_engine_test_opts}")
    target_link_libraries(opend2_engine_test PRIVATE opend2_server_a opend2_zstd)
    target_link_libraries(opend2_engine_test PRIVATE Threads::Threads)
    include("${CMAKE_SOURCE_DIR}/cmake/tests.cmake")
    d2_add_test(opend2_engine_test opend2_engine_test DATA
        ENV "OD2_ITEMROLL_GOLDEN=${D2_SERVER_LIB_DIR}/test/engine/itemroll.golden"
            "OD2_ITEMROLL_CASES=${D2_SERVER_LIB_DIR}/test/engine/itemroll.cases"
            "OD2_DRLG_GOLDEN=${D2_SERVER_LIB_DIR}/test/engine/drlg.golden")
    d2_add_test(opend2_drlg_test opend2_drlg_test DATA
        SKIP_REGULAR_EXPRESSION "opend2_drlg_test: skipped")
    find_program(OPEND2_NODE NAMES node DOC "Node.js 22.6 or later, for the TypeScript tools")
    if(OPEND2_NODE)
        # What a client build compiles has nothing of the Pandemonium Event, and 1.14d's empty
        # functions stay empty in it.
        add_test(NAME client_stubs_check
            COMMAND "${OPEND2_NODE}" "${CMAKE_SOURCE_DIR}/OpenD2/tools/lint/client-stubs.mjs" "${CMAKE_SOURCE_DIR}")
        set_tests_properties(client_stubs_check PROPERTIES LABELS unit)
    endif()
endif()
# The C test against each library. Without the MPQs it checks the API contract only. With them
# it runs the server and plays joins (POSIX), the character's files kept in a home of its own.
# The two listen on the same ports (4000, 4123), so they never run at the same time.
include("${CMAKE_SOURCE_DIR}/cmake/tests.cmake")
set(_srvlib_tests opend2_server_test opend2_server_test_shared)
if(EMSCRIPTEN)
    list(REMOVE_ITEM _srvlib_tests opend2_server_test_shared)  # no shared libraries there
endif()
foreach(_t IN LISTS _srvlib_tests)
    d2_add_test(${_t} ${_t} DATA
        ENV "XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/${_t}.home" "D2_INSTALL_DIR=${CMAKE_CURRENT_BINARY_DIR}/${_t}.home")
    set_tests_properties(${_t} PROPERTIES RESOURCE_LOCK opend2_server_ports TIMEOUT 600)
endforeach()

# ---- what a release ships: include/, lib/, a pkg-config file ----
set(D2_SERVER_LIB_PC "${CMAKE_CURRENT_BINARY_DIR}/opend2_server.pc")
set(_srvlib_pc_private "-lstdc++ -lm")
string(APPEND _srvlib_pc_private " -lpthread -ldl")
file(WRITE "${D2_SERVER_LIB_PC}"
"prefix=\${pcfiledir}/../..
includedir=\${prefix}/include
libdir=\${prefix}/lib

Name: opend2_server
Description: The OpenD2 Diablo II 1.14d game server as a library (C API)
Version: 1
Cflags: -I\${includedir}
Libs: -L\${libdir} -lopend2_server
Libs.private: ${_srvlib_pc_private}
")
