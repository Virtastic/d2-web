#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MPQBlockEntryStrc;
struct D2MPQFileStrc;

struct D2MPQHeaderStrc;
struct D2MPQHashEntryStrc;

#ifndef D2_DEFINED_D2ArchiveStrc
#define D2_DEFINED_D2ArchiveStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArchiveStrc {
    struct D2ArchiveStrc * pPrevLink;
    struct D2ArchiveStrc * pNext;
    char szArchivePath[260];
    HANDLE hFile;
    int nArchiveType;
    int nFlags;
    int nArchivePriority; // SFileOpenArchive's priority; the archive list is kept sorted on it, highest first
    struct D2MPQFileStrc * pLastReadFile; // MPQ file whose aligned run is cached in pSectorBuffer: set by InternalReadAlignedSector, cleared by FreeFileRecord
    uint32_t nLastReadOffset; // Sector-aligned byte offset of the cached run (stored, compared)
    uint32_t nSectorSize;
    void * pSectorBuffer;
    uint32_t nLastReadResult; // InternalReadAligned result for the cached run (stored); returned on a cache hit
    uint32_t nArchiveOffset;
    uint32_t nArchiveFileSize;
    struct D2MPQHeaderStrc * pMpqHeader; // MPQ header, SMemAlloc'd copy
    struct D2MPQBlockEntryStrc * pBlockTable; // block table, dwBlockTableSize entries of 0x2c bytes
    struct D2MPQHashEntryStrc * pHashTable; // hash table, dwHashTableSize entries of 16 bytes
    uint32_t nFilePos; // end of the last checked read (ReadFileChecked position out-parameter)
    int nRefCount;
    struct D2MPQFileStrc * bDontCloseHandle;
    struct D2ArchiveStrc * pBaseArchive;
    char szInternalPrefix[260];
    int nPriority;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ArchiveStrc
#ifndef D2_DEFINED_D2MPQHashEntryStrc
#define D2_DEFINED_D2MPQHashEntryStrc
struct D2MPQHashEntryStrc {
    uint32_t dwHashA;
    uint32_t dwHashB;
    uint16_t wLocale;
    uint16_t wPlatform;
    uint32_t dwBlockIndex; // index into the block table; read by GetBlockTableEntry
};

#endif // D2_DEFINED_D2MPQHashEntryStrc
#ifndef D2_DEFINED_D2MPQHeaderStrc
#define D2_DEFINED_D2MPQHeaderStrc
struct D2MPQHeaderStrc {
    uint32_t dwMagic; // 'MPQ\x1a' (0x1a51504d), checked by OpenArchive
    uint32_t dwHeaderSize; // at least 0x20
    uint32_t dwArchiveSize;
    uint16_t wFormatVersion;
    uint16_t wSectorSizeShift; // sector size = 0x200 << (this & 0x1f)
    uint32_t dwHashTablePos;
    uint32_t dwBlockTablePos;
    uint32_t dwHashTableSize; // entries; also the hash mask base (size - 1)
    uint32_t dwBlockTableSize; // entries
};

#endif // D2_DEFINED_D2MPQHeaderStrc