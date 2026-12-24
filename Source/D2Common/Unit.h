#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2CoordStrc.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/D2UnitDataItemStrc.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2BitBufferStrc;
struct D2CUnitEventStrc;
struct D2ClientStrc;
struct D2LightMapStrc;
struct D2MissileStreamStrc;
struct D2MonStatsTxt;
struct D2MonsterPathParamStrc;
struct D2PartyDataStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2SUnitEventStrc;
struct D2ShrinesTxt;
struct D2SoundListNodeStrc;
struct D2TradeRecordStrc;
struct D2UnitDataPlayerArenaStrc;
struct D2UnitDataPlayerInteractedNPCStrc;
struct D2UnitDataPlayerPetsStrc;
struct D2UnitFindArgStrc;
struct D2UnitPlayerListStrc;
struct D2UnitQuestDataListStrc;
struct D2UnitStrc;
struct D2WaypointStrc;
struct SGAMEDATA;
typedef int eD2ItemFlag;
typedef uint32_t eD2ItemQuality;
typedef uint32_t eD2LevelId;
typedef uint32_t eD2Skills;
typedef uint32_t eD2UnitStat;
typedef uint32_t eD2UnitType;
typedef uint32_t eSkillEType;
typedef uint8_t eInventoryPage;
#ifndef D2_DEFINED_FN_UNITFINDTEST
#define D2_DEFINED_FN_UNITFINDTEST
typedef int (__fastcall *UNITFINDTEST)(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
#endif

struct D2UnitFindsStrc;

#ifndef D2_DEFINED_D2StaticPathStrc
#define D2_DEFINED_D2StaticPathStrc
struct D2StaticPathStrc {
    struct D2RoomStrc * pRoom; // Room the static unit is in
    int nScreenX; // Screen X coord (warp target X for warps)
    int nScreenY; // Screen Y coord (warp target Y for warps)
    int nPosX; // World tile X position
    int nPosY; // World tile Y position
    int nUnkX; // Unknown X
    int nUnkY; // Unknown Y
    uint8_t nDirection; // Facing direction
    uint8_t bRoomNeedsUpdate;
    uint8_t field_0x1E;
    uint8_t field_0x1F;
};

#endif // D2_DEFINED_D2StaticPathStrc
#ifndef D2_DEFINED_D2TimerArgStrc
#define D2_DEFINED_D2TimerArgStrc
struct D2TimerArgStrc {
    void * pTimerList; // Head of the timer node list, which FrreeTimer walks before it frees this struct.
    int nUnitGUID;
};

#endif // D2_DEFINED_D2TimerArgStrc
#ifndef D2_DEFINED_D2UnitDataClientSide
#define D2_DEFINED_D2UnitDataClientSide
struct D2UnitDataClientSide {
    struct D2LightMapStrc * pLight; // Unit light map (freed in FreeAnyUnit)
    uint32_t dwStartLight; // Initial light radius (set by UNIT_SetLightRadiusX)
    int32_t nPaletteIndex; // Palette shift index
    uint8_t bUnitSfx; // True if SFX mode has been initialized for this unit
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint32_t nSfxMode; // Current animation mode for SFX playback
    struct D2SoundListNodeStrc * pUnitSfxData; // Linked list of sound sample data attached to unit
    uint32_t dwSfxTicks; // Tick count for general SFX timing
    uint32_t dwSfxAsyncTicks; // Tick count for async SFX (neutral sounds etc)
    uint32_t dwSfxStepTicks; // Tick count for footstep SFX timing
    BOOL bHasActiveSound; // True if unit currently has active sounds playing
    uint16_t nLastClickX; // Last click X coordinate
    uint16_t nLastClickY; // Last click Y coordinate
    struct D2CUnitEventStrc * pCUnitEventList; // Linked list of client unit events (state GFX callbacks)
};

#endif // D2_DEFINED_D2UnitDataClientSide
#ifndef D2_DEFINED_D2UnitDataItemStrc
#define D2_DEFINED_D2UnitDataItemStrc
#pragma pack(push, 1)
struct D2UnitDataItemStrc {
    eD2ItemQuality eQuality; // Item quality (normal, magic, rare, unique, etc)
    D2SeedStrc sSeed; // Item seed for random generation
    int32_t nPlayerGUID; // GUID of player who owns this item, -1 if none
    int nModSeed; // Modifier seed for affixes
    eD2ItemCmd eItemCmd; // Current item command/action
    eD2ItemFlag dwItemFlags; // Item flags bitmask
    int nRealmData0;
    int nRealmData1;
    int nActionStamp; // Action timestamp
    int nFileIndex; // File/record index
    int nItemLevel; // Item level (ilvl)
    uint16_t wItemVersion; // Item version
    uint16_t wRarePrefix; // Rare name prefix index
    uint16_t wRareSuffix; // Rare name suffix index
    uint16_t wAutoMagic; // Automagic affix index
    uint16_t wMagicPrefix[3]; // Magic prefix indices (up to 3)
    uint16_t wMagicSuffix[3]; // Magic suffix indices (up to 3)
    eD2BodyLoc eBodyLoc; // Body location when equipped
    eInventoryPage ePage; // Current inventory page
    uint8_t eExchangePage; // Exchange/trade page
    uint8_t ePreviousPage; // Previous page before move
    uint8_t nEarLevel; // Ear level (for player ears)
    BYTE bVariant; // Item variant flag
    char szPlayerName[16]; // Player name (for ears/personalized items)
    int16_t wRuneWordIndex; // Runeword ID
    D2ItemInventoryNodeStrc sInvNode; // Socketed items inventory
};
#pragma pack(pop)

#endif // D2_DEFINED_D2UnitDataItemStrc
#ifndef D2_DEFINED_D2UnitDataMissileStrc
#define D2_DEFINED_D2UnitDataMissileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataMissileStrc {
    int unk0x00; // Unknown dword 0
    int dwStreamMissileAndRange; // two int16: nStreamMissile, nStreamRange
    int16_t nActivateFrame; // Frame at which missile activates
    int16_t nSkillNo; // Skill ID that created this missile
    int16_t nSkillLevel; // Level of skill that created this missile
    int16_t nTotalFrames; // Total animation frames
    int16_t nCurrentFrame; // Current animation frame
    int16_t unk0x12;
    uint32_t dwMissileFlags; // Missile behavior flags
    eD2UnitType eOwnerType; // Unit type of the missile owner
    int32_t nOwnerGUID; // GUID of the owner unit, -1 if none
    eD2UnitType eTargetType; // Unit type of the target
    int32_t nTargetGUID; // GUID of the target unit
    int nHomeStatus; // Homing status
    int sCoords; // Target/origin coordinates (packed short x,y)
    struct D2MissileStreamStrc * pStream; // Unknown last field
}; D2_PACKED_END

