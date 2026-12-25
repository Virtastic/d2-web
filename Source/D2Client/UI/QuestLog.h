#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SCmdQuestAlertStrc;
struct D2SCmdQuestDataStrc;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct DC6;

#ifndef D2_DEFINED_D2QuestLogEntryStrc
#define D2_DEFINED_D2QuestLogEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestLogEntryStrc {
    uint8_t bVisible;
    int32_t eQuestId;
    uint16_t wTitleStringId;
    uint16_t wszDescription[300];
    uint16_t wDescStringId;
    uint8_t nQuestTableIndex; // row in the 16-byte quest-info table; sShowQuestDescription scans this field
    uint8_t nQuestIconIndex; // 0x262 - from gnCurrentActQuestIconCount column
    uint8_t bStepAdvanced;
    uint8_t bHasDescription;
    uint8_t bQuestActive;
    uint32_t nDisplayState;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestLogEntryStrc
#ifndef D2_DEFINED_D2QuestLogInfoStrc
#define D2_DEFINED_D2QuestLogInfoStrc
struct D2QuestLogInfoStrc {
    uint8_t bValid; // 1 if this quest slot exists
    uint8_t nIconIndex; // index into gpQuestLogActImages, < 0x1b
    uint8_t nQuestIndexInAct;
    uint8_t nAct;
    uint16_t * pQuestDescData;
    uint32_t nStringIndex;
    uint32_t nQuestId;
};

#endif // D2_DEFINED_D2QuestLogInfoStrc
#ifndef D2_DEFINED_D2QuestLogPanelRectStrc
#define D2_DEFINED_D2QuestLogPanelRectStrc
struct D2QuestLogPanelRectStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
    int nTextY;
};

#endif // D2_DEFINED_D2QuestLogPanelRectStrc
#ifndef D2_DEFINED_D2QuestLogStrc
#define D2_DEFINED_D2QuestLogStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestLogStrc {
    uint32_t bQuestLogOpen;
    uint32_t dwUnused04; // no references
    int nQuestLogQuestCount;
    int MonstersleftInDenOfEvil;
    int32_t nQuestLogSpecialState;
    uint32_t pQuestLogData;
    uint8_t bQuestLogWindowOpen;
    uint8_t bQuestLogIconPressed;
    uint8_t bQuestLogOpenBtnPressed;
    uint8_t bQuestLogButtonDown;
    uint8_t bQuestLogCloseBtnPressed;
    uint32_t nQuestLogSelectedIcon;
    uint32_t nQuestLogActiveAct;
    int aQuestLogSelectedQuestByAct[5];
    struct DC6 * questsockets;
    struct DC6 * questbackground;
    struct DC6 * questtabs;
    struct DC6 * questdone;
    struct DC6 * pQuestLogActImages[27];
    struct DC6 * questlast;
    struct DC6 * invps;
    uint8_t aQuestLogStateBuffer; // 0x52 QUESTSTATUS copies the whole 42-byte packet here: this opcode byte plus anQuestStepArray1
    uint8_t anQuestStepArray1[41]; // per-quest step index (0..13) from packet 0x52, not a flag; sPopulateQuestEntry compares it against 0xd
    uint8_t byUnused0E7; // no references
    uint8_t anQuestStepArray2[41]; // per-quest last-shown step index; sPopulateQuestEntry stores 5/6/10/13 here and compares to detect a step change
    D2QuestLogEntryStrc aQuestLogEntries[6];
    int aQuestLogIconFrame[6];
    int aQuestLogIconLastTick[6];
    int32_t nQuestLogActiveAct_b;
    uint32_t bQuestLogScreenOpen; // read and written as a dword tick count (ToggleQuestScreen compares it against 250 ms)
    uint8_t bQuestLogLevelUpCinematicPlayed;
    uint8_t bQuestLogBossCinematicPlayed;
    uint8_t bZooSpawnArmed;
    uint8_t bZooMonsterSpawned;
    uint32_t nZooMonsterGUID;
    uint32_t nZooSpawnCounter;
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestLogStrc
namespace D2Client::UI::QuestLog {

void __stdcall SetActiveActFromPlayerRoom();
void __stdcall ResetState();
void __stdcall LoadQuestimages();
void __stdcall FreeQuestImages();
void __stdcall FreeQuestImagesThunk();
int __stdcall CloseQuestLogWeird(DWORD bAdjustMouse);
void __fastcall AcknowledgeNewQuests(int32_t nAct);
int __fastcall ScrollCompleteCallbackClearButton(void * pUserParam, uint32_t nReason, int bDismissed);
void __stdcall OnCloseClick(struct D2UIMouseMsgStrc * pMsg);
void __fastcall HandleSpecialPacket(struct D2SCmdQuestDataStrc * pPacket);
void __stdcall CloseAndFreeImages();
bool __stdcall IsPointInQuestLog(int32_t nX, int32_t nY);
void __stdcall OnQuestLogMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall DrawQuestLogButton();
void __fastcall SelectQuestByIndex(int32_t nQuestId);
void __fastcall ClearMissileFlagCallbackMissile146(struct D2UnitStrc * pUnit);
void __fastcall ClearMissileFlagCallbackMissile527(struct D2UnitStrc * pUnit);
// QuestLog.cpp - Client handler for 0x5D quest state packets, plays sounds and updates UI
void __fastcall HandleQuestStatePacket(uint32_t dwUnused, struct D2SCmdQuestAlertStrc * pPacket);
void __stdcall ResetNpcDialogState();
void __stdcall ResetQuestFilterArrays();
void __stdcall ResetQuestSelections2();
void __stdcall PlayLevelUpCinematic();
void __stdcall PlayActBossCinematic();
void __fastcall SetZooSpawnFlag(uint32_t nZooSpawnCounter);
uint8_t __stdcall GetZooSpawnFlag();
bool FindZooDummyMonster();
void __fastcall SpawnZooDummyMonsters(int32_t nSpawnX, int32_t nSpawnY);
uint8_t * __fastcall Clear0x96DwordsAt0x07(uint8_t * pData);
void __stdcall LoadQuestIconsForAct(int nActIndex, int32_t bResetSelection);
void __stdcall GameOverWtf();
void __stdcall DrawQuest();
void __stdcall OnMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __fastcall ToggleQuestScreen(DWORD bAdjustMouse);
void __fastcall SCmdQuestStatus(char * pBytes);
void __stdcall OnButtonMouseUp(struct D2UIMouseMsgStrc * pMsg);
BOOL __fastcall IsQuestAvailableForInteraction(int32_t nQuestIconIndex);
void __stdcall OnMouseUp(struct D2UIMouseMsgStrc * pMsg);
void StaticInitGaQuestLogPanelRects();
void StaticInitGQuestLog();
// 9 internal functions (defined in .cpp)

} // namespace D2Client::UI::QuestLog