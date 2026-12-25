#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"

// Forward declarations
struct D2ClientStrc;
struct D2InventoryStrc;
struct D2RoomStrc;
struct D2SaveFileHeaderStrc;
struct D2UnitStrc;
struct D2UnknownItemRelatedStruct;
struct SGAMEDATA;
typedef uint32_t eD2Skills;

union _oldSaveGameLoadingPart7_part1_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2ClientStrc * pClientLocal;
    uint32_t nItemBytesRead;
};

struct D2ItemDupeCacheEntryStrc {
    uint32_t dwCode; // D2UnknownItemRelatedStruct.szCode, the four characters as one dword
    int32_t dwFileIndex;
    uint32_t nItemLevel;
    uint32_t nInitSeed;
    uint32_t nModSeed;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2OldSaveHeaderStrc {
    uint32_t dwMagic;
    uint32_t dwVersion;
    char szCharName[16];
    uint32_t dwCharFlags;
    uint16_t wTxtSkillsCount;
    uint16_t wSkillTabCount;
    uint16_t wSkillListSize;
    uint16_t wClassId;
    uint8_t field_0x24[34];
    uint8_t hotkeyData[8][2];
    uint8_t byLeftSkillHotkey;
    uint8_t byRightSkillHotkey;
    uint8_t byDifficulty; // act in the low nibble, difficulty in the high nibble
    uint16_t wGuildFlags;
    char szGuildTag[4];
    char szGuildName[28];
    uint8_t byGuildInfoB;
    uint8_t byGuildInfoD;
    uint8_t byGuildInfoA;
    uint32_t dwInitSeed;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveFileNpcStrc {
    short szMagic;
    short nSize;
    uint8_t pActNpcData[3][8];
    uint8_t pActNpcBitInfo[3][8];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveFileQuestsStrc {
    int nMagic;
    int nVersion;
    short nSize;
    char pActQuests[3][96];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveWaypointListEntryStrc {
    uint16_t nSignature;
    uint32_t dwWaypointBits[3];
    uint16_t wWaypointBitsTail;
    uint32_t field1_0x10;
    uint32_t field2_0x14;
}; D2_PACKED_END

struct D2SaveWaypointListStrc {
    D2SaveWaypointListEntryStrc pWaypoints[3];
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveFileWaypointsStrc {
    short szMagic;
    int nVersion;
    short nSize;
    D2SaveWaypointListStrc pActWaypoints;
}; D2_PACKED_END

namespace D2Game::PLAYER::PlayerSave {

// Restores a single item from player
// save data into the live game. Calls sPlrSaveCreateItemFromSaveData to instantiate the item unit, then
// dispatches on its eAnimMode (repurposed as storage-location enum): Death=inventory grid placement,
// Neutral=body-location equip, Walk=belt slot, GetHit=quest-reward copy, TownWalk=socketed-inside-item
// placement. Sets *ppItemOut on success and writes the storage type to *pnStorageTypeOut. Returns 0 on
// success, 0xC on failure.
int __fastcall PlrSaveRestoreItemFromSaveData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnknownItemRelatedStruct * pItemUnknownStructure, struct D2UnitStrc * * ppItemOut, uint32_t * pnStorageTypeOut);
int __fastcall PlrSaveRestoreItemToUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pSourceItem, struct D2UnitStrc * eBodyLocation);
int32_t __fastcall SaveSerializeItemIfValid(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, char * szText, size_t nSize, int32_t bUseTradeCopy, int32_t bCheckCanSave, int32_t bSizingPass);
int __fastcall SaveSerializeInventoryItems(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory, uint8_t * pData, int32_t nBufSize, int32_t bUseTradeCopy, int32_t bCheckCanSave, int32_t bSizingPass);
int32_t __fastcall GetCopyInventory(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, uint16_t * pBuffer, int32_t nBufSize, int32_t bUseTradeCopy, int32_t bCheckCanSave, int32_t bSizingPass);
int32_t __fastcall PlrSaveSerializeCorpseData(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pData, uint32_t nSize, int32_t bCheckCanSave);
void __fastcall ByteToHexChar(char * pszHexOut, uint8_t nByteValue);
char * __fastcall ByteArrayToHexString(char * szOut, uint8_t * pbyData, int32_t nLength);
uint32_t __fastcall CalcChecksum(struct D2SaveFileHeaderStrc * pSaveHeader, int32_t nSize);
BOOL __fastcall SaveGameAllGameTypes(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * pCharName, BOOL bUnknown);
int __fastcall OldSaveGameLoadingPart(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, int * pnSaveFile, struct D2UnitStrc * * ppPlayer, uint32_t * pbCreateNew, uint32_t * pnSaveVersion, uint32_t * pnSkillTabCount, uint32_t * pnSkillCount, uint32_t * pnLeftSkillId, uint32_t * pnRightSkillId, uint32_t * pnSkillListSize);
int __fastcall OldSaveGameLoadingPart2(struct D2UnitStrc * pUnit, int * pnSaveData, uint32_t dwUnused, uint32_t * pnBytesConsumed);
int __fastcall OldSaveGameLoadingPart3(struct D2UnitStrc * pUnit, uint32_t * pdwSaveData, uint32_t dwUnused, uint32_t * pnBytesConsumed);
int __fastcall OldSaveGameLoadingPart4(struct D2UnitStrc * pUnit, uint32_t * pdwSaveCursor, uint32_t dwUnused, uint32_t * pnBytesConsumed);
int __fastcall OldSaveGameLoadingPart5(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pwStatData, int32_t nStatCount, uint32_t dwUnused, int * pnBytesConsumed);
int __fastcall OldSaveGameLoadingPart6(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint8_t * pSkillSection, uint32_t dwUnused, uint32_t nFormat, uint32_t * pnBytesConsumed);
int32_t __fastcall ParseItemFromBuffer(struct D2UnknownItemRelatedStruct * pItemUnknownStructure, char * szText);
int __fastcall PlrSaveRestoreItemsFromStream(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, short * pStreamData, uint32_t nUnused4, uint32_t nStreamSize, int32_t nItemMode, int * pBytesRead);
int __fastcall PlrSaveLoadItemListFromStream(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pItem, uint32_t eItemFormat, int32_t nStreamEnd, int32_t bUsePageHandler, uint32_t * ppnBytesConsumed);
int __fastcall PlrSaveDispatchItemLoadByFormat(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, void * pItemData, uint32_t eFormat, int32_t nStreamEnd, int32_t bUsePageHandler, uint32_t * ppnShort);
int32_t __fastcall OldSaveGameLoadingPart7(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t * pSection, uint32_t nFormat, int32_t nRemainingSize, uint32_t * pnBytesConsumed);
int __fastcall CalcThreeNNPlus1Times(int nBase, int nMultiplier);
int32_t __fastcall OldSaveGameLoadingPart8Part1Part1(uint16_t wHirelingId, int32_t nLevel);
uint32_t __fastcall OldSaveGameLoadingPart8Part1(::SGAMEDATA * pGame, uint16_t wHirelingId, uint32_t dwExperience);
int __stdcall OldSaveGameLoadingPart9(struct D2UnitStrc * pUnit, uint8_t * pData, uint32_t nDataSize, int * pnBytesConsumed);
int32_t __fastcall SeverLoadFromOldSavegame(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, struct D2SaveFileHeaderStrc * pSavefile, uint32_t nSavefileSize, struct D2UnitStrc * * ppUnit, struct D2RoomStrc * pRoom, uint32_t nSpawnX, uint32_t nSpawnY);
int32_t __fastcall LoadPlayerFromSaveFile(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, struct D2SaveFileHeaderStrc * pSavefile, uint32_t nSavefileSize, struct D2UnitStrc * * ppUnit, struct D2RoomStrc * pRoom, uint32_t nSpawnX, uint32_t nSpawnY);
BOOL __fastcall LoadOrCreatePlayerUnit(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, char * pClientCharName, BOOL bLoadFromSave, struct D2UnitStrc * * ppUnitOut, struct D2RoomStrc * pRoomOrNull, uint32_t nX, uint32_t nY);
void __stdcall WapperSaveGameAllGameTypes(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, char * szText);
// 14 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::PlayerSave