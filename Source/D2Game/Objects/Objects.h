#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgRoomCoordsStrc;
struct D2LevelsTxt;
struct D2ObjectInitFnArg;
struct D2ObjectRngStrc;
struct D2RoomCoordListStrc;
struct D2RoomStrc;
struct D2TimerArgStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;
#ifndef D2_DEFINED_FN_pfnObjectPlaceTestCallback
#define D2_DEFINED_FN_pfnObjectPlaceTestCallback
typedef bool (__fastcall *pfnObjectPlaceTestCallback)(::SGAMEDATA * pGame, eD2LevelId eLevel, int32_t nX, int32_t nY);
#endif

#ifndef D2_DEFINED_D2CoordStrc
#define D2_DEFINED_D2CoordStrc
struct D2CoordStrc {
    D2CoordStrc() = default;
    D2CoordStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2CoordStrc(int nInitX, int nInitY) : nX(nInitX), nY(nInitY) {}

    int nX;
    int nY;
};

#endif // D2_DEFINED_D2CoordStrc
#ifndef D2_DEFINED_D2ObjectSpawnOffsetGroupStrc
#define D2_DEFINED_D2ObjectSpawnOffsetGroupStrc
struct D2ObjectSpawnOffsetGroupStrc {
    int * pOffsets; // -> a run of (dx,dy) int pairs
    int nCount; // pair count
};

#endif // D2_DEFINED_D2ObjectSpawnOffsetGroupStrc
#ifndef D2_DEFINED_D2ObjectsTxt
#define D2_DEFINED_D2ObjectsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectsTxt {
    char Name[64];
    uint16_t NameWideString[64];
    char Token[2];
    char TokenNul; // the NUL CompileTxt writes after column Token
    char SpawnMax;
    bool Selectable[8];
    char TrapProb;
    uint8_t field_0xcd;
    uint8_t field_0xce;
    uint8_t field_0xcf;
    int SizeX;
    int SizeY;
    uint32_t FrameCnt[8]; // per-mode frame count, 24.8 fixed point; read with an unsigned >> 8
    short FrameDelta[8];
    bool CycleAnim[8];
    uint8_t Lit[8];
    bool BlocksLight[8];
    bool HasCollision[8];
    bool IsAttackable;
    uint8_t Start[8];
    char OrderFlag[8];
    bool EnvEffect;
    bool IsDoor;
    bool BlocksVis;
    char Orientation;
    bool PreOperate;
    char Trans;
    bool Mode[8];
    uint8_t field_0x147;
    int Xoffset;
    int Yoffset;
    bool Draw;
    bool HD;
    bool TR;
    bool LG;
    bool RA;
    bool LA;
    bool RH;
    bool LH;
    bool SH;
    bool S1;
    bool S2;
    bool S3;
    bool S4;
    bool S5;
    bool S6;
    bool S7;
    bool S8;
    uint8_t TotalPieces;
    uint8_t XSpace;
    uint8_t YSpace;
    char Red;
    char Green;
    char Blue;
    char SubClass;
    int NameOffset;
    uint8_t field_0x16c;
    bool MonsterOK;
    char OperateRange;
    uint8_t ShrineFunction; // read zero-extended (movzx) by sDispatchShrineServerActivate
    char Act;
    bool Lockable;
    bool Gore;
    bool Restore;
    bool RestoreVirgins;
    bool Sync;
    uint8_t field_0x176;
    uint8_t field_0x177;
    int Parm[8]; // Objects.txt Parm0..Parm7; the bin field table (TXT loader) fills them
    char nTgtFX;
    char nTgtFY;
    char nTgtBX;
    char nTgtBY;
    char Damage;
    bool CollisionSubst;
    uint8_t field_0x19e;
    uint8_t field_0x19f;
    int Left;
    int Top;
    int Width;
    int Height;
    char Beta;
    uint8_t InitFn;
    uint8_t PopulateFn;
    char OperateFn;
    eD2ObjectClientFn ClientFn;
    bool Overlay;
    char BlockMissile;
    uint8_t DrawUnder;
    bool OpenWarp;
    uint8_t field_0x1b9;
    uint8_t field_0x1ba;
    uint8_t field_0x1bb;
    int AutoMap;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ObjectsTxt
#ifndef D2_DEFINED_D2ObjGroupTxt
#define D2_DEFINED_D2ObjGroupTxt
struct D2ObjGroupTxt {
    uint32_t dwId[8];
    uint8_t nDensity[8];
    uint8_t nProbability[8];
    uint8_t nShrines;
    uint8_t nWells;
    uint16_t pad0x32;
};

#endif // D2_DEFINED_D2ObjGroupTxt
union Objects_PopulateFn7_CorpseOnStick_Slotm14 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int32_t nSpawnGroupIdx;
    struct D2ObjectSpawnOffsetGroupStrc * pSpawnGroup;
};

