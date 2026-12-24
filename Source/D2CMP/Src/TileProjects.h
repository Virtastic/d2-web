#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashNodeStrc;

#ifndef D2_DEFINED_D2TileLibraryHashStrc
#define D2_DEFINED_D2TileLibraryHashStrc
struct D2TileLibraryHashStrc {
    struct D2TileLibraryHashNodeStrc * pNodes[128];
};

#endif // D2_DEFINED_D2TileLibraryHashStrc
#ifndef D2_DEFINED_D2TileLibraryHeaderStrc
#define D2_DEFINED_D2TileLibraryHeaderStrc
struct D2TileLibraryHeaderStrc {
    int nVersion; // DT1 header major version
    int dwFlags; // DT1 header second dword; FreeTileCache tests 4 (single block, free only the header) and 8 (halt)
    char szLibraryName[260];
    int nTiles; // tile count; FreeTileCache walks pTiles[0..nTiles)
    struct D2TileLibraryEntryStrc * pTiles; // 0x60-byte tile records (file offset relocated to a pointer)
};

#endif // D2_DEFINED_D2TileLibraryHeaderStrc
#ifndef D2_DEFINED_D2TileProjectStrc
#define D2_DEFINED_D2TileProjectStrc
struct D2TileProjectStrc {
    char szFilename[260]; // DT1 path; sFindByFilename compares it
    struct D2TileLibraryHeaderStrc * pTileLibrary; // freed by FreeTileCache in TileProjects::Free
    struct D2TileLibraryHashStrc * pHash; // freed by FreeHashTable
    struct D2TileProjectStrc * pNext; // next loaded tile project
};

#endif // D2_DEFINED_D2TileProjectStrc
namespace D2CMP::SRC::TileProjects {

struct D2TileLibraryHeaderStrc * __stdcall Alloc(struct D2TileLibraryHashStrc * * ppHash, char * szFilename);
void __stdcall Free();
struct D2TileLibraryHashStrc * __stdcall GetProjectId(char * szText);
// 1 internal function (defined in .cpp)

} // namespace D2CMP::SRC::TileProjects