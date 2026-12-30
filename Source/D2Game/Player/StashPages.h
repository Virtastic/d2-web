#pragma once

// More pages for the stash: a character's own and the ones its owner's characters share. An addition; the
// original game has the one page. Off unless the host (od2_server_config.stash_pages) or, in single
// player, D2_STASH turns it on, and then for expansion characters only.
//
// The stash of the inventory (page INVPAGE_STASH) shows one page. The others are kept as they are stored,
// as item lists: changing the page writes the shown one down, takes its items out of the game and reads
// the other. A character's first page is the original stash and stays in its .d2s whichever page is shown.

#include <stdint.h>

#include <vector>

struct D2ClientStrc;
struct D2UnitStrc;
struct SGAMEDATA;

namespace D2Game::PLAYER::StashPages {

// The buttons (client to server, packet 0x4F) and the answer (server to client, packet 0x5A).
enum eButton : uint16_t {
    BUTTON_PREVIOUS = 0x40,
    BUTTON_NEXT = 0x41,
    BUTTON_FIRST = 0x42,
    BUTTON_LAST = 0x43,
    BUTTON_OTHER = 0x44,  // between the character's own pages and the shared ones
    BUTTON_MOVE = 0x45,   // the item of the packet's value, between inventory and stash
};
constexpr uint8_t MESSAGE_PAGE = 0x40;      // value: page | pages << 16; colour: the flags below
constexpr uint8_t PAGE_SHARED = 1;          // the page shown is a shared one
constexpr uint8_t PAGE_SHARED_CLOSED = 2;   // the shared pages cannot be opened (another character has them)

inline bool IsButton(uint16_t nButton) { return nButton >= BUTTON_PREVIOUS && nButton <= BUTTON_MOVE; }

// Lying in the stash. The page alone does not say it: a worn item may still have the one it came from.
bool InStash(D2UnitStrc * pItem);

// What the server's host sets. Pages a book has beyond the limit stay and can be emptied.
void Configure(bool bOn, int nOwnMax, int nSharedMax);
bool On();

// The files of a character about to be loaded, from the host: before the engine loads its .d2s. Without
// bShared the shared pages stay closed for it.
void Deliver(const char * szCharName, const uint8_t * pOwn, size_t nOwn, const uint8_t * pShared, size_t nShared, bool bShared);
#if D2_TARGET_SERVER
// Drops what was delivered and never loaded.
void Forget(const char * szCharName);
#endif

void OnPlayerLoaded(SGAMEDATA * pGame, D2ClientStrc * pClient, D2UnitStrc * pUnit);
void OnClientRemoved(D2ClientStrc * pClient);

void OnStashOpened(SGAMEDATA * pGame, D2UnitStrc * pUnit);
// False when the button is none of ours or the player has no pages.
bool OnButton(SGAMEDATA * pGame, D2UnitStrc * pUnit, uint16_t nButton, uint32_t nValue);
// Shows the character's first page again: before anything that keeps or restores the whole inventory.
void ShowFirstPage(SGAMEDATA * pGame, D2UnitStrc * pUnit);

// While another page is shown, the first page's list, which the .d2s gets in place of the items in the
// stash; else null.
const std::vector<uint8_t> * FirstPageForSave(D2UnitStrc * pUnit);

// The files as they have to be stored together with the .d2s made in the same moment.
struct Files {
    bool bOwn = false, bShared = false;  // whether there is such a file to store
    std::vector<uint8_t> aOwn, aShared;
};
bool HasPages(D2UnitStrc * pUnit);
// False when they cannot be made: then the .d2s must not be stored either.
bool FilesForSave(SGAMEDATA * pGame, D2UnitStrc * pUnit, Files & files);
// Whether they differ from the ones last kept (or loaded).
bool Changed(D2UnitStrc * pUnit, const Files & files);
void Kept(D2UnitStrc * pUnit, const Files & files);
// The files that go with the .d2s the engine hands to the realm just now; null outside of that.
extern const Files * gpFilesBeingSaved;

// Single player: stores the .d2s and the files beside it that changed, all or none. False when only the
// .d2s is to be written, which is then the caller's to do.
bool SaveWithCharacter(SGAMEDATA * pGame, D2UnitStrc * pUnit, const char * szCharName, const uint8_t * pSave, size_t nSave);

} // namespace D2Game::PLAYER::StashPages
