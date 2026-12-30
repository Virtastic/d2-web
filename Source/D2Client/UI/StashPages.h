#pragma once

// The buttons for the stash's pages (D2Game/Player/StashPages.h), under its grid. Not in the original
// game: they are there only after the server has said that it has pages, when the stash is opened.

#include <stdint.h>

struct D2SCmdSystemMsgStrc;
struct D2UnitStrc;

namespace D2Client::UI::StashPages {

// Whether the server of this game has pages.
bool Active();
void OnMessage(const D2SCmdSystemMsgStrc * pMessage);
// Another game may be on a server without them.
void Reset();

// nLeft..nRight and nBottom are the stash grid's edges on the screen.
void Draw(int nLeft, int nRight, int nBottom, int nMouseX, int nMouseY);
// True when the mouse was at one of the buttons. The press is kept until the button is up again.
bool OnMouseDown(int nX, int nY);
bool OnMouseUp(int nX, int nY);

// Asks the server to move the item between the inventory and the page shown.
void MoveItem(D2UnitStrc * pItem);

// For a script's clicks and checks (Win32Posix/ScriptGame.cpp).
struct Shown {
    bool bShared, bSharedClosed;
    int nPage, nPages;
};
Shown GetShown();
// The middle of "personal", "shared", "previous" or "next" on the screen; false when it is not drawn.
bool FindButton(const char * szName, int * pX, int * pY);

} // namespace D2Client::UI::StashPages
