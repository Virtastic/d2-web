#pragma once

#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2SCmdTransactionResultsStrc.h"
#include "Source/D2Game/D2Game.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2DialogStrc;
struct D2MercForHire;
struct D2NPCSpeechStrc;
struct D2SpeechBankStrc;
struct DC6;
struct ListBoxWrapper;

extern D2SpeechBankStrc gaNpcSpeechKashya[12];
extern D2SpeechBankStrc gaNpcSpeechWarrivAct1[11];
extern D2SpeechBankStrc gaNpcSpeechGheed[9];
extern D2SpeechBankStrc gaNpcSpeechCainAct1[7];
extern D2SpeechBankStrc gaNpcSpeechCainAct2[7];
extern D2SpeechBankStrc gaNpcSpeechCainAct3[8];
extern D2SpeechBankStrc gaNpcSpeechCharsi[9];
extern D2SpeechBankStrc gaNpcSpeechAkara[13];
extern D2SpeechBankStrc gaNpcSpeechAtma[10];
extern D2SpeechBankStrc gaNpcSpeechDrognan[12];
extern D2SpeechBankStrc gaNpcSpeechGreiz[14];
extern D2SpeechBankStrc gaNpcSpeechElzix[12];
extern D2SpeechBankStrc gaNpcSpeechGeglash[11];
extern D2SpeechBankStrc gaNpcSpeechJerhyn[10];
extern D2SpeechBankStrc gaNpcSpeechLysander[12];
extern D2SpeechBankStrc gaNpcSpeechFara[11];
extern D2SpeechBankStrc gaNpcSpeechMeshifAct2[12];
extern D2SpeechBankStrc gaNpcSpeechWarrivAct2[7];
extern D2SpeechBankStrc gaNpcSpeechMeshifAct3[11];
extern D2SpeechBankStrc gaNpcSpeechHratli[12];
extern D2SpeechBankStrc gaNpcSpeechAsheara[9];
extern D2SpeechBankStrc gaNpcSpeechAlkor[11];
extern D2SpeechBankStrc gaNpcSpeechOrmus[12];
extern D2SpeechBankStrc gaNpcSpeechTyrael[3];
extern D2SpeechBankStrc gaNpcSpeechCainAct4[3];
extern D2SpeechBankStrc gaNpcSpeechNatalya[6];
extern D2SpeechBankStrc gaNpcSpeechCainAct5[12];
extern D2SpeechBankStrc gaNpcSpeechAnya[12];
extern D2SpeechBankStrc gaNpcSpeechLarzuk[12];
extern D2SpeechBankStrc gaNpcSpeechMalah[16];
extern D2SpeechBankStrc gaNpcSpeechNihlathak[12];
extern D2SpeechBankStrc gaNpcSpeechQualKehk[11];
extern D2NPCSpeechStrc D2NPCSpeech[46];
extern int D2NPCSpeechCount;
extern DC6 * gpNpcMenuShopInventoryDC6;

D2_PACKED_BEGIN struct __attribute__((packed)) D2NpcMenuStateStrc {
    uint8_t bInitialized;
    uint8_t nActiveMode;
    uint8_t bRandomDialogSeed;
    eD2NpcUiState eNpcUiState;
    uint32_t dwUnk0x07;
    int nPlayerGold;
    uint16_t nRepairCostGold;
    uint16_t nTradeActionGold;
    uint16_t nScrollCompleteMode;
    D2NPCSpeechStrc * pCurrentSpeech;
    uint32_t nCainIdentifyGUID;
    D2MercForHire aMercForHire[10];
    int nCurrentInteractedNpcGUID;
    BOOL bInteractingWithNpc;
    int nCurrentInteractedNpcClassId;
    uint32_t nTransactionType;
    uint32_t dwUnk0xCD;
    BOOL bTransactionMode1;
    short bTransactionMode2;
    uint32_t nPreviousGold;
    D2BitBufferStrc * pBitBuffer;
    D2BitBufferStrc * pGameQuestRecord;
    int nPendingUnk;
    int nPendingItemCost;
    uint32_t nCurrentNpcClassId;
    uint32_t nCurrentNpcGUID;
    uint32_t nLastTransactionGold;
    D2DialogStrc * pTransactionConfirmDialog;
    D2DialogStrc * pTradeErrorDialog;
    D2DialogStrc * pTransactionWaitDialog;
    D2DialogStrc * pInteractionDialog;
    D2DialogStrc * pGossipDialog;
    D2DialogStrc * pActionConfirmDialog;
    D2DialogStrc * pMercListDialog;
    D2DialogStrc * pMainMenuDialog;
    uint32_t nTransactionCost;
    ::ListBoxWrapper * pMercListBox;
    D2SCmdTransactionResultsStrc tTradePacket;
    uint32_t nActiveContainer;
    short aHandledMessageIds[9];
    uint16_t wUnk0x144;
    uint16_t nScrollMessageHead;
    uint32_t nShopMode;
    uint32_t nNpcSoundIndex;
    uint32_t nNpcClassId;
    uint32_t nDialogX;
    uint32_t nDialogY;
    uint32_t nDialogWidth;
}; D2_PACKED_END

namespace D2Client::UI::npcmenu {
extern uint16_t nMercNameId;
extern D2NpcMenuStateStrc gNpcMenuState;
} // namespace D2Client::UI::npcmenu
