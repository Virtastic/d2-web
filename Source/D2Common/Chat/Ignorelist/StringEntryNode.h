#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

struct StringEntryNode : public TSHashObject<StringEntryNode, HASHKEY_STRI> {
};

namespace D2Common::Chat::Ignorelist::StringEntryNode {

void __thiscall Destructor(::StringEntryNode * pThis);
::StringEntryNode * __thiscall ScalarDeletingDestructor(::StringEntryNode * pThis, uint32_t dwFlags);
::StringEntryNode * __thiscall Constructor(::StringEntryNode * pThis);

} // namespace D2Common::Chat::Ignorelist::StringEntryNode