#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2SCmdTransactionResultsStrc;
struct D2SCmdQuestDataStrc;
struct D2SCmdWelcomeBackStrc;
struct D2UnitStrc;
struct EHExceptionRecord;
struct EHRegistrationNode;
typedef int _EXCEPTION_DISPOSITION;
typedef uint32_t eD2Quests;
struct _CONTEXT;
#ifndef D2_DEFINED_FN_D2NpcMenuOptionFunc
#define D2_DEFINED_FN_D2NpcMenuOptionFunc
typedef int (__stdcall *D2NpcMenuOptionFunc)();
#endif

struct D2SpeechBankStrc;

#ifndef D2_DEFINED_D2HirelingHireData
#define D2_DEFINED_D2HirelingHireData
D2_PACKED_BEGIN struct __attribute__((packed)) D2HirelingHireData {
    int32_t nId;
    int32_t nLevel;
    int32_t nHp;
    int32_t nStrength;
    int32_t nDexterity;
    int32_t nCost;
    int32_t nExperience;
    int32_t nDefense;
    int32_t nMinDamage;
    int32_t nMaxDamage;
    int32_t nShare;
    int32_t nResists;
    int32_t nHireDescription;
    int32_t field13_0x34;
    int16_t field14_0x38;
}; D2_PACKED_END

#endif // D2_DEFINED_D2HirelingHireData
#ifndef D2_DEFINED_D2NpcMenuOptions
#define D2_DEFINED_D2NpcMenuOptions
D2_PACKED_BEGIN struct __attribute__((packed)) D2NpcMenuOptions {
    int nNpcId;
    int nOptionsCount;
    short nOptionStringId[5];
    D2NpcMenuOptionFunc nOptionCallback[5];
    uint8_t bEnabled;
}; D2_PACKED_END

#endif // D2_DEFINED_D2NpcMenuOptions
#ifndef D2_DEFINED_D2NpcQuestCallbackEntry
#define D2_DEFINED_D2NpcQuestCallbackEntry
struct D2NpcQuestCallbackEntry {
    int32_t nNpcClassId; // compared with the selected NPC's class id
    int32_t nQuestId;
    int32_t nQuestFlag;
    int32_t bCheckState; // non-zero: test the quest state, else the flag path
    int (__stdcall *pfnCallback)();
};

#endif // D2_DEFINED_D2NpcQuestCallbackEntry
#ifndef D2_DEFINED_D2NPCSpeechStrc
#define D2_DEFINED_D2NPCSpeechStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NPCSpeechStrc {
    int nNpcID;
    uint8_t nAct;
    struct D2SpeechBankStrc * pBank;
    int nCount;
    int nGossip;
    bool bSpoken;
    uint8_t bUpdated;
    bool bActPortal; // npc is a 'act portal'
    bool bNoIntro; // npc doesnt have an introduction
    uint8_t bGreeting;
}; D2_PACKED_END

#endif // D2_DEFINED_D2NPCSpeechStrc
#ifndef D2_DEFINED_D2SpeechBankStrc
#define D2_DEFINED_D2SpeechBankStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SpeechBankStrc {
    uint16_t wStringId; // string id shown by ShowNpcDialog (sSendCainIdentifyItems)
    uint8_t bQuestCondition; // 0: always eligible; else eligible when GetQuestState(eQuest, Completed) == nQuestCompleted
    int32_t nQuestCompleted; // required QUESTSTATE_Completed result (0/1), unaligned
    eD2Quests eQuest; // quest passed to GetQuestState by SelectRandomDialogOption
    int32_t nPlayerClass; // player class this line is for, 7 = any class
}; D2_PACKED_END

