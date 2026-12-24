#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::Src::D2Net {

void __stdcall SentPacketLogClear();
void __fastcall LogSentPacket(char * pBytes, uint32_t nSize);
uint32_t __fastcall CompressPacket(char * pBuffer, uint32_t nBufferSize, char * pBytes, uint32_t nBytesSize);
int32_t __fastcall DecompressPacket(char * pBuffer, uint32_t nBufferSize, char * pBytes, uint32_t nBytesSize);

} // namespace Fog::Src::D2Net