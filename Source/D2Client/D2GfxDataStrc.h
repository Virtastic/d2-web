#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct DC6;
struct DC6Block;
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2GfxDataStrc
#define D2_DEFINED_D2GfxDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxDataStrc {
    int nFrameNumber; // Current animation frame index
    uint8_t dwFlags; // Flags: bit1=overlay, bit3=local player unit
    uint8_t nComponentType; // COF component/body location index (0-15)
    uint8_t pad_0x6[2]; // Padding
    eD2UnitType eUnitType; // Unit type (player/monster/object/missile/item)
    int nClassId; // Unit class ID
    int nMode; // Animation mode index
    int nOverlayId; // Overlay texture ID (used for UNIT_WARP/overlays)
    union {
        uint32_t nUnitToken;
        char szUnitToken[4]; // the same token read byte by byte: sLoadDC6 builds the path from it
    };
    union {
        uint32_t nCompositToken; // Composit token (from gTxtCompositTokens indexed by component type)
        char szCompositToken[4]; // byte view: read by sLoadDC6
    };
    uint32_t nArmorToken; // Weapon/armor token string (4-char, e.g. lit, xxx)
    uint32_t nModeToken; // Mode token (from gPlrModeTokens/gMonModeTokens/gObjModeTokens)
    uint32_t nWeaponClass; // Weapon class / COF weapon configuration index
    char * szFilename; // DC6/COF filename pointer (used for overlays: pTxtOverlay.Filename)
    uint32_t nFrameCount; // frames in the loaded sprite: SPRITECACHE_FindByHash copies it from the cache entry; sCalcSpriteBounds halts when the requested frame exceeds it
    struct DC6 * pDC6; // DC6 sprite file pointer
    int bLoaded; // Sprite loaded/valid flag
    struct DC6Block * pDC6Block; // DC6 frame block (specific frame data, loaded by sprite cache)
    int nDirection; // direction in 1/64 turns (0..0x3f): scaled nDirection*nDirections>>6 to a sprite direction (GetOrLoadSprite/PrecacheSpriteSync), bounded < 0x40 in GetDC6BlockFromGfxData; used directly as the frame for UNIT_ITEM in LoadCelFileAndCache
    uint32_t dwRenderFlags; // Rendering flags: bit1=apply palette color transform
}; D2_PACKED_END

#endif // D2_DEFINED_D2GfxDataStrc