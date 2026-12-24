#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
class IgnoreList;
struct StormLinkStrc;

namespace D2Common::Chat::Ignorelist {

void __stdcall Shutdown();
void __stdcall InitIgnorelist();
::IgnoreList * __stdcall GetIgnorelist();
// Null stub for ignore list initialization - called during client mode init
void __stdcall Init7();
void __stdcall Init();
uintptr_t __fastcall RawNext(struct StormLinkStrc * pLink);
void __thiscall ExtractPrefix(::IgnoreList * pThis, char * szText, char * pszDstBuf, int32_t nBufLen);
void __thiscall ExtractSuffix(::IgnoreList * pThis, char * szText, char * nDstBuf, int32_t nBufLen);
int __thiscall ParsePattern(::IgnoreList * pThis, char * szText1, char * szText2, int32_t nBufferSize);

} // namespace D2Common::Chat::Ignorelist