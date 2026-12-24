#include "Source/D2Client/UI/Chat.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/Game/Rendering.h"
#include "Source/D2Client/Game/Roster.h"
#include "Source/D2Client/Message.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/Text.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Common/Chat/Ignorelist/IgnoreList.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/UI/Chat.data.h"
#include "Source/D2Client/UI/Help.data.h"

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

int cChatCmdExclaim = 0x21;
static int gnChatHistoryReadIndex = 0x7;
static int gnChatHistoryWriteIndex = 0x7;
static D2UIFlagInitStrc gUIFlagChatInit[4] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x102,
        /* .pfHandler = */ &D2Client::UI::Chat::InputHandleChatCharInput
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x26,
        /* .pfHandler = */ &D2Client::UI::Chat::InputHandleChatScroll
    },
    {
        /* .eEventType = */ 0x3,
        /* .nMessageOrKeyCode = */ 0x28,
        /* .pfHandler = */ &D2Client::UI::Chat::InputHandleChatScroll
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x201,
        /* .pfHandler = */ &D2Client::UI::Chat::CheckChatboxBounds
    }
};
static D2UIFlagInitStrc g_UIFlagInitChatPanel[7] = {
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x282,
        /* .pfHandler = */ &D2Client::UI::Chat::InputHandleIMENotify
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x10f,
        /* .pfHandler = */ &D2Client::InputHandleIMEComposition
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x10d,
        /* .pfHandler = */ &D2Client::InputHandleIMEStartComposition
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x10e,
        /* .pfHandler = */ &D2Client::InputHandleIMEEndComposition
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x284,
        /* .pfHandler = */ &D2Client::UI::Chat::ResetIMEState
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x285,
        /* .pfHandler = */ &D2Client::UI::Chat::ResetIMEState
    },
    {
        /* .eEventType = */ 0x0,
        /* .nMessageOrKeyCode = */ 0x283,
        /* .pfHandler = */ &D2Client::UI::Chat::ResetIMEState
    }
};
static uint32_t gnChatHistoryScrollIndex = 0;
namespace D2Client::UI::Chat {
int gnLanguageCode = 0;
} // namespace D2Client::UI::Chat
char gaChatInputBuffer = 0;
static uint8_t gbChatInputEnabled = 0;
static uint16_t gnChatHistoryFillCount = 0;
uint32_t gnChatInputTextCursorPosition = 0;
int gnChatInputTextLength = 0;
static uint32_t gnIMEInputMode = 0;
static LPCANDIDATELIST gpIMECandidateList = nullptr;
uint16_t gwcImeCompositionBuffer[32] = {};
namespace D2Client::UI::Chat {
uint16_t gwszChatInputText[257] = {};
} // namespace D2Client::UI::Chat
static uint16_t gaChatHistoryBuffer[8][0x101] = {};
uint16_t gwcIMECompositionString[32] = {};