#endif // D2_DEFINED_D2UnitDataMissileStrc
#ifndef D2_DEFINED_D2MonsterPathParamOrNameUnion
#define D2_DEFINED_D2MonsterPathParamOrNameUnion
union D2MonsterPathParamOrNameUnion {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t * wszMonsterName; // client/common: super-unique name buffer (SetSuperUniqueName), freed by D2Client FreeMonster
    struct D2MonsterPathParamStrc * pPathParam; // server: AllocAiParam block
};

#endif // D2_DEFINED_D2MonsterPathParamOrNameUnion
#ifndef D2_DEFINED_D2MonsterAiGeneralOrClientFlagsUnion
#define D2_DEFINED_D2MonsterAiGeneralOrClientFlagsUnion
union D2MonsterAiGeneralOrClientFlagsUnion {
    struct D2AiGeneralStrc * pAiGeneral; // server: AI general state
    uint16_t wClientFlags; // client: monster flag word (bit 0 set while interacting, name-modifier mask bits)
};

#endif // D2_DEFINED_D2MonsterAiGeneralOrClientFlagsUnion
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataMonsterStrc {
    struct D2MonStatsTxt * pMonStatsTxt; // Pointer to MonStats.txt record
    uint8_t Components[16]; // HD,TR,LG,RA,LA,RH,LH,S1..S8,+1pad. Indices 0-15
    uint16_t nNameSeed; // Seed for random unique name generation
    uint16_t eMonsterType; // Flags: 0x02=SUPERUNIQUE,0x08=UNIQUE,0x10=MINION,0x20=POSSESSED,0x40=GHOSTLY,0x80=MULTISHOT,0x100=MSG
    int nDurielUnk; // Unknown field 0x18, possibly related to anim mode
    uint8_t MonUModList[9]; // Monster unique modifier list, 9 entries
    uint8_t pad0x25; // Padding before nBossNo
    int16_t nBossNo; // SuperUnique boss index
    D2MonsterAiGeneralOrClientFlagsUnion pAiGeneralOrClientFlags; // Server: struct D2AiGeneralStrc*. Client: uint16_t flag word.
    D2MonsterPathParamOrNameUnion pPathParamOrName; // Server: struct D2MonsterPathParamStrc* (0x24, MonsterMode.cpp). Client/common: wide super-unique name buffer.
    struct D2MonsterAiStrc * pMonsterAi; // Monster AI data
    int nAiRelated1; // AI related field 1, ptr-like in some contexts
    int nAiRelated2; // AI related field 2, ptr-like in some contexts
    int32_t nOwnerGUID; // GUID of owning unit (e.g. summoner)
    int32_t nNecroPetGUID; // GUID of necro pet (iron golem etc)
    int unk0x44;
    int unk0x48;
    int unk0x4C;
    uint8_t * pVision; // Vision/sight related pointer; CreateMonster stores the spawn room's struct D2RoomCoordListStrc* here (MonsterSetSpawnCoordList)
    int nAiState; // Current AI state
    eD2LevelId eLevelId; // Level where this monster was spawned
    uint16_t nSummonerFlags; // Summoner-related flags, set/cleared in SetUnsetSummonerFlags
    uint8_t unk0x5E;
    uint8_t unk0x5F;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2UnitDataObjectStrc
#define D2_DEFINED_D2UnitDataObjectStrc
struct D2UnitDataObjectStrc {
    struct D2ObjectsTxt * pTxtObjectsLine; // Pointer to Objects.txt record
    uint8_t nShrineId; // Shrine ID / interaction type; on a portal object it is the destination level id (DrawUnitUnderMouse passes it to GetLevelNameByLevelId)
    uint8_t nPortalFlags; // Portal flags, get/set in GetObjectPortalFlags/SetObjectPortalFlags
    uint8_t pad0x06; // Alignment padding before pTxtShrinesLine pointer
    uint8_t pad0x07; // Alignment padding before pTxtShrinesLine pointer
    struct D2ShrinesTxt * pTxtShrinesLine; // Pointer to Shrines.txt record
    int32_t nActivatingPlayerGUID; // Player GUID+1 who activated shrine (0=inactive). Set by OperateFuncActivateShrine, cleared by ObjmodeDeactivateShrine. Sent via 0x4D UnitCastSkill packet.
    int32_t unk0x10;
    int32_t unk0x14;
    int32_t nX; // Object X subtile coordinate, used in FindRoomBySubtileCoordinates
    int32_t nY; // Object Y subtile coordinate, used in FindRoomBySubtileCoordinates
    int32_t nLinkedPortalX; // X position of linked portal exit. Set by LinkPortalCoords from pUnit2->nPosX.
    int32_t nLinkedPortalY; // Y position of linked portal exit. Set by LinkPortalCoords from pUnit2->nPosY.
    char szOwnerName[16]; // Owner name, set by SetObjectDataOwnerName, 16 chars max
};

#endif // D2_DEFINED_D2UnitDataObjectStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataPlayerSkillUnknown {
    BOOL bUnknown;
    eSkillEType eSkill;
    eD2UnitType nUnitType;
    uint32_t nUid;
}; D2_PACKED_END

