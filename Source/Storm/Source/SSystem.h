#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct StormLinkStrc;

namespace Storm::Source::SSystem {

BOOL __stdcall SetSystemOption(uint32_t nOptionId, uint32_t * pValue, int32_t nValueSize);
int __stdcall Shutdown(uint32_t nShutdownCode);
void __stdcall Init();
HMODULE __stdcall GetInstance();
BOOL __stdcall GetSystemOption(uint32_t nOptionId, uint32_t * pOutValue, uint32_t * pnBufferSize);
char * ILT_strpbrk(char * _Str, char * _Control);
void __stdcall __break();
void __stdcall SetShutdownFlag(BOOL bShutdown);
uintptr_t __fastcall TSLinkRawNext(struct StormLinkStrc * pLink);
void __stdcall StaticInitSSystem();

} // namespace Storm::Source::SSystem