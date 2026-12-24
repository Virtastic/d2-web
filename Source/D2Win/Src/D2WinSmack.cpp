#include "Source/D2Win/Src/D2WinSmack.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Win/Src/D2Comp.h"
#include "Source/D2Win/Src/D2WinMain.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/Src/D2WinSmack.data.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_Draw
#define D2_DEFINED_FN_Draw
typedef BOOL (__fastcall *Draw)(D2ControlStrc * pControl);
#endif

char gpSmackerVideoBuffer[260] = {};
uint8_t gbSmackerVideoFlags = 0;
namespace D2Win::Src::D2WinSmack {
uint32_t gbSmackerKeepTempFile = 0;

// Calculates title prefix index based on character class and gender. Used for cinematics and titles. Class <
// 4 maps to index 0, < 8 to 1, < 12 to 2, else 3. If bIsExpansion non-zero and index > 0, adds 3.
char * __stdcall D2CompGetTitleFromProgress(int nCharClass, int32_t nActsCompleted, int32_t bHardcore, int32_t bIsExpansion) {
    uint32_t nTitleIndex;
    bool bSignedGreaterOrEqual;
    if (bIsExpansion) {
      if (nActsCompleted < 5) {
        nTitleIndex = 0;
        goto lookup_title_prefix;
      }
      if (nActsCompleted < 10) {
        nTitleIndex = 1;
        goto lookup_title_prefix;
      }

      bSignedGreaterOrEqual = 0xf <= nActsCompleted;
      nTitleIndex = bSignedGreaterOrEqual + 2;
    } else {
      if (nActsCompleted < 4) {
        nTitleIndex = 0;
        goto lookup_title_prefix;
      }
      if (nActsCompleted < 8) {
        nTitleIndex = 1;
        goto lookup_title_prefix;
      }

      bSignedGreaterOrEqual = nActsCompleted >= 0xc;
      nTitleIndex = bSignedGreaterOrEqual + 2;
    }

    lookup_title_prefix:
    if (bHardcore && nTitleIndex) {
      nTitleIndex += 3;
    }
    char* pszTitlePrefix = D2Comp::GetTitlePrefix(nCharClass, nTitleIndex, bIsExpansion);
    return pszTitlePrefix;
}

// Loads and decodes Smacker video file into D2WinSmack control. Copies file path to field 0x40, closes
// previous smacker context, decodes new smacker to field 0x140. Stores path in global gpSmackerVideoBuffer
// and flags in gbSmackerVideoFlags.
BOOL __stdcall LoadAndDecodeSmacker(::D2WinSmack * pSmack, char * szFilePath, int32_t nFlags) {
    if (pSmack->sControl.neD2FormType != FORM_Smack) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x53);
      exit(-1);
    }

    strncpy(pSmack->szFilePath, szFilePath, sizeof(pSmack->szFilePath));
    D2gfx::D2GFX::CloseSmacker(&pSmack->sSmackerCtx);
    D2gfx::D2GFX::DecodeSmacker(pSmack->szFilePath, &pSmack->sSmackerCtx, nFlags);
    strncpy(gpSmackerVideoBuffer, szFilePath, sizeof(gpSmackerVideoBuffer));
    gbSmackerVideoFlags = (uint8_t)nFlags;
    return 1;
}

// Closes smacker context and optionally deletes temporary file. Checks form type is FORM_Smack (9), closes
// smacker context at pContext field, deletes file at field 0x40 if gbSmackerKeepTempFile is zero.
BOOL __stdcall CloseAndDeleteFile(::D2WinSmack * pSmack) {
    if (pSmack->sControl.neD2FormType != FORM_Smack) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x66);
      exit(-1);
    }

    D2gfx::D2GFX::CloseSmacker(&pSmack->sSmackerCtx);
    if (!gbSmackerKeepTempFile) {
      DeleteFileA(pSmack->szFilePath);
    }

    return 1;
}

