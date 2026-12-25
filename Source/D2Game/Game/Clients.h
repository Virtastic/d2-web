#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2PlayerBasicsData;
struct D2RoomStrc;
struct D2SaveFileHeaderStrc;
struct D2UnitStrc;
struct SGAMEDATA;

#ifndef D2_DEFINED_D2PacketListStrc
#define D2_DEFINED_D2PacketListStrc
struct D2PacketListStrc {
    int nSize;
    char pBytes[512]; // packet bytes; sQueuePacketForClient starts a new list when nSize+n > 0x200
    struct D2PacketListStrc * pNext; // next list in the client's send / free chain
};

#endif // D2_DEFINED_D2PacketListStrc
struct D2UnitProximityNodeStrc {
    struct D2UnitStrc * pUnit;
    uint32_t nDistance;
    uint32_t nNext; // index of the next node, 0 = end; node 0 is the list head
};

namespace D2Game::GAME::Clients {

void __stdcall QServerClearAll();
void __stdcall DeleteCriticalSections();
struct D2ClientStrc * __fastcall GetClientByToken(uint32_t nToken);
void __fastcall LeaveCriticalSectionClientById(uint32_t nClientId);
struct D2ClientStrc * __fastcall GetClientFromGmeByClientId(::SGAMEDATA * pGame, int32_t nClientNo);
struct D2UnitStrc * __stdcall ClientGetControlUnit(struct D2ClientStrc * pClient, int32_t alwaysZero);
void __fastcall LinkServerPlayerUnitToClient(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall SetCientFlag0x01(struct D2ClientStrc * pClient);
void __fastcall SetGameDataHook(::SGAMEDATA * pGame);
void __fastcall AppearenceItems(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint32_t * pAppearanceBuf, uint32_t nBufSize);
void __fastcall AppearenceItems2(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, uint32_t * pAppearanceBuf, uint32_t nBufSize);
void __fastcall FreeClientList(::SGAMEDATA * pGame);
void __fastcall CollectNearbyUnitPositions(struct D2ClientStrc * pClient, uint32_t nUnitLimit);
void __fastcall UpdateSingleClient(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
BOOL __fastcall IsClientInGame(::SGAMEDATA * pGame, int32_t nClientid);
void __fastcall SetRoom(struct D2ClientStrc * pClient, struct D2RoomStrc * pRoom);
// Returns pClient->pRoom (the field SetRoom writes); halts on NULL.
struct D2RoomStrc * __fastcall GetRoom(struct D2ClientStrc * pClient);
void __fastcall AttachUnitType(struct D2ClientStrc * pClient, uint32_t * pUnitDesc);
uint8_t __fastcall GetAct(struct D2ClientStrc * pClient);
void __fastcall SetAct(struct D2ClientStrc * pClient, uint8_t nAct);
void __fastcall ClientSetSaveTo1(struct D2ClientStrc * pClient);
// Returns the client byte beside nAct; halts on NULL.
uint8_t __fastcall GetByte0x1AD(struct D2ClientStrc * pClient);
// Stores nValue in the client byte beside nAct; halts on NULL.
void __fastcall SetByte0x1AD(struct D2ClientStrc * pClient, uint8_t nValue);
void __fastcall InitUnitForClient(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall RemoveUnitForClient(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
int32_t __fastcall GetClientNo(struct D2ClientStrc * pClient);
int __fastcall ReturnFFFFFFFF(struct D2ClientStrc * pClient);
void __fastcall NoOpClient(struct D2ClientStrc * pClient, int nUnused, int nUnused2);
uint32_t __fastcall GetPlayerClassId(struct D2ClientStrc * pClient);
void __fastcall SetClassOfClient(struct D2ClientStrc * pClient, int nClass);
void __fastcall SetFileFlags(struct D2ClientStrc * pClient, int16_t nCharStatus);
uint32_t __fastcall GetCharacterStatus(struct D2ClientStrc * pClient);
void __fastcall SetFlagIf(struct D2ClientStrc * pClient, uint16_t nFlag, BOOL nSet);
uint32_t __fastcall TestFileFlags(struct D2ClientStrc * pClient, uint16_t fFileFlag);
void __fastcall SetClientStatus(struct D2ClientStrc * pClient, int32_t nQuestProgress, int32_t nDifficulty);
void __fastcall SetConnectionState(struct D2ClientStrc * pClient, int32_t nConnectionState);
void __fastcall SetGolem(struct D2ClientStrc * pClient, int32_t nGolemGUID);
// Returns pClient->dwGolemGUID (the field SetGolem writes); halts on NULL.
int __fastcall GetGolemGUID(struct D2ClientStrc * pClient);
void __fastcall SetCreateTime(struct D2ClientStrc * pClient, __time32_t nCreateTime);
int32_t __fastcall GetCreateTime(struct D2ClientStrc * pClient);
::SGAMEDATA * __fastcall GetGame(struct D2ClientStrc * pClient);
BOOL __fastcall IsUnitNearClient(struct D2UnitStrc * pUnit, struct D2ClientStrc * pClient);
char * __fastcall GetCharName(struct D2ClientStrc * pClient);
void __fastcall ArenaSetClientDead(struct D2ClientStrc * pClient, int32_t isDeadMaybe);
uint32_t __fastcall ArenaIsClientDead(struct D2ClientStrc * pClient);
uint32_t __fastcall QServerIsClientAllowedToJoin(uint32_t nClientId, uint32_t nExpectedState);
void __fastcall SendPongByClientId(uint32_t nClientId, int32_t dwSendTick, int32_t dwClientTick, uint32_t dwUnused);
BOOL __fastcall GetPlayerNameByClientId(int32_t nClientId, char * szPlayerName);
int32_t __fastcall GetClientId(char * szCharName);
BOOL __fastcall IsCharacterNameFree(char * szCharName, char * szCharNameOut);
#if D2_TARGET_SERVER
// For Server.h's ReleaseStaleSeat: the client that holds szCharName (compared as
// IsCharacterNameFree compares it), its number and the token of its game (0 when it has none).
// FALSE when nobody holds the name.
BOOL __fastcall FindSeatByName(const char * szCharName, int32_t * pnClientNo, uint32_t * pnGameToken);
#endif
int __fastcall AccumulateSaveData(uint32_t nClientId, void * buffer, uint32_t size, uint32_t nTotalSize, uint32_t dwSaveFlags, uint32_t dwUnused, uint32_t dwUnused2);
struct D2SaveFileHeaderStrc * __fastcall GetSaveGame(struct D2ClientStrc * pClient);
uint32_t __fastcall GetSaveGameSize(struct D2ClientStrc * pClient);
void __fastcall CopySafeBuffer(struct D2ClientStrc * pClient, void * pSaveBuffer, uint32_t nSaveSize);
void __fastcall DeleteCurrentSave(struct D2ClientStrc * pClient);
void __fastcall ResetSaveTransferState(struct D2ClientStrc * pClient);
BOOL __fastcall HasSaveData(struct D2ClientStrc * pClient);
void __fastcall SetFlags0x20(struct D2ClientStrc * pClient);
uint32_t __fastcall GetSaveCompleteFlag(struct D2ClientStrc * pClient);
struct D2ClientStrc * __fastcall GetFirstClientOfGame(::SGAMEDATA * pGame);
struct D2ClientStrc * __fastcall GetNext(struct D2ClientStrc * pClient);
void __fastcall SetGotkeyInfo(struct D2ClientStrc * pClient, int32_t nHotkey, uint16_t wSkillId, uint8_t byHand, int32_t nItemGUID);
void __fastcall GetHotKey(struct D2ClientStrc * pClient, int32_t nHotKeyIndex, int * nSkillId, uint32_t * pSkillType, int * nItemGUID);
uint16_t __fastcall GetGuildFlags(struct D2ClientStrc * pClient);
void __fastcall SetGuildFlags(struct D2ClientStrc * pClient, short nGuildFlags);
void __fastcall GetGuildTag(struct D2ClientStrc * pClient, char * pDest);
void __fastcall SetGuildTag(struct D2ClientStrc * pClient, char * szGuildTag);
void __fastcall GetGuildName(struct D2ClientStrc * pClient, char * szGuildName);
void __fastcall SetGuildName(struct D2ClientStrc * pClient, char * szGuildName);
void __fastcall GetGuildInfo(struct D2ClientStrc * pClient, uint8_t * pGuildInfo1, uint8_t * pGuildInfo2, uint8_t * pGuildInfo3);
void __fastcall SetGuildInfo(struct D2ClientStrc * pClient, uint8_t byGuildInfo1, uint8_t byGuildInfo2, uint8_t byGuildInfo3);
void __fastcall SetExperienceLoss(struct D2ClientStrc * pClient, int32_t nExpLoss);
int32_t __fastcall GetExperienceLoss(struct D2ClientStrc * pClient);
BYTE __fastcall HasWeaponSwapped(struct D2ClientStrc * pClient);
void __fastcall SetWeaponSwap(struct D2ClientStrc * pClient, uint8_t bWeaponSwapped);
void __fastcall PutPacketInQueueList(struct D2ClientStrc * pClient, struct D2PacketListStrc * pPacketList);
void __fastcall SetPacketList(struct D2ClientStrc * pClient, struct D2PacketListStrc * pPacketList);
struct D2PacketListStrc * __fastcall ClearDispatchList(struct D2ClientStrc * pClient);
struct D2PacketListStrc * __fastcall GetPacketList(struct D2ClientStrc * pClient);
struct D2PacketListStrc * __fastcall GetDispatchList(struct D2ClientStrc * pClient);
void __fastcall GetAccountName(struct D2ClientStrc * pClient, char * szText);
void __fastcall GetClientContainer(struct D2ClientStrc * pClient, uint32_t * pdwPlayerData);
void __fastcall GetRealm(struct D2ClientStrc * pClient, uint32_t * pdwRealm);
void __fastcall SetRealm(struct D2ClientStrc * pClient, uint32_t dwRealm);
struct D2PlayerBasicsData * __fastcall GetPlayerBasicsData(struct D2ClientStrc * pClient);
void __fastcall RecordSyncWarpTimestamp(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
BOOL __fastcall CheckSyncWarpRateExceeded(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PlacePlayerInRoom(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
int32_t __fastcall LoadCharacterAndSendGameData(struct D2ClientStrc * pClient, ::SGAMEDATA * pGame, int32_t bLoadFromSave, struct D2RoomStrc * pRoom, uint32_t nX, uint32_t nY);
// Allocates and initializes D2ClientStrc (1304 bytes). Sets client ID, 180-second timeout, class (arena
// template override), char/account names, language. Initializes 16 hotkey slots to -1, zeroes packet lists.
// Inserts into game's client linked list and two hash tables (by ID and name). Max 8 clients per game.
// Returns new client or null if full.
struct D2ClientStrc * __fastcall CreateClient(::SGAMEDATA * pGame, uint32_t nClientId, uint8_t nClass, char * pCharName, char * szAccountName, uint32_t dwPlayerData, uint8_t nLanguageId, uint32_t dwUnused1, uint32_t dwUnused2);
void __fastcall FillCharacterPreviewInfo(struct D2ClientStrc * pClient, uint8_t * pPreview);
void __fastcall CleanUpClient(::SGAMEDATA * pGame, uint32_t nClientId, int32_t bSavePlayer);
struct D2UnitStrc * __fastcall GetAttachedUnit(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
void __fastcall ClientJoinGame(struct D2ClientStrc * pClient, int nClass);
void __fastcall ClientJoinGame2(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, uint8_t bActNo);
void __fastcall FreePendingDrlgDeletes(::SGAMEDATA * pGame);
void __fastcall MovementUpdateForClient(::SGAMEDATA * pGame, struct D2RoomStrc * * ppRoom, struct D2UnitStrc * pUnit);
void __fastcall BroadcastMovementToAdjacentRooms(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
void __stdcall NoOpDword(uint32_t dwUnused);
// 7 internal functions (defined in .cpp)

} // namespace D2Game::GAME::Clients