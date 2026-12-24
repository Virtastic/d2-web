#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2ObjectInitFnArg;
struct D2ObjectModeArg;
struct D2ObjectRngShrines;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;

struct D2ObjectRngStrc;

union AllocObjectControl_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2ObjectRngStrc * * ppLevelRngIter;
    struct D2ObjectRngShrines * pShrinesRngIter;
};

union AllocObjectControl_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct SGAMEDATA * pGameSaved;
    int32_t nShrineClassIdxLoop;
};

#ifndef D2_DEFINED_D2ObjectControlSub0x1110
#define D2_DEFINED_D2ObjectControlSub0x1110
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectControlSub0x1110 {
    struct D2RoomStrc * pRoom;
    POINT sCoords;
    struct D2ObjectControlSub0x1110 * pPrev;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ObjectControlSub0x1110
#ifndef D2_DEFINED_D2ObjectRngStrc
#define D2_DEFINED_D2ObjectRngStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectRngStrc {
    uint8_t nAct; // Act number from LevelsTxt
    uint8_t pad_0x1[3];
    int nRoomsProcessed;
    int nLevelRooms; // Init to 0x7FFFFFFF
    int pad_0xC;
    int nHealthShrines;
    int nPointsSize1; // Number of points1 entries, max 10
    int nPointsSize2; // Number of points2 entries, max 4
    int nMonClassId; // Cached monster class for object animations, init -1
    POINT aPoints2[4]; // Object placement exclusion zones
    POINT aPoints1[10]; // Object placement positions
}; D2_PACKED_END

#endif // D2_DEFINED_D2ObjectRngStrc
namespace D2Game::Objects::ObjectsRgn {

void __fastcall Debug(::SGAMEDATA * pGame);
// Allocates and initializes the per-game object-control
// region (D2ObjectControlStrc, pGame->pObjectControl) from the game memory pool. Seeds it deterministically
// from the game seed, then allocates one per-level D2ObjectRngStrc (init monster-class -1, act from LvlTbls,
// min-distance MAX) for every level in Levels.txt. Builds the shrine RNG buckets: counts Shrines.txt lines
// per effect-class (0..7), allocates a per-class index array, and fills each bucket with the shrine line
// indices so shrines can later be drawn randomly by effect class. Halts (ERROR) if pGame is null. Returns the
// low dword of the freshly advanced game seed.
int32_t __fastcall AllocObjectControl(::SGAMEDATA * pGame);
void __fastcall FreeObjectControl(::SGAMEDATA * pGame);
struct D2ObjectRngStrc * __fastcall GetObjectLevelRng(::SGAMEDATA * pGame, eD2LevelId eLevelId);
struct D2SeedStrc * __fastcall GetObjectControlSeed(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
struct D2ObjectRngShrines * __fastcall GetShrinesRng(::SGAMEDATA * pGame);
void __fastcall IncrementObjectTypeCount(::SGAMEDATA * pGame, uint32_t nObjectType);
void __fastcall SendChat(struct D2ClientStrc * pClient, char * * ppMessage);
void __thiscall SendDebugMessageToEveryone(::SGAMEDATA * pThis, char * pMessage);
void __fastcall AllocObjectControlSub0x1110(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom);
void __fastcall InitFuncWaypoint(struct D2ObjectInitFnArg * pInitArg);
bool __fastcall CheckPoints2Capacity(::SGAMEDATA * pGame, eD2LevelId eLevel);
uint8_t __fastcall CheckDensityThreshold(::SGAMEDATA * pGame, eD2LevelId eLevel);
bool __fastcall CheckPointsCapacity(::SGAMEDATA * pGame, eD2LevelId eLevel);
void __fastcall IncrementLevelSpawnCount(::SGAMEDATA * pGame, eD2LevelId eLevel);
bool __fastcall IsPositionClearOfPoints2(::SGAMEDATA * pGame, eD2LevelId eLevel, int32_t nX, int32_t nY);
void __fastcall AddPointsToLevelRngPoints2(::SGAMEDATA * pGame, eD2LevelId eLevel, int32_t nX, int32_t nY);
bool __fastcall IsPositionClearOfPoints1(::SGAMEDATA * pGame, eD2LevelId eLevel, int32_t nX, int32_t nY);
void __fastcall AddPointsToLevelRngPoints1(::SGAMEDATA * pGame, eD2LevelId eLevel, int32_t nX, int32_t nY);
int32_t __fastcall GetTrapMonsterClassId(struct D2ObjectModeArg * pObjectModeArg);

} // namespace D2Game::Objects::ObjectsRgn