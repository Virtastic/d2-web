#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MissilesTxt;
struct D2UnitStrc;
struct SGAMEDATA;

struct D2MissileSrvCollideCtxStrc {
    struct SGAMEDATA * pGame;
    struct D2UnitStrc * pMissile;
    struct D2UnitStrc * pOwner; // GetOwnerUnit(pGame,pMissile)
    struct D2MissilesTxt * pMissileTxt;
};

namespace D2Game::MISSILES::MissilesMode::SrvDoFunc {

int32_t __fastcall MissileSrvDoFuncDataMonsterOnly(struct D2UnitStrc * pUnit, struct D2MissileSrvCollideCtxStrc * pCtx);
int32_t __fastcall MissileSrvDoFuncDataPlayerOrAllyMonster(struct D2UnitStrc * pUnit, struct D2MissileSrvCollideCtxStrc * pCtx);
int32_t __fastcall MissileSrvDoFuncDataPlayerOrMonster(struct D2UnitStrc * pUnit, struct D2MissileSrvCollideCtxStrc * pCtx);
int32_t __fastcall MissileSrvDoFuncDataMissileFlagCheck(struct D2UnitStrc * pUnit, struct D2MissileSrvCollideCtxStrc * pCtx);
// 1 internal function (defined in .cpp)

} // namespace D2Game::MISSILES::MissilesMode::SrvDoFunc