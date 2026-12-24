#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/D2DrlgGridStrc.h"

// Forward declarations
struct D2DrlgCoordStrc;
struct D2DrlgFileStrc;
struct D2DrlgVertexStrc;
struct D2LvlPrestTxt;
struct D2PresetUnitStrc;

#ifndef D2_DEFINED_D2DrlgMapStrc
#define D2_DEFINED_D2DrlgMapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgMapStrc {
    int nNumber; // LvlPrest ID
    int nRandomMapFileSelector; // Randomly selected file index from pTxtLevelPrest->Files
    struct D2LvlPrestTxt * pTxtLevelPrest;
    struct D2DrlgFileStrc * pDrlgFile; // Loaded DS1 file data
    int nRealOffsetX; // World X position
    int nRealOffsetY; // World Y position
    int nSizeX; // Width in tiles
    int nSizeY; // Height in tiles
    struct D2DrlgVertexStrc * pVertices; // Vertices linked list. Non-null also acts as bHasInfo for pMapGrid.
    D2DrlgGridStrc pMapGrid; // Embedded grid structure (20 bytes)
    struct D2PresetUnitStrc * pPresetUnit; // Linked list of preset units from DrlgFile
    int bInited; // BOOL - Set to 1 during AllocDrlgMap
    int nPops; // Number of pop locations
    int * pPopsIndex; // Array of pop tile indices [nPops]
    int * pPopsSubIndex; // Array of pop sub-indices [nPops]
    int * pPopsOrientation; // Array of pop orientations [nPops]
    struct D2DrlgCoordStrc * pPosLocation; // Array of pop location coordinates [nPops]
    struct D2DrlgMapStrc * pNext; // Next DrlgMap in linked list (pLevel->pDrlgMapFirst)
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgMapStrc