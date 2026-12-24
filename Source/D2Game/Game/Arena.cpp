#include "Source/D2Game/Game/Arena.h"
#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/D2Game/Game/Clients.h"
#include "Source/D2Game/Game/SCmd.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Headers/D2UnitAccess.h"

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

namespace D2Game::GAME::Arena {

static bool __stdcall sTestFlag(::SGAMEDATA * pGame, uint32_t dwFlagMask) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27);
      exit(-1);
    }

    return (pGame->pArenaCtrl->eArenaFlags & dwFlagMask) != 0;
}

void __fastcall AllocArenaControl(::SGAMEDATA * pGame, int32_t nArena, eD2ArenaFlags eArenaFlags, uint8_t nTemplate) {
    D2ArenaControlStrc* pArenaCtrl = D2_NEW_POOL_AT(pGame->pMemoryPool, D2ArenaControlStrc, ".\\GAME\\Arena.cpp", 0x32);
    memset(pArenaCtrl, 0, sizeof(D2ArenaControlStrc));
    pGame->pArenaCtrl = pArenaCtrl;
    pArenaCtrl->eArenaFlags = eArenaFlags & 0x3179c7;
    *(uint8_t*)&pArenaCtrl->nTemplateLevel = nTemplate;
}

void __fastcall FreeArenaControl(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      return;
    }

    D2_FREE_POOL_AT(pGame->pMemoryPool, pGame->pArenaCtrl, ".\\GAME\\Arena.cpp", 0x40);
    pGame->pArenaCtrl = 0;
}

void __fastcall AllocPlayerArena(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    D2UnitDataPlayerArenaStrc* pArena = D2_NEW_POOL_AT(pGame->pMemoryPool, D2UnitDataPlayerArenaStrc, ".\\GAME\\Arena.cpp", 0x47);
    memset(pArena, 0, sizeof(*pArena));
    D2UnitDataPlayerStrc* pPlayerData = D2Common::Units::GetPlayerData(pUnit);
    if (!pPlayerData) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x4a);
      exit(-1);
    }

    pPlayerData->pArena = pArena;
}

void __fastcall FreePlayerArena(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    D2UnitDataPlayerStrc* pPlayerData = D2Common::Units::GetPlayerData(pUnit);
    if (!pPlayerData) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x52);
      exit(-1);
    }
    if (!pPlayerData->pArena) {
      return;
    }

    D2_FREE_POOL_AT(pGame->pMemoryPool, pPlayerData->pArena, ".\\GAME\\Arena.cpp", 0x57);
    pPlayerData->pArena = 0;
}

eD2LevelId __fastcall GetTownLevelFromArenaCtrl(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 99);
      exit(-1);
    }

    return pGame->pArenaCtrl->eLevelId;
}

static D2_FORCEINLINE int __stdcall GetArenaTxtRecord(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6c);
      exit(-1);
    }

    return pGame->pArenaCtrl->nArenaTxtRecord;
}

// Adjusts an arena participant's score by the modifier indexed by nScoreType (0-6) from the arena's ArenaTxt
// record. Cases 0/1/3/4/6 add the flat column value; cases 2/5 add a percentage of the opposing unit's
// current score. Sets the score-dirty flag and links the unit to the update list. Halts with an internal
// error if pUnit2 is null, not a player, the game has no arena control, or nScoreType is out of range.
static void __stdcall sApplyScoreModifier(::SGAMEDATA * pGame, D2UnitStrc * pUnit, D2UnitStrc * pUnit2, int32_t nScoreType, DWORD dwUnused) {
    D2ArenaTxt* pArenaTxt;
    D2UnitDataPlayerArenaStrc* pArenaData;
    D2UnitDataPlayerStrc* pPlayerData;
    eD2ArenaFlags* peArenaFlags;
    if (D2Common::Units::GetTypeInline(pUnit2) != UNIT_PLAYER) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x73);
      exit(-1);
    }

    pPlayerData = D2Common::Units::GetPlayerData(pUnit2);
    pArenaData = pPlayerData->pArena;
    if (!pArenaData) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x77);
      exit(-1);
    }

    pArenaTxt = D2Common::DATATBLS::ArenaTbls::GetArenaTxtRecord(GetArenaTxtRecord(pGame));
    if (!(nScoreType < 7)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7d);
      exit(-1);
    }

    switch (nScoreType) {
      case 0:
      case 1:
      case 3:
      case 4:
      case 6:
        pArenaData->nScore += (&pArenaTxt->dwSuicide)[nScoreType];
        break;
      case 2:
      case 5:
        pPlayerData = D2Common::Units::GetPlayerData(pUnit);
        if (!pPlayerData->pArena) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8c);
          exit(-1);
        }

        pArenaData->nScore += (&pArenaTxt->dwSuicide)[nScoreType] * pPlayerData->pArena->nScore / 100;
    }

    pArenaData->bScoreDirty = 1;
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x94);
      exit(-1);
    }

    peArenaFlags = &pGame->pArenaCtrl->eArenaFlags;
    *peArenaFlags |= ARENAFLAG_ScoresDirty;
    D2Common::Unit::RoomLinkUnitToUpdateList(pUnit);
}

