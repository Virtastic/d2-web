#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2WinAccountList;

#ifndef D2_DEFINED_D2WinAccountListEntry
#define D2_DEFINED_D2WinAccountListEntry
struct D2WinAccountListEntry {
    char szAccountName[52]; // strncpy 0x32 chars (AddAccount)
    struct D2WinAccountListEntry * pNext; // next entry, new entries are pushed at the head
};

#endif // D2_DEFINED_D2WinAccountListEntry
namespace D2Win::Src::D2WinAccountList {

BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __fastcall Draw(::D2WinAccountList * pAccountList);
::D2WinAccountList * __fastcall D2WinAccountList(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, int32_t nUserData, uint32_t * pdwFontData);
// Frees all account list entries. Validates form type FORM_AccountList (8), iterates linked list at field 0x40, frees each 0x34-offset node.
void __fastcall FreeAllEntries(::D2WinAccountList * pAccountList);
void __fastcall AddAccount(::D2WinAccountList * pAccountList, char * szAccountName);
BOOL __fastcall RemoveAccount(::D2WinAccountList * pAccountList, char * szAccountName);
BOOL __fastcall FormsFreeD2WinAccountList(::D2WinAccountList * pAccountList);

} // namespace D2Win::Src::D2WinAccountList