#pragma pack(push, 1)
struct D2UnitDataPlayerStrc {
    char szCharName[16]; // Inline character name, max 15 chars + null
    struct D2BitBufferStrc * pQuestRecord[3]; // struct D2BitBufferStrc* per difficulty
    struct D2WaypointStrc * pWaypoint[3]; // struct D2WaypointStrc* per difficulty
    uint32_t unk0x28;
    int32_t nPortalFlags; // Portal flags from GetPortalFlagFromLevelId
    void * pMonsterAi;
    struct D2UnitDataPlayerArenaStrc * pArena; // struct D2UnitDataPlayerArenaStrc*
    struct D2UnitPlayerListStrc * pPlayerList; // Linked list of player relationships (hostile, mute, squelch, party)
    uint32_t nOwnerGUID;
    uint32_t nNecroPet;
    struct D2UnitDataPlayerPetsStrc * pPets; // struct D2UnitDataPlayerPetsStrc*
    uint32_t dwUniqueId; // Unique player id
    int32_t bCutscenePending; // Cutscene-pending flag: set to 1 before S2C 0x61 (and on Q27 game entry), cleared by C2S 0x48 via ClearCutsceneFlag; 0 in AllocPlayerData
    int dwTradeState; // Trade state/action flags
    uint32_t nAiState;
    uint32_t nAcceptTradeTick; // Trade-accept timestamp/tick
    struct D2TradeRecordStrc * pTradeCopyInventory; // Trade snapshot copy
    struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNPCs[3]; // struct D2UnitDataPlayerInteractedNPCStrc* per difficulty
    int nInteractedNPCsRelated;
    eD2Skills eRightSkillId; // Current right skill id
    eD2Skills eLeftSkillId; // Current left skill id
    int nRightSkillOwnerGUID; // Owner GUID for right skill
    int nLeftSkillOwnerGUID; // Owner GUID for left skill
    eD2Skills eSwitchRightSkillId; // Switch/right skill id
    eD2Skills eSwitchLeftSkillId; // Switch/left skill id
    int nSwitchRightSkillOwnerGUID; // Owner GUID for switch/right skill
    int nSwitchLeftSkillOwnerGUID; // Owner GUID for switch/left skill
    int nWeaponGUID; // Equipped weapon GUID
    eD2Skills eUnknownSkill; // Secondary/aux skill slot
    struct D2PartyDataStrc * pPartyData; // struct D2PartyDataStrc*
    struct D2ClientStrc * pClient; // struct D2ClientStrc*
    uint8_t nPosHistoryIndex; // ring index into aPosHistory (0..19); PlrModesModeCallbackWalkRunBlock increments it as a byte. Was nHostileDelay (that field lives in D2UnitPlayerListStrc)
    uint8_t pad_0xA1[3];
    uint32_t dwPosHistoryTick; // tick of the last aPosHistory write; WalkRunBlock samples every 0x19 ticks
    D2CoordStrc aPosHistory[20]; // last 20 sampled positions (ring indexed by nPosHistoryIndex); hireling/pet AI follows them, RelocateUnit resets them
    int nRevealingMapRelated; // Map-reveal state; zeroed by PlayerCancelMapReveal
    int nRevealingMapRelated2; // Map-reveal state 2; zeroed by PlayerCancelMapReveal
    uint32_t bHasPendingInteract;
    uint32_t eQueuedSkillId;
    uint32_t eTargetUnitType;
    uint32_t nTargetUnitGUID;
    uint32_t dwHostileDelayTick;
    uint32_t unk0x164;
    uint32_t nGameFrame; // Game frame counter
};
#pragma pack(pop)

