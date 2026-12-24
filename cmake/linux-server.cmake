# The dedicated server: d2host, native on Linux, on the Win32Posix layer. Included from
# cmake/linux-modern.cmake when OPEND2_SERVER is on:
#
#   cmake -S . -B build-server -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/linux-clang.cmake -DOPEND2_SERVER=ON
#   ninja -C build-server d2host
#
# The modules a game server runs (crashy is 3rdparty/modernstubs/crashy_posix.cpp) are compiled again here, every unit with
# D2_TARGET_SERVER=1 in place of D2_TARGET_CLIENT, one static library per module, and linked as
# one rescanned group: only what the server reaches is pulled in. The server
# itself is a library with a C API (OpenD2/Server/include/opend2/server.h, built by
# cmake/server-library.cmake); d2host is the default host on it. The Win32 surface is the
# Win32Posix layer without its SDL3 units (headless, below), compiled again as position-
# independent code for the shared library and linked as an archive, so only what the server
# reaches comes along. It needs no SDL3 to build: a machine with only clang, CMake and Ninja
# builds it.

set(D2_LINUX_SERVER_MODULES Fog Game Storm D2Hell D2Lang D2Net D2Game D2CMP D2Common)

function(d2_linux_server_setup _target)
    set_target_properties(${_target} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS ON
        POSITION_INDEPENDENT_CODE ON)
    target_include_directories(${_target} PRIVATE ${D2_MODERN_INCLUDE_DIRS})
    target_compile_definitions(${_target} PRIVATE D2_TARGET_SERVER=1)
    target_compile_options(${_target} PRIVATE
        -g -fwrapv ${D2_LINUX_CC_FLAGS}
        -Wno-ignored-attributes -Wno-deprecated-declarations
        "SHELL:-include ${CMAKE_SOURCE_DIR}/Source/D2Headers/d2_platform.h"
        -Werror=implicit-function-declaration)
endfunction()

set(D2_LINUX_SERVER_LIBRARIES)
foreach(m IN LISTS D2_LINUX_SERVER_MODULES)
    file(GLOB_RECURSE _srv_sources CONFIGURE_DEPENDS LIST_DIRECTORIES false
        "${CMAKE_SOURCE_DIR}/Source/${m}/*.cpp")
    if(EXISTS "${CMAKE_SOURCE_DIR}/Source/globals/${m}.cpp")
        list(APPEND _srv_sources "${CMAKE_SOURCE_DIR}/Source/globals/${m}.cpp")
    endif()
    add_library(d2srv_${m} STATIC EXCLUDE_FROM_ALL ${_srv_sources})
    d2_linux_server_setup(d2srv_${m})
    list(APPEND D2_LINUX_SERVER_LIBRARIES d2srv_${m})
endforeach()

# The Win32Posix layer for the server library, headless: the kernel, the sockets, the shell and
# the rectangles, and UserHeadless.cpp for the few user calls the engine modules link (a message
# box to stderr, an empty queue, no windows) in place of the SDL3 units - the windows, the
# messages, the input, the display, the clipboard, the sound and the data-folder picker. No SDL
# at build or run time: the library and d2host need only the C and C++ runtimes. As an archive
# of position-independent objects, so only what the server reaches comes along.
set(D2_SERVER_POSIX_SDL_UNITS UserWindow UserMessages UserKeys UserMouse UserDisplay UserScript
    UserClipboard UserGDI UserString GameData DirectSound)
set(_srv_posix ${_posix_kernel} ${_posix_rest})
foreach(_unit IN LISTS D2_SERVER_POSIX_SDL_UNITS)
    list(FILTER _srv_posix EXCLUDE REGEX "/Win32Posix/${_unit}\\.cpp$")
endforeach()
add_library(d2srv_win32posix STATIC EXCLUDE_FROM_ALL ${_srv_posix})
d2_win32posix_setup(d2srv_win32posix)
set_target_properties(d2srv_win32posix PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_compile_definitions(d2srv_win32posix PRIVATE D2_WIN32POSIX_HEADLESS=1)

set(D2_SERVER_LIB_PLATFORM_SOURCES
    "${CMAKE_SOURCE_DIR}/Source/globals/globals.cpp"
    "${CMAKE_SOURCE_DIR}/3rdparty/modernstubs/crashy_posix.cpp")
set(D2_SERVER_LIB_GROUP ${D2_LINUX_SERVER_LIBRARIES} d2srv_win32posix)
set(D2_SERVER_LIB_SYSTEM_LIBS Threads::Threads ${CMAKE_DL_LIBS} m)
set(D2_SERVER_LIB_SETUP d2_linux_server_setup)
include("${CMAKE_SOURCE_DIR}/cmake/server-library.cmake")
# testrealm, a host for tests on this machine: characters are files in a folder. Another realm
# builds testrealm.c with its own file of join and character callbacks.
add_executable(testrealm EXCLUDE_FROM_ALL "${CMAKE_SOURCE_DIR}/OpenD2/Server/testrealm/testrealm.c"
    "${CMAKE_SOURCE_DIR}/OpenD2/Server/testrealm/characters.c")
set_target_properties(testrealm PROPERTIES LINKER_LANGUAGE CXX ENABLE_EXPORTS ON)
target_link_libraries(testrealm PRIVATE opend2_server_a)
# As before the library: d2host exports its symbols, so a crash report can name them.
set_target_properties(d2host PROPERTIES ENABLE_EXPORTS ON)

include("${CMAKE_SOURCE_DIR}/OpenD2/Server/realm/realm.cmake")
