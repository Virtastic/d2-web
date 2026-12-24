#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2LRUCacheNodeStrc;
struct D2TileLibraryEntryStrc;

namespace D2CMP {

void __fastcall SpriteCacheLRUFreeEntryCallback(struct D2LRUCacheNodeStrc * pEntry);
void __fastcall SpriteCacheLRURemoveCacheEntryCallback(struct D2LRUCacheNodeStrc * pEntry);
uint32_t __stdcall CelCmpAllocCelListKey(uint32_t nFormat, uint32_t dwNumDirections, void * * ppRawData, int32_t bRawData);
// Returns the larger of two doubles; fRight when equal or unordered.
double __stdcall MaxDouble(double fLeft, double fRight);
// Returns the smaller of two doubles; fRight when equal or unordered.
double __stdcall MinDouble(double fLeft, double fRight);
int32_t __fastcall CountRunLength(char * pDataStart, char * pDataEnd, int32_t nMaxRunLength, BOOL * pIsAtEndFlag, uint32_t * pIsExactMatchFlag);
int32_t __fastcall SubtileCountRunLengthForByte(char * pCur, char * pEnd, char cSkipByte, int32_t nMaxRunLen, BOOL * pbAtEnd, uint32_t * pbExactMatch);

} // namespace D2CMP