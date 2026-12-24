#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/D2Game.h"
#include "Source/Storm/H/stpl.h"
#include "Source/D2Headers/D2MaxPlayers.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ClientStrc;
struct D2DrlgActStrc;
struct D2InactiveUnitListStrc;
struct D2ObjectControlSub0x1110;
struct D2ObjectRngStrc;
struct D2PoolManagerStrc;
struct D2QuestDataStrc;
struct D2QuestTimerStrc;
struct D2TimerListStrc;
struct D2TimerStrc;
struct D2UnitNodeStrc;
struct D2UnitPartyControlSub;
struct D2UnitStrc;
typedef uint32_t eD2ArenaFlags;
typedef uint32_t eD2GSGameType;
typedef uint32_t eD2LevelId;
typedef uint8_t eD2HostGameType;

struct D2ObjectControlStrc;

#ifndef D2_DEFINED_D2ArenaControlStrc
#define D2_DEFINED_D2ArenaControlStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArenaControlStrc {
    eD2LevelId eLevelId; // Arena town level ID, read by GAME_GetTownLevelFromArenaCtrl
    int nArenaTxtRecord; // Index into ArenaTxt table - selects score values for kills/deaths
    eD2ArenaFlags eArenaFlags; // Masked with 0x3179C7 from game creation. Bit 0x400 = scores dirty.
    int nTemplateLevel; // Arena map template - only low byte used
}; D2_PACKED_END

#endif // D2_DEFINED_D2ArenaControlStrc
#ifndef D2_DEFINED_D2GameNpcArrayStrc
#define D2_DEFINED_D2GameNpcArrayStrc
struct D2GameNpcArrayStrc {
    D2GameNpcStrc pNpc[64];
};

#endif // D2_DEFINED_D2GameNpcArrayStrc
#ifndef D2_DEFINED_D2GameNpcControlStrc
#define D2_DEFINED_D2GameNpcControlStrc
#pragma pack(push, 1)
struct D2GameNpcControlStrc {
    int nNpcCount;
    struct D2GameNpcArrayStrc * pNpc;
    D2SeedStrc sSeed;
    int nNpcCount2;
};
#pragma pack(pop)

#endif // D2_DEFINED_D2GameNpcControlStrc
#ifndef D2_DEFINED_D2MonsterRegionStrc
#define D2_DEFINED_D2MonsterRegionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonsterRegionStrc {
    uint8_t nAct; // Act number from LevelsTxt
    uint8_t pad_0x1[3];
    int nRoomsCount; // Number of rooms processed
    int nRoomsWithMonsters; // Rooms that had monsters spawned
    int nLevelRoomsCount; // Total populated rooms in level, -1 = unset
    uint8_t nCounter; // Number of valid entries in pMonData
    uint8_t nTotalRarity; // Sum of all monster rarities
    uint8_t nSpawnCount; // Number of spawnable monster types
    uint8_t pad_0x13;
    D2MonsterRegionFieldStrc pMonData[13]; // Monster type data for this level
    int nMonsterDensity; // Monster density from Levels.txt (capped at 10000)
    uint8_t nBossMin; // MonUMin from Levels.txt
    uint8_t nBossMax; // MonUMax from Levels.txt
    uint8_t nMonWander; // MonWndr from Levels.txt
    uint8_t pad_0x2BF;
    eD2LevelId eLevelId; // Level ID this region belongs to
    int nMonsterCounter; // Wandering monster counter (max 3)
    int dwUniqueCount; // Number of unique monsters spawned
    int dwMonSpawnCount; // Total monsters spawned in level
    int dwMonKillCount; // Monsters killed in level
    int nBehaviorType; // AI behavior variant, 0-3 random for lvl>=40, -1=unset
    uint8_t bQuest; // Quest flag from Levels.txt
    uint8_t field_0x2d9;
    uint8_t field_0x2da;
    uint8_t field_0x2db;
    int dwDungeonLevel; // MonLvl or MonLvlEx from Levels.txt
    int dwDungeonLevelEx; // Same as dwDungeonLevel (set twice)
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonsterRegionStrc
#ifndef D2_DEFINED_D2ObjectRngShrines
#define D2_DEFINED_D2ObjectRngShrines
struct D2ObjectRngShrines {
    int32_t nShrinesCount[8];
    void * aShrinesRng[8];
};

