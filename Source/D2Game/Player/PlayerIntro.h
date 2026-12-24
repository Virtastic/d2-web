#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitDataPlayerInteractedNPCStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::PLAYER::PlayerIntro {

void __fastcall SetSpokenWithNPC(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, int32_t nMonStatsId);
BOOL __fastcall CheckIfSpokenWithNPC(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame, int32_t nMonStatsId);
void __fastcall IntroNPCSetSpokenWithNPCIntro2(struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNPCs, int32_t nMonStatsId);
BOOL __fastcall IntroNPCCheckIfSpokenWithNPCIntro2(struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNPCs, int32_t nMonStatsId);
void __fastcall UnsetSpokenWithNPCIntro2(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nMonStatsId);
void __fastcall CopyIntroToBuffer(struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNPC, char * pDest);
void __fastcall CopyIntro2ToBuffer(struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNPC, uint8_t * pDest);
void __fastcall CopyIntroData8Bytes(struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNpc, uint32_t * pdwSrc);
void __fastcall CopyIntroDataIndirect(struct D2UnitDataPlayerInteractedNPCStrc * pSrc, uint32_t * pdwIntroData);
struct D2UnitDataPlayerInteractedNPCStrc * __fastcall AllocPlayerInteractedNPC(::SGAMEDATA * pGame);
void __fastcall FreeInteractedNPCs(::SGAMEDATA * pGame, struct D2UnitDataPlayerInteractedNPCStrc * pInteractedNPCs);

} // namespace D2Game::PLAYER::PlayerIntro