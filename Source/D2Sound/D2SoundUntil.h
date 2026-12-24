#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SoundListNodeStrc;

struct VS_FIXEDFILEINFO {
    DWORD dwSignature;
    DWORD dwStrucVersion;
    DWORD dwFileVersionMS;
    DWORD dwFileVersionLS;
    DWORD dwProductVersionMS;
    DWORD dwProductVersionLS;
    DWORD dwFileFlagsMask;
    DWORD dwFileFlags;
    DWORD dwFileOS;
    DWORD dwFileType;
    DWORD dwFileSubtype;
    DWORD dwFileDateMS;
    DWORD dwFileDateLS;
};

namespace D2Sound::D2SoundUntil {

void __fastcall D2SoundSmpAlloc(void * pListHead, intptr_t pItem);
void __fastcall D2SoundSmpFree(struct D2SoundListNodeStrc * * ppListHead, intptr_t nSearchValue);
BOOL __fastcall FindInLinkedList(struct D2SoundListNodeStrc * pNode, intptr_t nSearchValue);
void __fastcall FreeLinkedList(struct D2SoundListNodeStrc * * ppListHead);
void __fastcall AppendToLinkedList(struct D2SoundListNodeStrc * * ppListHead, intptr_t dwNodeValue);

} // namespace D2Sound::D2SoundUntil