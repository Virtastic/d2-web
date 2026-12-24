#include "Source/D2Launch/D2LaunchRoot.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Launch/Src/CharSel.h"
#include "Source/D2Launch/Launcher.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2Sound/D2Sound.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2Launch/D2Launch.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2WinScrollbar.h"

#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(D2IniConfigStrc * pD2IniConfig);
#endif

namespace D2Launch {

// App mode launcher init: stash module handle and return pointer to AppModeLauncherReturnAppModeCaller.
fnAppModeRun * (__fastcall AppModeLauncherInit)(HMODULE hModule) {
    static fnAppModeRun gpfnLauncherAppModeRun = &D2Launch::MainMenus::AppModeLauncherReturnAppModeCaller;

    return &gpfnLauncherAppModeRun;
}

// Launcher app mode shutdown (no-op).
void __stdcall AppModeLauncherShutdown() {

}

BOOL __stdcall UIMenuToggleHardcoreMode(D2ControlMsg * pControlMsg) {
    MainMenus::D2IniData_launcher->eCTEMP_eD2PlayerStatus ^= PLAYERSTATUS_Hardcore;
    return 1;
}

BOOL __stdcall UIMenuDisconnectAndReturnToMainMenu(D2ControlMsg * pControlMsg) {
    Launcher::DisconnectFromBnet();
    MainMenus::UIMenuMainMenu();
    return 1;
}

BOOL __stdcall MainMenuConnectViaTCPIPAndSelectChar(D2ControlMsg * pControlMsg) {
    char cCurChar;
    MainMenus::D2IniData_launcher->nGAMETYPE = GAMETYPE_LAN_HOST;
    char* pszLocalIp = Fog::Src::Safesock::GetLocalIp();
    char* pszServerIp = MainMenus::D2IniData_launcher->szSERVERIP;
    do {
      cCurChar = *pszLocalIp;
      *pszServerIp = cCurChar;
      pszLocalIp++;
      pszServerIp++;
    } while (cCurChar != '\0');

    MainMenus::OogCurrentCharSelectionMode = CHAR_SELECTION_TCP_IP;
    MainMenus::D2IniData_launcher->eArenaFlags = ARENAFLAG_ClientUpdate;
    BOOL bHasSaveFiles = MainMenus::SaveFileFindAllSaveFiles();
    if (!bHasSaveFiles) {
      MainMenus::UIMenuCreateHeroSinglePlayer();
    } else {
      D2Sound::Src::D2SoundFast::FadeOutAllSoundEffects();
      MainMenus::FormsFreeLists();
      CharSel::UIMenuCharacterSelectAllGameTypes();
    }

    return 1;
}

BOOL __stdcall MainMenuOnPressSkipEmailAddress(D2ControlStrc * pControl) {
    Launcher::gpBNetCallbacks->pfnSendSetEmail("");
    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return 1;
}

BOOL __stdcall UIMenuMainMenuAgainThunk(D2ControlStrc * pControl) {
    MainMenus::UIMenuMainMenuAgain();
    return 1;
}

} // namespace D2Launch