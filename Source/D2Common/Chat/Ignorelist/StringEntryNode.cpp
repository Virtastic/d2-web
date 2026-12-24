#include "Source/D2Common/Chat/Ignorelist/StringEntryNode.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Chat::Ignorelist::StringEntryNode {

// The node's destructor: a string node owns nothing beyond its hash object, so it is the TSHashObject
// destructor.
void __thiscall Destructor(::StringEntryNode * pThis) {
    pThis->Destructor();
}

::StringEntryNode * __thiscall ScalarDeletingDestructor(::StringEntryNode * pThis, uint32_t dwFlags) {
    pThis->Destructor();
    if (dwFlags & 1 && pThis) {
      Storm::Source::SMem::SMemFree(pThis, "delete", -1, 0);
    }

    return pThis;
}

// The node's constructor: its hash object's.
::StringEntryNode * __thiscall Constructor(::StringEntryNode * pThis) {
    pThis->Constructor();
    return pThis;
}

} // namespace D2Common::Chat::Ignorelist::StringEntryNode