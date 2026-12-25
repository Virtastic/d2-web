#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2MercSaveDataStrc;
struct D2RoomStrc;
struct D2SaveFileHeaderStrc;
struct D2SaveHotKeyStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;

union CreateItemIronGolemItem_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2UnitStrc * pCreatedItem;
    int nSocketIdx;
};

// The record after a save file's corpse count: an unused word (never initialised by the writer),
// then the corpse's position.
struct D2SaveCorpseStrc {
    uint32_t dwUnused;
    int32_t nPosX;
    int32_t nPosY;
};

namespace D2Game::PLAYER::PlayerSave2 {

int32_t __fastcall FindEndOfString(char * szString, int32_t nMaxSize);
int __fastcall ReturnZero(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int16_t __fastcall GetItemIndexInList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nItemGUID);
void __fastcall SaveMercData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2SaveFileHeaderStrc * pSaveHeader);
int32_t __fastcall SaveHeader(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pStartAddress, uint8_t * pEndAddress);
int32_t __fastcall SaveQuests(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pStartAddress, uint8_t * pEndAddress);
int32_t __fastcall SaveWaypoints(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pStartAddress, uint32_t * pEndAddress);
int32_t __fastcall SaveNPC(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pStartAddress, uint32_t * pEndAddress);
BOOL __fastcall SaveStats(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pStartAddress, uint8_t * pEndAddress);
int __fastcall SaveSkills(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pStartAddress, uint8_t * pEndAddress);
int __fastcall SaveItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * pnOffset, uint8_t * byPage, uint32_t bUseTradeCopy, uint32_t bCheckCanSave, uint32_t bSizingPass);
int __fastcall SaveCorpseItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * ppWritePos, uint8_t * pEndAddress, uint32_t bPage1, uint32_t bPage2);
int __fastcall SaveMercItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * ppWritePos, uint8_t * nEndOffset, int32_t bCheckCanSave, int32_t bSizingPass);
BOOL __fastcall SaveGolemItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * * ppWritePos, uint8_t * nEndOffset, uint32_t bPage1, uint32_t bPage2);
// Explicit GuardStack(0) tail on success, GuardStack(nItemsSpaceAvail) on failure - an int error code propagated from whichever Save* sub-step failed.
int __fastcall CreateSaveFile(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pSaveBuffer, int * nStartOffset, int32_t nBufferSize, int32_t bUseTradeCopy, int32_t bCheckCanSave);
int __fastcall CalcGetFlags(::SGAMEDATA * pGame, uint16_t dwCharacterStatus, struct D2ClientStrc * pClient);
void __fastcall SetHotkey(struct D2SaveHotKeyStrc * pSaveHotKey, uint32_t * pnSkillId, uint32_t * pnHand, uint32_t * nItemIndex);
void __fastcall LinkPlayerToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
int32_t __fastcall ParseHeaderAndCreateUnit(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, struct D2SaveFileHeaderStrc * * ppSaveFileHeader, struct D2SaveFileHeaderStrc * pHeader, struct D2UnitStrc * * pOutUnit);
int __fastcall PlrSaveReadQuestsFromBuffer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int * * ppQuestBuffer, int * pnBytesRead, uint32_t dwUnused);
int __fastcall ReadWaypoints(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, short * * ppReadPos, short * pEndBuf, uint32_t dwUnused);
int __fastcall LoadPlayerIntro(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, short * * ppReadPos, short * pEndBuf, uint32_t dwUnused);
int __fastcall ReadStats(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, short * * ppReadPos, short * pEndBuf, uint32_t nFormat, int nStatCount);
int __fastcall LoadHardSkills(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, short * * ppReadPos, short * pEndBuf, uint32_t dwFileVersion, int nSkillCount);
int __fastcall PlrSaveLoadItemsFromBuffer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * ppItemList, uint8_t * nItemMode, uint32_t nFormat, uint32_t dwUnused, int * pnLoadResult);
int __fastcall PlrSaveLoadCorpseFromBuffer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * ppCorpseList, uint8_t * pOwnerUnit, uint32_t dwFileVersion, int * pnErrorCode);
struct D2UnitStrc * __fastcall LoadMerc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2MercSaveDataStrc * pMercSaveData, uint32_t dwFileVersion);
int __fastcall LoadMerc2(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pUnit, uint8_t * * ppUnit, uint8_t * pUnit2, uint32_t dwFileVersion, int * pnErrorCode);
BOOL __fastcall CreateItemIronGolemItem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * * ppGolemItem, uint8_t * * ppReadPos, uint8_t * nEndOffset, uint32_t nVersion);
int __fastcall LoadGolem(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * * ppReadPos, uint8_t * pEndBuf, uint32_t nVersion);
int32_t __fastcall HotkeyGetAssignedItemGUID(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nHotkeyIndex);
void __fastcall SetStatsAndHotkeys(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, int32_t nHitpoints, int32_t nMana);
int32_t __fastcall LoadModernFormat(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, struct D2SaveFileHeaderStrc * pSaveHeader, int32_t nSaveDataOffset, struct D2UnitStrc * * ppUnit, struct D2RoomStrc * pRoom, uint32_t nSpawnX, uint32_t nSpawnY);
// 3 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::PlayerSave2