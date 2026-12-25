#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/D2Game.h"

// Forward declarations
struct D2DrlgRoomCoordsStrc;
struct D2ObjectRngStrc;
struct D2RoomStrc;
struct D2ServerMessageHandleStrc;
struct D2UnitStrc;
struct SGAMEDATA;

#pragma pack(push, 1)
struct D2ObjectControlSub0x1110Strc {
    struct D2RoomStrc * pRoom;
    D2CoordStrc sCoords;
    struct D2ObjectControlSub0x1110Strc * pPrev;
};
#pragma pack(pop)

#ifndef D2_DEFINED_D2ObjectPopulateEntryStrc
#define D2_DEFINED_D2ObjectPopulateEntryStrc
struct D2ObjectPopulateEntryStrc {
    int32_t nEnabled; // Non-zero = this populate type is available; sRollAndDispatchPopulateFunc tests it before calling pfnPopulate
    int32_t (__fastcall *pfnPopulate)(::SGAMEDATA *, struct D2RoomStrc *, struct D2DrlgRoomCoordsStrc *); // Room-populate handler, called with &sRoomCoords
};

#endif // D2_DEFINED_D2ObjectPopulateEntryStrc
struct D2ObjectRngArray {
    struct D2ObjectRngStrc * field0_0x0;
};

#ifndef D2_DEFINED_D2ShrinesTxt
#define D2_DEFINED_D2ShrinesTxt
struct D2ShrinesTxt {
    uint8_t nCode;
    uint8_t pad0x01[3];
    uint32_t dwArg0;
    uint32_t dwArg1;
    uint32_t dwDurationInFrames;
    uint8_t nResetTimeInMins;
    uint8_t nRarity;
    char szViewname[32];
    char szNiftyphrase[128];
    uint8_t nEffectClass;
    uint8_t pad0xB3;
    uint32_t dwLevelMin;
};

#endif // D2_DEFINED_D2ShrinesTxt
namespace D2Client::UNIT::Object {

BOOL __fastcall CheckAutoLight(struct D2UnitStrc * pUnit, int32_t bSkipCofLoad);
void __fastcall AllocObjectData(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nXPos, int32_t nYPos, int32_t nClassId, uint8_t nInitMode);
void __fastcall AddVisualOverlay(struct D2UnitStrc * pUnit);
void __fastcall FreeObjectData(struct D2UnitStrc * pUnit);
// Gloaming shrine (nCode=16) server callback: reverses the activating player's character name string as an Easter egg effect
void __fastcall ShrineGloamingReversePlayerName(struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer, struct D2ShrinesTxt * pShrinesTxt);
void __fastcall SpawnFireballGrid(struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer, struct D2ShrinesTxt * pShrinesTxt);
void __fastcall SpawnExplosivePotionGrid(struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer, struct D2ShrinesTxt * pShrinesTxt);
void __fastcall SpawnChokingGasGrid(struct D2UnitStrc * pUnit, struct D2UnitStrc * pPlayer, struct D2ShrinesTxt * pShrinesTxt);
void __fastcall UpdateShrineOverlay(struct D2UnitStrc * pUnit, struct D2ShrinesTxt * pShrinesTxt);
void __fastcall SetShrineTextInfo(struct D2UnitStrc * pUnit);
void __fastcall ObjectMessage(int32_t eMessageType, struct D2UnitStrc * pUnit, struct D2ServerMessageHandleStrc * pMessage);
bool __fastcall ClientFuncPeriodicOperate(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncPeriodicOperateWithSound(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncTimedSpecial1Every7To12s(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncTimedSpecial1Or2Every23To33s(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncTimedSpecial1Every20To30s(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncOperateCycle10s(struct D2UnitStrc * pUnit);
// ClientFn 0xb handler, slot 11 of gpObjectClientFunctionDispatchTable (called by ExecuteClientFunc).
bool __fastcall ClientFuncReturnTrueSlot11(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncOperateCycle3s(struct D2UnitStrc * pUnit);
// ClientFn 0x1 handler, slot 1 of gpObjectClientFunctionDispatchTable (called by ExecuteClientFunc).
bool __fastcall ClientFuncReturnTrueSlot1(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncRemoveWhenPlayerFar(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncPlayActBossCinematic(struct D2UnitStrc * pUnit);
// ClientFn 0xd handler, slot 13 of gpObjectClientFunctionDispatchTable (called by ExecuteClientFunc).
bool __fastcall ClientFuncRiteOfPassageAncients(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncPlayLevelUpCinematic(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncAutoLightPulse(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncNeutralModeOverlay(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncZooKeeper(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncOperateToOpened(struct D2UnitStrc * pUnit);
bool __fastcall ClientFuncZoo(struct D2UnitStrc * pUnit);
bool __fastcall ExecuteClientFunc(struct D2UnitStrc * pUnit);
void __fastcall WaypointHandleActivation(uint8_t * pMessage);
// Returns the object unit's szOwnerName: the town-portal owner shown on hover when the roster has no name.
char * __fastcall GetOwnerName(struct D2UnitStrc * pUnit);
void __fastcall SetObjectDataOwnerName(struct D2UnitStrc * pUnit, char * szOwnerName);
void __fastcall UpdateAndExecuteClient(struct D2UnitStrc * pUnit);
void __stdcall TextInitMessageLog();
void __stdcall TextFreeMessageLog();
// 9 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::Object