namespace D2Client {

void __stdcall InputHandleIMEComposition(D2UIMouseMsgStrc * pMsg) {
    char szMultiByte[200];
    memset(szMultiByte, 0, sizeof(szMultiByte));
    HIMC hImc = ImmGetContext(D2gfx::D2GFX::GetHwnd());
    if (hImc) {
      uint16_t wszWide[32];
      for (int nChar = 0; nChar < (int)_countof(wszWide); ++nChar) {
        wszWide[nChar] = L'\0';
      }

      if (pMsg->uLParam.nLParam & GCS_RESULTSTR) {
        DWORD dwBufLen = ImmGetCompositionStringA(hImc, GCS_RESULTSTR, nullptr, 0);
        if (dwBufLen > 199) {
          dwBufLen = 199;
        }

        ImmGetCompositionStringA(hImc, GCS_RESULTSTR, szMultiByte, dwBufLen);
        szMultiByte[199] = '\0';
        MultiByteToWideChar(0, 1, szMultiByte, -1, (LPWSTR)wszWide, 32);
        wszWide[31] = L'\0';
        const int nNewLen = D2Lang::Unicode::UNISYS::strlen(wszWide);
        if (D2Lang::Unicode::UNISYS::strlen(UI::Chat::gwszChatInputText) + D2Lang::Unicode::UNISYS::strlen(gwcImeCompositionBuffer) < 0x7f) {
          D2Lang::Unicode::UNISYS::toUnicode(UI::Chat::gwszChatInputText, gwcImeCompositionBuffer);
          gnChatInputTextCursorPosition += D2Lang::Unicode::UNISYS::strlen(gwcImeCompositionBuffer);
        }

        if (D2Lang::Unicode::UNISYS::strlen(UI::Chat::gwszChatInputText) + nNewLen < 0x7f) {
          D2Lang::Unicode::UNISYS::toUnicode(UI::Chat::gwszChatInputText, wszWide);
          gnChatInputTextCursorPosition += nNewLen;
        }

        gwcImeCompositionBuffer[0] = L'\0';
        gwcIMECompositionString[0] = L'\0';
      }

      if ((pMsg->uLParam.nLParam & GCS_COMPSTR) && ImmGetOpenStatus(hImc)) {
        DWORD dwBufLen = ImmGetCompositionStringA(hImc, GCS_COMPSTR, nullptr, 0);
        if (dwBufLen > 0) {
          memset(szMultiByte, 0, sizeof(szMultiByte));
          memset(wszWide, 0, sizeof(wszWide));
          if (dwBufLen > 199) {
            dwBufLen = 199;
          }

          if (ImmGetCompositionStringA(hImc, GCS_COMPSTR, szMultiByte, dwBufLen) > 0) {
            szMultiByte[199] = '\0';
            MultiByteToWideChar(0, 1, szMultiByte, -1, (LPWSTR)wszWide, 32);
            const int nCompLen = D2Lang::Unicode::UNISYS::strlen(wszWide);
            if (nCompLen < 31) {
              wszWide[nCompLen] = L'\0';
            } else {
              wszWide[31] = L'\0';
            }

            if (nCompLen >= 32) {
              D2Lang::Unicode::UNISYS::strncpy(gwcIMECompositionString, wszWide, _countof(gwcIMECompositionString) - 1);
              gwcIMECompositionString[31] = L'\0';
              Sound::SoundPlaySound(SOUND_CURSOR_PASS, nullptr, 0, 0, 0);
            } else {
              D2Lang::Unicode::UNISYS::strcpy(gwcIMECompositionString, wszWide);
            }
          }
        }
      }

      ImmReleaseContext(D2gfx::D2GFX::GetHwnd(), hImc);
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleIMEStartComposition(D2UIMouseMsgStrc * pMsg) {
    gaChatInputBuffer = '\x01';
    gwcIMECompositionString[0] = L'\0';
    gwcImeCompositionBuffer[0] = L'\0';
    if (UI::Chat::gnLanguageCode == 9) {
      gnIMEInputMode = 4;
    } else {
      if (UI::Chat::gnLanguageCode == 8) {
        gnIMEInputMode = 5;
      }
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void __stdcall InputHandleIMEEndComposition(D2UIMouseMsgStrc * pMsg) {
    gwcIMECompositionString[0] = L'\0';
    gwcImeCompositionBuffer[0] = L'\0';
    gnChatInputTextLength = -2;
    if (UI::Chat::gnLanguageCode == 6) {
      gaChatInputBuffer = '\0';
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

} // namespace D2Client

namespace D2Client::UI::Chat {

static void sHandleIMECandidateList(HIMC hImc) {
    DWORD dwListCount;
    DWORD nAllocSize = ImmGetCandidateListCountA(hImc, &dwListCount);
    DWORD dwListSize = ImmGetCandidateListA(hImc, 0, (LPCANDIDATELIST)0x0, 0);
    if (!(dwListSize && nAllocSize)) {
      return;
    }
    if (gpIMECandidateList) {
      D2_FREE_AT(gpIMECandidateList, ".\\UI\\chat.cpp", 0xeb);
    }

    gpIMECandidateList = (LPCANDIDATELIST)D2_ALLOC_AT(nAllocSize, ".\\UI\\chat.cpp", 0xed);
    ImmGetCandidateListA(hImc, 0, gpIMECandidateList, nAllocSize);
    if (!(gpIMECandidateList->dwStyle == 2 && gpIMECandidateList->dwCount == 1)) {
      return;
    }

    D2_FREE_AT(gpIMECandidateList, ".\\UI\\chat.cpp", 0xf2);
    gpIMECandidateList = (LPCANDIDATELIST)0x0;
}

void __stdcall InputHandleIMENotify(D2UIMouseMsgStrc * pMsg) {
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
    HIMC hImc = ImmGetContext(D2gfx::D2GFX::GetHwnd());
    if (!hImc) {
      return;
    }

    switch (pMsg->nWParam) {
      case 8:
        switch (gnLanguageCode) {
          case 9:
            if (ImmGetOpenStatus(hImc)) {
              gaChatInputBuffer = '\x01';
              gnIMEInputMode = 4;
            } else {
              gaChatInputBuffer = '\0';
              gnIMEInputMode = 0;
            }
            break;
          case 8:
            if (ImmGetOpenStatus(hImc)) {
              gaChatInputBuffer = '\x01';
              gnIMEInputMode = 5;
            } else {
              gaChatInputBuffer = '\0';
              gnIMEInputMode = 0;
            }
            break;
          case 6:
            if (ImmGetOpenStatus(hImc)) {
              gaChatInputBuffer = '\x01';
              gnIMEInputMode = 3;
            } else {
              gaChatInputBuffer = '\0';
              gnIMEInputMode = 0;
            }
            break;
        }
        break;
      case 6:
        {
          DWORD dwConversion;
          DWORD dwSentence;
          ImmGetConversionStatus(hImc, &dwConversion, &dwSentence);
          if (gnLanguageCode == 7 || gnLanguageCode == 0xc) {
            if (dwConversion & 1) {
              gnIMEInputMode = 1;
              gaChatInputBuffer = '\x01';
            } else {
              gaChatInputBuffer = '\0';
              gnIMEInputMode = 0;
            }
          }
          break;
        }
      case 5:
        if (gnLanguageCode == 9) {
          sHandleIMECandidateList(hImc);
          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
        }
        if (gnLanguageCode == 8) {
          sHandleIMECandidateList(hImc);
          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
        }
        break;
      case 4:
        if (gnLanguageCode == 9) {
          if (gpIMECandidateList) {
            D2_FREE_AT(gpIMECandidateList, ".\\UI\\chat.cpp", 0x160);
            gpIMECandidateList = nullptr;
          }

          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
        }
        if (gnLanguageCode == 8) {
          if (gpIMECandidateList) {
            D2_FREE_AT(gpIMECandidateList, ".\\UI\\chat.cpp", 0x16b);
            gpIMECandidateList = nullptr;
          }

          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
        }
        break;
      case 3:
        if (gnLanguageCode == 9) {
          sHandleIMECandidateList(hImc);
          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
        }
        break;
      case 2:
        if (gnLanguageCode == 9) {
          gnIMEInputMode = ImmIsIME(GetKeyboardLayout(0)) ? 0 : 4;
          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
        }
        break;
    }

    ImmReleaseContext(D2gfx::D2GFX::GetHwnd(), hImc);
}

uint8_t __stdcall CheckIMELanguage() {
    LANGID nLangId;
    if (gnLanguageCode == 9) {
      nLangId = GetSystemDefaultLangID();
      if (nLangId == 0x404 || nLangId == 0xc04) {
        return 1;
      }
      return 0;
    }
    if (gnLanguageCode == 8) {
      nLangId = GetSystemDefaultLangID();
      if (nLangId == 0x804 || nLangId == 0x1004) {
        return 1;
      }
      return 0;
    }

    return ImmIsIME(GetKeyboardLayout(0)) != 0;
}

void __stdcall ResetIMEState(D2UIMouseMsgStrc * pMsg) {
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
}

void __stdcall InitIME() {
    _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gUIFlagChatInit, 4);
    gnLanguageCode = D2Lang::StrTable::strtable::GetLanguageCode();
    if (gnLanguageCode != 6 && gnLanguageCode != 9 && gnLanguageCode != 8 && gnLanguageCode != 7 && gnLanguageCode != 0xc) {
      return;
    }

    gbChatInputEnabled = 0;
    if (!CheckIMELanguage()) {
      return;
    }

    LANGID langId = GetSystemDefaultLangID();
    HIMC hIMC = ImmGetContext(D2gfx::D2GFX::GetHwnd());
    if (!hIMC) {
      return;
    }

    gwcIMECompositionString[0] = L'\0';
    gwcImeCompositionBuffer[0] = L'\0';
    switch (gnLanguageCode) {
      case 6:
        if (langId == 0x411) {
          gbChatInputEnabled = 1;
          _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitChatPanel, 7);
          if (ImmSetOpenStatus(hIMC, 1)) {
            gaChatInputBuffer = '\x01';
            gnIMEInputMode = 3;
          } else {
            gaChatInputBuffer = '\0';
            gnIMEInputMode = 0;
          }

          ImmReleaseContext(D2gfx::D2GFX::GetHwnd(), hIMC);
          return;
        }

        break;
      case 7:
      case 0xc:
        if (langId == 0x412 || langId == 0x812) {
          DWORD dwConversionMode;
          DWORD dwSentenceMode;
          ImmSetOpenStatus(hIMC, 1);
          ImmGetConversionStatus(hIMC, &dwConversionMode, &dwSentenceMode);
          ImmSetConversionStatus(hIMC, 1, dwSentenceMode);
          ImmGetConversionStatus(hIMC, &dwConversionMode, &dwSentenceMode);
          if (dwConversionMode & 1) {
            gnIMEInputMode = 1;
            gaChatInputBuffer = '\x01';
          } else {
            gnIMEInputMode = 0;
          }

          gbChatInputEnabled = 1;

          _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitChatPanel, 7);
        }

        break;
      case 9:
        gaChatInputBuffer = '\0';
        gbChatInputEnabled = 1;
        if (!ImmIsIME(GetKeyboardLayout(0))) {
          ImmSimulateHotKey(D2gfx::D2GFX::GetHwnd(), 0x70);
        }

        ImmSetOpenStatus(hIMC, 1);
        gnIMEInputMode = 4;
        _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitChatPanel, 7);
        break;
      case 8:
        gaChatInputBuffer = '\0';
        gbChatInputEnabled = 1;
        if (!ImmIsIME(GetKeyboardLayout(0))) {
          ImmSimulateHotKey(D2gfx::D2GFX::GetHwnd(), 0x10);
        }

        ImmSetOpenStatus(hIMC, 1);
        gnIMEInputMode = 5;
        _Message::RegisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitChatPanel, 7);
        break;
    }

    ImmReleaseContext(D2gfx::D2GFX::GetHwnd(), hIMC);
}

void __stdcall ShutdownIME() {
    DWORD dwSentenceMode;
    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), gUIFlagChatInit, 4);
    if (!gbChatInputEnabled) {
      return;
    }

