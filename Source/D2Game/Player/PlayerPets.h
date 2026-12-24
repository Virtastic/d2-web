#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2PetListStrc;
struct D2PetTypeTxt;
struct D2RoomStrc;
struct D2UnitDataPlayerPetsStrc;
struct D2UnitStrc;
struct SGAMEDATA;
#ifndef D2_DEFINED_FN_pfnPetForEachCallback
#define D2_DEFINED_FN_pfnPetForEachCallback
typedef void (__fastcall *pfnPetForEachCallback)(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pPetUnit, void * pContext);
#endif

struct D2PetArgStrc {
    int32_t nPetGUID;
    int32_t nOwnerGUID;
    uint16_t nPetClassId;
    uint16_t _pad0A; // zeroed by the 7-dword clear, never read
    int32_t nPetType;
    uint32_t nSeed;
    uint32_t nNameId;
    uint32_t nUnused18; // zeroed by every builder, read by neither callback
};

struct D2PetArguments {
    int nSeed;
    int nNameId;
    int nType;
};

#ifndef D2_DEFINED_D2PetDataStrc
#define D2_DEFINED_D2PetDataStrc
struct D2PetDataStrc {
    int nSeed;
    int nNameId;
    int nType;
};

#endif // D2_DEFINED_D2PetDataStrc
#ifndef D2_DEFINED_D2PetStrc
#define D2_DEFINED_D2PetStrc
struct D2PetStrc {
    uint32_t nFlags; // bit 0: the pet is dead and waits to be revived
    int nPetGUID;
    D2PetDataStrc pPetData;
    struct D2PetStrc * pNext;
};

#endif // D2_DEFINED_D2PetStrc
namespace D2Game::PLAYER::PlayerPets {

struct D2PetTypeTxt * __fastcall GetPetTypeTxtById(int32_t nPetId);
void __fastcall SendSummonLog(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2PetArgStrc * pPetArgs);
void __fastcall FreePets(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
int __fastcall GetPetTypeMaxCount(struct D2UnitStrc * pUnit, int nPetType);
void __fastcall SendPetUpdateCallback(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2PetArgStrc * pSummonArgs);
void __fastcall PetsUpdatePetData(struct D2UnitStrc * pUnit, ePetType nPetType, int32_t nTargetPetGUID, struct D2PetDataStrc * pNewPetData);
int32_t __fastcall GetOwnersPetType(struct D2UnitStrc * pUnit, int32_t nUnitGUID);
BOOL __fastcall PetsResummonPetByUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pPetUnit);
struct D2PetDataStrc * __fastcall GetPlayersPetData(struct D2UnitStrc * pUnit, int32_t nPetGUID);
void __fastcall PetsForEach(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, pfnPetForEachCallback pfnCallback, void * pCallbackArg);
struct D2UnitStrc * __fastcall GetUnitPetByTypeId(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, ePetType nePetType, int32_t bIncludeDead);
int32_t __fastcall PetsGetTotalPetCount(struct D2UnitStrc * pUnit);
void __fastcall SendPetListToClient(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
BOOL __fastcall PetsHasMercenary(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall RemovePetByGuidAndNotify(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, DWORD nPetGUID, BOOL bKillHandler);
void __fastcall ServerUnitRemovePetFromUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pPet);
BOOL __fastcall PetsHandleDeadPet(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pPet);
void __fastcall PetsManagePetsByType(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint16_t wPosX, uint16_t wPosY);
void __fastcall SendAllyInfo(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PetsSetMaxAndTrimExcess(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nIndex, int32_t nBaseMax);
void __fastcall PetsRecalculateAllPetLimits(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PetsResetAllPetLimitsToBase(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall AllocPets(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall PetsFreeAllPetsByType(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall SkillResummonPet(::SGAMEDATA * pGame, struct D2UnitStrc * pOwner, struct D2UnitStrc * pPet, int32_t nPetTypeId, int32_t nSkillCalc);
void __fastcall RecastPetAndAssign(::SGAMEDATA * pGame, struct D2UnitStrc * pPlayer, struct D2UnitStrc * pPet, int32_t nPetType, struct D2PetDataStrc * pPetArgs);
uint32_t __fastcall GetCarry1FlagOfitem(struct D2UnitStrc * pUnit);
int32_t __fastcall GetHirelingNamesAndSize(::SGAMEDATA * pGame, int32_t nNcpClassId, int * pNameFirst, int * pNameLast, int * pClassId);
// 12 internal functions (defined in .cpp)

} // namespace D2Game::PLAYER::PlayerPets