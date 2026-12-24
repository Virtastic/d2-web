#include "Source/Storm/Source/SMem.h"
#include "Source/D2Client/D2Hell/Src/Archive.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SReg.h"
#include "Source/Storm/Source/SSTR.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Headers/D2Arch.h"
#include "Source/Storm/Source/SFile.data.h"

#ifndef D2_DEFINED_FN_pfnSMemDumpCallback
#define D2_DEFINED_FN_pfnSMemDumpCallback
typedef void (__stdcall *pfnSMemDumpCallback)(void * pUserArg, char * szLine);
#endif

namespace Storm::Source::SMem {

// Compares two memory blocks (Storm's memcmp).
int __stdcall SMemCmp(uint8_t * pLeft, uint8_t * pRight, uint32_t nLength) {
    return memcmp(pLeft, pRight, nLength);
}

void __stdcall SMemCopy(void * _Dst, void * _Src, size_t _Size) {
    // Excel's record compaction relies on that.
    memmove(_Dst, _Src, _Size);
}

void __stdcall SMemFill(void * pMemory, size_t nSize, uint8_t bValue) {
    memset(pMemory, (uint32_t)bValue, nSize);
}

void __stdcall SMemMove(void * pDest, void * pSrc, size_t nSize) {
    memmove(pDest, pSrc, nSize);
}

void __stdcall SMemZero(void * pMemory, size_t nSize) {
    memset(pMemory, 0, nSize);
}

} // namespace Storm::Source::SMem
