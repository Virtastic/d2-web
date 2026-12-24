#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef int eD2ItemFlag;

#ifndef D2_DEFINED_D2UnknownItemRelatedStruct
#define D2_DEFINED_D2UnknownItemRelatedStruct
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnknownItemRelatedStruct {
    char nEquipLoc; // 5-bit equip slot from save file
    uint8_t nStorageType; // 3-bit storage location/page from save file
    uint32_t nItemLevel;
    uint32_t nItemClassid;
    char Mode;
    char eQuality;
    int nPriceMaybe;
    uint32_t durability;
    uint32_t maxDurability;
    uint32_t nPosX;
    uint32_t nPosY;
    int dwFileIndex;
    eD2ItemFlag neD2ItemFlag;
    uint32_t nInitSeed;
    uint32_t nModSeed;
    char pageMaybe;
    char bGrade;
    char szCustomName[16]; // sPlrSaveCreateItemFromSaveData copies this NUL-terminated field into D2ItemGenContextStrc.szCustomName
    uint16_t wItemFormat;
    char szCode[4];
}; D2_PACKED_END

#endif // D2_DEFINED_D2UnknownItemRelatedStruct