// Sets the smacker control's position: nPosX/nPosY go to the control header's dwPosX/dwPosY and
// to the smacker frame's draw position. The size is not touched. Validates form type is
// FORM_Smack.
BOOL __stdcall SetPosition(::D2WinSmack * pSmack, int32_t nPosX, int32_t nPosY) {
    if (pSmack->sControl.neD2FormType != FORM_Smack) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7b);
      exit(-1);
    }

    pSmack->sControl.dwPosX = nPosX;
    pSmack->sControl.dwPosY = nPosY;
    pSmack->sSmackerCtx.nX = nPosX;
    pSmack->sSmackerCtx.nY = nPosY;
    return 1;
}

BOOL __fastcall FormsFreeD2WinSmack(::D2WinSmack * pSmack) {
    if (pSmack->sControl.neD2FormType != FORM_Smack) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8c);
      exit(-1);
    }

    CloseAndDeleteFile(pSmack);
    return D2WinMain::FormsFreeControl(&pSmack->sControl);
}

BOOL __fastcall Draw(::D2WinSmack * pSmack) {
    if (pSmack->sControl.neD2FormType != FORM_Smack) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xa4);
      exit(-1);
    }

    uint32_t dwState = pSmack->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwState && Fog::BitBuffer::gadwBitMasks[0] & dwState) {
      if (gbSmackerKeepTempFile) {
        if (gpSmackerVideoBuffer[0] != '\0') {
          LoadAndDecodeSmacker(pSmack, gpSmackerVideoBuffer, (uint32_t)gbSmackerVideoFlags);
        }

        gbSmackerKeepTempFile = 0;
      }

      D2gfx::D2GFX::PlayerSmacker(&pSmack->sSmackerCtx);
      return 1;
    }

    return 0;
}

BOOL __stdcall Push(D2ControlMsg * pControlMsg) {
    BOOL bOnPressResult;
    ::D2WinSmack* pSmack = (::D2WinSmack*)pControlMsg->pControl;
    if (pSmack->sControl.neD2FormType != FORM_Smack) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xc0);
      exit(-1);
    }

    uint32_t dwState = pSmack->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwState && Fog::BitBuffer::gadwBitMasks[0] & dwState) {
      OnPress pfnOnPress;
      pfnOnPress = pSmack->sControl.fpOnPress;
      if (pfnOnPress) {
        bOnPressResult = (*pfnOnPress)(pControlMsg);
        return bOnPressResult;
      }
    }

    return 0;
}

::D2WinSmack * __fastcall D2WinSmack(int32_t nPosX, int32_t nPosY, int32_t nWidth, int32_t nHeight, OnPress pfnOnPress) {
    ::D2WinSmack* pSmack = D2_NEW_AT(::D2WinSmack, ".\\Src\\D2WinSmack.cpp", 0x23);
    memset(pSmack, 0, sizeof(*pSmack));
    pSmack->sControl.neD2FormType = FORM_Smack;
    pSmack->sControl.dwState |= Fog::BitBuffer::gadwBitMasks[0];
    pSmack->sControl.dwState |= Fog::BitBuffer::gadwBitMasks[2];
    pSmack->sControl.dwSizeX = nWidth;
    pSmack->sControl.pNext = 0;
    pSmack->sControl.fpMouse = 0;
    pSmack->sControl.fpListCheck = 0;
    pSmack->sControl.fpKey = 0;
    pSmack->sControl.dwPosX = nPosX;
    pSmack->sControl.dwPosY = nPosY;
    pSmack->sControl.dwSizeY = nHeight;
    pSmack->sControl.fpOnPress = pfnOnPress;
    pSmack->sControl.fpDraw = (::Draw)(BOOL (__fastcall *)(::D2WinSmack*))D2WinSmack::Draw;
    pSmack->sControl.fpPush = D2WinSmack::Push;
    pSmack->szFilePath[0] = '\0';
    memset(&pSmack->sSmackerCtx, 0, offsetof(D2SmackerContextStrc, nX));
    pSmack->sSmackerCtx.nX = (nWidth - 0x1d4) / 2 + nPosX;
    pSmack->sSmackerCtx.nY = (nHeight - 0x3c) / 2 + nPosY;
    D2WinMain::FormsAddControlToGlobalList(&pSmack->sControl);
    return pSmack;
}

} // namespace D2Win::Src::D2WinSmack