#include "Source/D2Win/Src/D2WinMain.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Client/D2ControlStrc.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Sound/D2Sound.h"
#include "Source/D2Win/D2WinAnimImage.h"
#include "Source/D2Win/Forms.h"
#include "Source/D2Win/Src/D2Comp.h"
#include "Source/D2Win/Src/D2WinAccountList.h"
#include "Source/D2Win/Src/D2WinButton.h"
#include "Source/D2Win/Src/D2WinEditBox.h"
#include "Source/D2Win/Src/D2WinFont.h"
#include "Source/D2Win/Src/D2WinImage.h"
#include "Source/D2Win/Src/D2WinList.h"
#include "Source/D2Win/Src/D2WinPalette.h"
#include "Source/D2Win/Src/D2WinPopup.h"
#include "Source/D2Win/Src/D2WinProgressBar.h"
#include "Source/D2Win/Src/D2WinScrollbar.h"
#include "Source/D2Win/Src/D2WinSmack.h"
#include "Source/D2Win/Src/D2WinTextBox.h"
#include "Source/D2Win/Src/D2WinTimer.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Win/D2Win.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2GFX.data.h"
#include "Source/D2Win/D2WinAccountList.h"
#include "Source/D2Win/D2WinEditBox.h"
#include "Source/D2Win/D2WinImageEx.h"
#include "Source/D2Win/D2WinList.h"
#include "Source/D2Win/D2WinPopup.h"
#include "Source/D2Win/D2WinProgressBar.h"
#include "Source/D2Win/D2WinScrollbar.h"
#include "Source/D2Win/D2WinTimer.h"
#include "Source/D2Win/Src/D2WinMain.data.h"
#include "Source/Win32Posix/WebHost.h"
#include "Source/Win32Posix/WideScreen.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif
#ifndef D2_DEFINED_FN_fpD2WinEditBoxSubmit
#define D2_DEFINED_FN_fpD2WinEditBoxSubmit
typedef void (__stdcall *fpD2WinEditBoxSubmit)(uint16_t * wszText);
#endif
#ifndef D2_DEFINED_FN_fpD2WinAnimImageNotify
#define D2_DEFINED_FN_fpD2WinAnimImageNotify
typedef void (__stdcall *fpD2WinAnimImageNotify)(void * pNotify);
#endif
#ifndef D2_DEFINED_FN_pfnFramePump
#define D2_DEFINED_FN_pfnFramePump
typedef int (__stdcall *pfnFramePump)(int nFrameIndex);
#endif

static uint32_t gbCursorVisible = 0x1;
static uint32_t gbWindowIsActive = 0x1;
D2WinWndHandlerStrc gaUIWindowHandlers[33] = {
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x200,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::MouseCaptureMousePosition
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0xa0,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::HandleCursorHide
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x2a3,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::HandleMouseLeave
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x201,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormMouseHandler
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x202,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormMouseHandler
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x204,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormMouseHandler
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x205,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormMouseHandler
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x102,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x8,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x25,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x27,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x24,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x23,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x2e,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x26,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x28,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x21,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x22,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0xd,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x52,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x4e,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x48,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x1b,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormEscapeKey
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x9,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x20,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x11,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputCtrlKeyDown
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x70,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormKeyDownHandler
    },
    {
        /* .nType = */ 0x3,
        /* .nMessage = */ 0x4d,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::ToggleMusicOptions
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x1c,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::HandleActivation
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x112,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::HandleSystemCommand
    },
    {
        /* .nType = */ 0x2,
        /* .nMessage = */ 0x2c,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::TakeScreenshotMsgHandler
    },
    {
        /* .nType = */ 0x2,
        /* .nMessage = */ 0x11,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputCtrlKeyUp
    },
    {
        /* .nType = */ 0x0,
        /* .nMessage = */ 0x20a,
        /* .pfnCallback = */ &D2Win::Src::D2WinMain::InputFormMouseWheel
    }
};
static uint32_t gbMessageLoopActive = 0x1;
static DC6 * gpCursorDC6 = 0;
static uint32_t gbMouseButtonDown = 0;
static uint32_t gbCtrlKeyDown = 0;
uint32_t gnInitialFormState = 0;
pfnVoidNoArgCallback gpfnExitCallback = (pfnVoidNoArgCallback)0;
static uint32_t gbMouseInWindow = 0;
static uint32_t ghwndMsgHook = 0;
static unsigned int gdwLastScreenshotTick = {};

