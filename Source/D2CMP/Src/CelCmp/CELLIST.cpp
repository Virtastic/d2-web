#include "Source/D2CMP/Src/CelCmp/CELLIST.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2CMP::SRC::CelCmp::CELLIST {

::CELLIST * __thiscall ScalarDeletingDestructor(::CELLIST * pThis, uint32_t dwFlags) {
    pThis->Destructor();
    if (dwFlags & 1 && pThis) {
      Storm::Source::SMem::SMemFree(pThis, "delete", -1, 0);
    }

    return pThis;
}

} // namespace D2CMP::SRC::CelCmp::CELLIST