#endif // D2_DEFINED_D2ObjectRngShrines
#ifndef D2_DEFINED_D2QuestControlStrc
#define D2_DEFINED_D2QuestControlStrc
struct D2QuestControlStrc {
    struct D2QuestDataStrc * pQuestData;
    BOOL bExecuting;
    BOOL bPickedSet;
    struct D2BitBufferStrc * pQuestFlags;
    struct D2QuestTimerStrc * pTimer;
    int nTickcount;
    D2SeedStrc sSeed;
    uint8_t nEventId;
};

#endif // D2_DEFINED_D2QuestControlStrc
#ifndef D2_DEFINED_D2TimerQueueStrc
#define D2_DEFINED_D2TimerQueueStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TimerQueueStrc {
    int nIndex;
    struct D2TimerStrc * pActiveTimersByType[5][64]; // 5 rows (unit type) of 64 frame buckets
    struct D2TimerStrc * pDispatchedTimersByType[5][64]; // 5 rows (unit type) of 64 frame buckets
    struct D2TimerStrc * pTimerListByType[5]; // Array of Events for each unit Type
    struct D2TimerStrc * pTimerTemp; // next timer saved across the callback by the EVENT_Dispatch*Timers loops; compared against a timer in sRemoveAndRecycleTimer
    struct D2TimerListStrc * pTimerList;
}; D2_PACKED_END

#endif // D2_DEFINED_D2TimerQueueStrc
#ifndef D2_DEFINED_D2UnitPartyControl
#define D2_DEFINED_D2UnitPartyControl
struct D2UnitPartyControl {
    int16_t nPartyId;
    struct D2UnitPartyControlSub * pSub;
};

