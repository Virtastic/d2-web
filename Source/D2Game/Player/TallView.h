#pragma once

// A view higher than 600 lines (Win32Posix/WideScreen.h) lets a player see further, so a game with other
// players has it only where the host says so (od2_server_config.tall_view). Off unless it does: then a
// client stays at 600 lines. In single player the player alone decides, and nothing is sent.

#include <stdint.h>

struct D2ClientStrc;

namespace D2Game::PLAYER::TallView {

constexpr uint8_t MESSAGE_ALLOWED = 0x42;  // server to client, packet 0x5A: a higher view is allowed

// What the server's host sets.
void Configure(bool bOn);

// The client has entered the game: tells it that it may have the higher view.
void OnClientEntered(D2ClientStrc * pClient);

} // namespace D2Game::PLAYER::TallView
