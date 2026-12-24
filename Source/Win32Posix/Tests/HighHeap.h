// For the heap tests' 64-bit cases. A native 64-bit heap lies above 4 GB; wasm64's memory starts
// at 0, so there the test takes the memory below 4 GB first and what it tests lands above, where
// a pointer cut to 32 bits shows (D2_TEST_HIGH_HEAP, cmake/wasm-tests.cmake).
#pragma once

#include <stdint.h>
#include <stdlib.h>

// Takes every free block of 64 bytes or more below 4 GB, and keeps them until the program ends.
inline void TakeLowMemory() {
#ifdef D2_TEST_HIGH_HEAP
    const uintptr_t nLimit = (uintptr_t)1 << 32;
    static void* volatile pKept;  // the blocks are never read: keep their allocations
    for (size_t nSize = (size_t)1 << 30; nSize >= 64; nSize >>= 1) {
        void* p;
        while ((p = malloc(nSize)) != nullptr && (uintptr_t)p < nLimit) {
            pKept = p;
        }
        free(p);
    }
#endif
}
