#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2OverlayTxt;
struct D2RoomStrc;
struct D2SeedStrc;
struct D2UnitStrc;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_fnRoomUnitScanCallback
#define D2_DEFINED_FN_fnRoomUnitScanCallback
typedef int32_t (__fastcall *fnRoomUnitScanCallback)(struct D2UnitStrc * pSourceUnit, struct D2UnitStrc * pCandidate, struct D2UnitStrc * * ppBestUnit, int32_t * pnBestValue);
#endif

namespace D2Client::Source::ClientEngine {

void __fastcall DenOfEvilLight(struct D2RoomStrc * pRoom);
void __stdcall QuestEventCairnStonesPortal();
void __stdcall DenOfEvilSpecific(struct D2RoomStrc * pRoom);
void __stdcall QuestEventDenOfEvilLightReset();
// Iterate act rooms and apply DenOfEvil-specific lighting to matching rooms.
void __stdcall ApplyDenOfEvilLighting();
void __stdcall QuestEventPlaceHoradricStaff();
void __stdcall QuestEventRestoreTaintedSun();
void __stdcall QuestEventDiabloSpawnInChaosSanctuary();
void __stdcall QuestEventHoradricForge();
void __stdcall QuestEventStartGameEndCountdown();
void __fastcall SpawnOverseerControlMissile(struct D2UnitStrc * pUnit);
void __stdcall QuestEventFreeAnyaFromIce();
void __stdcall QuestEventNihlathakTransformation();
void __stdcall QuestEventWorldstoneShake();
void __fastcall SpawnAncientDeathMissile(struct D2UnitStrc * pUnit);
void __fastcall DispatchQuestEvent(int32_t nEventId);
void __fastcall BossDeathBloodRaven(struct D2UnitStrc * pUnit);
void __fastcall SpawnTowerMistEffect(struct D2UnitStrc * pUnit);
void __fastcall SpawnOrbMistEffect(struct D2UnitStrc * pUnit);
void __fastcall BossDeathMephisto(struct D2UnitStrc * pUnit);
void __fastcall BossDeathAndariel(struct D2UnitStrc * pUnit);
void __fastcall BossDeathRadament(struct D2UnitStrc * pBossUnit);
void __fastcall BossDeathSandMaggotQueen(struct D2UnitStrc * pBossUnit);
void __fastcall BossDeathDuriel(struct D2UnitStrc * pBossUnit);
void __fastcall BossDeathIzual(struct D2UnitStrc * pUnit);
void __fastcall StoreUnitGuidForQuestTracking(struct D2UnitStrc * pUnit);
void __stdcall BossDeathBaal();
int __stdcall GetDenOfEvilLightIntensity(uint8_t * pRed, uint8_t * pGreen, uint8_t * pBlue);
int __fastcall RoomGetLevelLightColor(struct D2RoomStrc * pRoom, char * pRed, char * pGreen, char * pBlue);
// Ticks special light timers; triggers DenOfEvil lighting and clears related state when timers expire.
void __stdcall UpdateLightTimers();
void __fastcall CheckWorldstoneShake(struct D2RoomStrc * pRoom);
void __stdcall InitQuestStateGlobals();
void __fastcall SetQuestGameEndTimer(int32_t nSeconds);
void __fastcall SpawnWorldstoneShakeParticle(struct D2UnitStrc * pUnit);
void DrawOverlaySecondsLeftToGame();
void DrawOverlaySecondsLeftToGameThunk();
void __fastcall SpawnMonstersAroundUnit(struct D2UnitStrc * pUnit, int32_t nMonsterClassId, int32_t nSpawnCount);
void __fastcall DrlgRoomSpawnRandomMonsters(struct D2RoomStrc * pRoom);
int32_t __fastcall ForEachUnitInAdjacentRooms(struct D2UnitStrc * pUnit, struct D2UnitStrc * * ppBestUnit, int32_t * pnBestValue, fnRoomUnitScanCallback pfnCallback);
int __fastcall FindClosestDeadUnitCallback(struct D2UnitStrc * pSourceUnit, struct D2UnitStrc * pCandidate, struct D2UnitStrc * * ppBestUnit, int * pnBestDistance);
eD2UnitType __fastcall FindNearbyCorpseCallback(struct D2UnitStrc * pSourceUnit, struct D2UnitStrc * pCandidate, struct D2UnitStrc * * ppBestUnit, int * pnBestDistance);
void __fastcall RegisterActiveUnitInSlot(struct D2UnitStrc * nUnitId);
void __fastcall UnregisterActiveUnitFromSlot(struct D2UnitStrc * nUnitId);
void __stdcall ClearActiveUnitSlotArray();
void __fastcall DispatchMonsterAiBehavior(struct D2UnitStrc * pUnit);
eD2UnitType __fastcall GetEffectiveUnitType(struct D2UnitStrc * pUnit);
int __fastcall GetEffectiveAnimMode(struct D2UnitStrc * pUnit);
DWORD __fastcall GetEffectiveClassId(struct D2UnitStrc * pUnit);
// 19 internal functions (defined in .cpp)

} // namespace D2Client::Source::ClientEngine