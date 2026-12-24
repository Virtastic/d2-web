#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Record.h"
#include "Source/D2Client/Game/SCmd.h"
#include "Source/D2Client/Message.h"
#include "Source/D2Client/UI/Automap.h"
#include "Source/D2Client/UI/Draw.h"
#include "Source/D2Client/UI/Path.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Net/D2Net.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/ClientModeInGame.data.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/Game/Game.data.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2MCPClient/D2MCPClient.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(D2IniConfigStrc * pD2IniConfig);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdUnknownArgCallback
#define D2_DEFINED_FN_pfnSCmdUnknownArgCallback
typedef int (__stdcall *pfnSCmdUnknownArgCallback)(char * szArg);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdErrorCallback
#define D2_DEFINED_FN_pfnSCmdErrorCallback
typedef int32_t (__stdcall *pfnSCmdErrorCallback)(uint32_t * pErrorInfo);
#endif
#ifndef D2_DEFINED_FN_WndProcB
#define D2_DEFINED_FN_WndProcB
typedef LRESULT (__stdcall *WndProcB)(HWND hWnd, uint32_t uMsg, WPARAM wParam, LPARAM lParam);
#endif
#ifndef D2_DEFINED_FN_fpGameLoopFunction
#define D2_DEFINED_FN_fpGameLoopFunction
typedef uint32_t (__stdcall *fpGameLoopFunction)(uint32_t nTickIndex);
#endif

static ARGLIST gaClientCmdLineArgs[8] = {
    {
        /* .dwFlags = */ 0x0,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"\?",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineShowHelpIfNotDeveloper
    },
    {
        /* .dwFlags = */ 0x0,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"h",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineShowHelpIfNotDeveloper
    },
    {
        /* .dwFlags = */ 0x0,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"help",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineShowHelpIfNotDeveloper
    },
    {
        /* .dwFlags = */ 0x20000,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"set",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineSaveDefaultCommandLine
    },
    {
        /* .dwFlags = */ 0x20000,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"mode",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineSetAppMode
    },
    {
        /* .dwFlags = */ 0x0,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"c",
        /* .pfnCallback = */ &D2Client::WinMainTestMemoryAccess
    },
    {
        /* .dwFlags = */ 0x0,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"r",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineStopRecordingSetFlags
    },
    {
        /* .dwFlags = */ 0x0,
        /* .dwId = */ 0xffffffff,
        /* .szName = */ (char*)"p",
        /* .pfnCallback = */ &D2Client::ClientModeInGame::CmdLineEnableRecording
    }
};
static BOOL gbQuitGame = 0x1;
static eD2ClientAppMode gClientAppModeQueue[5] = {};
static uint32_t gnClientAppModeQueueState = 0;
static int gClientAppModeQueueCounter = 0;
static LPCSTR gpszCmdLineCaptionStr = 0;

namespace D2Client::ClientModeInGame {

void __fastcall ClientAppModeQueue(eD2ClientAppMode eAppMode) {
    if (gClientAppModeQueueCounter >= 5) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xaa);
      exit(-1);
    }

    gClientAppModeQueue[gClientAppModeQueueCounter] = eAppMode;
    gClientAppModeQueueCounter++;
}

eD2ClientAppMode __stdcall GetCurrentAppMode() {
    if (!gClientAppModeQueueCounter) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb4);
      exit(-1);
    }

    eD2ClientAppMode eAppMode = gClientAppModeQueue[0];
    gClientAppModeQueueCounter--;
    gClientAppModeQueue[0] = gClientAppModeQueue[1];
    gClientAppModeQueue[1] = gClientAppModeQueue[2];
    gClientAppModeQueue[2] = gClientAppModeQueue[3];
    return eAppMode;
}

// If first time and user != "rseis", show MessageBox with available command-line options text.
BOOL __stdcall CmdLineShowHelpIfNotDeveloper(CMDPARAMS * pParams, char * szCmdLine) {
    char szUserName[16];
    DWORD dwUserNameSize;
    if (!gnClientAppModeQueueState) {
      int32_t nCmpResult;
      gnClientAppModeQueueState = 1;
      dwUserNameSize = 0xf;
      GetUserNameA(szUserName, &dwUserNameSize);
      nCmpResult = Storm::Source::SSTR::SStrCmp(szUserName, "rseis", 0x7fffffff);
      if (nCmpResult) {
        MessageBoxA(nullptr, "Available command line options:\n  -set[default command line]\t\tSet new default command line string\n  -lng[lngfile]\t\t\tUse \"lngfile\" for language resources\n", gpszCmdLineCaptionStr, 0);
      }
    }

    return 0;
}

} // namespace D2Client::ClientModeInGame

namespace D2Client {

BOOL __stdcall WinMainTestMemoryAccess(CMDPARAMS * pParams, char * szCmdLine) {
    uint8_t* pPage;
    uint8_t* pMemory = (uint8_t*)D2_ALLOC_AT(0x6000000, ".\\CORE\\WINMAIN.CPP", 0x121);
    for (pPage = pMemory; pPage < pMemory + 0x6000000; pPage += 0x1000) {
      *pPage = 0;
    }

    D2_FREE_AT(pMemory, ".\\CORE\\WINMAIN.CPP", 0x124);
    return 1;
}

} // namespace D2Client