namespace D2Win::Src::D2WinMain {

// Sets gnWindowInitState background DC6 pointer, returns 1
BOOL __stdcall SetBackgroundDC6(DC6 * pBackgroundDC6) {
    gpOutOfGameBackgroundDC6 = pBackgroundDC6;
    return 1;
}

// Sets gpCursorDC6 cursor DC6 pointer, returns 1
BOOL __stdcall SetCursorDC6(DC6 * pCursorDC6) {
    gpCursorDC6 = pCursorDC6;
    return 1;
}

// Sets gpfnExitCallback exit callback function pointer
void __stdcall SetExitCallback(pfnVoidNoArgCallback pfnExitCallback) {
    gpfnExitCallback = pfnExitCallback;
}

// Clears gbMessageLoopActive message loop flag to 0, returns 1
BOOL __stdcall ClearMessageLoopFlag() {
    gbMessageLoopActive = 0;
    return 1;
}

// Sets control field at offset +4 to specified value, returns 1
BOOL __stdcall SetControlField4(D2ControlStrc * pControl, DC6 * dwValue) {
    pControl->pDC6 = dwValue;
    return 1;
}

// Sets pFormSecond to the specified control, defocusing previous control if different
BOOL __stdcall SetFocusedControl(D2ControlStrc * pControl) {
    if (pFormSecond) {
      if (pControl != pFormSecond) {
        D2WinEditBox::ClearSelection((::D2WinEditBox*)pFormSecond);
      }

      pFormSecond = pControl;
      return 1;
    }

    pFormSecond = pControl;
    return 1;
}

::D2WinEditBox * __stdcall FormsGetFormTextAndEditBox() {
    return pFormTextAndEditBox;
}

BOOL __stdcall FormsAddControlToGlobalList(D2ControlStrc * pControl) {
    if (!pFormsList) {
      pFormsList = pControl;
      return 1;
    }

    D2ControlStrc* pTail = pFormsList;
    while (pTail->pNext) {
      pTail = pTail->pNext;
    }

    pTail->pNext = pControl;
    return 1;
}

BOOL __fastcall FormsAppendFormToDestroyQueue(D2ControlStrc * pControl) {
    pControl->pNext = 0;
    if (!pFormUnknown) {
      pFormUnknown = pControl;
    } else {
      D2ControlStrc* pTail = pFormUnknown;
      while (pTail->pNext) {
        pTail = pTail->pNext;
      }

      pTail->pNext = pControl;
    }

    return 1;
}

BOOL __stdcall FreeLeadingFormControls()
{
    if (D2WinButton::gnFormControlCount > 0) {
      return 1;
    }

    while (pFormUnknown && !(pFormUnknown->dwState & Fog::BitBuffer::gadwBitMasks[0])) {
      D2ControlStrc* pNext = pFormUnknown->pNext;
      D2_FREE_AT(pFormUnknown, ".\\Src\\D2WinMain.cpp", 0x25a);
      pFormUnknown = pNext;
    }

    while (pFormUnknown && !(pFormUnknown->dwState & Fog::BitBuffer::gadwBitMasks[1])) {
      D2ControlStrc* pNext = pFormUnknown->pNext;
      D2_FREE_AT(pFormUnknown, ".\\Src\\D2WinMain.cpp", 0x263);
      pFormUnknown = pNext;
    }

    return 1;
}

BOOL __stdcall FormsFreeControl(D2ControlStrc * pControl) {
    if (pFormTextAndEditBox == (::D2WinEditBox*)pControl) {
      pFormTextAndEditBox = 0;
    }
    if (pFormSecond == pControl) {
      pFormSecond = 0;
    }
    if (pFormImage == pControl) {
      pFormImage = 0;
      gnInitialFormState = 0;
    }
    if (gpEscapeButton == pControl) {
      gpEscapeButton = 0;
    }
    D2ControlStrc* pPrev = pFormsList;
    if (!pPrev) {
      return 0;
    }
    if (pPrev == pControl) {
      pFormsList = pControl->pNext;
      FormsAppendFormToDestroyQueue(pControl);
      return 1;
    }

    for (D2ControlStrc* pCurrent = pPrev->pNext; pCurrent; pCurrent = pCurrent->pNext) {
      if (pCurrent == pControl) {
        pPrev->pNext = pCurrent->pNext;
        FormsAppendFormToDestroyQueue(pControl);
        return 1;
      }

      pPrev = pCurrent;
    }

    return 1;
}

D2ControlStrc * __stdcall FormsCreateAnyForm(FORMS_PredefinedFormStrc * pForm) {
    void* pTextBox;
    void* pEditBox;
    void* pImage;
    void* pAnimImage;
    void* pImageEx;
    void* pScrollbar;
    void* pButton;
    void* pList;
    void* pTimer;
    void* pSmack;
    ::D2WinProgressBar* pProgressBar;
    void* pAccountList;
    DC6* pBackgroundDC6 = pForm->pDC6 ? *pForm->pDC6 : 0;
    switch (pForm->neD2FormType) {
      case FORM_TextBox:
        pTextBox = D2WinTextBox::D2WinTextBox(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pForm->nExtraParam, pForm->nLabelAsLocaleStringId, pBackgroundDC6, pForm->fpOnPressCallback, pForm->nFlagsOrType, (int*)pForm->pFontOrCallback, (int*)pForm->pTypeData);
      return (D2ControlStrc*)pTextBox;
      case FORM_EditBox:
        pEditBox = D2WinEditBox::D2WinEditBox(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pForm->nExtraParam, pForm->nLabelAsLocaleStringId, pBackgroundDC6, (fpD2WinEditBoxSubmit)pForm->pTypeData, pForm->fpOnPressCallback, pForm->nFlagsOrType, (uint32_t*)pForm->pFontOrCallback);
      return (D2ControlStrc*)pEditBox;
      case FORM_Image:
        pImage = D2WinImage::D2WinImage(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pBackgroundDC6, pForm->fpOnPressCallback, (D2WinImageHitArea*)pForm->pTypeData, (::Key)pForm->pFontOrCallback);
      return (D2ControlStrc*)pImage;
      case FORM_AnimImage:
        pAnimImage = D2WinAnimImage(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pBackgroundDC6, pForm->nExtraParam, pForm->fpOnPressCallback, (FORMS_AnimFrameStrc*)pForm->pTypeData, pForm->nLabelAsLocaleStringId, (fpD2WinAnimImageNotify)pForm->pFontOrCallback);
      return (D2ControlStrc*)pAnimImage;
      case FORM_ImageEx:
        pImageEx = D2WinImage::CreateImageEx(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pBackgroundDC6, pForm->nExtraParam, pForm->nLabelAsLocaleStringId);
      return (D2ControlStrc*)pImageEx;
      case FORM_Scrollbar:
        pScrollbar = D2WinScrollbar::D2WinScrollbar(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pBackgroundDC6, pForm->fpOnPressCallback);
      return (D2ControlStrc*)pScrollbar;
      case FORM_Button:
        pButton = D2WinButton::D2WinButton(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pBackgroundDC6, pForm->fpOnPressCallback, pForm->nExtraParam, (int32_t)(intptr_t)pForm->pTypeData, pForm->nFlagsOrType, pForm->nLabelAsLocaleStringId, (::Mouse)pForm->pFontOrCallback);
      return (D2ControlStrc*)pButton;
      case FORM_List:
        pList = D2WinList::D2WinList(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], (int*)pForm->pTypeData, (int*)pForm->pFontOrCallback);
      return (D2ControlStrc*)pList;
      case FORM_Timer:
        pTimer = D2WinTimer::D2WinTimer(pForm->aParams[0], pForm->fpOnPressCallback);
      return (D2ControlStrc*)pTimer;
      case FORM_Smack:
        pSmack = D2WinSmack::D2WinSmack(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pForm->fpOnPressCallback);
      return (D2ControlStrc*)pSmack;
      case FORM_ProgressBar:
        pProgressBar = D2WinProgressBar::D2WinProgressBar(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3]);
      return &pProgressBar->sControl;
      case FORM_AccountList:
        pAccountList = D2WinAccountList::D2WinAccountList(pForm->aParams[0], pForm->aParams[1], pForm->aParams[2], pForm->aParams[3], pForm->nFlagsOrType, (uint32_t*)pForm->pFontOrCallback);
      return (D2ControlStrc*)pAccountList;
    }

    return nullptr;
}

