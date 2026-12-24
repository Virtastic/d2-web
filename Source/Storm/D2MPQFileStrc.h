#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArchiveStrc;
struct D2MPQBlockEntryStrc;

#ifndef D2_DEFINED_D2MPQFileStrc
#define D2_DEFINED_D2MPQFileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MPQFileStrc {
    struct D2MPQFileStrc * pPrevLink;
    struct D2MPQFileStrc * pNext;
    char szFileName[260];
    char * szFilePath;
    HANDLE hFile;
    struct D2ArchiveStrc * pArchive;
    struct D2MPQBlockEntryStrc * pBlockEntry; // This file's block-table entry
    uint32_t nDecryptKey;
    uint32_t nFilePos;
    uint32_t nLastFilePos;
    uint32_t nSectorCount;
    uint32_t * pSectorTable;
    BOOL bSectorsLoaded;
    BOOL bStreamActive;
    void * pReadBuffer;
    uint32_t nBytesRead;
    uint32_t nBufferSize;
    uint32_t nRefCount;
    uint32_t dwComputedCRC;
    BOOL bChecksumEnabled;
    uint32_t nChecksumState;
    uint32_t nExpectedFileSize;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MPQFileStrc