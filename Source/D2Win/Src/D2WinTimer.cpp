#include "Source/D2Win/Src/D2WinTimer.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2Win/Src/D2WinMain.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2WinTimer.h"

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
#ifndef D2_DEFINED_FN_DrawEx
#define D2_DEFINED_FN_DrawEx
typedef BOOL (__fastcall *DrawEx)(D2ControlStrc * pControl);
#endif

namespace D2Win::Src::D2WinTimer {

BOOL __fastcall FormsFreeD2WinTimer(::D2WinTimer * pTimer) {
    return D2WinMain::FormsFreeControl(&pTimer->sControl);
}

void __fastcall DisableSpaceKey(::D2WinTimer * pTimer) {
    if (pTimer->sControl.neD2FormType != FORM_Timer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3b);
      exit(-1);
    }

    pTimer->sControl.fpKey = 0;
}

BOOL __fastcall DrawEx(::D2WinTimer * pTimer) {
    DWORD dwTickCount;
    D2ControlMsg sMsg;
    if (pTimer->sControl.neD2FormType != FORM_Timer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x52);
      exit(-1);
    }

    uint32_t dwState = pTimer->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwState && Fog::BitBuffer::gadwBitMasks[0] & dwState) {
      dwTickCount = GetTickCount();
      if (dwTickCount / 1000 - (uint32_t)pTimer->nCreationTickCount / 1000 > (uint32_t)pTimer->nTimeoutInSeconds) {
        sMsg.pControl = &pTimer->sControl;
        if (pTimer->sControl.fpOnPress) {
          (*pTimer->sControl.fpOnPress)(&sMsg);
        }
      }

      return 1;
    }

    return 0;
}

int __fastcall UpdateRepeating(::D2WinTimer * pTimer) {
    static uint32_t gnTimerNextFireTick;

    DWORD dwTickCount;
    D2ControlMsg pCallbackArg;
    if (pTimer->sControl.neD2FormType != FORM_Timer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6a);
      exit(-1);
    }

    uint32_t dwState = pTimer->sControl.dwState;
    if (Fog::BitBuffer::gadwBitMasks[2] & dwState && Fog::BitBuffer::gadwBitMasks[0] & dwState) {
      OnPress pfnOnPress;
      dwTickCount = GetTickCount();
      if (dwTickCount >= gnTimerNextFireTick) {
        pfnOnPress = pTimer->sControl.fpOnPress;
        pCallbackArg.pControl = &pTimer->sControl;
        if (pfnOnPress) {
          (*pfnOnPress)(&pCallbackArg);
        }

        gnTimerNextFireTick = pTimer->nTimeoutInSeconds + dwTickCount;
      }

      return 1;
    }

    return 0;
}

BOOL __stdcall Key(D2ControlMsg * pTimer) {
    OnPress pfnTimerCb;
    ::D2WinTimer* pControlRaw = (::D2WinTimer*)pTimer->pControl;
    if (pControlRaw->sControl.neD2FormType != FORM_Timer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x82);
      exit(-1);
    }
    if (pTimer->uMsg != 0x102 && pTimer->wParam == 0x20) {
      pfnTimerCb = pControlRaw->sControl.fpOnPress;
      if (pfnTimerCb) {
        (*pfnTimerCb)(pTimer);
      }

      return 1;
    }

    return 0;
}

::D2WinTimer * __fastcall D2WinTimer(int32_t nTimeoutInSeconds, OnPress pfnOnPress) {
    DWORD dwCreationTick;
    ::D2WinTimer* pTimer = D2_NEW_AT(::D2WinTimer, ".\\Src\\D2WinTimer.cpp", 0x1c);
    memset(pTimer, 0, sizeof(*pTimer));
    pTimer->sControl.neD2FormType = FORM_Timer;
    pTimer->sControl.dwState |= Fog::BitBuffer::gadwBitMasks[0];
    pTimer->sControl.dwState |= Fog::BitBuffer::gadwBitMasks[2];
    pTimer->nTimeoutInSeconds = nTimeoutInSeconds;
    dwCreationTick = GetTickCount();
    pTimer->nCreationTickCount = dwCreationTick;
    pTimer->sControl.fpDrawEx = (::DrawEx)(BOOL (__fastcall *)(::D2WinTimer*))D2WinTimer::DrawEx;
    pTimer->sControl.pNext = 0;
    pTimer->sControl.fpOnPress = pfnOnPress;
    pTimer->sControl.fpKey = D2WinTimer::Key;
    D2WinMain::FormsAddControlToGlobalList(&pTimer->sControl);
    return pTimer;
}

void __fastcall SetRepeating(::D2WinTimer * pTimer) {
    if (pTimer->sControl.neD2FormType != FORM_Timer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x45);
      exit(-1);
    }

    pTimer->sControl.fpDrawEx = (::DrawEx)UpdateRepeating;
}

} // namespace D2Win::Src::D2WinTimer