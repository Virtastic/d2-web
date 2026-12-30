#pragma once

// Gold picked up by walking over it. An addition; in the original game every pile takes a click. Off unless
// the host (od2_server_config.auto_gold) or, in single player, D2_AUTO_GOLD turns it on, and then only for
// the players who ask for it.
//
// The pile goes the way of a click (ItemMode::PickToInventory): shared with the party, with its sounds.

#include <stdint.h>

struct D2ClientStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::PLAYER::AutoGold {

constexpr uint16_t BUTTON_CHOICE = 0x50;  // client to server, packet 0x4F; value 1: pick up, 0: do not
constexpr uint8_t MESSAGE_OFFER = 0x41;   // server to client, packet 0x5A: this game has it

// What the server's host sets.
void Configure(bool bOn);
bool On();

// The client has entered the game: tells it that it may ask.
void OnClientEntered(D2ClientStrc * pClient);
void OnClientRemoved(D2ClientStrc * pClient);
// False when the player was not told of it: then the button is as unknown as in the original game.
bool OnChoice(D2UnitStrc * pUnit, uint32_t nValue);

// Once a frame of the game.
void Tick(SGAMEDATA * pGame);

} // namespace D2Game::PLAYER::AutoGold
