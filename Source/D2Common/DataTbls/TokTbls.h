#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArmTypeTxt;
struct D2CompositTxt;
struct D2GridScreenCoordinates;
struct D2InventoryEntryStrc;
struct D2InventoryScreenCoordinates;
struct D2InventoryTxt;
struct D2MonModeTxt;
struct D2PoolManagerStrc;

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
#ifndef D2_DEFINED_D2InventoryScreenCoordinates
#define D2_DEFINED_D2InventoryScreenCoordinates
struct D2InventoryScreenCoordinates {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
};

#endif // D2_DEFINED_D2InventoryScreenCoordinates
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
#ifndef D2_DEFINED_D2ObjModeTxt
#define D2_DEFINED_D2ObjModeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjModeTxt {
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

#endif // D2_DEFINED_D2ObjModeTxt
#ifndef D2_DEFINED_D2ObjTypeTxt
#define D2_DEFINED_D2ObjTypeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjTypeTxt {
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

#endif // D2_DEFINED_D2ObjTypeTxt
#ifndef D2_DEFINED_D2PlrTypeModeTxt
#define D2_DEFINED_D2PlrTypeModeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2PlrTypeModeTxt {
    char szName[32];
    char szToken[4];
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

#endif // D2_DEFINED_D2PlrTypeModeTxt
namespace D2Common::DATATBLS::TokTbls {

struct D2PlrTypeModeTxt * __stdcall TxtGetPlrTypeModeLine(uint32_t nMode, int32_t nModeIndex);
struct D2MonModeTxt * __stdcall TxtGetMonModeLine(uint32_t nId, int32_t nModeIndex);
struct D2ObjTypeTxt * __stdcall TxtGetObjTypeModeLine(uint32_t nId, int32_t nModeIndex);
struct D2CompositTxt * __stdcall TxtCompositGetLine(int32_t nId);
struct D2ArmTypeTxt * __stdcall TxtGetArmTypeLine(int32_t nId);
void __stdcall GetInvDimensions(int32_t neInventoryPage, int32_t nScreenMode, struct D2InventoryScreenCoordinates * pOutput);
void __stdcall GetGridDimensions(int32_t neInventoryPage, int32_t nScreenMode, struct D2GridScreenCoordinates * pOutput);
void __stdcall GetBodyDimensions(int32_t neInventoryPage, int32_t nScreenMode, struct D2InventoryEntryStrc * pOutput, eInventoryBodyLoc eBodyLoc);
// Loads and merges plrtype.txt and plrmode.txt token tables
// into a single contiguous server allocation. Compiles both tables (fields: name/ASCII, token/RAW4) via
// CompileTxt, concatenates them, frees the intermediate bins, and stores the combined pointer in
// pTxtPlrTypeMode1/2/3 with total count in nTxtPlrTypeModeSize.
void __fastcall AllocTxtPlrmodePlrtype(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocTxtMonmode(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocTxtObjtypeObjmode(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocTxtComposit(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocTxtArmtype(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTokenTables();
void __fastcall AllocTxtInventory(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeInventoryTable();
// 2 internal functions (defined in .cpp)

} // namespace D2Common::DATATBLS::TokTbls