    _Message::UnregisterEventHandlerBatch(D2gfx::D2GFX::GetHwnd(), g_UIFlagInitChatPanel, 7);
    HWND hWnd = D2gfx::D2GFX::GetHwnd();
    HIMC hIMC = ImmGetContext(hWnd);
    if (hIMC) {
      DWORD dwConversionMode;
      ImmSetOpenStatus(hIMC, 0);
      if (gnLanguageCode == 7 || gnLanguageCode == 0xc) {
        ImmGetConversionStatus(hIMC, &dwConversionMode, &dwSentenceMode);
        ImmSetConversionStatus(hIMC, 0, dwSentenceMode);
      }

      ImmReleaseContext(D2gfx::D2GFX::GetHwnd(), hIMC);
    }

    gwcImeCompositionBuffer[0] = L'\0';
    gwcIMECompositionString[0] = L'\0';
    if (!gpIMECandidateList) {
      return;
    }

    D2_FREE_AT(gpIMECandidateList, ".\\UI\\chat.cpp", 0x29d);
    gpIMECandidateList = (LPCANDIDATELIST)0x0;
}

static int32_t __stdcall sCompareCaseInsensitive(char * szText1, char * szText2) {
    int nUpper1;
    int nUpper2;
    char* pScan1 = szText1;
    pScan1 = pScan1 + strlen(pScan1) + 1;
    if ((uint32_t)((intptr_t)pScan1 - (intptr_t)(szText1 + 1)) < (uint32_t)(int)strlen(szText2)) {
      return -1;
    }

    int nRemaining = (int)strlen(szText2);
    int nComparison;
    while (true) {
      if (!nRemaining) {
        return 0;
      }

      nRemaining--;
      nUpper1 = toupper((int)*szText1);
      nUpper2 = toupper((int)*szText2);
      nComparison = nUpper1 - nUpper2;
      if (nComparison != 0) {
        break;
      }

      szText1++;
      szText2++;
    }

    return (uint32_t)(nComparison > 0) * 2 - 1;
}

static void sDrawCursor(int32_t nPosY, int32_t nPosX, int32_t nColor) {
    static uint16_t gnIMECursorBlinkDuration = 0x1f4;
    static uint32_t gnIMECursorVisible = 0x1;
    static unsigned int gnIMECursorBlinkTime;

    if (gnIMECursorVisible == 1) {
      D2Win::Src::D2WinFont::D2WinFontDrawText(D2Lang::StrTable::strtable::GetLocaleString(0xd4c), nPosX + 0x83, nPosY, nColor, 0);
    }

    DWORD dwTickCount = GetTickCount();
    if (!(dwTickCount - gnIMECursorBlinkTime > (uint32_t)gnIMECursorBlinkDuration)) {
      return;
    }

    gnIMECursorBlinkTime = dwTickCount;
    if (gnIMECursorVisible) {
      gnIMECursorBlinkDuration = 100;
      gnIMECursorVisible = 0;
      return;
    }

    gnIMECursorBlinkDuration = 500;
    gnIMECursorVisible = 1;
}

void __stdcall InitEmpty2() {

}

void __stdcall ShutdownEmpty() {

}

void __stdcall DrawIMEComposition(int32_t nPosX, int32_t nPosY) {
    int32_t nWidthComposition = 0;
    int32_t nX = nPosX;
    int32_t nY = nPosY;
    int32_t nLen = D2Lang::Unicode::UNISYS::strlen(gwcImeCompositionBuffer);
    if (nLen) {
      nWidthComposition = D2Win::Src::D2WinFont::DrawText0(gwcImeCompositionBuffer);
      if (nWidthComposition - 0x83 + nX > ui::ScreenSizeX - 0x109) {
        nX = 0x83;
        nY += 0xf;
      }

      D2Win::Src::D2WinFont::D2WinFontDrawText(gwcImeCompositionBuffer, nX, nY, 4, 0);
    }

    nLen = D2Win::Src::D2WinFont::DrawText0(gwcIMECompositionString);
    int32_t nLenString = D2Lang::Unicode::UNISYS::strlen(gwcIMECompositionString);
    if (nLenString) {
      if (nLen + nX - 0x83 + nWidthComposition > ui::ScreenSizeX - 0x109) {
        nX = 0x83;
        nY += 0xf;
      }

      D2Win::Src::D2WinFont::D2WinFontDrawText(gwcIMECompositionString, nX + nWidthComposition, nY, 4, 0);
    }

    sDrawCursor(nY, nLen + nX - 0x83 + nWidthComposition, 4);
}

void __stdcall DrawIMECandidates() {
    if (!gpIMECandidateList) {
      return;
    }

    LPCANDIDATELIST pCandidateList = gpIMECandidateList;
    int32_t nFirst;
    int32_t nLast;
    if (pCandidateList->dwPageSize) {
      nFirst = pCandidateList->dwPageStart;
      if (pCandidateList->dwCount < pCandidateList->dwPageStart + pCandidateList->dwPageSize) {
        nLast = pCandidateList->dwCount;
      } else {
        nLast = pCandidateList->dwPageStart + pCandidateList->dwPageSize;
      }
    } else {
      nFirst = 0;
      nLast = pCandidateList->dwCount;
      if (pCandidateList->dwCount >= 20) {
        nLast = 20;
      }
    }

    int32_t nDisplayNumber = 0;
    const int32_t nFontHeight = D2Win::Src::D2WinFont::GetCurrentFontHeight();
    for (int32_t i = nFirst; i < nLast; ++i) {
      const char* szCandidate = (const char*)pCandidateList + pCandidateList->dwOffset[i];
      ++nDisplayNumber;
      const int32_t nPosY = nDisplayNumber * nFontHeight;

      uint16_t wszNumberPrefix[20];
      memset(wszNumberPrefix, 0, sizeof(wszNumberPrefix));
      char szNumberPrefix[20];
      sprintf(szNumberPrefix, "%d: ", nDisplayNumber);
      D2Lang::Unicode::UNISYS::win2Unicode(wszNumberPrefix, szNumberPrefix, _countof(wszNumberPrefix));
      D2Win::Src::D2WinFont::D2WinFontDrawText(wszNumberPrefix, 20, nPosY + Inv::ScreenSizeY - 0x170, 0, 0);

      uint16_t wszCandidate[256];
      for (size_t j = 0; j < _countof(wszCandidate); ++j) {
        wszCandidate[j] = 0;
      }
      if (MultiByteToWideChar(0, 1, szCandidate, -1, (LPWSTR)wszCandidate, 0x101)) {
        D2Win::Src::D2WinFont::D2WinFontDrawText(wszCandidate, 0x1e, nPosY + Inv::ScreenSizeY - 0x170, 0, 0);
      }

      if (nPosY > 0x118) {
        break;
      }
    }
}

