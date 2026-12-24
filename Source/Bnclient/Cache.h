#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

union CACHE_ReadData_Slotm160 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    DWORD * pFileTimeOut;
    DWORD nBytesWritten;
};

#ifndef D2_DEFINED_D2BnCacheBlockEntryStrc
#define D2_DEFINED_D2BnCacheBlockEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BnCacheBlockEntryStrc {
    LONG nFileOffset;
    uint32_t dwBlockSize;
    uint32_t dwDataSize;
    uint32_t dwFlags;
}; D2_PACKED_END

#endif // D2_DEFINED_D2BnCacheBlockEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BnCacheEntryHeaderStrc {
    uint32_t dwHeaderSize; // always 0x144
    uint32_t dwUnk04;
    uint32_t dwUnk08;
    uint32_t dwHeaderCrc32;
    uint32_t dwDataCrc32;
    uint32_t dwUnk14;
    FILETIME ftCurrent;
    FILETIME ftFileTime;
    FILETIME ftNow;
    FILETIME ftExpiry;
    FILETIME ftCacheExpiry;
    char szKey[260];
}; D2_PACKED_END

struct D2BnCacheHashEntryStrc {
    uint32_t dwHashA; // Hash type 1 of the key
    uint32_t dwHashB; // Hash type 2 of the key
    uint32_t dwLocale;
    uint32_t dwBlockIndex; // index into the block table; -1 never used, -2 deleted
};

#ifndef D2_DEFINED_D2BnCacheFileHeaderStrc
#define D2_DEFINED_D2BnCacheFileHeaderStrc
struct D2BnCacheFileHeaderStrc {
    uint32_t dwSignature; // 'BN3\x1a' 0x1a334e42; 'BN2\x1a' 0x1a324e42 is the old format
    uint32_t dwHeaderSize; // 0x2c
    uint32_t dwFileSize; // end of data; each new entry is appended here and it grows
    uint32_t dwUnk0C;
    uint32_t dwHashTableOffset; // 0x2c
    uint32_t dwBlockTableOffset; // 0x402c
    uint32_t nHashTableSize; // 16-byte entries, power of two (default 0x400); size-1 is the hash mask
    uint32_t nBlockTableSize;
    uint32_t dwHeaderCrc32; // CRC32 of the 0x2c header with this field zeroed
    uint32_t dwHashTableCrc32;
    uint32_t dwBlockTableCrc32;
};

#endif // D2_DEFINED_D2BnCacheFileHeaderStrc
namespace Bnclient::Cache {

void __stdcall InitializeHashSource();
void __stdcall CacheDeleteFile();
void __stdcall FreeAll();
int __fastcall FreeMem(void * pMem, uint32_t dwSize);
int32_t __stdcall Open();
void __stdcall Rebuild();
// Reads cached data from bncache.dat using key lookup, validates CRC32, and returns decrypted data buffer
BOOL __fastcall ReadData(char * szKey, FILETIME * pFileTimeOut, uint32_t * * ppDataBuf, LPDWORD pDataSizeOut);
BOOL __fastcall WriteData(char * szCacheKey, LPCVOID pDataToWrite, uint32_t nDataSize, FILETIME * pFileTime, uint32_t nExpiryTime, int32_t nCacheExpiry);
void StaticInitCacheCriticalSection();
void StaticFiniCacheCriticalSection();
// 8 internal functions (defined in .cpp)

} // namespace Bnclient::Cache