# The browser build's test programs, run under node (CTest on the host; cmake/tests.cmake
# starts each with `node`). Included from cmake/linux-modern.cmake after the targets exist.
#
#   cmake/wasm-docker.sh cmake -S . -B build-wasm -DCMAKE_TOOLCHAIN_FILE=cmake/wasm-emscripten.cmake \
#         -DOPEND2_SERVER=ON -DOPEND2_TEST_DATA_DIR=<MPQ dir>
#   cmake/wasm-docker.sh cmake --build build-wasm --target d2_tests
#   ctest --test-dir build-wasm --output-on-failure
#
# The MPQ dir is under /home and holds the files, not links to them (Tests/NodeHostFiles.c).
# Each program is linked as the game is (D2_WEB_CODEGEN_LINK_OPTIONS); what differs is the host:
# node's files, environment and sockets in place of the page's, and the exit code of main.
set(D2_WEB_TEST_LINK_OPTIONS ${D2_WEB_CODEGEN_LINK_OPTIONS} -sENVIRONMENT=node,worker -sEXIT_RUNTIME=1)

# The programs that listen and connect on TCP get node's own sockets, which Emscripten has
# only without WasmFS: those read their files through its older filesystem layer. (WasmFS's
# node backend has no fsync either, which the engine tests call.)
set(_socket_tests d2_sockets_test opend2_server_test opend2_engine_test)
set(_socket_link_options ${D2_WEB_TEST_LINK_OPTIONS})
list(REMOVE_ITEM _socket_link_options -sWASMFS)
list(APPEND _socket_link_options -sNODERAWFS -sNODERAWSOCKETS)

add_library(d2_node_host_files OBJECT EXCLUDE_FROM_ALL
    "${CMAKE_SOURCE_DIR}/Source/Win32Posix/Tests/NodeHostFiles.c")

# DirectSound mixes through WebAudio.cpp here: the test links it too. No page reads its ring, so
# its thread discards the mix in real time, and the play cursors move as the test expects.
if(TARGET d2_directsound_test)
    target_sources(d2_directsound_test PRIVATE "${CMAKE_SOURCE_DIR}/Source/Win32Posix/WebAudio.cpp")
endif()

foreach(_t d2_win32posix_test d2_win32posix_crt_test d2_mpqdir_test d2_smem_test d2_fogmem_test
           d2_scomp_test d2_sockets_test d2_directsound_test
           opend2_engine_test opend2_drlg_test opend2_server_test)
    if(NOT TARGET ${_t})
        continue()
    endif()
    if(_t IN_LIST _socket_tests)
        target_link_options(${_t} PRIVATE ${_socket_link_options})
    else()
        target_link_options(${_t} PRIVATE ${D2_WEB_TEST_LINK_OPTIONS} -sNODE_HOST_ENV)
        target_link_libraries(${_t} PRIVATE d2_node_host_files)
    endif()
endforeach()

# The server library's socket layer calls node's sockets, not the page's WebSockets, which cannot
# listen: the engine tests' cases on the client's and Fog's connections need a listener on this
# side. The library is the server's (d2srv); the game's own layer (d2_win32posix) is the page's.
if(TARGET d2srv_win32posix)
    target_compile_definitions(d2srv_win32posix PRIVATE D2_SOCKETS_NODE)
endif()

# Programs that cannot run under node, by name and with the reason; CTest lists them as
# "Not Run (Disabled)". The native test programs run all of them.
set(_no_node_tests
    d2_mpqdir_test          # starts itself and `cp` as child processes: wasm has no fork or exec
    d2_sockets_test         # the servers' BSD transport; the game's is the page's (SocketsWeb.inl)
    opend2_server_test)      # the servers are native; it fails and then hangs under node
foreach(_t IN LISTS _no_node_tests)
    if(TEST ${_t})
        set_tests_properties(${_t} PROPERTIES DISABLED TRUE)
    endif()
endforeach()

# Checks left out here by name, of programs whose other checks run. The native test programs have
# them.
if(TARGET d2_win32posix_test)
    # D2_TEST_FLAT_MEMORY: wasm has one memory and no page protection, so a reserved or released
    # range reads as any other: IsBadReadPtr of a reserved range, VirtualQuery of a released one
    # and of 0x10000 (where wasm data starts). In the game only the crash and log dumps ask these.
    # D2_TEST_NO_MODULES: there is no dynamic loader: GetProcAddress finds nothing, in the module
    # itself or a system library (2 checks), and there is no library to free. The game looks up
    # only Windows libraries' functions, which the native layer does not have either.
    target_compile_definitions(d2_win32posix_test PRIVATE D2_TEST_FLAT_MEMORY D2_TEST_NO_MODULES)
endif()
# The heap tests want blocks above 4 GB, where a 64-bit pointer cut to 32 bits shows. Wasm's
# memory starts at 0 and the game's ends at 4 GB: these two get more, and take the low part first
# (Tests/HighHeap.h).
foreach(_t d2_smem_test d2_fogmem_test)
    if(TARGET ${_t})
        target_compile_definitions(${_t} PRIVATE D2_TEST_HIGH_HEAP)
        target_link_options(${_t} PRIVATE -sMAXIMUM_MEMORY=8GB)
    endif()
endforeach()
if(TARGET opend2_engine_test)
    # D2_TEST_NO_CODE_ADDRESSES: wasm code has no addresses, so GetInstructionPointer cannot tell
    # one call site from another (2 checks). The game only prints it, in halt messages.
    target_compile_definitions(opend2_engine_test PRIVATE D2_TEST_NO_CODE_ADDRESSES)
    # Two doctest cases (engine_test_main.cpp), by name.
    # "fog: CloseAllConnections returns once...": it leaves a client's TCP urgent byte pending,
    # which node's sockets do not have (nor does a page). Run here, the server's thread allocates
    # until the program is out of memory and every case after it is lost (presumably it reads the
    # byte as data). Only a server with clients runs that thread, and a page cannot listen.
    # "replay: a session replays log by log": it wants every frame and save of a replayed session
    # equal, and they are not without the clock capture, which names a clock's reader by its
    # backtrace and wasm has none (ReplayClock.cpp). Seen: the only differing field is the client's
    # dwTimeOut, a tick count. A page records no server replays; the servers, which do, are native.
    target_compile_definitions(opend2_engine_test PRIVATE
        "D2_ENGINE_TEST_EXCLUDE=\"replay: a session replays log by log*,fog: CloseAllConnections returns once*\"")
    # doctest reports a failed REQUIRE by throwing: without exception support in the test program
    # the first one ends the whole run.
    target_compile_options(opend2_engine_test PRIVATE -fwasm-exceptions)
    target_link_options(opend2_engine_test PRIVATE -fwasm-exceptions)
    # Its thousands of cases share one process, which outgrows the 4 GB the game is given: Fog
    # halts on a failed allocation and the cases after it never run.
    target_link_options(opend2_engine_test PRIVATE -sMAXIMUM_MEMORY=16GB)
endif()
