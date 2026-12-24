#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashStrc;

struct D2TileLibraryHashRefStrc;

#ifndef D2_DEFINED_D2TileLibraryHashNodeStrc
#define D2_DEFINED_D2TileLibraryHashNodeStrc
struct D2TileLibraryHashNodeStrc {
    int nIndex;
    int nSubIndex;
    int nOrientation;
    struct D2TileLibraryHashRefStrc * pRef;
    struct D2TileLibraryHashNodeStrc * pNext; // next node in this hash bucket; AllocHashEntry links each new node in front of the old head
};

#endif // D2_DEFINED_D2TileLibraryHashNodeStrc
#ifndef D2_DEFINED_D2TileLibraryHashRefStrc
#define D2_DEFINED_D2TileLibraryHashRefStrc
struct D2TileLibraryHashRefStrc {
    struct D2TileLibraryEntryStrc * pTile;
    struct D2TileLibraryHashRefStrc * pNext; // next tile ref of this node; AddTileToChain links each new ref in front of the old head
};

#endif // D2_DEFINED_D2TileLibraryHashRefStrc
namespace D2CMP::SRC::FindTiles {

int __fastcall CalcHash(int cSubIndex, int cIndex, int cTileSubType);
struct D2TileLibraryHashStrc * __stdcall AllocHashTable();
void __fastcall FreeHashTable(struct D2TileLibraryHashStrc * pHashTable);
void __fastcall Register(struct D2TileLibraryHashStrc * pHashTable, struct D2TileLibraryEntryStrc * pTileData);
int32_t __fastcall Find(struct D2TileLibraryHashStrc * pHashTable, struct D2TileLibraryEntryStrc * * pResultArray, uint32_t nMaxResults, int32_t nTileType, int32_t nTileSubType, int32_t nSubIndex);
// 2 internal functions (defined in .cpp)

} // namespace D2CMP::SRC::FindTiles