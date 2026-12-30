#pragma once

// Terror zones: one group of areas at a time has monsters of the level of the game's host, a quarter more
// experience and the items of that level. Half an hour later the next group has its turn. An addition; the
// original has none. The host of a server decides (od2_server_config.terror_zones); in single player they are
// on unless D2_TERROR_ZONES is 0.
//
// The rules are those of the later game this is known from:
// - expansion games whose host has beaten Baal in their difficulty. The host is who made the game. When he
//   leaves, his level counts until the next change; then the player longest there who has beaten Baal is it;
// - a monster has its level from when it appears and keeps it, whatever the zone does afterwards;
// - summons, hirelings, traps, Diablo's clone and the Pandemonium Event's bosses are as ever.
// Which areas, when and what level: TerrorZoneRules.h.

#include <stdint.h>

struct D2ClientStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::GAME::TerrorZones {

void Configure(bool bOn);
bool On();

// Unix time; D2_TERROR_CLOCK=<seconds> has it start there. SetNow, for a test, stops it; -1 lets it go on.
int64_t Now();
void SetNow(int64_t nUnixSeconds);

// The zone of this game now (Rules::gaZones), -1 for none.
int Active(SGAMEDATA * pGame);

// A monster is being made, with the level the game gives it: raises it in a terrorized area, and says so.
bool OnMonster(SGAMEDATA * pGame, D2RoomStrc * pRoom, D2UnitStrc * pUnit, int * pnLevel);
bool IsTerrorized(SGAMEDATA * pGame, D2UnitStrc * pMonster);
// A unique's level, the game's own three more. A boss had them when he was made.
int UniqueLevel(SGAMEDATA * pGame, D2UnitStrc * pMonster, int nLevel);
// While it exists, the monsters made are those the game had put away: they stay as they were.
struct Remaking {
    Remaking();
    ~Remaking();
};

// The level of an area for chests and what else is not a monster.
int AreaLevel(SGAMEDATA * pGame, uint32_t nArea);

void OnClientEntered(D2ClientStrc * pClient);
void OnClientRemoved(D2ClientStrc * pClient);
void Tick(SGAMEDATA * pGame);  // once a frame of the game
void ForgetGame(SGAMEDATA * pGame);

} // namespace D2Game::GAME::TerrorZones
