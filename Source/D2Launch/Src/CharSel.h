#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CompCofListNodeStrc;
struct D2ControlMsg;
struct D2ControlStrc;
struct DC6;

#ifndef D2_DEFINED_D2CharSelCompStrc
#define D2_DEFINED_D2CharSelCompStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CharSelCompStrc {
    D2CharSelCompFlags nFlags;
    uint8_t nAnimSpeed;
    uint8_t nNumDirections;
    uint16_t pad_06;
    uint32_t nCurrentFrameFixed;
    uint32_t nNumFrames;
    int nFrameIncrement;
    int nScreenX;
    int nScreenY;
    uint32_t nPlayerClassId;
    int nAnimMode;
    int nWeaponClass;
    uint8_t nComponentTransforms[16];
    int dwComponentCodes[16];
    int nComponentClasses[16];
    struct D2CompCofListNodeStrc * * ppCofCacheEntries;
    struct DC6 * pGuildEmblemImage;
    uint8_t nGuildEmblemColor1;
    uint8_t nGuildEmblemColor2;
    uint16_t pad_C2;
    struct D2CharSelCompStrc * pNext;
    struct D2CharSelCompStrc * pPrev;
    uint16_t wszDisplayString1[64];
    uint16_t wszDisplayString2[64];
    uint16_t wszDisplayString3[16];
    uint16_t wszDisplayString4[32];
    uint32_t nD2CharLevel;
    uint32_t dwProductCode;
}; D2_PACKED_END

#endif // D2_DEFINED_D2CharSelCompStrc
struct D2CharSelLineBufStrc {
    uint16_t wszLineBuf[100];
    char szNameBuf[104];
};

#ifndef D2_DEFINED_D2CharSelStrc
#define D2_DEFINED_D2CharSelStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CharSelStrc {
    char szCharname[256]; // Character name (max 16 chars + null, rest unused)
    char szCommandStringTable[512]; // Byte-addressable chat command format string table (packed at fixed sub-offsets 0x8..0xfe); NOT wide chars despite original name
    uint8_t abEquipSlot1[16]; // Character component appearance data set 1 (11 bytes used, rest 0xFF-padded)
    uint8_t abEquipSlot2[16]; // Character component appearance data set 2 (11 bytes used, rest 0xFF-padded)
    eD2PlayerClassID ePlayerClassID; // Player class ID
    uint8_t pad_0x321;
    uint16_t nLevel; // Character level (displayed in character select UI)
    uint16_t nCharacterFlags; // Flags: 0x4=ladder, 0x8=hardcore, 0x20=died (hardcore death)
    uint16_t nRealmCharCount; // Total chars in realm from ReadEncodedInt14Bit(saveData+0)
    uint16_t wEncodedField9; // ReadEncodedInt14Bit (always 0 for local)
    char szGuildTag[3]; // 3-byte guild/realm tag (strncpy from saveData+33)
    uint8_t bDifficulty; // Difficulty byte from saveData (0-4)
    uint8_t bAct; // Act byte from saveData
    uint8_t bField_0x32f;
    uint8_t bField_0x330;
    uint8_t pad_0x331[3];
    uint32_t nEntryType; // 0=normal char, 1=Create New placeholder, 2=Retrieving placeholder
    struct D2CharSelCompStrc * pCharSelCompStrc; // Composite unit for character animation display
    uint8_t pad_0x33c[4];
    uint32_t ftLastWriteTimeLow; // FILETIME.dwLowDateTime of .d2s (sort key)
    uint32_t ftLastWriteTimeHigh; // FILETIME.dwHighDateTime of .d2s (sort key)
    uint32_t dwRealmParam; // Realm-specific parameter from ParseRealmCharList
    struct D2CharSelStrc * pNext; // Next entry in char select linked list (sorted by recency)
}; D2_PACKED_END

