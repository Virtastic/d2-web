#pragma once

#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

namespace Storm::Source::SMem {

#ifndef D2_DEFINED_INLINE_OperatorDeleteShim
#define D2_DEFINED_INLINE_OperatorDeleteShim
// Global operator delete: frees p through Storm SMemFree with the delete source tag, and ignores null. Counterpart of OperatorNewShim.
// The CRT and std scalar deleting destructors call it, so it is the linked global operator delete.
__attribute__((noinline)) inline void OperatorDeleteShim(void * p) {
    if (!p) {
      return;
    }

    SMemFree(p, "delete", -1, 0);
}
#endif

} // namespace Storm::Source::SMem