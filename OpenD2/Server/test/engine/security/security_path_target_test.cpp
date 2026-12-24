// A path holds its target's address. A unit that is freed is forgotten by every path aimed at it,
// or the next think of the monster that aimed reads freed memory.
#include "OpenD2/Server/test/engine/security/security_util.h"

#include "Source/D2Common/Path/DynamicPath.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Game/Monsters/Spawn.h"
#include "Source/D2Game/Unit/SUnit.h"

#include <memory>

using namespace D2Security;

TEST_CASE("security: a path forgets a player who leaves and a monster that is freed") {
    ENGINE_TEST_REQUIRE_DATA();
    TestPlayer tStays(0, "PathStays");
    std::unique_ptr<TestPlayer> pLeaves(new TestPlayer(1, "PathLeaves", tStays));
    REQUIRE(tStays.Ok());
    REQUIRE(pLeaves->Ok());
    D2RoomStrc * pRoom = D2Common::Units::UnitGetRoom(tStays.pUnit);
    const int32_t nX = D2Common::Units::GetXPosFromDynamicPathUnit(tStays.pUnit);
    const int32_t nY = D2Common::Units::GetYPosFromDynamicPathUnit(tStays.pUnit);
    D2UnitStrc * pAimer = D2Game::Monsters::Spawn::SpawnMonster(tStays.pGame, pRoom, 0, nX + 3, nY + 3, 1);
    D2UnitStrc * pTarget = D2Game::Monsters::Spawn::SpawnMonster(tStays.pGame, pRoom, 0, nX - 3, nY - 3, 1);
    REQUIRE(pAimer != nullptr);
    REQUIRE(pTarget != nullptr);
    D2DynamicPathStrc * pPath = pAimer->pPath.pDynamicPath;

    pPath->pTargetUnit = pLeaves->pUnit;
    pLeaves.reset();
    CHECK(pPath->pTargetUnit == nullptr);

    pPath->pTargetUnit = pTarget;
    D2Game::UNIT::SUnit::FreeServerUnit(tStays.pGame, pTarget);
    CHECK(pPath->pTargetUnit == nullptr);

    D2Game::UNIT::SUnit::FreeServerUnit(tStays.pGame, pAimer);
}
