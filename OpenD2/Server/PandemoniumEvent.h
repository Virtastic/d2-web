// The Pandemonium Event, which the original game does not run, though it still has the monsters and their
// unique mods (OnCreateAttachQuests), the three bosses' minion spawners and the census they count with,
// Diablo's choice of action, all without a caller, and the reward (UberTristramCheckDeathAndDropLoot), which
// works. What it has as empty functions is here: the two cube outputs and the thinks of Uber Mephisto, Uber
// Diablo and Uber Baal. What makes the bosses is here too: SpawnPresetUnitsForRoom holds back the objects
// that mark their places and spawns nothing there.
//
// Part of the server library only: the game's functions call it under D2_TARGET_SERVER, so a client
// build has the empty functions and nothing of this. A server runs it when its host asks for it
// (od2_server_config.pandemonium_event); it is off otherwise, and the server then does what the original game does.
#pragma once

#include <stdint.h>

#include "Source/D2Headers/d2_platform.h"

struct D2AiGeneralStrc;
struct D2AiParamStrc;
struct D2MonsterAiCmdStrc;
struct D2PresetUnitStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace OpenD2::PandemoniumEvent {

// The server setting, off at first. Off, every function below does what the function it is
// called from does.
bool Enabled();
void SetEnabled(bool bEnabled);

// The thinks of the three bosses of Uber Tristram.
void ThinkMephisto(::SGAMEDATA * pGame, D2UnitStrc * pUnit, D2AiParamStrc * pAiParam);
void ThinkDiablo(::SGAMEDATA * pGame, D2UnitStrc * pUnit, D2AiParamStrc * pAiParam);
void ThinkBaal(::SGAMEDATA * pGame, D2UnitStrc * pUnit, D2AiParamStrc * pAiParam);
// ThinkDiablo's choice of action when the unit is Uber Diablo, with the arguments DiabloDecideAction gets.
int32_t DiabloDecideAction(::SGAMEDATA * pGame, D2AiGeneralStrc * pAiGeneral, D2UnitStrc * pUnit, D2UnitStrc * pTarget,
                           int32_t nScore, int32_t nCandidates, D2MonsterAiCmdStrc * pAnchor);

// For SpawnPresetUnitsForRoom: whether the preset unit it has just dealt with marks where the level's bosses
// come, and those bosses, made after the room's other presets.
bool HoldsBoss(::SGAMEDATA * pGame, D2RoomStrc * pRoom, D2PresetUnitStrc * pPresetUnit);
void SpawnBosses(::SGAMEDATA * pGame, D2RoomStrc * pRoom, D2PresetUnitStrc * pHeld);

// The cube outputs of the three keys and of the three organs. 1 takes the ingredients.
BOOL CubeKeys(::SGAMEDATA * pGame, D2UnitStrc * pPlayer);
BOOL CubeOrgans(::SGAMEDATA * pGame, D2UnitStrc * pPlayer);

// Which portals the game has open: bits 0 to 3 for levels 133 to 136.
uint32_t OpenedPortals(::SGAMEDATA * pGame);
// The game ends: its portals are forgotten.
void ForgetGame(::SGAMEDATA * pGame);

}  // namespace OpenD2::PandemoniumEvent