namespace D2Client::ClientModeInGame {

BOOL __stdcall CmdLineStopRecordingSetFlags(CMDPARAMS * pParams, char * szCmdLine) {
    GAME::Record::StopRecordingSetFlags();
    return 1;
}

// Cmdline option handler to enable game recording (calls Game::Record::SetupRecording).
BOOL __stdcall CmdLineEnableRecording(CMDPARAMS * pParams, char * szCmdLine) {
    GAME::Record::InitRecording();
    return 1;
}

// Callback wrapper to show command-line help message box.
int __stdcall CmdLineShowHelpCallback(uint32_t dwUnused) {
    CmdLineShowHelpIfNotDeveloper(nullptr, nullptr);
    return 0;
}

void __stdcall CmdLineCallbackShowHelp(uint32_t * pnErrorCode) {
    CmdLineShowHelpIfNotDeveloper(nullptr, nullptr);
}

// "-set" command-line callback: saves the option's string value with SRegSaveString("Diablo II", "Default Command Line") and returns its result.
BOOL __stdcall CmdLineSaveDefaultCommandLine(CMDPARAMS * pParams, char * szCmdLine) {
    int32_t bSaved = Storm::Source::SReg::SRegSaveString("Diablo II", "Default Command Line", 0, pParams->uValue.szStringValue);
    return bSaved;
}

// App-mode command-line callback: matches the option's string value case-insensitively against
// gaClientModeHandlerTable and sets gdwAppMode on a hit (returns TRUE). Otherwise, once, shows the
// command-line help box (skipped for user name "rseis") and returns FALSE.
BOOL __stdcall CmdLineSetAppMode(CMDPARAMS * pParams, char * szCmdLine) {
    static char * gaClientModeHandlerTable[7] = { nullptr, nullptr, (char*)"Game", nullptr, nullptr, nullptr, nullptr };

    int nNameCmp;
    char szUserName[16];
    CMDPARAMS* pEntry = pParams;
    eD2ClientAppMode eAppMode = 0;
    do {
      if (gaClientModeHandlerTable[eAppMode]) {
        nNameCmp = _stricmp(gaClientModeHandlerTable[eAppMode], pEntry->uValue.szStringValue);
        if (!nNameCmp) {
          gdwAppMode = eAppMode;
          return 1;
        }
      }

      eAppMode += APPMODE_CONTINUE;
    } while (eAppMode < eD2ClientAppMode_ns::APPMODE_COUNT);

    if (!gnClientAppModeQueueState) {
      int32_t nCmpResult;
      gnClientAppModeQueueState = 1;
      pParams = (CMDPARAMS*)0xf;
      GetUserNameA(szUserName, (LPDWORD)&pParams);
      nCmpResult = Storm::Source::SSTR::SStrCmp(szUserName, "rseis", 0x7fffffff);
      if (nCmpResult) {
        MessageBoxA(nullptr, "Available command line options:\n  -set[default command line]\t\tSet new default command line string\n  -lng[lngfile]\t\t\tUse \"lngfile\" for language resources\n", gpszCmdLineCaptionStr, 0);
      }
    }

    return 0;
}

// LoadDataForGameAndSetupServer: registers cmdline options, loads core data, parses default command line from
// registry, ensures Save::szSaveCharacterName (username or "noname").
BOOL __stdcall LoadDataForGameAndInitServer(D2IniConfigStrc * D2IniData) {
    static fnCmdLineOptionInit gCmdLineOptionTable[1] = { &D2Client::GAME::Game::RegisterCmdLineLngOption };

    BOOL gotUserName;
    char defaultCmdLine[260];
    Storm::Source::SCmdRegisterArgList(gaClientCmdLineArgs, 8);
    uint32_t optionIndex = 0;
    do {
      gotUserName = (*gCmdLineOptionTable[optionIndex])();
      if (!gotUserName) {
        return 0;
      }

      optionIndex++;
    } while (optionIndex < 1);

    gotUserName = GAME::Game::LoadDataForGame(D2IniData);
    if (!gotUserName) {
      return 0;
    }

    int32_t bRegReadOk = Storm::Source::SReg::SRegLoadString("Diablo II", "Default Command Line", 0, defaultCmdLine, sizeof(defaultCmdLine));
    if (bRegReadOk) {
      Storm::Source::SCmdProcess(defaultCmdLine, 0, (pfnSCmdUnknownArgCallback)CmdLineShowHelpCallback, (pfnSCmdErrorCallback)CmdLineCallbackShowHelp);
    }

    D2IniData = (D2IniConfigStrc*)0xf;
    if (D2Game::Save::szSaveCharacterName[0] != '\0') {
      return 1;
    }

    gotUserName = GetUserNameA(D2Game::Save::szSaveCharacterName, (LPDWORD)&D2IniData);
    if (gotUserName) {
      return 1;
    }

    wsprintfA(D2Game::Save::szSaveCharacterName, "%s", "noname");
    return 1;
}

D2IniConfigStrc * __stdcall D2IniDataGetter() {
    return D2IniData_client;
}

D2BNetClientCallbacksStrc * __stdcall GetBNetClientCallbacks() {
    return D2IniData_client->pBNetClientCallbacks;
}

char * __stdcall GetGamePasswordPart1() {
    if (D2IniData_client) {
      if (strlen(D2IniData_client->szGAMENAME) >= 1) {
        return D2IniData_client->szGAMENAME;
      }
    }

    return nullptr;
}

char * __stdcall GetGamePasswordPart2() {
    if (D2IniData_client) {
      if (strlen(D2IniData_client->szGamePassword) >= 1) {
        return D2IniData_client->szGamePassword;
      }
    }

    return nullptr;
}

char * __stdcall GetGamePasswordPart3() {
    if (D2IniData_client) {
      if (strlen(D2IniData_client->szSERVERIP) >= 1) {
        return D2IniData_client->szSERVERIP;
      }
    }

    return nullptr;
}

uint32_t __stdcall IsHardcoreCharacter() {
    return (uint8_t)(char)D2IniData_client->eCTEMP_eD2PlayerStatus & 4;
}

void __stdcall SetCharacterDied() {
    D2IniData_client->eCTEMP_eD2PlayerStatus |= PLAYERSTATUS_Died;
}

void __fastcall SetExitVar1(BOOL bResult) {
    gbQuitGame = bResult;
}

// Client app-mode entry. Init memory/UI, load language + string tables, init TXT tables, then run pfModes[] loop. Returns to launcher based on quit/game type.
int32_t __stdcall AppModeClientReturnAppMode(HMODULE hModule, D2IniConfigStrc * pIniData) {
    static fnClientAppModeProc pfModes[7] = { nullptr, nullptr, &D2Client::GAME::Game::PfModesEnterGame, &D2Client::GAME::Game::PfModesSave, &D2Client::GAME::Game::PfModesExitGame, &D2Client::ClientModeInGame::QServerStartServer, &D2Client::ClientModeInGame::QServerShutdownServer };
    static char gszModuleFileName[260] = {};

    D2IniConfigStrc* pIniDataSlot;
    D2IniData_client = pIniData;
    Fog::Memory::InitMemoryManagers(nullptr);
    Fog::Memory::SetPoolIdForMemoryManager(nullptr, 1);
    GetModuleFileNameA(hModule, gszModuleFileName, sizeof(gszModuleFileName));
    BOOL bIsExpansion = LoadDataForGameAndInitServer(pIniData);
    if (!bIsExpansion) {
      return 0;
    }

    D2Win::D2GFX::UIInit();
    D2Win::D2GFX::InitSetWndProcBGlobalPointer((::WndProcB)_Message::WndProcB);
    bIsExpansion = Fog::D2CheckExpansionGame();
    int bStringsLoaded = D2Lang::StrTable::strtable::TablesLoadStrings(D2Win::Src::D2WinArchive::GetMemoryPool(), nullptr, bIsExpansion);
    if (!bStringsLoaded) {
      return 0;
    }

    D2Lang::StrTable::strtable::TablesGetLangAbbreviation((char*)&pIniDataSlot, 0);
    D2Common::DATATBLS::DataTbls::InitTxtFiles(D2Win::Src::D2WinArchive::GetMemoryPool(), 0, pIniData->nGAMETYPE == GAMETYPE_OBNET_HOST);
    gdwAppMode = APPMODE_SAVE;
    gbQuitGame = 1;
    do {
      gdwAppMode = (*pfModes[gdwAppMode])();
      if ((int)gdwAppMode >= 7) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x28e);
        exit(-1);
      }
      if ((int)gdwAppMode <= 0) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x28f);
        exit(-1);
      }
    } while (gdwAppMode != APPMODE_CONTINUE);

    /* After game it will "continue" to where it was. It cleans everything up */ D2Win::Src::D2WinMain::FreeInGameGFX();
    D2Common::DATATBLS::DataTbls::FreeTables();
    D2Lang::StrTable::strtable::StringTableFreeStringTables();
    GAME::Game::FreeLanguage();
    D2Common::Logging::ProfCore::D2ProfileDump();
    FreeQServer();
    int nReturnMode;
    if (gbQuitGame) {
      nReturnMode = 0;
    } else {
      switch (pIniData->nGAMETYPE) {
        case GAMETYPE_SINGLEPLAYER:
        case GAMETYPE_LAN_HOST:
        case GAMETYPE_LAN_JOIN:
          nReturnMode = 4;
          break;
        case GAMETYPE_BNET_BETA:
        case GAMETYPE_BNET:
        case GAMETYPE_OBNET_HOST:
        case GAMETYPE_OBNET_JOIN:
          nReturnMode = 3;
          break;
        default:
          nReturnMode = 4;
          break;
      }
    }

    return nReturnMode;
}

void StaticInitGpszCmdLineCaptionStr() {
    gpszCmdLineCaptionStr = gpszDiabloIICaption;
}

} // namespace D2Client::ClientModeInGame
