#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AnimDataStrc;
struct D2InventoryStrc;
struct D2PoolManagerStrc;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2AnimDataRecordStrc
#define D2_DEFINED_D2AnimDataRecordStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AnimDataRecordStrc {
    char szAnimDataName[8];
    int nFrames;
    uint32_t nAnimSpeed;
    uint8_t pFrameFlags[144];
}; D2_PACKED_END

#endif // D2_DEFINED_D2AnimDataRecordStrc
namespace D2Common::DATATBLS::AnimTbls {

struct D2AnimDataStrc * __fastcall AllocTxtAnimTbls(struct D2PoolManagerStrc * pMemory);
void __fastcall AnimDataFreeAnimDataRecord(struct D2AnimDataStrc * pAnimData);
struct D2AnimDataRecordStrc * __fastcall AnimDataGetAnimDataForUnit(struct D2UnitStrc * pUnit, uint32_t nClassId, uint32_t nCofMode, uint32_t nWeaponClass, struct D2InventoryStrc * pInventory);
BOOL __stdcall AnimDataGetFramesSpeedAndTrigger(char * pszName, uint32_t * pnFrameCount, int * pnAnimSpeed, uint32_t * pnTriggerFrame);
// 2 internal functions (defined in .cpp)

} // namespace D2Common::DATATBLS::AnimTbls