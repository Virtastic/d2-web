#include "Source/D2Client/Message.h"
#include "Source/D2Client/Game/Record.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Game/Game.data.h"
#include "Source/D2Client/Game/SmoothFrames.h"

namespace D2Client::_Message {

void __stdcall OnClose(D2UIMouseMsgStrc * pMsg) {
    SendMessageA(pMsg->hWnd, WM_CLOSE, 0, 0); // windows.h WM_CLOSE
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
}

LRESULT __stdcall WndProcB(HWND hWnd, uint32_t uMsg, WPARAM wParam, LPARAM lParam) {
    BOOL bHandled = 0;
    LRESULT lDispatchResult = 0;
    GAME::Record::HandleWinProcMsg(uMsg, wParam, lParam);
    BOOL nHandled = GAME::Record::IsPlaybackActive();
    if (!nHandled || uMsg == 0x10) {
      nHandled = Storm::WindowHandle::SMsgDispatchMessage(hWnd, uMsg, wParam, lParam, &bHandled, &lDispatchResult);
      if (nHandled && bHandled) {
        return lDispatchResult;
      }
    }

    LRESULT lResult = DefWindowProcA(hWnd, uMsg, wParam, lParam);
    return lResult;
}

// Windows message pump + optional per-tick callback. If no messages, call callback each tick; exit when callback returns nonzero or WM_QUIT.
int32_t __fastcall MessageGameLoop(::fpGameLoopFunction nfpGameLoopFunction) {
    uint32_t nCallbackResult;
    tagMSG msg;
    int tickIndex = 0;
    int getMessageResult = 1;
    do {
      BOOL bHasMessage;
      bHasMessage = PeekMessageA(&msg, nullptr, 0, 0, 0);
      if (bHasMessage) {
        getMessageResult = GetMessageA(&msg, nullptr, 0, 0);

        TranslateMessage(&msg);
        DispatchMessageA(&msg);
        D2Client::GAME::SmoothFrames::Message(msg.message);
      } else {
        if (nfpGameLoopFunction) {
          nCallbackResult = (*nfpGameLoopFunction)(tickIndex);
          tickIndex++;
          if (nCallbackResult) {
            if (getMessageResult) {
              return nCallbackResult;
            }

            nCallbackResult = 1;
            return nCallbackResult;
          }
        }
        const bool bSleep = !gnLastMouseButtonEventType && geGameType != GAMETYPE_OBNET_HOST && geGameType != GAMETYPE_LAN_HOST;
        // Retail goes straight round while its window is active or a button is held, which in a
        // browser is a core kept busy for nothing: ticks are 40 ms, so a wait of 1 ms loses none.
        const uint32_t nWaitMs = bSleep ? 10 : 1;
        // Extra frames are drawn in the time the sleep takes (SmoothFrames.cpp).
        if (!D2Client::GAME::SmoothFrames::Idle(nWaitMs)) {
          Sleep(nWaitMs);
        }
      }
    } while (getMessageResult);

    return 1;
}

// Registers a Windows event handler (message/command/keyup/keydown) based on eEventType. Filters out WM_COMMAND (0x111) from generic message handlers.
void __fastcall RegisterEventHandler(HWND hWnd, int32_t eEventType, int32_t nMessageOrKeyCode, pfnSEvtHandler pfnHandler) {
    if (!hWnd) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x110);
      exit(-1);
      return;
    }

    {
      switch (eEventType) {
        case 0:
          {
            if (nMessageOrKeyCode == 0x111) {
              Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x114);
              exit(-1);
            }

            Storm::WindowHandle::SMsgRegisterMessage(hWnd, nMessageOrKeyCode, pfnHandler);
            return;
          }
        case 1:
          Storm::WindowHandle::SMsgRegisterCommand(hWnd, nMessageOrKeyCode, pfnHandler);
        return;
        case 2:
          Storm::WindowHandle::SMsgRegisterKeyUp(hWnd, nMessageOrKeyCode, pfnHandler);
        return;
        case 3:
          Storm::WindowHandle::SMsgRegisterKeyDown(hWnd, nMessageOrKeyCode, pfnHandler);
        default:
          return;
      }
    }
    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x110);
    exit(-1);
}

// Unregisters a Windows event handler (message/command/keyup/keydown) based on eEventType. Filters out WM_COMMAND (0x111) from generic message handlers.
void __fastcall UnregisterEventHandler(HWND hWnd, int32_t eEventType, int32_t nMessageOrKeyCode, pfnSEvtHandler pfnHandler) {
    if (!hWnd) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x131);
      exit(-1);
      return;
    }

    {
      switch (eEventType) {
        case 0:
          {
            if (nMessageOrKeyCode == 0x111) {
              Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x135);
              exit(-1);
            }

            Storm::WindowHandle::SMsgUnregisterMessage(hWnd, nMessageOrKeyCode, pfnHandler);
            return;
          }
        case 1:
          Storm::WindowHandle::SMsgUnregisterCommand(hWnd, nMessageOrKeyCode, pfnHandler);
        return;
        case 2:
          Storm::WindowHandle::SMsgUnregisterKeyUp(hWnd, nMessageOrKeyCode, pfnHandler);
        return;
        case 3:
          Storm::WindowHandle::SMsgUnregisterKeyDown(hWnd, nMessageOrKeyCode, pfnHandler);
        default:
          return;
      }
    }
    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x131);
    exit(-1);
}

// Iterates D2UIFlagInitStrc array and registers nCount event handlers via RegisterEventHandler. Used during UI state initialization.
void __fastcall RegisterEventHandlerBatch(HWND hWnd, D2UIFlagInitStrc * pEventHandlers, int32_t nCount) {
    if (!hWnd) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x153);
      exit(-1);
    }

    for (uint32_t i = 0; i < (uint32_t)nCount; i++) {
      RegisterEventHandler(hWnd, pEventHandlers[i].eEventType, pEventHandlers[i].nMessageOrKeyCode, (pfnSEvtHandler)pEventHandlers[i].pfHandler);
    }
}

// Iterates D2UIFlagInitStrc array and unregisters nCount event handlers via UnregisterEventHandler. Used during UI state cleanup.
void __fastcall UnregisterEventHandlerBatch(HWND hWnd, D2UIFlagInitStrc * pEventHandlers, int32_t nCount) {
    if (!hWnd) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x166);
      exit(-1);
    }

    {
      D2UIFlagInitStrc* pEntry;
      if ((uint32_t)nCount <= 0) {
        return;
      }

      pEntry = pEventHandlers;
      while (nCount != 0) {
        UnregisterEventHandler(hWnd, pEntry->eEventType, pEntry->nMessageOrKeyCode, (pfnSEvtHandler)pEntry->pfHandler);
        pEntry++;
        nCount--;
      }

      return;
    }
}

// Gets the current HWND and snapshots all registered event handlers. Used for save/restore state during modal dialogs.
void __stdcall SnapshotEventHandlers() {
    HWND hWnd = D2gfx::D2GFX::GetHwnd();
    Storm::WindowHandle::SMsgPushRegisterState(hWnd);
}

// Gets the current HWND and undoes the last batch of event registrations. Restores previous snapshot state.
void __stdcall UndoLastEventRegistrations() {
    HWND hWnd = D2gfx::D2GFX::GetHwnd();
    Storm::WindowHandle::SMsgPopRegisterState(hWnd);
}

} // namespace D2Client::_Message