#ifndef D2_DEFINED_D2UnitDataServerSide
#define D2_DEFINED_D2UnitDataServerSide
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataServerSide {
    uint32_t dwInteractGUID; // GUID of the unit being interacted with (-1 = none)
    eD2UnitType dwInteractType; // eD2UnitType of the interacted unit (6 = none)
    uint8_t bInteracting; // 1 if currently interacting with an NPC/object
    uint8_t field_0x9;
    int16_t nEventSound; // event sound (timer update type) set by InitUpdateEventAttachEventSound, sent by SendSoundPacketToClient
    struct D2UnitStrc * pUpdateUnit; // Pointer to the unit being updated
    struct D2UnitQuestDataListStrc * pQuestEventList; // Linked list of quest event data attached to this unit
    uint8_t bSparkChest; // True if this is a sparkly chest
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    struct D2TimerArgStrc * pTimerArgs; // Timer arguments for object portals etc.
    struct SGAMEDATA * pGame; // Pointer to the game this unit belongs to
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    struct D2SUnitEventStrc * pSrvUnitEventList; // server unit-event list (SUnitEvent.cpp), head = newest
}; D2_PACKED_END

#endif // D2_DEFINED_D2UnitDataServerSide
struct D2UnitDataWarpStrc {
};

union D2UnitEvent {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2CUnitEventStrc * pClientEvent;
    struct D2SUnitEventStrc * pServerEvent;
};

