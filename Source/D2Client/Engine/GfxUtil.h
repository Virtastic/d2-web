#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CofTextureCacheEntryStrc;
struct D2GfxDataStrc;
struct D2GfxUnknown_0xa8;
struct D2InventoryStrc;
struct D2MonStatsTxt;
struct D2UnitStrc;
struct DC6;
struct DC6Block;
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2CofHeaderDisk
#define D2_DEFINED_D2CofHeaderDisk
// A .cof file read in place: the 0x1c-byte header, then nLayers layer records.
D2_PACKED_BEGIN struct __attribute__((packed)) D2CofHeaderDisk {
    uint8_t nLayers;
    uint8_t nFrames;
    uint8_t nDirections;
    uint8_t nVersion;
    uint32_t dwUnk0x04;
    int nXMin;
    int nXMax;
    int nYMin;
    int nYMax;
    uint16_t nAnimRate;
    uint16_t nUnk0x1A;
}; D2_PACKED_END
static_assert(sizeof(D2CofHeaderDisk) == 0x1c, "D2CofHeaderDisk: the .cof header is 0x1c bytes on disk");
#endif // D2_DEFINED_D2CofHeaderDisk
#ifndef D2_DEFINED_D2CofLayerDisk
#define D2_DEFINED_D2CofLayerDisk
// One .cof layer record, 9 bytes on disk. Fields 1..4 are named by the accessors that read them.
D2_PACKED_BEGIN struct __attribute__((packed)) D2CofLayerDisk {
    uint8_t nComponent;
    uint8_t nAnimSpeed;
    uint8_t nDirection;
    uint8_t nFrameCount;
    uint8_t nDrawOrder;
    char szWeaponClass[4];
}; D2_PACKED_END
static_assert(sizeof(D2CofLayerDisk) == 9, "D2CofLayerDisk: a .cof layer record is 9 bytes on disk");
#endif // D2_DEFINED_D2CofLayerDisk
#ifndef D2_DEFINED_D2MonCofComponentTableStrc
#define D2_DEFINED_D2MonCofComponentTableStrc
// The monster COF component table the precache passes as short *: the class id, then nRows rows of
// one variant byte per COF component.
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonCofComponentTableStrc {
    short nClassId;
    uint8_t nUnk0x02;
    uint8_t nRows;
    uint8_t aRows[3][16];
}; D2_PACKED_END
static_assert(sizeof(D2MonCofComponentTableStrc) == 0x34, "D2MonCofComponentTableStrc: the precache clears a 0x34-byte table");
#endif // D2_DEFINED_D2MonCofComponentTableStrc
#ifndef D2_DEFINED_D2ArmTypeTxt
#define D2_DEFINED_D2ArmTypeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArmTypeTxt {
    char name[32];
    char token[4];
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ArmTypeTxt
struct D2GfxUtilNodeStrc {
    uint32_t dwNodeData;
    int32_t nType;
    int32_t nId;
    struct D2GfxUtilNodeStrc * pNext;
};

union GFXUTIL_BuildCofParams_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int nEffectiveClassId;
    struct D2CofLayerDisk * pCofLayer;
};

namespace D2Client::Engine::GfxUtil {

uint8_t __fastcall GetCompositePaletteIndex(struct D2UnitStrc * pUnit, uint8_t byComponent);
void __stdcall InitModeTokens();
int32_t __fastcall GetUnitToken(struct D2UnitStrc * pUnitStrc, eD2UnitType eUnitType, int nId);
void __fastcall NormalizeItemMode(struct D2UnitStrc * pUnitStrc, uint32_t * pnMode);
void __fastcall GetArmorAppearanceFromTorso(struct D2UnitStrc * pUnitStrc, struct D2InventoryStrc * pInventory, BOOL bCheckBroken, uint8_t * pOutAppearance);
uint32_t __fastcall IsDC6BlockOnScreen(struct DC6Block * pDC6Block, int32_t nDrawX, int32_t nScreenY, BOOL bFlipped);
BOOL __fastcall UnitHasAnimMode(struct D2UnitStrc * pUnit, uint32_t nMode);
void * __fastcall GetCofHeader(void * pData);
uint32_t __fastcall GetCofFrameCount(uint8_t * pbCof, uint32_t nComponent);
uint32_t __fastcall GetCofAnimSpeed(uint8_t * pbCof, uint32_t nComponent);
uint32_t __fastcall GetCofDirection(uint8_t * pbCof, uint32_t nComponent);
uint8_t * __fastcall GetCofLayerData(uint8_t * pbCof, int32_t nDirection, int32_t nLayerOffset);
uint32_t __fastcall GetCofDrawOrder(uint8_t * pbCof, uint32_t nComponent);
int __fastcall IsValidUnitType(struct D2UnitStrc * pUnit);
uint8_t __fastcall GetGfxInfoComponent(struct D2UnitStrc * pUnit, int32_t nComponent);
void __fastcall SetGfxInfoComponent(struct D2UnitStrc * pUnit, int32_t nComponentIndex, uint8_t byComponentVal);
void __fastcall CalcDirectionAndFrame(struct D2UnitStrc * pUnit, int32_t nAnimDir, int32_t nTypeId, int32_t nCofComponent, uint32_t * pnDirection, uint32_t * pnFrameHandler, int * pnNumDirections, uint32_t nNumDirs, int32_t nAnimMode);
BOOL __fastcall GetEtherealTransparency(struct D2UnitStrc * pUnit, int32_t nComponent, uint32_t * pOutTransTable, uint32_t nItemClassId);
uint8_t * __fastcall GetItemColorForBodyLoc(struct D2UnitStrc * pUnit, int32_t nBodyLoc, uint8_t * pDefaultColor);
uint32_t __fastcall GetUnitCofDirectionOnScreen(struct D2UnitStrc * pUnit, uint32_t nUnitDirection);
int32_t __fastcall DC6AssignParams(struct D2GfxDataStrc * pGfxData, struct D2UnitStrc * pUnit, struct DC6 * pDC6, int32_t nDirection, int32_t nFrameNumber, int * pnOutItemClassId, uint8_t nComponentType, int32_t nMode);
int32_t __fastcall InitAndBuildMonsterCofParams(struct D2GfxDataStrc * pGfxData, int32_t nDirection, int32_t nFrameNumber, uint8_t nComponentType, int32_t nAnimMode, int32_t nWeaponClass, struct D2CofTextureCacheEntryStrc * pCofFile, short * pComponentTable, struct D2MonStatsTxt * pMonStatsTxt, int32_t nComponentRow);
int32_t __fastcall CalcMaxSpriteHeight(struct D2UnitStrc * pUnit, uint8_t * pbyLayerCount, uint8_t * pLayerArray, int * pOutMaxY, int32_t nPaletteShift, uint32_t nFrame);
int32_t __fastcall GetOverlayFrameDelay(struct D2UnitStrc * pUnit, struct D2GfxUnknown_0xa8 * pOverlayEntry);
void __fastcall GetOverlayDimensions(struct D2UnitStrc * pUnit, int nPaletteShift, uint32_t nAnimMode, uint32_t * pOutWidth, uint32_t * pOutHeight);
uint32_t __fastcall IsUnitSpriteOnScreen(struct D2UnitStrc * pUnit, int32_t nWorldX, int32_t nWorldY);
void * __fastcall ReturnArgument(void * pData);
void * __fastcall ReturnArgument2(void * pData);
// 10 internal functions (defined in .cpp)

} // namespace D2Client::Engine::GfxUtil