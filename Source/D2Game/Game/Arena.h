#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ClientStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2ArenaTxt
#define D2_DEFINED_D2ArenaTxt
struct D2ArenaTxt {
    int dwSuicide;
    int dwPlayerKill;
    int dwPlayerKillPercent;
    int dwMonsterKill;
    int dwPlayerDeath;
    int dwPlayerDeathPercent;
    int dwMonsterDeath;
};

#endif // D2_DEFINED_D2ArenaTxt
namespace D2Game::GAME::Arena {

void __fastcall AllocArenaControl(::SGAMEDATA * pGame, int32_t nArena, eD2ArenaFlags eArenaFlags, uint8_t nTemplate);
void __fastcall FreeArenaControl(::SGAMEDATA * pGame);
void __fastcall AllocPlayerArena(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreePlayerArena(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
eD2LevelId __fastcall GetTownLevelFromArenaCtrl(::SGAMEDATA * pGame);
void __fastcall KillHandler(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pVictim);
// Clears bScoreDirty flag on player's D2UnitDataPlayerArenaStrc. Halts if unit is null, not player type, or has no arena data.
void __fastcall ClearScoreDirty(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit);
void __fastcall ClearUpdateFlag(::SGAMEDATA * pGame);
void __fastcall UpdatePlayerKillState(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
void __fastcall BroadcastScoreOnJoin(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
uint32_t __fastcall GetClientUpdateFlag(::SGAMEDATA * pGame);
uint32_t __fastcall IsArenaLevel(::SGAMEDATA * pGame);
uint32_t __fastcall IsNoCubeRecipes(::SGAMEDATA * pGame);
eD2ArenaFlags __fastcall GetFlags(::SGAMEDATA * pGame);
// Returns pArenaCtrl->eArenaFlags & eMask; halts when there is no arena control.
int __fastcall TestFlags(::SGAMEDATA * pGame, eD2ArenaFlags eMask);
void __fastcall SetOrClearFlags(::SGAMEDATA * pGame, uint32_t value, BOOL isOr);
BOOL __fastcall GetResurrectLevelOverride(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
// Returns bit 0x40 of pArenaCtrl->eArenaFlags; halts when there is no arena control.
BOOL __fastcall IsFlag0x40Set(::SGAMEDATA * pGame);
// Returns bit 0x80 of pArenaCtrl->eArenaFlags; halts when there is no arena control.
BOOL __fastcall IsFlag0x80Set(::SGAMEDATA * pGame);
uint32_t __fastcall IsArenaMode(::SGAMEDATA * pGame);
uint32_t __fastcall GetTemplate(::SGAMEDATA * pGame);
// 6 internal functions (defined in .cpp)

} // namespace D2Game::GAME::Arena