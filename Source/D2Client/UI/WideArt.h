// The art around the wide view's panels and bottom bar (Win32Posix/WideScreen.h). Not in the original game: SGD2FreeRes's panel pictures (web/freeres, see its README), laid out as that mod and
// D2GL draw them. Every call does nothing at 800 wide, or when the pictures are not there.
#pragma once

namespace D2Client::UI::WideArt {

// The stone behind an open panel's half of the screen. Before the panels.
void DrawStone(bool bLeft, bool bRight);

// The frame around the panel in that half, in place of 800BorderFrame. False: the caller draws
// its own.
bool DrawFrame(bool bRight);

// The ornate strips between the orbs and the console. Before the console.
void DrawBar();

} // namespace D2Client::UI::WideArt