#endif // D2_DEFINED_D2CharSelStrc
#ifndef D2_DEFINED_D2RealmCharListCacheEntryStrc
#define D2_DEFINED_D2RealmCharListCacheEntryStrc
struct D2RealmCharListCacheEntryStrc {
    uint32_t nHash; // SStrHash(szRealmKey, 0, 0)
    void * pData; // SMemAlloc copy of the realm character list (CharSel.cpp 0xf2/0xfc)
    int nExpireTick; // GetTickCount() + 300000; compared signed against the current tick
    struct D2RealmCharListCacheEntryStrc * pNext;
};

#endif // D2_DEFINED_D2RealmCharListCacheEntryStrc
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Launch::CharSel {

extern struct D2CharSelStrc * D2CharSelStrcFirst;

void __fastcall CacheRealmData(char * szRealmName, void * pData, uint32_t nDataSize);
void __stdcall FreeCachedRealmData();
void __stdcall UIMenuItsLikeRealmSelectionMenuButOffsetToRightSide();
char * __stdcall GetPreferedRealm();
void __stdcall DrawLocalCharsInSelectionScreen();
void __stdcall DrawLocalCharsInSelectionScreen0();
void __stdcall FreeAllCharEntries();
BOOL __stdcall EnumLocalSaves();
int __stdcall UpdateSelectionExpansion();
BOOL __stdcall UpdateSelectedCharDisplay();
void __fastcall UIMenuSelectDifficultySinglePlayerOrTcpip(int32_t nCharLevel, int32_t bExpansion);
BOOL __stdcall SelectCharHandler(struct D2ControlMsg * pControlMsg);
void __fastcall UIMenuCallbackSetDificultySingleplayerTcpIp(struct D2ControlMsg * pControlMsg, int byDifficulty);
BOOL __stdcall UIMenuCallbackNormalButtonSingleplayerTcpIp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuCallbackNightmareButtonSingleplayerTcpIp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuCallbackHellButtonSingleplayerTcpIp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall MainMenuOnPressShowExpansionCreditsPage(struct D2ControlMsg * pControlMsg);
BOOL __stdcall MainMenuOnPressDestroyFormListIfExpansion(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuAreYouSureWouWantToDeleteThisCharacter();
BOOL __stdcall OnPressDestroyFormList(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressConfirmDeleteCharacter(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressScrollCharListUp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressScrollCharListDown(struct D2ControlMsg * pControlMsg);
BOOL __stdcall MainMenuCharSelScrollbarCallback(struct D2ControlStrc * pControl);
void __stdcall ScrollCharList(int32_t nScrollDelta);
BOOL __stdcall HandleKeyNavExpansion(struct D2ControlMsg * pKeyMsg);
BOOL __stdcall HandleKeyNavClassic(struct D2ControlMsg * pKeyMsg);
void __stdcall ShowWaitTimeout();
BOOL __stdcall InitRealmSelection();
int __stdcall CreateCharEntry(uint16_t * wszCharName, uint16_t * wszCommandString, int32_t nEntryType, uint8_t ePlayerClass);
void __stdcall AddCreateNewEntry();
void __stdcall AddRetrievingEntry();
void __stdcall ClearCharDetailUI();
void __stdcall ResetCharListUI();
void __stdcall UIMenuChangeHavingMultipleRealmsAsia123();
BOOL __stdcall ChangeClosedRealmChoice(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OpenRealmChangeDialog(struct D2ControlMsg * pControlMsg);
BOOL __stdcall HandleCharListClick(struct D2ControlMsg * pControlMsg);
void __stdcall ParseRealmCharList(char * szRealmName, char * szText, int32_t bShouldCache);
BOOL __stdcall OnPressPumpRealmCharListLoad(struct D2ControlMsg * pControlMsg);
void __fastcall LoadCharList(char * szText);
void __stdcall InitCharSelScreen();
void __stdcall UIMenuCharacterSelectAllGameTypes();
void StaticInitBetaRealmNames();
// 9 internal functions (defined in .cpp)

} // namespace D2Launch::CharSel