BOOL __stdcall FormsFreeAnyForm(D2ControlStrc * * pForm) {
    if (!pForm) {
      return FALSE;
    }

    D2ControlStrc* pControl = *pForm;
    if (!pControl) {
      return FALSE;
    }

    BOOL bResult;
    switch (pControl->neD2FormType) {
      case FORM_TextBox:
        bResult = D2WinTextBox::FormsFreeD2WinTextBox((::D2WinTextBox*)pControl);
        *pForm = 0;
        break;
      case FORM_EditBox:
        bResult = D2WinEditBox::FormsFreeD2WinEditBox((::D2WinEditBox*)pControl);
        *pForm = 0;
        break;
      case FORM_Image:
        bResult = D2WinImage::FormsFreeD2WinImage((::D2WinImage*)pControl);
        *pForm = 0;
        break;
      case FORM_ImageEx:
        bResult = D2WinImage::FormsFreeD2WinImageEx((D2WinImageEx*)pControl);
        *pForm = 0;
        break;
      case FORM_AnimImage:
        bResult = FormsFreeD2WinAnimImage((::D2WinAnimImage*)pControl);
        *pForm = 0;
        break;
      case FORM_Scrollbar:
        bResult = D2WinScrollbar::FormsFreeD2WinScrollbar((::D2WinScrollbar*)pControl);
        *pForm = 0;
        break;
      case FORM_Button:
        bResult = D2WinButton::FormsFreeD2WinButton((::D2WinButton*)pControl);
        *pForm = 0;
        break;
      case FORM_List:
        bResult = D2WinList::FormsFreeD2WinList((::D2WinList*)pControl);
        *pForm = 0;
        break;
      case FORM_Timer:
        bResult = D2WinTimer::FormsFreeD2WinTimer((::D2WinTimer*)pControl);
        *pForm = 0;
        break;
      case FORM_Smack:
        bResult = D2WinSmack::FormsFreeD2WinSmack((::D2WinSmack*)pControl);
        *pForm = 0;
        break;
      case FORM_ProgressBar:
        bResult = D2WinProgressBar::FormsFreeD2WinProgressBar((::D2WinProgressBar*)pControl);
        *pForm = 0;
        break;
      case FORM_AccountList:
        bResult = D2WinAccountList::FormsFreeD2WinAccountList((::D2WinAccountList*)pControl);
        *pForm = 0;
        break;
      default:
        bResult = FALSE;
        *pForm = 0;
        break;
    }

    return bResult;
}

// Sets or clears bit 0 of control flags (offset +8), controlling visibility/enabled state
void __fastcall SetControlVisible(D2ControlStrc * pControl, BOOL bVisible) {
    if (!pControl) {
      return;
    }
    if (bVisible) {
      pControl->dwState |= Fog::BitBuffer::gadwBitMasks[0];
      return;
    }

    pControl->dwState &= Fog::BitBuffer::gadwInvBitMasks[0];
}

// Returns bit 0 of control flags (offset +8), checking visibility/enabled state. Halts on null pointer.
BOOL __fastcall GetControlVisible(D2ControlStrc * pControl) {
    if (!pControl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x33f);
      exit(-1);
    }

    return pControl->dwState & Fog::BitBuffer::gadwBitMasks[0];
}

// Sets (bActive != 0) or clears bit 2 (gadwBitMasks[2] = 4) of pControl->dwState; halts on NULL. Every
// control constructor sets this bit and every control Draw/Push/Key/Mouse handler skips the control while it
// is clear, so it is the active flag (drawn and takes input), not a disabled flag.
void __fastcall SetControlActive(D2ControlStrc * pControl, BOOL bActive) {
    if (!pControl) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x34c);
      exit(-1);
    }
    if (bActive) {
      pControl->dwState |= Fog::BitBuffer::gadwBitMasks[2];
      return;
    }

    pControl->dwState &= Fog::BitBuffer::gadwInvBitMasks[2];
}

// Tests if the current mouse position (gptMouse) is inside the specified RECT using PtInRect
BOOL __stdcall TestMouseInRect(RECT * pRect) {
    return PtInRect(pRect, gptMouse);
}