#ifndef D2_DEFINED_D2UnitFindDataStrc
#define D2_DEFINED_D2UnitFindDataStrc
struct D2UnitFindDataStrc {
    struct D2PoolManagerStrc * pMemory;
    struct D2UnitFindsStrc * pUnitsArray;
    struct D2RoomStrc * pRoom;
    int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitFindArgStrc *);
    struct D2UnitFindArgStrc * pUnitFindArg;
    int nFlags;
    int nCountedUnits;
    int nUnitFindsSize;
    int nX;
    int nY;
    int nDistance;
};

#endif // D2_DEFINED_D2UnitFindDataStrc
#ifndef D2_DEFINED_D2UnitFindsStrc
#define D2_DEFINED_D2UnitFindsStrc
struct D2UnitFindsStrc {
    struct D2UnitStrc * aFoundUnitsList[15];
};

#endif // D2_DEFINED_D2UnitFindsStrc
#ifndef D2_DEFINED_D2UnitStatDiminishedEntryStrc
#define D2_DEFINED_D2UnitStatDiminishedEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitStatDiminishedEntryStrc {
    int nDiminishedFlag; // 1 = apply diminished formula, 0 = pass through
    int nBaseOffset; // Base value for diminishing returns formula
    eD2UnitStat eStat; // Stat enum queried via ITEM_GetMinimalStatValueShifted
}; D2_PACKED_END

#endif // D2_DEFINED_D2UnitStatDiminishedEntryStrc
namespace D2Common::Unit {

void __stdcall RoomLinkUnitToUpdateList(struct D2UnitStrc * pUnit);
void __stdcall RoomClearUnitUpdateList(struct D2RoomStrc * pRoom);
// DrlgRoomIsUnitInRoom - Checks whether a unit exists in a given room's unit list by iterating the pRoomFirstUnit chain. Returns 1 if found, 0 otherwise.
BOOL __stdcall DrlgRoomIsUnitInRoom(struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
BOOL __stdcall DrlgRoomAddUnitToRoomList(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, eD2UnitType nUnitType);
void __stdcall DrlgRoomAddUnitToRoom(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom);
void __stdcall RemoveUnitFromRoom(struct D2UnitStrc * pUnit);
void __stdcall DrlgRoomClearUnitRoomLink(struct D2UnitStrc * pUnit);
// Sorts the room's unit linked list (pRoom->pUnitList via
// pRoomNext) in ascending order of target Y coordinate using an in-place bubble sort. Used to establish
// rendering/update draw order for units in a room tile.
void __stdcall SortUnitListByTargetY(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomRemoveUnitFromUpdateList(struct D2UnitStrc * pUnit);
// 1 internal function (defined in .cpp)

} // namespace D2Common::Unit