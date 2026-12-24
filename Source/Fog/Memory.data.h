#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MemoryManagerStrc;
struct D2PoolBlockEntryStrc;
struct D2PoolBlockStrc;
#ifndef D2_DEFINED_FN_pfnBlizzardError
#define D2_DEFINED_FN_pfnBlizzardError
typedef void (__fastcall *pfnBlizzardError)(char * szMessage, char * szTitle, char * * ppszButtonText, uint32_t dwFlags, uint32_t dwErrorCode, bool bIsFatal);
#endif

namespace Fog::Memory {
extern pfnBlizzardError gpServerMemHeap;
extern D2MemoryManagerStrc pGlobalPoolSystem;
} // namespace Fog::Memory
