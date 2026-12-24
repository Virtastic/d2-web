#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2InventoryStrc;
struct D2UnitStrc;
typedef uint32_t eD2BodyLocDWORD;

#ifndef D2_DEFINED_D2CompositListStrc
#define D2_DEFINED_D2CompositListStrc
struct D2CompositListStrc {
    char iItemType[4];
    int nWeaponClassIndex;
};

#endif // D2_DEFINED_D2CompositListStrc
#ifndef D2_DEFINED_D2CompositTxt
#define D2_DEFINED_D2CompositTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2CompositTxt {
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

#endif // D2_DEFINED_D2CompositTxt
#ifndef D2_DEFINED_D2MonModeTxt
#define D2_DEFINED_D2MonModeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonModeTxt {
    char name[32];
    char token[4];
    uint8_t DT_Dir;
    uint8_t NU_Dir;
    uint8_t WL_Dir;
    uint8_t GH_Dir;
    uint8_t A1_Dir;
    uint8_t A2_Dir;
    uint8_t BL_Dir;
    uint8_t SC_Dir;
    uint8_t S1_Dir;
    uint8_t S2_Dir;
    uint8_t S3_Dir;
    uint8_t S4_Dir;
    uint8_t DD_Dir;
    uint8_t KB_Dir;
    uint8_t SQ_Dir;
    uint8_t RN_Dir;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonModeTxt
namespace D2Common::COMPOSIT::Composit {

uint32_t __stdcall GetWeaponClassWithTransform(struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory, uint32_t * pnWeaponClassIndex, int32_t nMode, int32_t bIgnoreTransform);
BOOL __stdcall DoesBodyHaveAppearanceColors(int32_t nBodyIndex);
BOOL __stdcall HasWeaponDrawn(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetBodyPartTransform(eD2BodyLocDWORD nBodyIndex, uint8_t * pbyTransforms);
void __stdcall GetCofPathWithTransform(struct D2UnitStrc * pUnit, LPSTR szText, int * pnWeaponClass, int32_t bBuildFullPath, uint32_t bSpecialHandling, struct D2InventoryStrc * pInventory, uint32_t nModeOverride);
int __stdcall GetItemTypeIndex(int32_t iItemType);
uint32_t __stdcall ResolveWeaponClass(struct D2UnitStrc * pUnit, int32_t nUnitType, int32_t nClassIndex, int32_t nMode, struct D2InventoryStrc * pInventory, int32_t * pnWeaponClassIndex);
void __stdcall BuildCofPath(struct D2UnitStrc * pUnit, uint32_t nPlrClass, uint32_t nItemCode, uint32_t nCompType, struct D2InventoryStrc * pInventory, LPSTR szOutCofPath, int32_t * pOutWeaponClass, int32_t bBuildFullPath, uint32_t bSpecialHandling);

} // namespace D2Common::COMPOSIT::Composit