void __stdcall DrawChatInput() {
    const int32_t nPrevFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(0xd);
    if (gbChatInputEnabled) {
      uint16_t wszModeLabel[20];
      memset(wszModeLabel, 0, sizeof(wszModeLabel));
      switch (gnIMEInputMode) {
        case 0:
          D2Lang::Unicode::UNISYS::win2Unicode(wszModeLabel, "Alphanumeric", _countof(wszModeLabel));
          D2Win::Src::D2WinFont::D2WinFontDrawText(wszModeLabel, 0x14, Inv::ScreenSizeY - 0x80, 0, 0);
          break;
        case 4:
        case 5:
          wszModeLabel[1] = 0x6f22;
          wszModeLabel[2] = 0;
          D2Win::Src::D2WinFont::D2WinFontDrawText(wszModeLabel, 0x14, Inv::ScreenSizeY - 0x80, 0, 0);
          DrawIMECandidates();
          break;
        case 1:
          wszModeLabel[0] = 0xd55c;
          wszModeLabel[1] = 0xae00;
          wszModeLabel[2] = 0;
          D2Win::Src::D2WinFont::D2WinFontDrawText(wszModeLabel, 0x14, Inv::ScreenSizeY - 0x80, 0, 0);
          break;
        case 2:
        case 3:
          wszModeLabel[0] = 0x65e5;
          wszModeLabel[1] = 0x672c;
          wszModeLabel[2] = 0x8a9e;
          wszModeLabel[3] = 0;
          D2Win::Src::D2WinFont::D2WinFontDrawText(wszModeLabel, 0x14, Inv::ScreenSizeY - 0x80, 0, 0);
          break;
      }
    }

    gnChatInputTextLength++;
    Engine::Gfx::DrawSolidRectExBySize(0x7f, Inv::ScreenSizeY - 0x67, ui::ScreenSizeX - 0xff, 0x2f, 0, DRAW_TRANSPARENT);
    int32_t nCursorX = 0;
    if (GAME::Game::GetExitFlag3()) {
      ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
    }

    int32_t nCursorLineIdx = 0;
    if (D2Lang::Unicode::UNISYS::strlen(gwszChatInputText) > 0) {
      uint16_t wszInputCopy[257];
      for (int32_t i = 0; i < (int32_t)_countof(wszInputCopy); ++i) {
        wszInputCopy[i] = 0;
      }
      D2Lang::Unicode::UNISYS::strncpy(wszInputCopy, gwszChatInputText, _countof(wszInputCopy) - 1);

      int nLineCount;
      D2TextLineStrc* pWrapList = D2Win::Src::D2WinFont::WordWrapString(wszInputCopy, &nLineCount, ui::ScreenSizeX - 0x109);
      D2TextLineStrc* pWrapLine = pWrapList;
      int32_t nLineIdx = 0;
      while (pWrapLine) {
        nCursorLineIdx = nLineIdx;
        if (nLineIdx < 3) {
          D2Win::Src::D2WinFont::D2WinFontDrawText(pWrapLine->wszLine, 0x83, 15 * nLineIdx + Inv::ScreenSizeY - 0x58, 0, 0);
          nCursorX = D2Win::Src::D2WinFont::DrawText0(pWrapLine->wszLine);
        }

        D2TextLineStrc* pWrapNext = pWrapLine->pNext;
        if (!pWrapNext && gbChatInputEnabled && gaChatInputBuffer) {
          DrawIMEComposition(D2Win::Src::D2WinFont::DrawText0(pWrapLine->wszLine) + 0x83, 15 * nLineIdx + Inv::ScreenSizeY - 0x58);
        }

        ++nLineIdx;
        pWrapLine = pWrapNext;
      }
      D2Win::Src::D2WinFont::FreeWordWrapList((void**)pWrapList);

      if (nLineIdx > 0) {
        nCursorLineIdx = nLineIdx - 1 > 2 ? 2 : nLineIdx - 1;
      }
    } else if (gbChatInputEnabled && gaChatInputBuffer) {
      DrawIMEComposition(0x83, Inv::ScreenSizeY - 0x58);
    }

    if (!gbChatInputEnabled || !gaChatInputBuffer) {
      sDrawCursor(15 * nCursorLineIdx + Inv::ScreenSizeY - 0x58, nCursorX, 0);
    }

    D2Win::Src::D2WinFont::SetAndReturnLastFont(nPrevFont);
}

void __stdcall RestoreFromHistory() {
    memcpy(gwszChatInputText, gaChatHistoryBuffer[gnChatHistoryScrollIndex], sizeof(gwszChatInputText));
    gnChatInputTextCursorPosition = D2Lang::Unicode::UNISYS::strlen(gaChatHistoryBuffer[gnChatHistoryScrollIndex]);
}

static void __fastcall AddToHistory(uint16_t * pwSrc) {
    if (gnChatHistoryFillCount != 8) {
      if (gnChatHistoryFillCount) {
        gnChatHistoryReadIndex--;
        if (gnChatHistoryReadIndex < 0) {
          gnChatHistoryReadIndex = 7;
        }
      }

      gnChatHistoryFillCount++;
    } else {
      gnChatHistoryReadIndex = gnChatHistoryWriteIndex;
      gnChatHistoryWriteIndex--;
      if (gnChatHistoryWriteIndex < 0) {
        gnChatHistoryWriteIndex = 7;
      }
    }

    gnChatHistoryScrollIndex = gnChatHistoryReadIndex;
    memcpy(gaChatHistoryBuffer[gnChatHistoryReadIndex], pwSrc, sizeof(gaChatHistoryBuffer[0]));
}

void __stdcall ScrollHistory(int32_t nDirection) {
    const int nOldIndex = gnChatHistoryScrollIndex;
    gnChatHistoryScrollIndex += nDirection;
    int nNewIndex = gnChatHistoryScrollIndex;
    if (nNewIndex >= 8) {
      gnChatHistoryScrollIndex = nNewIndex = 0;
    } else if (nNewIndex < 0) {
      gnChatHistoryScrollIndex = nNewIndex = 7;
    }
    const unsigned short nFill = gnChatHistoryFillCount;
    if (nFill < 7 && 8 - nNewIndex > (int)nFill) {
      gnChatHistoryScrollIndex = nOldIndex;
    }
}

