#include "Source/D2Win/Src/D2WinAccountList.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2Win/Src/D2WinFont.h"
#include "Source/D2Win/Src/D2WinMain.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Win/D2Win.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2WinAccountList.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_DEFINED_FN_Draw
#define D2_DEFINED_FN_Draw
typedef BOOL (__fastcall *Draw)(D2ControlStrc * pControl);
#endif

namespace D2Win::Src::D2WinAccountList {

// Frees all account list entries. Validates form type FORM_AccountList (8), iterates linked list at field 0x40, frees each 0x34-offset node.
void __fastcall FreeAllEntries(::D2WinAccountList * pAccountList) {
    D2WinAccountListEntry* pNextEntry;
    if (pAccountList->sControl.neD2FormType != FORM_AccountList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5d);
      exit(-1);
    }

    D2WinAccountListEntry* pEntry = pAccountList->pFirstEntry;
    while (pEntry) {
      pNextEntry = pEntry->pNext;
      D2_FREE_AT(pEntry, ".\\Src\\D2WinAccountList.cpp", 99);
      pEntry = pNextEntry;
    }
}

// Adds account name to account list. Allocates 0x38 byte entry, copies account name (max 50 chars), prepends
// to linked list at field 0x10. Validates form type FORM_AccountList (12).
void __fastcall AddAccount(::D2WinAccountList * pAccountList, char * szAccountName) {
    if (pAccountList->sControl.neD2FormType != FORM_AccountList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x72);
      exit(-1);
    }

    D2WinAccountListEntry* _Dest = D2_NEW_AT(D2WinAccountListEntry, ".\\Src\\D2WinAccountList.cpp", 0x77);
    strncpy(_Dest->szAccountName, szAccountName, 0x32);
    _Dest->pNext = pAccountList->pFirstEntry;
    pAccountList->pFirstEntry = _Dest;
}

// Removes account from list by name. Linear search through linked list, strcmp comparison, unlinks and frees
// matching entry. Clears selected account field 0x11 if it was removed. Returns 1 if found, 0 otherwise.
BOOL __fastcall RemoveAccount(::D2WinAccountList * pAccountList, char * szAccountName) {
    uint8_t* pbyEntryChar;
    int nCmpResult;
    uint8_t* pSearchStr;
    D2WinAccountListEntry* pCurEntry;
    if (pAccountList->sControl.neD2FormType != FORM_AccountList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x90);
      exit(-1);
    }

    D2WinAccountListEntry* pNextEntry = pAccountList->pFirstEntry;
    D2WinAccountListEntry* pPrevEntry = 0;
    do {
      pCurEntry = pNextEntry;
      pbyEntryChar = (uint8_t*)pCurEntry;
      pSearchStr = (uint8_t*)szAccountName;
      if (!pCurEntry) {
        return 0;
      }

      nCmpResult = strcmp((char*)pbyEntryChar, (char*)pSearchStr);
      if (!nCmpResult) {
        if (pAccountList->pSelectedEntry == pCurEntry) {
          pAccountList->pSelectedEntry = 0;
        }
        if (pPrevEntry) {
          pPrevEntry->pNext = pCurEntry->pNext;
        } else {
          pAccountList->pFirstEntry = pCurEntry->pNext;
        }

        D2_FREE_AT(pCurEntry, ".\\Src\\D2WinAccountList.cpp", 0xa7);
        return 1;
      }

      pNextEntry = pCurEntry->pNext;
      pPrevEntry = pCurEntry;
    } while (true);
}

BOOL __stdcall Push(D2ControlMsg * pControlMsg) {
    D2WinAccountListEntry* pCurEntry;
    int nEntryIdx;
    ::D2WinAccountList* pAccountList = (::D2WinAccountList*)pControlMsg->pControl;
    if (pAccountList->sControl.neD2FormType != FORM_AccountList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x10d);
      exit(-1);
    }

    uint32_t dwState = pAccountList->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwState && Fog::BitBuffer::gadwBitMasks[0] & dwState) {
      if (!pAccountList->pFirstEntry) {
        return 0;
      }

      int nClickedIdx = (D2WinMain::gptMouse.x - pAccountList->sControl.dwPosX) / 0x78 + (pAccountList->sControl.dwSizeY - pAccountList->sControl.dwPosY + 4 + D2WinMain::gptMouse.y) / 0x14 * 6;
      pCurEntry = pAccountList->pFirstEntry;
      nEntryIdx = 0;
      do {
        if (nEntryIdx == nClickedIdx) {
          pAccountList->pSelectedEntry = pCurEntry;
          return 1;
        }

        pCurEntry = pCurEntry->pNext;
        nEntryIdx++;
      } while (pCurEntry);

      pAccountList->pSelectedEntry = 0;
      return 1;
    }

    return 0;
}

