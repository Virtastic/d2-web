#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

D2_PACKED_BEGIN struct __attribute__((packed)) MappingEntryNode : public TSHashObject<MappingEntryNode, HASHKEY_STRI> {
    char * szMappedValue;
}; D2_PACKED_END

namespace D2Common::Chat::Ignorelist::MappingEntryNode {

::MappingEntryNode * __thiscall ScalarDeletingDestructor(::MappingEntryNode * pThis, uint32_t dwFlags);
void __thiscall Destructor(::MappingEntryNode * pThis);
::MappingEntryNode * __thiscall Constructor(::MappingEntryNode * pThis, char * szMappedValue);

} // namespace D2Common::Chat::Ignorelist::MappingEntryNode