BOOL __stdcall ParseCommand(char * * ppszText, uint8_t * pbCommandType, char * szOutParam) {
    static D2ChatCommandStrc gaChatCommandTable[3] = {
    {
        /* .pszCommand = */ (char*)"/",
        /* .nCommandType = */ 0x3,
        /* .bTakesParameter = */ 0x0,
        /* .bAllowedInSinglePlayer = */ 0x0
    },
    {
        /* .pszCommand = */ (char*)&cChatCmdExclaim,
        /* .nCommandType = */ 0x0,
        /* .bTakesParameter = */ 0x0,
        /* .bAllowedInSinglePlayer = */ 0x1
    },
    {
        /* .pszCommand = */ (char*)"@",
        /* .nCommandType = */ 0x2,
        /* .bTakesParameter = */ 0x1,
        /* .bAllowedInSinglePlayer = */ 0x0
    }
};

    char szInputCopy[0x100];
    char szToken[0x104];
    char* pszCursor = szInputCopy;
    *szOutParam = '\0';
    strncpy(szInputCopy, *ppszText, sizeof(szInputCopy));
    int nInputLen = Storm::Source::SSTR::SStrLen(pszCursor);
    for (int i = 0; i < (int)_countof(gaChatCommandTable); i++) {
      int nCmdLen = Storm::Source::SSTR::SStrLen(gaChatCommandTable[i].pszCommand);
      if (!gaChatCommandTable[i].bAllowedInSinglePlayer && GAME::Game::GetD2GSGameType() == GAMETYPE_SINGLEPLAYER) {
        continue;
      }

      if (gaChatCommandTable[i].nCommandType == 3) {
        if (nInputLen < nCmdLen) {
          continue;
        }

        if (Storm::Source::SSTR::SStrCmpI(pszCursor, gaChatCommandTable[i].pszCommand, nCmdLen)) {
          continue;
        }

        *pbCommandType = (uint8_t)gaChatCommandTable[i].nCommandType;
        return 1;
      }

      if (nInputLen <= nCmdLen) {
        continue;
      }

      if (Storm::Source::SSTR::SStrCmpI(pszCursor, gaChatCommandTable[i].pszCommand, nCmdLen)) {
        continue;
      }

      if (!pszCursor[nCmdLen]) {
        continue;
      }

      pszCursor += nCmdLen;
      if (gaChatCommandTable[i].bTakesParameter) {
        Storm::Source::SSTR::SStrTokenize(&pszCursor, szToken, 0x100, " ", nullptr);
        if (!strlen(pszCursor)) {
          return 0;
        }

        if (strlen(szToken) >= 0x32) {
          return 0;
        }

        Storm::Source::SSTR::SStrCopy(szOutParam, szToken, 0x7fffffff);
        *ppszText += strlen(szToken) + nCmdLen + 1;
      } else {
        *ppszText += nCmdLen;
      }

      *pbCommandType = (uint8_t)gaChatCommandTable[i].nCommandType;
      return 1;
    }

    return 0;
}

void __stdcall CheckChatboxBounds(D2UIMouseMsgStrc * pMsg) {
    if (!((int)(uint32_t)pMsg->uLParam.sMousePos.nMouseY > Inv::ScreenSizeY - 0x31)) {
      return;
    }

    ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
}

void __stdcall InputHandleChatScroll(D2UIMouseMsgStrc * pMsg) {
    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
    if (pMsg->uLParam.nLParam & 0x40000000U) {
      return;
    }

    switch (pMsg->nWParam) {
      case 0x26:
        {
          RestoreFromHistory();
          ScrollHistory(1);
          break;
        }
      case 0x28:
        {
          ScrollHistory(-1);
          RestoreFromHistory();
          return;
        }
    }
}

bool __fastcall IsWideStringASCII(uint16_t * wszText) {
    int i;
    int32_t nLength = D2Lang::Unicode::UNISYS::strlen(wszText);
    for (i = 0; i < nLength; i++) {
      if ((uint16_t)wszText[nLength] > 0xff) {
        return false;
      }
    }

    return true;
}

void __stdcall InitHistoryIndices() {
    gnChatHistoryReadIndex = 7;
    gnChatHistoryWriteIndex = 7;
    gnChatHistoryScrollIndex = 0;
    gnChatHistoryFillCount = 0;
    gnChatInputTextCursorPosition = 0;
}

static char * sExtractWhisperTarget(char * szText) {
    char* pszWhisperName;
    char* pszStarPos = Storm::Source::SSTR::SStrChr(szText, '*');
    if (!(!pszStarPos || (pszWhisperName = pszStarPos + 1 , pszStarPos[1] == '\0'))) {
      return pszWhisperName;
    }

    pszWhisperName = szText;
    return pszWhisperName;
}

static void sExtractWhisperPrefix(char * szInput, char * szOutPrefix) {
    if (*szInput == '*') {
      Storm::Source::SSTR::SStrCopy(szOutPrefix, szInput, 0x7fffffff);
      return;
    }

    {
      char* pStar;
      pStar = Storm::Source::SSTR::SStrChr(szInput, '*');
      if (pStar) {
        memcpy(szOutPrefix, szInput, (intptr_t)pStar - (intptr_t)szInput);
        szOutPrefix[(intptr_t)pStar - (intptr_t)szInput] = '\0';
        return;
      }
    }
    Storm::Source::SSTR::SStrCopy(szOutPrefix, szInput, 0x7fffffff);
}

void __stdcall ClearInput() {
    memset(gwszChatInputText, 0, sizeof(gwszChatInputText));
    gnChatInputTextCursorPosition = 0;
    gnChatInputTextLength = 0;
}