// Server-side PvP/PK Arena scoring handler invoked when a unit dies. No-op unless the game has an active
// D2ArenaControlStrc. Reads each combatant's D2UnitDataPlayerArenaStrc and adjusts nScore from the ArenaTxt
// record for the relevant outcome: suicide (self-kill), player-kill / player-death (with flat
// dwPlayerKill/dwPlayerDeath plus a percentage of the opponent's score), and monster-kill / monster-death. On
// each adjustment sets bScoreDirty, OR's ARENAFLAG_ScoresDirty into the control flags, and calls
// RoomLinkUnitToUpdateList to schedule a score sync. Missing arena data on an expected player triggers
// UnrecoverableInternalErrorHalt with the source line.
void __fastcall KillHandler(::SGAMEDATA * pGame, D2UnitStrc * pUnit, D2UnitStrc * pVictim) {
    if (!pGame->pArenaCtrl) {
      return;
    }

    switch (D2Common::Units::GetTypeInline(pUnit)) {
      case UNIT_PLAYER:
        if (!D2Common::Units::GetPlayerData(pUnit)->pArena) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xac);
          exit(-1);
        }

        if (pUnit == pVictim) {
          sApplyScoreModifier(pGame, pUnit, pUnit, 0, 0);
        } else if (D2Common::Units::GetTypeInline(pVictim) == UNIT_PLAYER) {
          sApplyScoreModifier(pGame, pVictim, pUnit, 1, 0);
          sApplyScoreModifier(pGame, pVictim, pUnit, 2, 0);
          sApplyScoreModifier(pGame, pUnit, pVictim, 4, 0);
          sApplyScoreModifier(pGame, pUnit, pVictim, 5, 0);
        } else if (D2Common::Units::GetTypeInline(pVictim) == UNIT_MONSTER) {
          sApplyScoreModifier(pGame, pVictim, pUnit, 3, 0);
        }
        break;

      case UNIT_MONSTER:
        if (D2Common::Units::GetTypeInline(pVictim) == UNIT_PLAYER) {
          sApplyScoreModifier(pGame, pUnit, pVictim, 6, 0);
        }
        break;
    }
}

// Clears bScoreDirty flag on player's D2UnitDataPlayerArenaStrc. Halts if unit is null, not player type, or has no arena data.
void __fastcall ClearScoreDirty(::SGAMEDATA * pGameStrc, D2UnitStrc * pUnit) {
    if ((!pUnit || UnitGetType(pUnit) != UNIT_PLAYER) != 0) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xc5);
      exit(-1);
    } else {
      D2UnitDataPlayerStrc* pPlayerData;
      pPlayerData = D2Common::Units::GetPlayerData(pUnit);
      if (!pPlayerData->pArena) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xc9);
        exit(-1);
      }

      pPlayerData->pArena->bScoreDirty = 0;
      return;
    }
}

void __fastcall ClearUpdateFlag(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      return;
    }

    eD2ArenaFlags* peArenaFlags = &pGame->pArenaCtrl->eArenaFlags;
    *peArenaFlags &= ~ARENAFLAG_ScoresDirty;
}

static int sIsScoreDirty(D2UnitStrc * pUnit) {
    D2UnitDataPlayerStrc* pPlayerData = D2Common::Units::GetPlayerData(pUnit);
    if (!pPlayerData->pArena) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xdb);
      exit(-1);
    }

    return pPlayerData->pArena->bScoreDirty;
}

static void __stdcall sUpdatePlayerKillCount(D2ClientStrc * pClient, D2UnitStrc * pUnit) {
    D2UnitDataPlayerStrc* pPlayerData = D2Common::Units::GetPlayerData(pUnit);
    D2UnitDataPlayerArenaStrc* pArenaData = pPlayerData->pArena;
    if (!pArenaData) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xe5);
      exit(-1);
    }

    SCmd::SendScoreUpdate(pClient, !pUnit ? -1 : UnitGetId(pUnit), (uint16_t)pArenaData->nScore);
}

