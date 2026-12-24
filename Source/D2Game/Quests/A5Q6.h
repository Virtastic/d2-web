#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2ObjectInitFnArg;
struct D2ObjectOperateFnArg;
struct D2QuestArgStrc;
struct D2QuestDataStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef int32_t eD2MonsterClassId;

namespace D2Game::Quests::QUESTS::A5Q6 {

// A5Q6 Eve of Destruction (final
// quest: kill Baal in the Worldstone Chamber). [orig: BaalsDeathNotificator] Per-player iterate callback:
// pushes the quest UI/journal update (quest id 0x24) to a player IF their record is in a "Baal dealt with"
// state. Sends update only when quest is Completed OR FinishedInPreviousGame, but NOT yet flagged
// JustCompleted and NOT CannotCompleteQuestInGame; otherwise returns without sending. Used to sync Baal-death
// quest bits to clients.
BOOL __fastcall SendQuestBitsIfNeeded(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CreateObject0x235Tentacle4(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall NpcDeactivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall SetStep0x2And0x3(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ScrollMessageCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall NpcActivateCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall SetCompleteForPartyMember(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall PlayerLeavesGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
BOOL __fastcall PropagateCompleteToParty(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SetCannotComplete(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall SendCompletionNotification(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
BOOL __fastcall CheckWorldstoneChamber(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall CompleteQuestCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
// A5Q6 Eve of Destruction. Thin per-player iterate wrapper around sSendQuestSpecialPacket (sends the 0x50 quest-special packet to each player).
BOOL __fastcall SendQuestSpecialPacketCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pArg);
void __fastcall ChangedLevelCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
bool __fastcall ActiveFilter(struct D2QuestDataStrc * pQuestData, eD2MonsterClassId nTargetClassId, struct D2UnitStrc * pUnit, struct D2BitBufferStrc * pBitBuffer, struct D2UnitStrc * pUnitEx);
bool __fastcall SequenceFilter(struct D2QuestDataStrc * pQuestData);
void __fastcall PlayerJoinedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall PlayerStartedGameCallback(struct D2QuestDataStrc * pQuestData, struct D2QuestArgStrc * pQuestArgs);
void __fastcall InitData(struct D2QuestDataStrc * pQuestData);
void __fastcall SetFlagToOpenedStairs(::SGAMEDATA * pGame);
BOOL __fastcall IsBaalAlive(::SGAMEDATA * pGame);
void __fastcall InitFuncBaalsPortal(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall OperateFuncWorldstoneLevelTransition(struct D2ObjectOperateFnArg * pOperation);
void __fastcall InitFuncLastPortal(struct D2ObjectInitFnArg * pInitArg);
BOOL __fastcall OperateFuncTyraelPortalToEnd(struct D2ObjectOperateFnArg * pOperation);
void __fastcall InitFuncZoo(struct D2ObjectInitFnArg * pInitArg);
void __fastcall SpawnTyrael(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
// 2 internal functions (defined in .cpp)

} // namespace D2Game::Quests::QUESTS::A5Q6