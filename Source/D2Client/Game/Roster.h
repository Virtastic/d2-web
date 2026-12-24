#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"

// Forward declarations
struct D2PlayerListStrc;
struct D2RosterPartyListStrc;
struct D2RosterStrc;
struct D2UnitStrc;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2RosterLinkListStrc
#define D2_DEFINED_D2RosterLinkListStrc
struct D2RosterLinkListStrc {
    int nRosterGUID;
    struct D2RosterLinkListStrc * pNext;
};

#endif // D2_DEFINED_D2RosterLinkListStrc
#ifndef D2_DEFINED_D2RosterPetSeedStrc
#define D2_DEFINED_D2RosterPetSeedStrc
#pragma pack(push, 1)
struct D2RosterPetSeedStrc {
    D2SeedStrc sSeed;
    int32_t nState; // pet state 1/2 and timestamp, was D2RosterPetStrc.nZero
};
#pragma pack(pop)

#endif // D2_DEFINED_D2RosterPetSeedStrc
#ifndef D2_DEFINED_D2RosterPetStrc
#define D2_DEFINED_D2RosterPetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RosterPetStrc {
    int nRosterClass;
    int nSkillID;
    int nRosterGUID;
    int nOwnerGUID;
    eD2LevelId eLevelId;
    int field5_0x14;
    int field6_0x18;
    int nHpPercent;
    int bRemoved; // merc inactive/dead flag: 0=active, 1=removed-but-kept
    D2RosterPetSeedStrc sSeed;
    struct D2RosterPetStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2RosterPetStrc
namespace D2Client::GAME::Roster {

struct D2RosterStrc * __stdcall GetPlayerRoster();
void __stdcall ClearBothRosterLists();
struct D2RosterStrc * __fastcall GetNextRosterPlayer(struct D2RosterStrc * pRoster);
char * __fastcall GetRosterName(struct D2RosterStrc * pRoster);
struct D2RosterStrc * __stdcall SortByName(struct D2RosterStrc * pRoster);
void __stdcall FreeRosterPartyList();
void __stdcall SortPartyListsByPartyId();
void __stdcall GroupPlayersIntoParties();
void __stdcall SortAllParties();
void __stdcall FlattenPartyListsIntoSingleRosterChain();
void __stdcall RebuildPlayerParty();
// Sets arena score on roster entry by GUID. Score is uint16 from packet 0x65, sign-extended if bit 15 set (negative scores). Triggers party UI rebuild.
void __fastcall SetArenaScore(int32_t nRosterGUID, uint16_t nArenaScore);
// Returns arena score from roster entry field 0x18. Returns 0 if roster is null.
int32_t __fastcall GetArenaScore(struct D2RosterStrc * pRoster);
uint32_t __fastcall GetRosterLevel(struct D2RosterStrc * pRoster);
int32_t __fastcall GetRosterCharType(struct D2RosterStrc * pRoster);
struct D2RosterStrc * __fastcall GetRosterByGUID(int32_t nRosterGUID);
uint16_t __fastcall GetRosterPartyId(struct D2RosterStrc * pRoster);
int16_t __fastcall GetUnitPartyId(struct D2UnitStrc * pUnit);
uint32_t __fastcall GetLootFlag(struct D2RosterStrc * pRoster);
uint32_t __fastcall GetListenFlag(struct D2RosterStrc * pRoster);
uint32_t __fastcall GetMuteFlag(struct D2RosterStrc * pRoster);
int __fastcall GetHostileFlag(struct D2RosterStrc * pRoster);
BOOL __fastcall GetRosterInPartyBool(struct D2RosterStrc * pRoster);
void __fastcall ToggleLootAndSend(struct D2RosterStrc * pRoster);
void __fastcall ToggleListenAndSend(struct D2RosterStrc * pRoster);
void __fastcall ToggleMuteAndSend(struct D2RosterStrc * pRoster);
void __fastcall ClickPartyI(struct D2RosterStrc * pRoster);
struct D2RosterStrc * __stdcall LeaveParty2();
void __stdcall LeaveParty();
void __fastcall ToggleHostileAndSend(struct D2RosterStrc * pRoster);
uint32_t __fastcall CheckRostersArePartied(int32_t nRoster1GUID, int32_t nRoster2GUID);
int32_t __fastcall GetRosterGUID(struct D2RosterStrc * pRoster);
void __fastcall SetRosterHpAndArea(int32_t nRosterGUID, int32_t nHpPercent, uint16_t eLevel);
void __fastcall SetRosterPosition(int32_t nRosterGUID, int32_t nX, int32_t nY);
int32_t __fastcall GetRosterHP(int32_t nRosterGUID);
uint32_t __fastcall CheckPlayerNotHostile(int32_t nRosterGUID);
void __fastcall GetRosterPosition(struct D2RosterStrc * pRoster, int * pX, int * pY);
eD2LevelId __fastcall GetRosterArea(struct D2RosterStrc * pRoster);
char * __fastcall GetRosterNameByGUID(int32_t nRosterGUID);
char * __fastcall GetPlayerRosterName(struct D2UnitStrc * pUnit);
void __fastcall SetRosterPortalGuidAndDestArea(int32_t nRosterGUID, int32_t nPortalGUID1, int32_t nPortalGUID2);
char * __fastcall GetPortalOwnerName(int32_t nPortalGUID);
BOOL __fastcall CheckIfUnitHasPartiedRosters(struct D2UnitStrc * pUnit);
struct D2PlayerListStrc * __fastcall GetPlayerList(int32_t nRosterGUID);
void __fastcall SetRosterPartyId(int32_t nRosterGUID, uint16_t nPartyId);
void __fastcall SetRosterInParty(int32_t nRosterGUID, uint8_t bInParty);
void __fastcall SetPlayerHostileFlag(int32_t nUnitGUID, int32_t nRosterGUID, uint16_t nFlag);
void __fastcall AllocRosterOther(int32_t nOwnerGUID, int32_t nRosterGUID);
void __fastcall FreeAllRosterPlayer(int32_t nOwnerGUID, int32_t nRosterGUID);
BOOL __fastcall CheckPlayerCanLoot(int32_t nLooterGUID, int32_t nOwnerGUID);
BOOL __fastcall CheckPlayersInSameParty(int32_t nRoster1GUID, int32_t nRoster2GUID);
BOOL __stdcall CheckAnyPlayerHostileToMe();
BOOL __fastcall HasIncomingHostile(struct D2RosterStrc * pRoster);
BOOL __fastcall HasOutgoingHostile(struct D2RosterStrc * pRoster);
BOOL __fastcall HasIncomingLoot(struct D2RosterStrc * pRoster);
BOOL __fastcall HasOutgoingLoot(struct D2RosterStrc * pRoster);
BOOL __fastcall RosterIsFemale(struct D2RosterStrc * pRoster);
void __fastcall SetRosterPlayerHpPercent(int32_t nRosterGUID, uint8_t nHpPercent);
int32_t __fastcall GetRosterPlayerHpPercent(int32_t nRosterGUID);
void __fastcall AllocOrUpdatePlayer(int nPlayerGUID, int nCharType, char * szPlayerName, short nUnitLevel, short nPartyId, short nUnused, int bInParty, short nGuildFlags, char * szGuildTag, char * szGuildName);
void __fastcall UpdatePlayerPartyInfo(int32_t nUnitGuid, int16_t nPartyId, int16_t nUnitLevel, uint32_t nRelationship, BOOL bInParty);
void __fastcall PlayerLeft(int32_t nPlayerUid);
// 10 internal functions (defined in .cpp)

} // namespace D2Client::GAME::Roster