// Routes incoming BNet chat packet by type - handles whispers, emotes, broadcasts, system messages
BOOL __stdcall ProcessBattleNetMessage() {
    D2BNetClientCallbacksStrc* pCallbacks = ClientModeInGame::GetBNetClientCallbacks();
    if (!pCallbacks) {
      return 0;
    }

    int nMessageType;
    D2BNetChatEventStrc sChatEvent;
    if (!pCallbacks->pfnDequeueMessage(&nMessageType, &sChatEvent)) {
      return 0;
    }

    if (!nMessageType) {
      uint16_t wszPrefixW[340];
      uint16_t wszMessageW[340];
      uint16_t wszFormatted[340];
      Fog::File::CONTAINER_InitializeBuffer(wszPrefixW, 2, 0x154, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      Fog::File::CONTAINER_InitializeBuffer(wszMessageW, 2, 0x154, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      Fog::File::CONTAINER_InitializeBuffer(wszFormatted, 2, 0x154, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      int nEventId = sChatEvent.nEventId;
      char* szSender = sChatEvent.szUserAndText;
      char* szText = szSender + strlen(szSender) + 1;
      ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
      if (pIgnoreList->CheckIgnored(szSender)) {
        return 1;
      }

      ::IgnoreList* pAccountIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
      if (pAccountIgnoreList->CheckAccountNameIgnored(szText)) {
        return 1;
      }

      switch (nEventId) {
        case 4:
        case 6:
        case 10: {
          char szWhisperPrefix[340];
          char szSenderLabel[340];
          sExtractWhisperPrefix(szSender, szWhisperPrefix);
          if (szWhisperPrefix[0] && (szWhisperPrefix[0] != '*' || strcmp(sExtractWhisperTarget(szWhisperPrefix), sExtractWhisperTarget(szSender)))) {
            sprintf(szSenderLabel, "%s (*%s)", szWhisperPrefix, sExtractWhisperTarget(szSender));
          } else {
            sprintf(szSenderLabel, "%s", szWhisperPrefix);
          }

          D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszPrefixW, szSenderLabel, 0x154);
          D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszMessageW, szText, 0x154);
          wszPrefixW[0x153] = L'\0';
          wszMessageW[0x153] = L'\0';
          if (nEventId == 10) {
            D2Lang::Unicode::UNISYS::sprintf(0x153, wszFormatted, D2Lang::StrTable::strtable::GetLocaleString(0x14d5), wszPrefixW, wszMessageW);
          } else {
            D2Lang::Unicode::UNISYS::sprintf(0x153, wszFormatted, D2Lang::StrTable::strtable::GetLocaleString(0x14d4), wszPrefixW, wszMessageW);
          }
          wszFormatted[0x153] = L'\0';
          Text::PrintGameString(wszFormatted, 2);
          break;
        }
        case 1:
        case 2:
        case 3:
        case 5:
        case 7:
        case 9:
        case 0x15:
        case 0x16:
        case 0x17:
          break;
        default: {
          char szHeader[20];
          strcpy(szHeader, "<BattleNet>: ");
          D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszPrefixW, szHeader, 0x154);
          D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszMessageW, szText, 0x154);
          wszPrefixW[0x153] = L'\0';
          wszMessageW[0x153] = L'\0';
          if (D2Lang::Unicode::UNISYS::strlen(wszMessageW) + D2Lang::Unicode::UNISYS::strlen(wszPrefixW) >= 0x154) {
            int nPrefixLength = D2Lang::Unicode::UNISYS::strlen(wszPrefixW);
            if (nPrefixLength < 0x153) {
              wszMessageW[0x153 - nPrefixLength] = L'\0';
            } else {
              wszMessageW[0] = L'\0';
            }
          }

          D2Lang::Unicode::UNISYS::toUnicode(wszPrefixW, wszMessageW);
          wszPrefixW[0x153] = L'\0';
          Text::PrintGameString(wszPrefixW, 3);
          break;
        }
      }
    }

    return 1;
}

static BOOL sHandleResignCommand(char * szInput, char * szCommandName) {
    char szUsageMessage[256];
    MessageStrc sUsageMessage;
    char* pScan;
    int nStrLen;
    nStrLen = (int)strlen(szCommandName);
    int32_t nCompareResult = sCompareCaseInsensitive(szInput, szCommandName);
    if (nCompareResult || szInput[(int)nStrLen] != ' ' && szInput[(int)nStrLen] != '\0') {
      return 0;
    }

    char szDelimiter[] = " ";
    int nCopyCount = 0;
    for (pScan = strtok(szInput, szDelimiter); pScan && nCopyCount < 2; pScan = strtok(nullptr, szDelimiter)) {
      nCopyCount++;
    }

    if (nCopyCount != 1) {
      sUsageMessage.messageType = 4;
      sUsageMessage.messageColor = 3;
      sprintf(szUsageMessage, "<BattleNet>: Correct usage is: %s", szCommandName);
      pScan = szUsageMessage;
      char* pdwMsgDst = sUsageMessage.message;
      memcpy(pdwMsgDst, pScan, sizeof(sUsageMessage.message));
      Text::ProcessChatMessage(&sUsageMessage);
      return 1;
    }

    D2BNetClientCallbacksStrc* pCallbacks = ClientModeInGame::GetBNetClientCallbacks();
    if (pCallbacks) {
      pCallbacks->pfnSendChatCommand((uint8_t*)szInput);
    }

    return 1;
}

static BOOL __stdcall sHandleWhisperCommand(int32_t bInGame, char * szInput, char * szCommandName) {
    static char gszChatWhisperTargetName[2] = " ";

    D2BNetClientCallbacksStrc* pCallbacks;
    char szMessageText[256];
    MessageStrc sChatMessage;
    char szTargetName[256];
    D2ChatPacketBuildStrc sWhisperPacket;
    char cScanChar;
    char* pScan;
    int nStrLen;
    nStrLen = (int)strlen(szCommandName);
    int32_t nCompareResult;
    nCompareResult = sCompareCaseInsensitive(szInput, szCommandName);
    if (nCompareResult || szInput[(int)nStrLen] != ' ' && szInput[(int)nStrLen] != '\0') {
      return 0;
    }

    pScan = szInput;
    do {
      cScanChar = *pScan;
      pScan[(intptr_t)&sWhisperPacket + (0x10 - (intptr_t)szInput)] = cScanChar;
      pScan++;
    } while (cScanChar != '\0');

    pScan = strtok(szInput, gszChatWhisperTargetName);
    int nTokenCount;
    nTokenCount = 0;
    D2RosterStrc* pRoster;
    while (pScan) {
      nTokenCount++;
      if (nTokenCount == 2) {
        strcpy(szTargetName, pScan);
      } else if (nTokenCount == 3) {
        pScan += (intptr_t)&sWhisperPacket + (0x10 - (intptr_t)szInput);
        strcpy(szMessageText, pScan);
        break;
      }

      pScan = strtok(nullptr, gszChatWhisperTargetName);
    }

    if (nTokenCount != 3) {
      sChatMessage.messageType = 4;
      sChatMessage.messageColor = 3;
      sprintf(sWhisperPacket.szMsg + 0xd, "<BattleNet>: Correct usage is: %s (name) (message)", szCommandName);
      pScan = sWhisperPacket.szMsg + 0xd;
      char* pdwMsgDst = sChatMessage.message;
      memcpy(pdwMsgDst, pScan, sizeof(sChatMessage.message));
      Text::ProcessChatMessage(&sChatMessage);
      return 1;
    }

    if (bInGame) {
      for (pRoster = GAME::Roster::GetNextRosterPlayer(nullptr); pRoster; pRoster = GAME::Roster::GetNextRosterPlayer(pRoster)) {
        nTokenCount = _stricmp(GAME::Roster::GetRosterName(pRoster), szTargetName);
        if (!nTokenCount) {
          strncpy(sWhisperPacket.szMsg, szMessageText, sizeof(sWhisperPacket.szMsg) - 1);
          sWhisperPacket.szMsg[0xff] = '\0';
          nTokenCount = 0;
          do {
            cScanChar = szTargetName[nTokenCount];
            sWhisperPacket.szTarget[nTokenCount] = cScanChar;
            nTokenCount++;
          } while (cScanChar != '\0');

          sWhisperPacket.nIMEMode = (uint8_t)gnLanguageCode;
          sWhisperPacket.nMsgType = '\x02';
          sWhisperPacket.nCmd = '\x15';
          GAME::Msg::D2GSSendChat(&sWhisperPacket);
          return 1;
        }
      }
    }
    sprintf(szInput, "%s %s %s", szCommandName, szTargetName, szMessageText);
    pCallbacks = ClientModeInGame::GetBNetClientCallbacks();
    if (pCallbacks) {
      pCallbacks->pfnSendChatCommand((uint8_t*)szInput);
    }

    return 1;
}