namespace D2Game::Objects {

// Creates a shrine object of a
// randomly selected sub-type within a shrine-class band. nMonStatsId encodes which shrine band
// (0x23e–0x243); the band selects an object class ID range from aOBJECTCLASSID. A random type is rolled
// from the unit's seed, fire/poison shrine IDs 4–5 are clamped to 2, the shrine type is stored in the
// object's data, and the matching TXT_Shrines record is bound via SetShrineTxtRecordInObjectData. Returns the
// created D2UnitStrc, or NULL if nMonStatsId is out of range.
struct D2UnitStrc * __fastcall CreateRandomShrine(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nMonStatsId, int32_t nPosX, int32_t nPosY, BOOL bUseMonStats);
struct D2UnitStrc * __fastcall CreateRandomChest(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nMonStatsId, int32_t nPosX, int32_t nPosY, BOOL bUseMonStats);
struct D2UnitStrc * __fastcall CreateRandomSparklyChest(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nMonStatsId, int32_t nPosX, int32_t nPosY, BOOL bUseMonStats);
struct D2UnitStrc * __fastcall CreateTombPortal(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nMonStatsId, int32_t nPosX, int32_t nPosY, BOOL bUseMonStats);
struct D2UnitStrc * __fastcall InitUnitObject(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nMonStatsId, int32_t nPosX, int32_t nPosY, BOOL bUseMonStats);
struct D2TimerArgStrc * __fastcall AllocTimer(::SGAMEDATA * pGame);
void __fastcall FrreeTimer(::SGAMEDATA * pGame, void * * ppTimerList);
// Server-side initializer for a freshly created object unit. Looks up the unit's ObjectsTxt record, assigns
// its GUID, clears the sparkly-chest flag, and sets/clears CANBEATTACKED and TARGETABLE unit flags from the
// txt (IsAttackable / Selectable[animMode]). Validates class id < 0x23d and anim mode < 8 (halts via
// ErrorManager otherwise). Clears the unit's timer list, then dispatches to the per-object init function in
// the OBJECTSINITFN table (index = ObjectsTxt.InitFn, bounds-checked < 0x50, IsBadCodePtr-guarded) passing a
// D2ObjectInitFnArg with game/room/x/y/seed/txt. Rolls a 1-in-0xe seed chance to flag a PreOperate object for
// update, and allocates+attaches a timer arg. Inputs: pGame, pUnit, nAnimModeOrGUID (used as GUID), pRoom,
// nX, nY.
void __fastcall InitObject(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nAnimModeOrGUID, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
void __fastcall InitFuncScheduleEventByLevel(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncGoldPlaceholder(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncShrine(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncFire(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncFloorTrap(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncUrn(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncGooPile(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncChest(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncSparklyChest(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncFissure(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncVileDogAfterglow(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncPermanentPortal(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncTorch(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncBrazier(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncHellSkeletonSpawn(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncHellBrazier(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncDoor2(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncTownPortal(struct D2ObjectInitFnArg * pInitArg);
void __fastcall InitFuncTrappedSoul(struct D2ObjectInitFnArg * pInitArg);
struct D2UnitStrc * __stdcall PlaceAtRandomPosition(::SGAMEDATA * pGame, int32_t nObjClassId, int32_t nXMargin, int32_t nYMargin, struct D2RoomStrc * pRoom);
struct D2UnitStrc * __stdcall PlaceWithCallback(::SGAMEDATA * pGame, int32_t nObjClassId, int32_t nSizeX, int32_t nSizeY, struct D2RoomStrc * pRoom, uint32_t nUnused, pfnObjectPlaceTestCallback pfnProc);
void __fastcall InitFuncTrappedSoulPlaceholder(struct D2ObjectInitFnArg * pInitArg);
struct D2UnitStrc * __stdcall PlaceAtBiasedPosition(::SGAMEDATA * pGame, int32_t nClassId, int32_t nSizeX, int32_t nSizeY, struct D2RoomStrc * pRoom, int32_t nBiasMode, uint32_t dwCallbackArg, pfnObjectPlaceTestCallback pfnProc);
struct D2UnitStrc * __fastcall PopulateFuncUrnsAndCaskets(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
void __stdcall SpawnFliesOnCorpse(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __fastcall PopulateFuncCorpseOnStick(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
struct D2UnitStrc * __fastcall PopulateFuncCommonObjects(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
struct D2UnitStrc * __fastcall PopulateFuncTrappedSoul(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
struct D2UnitStrc * __fastcall PopulateFuncCorpse(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
struct D2UnitStrc * __fastcall PopulateFuncWell(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
struct D2UnitStrc * __fastcall PopulateFuncBarrel(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
struct D2UnitStrc * __fastcall PopulateFuncCrate(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
int32_t __fastcall PopulateFuncNone(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pRoomCoords);
int32_t __fastcall PopulateGridObjects(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pGridBounds);
int32_t __fastcall PopulateGridItems(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pGridBounds);
int32_t __fastcall RollArmorStand(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pDrlgCoords);
int32_t __fastcall RollWeaponRack(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pDrlgCoords);
void __fastcall PopulateRoomObjects(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
void __fastcall CallPopulateFunc(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nObjectClassId);
void __fastcall PopulateFromObjGroup(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nObjGroupId);
void __fastcall FreeObjectData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreeObjects(::SGAMEDATA * pGame);
int32_t __fastcall GetDoubledTxtSize(struct D2ObjectsTxt * pObjectsTxt);
uint8_t __stdcall GetDefaultSize();
void __fastcall SetUnitIdInTimerArg(struct D2UnitStrc * pUnit, int32_t nUnitGUID);
int32_t __fastcall GetUnitGUIDFromUnitTimerArg(struct D2UnitStrc * pUnit);
void __fastcall InitFuncWell(struct D2ObjectInitFnArg * pInitArg);
struct D2UnitStrc * __fastcall PopulateFuncWaypointShrine(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, uint8_t nDensity, int32_t nObjectClassId, uint16_t nChancePercent);
void __fastcall MonsterSetSpawnCoordList(struct D2UnitStrc * pUnit, struct D2RoomCoordListStrc * pCoordList);
void StaticInitGaObjectSpawnOffsetTables();
// 7 internal functions (defined in .cpp)

} // namespace D2Game::Objects