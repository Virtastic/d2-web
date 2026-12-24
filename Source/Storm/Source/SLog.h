#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SLogStrc
#define D2_DEFINED_D2SLogStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SLogStrc {
    uint32_t nHandle; // the HSLOG this entry belongs to (slot = nHandle & 3)
    struct D2SLogStrc * pNext; // next log in the slot's list
    HANDLE hFile; // WriteFile/FlushFileBuffers target (FlushLog); 0xffffffff until opened
    uint32_t nUsed; // bytes in acBuffer; flushed at >= 0xc000
    uint32_t nLineStart; // start of the current entry (OutputDebugString from here when gbCompressionDebugOutput)
    int32_t nIndent; // spaces written by OutputIndent (capped at 0x80)
    BOOL bTimestamps; // OutputTime writes the time prefix only when set
    char acBuffer[65536];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SLogStrc
namespace Storm::Source::SLog {

void __stdcall SLogClose(uint32_t nHandle);
BOOL __stdcall SLogCreate(LPCSTR szFileName, uint32_t dwUnused, int * pnHandleOut);
int32_t __stdcall SLogSetIndent(uint32_t nHandle, int32_t nDelta);
void SLogWrite(uint32_t nHandle, char * szFormat, ...);
void __stdcall SLogDump(uint32_t nHandle, uint8_t * pData, uint32_t nLength);
void __stdcall SLogFlush(uint32_t nHandle);
void __stdcall SLogFlushAll();
void __stdcall Init();
void SLogPend(uint32_t nHandle, char * szFormat, ...);
int32_t __stdcall SLogSetAbsIndent(uint32_t nHandle, int32_t nIndent);
// Sets D2SLogStrc.bTimestamps, which makes OutputTime prefix each entry with the local time.
void __stdcall SLogSetTimestamp(uint32_t nHandle, uint32_t bTimestamps);
// 7 internal functions (defined in .cpp)

} // namespace Storm::Source::SLog