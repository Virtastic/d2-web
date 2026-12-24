#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/Preset.h"

struct D2DrlgSubstGroupStrc;

#ifndef D2_DEFINED_D2DrlgFileStrc
#define D2_DEFINED_D2DrlgFileStrc
struct D2DrlgFileStrc {
    int nAct; // DS1 act field (version >= 10). Values 1 or 2 enable tag/subst layer.
    void * pDS1File; // Raw loaded DS1 file buffer. Freed with FreeClientMemory.
    int unk0x08; // Unused/zeroed. Never written after memset init.
    int nWidth; // DS1 width in cells (from the DS1 header)
    int nHeight; // DS1 height in cells (from the DS1 header)
    int nWallLayers; // Number of wall layers (1-4, capped at 4)
    int nFloorLayers; // Number of floor layers (1-2, default 1)
    void * pTileTypeLayer[4]; // Wall orientation/direction data pointers per wall layer
    void * pWallLayer[4]; // Wall cell/flags data pointers per wall layer
    void * pFloorLayer[2]; // Floor cell data pointers per floor layer
    void * pShadowLayer; // Shadow layer data pointer
    void * pSubstGroupTags; // Substitution group tag layer data. Present when nAct is 1 or 2.
    int nSubstGroups; // Number of substitution groups (version >= 12)
    struct D2DrlgSubstGroupStrc * pSubstGroups; // Array of substitution groups. Separately allocated, freed with FreeServerMemory.
    struct D2PresetUnitStrc * pPresetUnit; // Linked list head of preset units (objects, monsters, items parsed from DS1)
    int unk0x58; // Unknown. Zeroed on init, no known writes.
};

#endif // D2_DEFINED_D2DrlgFileStrc
#ifndef D2_DEFINED_D2DrlgSubstGroupStrc
#define D2_DEFINED_D2DrlgSubstGroupStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgSubstGroupStrc {
    D2DrlgCoordStrc tBox; // Bounding box of the substitution group (nPosX, nPosY, nWidth, nHeight)
    int nProbability; // Substitution probability/chance (DS1 version >= 13)
    int nVariantCount; // Unknown substitution group field
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgSubstGroupStrc