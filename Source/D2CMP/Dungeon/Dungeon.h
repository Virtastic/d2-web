#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashStrc;
struct D2TileLibraryHeaderStrc;

namespace D2CMP::DUNGEON::Dungeon {

// Tail-calls TileProjects::Alloc (already int* returning) and passes its result straight through unmodified to RET.
int * __stdcall TileProjectAllocSlot(void * pTileProject, char * szFilename);
uint32_t __stdcall TileProjectFindTilesInAllProjects(void * * ppProjects, int32_t nTileType, int32_t nTileSubType, int32_t nSubIndex, struct D2TileLibraryEntryStrc * * pnFoundTiles, uint32_t nMaxTiles);
int32_t __stdcall GetOrientation(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int32_t __stdcall GetIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
uint32_t __stdcall TileProjectGetTileCount(struct D2TileLibraryEntryStrc * pTileEntry);
int __stdcall TileProjectGetAnimatedTileDataPtr(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int32_t __stdcall GetSubIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int __stdcall TileProjectGetRoofHeightIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
BYTE * __stdcall TileGetTileFlags(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
void __stdcall TileProjectFreeSlot(struct D2TileLibraryHashStrc * * ppProjectSlots, struct D2TileLibraryHeaderStrc * pTileLibrary);
int __stdcall TileProjectGetTileDataPtr(struct D2TileLibraryEntryStrc * pTileLibraryEntry);
int __stdcall TileProjectGetTileOrientationIndex(struct D2TileLibraryEntryStrc * pTileLibraryEntry);

} // namespace D2CMP::DUNGEON::Dungeon