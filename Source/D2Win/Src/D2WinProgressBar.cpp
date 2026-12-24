#include "Source/D2Win/Src/D2WinProgressBar.h"
#include "Source/D2Win/Src/D2WinMain.h"
#include "Source/D2Win/Src/D2WinPalette.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"
#include "Source/D2Win/D2WinProgressBar.h"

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

namespace D2Win::Src::D2WinProgressBar {

BOOL __fastcall FormsFreeD2WinProgressBar(::D2WinProgressBar * pProgressBar) {
    return D2WinMain::FormsFreeControl(&pProgressBar->sControl);
}

BOOL __fastcall Draw(::D2WinProgressBar * pProgressBar) {
    int nXStart;
    uint8_t byColor;
    DWORD dwColor;
    if (pProgressBar->sControl.neD2FormType != FORM_ProgressBar) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x4f);
      exit(-1);
    }

    uint32_t dwState = pProgressBar->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwState && Fog::BitBuffer::gadwBitMasks[0] & dwState) {
      int nYStart;
      byColor = D2WinPalette::GetColorFromCurrentPallete(0xff, 0, 0);
      nYStart = pProgressBar->sControl.dwPosY;
      nXStart = pProgressBar->sControl.dwPosX;
      *(uint8_t*)&dwColor = byColor;
      D2gfx::D2GFX::DrawSolidRectEx(nXStart, nYStart, (int)((float)pProgressBar->sControl.dwSizeX * pProgressBar->fCurrentProgress) + nXStart, pProgressBar->sControl.dwSizeY + nYStart, dwColor, DRAW_SOLID);
      return 1;
    }

    return 0;
}

::D2WinProgressBar * __fastcall D2WinProgressBar(int32_t dwPosX, int32_t dwPosY, int32_t dwSizeX, int32_t dwSizeY) {
    uint32_t dwState;
    ::D2WinProgressBar* pNewBar = D2_NEW_AT(::D2WinProgressBar, ".\\Src\\D2WinProgressBar.cpp", 0x1a);
    memset(pNewBar, 0, sizeof(*pNewBar));
    pNewBar->sControl.neD2FormType = FORM_ProgressBar;
    pNewBar->sControl.dwState |= Fog::BitBuffer::gadwBitMasks[0];
    dwState = pNewBar->sControl.dwState | Fog::BitBuffer::gadwBitMasks[2];
    pNewBar->fCurrentProgress = 0.0;
    pNewBar->sControl.dwState = dwState;
    pNewBar->sControl.pDC6 = 0;
    pNewBar->sControl.dwPosX = dwPosX;
    pNewBar->sControl.dwPosY = dwPosY;
    pNewBar->sControl.dwSizeX = dwSizeX;
    pNewBar->sControl.dwSizeY = dwSizeY;
    pNewBar->sControl.fpDraw = (::Draw)(BOOL (__fastcall *)(::D2WinProgressBar*))D2WinProgressBar::Draw;
    pNewBar->sControl.pNext = 0;
    pNewBar->sControl.fpPush = 0;
    pNewBar->sControl.fpMouse = 0;
    pNewBar->sControl.fpListCheck = 0;
    pNewBar->sControl.fpKey = 0;
    pNewBar->sControl.fpOnPress = 0;
    D2WinMain::FormsAddControlToGlobalList(&pNewBar->sControl);
    return pNewBar;
}

} // namespace D2Win::Src::D2WinProgressBar