static void __stdcall sExtractCommandParameter(int32_t nMaxLength, char * szInput, char * szOutParam) {
    char* pSpace = Storm::Source::SSTR::SStrChr(szInput, ' ');
    if (pSpace) {
      Storm::Source::SSTR::SStrCopy(szOutParam, pSpace + 1, nMaxLength);
      return;
    }

    *szOutParam = '\0';
}

// Process chat commands (/fps, /framerate, /players, /nopickup, /ignore, /unignore, /filtermsg, /msg, /help,
// etc.). Parses command, checks game state, executes handler or sends message via D2GSSendChat. Stack[0x8]
// nInputOffset is reused as the parse cursor: it is overwritten with pszInputBase + nInputOffset; the caller
// passes the count of leading spaces it skipped.
static void __thiscall ChatCommandProcessor(uint16_t * pwInputMessage, char * pszInputBase, int32_t nInputOffset) {
    D2ChatPacketBuildStrc sChatPacket;
    memset(sChatPacket.szMsg, 0, sizeof(sChatPacket.szMsg));
    sChatPacket.nIMEMode = (uint8_t)gnLanguageCode;
    char* pszInput = pszInputBase + nInputOffset;
    char* pszCursor = pszInput;
    if (!_stricmp(pszInput, "/fps")) {
      GAME::Rendering::StatListResetIfNotUpdating();
      ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
      return;
    }
    if (!_stricmp(pszInput, "/framerate")) {
      GAME::Rendering::ResetStats();
      ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
      return;
    }
    if (!_strnicmp(pszInput, "/players", 8)) {
      if (GAME::Game::GetD2GSGameType() == GAMETYPE_SINGLEPLAYER || GAME::Game::GetD2GSGameType() == GAMETYPE_SINGLEPLAYER_UNCAPPED
          || GAME::Game::GetD2GSGameType() == GAMETYPE_OBNET_HOST || GAME::Game::GetD2GSGameType() == GAMETYPE_LAN_HOST) {
        int nPlayers = atoi(pszInput + 8);
        nPlayers = min(max(nPlayers, 1), 8);

        D2Game::PLAYER::Player::CommandPlayersX(nPlayers);
        sprintf(pszInput, "players set to %d", nPlayers);
      }
    }

    if (!_stricmp(pszInput, "/nopickup")) {
      GAME::Select::gbSuppressItemSelection = !GAME::Select::gbSuppressItemSelection;
    } else if (!_stricmp(pszInput, "soundchaosdebug")) {
      Sound::SoundChaosDebug();
    } else {
      sChatPacket.nMsgType = 1;
      sChatPacket.nCmd = 0x15;
      sChatPacket.nIMEMode = (uint8_t)gnLanguageCode;
      if (!gbChatInputEnabled || IsWideStringASCII(pwInputMessage)) {
        if (ParseCommand(&pszCursor, &sChatPacket.nMsgType, sChatPacket.szTarget) && !sChatPacket.nMsgType) {
          sChatPacket.nCmd = 0x14;
        }

        pszInput = pszCursor;
      }

      if (!sCompareCaseInsensitive(pszInput, "/ignorepersist")) {
        ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
        D2Common::Chat::Ignorelist::GetIgnorelist()->SavePersistentSetting(!pIgnoreList->GetPersistentSetting());
        uint16_t wszText[0x104];
        Fog::File::CONTAINER_InitializeBuffer(wszText, 2, 0x104, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        D2Lang::toUnicode(wszText, "<BattleNet>: ", sizeof(wszText));
        pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
        if (pIgnoreList->GetPersistentSetting()) {
          D2Lang::Unicode::UNISYS::toUnicode(wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba1));
        } else {
          D2Lang::Unicode::UNISYS::toUnicode(wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba2));
        }

        Text::PrintGameString(wszText, 3);
      } else if (!sCompareCaseInsensitive(pszInput, "/ignore ") || !sCompareCaseInsensitive(pszInput, "/squelch ")) {
        uint16_t wszText[0x208];
        Fog::File::CONTAINER_InitializeBuffer(wszText, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        uint16_t wszLine[0x208];
        Fog::File::CONTAINER_InitializeBuffer(wszLine, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        uint16_t wszName[0x22];
        Fog::File::CONTAINER_InitializeBuffer(wszName, 2, 0x22, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        char szName[0x11];
        sExtractCommandParameter(sizeof(szName), pszInput, szName);
        if (Storm::Source::SSTR::SStrCmpI(&szName[1], ClientModeInGame::D2IniData_client->szLastBnetAccount, 0x7fffffff)) {
          D2Lang::toUnicode(wszLine, "<BattleNet>: ", _countof(wszLine));
          D2Lang::toUnicode(wszName, szName, _countof(wszName));
          ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
          if (pIgnoreList->AddByPattern(szName)) {
            D2Lang::Unicode::UNISYS::sprintf(0x208, wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba3), wszName);
          } else {
            D2Lang::Unicode::UNISYS::sprintf(0x208, wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba4), wszName);
          }

          D2Lang::Unicode::UNISYS::toUnicode(wszLine, wszText);
        }

        Text::PrintGameString(wszLine, 3);
      } else if (!sCompareCaseInsensitive(pszInput, "/unignore ") || !sCompareCaseInsensitive(pszInput, "/unsquelch ")) {
        uint16_t wszText[0x208];
        Fog::File::CONTAINER_InitializeBuffer(wszText, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        uint16_t wszLine[0x208];
        Fog::File::CONTAINER_InitializeBuffer(wszLine, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        uint16_t wszName[0x22];
        Fog::File::CONTAINER_InitializeBuffer(wszName, 2, 0x22, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        char szName[0x11];
        sExtractCommandParameter(sizeof(szName), pszInput, szName);
        D2Lang::toUnicode(wszLine, "<BattleNet>: ", _countof(wszLine));
        D2Lang::toUnicode(wszName, szName, _countof(wszName));
        ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
        if (pIgnoreList->RemoveByPattern(szName)) {
          D2Lang::Unicode::UNISYS::sprintf(0x208, wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba5), wszName);
        } else {
          D2Lang::Unicode::UNISYS::sprintf(0x208, wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba6), wszName);
        }

        D2Lang::Unicode::UNISYS::toUnicode(wszLine, wszText);
        Text::PrintGameString(wszLine, 3);
      } else if (!sCompareCaseInsensitive(pszInput, "/filtermsg ")) {
        uint16_t wszText[0x208];
        Fog::File::CONTAINER_InitializeBuffer(wszText, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        char szFilter[0x104];
        sExtractCommandParameter(sizeof(szFilter), pszInput, szFilter);
        D2Lang::toUnicode(wszText, "<BattleNet>: ", _countof(wszText));
        ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
        if (pIgnoreList->AddByAccountName(szFilter)) {
          D2Lang::Unicode::UNISYS::toUnicode(wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba7));
        } else {
          D2Lang::Unicode::UNISYS::toUnicode(wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba8));
        }

        Text::PrintGameString(wszText, 3);
      } else if (!sCompareCaseInsensitive(pszInput, "/unfiltermsg ")) {
        uint16_t wszText[0x104];
        Fog::File::CONTAINER_InitializeBuffer(wszText, 2, 0x104, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        char szFilter[0x104];
        sExtractCommandParameter(sizeof(szFilter), pszInput, szFilter);
        D2Lang::toUnicode(wszText, "<BattleNet>: ", sizeof(wszText));
        ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
        if (pIgnoreList->RemoveByAccountName(szFilter)) {
          D2Lang::Unicode::UNISYS::toUnicode(wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2ba9));
        } else {
          D2Lang::Unicode::UNISYS::toUnicode(wszText, D2Lang::StrTable::strtable::GetLocaleString(0x2baa));
        }

        Text::PrintGameString(wszText, 3);
      } else if (sChatPacket.nMsgType == 3 && (!gbChatInputEnabled || IsWideStringASCII(pwInputMessage))) {
        if (!sHandleWhisperCommand(1, pszInput, "/msg")
            && !sHandleWhisperCommand(1, pszInput, "/m")
            && !sHandleWhisperCommand(1, pszInput, "/whisper")
            && !sHandleWhisperCommand(1, pszInput, "/w")
            && !sHandleResignCommand(pszInput, "/help")
            && !sHandleResignCommand(pszInput, "/?")) {
          D2BNetClientCallbacksStrc* pBNetCallbacks = ClientModeInGame::GetBNetClientCallbacks();
          if (pBNetCallbacks) {
            pBNetCallbacks->pfnSendChatCommand((uint8_t*)pszInput);
          }
        }
      } else if (D2Lang::Unicode::UNISYS::strlen(pwInputMessage) > 0) {
        memcpy(sChatPacket.szMsg, pszInput, sizeof(sChatPacket.szMsg) - 1);
        sChatPacket.szMsg[sizeof(sChatPacket.szMsg) - 1] = '\0';
        GAME::Msg::D2GSSendChat(&sChatPacket);
      }
    }

    ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
}