void __stdcall DrawCursorOOG() {

    D2GfxDataStrc sGfxData;
    DC6* pDC6 = gpCursorDC6; // generated form, kept as emitted
    if (!(gpCursorDC6 && gbCursorVisible)) {
      return;
    }

    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.nFrameNumber = D2GFX::gnCursorDC6FrameNumber;
    sGfxData.pDC6 = pDC6;
    sGfxData.nDirection = 0;
    D2gfx::D2GFX::DrawImage(&sGfxData, gptMouse.x <= 0 ? 0 : gptMouse.x, (gptMouse.y <= 0 ? 0 : gptMouse.y) - 1, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawUISprites() {
    D2CharSelCompStrc* pCompositeUnit;
    D2CharSelCompStrc* pCompUnit;
    for (pCompositeUnit = D2Comp::GetCompositeUnitListHead(); pCompositeUnit; pCompositeUnit = D2Comp::GetNextCompositeUnit(pCompositeUnit)) {
      D2Comp::DrawUnitShadow(pCompositeUnit);
    }

    for (pCompUnit = D2Comp::GetCompositeUnitListHead(); pCompUnit; pCompUnit = D2Comp::GetNextCompositeUnit(pCompUnit)) {
      D2Comp::DrawCompositeUnit(pCompUnit, -1);
    }

    for (pCompUnit = D2Comp::GetCompositeUnitListHead(); pCompUnit; pCompUnit = D2Comp::GetNextCompositeUnit(pCompUnit)) {
      D2Comp::DrawUnitNameAndTitle(pCompUnit);
      D2Comp::DrawOOGChannelPlayers(pCompUnit);
    }
}

void __stdcall RendererDrawOutOfGameScene() {
    int nPosition;
    D2GfxDataStrc sGfxData;
    int32_t nScreenWidth;
    int nScreenHeight;
    D2ControlStrc* pForm;
    if (D2gfx::D2GFX::EndCutSceneReturnSceneState()) {
      return;
    }

    for (pForm = pFormsList; pForm; pForm = pForm->pNext) {
      if (pForm->fpDrawEx) {
        pForm->fpDrawEx(pForm);
      }
    }

    if (D2GFX::pWndProcB) {
      return;
    }

    D2gfx::D2GFX::GetScreenSize(&nScreenWidth, &nScreenHeight);
    if (D2gfx::D2GFX::BeginScene(0, 0, 0, 0)) {
      int nPositionX;
      D2gfx::D2GFX::ClearScreen(0);
      if (gpOutOfGameBackgroundDC6) {
        memset(&sGfxData, 0, sizeof(sGfxData));
        sGfxData.pDC6 = gpOutOfGameBackgroundDC6;
        sGfxData.nDirection = 0;
        sGfxData.nFrameNumber = 0;
        nPosition = 0x100;
        do {
          nPositionX = 0;
          do {
            D2gfx::D2GFX::DrawImage(&sGfxData, nPositionX, nPosition, -1, DRAW_SOLID, nullptr);
            sGfxData.nFrameNumber++;
            nPositionX += 0x100;
          } while (nPositionX < 0x400);

          nPosition += 0x100;
        } while (nPosition < 0x300);

        nPosition = 0;
        do {
          D2gfx::D2GFX::DrawImage(&sGfxData, nPosition, nScreenHeight - 1, -1, DRAW_SOLID, nullptr);
          sGfxData.nFrameNumber++;
          nPosition += 0x100;
        } while (nPosition < 0x400);
      }

      for (pForm = pFormsList; pForm; pForm = pForm->pNext) {
        if (pForm->fpDraw && !(pForm->dwState & Fog::BitBuffer::gadwBitMasks[3])) {
          pForm->fpDraw(pForm);
        }
      }

      DrawUISprites();
      if (gnInitialFormState) {
        D2gfx::D2GFX::DrawSolidRectAlpha(0, 0, nScreenWidth, nScreenHeight, 0, 0x7f);
      }

      for (pForm = pFormsList; pForm; pForm = pForm->pNext) {
        if (pForm->fpDraw && pForm->dwState & Fog::BitBuffer::gadwBitMasks[3]) {
          pForm->fpDraw(pForm);
        }
      }

      DrawCursorOOG();
      D2gfx::D2GFX::EndScene();
    }

    FreeLeadingFormControls();
}

LRESULT __stdcall WndProc(HWND hWnd, uint32_t uMsg, WPARAM nWParam, LPARAM lParam) {
    LRESULT lResult;
    if (!D2GFX::gbGfxWindowCreated) {
      return 0;
    }
    if (D2GFX::pWndProcB) {
      lResult = (*D2GFX::pWndProcB)(hWnd, uMsg, nWParam, lParam);
      return lResult;
    }

    BOOL bHandled = 0;
    LRESULT lReturnValue = 0;
    if (uMsg == 0x10) {
      ghwndMsgHook = 1;
      PostQuitMessage(0);
      return 0;
    }

    BOOL bDispatched = Storm::WindowHandle::SMsgDispatchMessage(hWnd, uMsg, nWParam, lParam, &bHandled, &lReturnValue);
    if (bDispatched && bHandled) {
      return lReturnValue;
    }

    lResult = DefWindowProcA(hWnd, uMsg, nWParam, lParam);
    return lResult;
}

void __stdcall InputFormKeyHandler(D2UIMouseMsgStrc * pMsg) {
    WPARAM nKey = pMsg->nWParam;
    if (pFormTextAndEditBox) {
      BOOL bInForm = 1;
      if (pFormImage) {
        bInForm = 0;
        for (::D2WinEditBox* pEditBoxScan = (::D2WinEditBox*)pFormImage; pEditBoxScan; pEditBoxScan = (::D2WinEditBox*)pEditBoxScan->sControl.pNext) {
          if (pEditBoxScan == pFormTextAndEditBox) {
            bInForm = 1;
            break;
          }
        }
      }
      if (bInForm && D2WinEditBox::HandleKeyPress(pFormTextAndEditBox, (uint8_t)nKey)) {
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }
    }

    D2ControlStrc* pControl = pFormImage;
    if (!pControl) {
      pControl = pFormsList;
    }
    for (; pControl; pControl = pControl->pNext) {
      if (pControl->fpListCheck) {
        pMsg->hWnd = (HWND)pControl;
        D2WinButton::gnFormControlCount++;
        BOOL bCallbackResult = pControl->fpListCheck((D2ControlMsg*)pMsg);
        D2WinButton::gnFormControlCount--;
        if (bCallbackResult) {
          break;
        }
      }
    }

    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputFormKeyDownHandler(D2UIMouseMsgStrc * pMsg) {
    WPARAM nKey = pMsg->nWParam;
    if (pFormTextAndEditBox) {
      BOOL bInForm = 1;
      if (pFormImage) {
        bInForm = 0;
        for (::D2WinEditBox* pEditBoxScan = (::D2WinEditBox*)pFormImage; pEditBoxScan; pEditBoxScan = (::D2WinEditBox*)pEditBoxScan->sControl.pNext) {
          if (pEditBoxScan == pFormTextAndEditBox) {
            bInForm = 1;
            break;
          }
        }
      }
      if (bInForm && D2WinEditBox::HandleKeyDown(pFormTextAndEditBox, (char)nKey)) {
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }
    }

    D2ControlStrc* pControl = pFormImage;
    if (!pControl) {
      pControl = pFormsList;
    }
    for (; pControl; pControl = pControl->pNext) {
      if (pControl->fpKey) {
        pMsg->hWnd = (HWND)pControl;
        D2WinButton::gnFormControlCount++;
        BOOL bCallbackResult = pControl->fpKey((D2ControlMsg*)pMsg);
        D2WinButton::gnFormControlCount--;
        if (bCallbackResult) {
          break;
        }
      }
    }

    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputCtrlKeyDown(D2UIMouseMsgStrc * pMsg) {
    gbCtrlKeyDown = 1;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputCtrlKeyUp(D2UIMouseMsgStrc * pMsg) {
    gbCtrlKeyDown = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall HandleSystemCommand(D2UIMouseMsgStrc * pMsg) {
    uint16_t uSysCmd = (uint16_t)pMsg->nWParam & 0xfff0;
    if (uSysCmd == 0xf130 || uSysCmd == 0xf100) {
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      return;
    }

    if (uSysCmd == 0xf010) {
      if (D2gfx::D2GFX::IsFullscreen()) {
        pMsg->bHandled = 1;
        pMsg->dwResult = 0;
      }
      return;
    }

    if (uSysCmd != 0xf030 || D2gfx::D2GFX::IsFullscreen()) {
      return;
    }

    HWND hGameWnd = D2gfx::D2GFX::GetHwnd();
    HMONITOR hMonitor = MonitorFromWindow(hGameWnd, 2);
    tagMONITORINFO sMonitorInfo;
    sMonitorInfo.cbSize = 0x28;
    GetMonitorInfoA(hMonitor, &sMonitorInfo);
    tagRECT rcClient = {0};
    GetClientRect(hGameWnd, &rcClient);
    int nClientWidth = rcClient.right - rcClient.left;
    int nClientHeight = rcClient.bottom - rcClient.top;
    tagRECT rcWork = sMonitorInfo.rcWork;
    int nMonWorkWidth = sMonitorInfo.rcWork.right - sMonitorInfo.rcWork.left;
    int nMonWorkHeight = sMonitorInfo.rcWork.bottom - sMonitorInfo.rcWork.top;
    tagRECT rcTarget = {0};
    DWORD dwResolutionMode = D2gfx::D2GFX::GetResolutionMode();
    D2gfx::D2GFX::GetWindowSizeByResolutionMode(dwResolutionMode, (int*)&rcTarget.right, (int*)&rcTarget.bottom);
    tagRECT rcDesktop;
    GetClientRect(GetDesktopWindow(), &rcDesktop);
    if (nClientWidth == rcTarget.right && nClientHeight == rcTarget.bottom && rcDesktop.right - rcDesktop.left > rcTarget.right && rcDesktop.bottom - rcDesktop.top > rcTarget.bottom) {
      rcTarget.left = rcWork.left;
      rcTarget.top = rcWork.top;
      if (!D2gfx::D2GFX::GetFixAspect()) {
        return;
      }

      WINDOWPLACEMENT sWndPlacement;
      GetWindowPlacement(hGameWnd, &sWndPlacement);
      if (sWndPlacement.showCmd != 3) {
        for (; rcTarget.right < nMonWorkWidth && rcTarget.bottom < nMonWorkHeight; rcTarget.bottom += 3) {
          rcTarget.right += 4;
        }

        rcTarget.right -= 0xc;
        rcTarget.bottom -= 9;
        rcTarget.left = (nMonWorkWidth - rcTarget.right) / 2 + rcWork.left;
        rcTarget.top = (nMonWorkHeight - rcTarget.bottom) / 2 + rcWork.top;
        if (rcTarget.top < 0) {
          rcTarget.top = 0;
        }
        if (rcTarget.left < 0) {
          rcTarget.left = 0;
        }

        rInitialWindowRect = sWndPlacement.rcNormalPosition;
        SetWindowPos(hGameWnd, HWND_NOTOPMOST, rcTarget.left, rcTarget.top, rcTarget.right, rcTarget.bottom, 0x14);
      }
    } else if (rcTarget.bottom < rcWork.bottom && rcTarget.right < rcWork.right) {
      tagRECT rcWindow = {0};
      dwResolutionMode = D2gfx::D2GFX::GetResolutionMode();
      D2gfx::D2GFX::GetWindowSizeByResolutionMode(dwResolutionMode, (int*)&rcWindow.right, (int*)&rcWindow.bottom);
      SetWindowPos(hGameWnd, HWND_NOTOPMOST, 0, 0, rcWindow.right, rcWindow.bottom, 0x14);
      D2gfx::D2GFX::UpdateWindowSize(dwResolutionMode);
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
}

void __stdcall HandleActivation(D2UIMouseMsgStrc * pMsg) {
    static uint32_t gnSavedMusicVolume;
    static uint32_t gbWindowDeactivated;

    gbWindowIsActive = (uint32_t)(pMsg->nWParam != 0);
    if (pMsg->nWParam) {
      uint32_t nErrorState;
      nErrorState = Fog::Src::ErrorManager::GetErrorState();
      if (!nErrorState) {
        D2gfx::D2GFX::OnActivationChange(0);
        D2WinPalette::SetPaletteIndex(1);
      }

      D2Sound::Src::D2SoundFast::SetMusicVolume(gnSavedMusicVolume);
      gbWindowDeactivated = 0;
    } else {
      if (!gbWindowDeactivated) {
        gnSavedMusicVolume = D2Sound::Src::D2SoundFast::GetMusicVolume();
      }

      gbWindowDeactivated = 1;
      // Full screen on Win32Posix is a window over the desktop in the desktop's mode, with no display
      // mode to give back, so losing the focus is handled as the windowed game handles it: the
      // window stays shown. Reporting it would minimise the window and pause the renderer.
    }

    BOOL bIsCutScene = D2gfx::D2GFX::CheckCutScene();
    if (bIsCutScene) {
      D2gfx::D2GFX::EndCutSceneReturnSceneState();
    }

    pMsg->bHandled = 0;
}

// Writes the screenshot DIB out as a JPEG through Intel JPEG Library (IJL11.DLL).
static void __stdcall sSaveScreenshotToFile(uint8_t * pDibBytes, LPCSTR szFileName, int32_t nWidth, int32_t nHeight) {
    static uint32_t gnScreenshotSequenceIndex = 0x1;

    LPCSTR lpFileName;
    JPEG_CORE_PROPERTIES jpegProps;
    char szAutoFilename[256];
    while (true) {
      HANDLE hObject;
      sprintf(szAutoFilename, "Screenshot%03d.jpg", gnScreenshotSequenceIndex);
      gnScreenshotSequenceIndex++;
      lpFileName = szFileName;
      if (!szFileName) {
        lpFileName = szAutoFilename;
      }

      hObject = Fog::Source::SFile::CreateFileAThunk(lpFileName, 0x80000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 3, 0x80, nullptr);
      if (hObject == (HANDLE)-1) {
        break;
      }

      Fog::Source::SFile::Win32CloseHandle(hObject);
      if (szFileName) {
        return;
      }
    }

    memset(&jpegProps, 0, sizeof(JPEG_CORE_PROPERTIES));
    ijlInit(&jpegProps);
    jpegProps.DIBWidth = nWidth;
    jpegProps.DIBHeight = nHeight;
    jpegProps.DIBBytes = pDibBytes;
    jpegProps.DIBColor = 1;
    jpegProps.DIBPadBytes = (nWidth * 3 + 3U & -4) + nWidth * -3;
    if (szFileName) {
      jpegProps.JPGFile = (char*)szFileName;
    } else {
      jpegProps.JPGFile = szAutoFilename;
    }

    jpegProps.JPGWidth = nWidth;
    jpegProps.JPGHeight = nHeight;
    jpegProps.jquality = 100;
    ijlWrite(&jpegProps, 8);
    ijlFree(&jpegProps);
}

void __stdcall ToggleMusicOptions(D2UIMouseMsgStrc * pMsg) {
    if (!gbCtrlKeyDown) {
      return;
    }

    int bMusicEnabled = D2Sound::Src::D2SoundFast::IsSoundEffectsInitialized();
    if (!bMusicEnabled) {
      return;
    }

    bMusicEnabled = D2Sound::Src::D2SoundFast::GetOptionsMusic();
    if (bMusicEnabled) {
      D2Sound::Src::D2SoundFast::FadeOutMusic();
      D2Sound::Src::D2SoundFast::SetOptionsMusic((uint32_t)!bMusicEnabled);
    } else {
      D2Sound::Src::D2SoundFast::SetMusicEnabled(1);
      D2Sound::Src::D2SoundFast::SetOptionsMusic((uint32_t)!bMusicEnabled);
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
}

static D2ControlStrc * __stdcall FindClosestControlToMouse(D2ControlStrc * pControl1, D2ControlStrc * pControl2) {
    if (!pControl1) {
      return pControl2;
    }
    if (!pControl2) {
      return pControl1;
    }

    int nMouseX = gptMouse.x;
    int nMouseY = gptMouse.y;
    int nDistX1;
    int nDistY1;
    int nDistX2;
    int nDistY2;
    if (nMouseX < pControl1->dwPosX) {
      nDistX1 = nMouseX - pControl1->dwPosX;
    } else if (nMouseX > pControl1->dwSizeX + pControl1->dwPosX) {
      nDistX1 = nMouseX - pControl1->dwSizeX - pControl1->dwPosX;
    } else {
      nDistX1 = 0;
    }
    if (nMouseY < pControl1->dwPosY - pControl1->dwSizeY) {
      nDistY1 = pControl1->dwSizeY - pControl1->dwPosY + nMouseY;
    } else if (nMouseY > pControl1->dwPosY) {
      nDistY1 = nMouseY - pControl1->dwPosY;
    } else {
      nDistY1 = 0;
    }

    if (nMouseX < pControl2->dwPosX) {
      nDistX2 = nMouseX - pControl2->dwPosX;
    } else if (nMouseX > pControl2->dwSizeX + pControl2->dwPosX) {
      nDistX2 = nMouseX - pControl2->dwSizeX - pControl2->dwPosX;
    } else {
      nDistX2 = 0;
    }
    if (nMouseY < pControl2->dwPosY - pControl2->dwSizeY) {
      nDistY2 = pControl2->dwSizeY - pControl2->dwPosY + nMouseY;
    } else if (nMouseY > pControl2->dwPosY) {
      nDistY2 = nMouseY - pControl2->dwPosY;
    } else {
      nDistY2 = 0;
    }

    BOOL bInside1 = !nDistY1 && nDistX1 <= 0;
    BOOL bInside2 = !nDistY2 && nDistX2 <= 0;
    if (bInside1 && !bInside2) {
      return pControl1;
    }
    if (!bInside1 && bInside2) {
      return pControl2;
    }
    if (bInside1 && bInside2) {
      if (nDistX1 > nDistX2) {
        return pControl1;
      }
      return pControl2;
    }
    if (nDistY1 * nDistY1 + nDistX1 * nDistX1 < nDistY2 * nDistY2 + nDistX2 * nDistX2) {
      return pControl1;
    }
    return pControl2;
}

void __stdcall InputFormMouseWheel(D2UIMouseMsgStrc * pMsg) {
    int nWheelDelta = (int)(short)(pMsg->nWParam >> 16) / 120;
    if (D2WinPopup::IsActiveAndVisible()) {
      return;
    }

    ::D2WinScrollbar* pClosestScrollbar = 0;
    D2ControlStrc* pActiveForm = pFormImage ? pFormImage : pFormsList;
    if (pActiveForm) {
      D2ControlStrc* pControl = pActiveForm;
      do {
        if (pControl->neD2FormType == FORM_Scrollbar && pControl->dwState & Fog::BitBuffer::gadwBitMasks[2] && pControl->dwState & Fog::BitBuffer::gadwBitMasks[0] && D2WinScrollbar::GetMaxValue((::D2WinScrollbar*)pControl) > 0) {
          pClosestScrollbar = (::D2WinScrollbar*)FindClosestControlToMouse(&pClosestScrollbar->sControl, pControl);
        }
        pControl = pControl->pNext;
      } while (pControl);

    }

    if (!pClosestScrollbar || !D2WinScrollbar::HandleMouseWheel(pMsg, pClosestScrollbar, nWheelDelta)) {
      for (D2ControlStrc* pControl = pActiveForm; pControl; pControl = pControl->pNext) {
        if (pControl->neD2FormType == FORM_Button && D2WinButton::HandleMouseWheel((::D2WinButton*)pControl, nWheelDelta)) {
          break;
        }
      }
    }

    Storm::SMsgBreakHandlerChain(pMsg);
}

// Sets gbCursorVisible cursor visibility flag
void __stdcall SetCursorVisible(BOOL bVisible) {
    gbCursorVisible = bVisible;
}

void __stdcall SetUnsetFlag0x08(D2ControlStrc * pControl, int32_t bSet) {
    if (bSet) {
      pControl->dwState |= Fog::BitBuffer::gadwBitMasks[3];
      return;
    }

    pControl->dwState &= Fog::BitBuffer::gadwInvBitMasks[3];
}

// Sets pFormFourth global to the specified control
void __stdcall ControlSetEscapeButton(D2ControlStrc * pButton) {
    gpEscapeButton = pButton;
}

// Returns gnWinMainState global value
uint32_t __stdcall IsMouseButtonDown() {
    return gbMouseButtonDown;
}

BOOL __stdcall FormsSetGlobalFormImage(D2ControlStrc * pControl, int32_t nInitialFormState) {
    pFormImage = pControl;
    gnInitialFormState = nInitialFormState;
    return 1;
}

// Returns first element from linked list (dereferences pointer if non-null)
eD2FormType __stdcall ControlGetType(D2ControlStrc * pControl) {
    if (!pControl) {
      return 0;
    }

    return pControl->neD2FormType;
}

// Returns pFormImage global control pointer
D2ControlStrc * __stdcall GetFormImage() {
    return pFormImage;
}

void __stdcall HandleCursorHide(D2UIMouseMsgStrc * pMsg) {
    gbCursorVisible = 0;
    if (pMsg->nWParam == 2) {
      D2gfx::D2GFX::UpdateOSCursorVisibilty(0);
    }

    pMsg->bHandled = 0;
    pMsg->dwResult = 0;
}

void __stdcall HandleMouseLeave(D2UIMouseMsgStrc * pMsg) {
    gbMouseInWindow = 0;
    gbCursorVisible = 0;

    D2gfx::D2GFX::UpdateOSCursorVisibilty(0);
    pMsg->bHandled = 0;
    pMsg->dwResult = 0;
}

BOOL __stdcall PreSetupBeforeCreatingWindow(HINSTANCE hInstance, eD2RendererMode eRenderedMode, BOOL bWindowed, BOOL bDontUseCompression) {
    D2CMP::SRC::SpriteCache::SetCompressedDataGlobalAndSaveItToRegistry(bDontUseCompression);
    BOOL bResult = D2gfx::D2GFX::Init(hInstance, (WNDPROC)WndProc, eRenderedMode, bWindowed);
    return bResult;
}

BOOL __stdcall FreeInGameGFX() {
    D2WinButton::gnFormControlCount = 0;
    FreeLeadingFormControls();
    D2WinList::FreePentSpinCursor();
    D2WinFont::FreeFontCache();
    Forms::UnregisterWindowHandlerArray(D2gfx::D2GFX::GetHwnd(), gaUIWindowHandlers, 0x21);
    return 1;
}

BOOL __stdcall MessagePump(pfnFramePump pfnFrameCallback)
{
    uint32_t dwSleepMs;
    tagMSG windowMsg;
    int nFrameIndex;
    int nFrameArg = 0;
    DWORD TickCountB = GetTickCount();
    uint32_t nBudgetAccum = 0;
    while (gbMessageLoopActive) {
#if defined(__EMSCRIPTEN__)
      // The menus are 800x600 whatever the width: nothing is laid out for it here. A game's own
      // is taken by the game (ClientModeInGame::ApplyWidth).
      if (D2gfx::D2GFX::GetResolutionMode() != 2) {
        WebHost_TakeShape(WebHost_WantedWidth(), TallScreen_Wanted());
      }
#endif
      BOOL hasMessage;
      hasMessage = PeekMessageA(&windowMsg, nullptr, 0, 0, 0);
      if (hasMessage) {
        gbMessageLoopActive = GetMessageA(&windowMsg, nullptr, 0, 0);
        if (!gbMessageLoopActive && gpfnExitCallback) {
          (*gpfnExitCallback)();
        }

        TranslateMessage(&windowMsg);
        DispatchMessageA(&windowMsg);
      } else {
        dwSleepMs = GetTickCount();
        dwSleepMs -= TickCountB;
        TickCountB = GetTickCount();
        nFrameIndex = nFrameArg;
        if (dwSleepMs > 1000) {
          dwSleepMs = 1000;
        }

        nBudgetAccum -= dwSleepMs;
        if ((int)nBudgetAccum <= 0) {
          nBudgetAccum += 0x28;
          if ((int)nBudgetAccum < -1000) {
            nBudgetAccum = 0;
          }
          if (pfnFrameCallback) {
            (*pfnFrameCallback)(nFrameArg);
            nFrameArg = nFrameIndex + 1;
          }

          RendererDrawOutOfGameScene();
        }

        pFormTextAndEditBox = (::D2WinEditBox*)pFormSecond;
        dwSleepMs = nBudgetAccum;
        if (nBudgetAccum > 0x14) {
          dwSleepMs = 0x14;
        }
        if (gbWindowIsActive) {
          dwSleepMs = 0;
        }

        // Retail goes straight round while its window is active: in a browser a core kept busy for
        // nothing, the menus' frames being 40 ms apart (as MessageGameLoop).
        if (!dwSleepMs) {
          dwSleepMs = 1;
        }
        Sleep(dwSleepMs);
      }
    }

    RendererDrawOutOfGameScene();
    if (!ghwndMsgHook) {
      gbMessageLoopActive = 1;
    }
    return 0;
}

void __stdcall MouseCaptureMousePosition(D2UIMouseMsgStrc * phWnd) {
    if (!gbMouseInWindow) {
      tagTRACKMOUSEEVENT sTrackMouseEvent;
      sTrackMouseEvent.cbSize = sizeof(sTrackMouseEvent);
      sTrackMouseEvent.dwFlags = 2;
      sTrackMouseEvent.hwndTrack = phWnd->hWnd;
      sTrackMouseEvent.dwHoverTime = 0;
      TrackMouseEvent(&sTrackMouseEvent);
      gbMouseInWindow = 1;
    }

    int nMouseX = phWnd->uLParam.sMousePos.nMouseX;
    int nMouseY = phWnd->uLParam.sMousePos.nMouseY;
    gbCursorVisible = 1;
    D2gfx::D2GFX::UpdateOSCursorVisibilty(1);
    int nMaxX;
    int nMaxY;
    D2gfx::D2GFX::GetScreenSize(&nMaxX, &nMaxY);
    nMaxX--;
    nMaxY--;
    if (D2gfx::D2GFX::IsWindowActive()) {
      BOOL bClamped = FALSE;
      if (nMouseX > nMaxX) {
        nMouseX = nMaxX;
        bClamped = TRUE;
      }
      if (nMouseY > nMaxY) {
        nMouseY = nMaxY;
        bClamped = TRUE;
      }
      if (bClamped) {
        SetCursorPos(nMouseX, nMouseY);
      }
    }

    gptMouse.y = nMouseY;
    gptMouse.x = nMouseX;
}

void __stdcall InputFormEscapeKey(D2UIMouseMsgStrc * pMsg) {
    if (gpEscapeButton) {
      D2ControlStrc* pControl;
      pControl = pFormImage;
      if (!pFormImage) {
        click_escape_button:
        pMsg->hWnd = (HWND)gpEscapeButton;
        D2WinButton::InvokeClickCallback((D2ControlMsg*)pMsg);
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }

      do {
        if (pControl == gpEscapeButton) {
          goto click_escape_button;
        }

        pControl = pControl->pNext;
      } while (pControl);
    }

    InputFormKeyDownHandler(pMsg);
}

void __stdcall TakeScreenshot() {
    DWORD dwTickCount = GetTickCount();
    if (!(dwTickCount - gdwLastScreenshotTick >= 1000)) {
      return;
    }

    int nScreenWidth = 0;
    int nScreenHeight = 0;
    D2gfx::D2GFX::GetScreenSize(&nScreenWidth, &nScreenHeight);
    uint8_t* pBuffer = (uint8_t*)D2_ALLOC_AT(nScreenHeight * nScreenWidth * 3, ".\\Src\\D2WinMain.cpp", 0x6a7);
    BOOL bGotBackBuffer = D2gfx::D2GFX::GetBackBuffer(pBuffer);
    if (bGotBackBuffer) {
      sSaveScreenshotToFile(pBuffer, (LPCSTR)0x0, nScreenWidth, nScreenHeight);
    }

    gdwLastScreenshotTick = dwTickCount;
    D2_FREE_AT(pBuffer, ".\\Src\\D2WinMain.cpp", 0x6b4);
}

void __stdcall TakeScreenshotMsgHandler(D2UIMouseMsgStrc * pMsg) {
    TakeScreenshot();
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
}

void __stdcall InputFormMouseHandler(D2UIMouseMsgStrc * pMsg) {
    MouseCaptureMousePosition(pMsg);
    BOOL bHandled;
    bHandled = D2WinPopup::IsActiveAndVisible();
    if (bHandled) {
      bHandled = D2WinPopup::HandleClick(pMsg);
      D2WinPopup::Free();
      if (bHandled) {
        return;
      }
    }

    D2ControlStrc* pControl;
    pControl = pFormImage;
    if (!pFormImage) {
      pControl = pFormsList;
    }

    switch (pMsg->uMsg) {
      case 0x201:

      case 0x204:
        gbMouseButtonDown = 1;
      for (; pControl; pControl = pControl->pNext) {
        BOOL bHit;
        if (pControl->fpHitTest) {
          bHit = pControl->fpHitTest(pControl);
        } else {
          int nLeft = pControl->dwPosX;
          int nBottom = pControl->dwPosY;
          bHit = gptMouse.x >= nLeft && gptMouse.y >= nBottom - pControl->dwSizeY && gptMouse.x < pControl->dwSizeX + nLeft && gptMouse.y < nBottom;
        }
        if (bHit) {
          pMsg->hWnd = (HWND)pControl;
          if (pControl->fpPush) {
            D2WinButton::gnFormControlCount++;
            bHandled = pControl->fpPush((D2ControlMsg*)pMsg);
            D2WinButton::gnFormControlCount--;
            if (bHandled) {
              break;
            }
          }
        }
      }

      break;
      case 0x202:

      case 0x205:
        gbMouseButtonDown = 0;
      for (; pControl; pControl = pControl->pNext) {
        pMsg->hWnd = (HWND)pControl;
        if (pControl->fpMouse) {
          D2WinButton::gnFormControlCount++;
          pControl->fpMouse((D2ControlMsg*)pMsg);
          D2WinButton::gnFormControlCount--;
        }
      }

      break;
      case 0x203:
        break;
      default:
        break;
    }

    Storm::SMsgBreakHandlerChain(pMsg);
}

} // namespace D2Win::Src::D2WinMain