#endif // D2_DEFINED_D2UnitPartyControl
struct SGAMEDATA : public TSHashObject<SGAMEDATA, HASHKEY_NONE> {
    LPCRITICAL_SECTION lpCriticalSection;
    struct D2PoolManagerStrc * pMemoryPool;
    uint32_t pBnetGameData; // Battle.net game data ptr from BattleNetServerService->fpSetGameData()
    int32_t bGameIsSetup; // Set to 1 when game is initialized in both InitializeD2Game and InitializeBnetD2Game
    uint16_t nServerToken;
    char szGameName[16]; // 16 chars max
    char szGamePassword[16]; // 16 chars max
    char szGameDescription[32]; // 32 chars max
    eD2HostGameType nGameType;
    uint8_t nTemplateLevel;
    uint8_t nReserved; // Reserved byte from create game packet (bReserved in InitializeBnetD2Game)
    uint8_t nDifficulty;
    uint8_t nLadder; // Reserved byte from create game packet (bLadder in InitializeBnetD2Game)
    uint8_t pad_0x6F; // Padding
    int32_t bExpansion; // 0=Classic, 1=Expansion
    eD2GSGameType eGameType;
    uint16_t wItemFormat;
    uint16_t pad_0x7A; // Alignment padding after wItemFormat
    D2SeedStrc pInitSeed; // LoSeed set when GameSeed is created, HiSeed set when ObjectRegion is created
    int32_t bInitSeed; // 1 if GameSeed forced, 0 if random
    struct D2ClientStrc * pClient; // ptClientLastJoined
    int nClientsCount;
    uint32_t anUnitGuidCounters[6];
    int dwGameFrame; // Current Frame (FrameCounter)
    int dwCycleLastSecond;
    int dwCycleCount;
    int dwTickCount;
    struct D2TimerQueueStrc * pTimerQueue;
    struct D2DrlgActStrc * pAct[5];
    D2SeedStrc pGameSeed;
    struct D2InactiveUnitListStrc * pInactiveUnitList[5];
    uint32_t dwMonSeed;
    struct D2MonsterRegionStrc * pMonsterRegion[1024];
    struct D2ObjectControlStrc * pObjectControl;
    struct D2QuestControlStrc * pQuestControl;
    struct D2UnitNodeStrc * pUnitNodes[D2_UNIT_NODE_LISTS]; // the players' lists, then the good and the neutral units' (D2MaxPlayers.h); the offsets after it are those of D2_MAX_PLAYERS 8
    struct D2UnitStrc * pUnitList[5][128]; // per unit type (player, monster, object, missile, item), 128 GUID hash buckets each
    struct D2UnitStrc * pWarpTileList;
    uint32_t fUniqueSpawn[128];
    struct D2GameNpcControlStrc * pNpcControl;
    struct D2ArenaControlStrc * pArenaCtrl;
    struct D2UnitPartyControl * pPartyControl;
    uint8_t nBossFlagList[64];
    uint32_t nPathCount[17];
    int nPathCountCount;
    int32_t bUpdateStatsTick; // Tick timestamp for stat update timing
    int dwStatsTick;
    int dwLastUpdateTick;
    uint32_t dwLastActivityTime; // GetHighResolutionTime seconds of the last accepted client packet; set at game creation, clamped to >=2 (1 is the force-close sentinel). GameTickCallback closes the game (0xB0 to every client) when it is 1 or more than 0x708 s old. Was dwThreadPriority.
    int dwUpdateTick;
    int pQServerHashLink; // QServer game token hash chain next pointer (TSHashTable intrusive link)
    int dwUnknown;
    int dwServerGame;
    struct SGAMEDATA * pPrev;
    struct SGAMEDATA * pNext;
    int dwException; // 1=NULL deref, 2=0xC0000001, 3=Assert blank, 4=Alloc 1.7Gb
    int nUberQuestObjectCount; // Uber quest object tracking counter (ForgottenSands/MatronsDen/FurnaceOfPain)
    int nUberQuestObjectIndex; // Uber quest object index, compared against (pInitSeed.nSeedLow % 3 + 3) in InitUbersMaybe
    int bUberBaal; // Uber Baal quest flag
    int bUberDiablo; // Uber Diablo quest flag
};

#ifndef D2_DEFINED_D2ObjectControlStrc
#define D2_DEFINED_D2ObjectControlStrc
#pragma pack(push, 1)
struct D2ObjectControlStrc {
    D2SeedStrc sSeed; // Object control seed
    D2ObjectRngShrines sShrinesRng; // Shrine RNG buckets by effect class
    struct D2ObjectRngStrc * aLevelsRng[1024]; // Per-level object RNG pointers indexed by level id (index 0 reserved)
    short aObjectTypeCount[100]; // Count of spawned objects per object class bucket
    struct D2ObjectControlSub0x1110 * pSub0x1110; // Waypoint activation history list head
};
#pragma pack(pop)

#endif // D2_DEFINED_D2ObjectControlStrc
namespace D2Client::GAME::Game {

::SGAMEDATA * __thiscall ScalarDeletingDestructor(::SGAMEDATA * pThis, uint32_t dwFlags);
// Implicit copy constructor: clears both hash-object links,
// copies the remaining fields; returns this. Called from TSGrowableArray<SGAMEDATA>::ReallocData.
::SGAMEDATA * __thiscall CopyConstructor(::SGAMEDATA * pThis, ::SGAMEDATA * pSource);

} // namespace D2Client::GAME::Game

// The hash table's chunk type, named so offsetof can take it (a template-id has a comma).
typedef TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE> SGAMEDATAChunk;

#include "Source/D2Client/Game/Game/SGAMEDATA.inline.h"
