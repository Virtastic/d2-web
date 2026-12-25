#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct CMDPARAMS;
struct D2EscMenuItemStrc;
struct D2SCmdQuestDataStrc;
struct D2StatListExStrc;
struct D2UIMouseMsgStrc;
struct D2UnitFindArgStrc;
struct D2UnitStrc;
struct EHExceptionRecord;
struct EHRegistrationNode;
struct SGAMEDATA;
typedef int _EXCEPTION_DISPOSITION;
typedef uint32_t eD2ArenaFlags;
typedef uint32_t eD2PlayerClassIDDWORD;
typedef uint32_t eD2States;
struct _CONTEXT;

namespace D2Client {

BOOL __stdcall WinMainTestMemoryAccess(struct CMDPARAMS * pParams, char * szCmdLine);
// SelectProc=1 handler: target must be a selectable corpse (type 2).
int __fastcall SkillSelectProcIsSelectableCorpse2(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
// SelectProc=2 handler: target must be a consumable corpse (basic check).
int __fastcall SkillSelectProcIsCorpseConsumableBasic(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
int __fastcall SkillSelectProcIsConvertibleCorpse(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
// SelectProc=4 handler: target must be a corpse valid for revive (Necromancer Revive).
int __fastcall SkillSelectProcIsCorpseValidForRevive(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
// SelectProc=6 handler: target must be a living monster that can be revived.
int __fastcall SkillSelectProcCanReviveMonster(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
// SelectProc=5 handler: target must be a selectable corpse (primary type).
int __fastcall SkillSelectProcIsSelectableCorpse(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
BOOL __fastcall ItemIsQuestItem(struct D2UnitStrc * pItem, struct D2UnitFindArgStrc * pUnitFindArg);
// Key-command handler: toggles the character screen.
void __stdcall CmdToggleCharScreen();
void __stdcall CmdToggleInventory();
void __stdcall CmdTogglePartyScreen();
void __stdcall CmdToggleMsgLog();
void __stdcall CmdToggleQuestLog();
void __stdcall CmdToggleChatBox();
void __stdcall CmdToggleAutomap();
void __stdcall CmdAutomapCenterOnPlayer2();
void __stdcall CmdAutomapCycleFade();
void __stdcall CmdAutomapToggleParty();
void __stdcall CmdAutomapTogglePartyNames();
void __stdcall CmdAutomapToggleLeft();
void __stdcall CmdToggleSkillTree();
void __stdcall CmdToggleSkillSelect();
void __stdcall CmdActivateSkillSlotF1();
void __stdcall CmdActivateSkillSlotF2();
void __stdcall CmdActivateSkillSlotF3();
void __stdcall CmdActivateSkillSlotF4();
void __stdcall CmdActivateSkillSlotF5();
void __stdcall CmdActivateSkillSlotF6();
void __stdcall CmdActivateSkillSlotF7();
void __stdcall CmdActivateSkillSlotF8();
void __stdcall CmdActivateSkillSlotF9();
void __stdcall CmdActivateSkillSlotF10();
void __stdcall CmdActivateSkillSlotF11();
void __stdcall CmdActivateSkillSlotF12();
void __stdcall CmdActivateSkillSlotF13();
void __stdcall CmdActivateSkillSlotF14();
void __stdcall CmdActivateSkillSlotF15();
void __stdcall CmdActivateSkillSlotF16();
void __stdcall D2GSSendShortWalkThunk();
void __stdcall D2GSSendShortWalkToEntityThunk();
void __stdcall D2GSSendShortRunThunk();
void __stdcall D2GSSendShortRunToEntityThunk();
void __stdcall D2GSSendShortLeftSkillOnLocThunk();
void __stdcall D2GSSendShortLeftSkillOnEntityThunk();
void __stdcall D2GSSendShortLeftSkillOnLocExThunk();
void __stdcall CmdSetHoldAlt();
void __stdcall CmdStopRun();
void __stdcall CmdClearClickModifier();
void __stdcall CmdReleaseHoldAltAndClearSelection();
// Update room light pulse using light map + sin table; reset when level changes or timer ends.
void __stdcall UpdateRoomLightPulse();
// Returns 1 if the current arena level flag (bit 1 of CLIENT_ArenaFlags) is set, indicating the active level is designated as an arena level.
int32_t __stdcall IsArenaLevel();
// Returns the global CLIENT_ArenaFlags bitmask controlling arena mode, arena level, and default-active state for the current game client context.
eD2ArenaFlags __stdcall GetArenaFlags();
// Overwrites the global CLIENT_ArenaFlags with the provided eArenaFlags value, setting the full arena mode/level bitmask for the client.
void __fastcall SetArenaFlags(eD2ArenaFlags eArenaFlags);
// Sets or clears the ARENAFLAG_DefaultActive bit in CLIENT_ArenaFlags. bSet!=0 clears the bit (marks client as not default-active); bSet==0 sets the bit.
void __fastcall ToggleDefaultActiveFlag(int32_t bSet);
int GetArenaFlag0x40();
int GetArenaFlag0x80();
int GetArenaFlag0x200();
// Stores the default player class id (global) that GetDefaultCharClass returns.
void __fastcall SetDefaultCharClass(eD2PlayerClassIDDWORD dwValue);
eD2PlayerClassIDDWORD __stdcall GetDefaultCharClass();
// Returns 1 if arena mode is active (bit 8 of CLIENT_ArenaFlags is set), indicating the game session is running in arena/PvP mode.
uint32_t __stdcall IsArenaMode();
void __stdcall InputHandleIMEComposition(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleIMEStartComposition(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleIMEEndComposition(struct D2UIMouseMsgStrc * pMsg);
void __fastcall AutomapUpdatePartyNamesCallback(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall ExitGamePlayCutScene(int32_t nCutsceneId);
void __stdcall InvSetItemDescFlag();
void __stdcall InvResetItemDescFlags();
void __stdcall InvSetItemDescHighlight();
uint8_t __stdcall InvGetItemDescDirtyFlag();
void __fastcall MonUniqueCltClearMonsterOverride(struct D2UnitStrc * pUnit, int32_t eModifier, int32_t bApply);
void __fastcall MonUniqueDispatchDeathEffect(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bIsChampion);
void __fastcall MonUniqueCltSpawnPainWormDeathExplosion(struct D2UnitStrc * pUnit, int32_t nUMod, int32_t bIsChampion);
int __stdcall NpcmenuGetCurrentMenuId();
void __fastcall TradeHandleTradeComplete(int32_t nValue, char bIsGoldAmount);
int __stdcall GetTradeAcceptedFlags();
int __stdcall GetTradePlayerGoldAmount();
void __fastcall TradeSendGoldToPartner(uint32_t nGoldAmount);
int __stdcall TradeIsTradeThrottled();
void __stdcall ShopFreeAssets();
void __fastcall SCmdQuestSpecial(struct D2SCmdQuestDataStrc * pPacket);
void __fastcall SCmdQuestPickS(char * pBytes);
uint32_t __stdcall GetQuestAvailabilityByIndex(int32_t nUnused, int32_t nQuestIndex);
void __fastcall ExitGamePlayCutSceneThunk(uint8_t * pPacket);
// Handles GS→client packet 0x89: forwards byte pBytes[1] (subcommand/type) to Storm::Source::ClientEngine::HandleIncoming0x89 for game-state update processing.
void __fastcall SCmdQuestEventTrigger(char * pBytes);
int __stdcall TextEmptyCallback();
void __stdcall TextInitTextSystem();
void __stdcall InputBeltAndInventoryMouseMove(struct D2UIMouseMsgStrc * pMsg);
void __stdcall SoundClearGlobalState();
void __fastcall MissilesStatExpireCallbackClearState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
void __stdcall DrawWorldSetWarpFadeTimer();
void __stdcall DSceneTransitionDraw();
void __stdcall DrawWorldClearWarpFadeTimer();
int __fastcall CUnitEventDispatchCallbacks(int nClientEvent, struct D2UnitStrc * pOwnerUnit, struct D2UnitStrc * pMissile, uint32_t dwEventArg);
int32_t __fastcall UIGetDialogLineCount(int16_t nDialogId);
void __fastcall SkillsSorStatExpireCallbackClearState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatListEx);
int __fastcall SkillsCltCheckSkillIsValid(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
void __fastcall SkillsAssStatExpireCallbackClearState(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
// 3 internal functions (defined in .cpp)

} // namespace D2Client