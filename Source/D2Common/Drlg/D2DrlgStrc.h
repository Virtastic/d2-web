#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2RoomExStrc.h"

// Forward declarations
struct D2DrlgActStrc;
struct D2DrlgActWarpsInfoStrc;
struct D2DrlgLevelStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2TileLibraryHashStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
#ifndef D2_DEFINED_FN_fAutoMap
#define D2_DEFINED_FN_fAutoMap
typedef void (__stdcall *fAutoMap)(struct D2RoomStrc * pDrlgRoomEx);
#endif
#ifndef D2_DEFINED_FN_fTownAutoMap
#define D2_DEFINED_FN_fTownAutoMap
typedef void (__stdcall *fTownAutoMap)(eD2LevelId eD2LevelId, int FileIndex, int nCenterX, int nCenterY);
#endif

#ifndef D2_DEFINED_D2DrlgStrc
#define D2_DEFINED_D2DrlgStrc
#pragma pack(push, 1)
struct D2DrlgStrc {
    D2SeedStrc nSeed;
    int nRoomDataGeneration;
    struct D2TileLibraryHashStrc * apTileProjects[32];
    uint32_t dwFlags;
    struct D2DrlgActWarpsInfoStrc * pWarpsInfo;
    int nStaffTombLevel; // Act II: Horadric staff tomb level id (LEVEL_TALRASHASTOMB1 + staffOffset 0..6).
    uint8_t nRoomInitBatchCount;
    uint8_t _pad099[3];
    struct SGAMEDATA * pGame;
    D2RoomExStrc aSubA0[4]; // 4 RoomEx activation priority-queue sentinels (priority 0-3); intrusive circular doubly-linked list heads. Each is a D2RoomExStrc punned as a list sentinel (only pStatusNext/pStatusPrev/fRoomStatus used).
    uint8_t nDifficulty;
    uint8_t _pad451[3];
    void (__stdcall *pfAutoMap)(struct D2RoomStrc *);
    uint32_t dwGameLowSeed; // Unrolled act init seed (dwInitSeed param).
    uint8_t nActivationCountdown;
    uint8_t _pad45D[3];
    struct D2RoomExStrc * pActivationIterator; // struct D2RoomExStrc* - iterator for room activation loop
    struct D2PoolManagerStrc * pDS1MemPool;
    int nRoomDataFreeGeneration;
    struct D2DrlgActStrc * pAct;
    uint32_t dwStartSeed; // Rolled drlg seed (SEED_RollRandomNumber of nSeed); used to seed each level.
    int bJungleInterlink; // Act III: jungle interlink flag = seed LSB.
    struct D2PoolManagerStrc * pMemoryPool;
    struct D2DrlgLevelStrc * pLevel;
    uint8_t nActNo;
    uint8_t _pad481[3];
    int nBossTombLevel; // Act II: Duriel/boss tomb level id (LEVEL_TALRASHASTOMB1 + bossOffset 0..6, != staff).
    void (__stdcall *pfTownAutoMap)(eD2LevelId, int, int, int);
};
#pragma pack(pop)

#endif // D2_DEFINED_D2DrlgStrc