BOOL __fastcall FormsFreeD2WinAccountList(::D2WinAccountList * pAccountList) {
    if (pAccountList->sControl.neD2FormType != FORM_AccountList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x50);
      exit(-1);
    }

    FreeAllEntries(pAccountList);
    return D2WinMain::FormsFreeControl(&pAccountList->sControl);
}

BOOL __fastcall Draw(::D2WinAccountList * pAccountList) {
    if (pAccountList->sControl.neD2FormType != FORM_AccountList) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xd0);
      exit(-1);
    }

    uint32_t dwControlState = pAccountList->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwControlState && Fog::BitBuffer::gadwBitMasks[0] & dwControlState && pAccountList->pFirstEntry) {
      D2WinFont::SetAndReturnLastFont(pAccountList->nFontId);
      uint16_t wszAccountName[256];
      Fog::File::CONTAINER_InitializeBuffer(wszAccountName, 2, 0x100, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      int i = 0;
      int nPosX = pAccountList->sControl.dwPosX;
      D2WinAccountListEntry* pEntry = pAccountList->pFirstEntry;
      int nBaseY = D2WinFont::GetCurrentFontHeight() + (pAccountList->sControl.dwPosY - pAccountList->sControl.dwSizeY);
      for (; pEntry; pEntry = pEntry->pNext, i++) {
        if (i >= pAccountList->nTopIndex && i < pAccountList->nTopIndex + 0x18) {
          int nX = nPosX + i % 6 * 0x78;
          int nY = nBaseY + i / 6 * 0x14;
          D2gfx::D2GFX::DrawSolidRectEx(nX, nY - 0xe, nX + 0x1c, nY, 0x55, DRAW_SOLID);
          D2Lang::Unicode::UNISYS::win2Unicode(wszAccountName, pEntry->szAccountName, _countof(wszAccountName));
          D2WinFont::D2WinFontDrawText(wszAccountName, nX + 0x20, nY, 0, 0);
          if (pEntry == pAccountList->pSelectedEntry) {
            D2gfx::D2GFX::DrawSolidRectEx(nX - 1, nY - 0x10, nX + 0x76, nY + 1, 0xff, DRAW_TRANSPARENT);
          }
        }
      }

      return 1;
    }

    return 0;
}

::D2WinAccountList * __fastcall D2WinAccountList(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, int32_t nUserData, uint32_t * pdwFontData) {
    uint32_t dwControlState;
    ::D2WinAccountList* pNewList = D2_NEW_AT(::D2WinAccountList, ".\\Src\\D2WinAccountList.cpp", 0x24);
    memset(pNewList, 0, sizeof(*pNewList));
    pNewList->sControl.neD2FormType = FORM_AccountList;
    pNewList->sControl.dwState |= Fog::BitBuffer::gadwBitMasks[0];
    dwControlState = pNewList->sControl.dwState | Fog::BitBuffer::gadwBitMasks[2];
    pNewList->nUserData = nUserData;
    pNewList->sControl.dwState = dwControlState;
    pNewList->sControl.dwPosX = nPosX;
    pNewList->sControl.dwPosY = nPosY;
    pNewList->sControl.dwSizeX = nSizeX;
    pNewList->sControl.dwSizeY = nSizeY;
    pNewList->sControl.fpDraw = (::Draw)(BOOL (__fastcall *)(::D2WinAccountList*))D2WinAccountList::Draw;
    pNewList->sControl.fpPush = D2WinAccountList::Push;
    pNewList->sControl.fpMouse = 0;
    pNewList->sControl.fpListCheck = 0;
    pNewList->sControl.fpKey = 0;
    pNewList->sControl.fpOnPress = 0;
    pNewList->pFirstEntry = 0;
    pNewList->pSelectedEntry = 0;
    pNewList->nTopIndex = 0;
    pNewList->sControl.pNext = 0;
    if (pdwFontData) {
      pNewList->nFontId = *pdwFontData;
      pNewList->nFontData1 = pdwFontData[1];
    } else {
      pNewList->nFontId = 1;
      pNewList->nFontData1 = 0;
    }

    D2WinMain::FormsAddControlToGlobalList(&pNewList->sControl);
    return pNewList;
}

} // namespace D2Win::Src::D2WinAccountList