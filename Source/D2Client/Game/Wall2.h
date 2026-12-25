#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgTileDataStrc;
struct D2GameViewStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct D2Wall2CellStrc;
struct D2Wall2DrawListStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) D2Wall2DrawContextStrc {
    struct D2GameViewStrc * pGameView;
    RECT rcCull;
    struct D2RoomStrc * pRoom;
    uint32_t nTickCount;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2Wall2DrawEntryStrc
#define D2_DEFINED_D2Wall2DrawEntryStrc
struct D2Wall2DrawEntryStrc {
    uint32_t dwType; // 0 unit, 1 tile, 2 unit shadow (dShadowPass tests bits 0/1); 1 for sAddLowerWallTile
    int nX; // screen x (tile/unit position * 8)
    int nY; // screen y
    void * pData; // struct D2UnitStrc* for units, struct D2DrlgTileDataStrc* for tiles
    struct D2Wall2DrawEntryStrc * pNext; // next entry in the cell list
};

#endif // D2_DEFINED_D2Wall2DrawEntryStrc
namespace D2Client::GAME::Wall2 {

void __fastcall InitUnitGfx(struct D2UnitStrc * pUnit);
void __fastcall DrawWorldUnit(struct D2UnitStrc * pUnit, uint32_t nGamma, uint32_t bForce);
void __stdcall ResetAmbientSound();
void __fastcall UpdateAmbientMusic(uint32_t nTickCount);
void __fastcall ScheduleSoundSequence(uint32_t dwSoundId, int32_t nResumeOffset, int32_t nSequenceDuration, int32_t nBlockIdx, uint32_t dwDelayedSoundId, int32_t nDelayedSoundOffset, uint32_t bPlayDelayed);
void __fastcall UpdateScheduledSound(int32_t nDelayedSoundOffset, int32_t bPlayDelayed);
void __fastcall ResetWall2Data(struct D2GameViewStrc * pGameView);
void __fastcall FreeWall2(struct D2GameViewStrc * pGameView);
BOOL __stdcall CollectRoomTilesAndUnits(struct D2RoomStrc * pRoom, struct D2Wall2DrawContextStrc * pDrawContext);
void __fastcall BuildSceneDrawList(struct D2GameViewStrc * pGameView, uint32_t nTickCount);
intptr_t __fastcall ClearDwordsAt0x14And0x18(intptr_t pObject);
void __fastcall OnAllocGameView2(uint8_t * * pPalPointerTable, uint8_t * pPalByteTable32x16);
// 11 internal functions (defined in .cpp)

} // namespace D2Client::GAME::Wall2