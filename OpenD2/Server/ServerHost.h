// The seam between the game and whatever hosts it as a dedicated server.
//
// The game dispatches each application mode through a two-entry bootstrap
// (Game::Main::sModStateFunc): init(hModule) returns a pointer to the mode's function
// table, ApplicationRunCurrentMode calls table[0](pD2IniConfig), then destroy(). A server host is the APPMODE_server row: Game/Main.cpp fills it with these two functions when
// it is compiled with D2_TARGET_SERVER, and d2host runs the game's own WinMain.
//
// The default host (ServerHost.cpp) is a minimal public one. Other hosts implement
// the same two functions and are chosen at link time; exactly one is linked.
#pragma once

#include "Source/globals/globals.h"     // fnAppModeRun, D2IniConfigStrc, HMODULE

namespace OpenD2::Server {

// Returns the host's function table; table[0] loads the data, runs the server until it shuts down and returns
// the next app mode (APPMODE_mode0). Called once, from ApplicationRunCurrentMode, after the game has parsed
// the command line and D2.ini.
fnAppModeRun * (__fastcall ServerHost_Init)(HMODULE hModule);

// Called once after table[0] returns.
void __stdcall ServerHost_Shutdown();

}  // namespace OpenD2::Server