#endif // D2_DEFINED_D2SpeechBankStrc
namespace D2Client::UI::npcmenu {

struct D2UnitStrc * __stdcall GetInteractedUnit();
int32_t __stdcall GetInteractedUnitClassId();
void __stdcall SelectRandomDialogOption(struct D2NPCSpeechStrc * pSpeech);
void __stdcall RandomizeAllNpcDialogs();
uint16_t __fastcall FindNextUnhandledMessage(int16_t nMsgTypeToFind);
int __fastcall ScrollCompleteShowNextMessage(void * pUserParam, uint32_t nReason, int bDismissed);
void __fastcall AddHandledMessageId(short wMsgId);
int __stdcall ShowSelectedDialogOption();
int __stdcall ShowGossipDialog();
int __stdcall ShowIntroduceDialog();
BOOL __stdcall CheckSpeachVersusInteractedUnit();
int __stdcall EmptyDialogDrawHandler2();
int __stdcall RequestMercResurrect();
void __stdcall HireMerc();
int __stdcall CainIdentifyOptionCallback();
void __stdcall CloseAllDialogs();
void __stdcall InitMenuOptions();
void __fastcall SubmitItem(DWORD dwItemId);
void __fastcall CheckNpcForShop(struct D2UnitStrc * pUnit);
void __stdcall Init();
void __stdcall Shutdown();
void __fastcall SetTransactionMode(struct D2SCmdQuestDataStrc * pMsg);
void __fastcall ReadGameQuestRecord(uint8_t * pQuestBits);
void __fastcall SetInventoryNeedsRefreshThunk(struct D2UnitStrc * pNpcUnit);
void __stdcall ExecuteShopTransaction(int32_t bSkipConfirm, uint8_t byMode);
void __stdcall CancelShopTransaction();
void __stdcall HandleTransactionComplete();
void __fastcall OnCursorItemRemoved(int32_t nUnitGUID);
void __fastcall OnItemRemovedFromContainer(int32_t nUnitGUID);
void __fastcall OnItemUnequip(int32_t nUnitGUID);
void __fastcall OnItemPutInContainer(int32_t nUnitGUID);
void __fastcall OnItemPutInBelt(int32_t nUnitGUID);
void __fastcall OnItemInShop(int32_t nUnitGUID);
BOOL __fastcall CalcItemTransactionCost(struct D2UnitStrc * pUnit, int32_t nTransactionMode, int * pTransactionCost, uint16_t * pszBuffer, int32_t nBufferMaxLen);
uint32_t __stdcall IsShopActive();
BOOL __stdcall ConfirmTransactionCallback();
int __stdcall ConfirmTransactionReturn();
void __stdcall ShowTransactionConfirmDialog();
BOOL __fastcall GetInteractedUnitGuid(int * pNpcGUID);
// Returns gpNpcMenuBitBuffer, the NPC menu's quest record.
struct D2BitBufferStrc * __stdcall GetQuestInfo();
void __stdcall ResetNPCSpeeches();
int __stdcall IsNpcMenuStateActive();
int __stdcall IsAnyNpcDialogOpen();
// Returns gnNpcMenuShopMode.
int __stdcall GetCurrentShopMode();
void __fastcall MarkNpcSpeechesUpdated(struct D2SCmdWelcomeBackStrc * pBytes);
uint8_t * __fastcall Clear20DwordsAt0x15(uint8_t * pData);
int __stdcall ItemServiceOptionCallback();
int __stdcall EnableCharsiImbueOption();
int __stdcall EnableLarzukSocketOption();
int __stdcall EnableAnyaPersonalizeOption();
void __fastcall ClearHireListAndStopNpcSound(int32_t nNpcGuid);
int __fastcall ShopAction(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, DWORD dwSell, DWORD unk, DWORD dwItemCost, DWORD dwMode, DWORD _2, DWORD _3);
void __fastcall OnItemEquip(int32_t nItemGUID);
void __fastcall CloseNpcInteraction(int32_t nNpcGUID);
void __fastcall CloseScrollAndInteraction(int32_t nNpcGUID);
int __stdcall OpenNpcShop();
void __stdcall CloseAndResetAll();
void __fastcall HandlePlayerInteractionEnd(struct D2UnitStrc * pUnit);
void __stdcall CloseShopUI();
void __fastcall CloseNPCInteract();
void __stdcall CloseCubeUI();
void __stdcall CloseStashUI();
int __stdcall CloseGossipDialog();
int __stdcall CloseConfirmDialogAndInteraction();
BOOL __stdcall ShowCurrentGossipCallback();
int __stdcall CainIdentifyCallback();
BOOL __stdcall ConfirmDialogOkCallback();
int __stdcall TradeOptionCallback();
void DrawInteraction();
int __stdcall GambleDrawCallback();
int __stdcall GambleMouseCallback();
int __stdcall RepairDrawCallback();
int __stdcall RepairMouseCallback();
int __stdcall TradeDrawCallback();
void __stdcall OpenInteractionDialog();
void __stdcall ShowMainMenuDialog();
void __stdcall OpenInteraction(struct D2UnitStrc * pUnit);
int __stdcall WarrivGoEastOptionCallback();
int __stdcall MeshifSailEastOptionCallback();
int __stdcall TyraelTravelToHarrogathOptionCallback();
int __stdcall MeshifSailWestOptionCallback();
int __stdcall WarrivGoWestOptionCallback();
void __fastcall HandleQuestItemPacket(uint8_t byUnitType, int32_t nUnitGUID);
void __stdcall HandleTradeAccepted();
void __stdcall HandleTradeRejected();
int __stdcall MercDrawCallback1();
int __stdcall ConfirmDialogCancelCallback();
void __stdcall ShowTalkDialog(uint16_t nTitleStringId, int32_t nSpeechIdx);
void __stdcall ShowNpcActionConfirmDialog(uint16_t nTitleStringId);
int __stdcall ReopenTalkDialog();
int __stdcall MercListDrawCallback();
int __stdcall BuildMercHireMenu();
void __fastcall HandleTradePacket(struct D2SCmdTransactionResultsStrc * pPacket);
int __stdcall EnableKashyaHireOption();
int __stdcall EnableWarrivGoEastOption();
int __stdcall EnableMeshifSailEastOption();
int __stdcall EnableQualKehkHireOption();
int __stdcall EnableTyraelTravelToHarrogathOption();
void __fastcall SetPlayersMercInfo(uint16_t wMercNameId, int32_t nReviveCost);
void __stdcall RefreshMenuDialog();
// Ours: what a change of the screen's size needs (ClientModeInGame::ApplyWidth).
bool IsMercListOpen();
void Recentre(int nShift, int nShiftY);
int __fastcall OnScrollComplete(void * pUserParam, int32_t nReason, int32_t nScrollState);
int __stdcall TalkOptionCallback();
int __stdcall AkaraRespecOptionCallback();
int __stdcall EnableAkaraRespecOption();
void __fastcall HandleNpcInteractionPacket(uint8_t nUpdateType, int32_t nUnitGUID, char * pQuestBuffer, uint8_t nActionType);
void StaticInitGNpcMenuConfirmDialogStrings();
// 14 internal functions (defined in .cpp)

} // namespace D2Client::UI::npcmenu