static inline BOOL UNICODE_IsWhitespace(const uint16_t * pwChar) {
    if (*pwChar < 0x100) {
      return isspace(*pwChar);
    }

    return 0;
}

void __stdcall InputHandleChatCharInput(D2UIMouseMsgStrc * pMsg) {
    if (gnChatInputTextLength < 1) {
      return;
    }

    int nTextLength = D2Lang::Unicode::UNISYS::strlen(gwszChatInputText);
    switch (pMsg->nWParam) {
      case 8:
        if (gnChatInputTextCursorPosition > 0) {
          gnChatInputTextCursorPosition--;
          gwszChatInputText[gnChatInputTextCursorPosition] = L'\0';
        }
        break;
      case 0x1b:
        ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
        break;
      case 0xd: {
        int nScanIdx = 0;
        while (UNICODE_IsWhitespace(&gwszChatInputText[nScanIdx])) {
          nScanIdx++;
        }

        if (!D2Lang::Unicode::UNISYS::strlen(gwszChatInputText + nScanIdx)) {
          ui::SetUIFlag(UI_CHATBOX, UI_RESET, 0);
          break;
        }

        AddToHistory(gwszChatInputText + nScanIdx);
        char szMultiByteText[260];
#define CHAT_INPUT_TO_MULTIBYTE() WideCharToMultiByte(0, 0x250, (LPCWSTR)gwszChatInputText, -1, szMultiByteText, 0x100, (LPCSTR)0x0, (LPBOOL)0x0)
        CHAT_INPUT_TO_MULTIBYTE();
        ChatCommandProcessor(gwszChatInputText, szMultiByteText, nScanIdx);
        break;
      }
      default: {
        if (!gbChatInputEnabled && !D2Win::Src::D2WinFont::IsFontCharacterValid((uint8_t)pMsg->nWParam)) {
          break;
        }
        if (gnChatInputTextCursorPosition >= 0xff || nTextLength >= 0xff) {
          break;
        }

        int32_t nSavedFont = D2Win::Src::D2WinFont::SetAndReturnLastFont(0xd);
        uint32_t nWrapLineCount;
        D2TextLineStrc* pWrapList = D2Win::Src::D2WinFont::WordWrapString(gwszChatInputText, (int*)&nWrapLineCount, ui::ScreenSizeX - 0x109);
        int nLineWidth = 0;
        for (D2TextLineStrc* pLine = pWrapList; pLine;) {
          D2TextLineStrc* pNext = pLine->pNext;
          nLineWidth = D2Win::Src::D2WinFont::DrawText0(pLine->wszLine);
          pLine = pNext;
        }

        D2Win::Src::D2WinFont::FreeWordWrapList((void**)&pWrapList->wszLine);
        if (nWrapLineCount <= 3 && (nWrapLineCount != 3 || nLineWidth <= ui::ScreenSizeX - 0x113)) {
          gwszChatInputText[nTextLength] = (uint16_t)pMsg->nWParam;
          pWrapList = D2Win::Src::D2WinFont::WordWrapString(gwszChatInputText, (int*)&nWrapLineCount, ui::ScreenSizeX - 0x109);
          nLineWidth = 0;
          for (D2TextLineStrc* pLine = pWrapList; pLine;) {
            D2TextLineStrc* pNext = pLine->pNext;
            nLineWidth = D2Win::Src::D2WinFont::DrawText0(pLine->wszLine);
            pLine = pNext;
          }

          D2Win::Src::D2WinFont::FreeWordWrapList((void**)&pWrapList->wszLine);
          if (nWrapLineCount != 3 || nLineWidth < ui::ScreenSizeX - 0x113) {
            gnChatInputTextCursorPosition++;
          }
        }

        D2Win::Src::D2WinFont::SetAndReturnLastFont(nSavedFont);
        break;
      }
    }

    pMsg->bHandled = 1;
    pMsg->dwResult = 0;
    Storm::SMsgBreakHandlerChain(pMsg);
}

void StaticInitGwszChatInputText() {
    for (size_t i = 0; i < sizeof(gwszChatInputText) / sizeof(gwszChatInputText[0]); ++i) {
      gwszChatInputText[i] = 0;
    }
}

void StaticInitGaChatHistoryBuffer() {
    for (int nEntry = 0; nEntry < (int)_countof(gaChatHistoryBuffer); nEntry++) {
      for (int nChar = 0; nChar < (int)_countof(gaChatHistoryBuffer[0]); nChar++) {
        gaChatHistoryBuffer[nEntry][nChar] = 0;
      }
    }
}

void StaticInitGwcIMECompositionString() {
    for (int iFill = 0; iFill < (int)_countof(gwcIMECompositionString); iFill++) {
      gwcIMECompositionString[iFill] = L'\0';
    }
}

void StaticInitGwcImeCompositionBuffer() {
    for (int iFill = 0; iFill < (int)_countof(gwcImeCompositionBuffer); iFill++) {
      gwcImeCompositionBuffer[iFill] = L'\0';
    }
}

} // namespace D2Client::UI::Chat