static void __stdcall sBroadcastKillToPlayers(::SGAMEDATA * pGame, int32_t nBroadcastMode, D2ClientStrc * pClient) {
    D2UnitDataPlayerStrc* pPlayerData;
    D2UnitStrc* pKillerUnit = Clients::ClientGetControlUnit(pClient, 0);
    D2ClientStrc* pClientIter = pGame->pClient;
    do {
      D2UnitStrc* pUnit;
      if (!pClientIter) {
        return;
      }

      pUnit = Clients::ClientGetControlUnit(pClientIter, 0);
      if (pClientIter->ConnectionState == 4 && pUnit) {
        if (!nBroadcastMode) {
          if (pUnit != pKillerUnit) {
            pPlayerData = D2Common::Units::GetPlayerData(pUnit);
            if (!pPlayerData->pArena) {
              Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xdb);
              exit(-1);
            }
            if (pPlayerData->pArena->bScoreDirty) {
              sUpdatePlayerKillCount(pClient, pUnit);
            }
          }
        } else {
          sUpdatePlayerKillCount(pClient, pUnit);
        }
      }

      pClientIter = pClientIter->pNext;
    } while (true);
}

void __fastcall UpdatePlayerKillState(::SGAMEDATA * pGame, D2ClientStrc * pClient) {
    int _bScoreDirty;
    uint32_t _bClientDead;
    if (!(pGame->pArenaCtrl && pGame->pArenaCtrl->eArenaFlags & ARENAFLAG_ScoresDirty)) {
      return;
    }

    D2UnitStrc* pUnit = Clients::ClientGetControlUnit(pClient, 0);
    if (pUnit) {
      _bScoreDirty = sIsScoreDirty(pUnit);
      if (_bScoreDirty) {
        sUpdatePlayerKillCount(pClient, pUnit);
      }
    }

    _bClientDead = Clients::ArenaIsClientDead(pClient);
    if (!_bClientDead) {
      return;
    }

    sBroadcastKillToPlayers(pGame, 0, pClient);
}

void __fastcall BroadcastScoreOnJoin(::SGAMEDATA * pGame, D2ClientStrc * pClient) {
    sBroadcastKillToPlayers(pGame, 1, pClient);
    D2UnitStrc* pUnit = Clients::ClientGetControlUnit(pClient, 1);
    if (!(pClient->ConnectionState != 4 && pUnit)) {
      return;
    }

    sUpdatePlayerKillCount(pClient, pUnit);
}

uint32_t __fastcall GetClientUpdateFlag(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27);
      exit(-1);
    }

    return (uint8_t)(char)pGame->pArenaCtrl->eArenaFlags >> 2 & 1;
}

uint32_t __fastcall IsArenaLevel(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27);
      exit(-1);
    }

    return (uint8_t)(char)pGame->pArenaCtrl->eArenaFlags >> 1 & 1;
}

uint32_t __fastcall IsNoCubeRecipes(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27);
      exit(-1);
    }

    if ((pGame->pArenaCtrl->eArenaFlags & 0x10000u) != 0) {
      return 1;
    }
    return 0;
}

eD2ArenaFlags __fastcall GetFlags(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x139);
      exit(-1);
    }

    return pGame->pArenaCtrl->eArenaFlags;
}

// Returns pArenaCtrl->eArenaFlags & eMask; halts when there is no arena control.
int __fastcall TestFlags(::SGAMEDATA * pGame, eD2ArenaFlags eMask) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x143);
      exit(-1);
    }

    return pGame->pArenaCtrl->eArenaFlags & eMask;
}

void __fastcall SetOrClearFlags(::SGAMEDATA * pGame, uint32_t value, BOOL isOr) {
    D2ArenaControlStrc* pArenaCtrl = pGame->pArenaCtrl;
    if (!pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x14d);
      exit(-1);
    }
    if (isOr) {
      pArenaCtrl->eArenaFlags |= value;
      return;
    }

    pArenaCtrl->eArenaFlags &= ~value;
}

BOOL __fastcall GetResurrectLevelOverride(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    return 0;
}

// Returns bit 0x40 of pArenaCtrl->eArenaFlags; halts when there is no arena control.
BOOL __fastcall IsFlag0x40Set(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27);
      exit(-1);
    }

    return (uint8_t)(char)pGame->pArenaCtrl->eArenaFlags >> 6 & 1;
}

// Returns bit 0x80 of pArenaCtrl->eArenaFlags; halts when there is no arena control.
BOOL __fastcall IsFlag0x80Set(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x27);
      exit(-1);
    }

    return (uint32_t)((uint8_t)(char)pGame->pArenaCtrl->eArenaFlags >> 7);
}

uint32_t __fastcall IsArenaMode(::SGAMEDATA * pGame) {
    return sTestFlag(pGame, 0x100);
}

uint32_t __fastcall GetTemplate(::SGAMEDATA * pGame) {
    if (!pGame->pArenaCtrl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x172);
      exit(-1);
    }

    return (uint32_t)(uint8_t)pGame->pArenaCtrl->nTemplateLevel;
}

} // namespace D2Game::GAME::Arena