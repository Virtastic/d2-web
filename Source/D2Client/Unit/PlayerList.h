#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PlayerListStrc;

#ifndef D2_DEFINED_D2PlayerListSubStrc
#define D2_DEFINED_D2PlayerListSubStrc
struct D2PlayerListSubStrc {
    int32_t nRosterGUID;
    int32_t nFlags;
    struct D2PlayerListSubStrc * pNext;
};

#endif // D2_DEFINED_D2PlayerListSubStrc
namespace D2Client::UNIT::PlayerList {

// Allocates and zero-initialises a
// D2PlayerListStrc from client memory (PlayerList.cpp heap). Sets pEntry to NULL. Halts with an unrecoverable
// error if allocation fails. Returns the new list head.
struct D2PlayerListStrc * __stdcall AllocPlayerList();
void __fastcall FreePlayerList(struct D2PlayerListStrc * pPlayerList);
void __fastcall AllocPlayerListSub(int32_t nUnitGUID, int32_t nRosterGUID);
void __fastcall SetUnsetFlags(int32_t nUnitGUID, int32_t nRosterGUID, uint32_t nFlag, BOOL bSetUnset);
uint32_t __fastcall GetFlag(int32_t nUnitGUID, int32_t nRosterGUID, uint32_t nFlag);
void __fastcall SetFlag(int32_t nUnitGUID, int32_t nRosterGUID, uint32_t nFlag);

} // namespace D2Client::UNIT::PlayerList