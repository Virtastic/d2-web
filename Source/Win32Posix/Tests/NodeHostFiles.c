/* The wasm test programs under node (cmake/wasm-tests.cmake): WasmFS, as the game ships, with
 * the machine's /home mounted so the tests read the archives and golden files by their own paths.
 * /tmp stays WasmFS's own, in memory. Emscripten's node backend does not follow symbolic links:
 * the MPQ folder has to hold the files themselves.
 *
 * Linked into each test program; runs before anything opens a file. */
#include <emscripten/wasmfs.h>
#include <stdio.h>
#include <stdlib.h>

__attribute__((constructor(101))) static void MountHostFiles(void) {
    const int nResult = wasmfs_create_directory("/home", 0777, wasmfs_create_node_backend("/home"));
    if (nResult) {
        fprintf(stderr, "NodeHostFiles: mounting /home: %d\n", nResult);
        exit(70);
    }
}
