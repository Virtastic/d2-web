#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::Src::String::FogString {

void __stdcall SMemTitleCaseString(char * pMcpData);
void __fastcall SMemStringToUppercase(char * szText, int32_t nMaxLen);
uint8_t * __fastcall SMemEscapeString(uint8_t * pbDst, uint8_t * pbSrc, uint32_t nBufSize, uint8_t byQuoteChar);
char * __fastcall SMemFormat64BitWithSeparators(char * szText, uint32_t nWidth, int64_t nValue);

} // namespace Fog::Src::String::FogString