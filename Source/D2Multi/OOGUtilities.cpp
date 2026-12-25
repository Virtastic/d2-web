#include "Source/D2Multi/OOGUtilities.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/mcp0x03data.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2MCPClient/D2MCPClient.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Multi/Src/ComCallback.h"
#include "Source/D2Win/D2Win.h"
#include "Source/Fog/Fog.h"
#include "Source/globals/globals.h"
#include "Source/D2Multi/D2Multi.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Multi/Src/ChatDlg.data.h"
#include "Source/D2Multi/Src/ComCallback.data.h"
#include "Source/D2Multi/OOG.h"
#include "Source/D2Multi/OOGUtilities.data.h"
#include "Source/D2Win/D2WinEditBox.h"
#include "Source/D2Win/D2WinImageEx.h"
#include "Source/D2Win/D2WinScrollbar.h"

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef D2_DEFINED_FN_ChatDlgCallback
#define D2_DEFINED_FN_ChatDlgCallback
typedef int (__stdcall *ChatDlgCallback)(D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fpD2WinEditBoxFilter
#define D2_DEFINED_FN_fpD2WinEditBoxFilter
typedef int (__stdcall *fpD2WinEditBoxFilter)(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
#endif

static FORMS_PredefinedFormStrc gtFormProfileCloseButton = {
    /* .neD2FormType = */ FORM_Button,
    /* .aParams = */ { 0x1b1, 0x1b1, 0x60, 0x20 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x13ef,
    /* .pDC6 = */ &gpLauncherImageResource2,
    /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressProfileClose,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
static FORMS_PredefinedFormStrc gtFormProfileOkButton = {
    /* .neD2FormType = */ FORM_Button,
    /* .aParams = */ { 0x29f, 0x1b1, 0x60, 0x20 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x13ee,
    /* .pDC6 = */ &gpLauncherImageResource2,
    /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressProfileOK,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
static FORMS_PredefinedFormStrc gtFormProfileLadderButton = {
    /* .neD2FormType = */ FORM_Button,
    /* .aParams = */ { 0x228, 0x1b1, 0x60, 0x20 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x14c3,
    /* .pDC6 = */ &gpLauncherImageResource2,
    /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressProfileLadder,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
static char gszOogLevelRestrictionText[4] = { '4', '\x00', '\x00', '\x00' };
static char gszOogMaxPlayersText[4] = { '4', '\x00', '\x00', '\x00' };
static int32_t gnPendingGameInfoCharIndex = -0x1;
namespace D2Multi::OOGUtilities {
uint16_t gwLastGameInfoRequestId = 0;
D2GameListEntryStrc gbLanGameListEntryNamePadding2[1000] = {};
D2GameListEntryStrc gbLanGameListEntryNamePadding[1000] = {};
char gszOOGRequestedGameName[256] = {};
::D2WinTextBox * gpOOGGameListTextBox = 0;
::D2WinTextBox * gpOogGameListDetailsPanelControl = 0;
D2ControlStrc * gpOOGJoinGameButton = 0;
D2ControlStrc * gpCtlGameListStatus = 0;
D2ControlStrc * gpOOGLobbyControl2 = 0;
::D2WinEditBox * gpOogGamePasswordEditControl = 0;
::D2WinEditBox * gpCtlGameListTop = 0;
::D2WinTextBox * gpCtlJoinGameLabel = 0;
::D2WinTextBox * pUIGameUsername = 0;
::D2WinTextBox * pUIGamePassword = 0;
::D2WinTextBox * pUIGamePlayers = 0;
D2ControlStrc * gpCtlCreateGameDlgBackground = 0;
::D2WinTextBox * gpCtlCreateGameDlgTitle = 0;
::D2WinTextBox * gpCtlGameNameLabelOrQueueStatus = 0;
::D2WinTextBox * gpCtlCreateGamePasswordLabel = 0;
::D2WinTextBox * gUIGameListServerMessageText = 0;
::D2WinTextBox * gUIGameListMaxPlayersLabel = 0;
::D2WinTextBox * gUIGameListLevelRestrictionLabel = 0;
::D2WinTextBox * gUIGameListLevelRestrictionLevelsLabel = 0;
D2ControlStrc * gUIGameListMaxPlayersInactiveImage = 0;
D2ControlStrc * gUIGameListMaxPlayersInactiveArrowButton = 0;
D2ControlStrc * gUIGameListMaxPlayersUpButton = 0;
::D2WinButton * gUIGameListMaxPlayersDownButton = 0;
D2ControlStrc * gUIGameListLevelRestrictionUpButton = 0;
::D2WinButton * gUIGameListLevelRestrictionDownButton = 0;
D2ControlStrc * gUIGameListLevelRestrictionInactiveArrowButton = 0;
D2ControlStrc * gUIGameListCreateButton = 0;
::D2WinEditBox * gpOogGameNameEditControl = 0;
::D2WinEditBox * gUIGameListGameNameEditBox = 0;
::D2WinEditBox * gUIGameListGamePasswordEditBox = 0;
::D2WinEditBox * gUIGameListMaxPlayersEditBox = 0;
::D2WinEditBox * gUILevelRestrictionEditBox = 0;
::D2WinButton * gUIGameListLevelRestrictionCheckbox = 0;
D2ControlStrc * gUIGameListLevelRestrictionInactiveImage = 0;
D2ControlStrc * gpCtlCreateGameDlgCancelButton = 0;
::D2WinButton * gUIGameListDifficultyNormalButton = 0;
::D2WinButton * gUIGameListDifficultyNightmareButton = 0;
::D2WinButton * gUIGameListDifficultyHellButton = 0;
::D2WinTextBox * gUIGameListStatusLabel = 0;
::D2WinTextBox * gUIGameListPlayerListText = 0;
::D2WinTextBox * gUIGameListActLabel = 0;
D2ControlStrc * gpProfileViewBackground = 0;
::D2WinTextBox * gpProfileViewAccountName = 0;
::D2WinTextBox * gpProfileViewSex = 0;
::D2WinTextBox * gpProfileViewLocation = 0;
::D2WinTextBox * gpProfileViewDescription = 0;
D2ControlStrc * gpProfileEditBackground = 0;
::D2WinTextBox * gpProfileEditAccountName = 0;
::D2WinEditBox * gpProfileEditSex = 0;
::D2WinEditBox * gpProfileEditLocation = 0;
::D2WinEditBox * gpProfileEditDescription = 0;
D2ControlStrc * gpProfileCloseButton = 0;
::D2WinTextBox * gUIPlayerProfileCharacterNameLabel = 0;
::D2WinTextBox * gUIPlayerProfileCharacterLevelLabel = 0;
::D2WinTextBox * gUIPlayerProfileCharacterClassLabel = 0;
::D2WinTextBox * gUIPlayerProfileExperienceLabel = 0;
D2ControlStrc * gpProfileOKButton = 0;
D2ControlStrc * gpProfileLadderButton = 0;
::D2WinTextBox * gUIPlayerProfilePlaytimeLabel = 0;
int32_t gnProfileDialogMode = 0;
::D2WinTextBox * gpChatCommandsTitle = 0;
::D2WinTextBox * gpChatCommandsTextBox = 0;
D2ControlStrc * gpChatCommandsOKButton = 0;
D2ControlStrc * gpChatCommandsBackground = 0;
uint32_t gnGameListFilterState = 0;
uint32_t gnMCPCreateGamePendingFlag = 0;
int gnFilteredGameListCount = 0;
int nGameListDifficultyFilter = 0;
uint32_t CreateGameDifflevel = 0;
char gszProfileCharacterName[16] = {};
int gnProfileUserHardcoreFlag = 0;
int gnProfileUserExpansionFlag = 0;

int __stdcall SendChatMessageWide(uint16_t * wszText) {
    char szTokenCopy[256];
    char szMultiByte[256];
    gnChatTabCompletionIndex = -1;
    if (!D2Lang::Unicode::UNISYS::strlen(wszText)) {
      return 0;
    }
    if (!pNetworkUnknown) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x12c2);
      exit(-1);
    }

    szMultiByte[0] = '\0';
    D2Lang::Unicode::UNISYS::WideToMultiByte(szMultiByte, wszText, 0x100);
    strcpy(szTokenCopy, szMultiByte);
    char szSeparators[] = " ";
    if (!strtok(szTokenCopy, szSeparators)) {
      D2Win::Src::D2WinEditBox::SetTextWide(gpChatDlgInputEditBox, nullptr);
      return 1;
    }

    return ChatDlg::SendChatMessage(szMultiByte, 0);
}

int __fastcall SetBits12To14(uint32_t * pFlags, int nValue) {
    uint32_t dwFlags = *pFlags & -28673 | nValue << 0xc;
    *pFlags = dwFlags;
    return dwFlags;
}

char * __fastcall GetStringEnd(char * szText) {
    if (!szText) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xad);
      exit(-1);
    }

    while (*szText) {
      ++szText;
    }
    return szText + 1;
}

uint32_t __fastcall CheckCharacterLevel(uint8_t * pszLevelChars) {
    uint8_t byLevelDigit = *pszLevelChars;
    int nMaxLevelDiff = (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus >> 8 & 0x1f) / 5 + 1;
    if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore) {
      if ((int)(byLevelDigit - 0x33) <= nMaxLevelDiff && byLevelDigit >= 0x33) {
        return 0;
      }

      return 1;
    }

    return (uint32_t)((int)(byLevelDigit - 0x30) > nMaxLevelDiff);
}

// AddGameToCache(pGameInfo = g_CharSelectBuffer): append one realm game to the JOIN-screen
// display cache (stride 0x3b per entry, count=nGameListDifficultyFilter). Dedups on (u16)pGameInfo[+8]=gameid.
// Copies: gameid -> gwGameListCacheEntryPort; state -> gwOOGLobbyScreenState; name -> gszLanGameListEntryName;
// description -> gszLanGameListEntryDescription. Called once per incoming MCP 0x05 game packet from JoinOrCreateGame.
void __fastcall AddGameToCache(D2McpGameInfoStrc * pGameInfo) {
    int nCount = nGameListDifficultyFilter;
    for (int nIndex = 0; nIndex < nCount; nIndex++) {
      if (gbLanGameListEntryNamePadding2[nIndex].nJoinId == (uint16_t)pGameInfo->dwGameId) {
        return;
      }
    }

    gbLanGameListEntryNamePadding2[nCount].nJoinId = (uint16_t)pGameInfo->dwGameId;
    gbLanGameListEntryNamePadding2[nCount].dwIpAddr = 0;
    gbLanGameListEntryNamePadding2[nCount].wDisplayedCount = (uint16_t)pGameInfo->nPlayerCount;
    strcpy(gbLanGameListEntryNamePadding2[nCount].szName, pGameInfo->szGameName);
    strcpy(gbLanGameListEntryNamePadding2[nCount].szDescription, pGameInfo->szGameDescription);
    nGameListDifficultyFilter = nCount + 1;
}

void __stdcall RefreshGameListDisplay() {
    char szSelectedName[256];
    char szPortText[16];
    if (!gpOOGGameListTextBox) {
      return;
    }

    uint16_t* pwszSelectedText = D2Win::Src::D2WinTextBox::GetSelectedLineText(gpOOGGameListTextBox);
    BOOL bHasSelection = FALSE;
    if (pwszSelectedText) {
      D2Lang::Unicode::UNISYS::WideToMultiByte(szSelectedName, pwszSelectedText, 0x100);
      bHasSelection = TRUE;
    }

    int32_t nScrollPos = D2Win::Src::D2WinTextBox::GetScrollPosition(gpOOGGameListTextBox);
    D2Win::Src::D2WinTextBox::ClearAllLines(gpOOGGameListTextBox);
    D2Win::Src::D2WinTextBox::ClearAllLines(gpOogGameListDetailsPanelControl);
    gnFilteredGameListCount = nGameListDifficultyFilter;
    if (!gnFilteredGameListCount) {
      return;
    }

    BOOL bNoPlayerCounts = !D2MCPClient::McpConnect::HasPeerName();
    memcpy(gbLanGameListEntryNamePadding, gbLanGameListEntryNamePadding2, nGameListDifficultyFilter * sizeof(D2GameListEntryStrc));
    for (int i = 0; i < gnFilteredGameListCount; ++i) {
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOOGGameListTextBox, gbLanGameListEntryNamePadding[i].szName);
      int32_t nLastLineIndex = D2Win::Src::D2WinTextBox::GetLastLineIndex(gpOOGGameListTextBox);
      if (!bNoPlayerCounts) {
        _itoa(gbLanGameListEntryNamePadding[i].wDisplayedCount, szPortText, 10);
        D2Win::Src::D2WinTextBox::SetLineCellTextA(gpOOGGameListTextBox, szPortText, nLastLineIndex, 1);
      }
    }

    if (bHasSelection) {
      for (int i = 0; i < gnFilteredGameListCount; ++i) {
        if (!strcmp(szSelectedName, gbLanGameListEntryNamePadding[i].szName)) {
          D2Win::Src::D2WinTextBox::SetSelectedLine(gpOOGGameListTextBox, i);
          break;
        }
      }
      D2Win::Src::D2WinTextBox::ScrollToLine(gpOOGGameListTextBox, nScrollPos);
    } else {
      D2Win::Src::D2WinTextBox::ScrollToLine(gpOOGGameListTextBox, 0);
    }
}

void __fastcall SetPendingJoinGame(char * szText, uint16_t wRequestId) {
    strncpy(gszOOGRequestedGameName, szText, sizeof(gszOOGRequestedGameName));
    gnPendingGameInfoCharIndex = (uint32_t)wRequestId;
}

void __stdcall RequestGameInfo() {
    if (gnPendingGameInfoCharIndex == -1) {
      return;
    }

    D2MCPClient::McpConnect::SendGameInfo(gszOOGRequestedGameName, (uint16_t)gnPendingGameInfoCharIndex);
    gwLastGameInfoRequestId = (uint16_t)gnPendingGameInfoCharIndex;
    gnPendingGameInfoCharIndex = -1;
}

static void sShowGameListEntryDetails(int32_t nEntryIndex) {
    if (!gpOogGameListDetailsPanelControl) {
      return;
    }

    D2GameListEntryStrc* pEntry = &gbLanGameListEntryNamePadding2[nEntryIndex];
    D2Win::Src::D2WinTextBox::ClearAllLines(gpOogGameListDetailsPanelControl);
    if (strlen(pEntry->szDescription)) {
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, pEntry->szDescription);
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, "");
    }

    D2Win::Src::D2WinTextBox::ScrollToLine(gpOogGameListDetailsPanelControl, 0);
    if (!pEntry->szName) {
      return;
    }

    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gpOogGamePasswordEditControl, pEntry->szName);
    D2Win::Src::D2WinMain::SetFocusedControl(nullptr);
}

// Displays game details in the lobby textbox. Shows game description, elapsed time (HH:MM:SS), level
// restrictions (single level or range), max players, and iterates through all players to display their names
// and levels with class-specific formatting (Amazon/Sorceress/Necromancer/Paladin/Barbarian/Druid/Assassin).
// All formatted strings are written to a 256-byte buffer before being added to the display.
void __fastcall DisplayGameDetails(D2McpGameInfoStrc * pGameInfo) {
    char szLine[256];
    if (!gpOogGameListDetailsPanelControl) {
      return;
    }

    D2Win::Src::D2WinTextBox::ClearAllLines(gpOogGameListDetailsPanelControl);
    if (strlen(pGameInfo->szGameDescription)) {
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, pGameInfo->szGameDescription);
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, "");
    }

    uint32_t nSecondsPerHour = 3600;
    uint32_t nSecondsPerMinute = 60;
    uint32_t dwElapsed = pGameInfo->dwElapsedSeconds;
    sprintf(szLine, "Elapsed Time: %d:%02d:%02d", dwElapsed / nSecondsPerHour, dwElapsed % nSecondsPerHour / nSecondsPerMinute, dwElapsed % nSecondsPerMinute);
    D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, szLine);

    uint8_t nLevelRange = pGameInfo->nLevelRange;
    if (nLevelRange < 100) {
      if (nLevelRange) {
        int nRange = nLevelRange;
        int nLevel = pGameInfo->nLevelMin;
        int nMinLevel = nLevel - nRange;
        if (nMinLevel <= 1) {
          nMinLevel = 1;
        }
        int nMaxLevel = nRange + nLevel;
        if (nMaxLevel >= 99) {
          nMaxLevel = 99;
        }
        sprintf(szLine, "Level %d to %d", nMinLevel, nMaxLevel);
      } else {
        sprintf(szLine, "Level %d", pGameInfo->nLevelMin);
      }
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, szLine);
    }

    if (pGameInfo->nMaxPlayers > 0 && pGameInfo->nMaxPlayers < 8) {
      sprintf(szLine, "Up to %d Players", pGameInfo->nMaxPlayers);
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, szLine);
    }

    D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, "");
    for (int i = 0; i < pGameInfo->nPlayerCount; ++i) {
      if (pGameInfo->aszPlayerName[i][0]) {
        D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOogGameListDetailsPanelControl, pGameInfo->aszPlayerName[i]);
        switch (pGameInfo->awPlayerClass[i]) {
          case CLASS_AMAZON:
            sprintf(szLine, "Level %d Amazon", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          case CLASS_SORCERESS:
            sprintf(szLine, "Level %d Sorceress", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          case CLASS_NECROMANCER:
            sprintf(szLine, "Level %d Necromancer", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          case CLASS_PALADIN:
            sprintf(szLine, "Level %d Paladin", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          case CLASS_BARBARIAN:
            sprintf(szLine, "Level %d Barbarian", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          case CLASS_DRUID:
            sprintf(szLine, "Level %d Druid", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          case CLASS_ASSASSIN:
            sprintf(szLine, "Level %d Assassin", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
          default:
            sprintf(szLine, "Level %d", pGameInfo->awPlayerLevel[i]);
            D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpOogGameListDetailsPanelControl, szLine, 5);
            break;
        }
      }
    }

    D2Win::Src::D2WinTextBox::ScrollToLine(gpOogGameListDetailsPanelControl, 0);
}

void __stdcall UIMenuDestroyLobbyAndJoinGameForms() {
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpOOGJoinGameButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpOogGamePasswordEditControl);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlGameListTop);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpOOGGameListTextBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpOogGameListDetailsPanelControl);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlGameListStatus);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpOOGLobbyControl2);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlJoinGameLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&pUIGameUsername);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&pUIGamePassword);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&pUIGamePlayers);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
}

// Loads the MAX_PLAYER registry value (key "Diablo II", default 4) into gUIGameListMaxPlayersEditBox. If the
// value is missing it saves the default. Only a value in 1..8 is printed into the edit box.
void __stdcall LoadMaxPlayersSetting() {
    int32_t nMaxPlayers = 4;
    if (!Storm::Source::SReg::SRegLoadValue("Diablo II", "MAX_PLAYER", 0, &nMaxPlayers)) {
      Storm::Source::SReg::SRegSaveValue("Diablo II", "MAX_PLAYER", 0, nMaxPlayers);
    }

    char szMaxPlayers[2] = "4";
    int nPlayers = nMaxPlayers;
    if (nPlayers < 9 && nPlayers > 0) {
      sprintf(szMaxPlayers, "%d", nPlayers);
      D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUIGameListMaxPlayersEditBox, szMaxPlayers);
    }
}

void __stdcall UpdateGameListFilter() {
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlCreateGameDlgBackground);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlCreateGameDlgTitle);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlGameNameLabelOrQueueStatus);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlCreateGamePasswordLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListServerMessageText);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListMaxPlayersLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListLevelRestrictionLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListLevelRestrictionLevelsLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpOogGameNameEditControl);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListGameNameEditBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListGamePasswordEditBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListMaxPlayersEditBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUILevelRestrictionEditBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListCreateButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlCreateGameDlgCancelButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListLevelRestrictionCheckbox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListDifficultyNormalButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListDifficultyNightmareButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListDifficultyHellButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListStatusLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListPlayerListText);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListActLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListLevelRestrictionInactiveImage);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListMaxPlayersUpButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListMaxPlayersDownButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListLevelRestrictionUpButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIGameListLevelRestrictionDownButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListLevelRestrictionInactiveArrowButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListMaxPlayersInactiveImage);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gUIGameListMaxPlayersInactiveArrowButton);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
    ChatDlg::LauncherRestoreFocusToControl();
}

// OnPress of the create-game max-players up button gUIGameListMaxPlayersUpButton: reads
// gUIGameListMaxPlayersEditBox, adds 1 while below 8 and writes it back through gszOogMaxPlayersText; returns
// 1.
BOOL __stdcall OnPressMaxPlayersUp(D2ControlMsg * pControlMsg) {
    char szValue[8];
    uint16_t* pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListMaxPlayersEditBox->sControl);
    D2Lang::WideCharToUTF8(szValue, (const UnicodeChar*)pwszValue, 5);
    int nMaxPlayers = atoi(szValue);
    if (nMaxPlayers < 8) {
      nMaxPlayers++;
    }

    sprintf(gszOogMaxPlayersText, "%d", nMaxPlayers);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUIGameListMaxPlayersEditBox, gszOogMaxPlayersText);
    return 1;
}

// OnPress of the create-game max-players down button gUIGameListMaxPlayersDownButton: reads
// gUIGameListMaxPlayersEditBox, subtracts 1 while above 1 and writes it back through gszOogMaxPlayersText;
// returns 1.
BOOL __stdcall OnPressMaxPlayersDown(D2ControlMsg * pControlMsg) {
    char szValue[8];
    uint16_t* pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListMaxPlayersEditBox->sControl);
    D2Lang::WideCharToUTF8(szValue, (const UnicodeChar*)pwszValue, 5);
    int nMaxPlayers = atoi(szValue);
    if (nMaxPlayers > 1) {
      nMaxPlayers--;
    }

    sprintf(gszOogMaxPlayersText, "%d", nMaxPlayers);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUIGameListMaxPlayersEditBox, gszOogMaxPlayersText);
    return 1;
}

// OnPress of the create-game level-restriction up button gUIGameListLevelRestrictionUpButton: reads
// gUILevelRestrictionEditBox, adds 1 while below 99 and writes it back through gszOogLevelRestrictionText;
// returns 1.
BOOL __stdcall OnPressLevelRestrictionUp(D2ControlMsg * pControlMsg) {
    char szValue[8];
    uint16_t* pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUILevelRestrictionEditBox->sControl);
    D2Lang::WideCharToUTF8(szValue, (const UnicodeChar*)pwszValue, 5);
    int nLevelRestriction = atoi(szValue);
    if (nLevelRestriction < 99) {
      nLevelRestriction++;
    }

    sprintf(gszOogLevelRestrictionText, "%d", nLevelRestriction);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUILevelRestrictionEditBox, gszOogLevelRestrictionText);
    return 1;
}

// OnPress of the create-game level-restriction down button gUIGameListLevelRestrictionDownButton: reads
// gUILevelRestrictionEditBox, subtracts 1 while above 0 and writes it back through
// gszOogLevelRestrictionText; returns 1.
BOOL __stdcall OnPressLevelRestrictionDown(D2ControlMsg * pControlMsg) {
    char szValue[8];
    uint16_t* pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUILevelRestrictionEditBox->sControl);
    D2Lang::WideCharToUTF8(szValue, (const UnicodeChar*)pwszValue, 5);
    int nLevelRestriction = atoi(szValue);
    if (nLevelRestriction > 0) {
      nLevelRestriction--;
    }

    sprintf(gszOogLevelRestrictionText, "%d", nLevelRestriction);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUILevelRestrictionEditBox, gszOogLevelRestrictionText);
    return 1;
}

BOOL __stdcall SendPasswordPacket(DWORD dwEditBox, DWORD dwPosition, char * szText) {
    switch (*szText) {
      case ' ':

      case '\'':

      case '-':

      case '_':
        return 1;
    }

    if (*szText >= '0' && *szText <= '9') {
      return 1;
    }
    if (*szText >= 'A' && *szText <= 'Z') {
      return 1;
    }
    if (*szText >= 'a' && *szText <= 'z') {
      return 1;
    }

    return 0;
}

BOOL __stdcall IsFirstCharPrintableAscii(DWORD dwEditBox, DWORD dwPosition, char * szText) {
    if (*szText >= ' ' && *szText < 0x80) {
      return 1;
    }

    return 0;
}

BOOL __stdcall FilterPrintableAsciiChar(DWORD dwEditBox, DWORD dwPosition, char * szText) {
    if (*szText >= ' ' && *szText < 0x80) {
      return 1;
    }

    return 0;
}

void __stdcall RefreshGameList() {
    char szValue[256];
    BOOL bNameValid;
    bNameValid = 0;
    int bSelectedValid;
    bSelectedValid = 0;
    BOOL bRestrictionValid;
    bRestrictionValid = 0;
    uint16_t* pwszValue;
    pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpOogGameNameEditControl->sControl);
    if (pwszValue) {
      D2Lang::Unicode::UNISYS::WideToMultiByte(szValue, (uint16_t*)pwszValue, 0x10);
      int nNameLen = (int)strlen(szValue);
      if (szValue[0] != ' ' && nNameLen >= 1 && szValue[nNameLen - 1] != ' ') {
        bNameValid = 1;
      }
    }

    if (D2MCPClient::McpConnect::HasPeerName()) {
      pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListMaxPlayersEditBox->sControl);
      if (pwszValue) {
        D2Lang::Unicode::UNISYS::WideToMultiByte(szValue, (uint16_t*)pwszValue, 3);
        if (strlen(szValue) != 0) {
          bSelectedValid = 1;
          long int nGameCount = atoi(szValue);
          if (nGameCount < 1 || nGameCount > 8) {
            sprintf(szValue, "%d", min(max(nGameCount, 1), 8)); // windef.h min/max macros
            D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUIGameListMaxPlayersEditBox, szValue);
          }
        }
      }

      if (D2Win::Src::D2WinButton::IsPressed(gUIGameListLevelRestrictionCheckbox)) {
        pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUILevelRestrictionEditBox->sControl);
        D2Lang::Unicode::UNISYS::WideToMultiByte(szValue, (uint16_t*)pwszValue, 3);
        if (strlen(szValue) == 0 || atoi(szValue) < 0) {
          goto update_create_button;
        }
      }

      bRestrictionValid = 1;
    } else {
      bSelectedValid = 1;
      bRestrictionValid = 1;
    }

    update_create_button:
    if (bNameValid && bSelectedValid && bRestrictionValid) {
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListCreateButton, 1);
      return;
    }
    D2Win::Src::D2WinMain::SetControlVisible(gUIGameListCreateButton, 0);
}

void __stdcall SetJoinGameError() {
    char szPassword[256];
    uint16_t* pwszPassword = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpOogGamePasswordEditControl->sControl);
    BOOL bHasPassword = 0;
    if (pwszPassword) {
      D2Lang::Unicode::UNISYS::WideToMultiByte(szPassword, (uint16_t*)pwszPassword, 0xff);
      if (strlen(szPassword) >= 1) {
        bHasPassword = 1;
      }
    }

    D2Win::Src::D2WinMain::SetControlVisible(gpCtlGameListStatus, bHasPassword);
}

int __stdcall EnterChatPumpCallback(int nFrameIndex) {
    uint32_t dwResponseFlags;
    BOOL nResult = pNetworkUnknown->pfnGetEnterChatResponseFlags(&dwResponseFlags);
    if (nResult) {
      D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    }

    return 1;
}

int __stdcall UIMenuTitleClickCallback(void * pUnused) {
    gnMCPCreateGamePendingFlag = 1;
    return 1;
}

int __stdcall PollMCPJoinD2GSPump(int nFrameIndex) {
    D2MCPClient::McpConnect::ReadAndParsePacket();
    BOOL bMPCJoinSuccessful = D2MCPClient::McpConnect::GetIsMPCJoinSuccesfull();
    if (!bMPCJoinSuccessful) {
      int32_t nCheckResult;
      nCheckResult = D2MCPClient::McpConnect::GetD2GSGameToken();
      if (!nCheckResult) {
        nCheckResult = D2MCPClient::McpConnect::GetD2GSJoinResult();
        if (!nCheckResult && !gnMCPCreateGamePendingFlag) {
          return 1;
        }
      }
    }

    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return 1;
}

// OnPress handler of the wait-in-line dialog button (form record, FORM_Button, string 0x13ef, created by
// UIMenuWaitInLine): restores the lobby buttons (UpdateButtonVisibility), sends MCP 0x13 CancelGameCreate
// (CancelGameCreate) and destroys the create-game/wait forms (UpdateGameListFilter); returns 1.
BOOL __stdcall OnPressWaitInLineCancel(D2ControlMsg * pControlMsg) {
    ChatDlg::UpdateButtonVisibility();
    ChatDlg::CancelGameCreate();
    UpdateGameListFilter();
    return 1;
}

// True when the character's progress bits (0x1f00) open Nightmare: 0x500 for an expansion character, 0x400
// for a classic one.
BOOL __fastcall CanJoinNightmare(eD2PlayerStatus wPlayerStatus) {
    if (wPlayerStatus & PLAYERSTATUS_Expansion) {
      return (wPlayerStatus & 0x1f00u) >= 0x500;
    }
    return (wPlayerStatus & 0x1f00u) >= 0x400;
}

// True when the character's progress bits (0x1f00) open Hell: 0xa00 for an expansion character, 0x800 for a
// classic one.
BOOL __fastcall CanJoinHell(eD2PlayerStatus wPlayerStatus) {
    if (wPlayerStatus & PLAYERSTATUS_Expansion) {
      return (wPlayerStatus & 0x1f00u) >= 0xa00;
    }
    return (wPlayerStatus & 0x1f00u) >= 0x800;
}

int32_t __fastcall HandleGameListEntry(char * szText1, char * szText2, D2LanGameEntryStrc * pEntry) {
    uint32_t dwFilterMin = 0;
    uint32_t dwFilterMax = 0;
    if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore) {
      dwFilterMin = 4;
      dwFilterMax = 4;
    }
    if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
      dwFilterMin |= 8;
      dwFilterMax |= 8;
    }
    if (!CanJoinHell(D2IniData_multiplayer->eCTEMP_eD2PlayerStatus)) {
      if (CanJoinNightmare(D2IniData_multiplayer->eCTEMP_eD2PlayerStatus)) {
        dwFilterMax |= 2;
      } else {
        dwFilterMax |= 3;
      }
    }

    char* pQueryResult = (char*)pNetworkUnknown->pfnSendGetAdvListEx(szText1, szText2, dwFilterMin, dwFilterMax);
    if (pQueryResult) {
      int nGameCount = *(int*)pQueryResult;
      if (nGameCount >= 1) {
        pQueryResult += 0x10;
        pEntry->nPort = 1;
        pEntry->dwIpAddress = *(uint32_t*)pQueryResult;
        pQueryResult += 0x14;
        strcpy(pEntry->szGameName, pQueryResult);
        pQueryResult = GetStringEnd(pQueryResult);
        pQueryResult = GetStringEnd(pQueryResult);
        if (!CheckCharacterLevel((uint8_t*)pQueryResult)) {
          strcpy(pEntry->szGameDesc, pQueryResult);
          GetStringEnd(pQueryResult);
          return nGameCount;
        }
      }
    }

    return 0;
}

int __stdcall ProcessGameListEntry(D2ControlStrc * pControl) {
    char* pbEntryName;
    char aGameName[256];
    uint8_t aPassword[256];
    D2LanGameEntryStrc sGameEntry;
    BOOL bStatusVisible = D2Win::Src::D2WinMain::GetControlVisible(gpCtlGameListStatus);
    if (!bStatusVisible) {
      return 0;
    }

    uint16_t* pwszLocaleStr = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpOogGamePasswordEditControl->sControl);
    uint16_t* pwszGameName = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpCtlGameListTop->sControl);
    if (pwszLocaleStr) {
      D2Lang::Unicode::UNISYS::WideToMultiByte((char*)aPassword, (uint16_t*)pwszLocaleStr, 0x100);
      D2Lang::Unicode::UNISYS::WideToMultiByte(aGameName, (uint16_t*)pwszGameName, 0x100);
      Fog::Src::String::FogString::SMemTitleCaseString((char*)aPassword);
      Fog::Src::String::FogString::SMemTitleCaseString(aGameName);
      int32_t bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
      if (bHasPeerName) {
        ChatDlg::JoinGame(0, (char*)aPassword, aGameName, nullptr);
        UIMenuDestroyLobbyAndJoinGameForms();
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x147b);
        ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(pwszLocaleStr, nullptr);
        return 1;
      }

      int nEntryIdx = 0;
      if (nGameListDifficultyFilter > 0) {
        int nCmp;
        do {
          nCmp = strcmp(gbLanGameListEntryNamePadding[nEntryIdx].szName, (char*)aPassword);
          if (!nCmp) {
            pbEntryName = Fog::Src::Safesock::MakeIPV4AddressHumanFriendly(gbLanGameListEntryNamePadding[nEntryIdx].dwIpAddr);
            ChatDlg::JoinGame(gbLanGameListEntryNamePadding[nEntryIdx].nJoinId, (char*)aPassword, aGameName, pbEntryName);
            UIMenuDestroyLobbyAndJoinGameForms();
            pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x147b);
            ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(pwszLocaleStr, nullptr);
            return 1;
          }

          nEntryIdx++;
        } while (nEntryIdx < nGameListDifficultyFilter);
      }

      bHasPeerName = HandleGameListEntry((char*)aPassword, aGameName, &sGameEntry);
      if (bHasPeerName) {
        nEntryIdx = strcmp(sGameEntry.szGameName, (char*)aPassword);
        if (!nEntryIdx) {
          pbEntryName = Fog::Src::Safesock::MakeIPV4AddressHumanFriendly(sGameEntry.dwIpAddress);
          ChatDlg::JoinGame(sGameEntry.nPort, (char*)aPassword, aGameName, pbEntryName);
          UIMenuDestroyLobbyAndJoinGameForms();
          pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x147b);
          ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(pwszLocaleStr, nullptr);
          return 1;
        }
      } else {
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x1411);
        ChatDlg::UIMenuDrawTitleOnCenterSmaller(pwszLocaleStr, nullptr);
      }
    }

    return 0;
}

// OnPress handler that does nothing and returns 1.
BOOL __stdcall OnPressNoAction(D2ControlMsg * pControlMsg) {
    return 1;
}

// OnPress handler of the create-game Normal difficulty button gUIGameListDifficultyNormalButton (FORM_Button,
// toggle flag 0x2): presses it and releases the Nightmare and Hell buttons with SetPressed, then sets
// CreateGameDifflevel and D2IniData_multiplayer->nDifficulty to 0; returns 1.
BOOL __stdcall OnPressDifficultyNormal(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNormalButton, 1);
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNightmareButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyHellButton, 0);
    CreateGameDifflevel = 0;
    D2IniData_multiplayer->nDifficulty = 0;
    return 1;
}

// OnPress handler of the create-game Nightmare difficulty button gUIGameListDifficultyNightmareButton
// (FORM_Button, toggle flag 0x2): presses it and releases the Normal and Hell buttons with SetPressed, then
// sets CreateGameDifflevel and D2IniData_multiplayer->nDifficulty to 1; returns 1.
BOOL __stdcall OnPressDifficultyNightmare(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNormalButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNightmareButton, 1);
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyHellButton, 0);
    D2IniData_multiplayer->nDifficulty = 1;
    CreateGameDifflevel = 1;
    return 1;
}

// OnPress handler of the create-game Hell difficulty button gUIGameListDifficultyHellButton (FORM_Button,
// toggle flag 0x2): presses it and releases the Normal and Nightmare buttons with SetPressed, then sets
// CreateGameDifflevel and D2IniData_multiplayer->nDifficulty to 2; returns 1.
BOOL __stdcall OnPressDifficultyHell(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNormalButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNightmareButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyHellButton, 1);
    CreateGameDifflevel = 2;
    D2IniData_multiplayer->nDifficulty = 2;
    return 1;
}

// Copies szCharacterName (the clicked chat user's character name) into gszProfileCharacterName and stores
// nHardcoreFlag / nExpansionFlag (the clicked D2ChannelUserStrc nHardcoreFlag / nExpansionFlag,
// via HandleUserListClick) into gnProfileUserHardcoreFlag / gnProfileUserExpansionFlag, which
// OnPressProfileLadder reads to open the matching ladder and request that character's rank.
static void __stdcall sSetProfileUser(int nHardcoreFlag, int nExpansionFlag, char * szCharacterName) {
    strcpy((char*)gszProfileCharacterName, szCharacterName);
    gnProfileUserHardcoreFlag = nHardcoreFlag;
    gnProfileUserExpansionFlag = nExpansionFlag;
}

void __stdcall UIMenuPlayerProfileLabels() {
    static FORMS_PredefinedFormStrc gtFormProfileCharacterName = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1a9, 0x81, 0xd9, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileCharacterLevel = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x2bc, 0x81, 0xd9, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileCharacterClass = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1a9, 0xb4, 0xd9, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileExperience = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1a9, 0xe6, 0xd9, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfilePlaytime = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x190, 0x70, 0x190, 0x16 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
    /* .nFlagsOrType = */ 0x2
};

    gUIPlayerProfileCharacterNameLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileCharacterName);
    uint16_t* pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1493);
    D2Win::Src::D2WinImage::SetTextW(gUIPlayerProfileCharacterNameLabel, pwszLabel);
    gUIPlayerProfileCharacterLevelLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileCharacterLevel);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1494);
    D2Win::Src::D2WinImage::SetTextW(gUIPlayerProfileCharacterLevelLabel, pwszLabel);
    gUIPlayerProfileCharacterClassLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileCharacterClass);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1496);
    D2Win::Src::D2WinImage::SetTextW(gUIPlayerProfileCharacterClassLabel, pwszLabel);
    gUIPlayerProfileExperienceLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileExperience);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1497);
    D2Win::Src::D2WinImage::SetTextW(gUIPlayerProfileExperienceLabel, pwszLabel);
    gUIPlayerProfilePlaytimeLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfilePlaytime);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1492);
    D2Win::Src::D2WinImage::SetTextW(gUIPlayerProfilePlaytimeLabel, pwszLabel);
}

// Destroys the profile dialog: the view forms (gnProfileDialogMode 1) or the edit forms (mode 2), then the
// shared labels and the OK and ladder buttons; resets the mode to 0 and restores the lobby panel and focus.
// Does nothing but the restore when no dialog is open.
void __stdcall CloseProfileDialog() {
    if (gnProfileDialogMode) {
      if (gnProfileDialogMode == 1) {
        D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpProfileViewBackground);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileViewAccountName);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileViewSex);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileViewLocation);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileViewDescription);
      } else {
        D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpProfileEditBackground);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileEditAccountName);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileEditSex);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileEditLocation);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpProfileEditDescription);
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)(::D2WinTextBox**)&gpProfileCloseButton);
      }

      gnProfileDialogMode = 0;
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIPlayerProfileCharacterNameLabel);
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIPlayerProfileCharacterLevelLabel);
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIPlayerProfileCharacterClassLabel);
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIPlayerProfileExperienceLabel);
      D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpProfileOKButton);
      D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpProfileLadderButton);
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gUIPlayerProfilePlaytimeLabel);
    }

    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
    ChatDlg::LauncherRestoreFocusToControl();
}

// OnPress callback of the profile dialog's ladder button (gtFormProfileLadderButton, label string 0x14c3).
// Closes the profile forms (OOGUTIL_ClearGameList), opens the ladder board that matches
// gnProfileUserExpansionFlag / gnProfileUserHardcoreFlag
// (CHATDLG_OpenLadder{Classic,Expansion}{Softcore,Hardcore}), then RequestLadderRank(gszProfileCharacterName,
// hardcore, expansion). Returns 1.
BOOL __stdcall OnPressProfileLadder(D2ControlMsg * pControlMsg) {
    CloseProfileDialog();
    if (gnProfileUserExpansionFlag) {
      if (gnProfileUserHardcoreFlag) {
        ChatDlg::OpenLadderExpansionHardcore();
      } else {
        ChatDlg::OpenLadderExpansionSoftcore();
      }
    } else {
      if (gnProfileUserHardcoreFlag) {
        ChatDlg::OpenLadderClassicHardcore();
      } else {
        ChatDlg::OpenLadderClassicSoftcore();
      }
    }

    ChatDlg::RequestLadderRank(gszProfileCharacterName, gnProfileUserHardcoreFlag, gnProfileUserExpansionFlag);
    return 1;
}

void __fastcall GetProfileCharacterName(char * szDest) {
    Storm::Source::SSTR::SStrCopy(szDest, gszProfileCharacterName, 0x7fffffff);
}

// OnPress callback of the profile dialog's close button (gtFormProfileCloseButton, label string 0x13ef).
// Closes the profile forms (OOGUTIL_ClearGameList) and returns 1.
BOOL __stdcall OnPressProfileClose(D2ControlMsg * pControlMsg) {
    CloseProfileDialog();
    return 1;
}

BOOL __stdcall OnPressProfileOK(D2ControlMsg * pControlMsg) {
    uint16_t* pwszLocation;
    uint16_t* pwszDescription;
    uint32_t nSendResult;
    char szDescription[204];
    char szLocation[44];
    char szSex[12];
    char* pszLastAccount;
    if (gnProfileDialogMode == 2) {
      uint16_t* pwszSex;
      pwszSex = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpProfileEditSex->sControl);
      pwszLocation = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpProfileEditLocation->sControl);
      pwszDescription = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpProfileEditDescription->sControl);
      pszLastAccount = D2IniData_multiplayer->szLastBnetAccount;
      D2Lang::Unicode::UNISYS::WideToMultiByte(szSex, (uint16_t*)pwszSex, 8);
      D2Lang::Unicode::UNISYS::WideToMultiByte(szLocation, (uint16_t*)pwszLocation, 0x28);
      D2Lang::Unicode::UNISYS::WideToMultiByte(szDescription, (uint16_t*)pwszDescription, 200);
      nSendResult = ChatDlg::SendProfileData(pszLastAccount, szSex, szLocation, szDescription);
      if (!nSendResult) {
        return 1;
      }
    }

    CloseProfileDialog();
    return 1;
}

int __stdcall UIMenuDialogWindowChatCommands() {
    static FORMS_PredefinedFormStrc gtFormChatCommandsBackground = {
    /* .neD2FormType = */ FORM_Image,
    /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ &gpDC6HelpBckg,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormChatCommandsTitle = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x190, 0x70, 0x190, 0x16 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
    /* .nFlagsOrType = */ 0x2
};
    static FORMS_PredefinedFormStrc gtFormChatCommandsText = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1bf, 0x18e, 0x122, 0x10d },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ &gpDC6JoinGameScrollbar,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::gaMultiTextBoxScrollbarGeom6,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x4
};
    static FORMS_PredefinedFormStrc gtFormChatCommandsOkButton = {
    /* .neD2FormType = */ FORM_Button,
    /* .aParams = */ { 0x29f, 0x1b1, 0x60, 0x20 },
    /* .nExtraParam = */ 0xd,
    /* .nLabelAsLocaleStringId = */ 0x13ee,
    /* .pDC6 = */ &gpLauncherImageResource2,
    /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressChatCommandsOK,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};

    ChatDlg::FreeAllForms();
    BOOL bIsExpansion = ChatDlg::IsLobbyInitialized();
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    gpChatCommandsBackground = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormChatCommandsBackground);
    gpChatCommandsTitle = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormChatCommandsTitle);
    uint16_t* pwszLine = D2Lang::StrTable::strtable::GetLocaleString(bIsExpansion ? 0x14bc : 0x2ae);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTitle, pwszLine);
    gpChatCommandsTextBox = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormChatCommandsText);
    if (!bIsExpansion) {
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2af);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b0);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b1);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b2);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b3);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b4);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b5);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b6);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b7);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b8);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b34);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b9);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ba);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(699);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b35);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2bd);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    }

    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2be);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2bf);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c0);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c1);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c2);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c3);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c4);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c5);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c6);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c7);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c8);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2c9);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ca);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2cb);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2cc);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2cd);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ce);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2cf);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2d0);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2d1);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2d2);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x276c);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x276d);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2d3);
    D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    if (!bIsExpansion) {
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2d4);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b26);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b27);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b28);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2714);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2715);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2da);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b21);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b22);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2db);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2dc);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2716);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2717);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2df);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2718);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2719);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e2);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e3);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e4);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e5);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e6);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e7);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e8);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2e9);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ea);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x271a);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ec);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ed);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ee);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x271b);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f0);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x271c);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f2);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f3);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f4);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x271d);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x271e);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f7);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f8);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2f9);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2fa);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2fb);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2fc);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2fd);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2fe);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2ff);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x300);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x301);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x271f);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x303);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x304);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x305);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x306);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x307);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x2b23);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x309);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x30a);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x30b);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x30c);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x30d);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x30e);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x30f);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x310);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x311);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x312);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      pwszLine = D2Lang::StrTable::strtable::GetLocaleString(0x313);
      D2Win::Src::D2WinImage::SetTextW(gpChatCommandsTextBox, pwszLine);
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpChatCommandsTextBox, " ", 0);
    }

    gpChatCommandsOKButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormChatCommandsOkButton);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpChatCommandsOKButton);
    gnGameListFilterState = 1;
    D2Win::Src::D2WinTextBox::ScrollToLine(gpChatCommandsTextBox, 0);
    return 1;
}

// Destroys the four chat-commands dialog forms created by UIMenuDialogWindowChatCommands (background, title,
// text box, OK button), clears gnGameListFilterState and makes gpCtlLobbyGameModePanel the fourth form again
// (D2WINMAIN_SetFormFourth); returns 1.
int __stdcall FreeChatCommandsDialog() {
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpChatCommandsBackground);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpChatCommandsTitle);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpChatCommandsTextBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpChatCommandsOKButton);
    gnGameListFilterState = 0;
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
    return 1;
}

void __stdcall RequestGameListFromServer() {
    uint32_t dwFilterMin = 0;
    uint32_t dwFilterMax = 0;
    if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore) {
      dwFilterMin = 4;
      dwFilterMax = 4;
    }
    if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
      dwFilterMin |= 8;
      dwFilterMax |= 8;
    }
    if (!CanJoinHell(D2IniData_multiplayer->eCTEMP_eD2PlayerStatus)) {
      if (CanJoinNightmare(D2IniData_multiplayer->eCTEMP_eD2PlayerStatus)) {
        dwFilterMax |= 2;
      } else {
        dwFilterMax |= 3;
      }
    }

    char* pQueryResult = (char*)pNetworkUnknown->pfnSendGetAdvListEx(nullptr, nullptr, dwFilterMin, dwFilterMax);
    if (pQueryResult) {
      nGameListDifficultyFilter = *(int*)pQueryResult;
      pQueryResult += 4;
      int i = 0;
      while (i < nGameListDifficultyFilter) {
        pQueryResult += 0xc;
        gbLanGameListEntryNamePadding2[i].nJoinId = 1;
        gbLanGameListEntryNamePadding2[i].dwIpAddr = *(uint32_t*)pQueryResult;
        pQueryResult += 0x14;
        strcpy(gbLanGameListEntryNamePadding2[i].szName, pQueryResult);
        if (gpOOGGameListTextBox) {
          D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpOOGGameListTextBox, pQueryResult);
        }
        pQueryResult = GetStringEnd(pQueryResult);
        pQueryResult = GetStringEnd(pQueryResult);
        if (CheckCharacterLevel((uint8_t*)pQueryResult)) {
          --nGameListDifficultyFilter;
        } else {
          strcpy(gbLanGameListEntryNamePadding2[i].szDescription, pQueryResult + 1);
          ++i;
        }
        pQueryResult = GetStringEnd(pQueryResult);
      }
    }

    RefreshGameListDisplay();
}

// RequestGameList: realm JOIN-screen list refresh (polled every 15s by JoinOrCreateGame).
// If nScreenToShow != 2 (TCP/IP/LAN): reads local provider cache via RequestGameListFromServer
// (BNCS SID_GETADVLISTEX / g_pBNetGameListData, 32-byte-header format).
// If nScreenToShow == 2 (REALM/Battle.net): sends MCP 0x05 GAMELIST request (reqid=CreateJoinGameRequestId)
// over d2cs; server replies with one 0x05 packet per game + a token=-2 terminator (see ReceiveGameList).
void __stdcall RequestGameList() {
    uint32_t aRequestBuf[6];
    gpChatFormList = 0x3;
    nGameListDifficultyFilter = 0;
    if (D2IniData_multiplayer->nScreenToShow == 2) {
      memset(aRequestBuf, 0, sizeof(aRequestBuf));
      if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore) {
        aRequestBuf[5] |= 0x800;
      }

      do {
        CreateJoinGameRequestId++;
      } while (!CreateJoinGameRequestId);

      D2MCPClient::McpConnect::SendGameList((char*)aRequestBuf, CreateJoinGameRequestId);
      LastGameRequestId = CreateJoinGameRequestId;
      return;
    }

    RequestGameListFromServer();
}

BOOL __stdcall SendGamePassword(DWORD dwEditBox, DWORD dwPosition, char * szText) {
    D2Win::Src::D2WinTextBox::SetSelectedLine(gpOOGGameListTextBox, -1);
    BOOL bPasswordSent = SendPasswordPacket(dwEditBox, dwPosition, szText);
    return bPasswordSent;
}

int __stdcall EditboxCallbackOOGUtilSetJoinGameError(void * pUnknown) {
    SetJoinGameError();
    return 1;
}

static int32_t gaOOGUtilGameCreationLangNames = -0x2;
static unsigned int gdwLastGameListClickTick;

// Whether this click on game list line nSelectedLine completes a double click (same line within
// 500 ms); otherwise remembers the line and the time.
static inline BOOL OOGUTIL_IsGameListDoubleClick(int32_t nSelectedLine) {
    DWORD dwTickNow = GetTickCount();
    if (nSelectedLine == gaOOGUtilGameCreationLangNames && dwTickNow - gdwLastGameListClickTick <= 500) {
      return 1;
    }

    gaOOGUtilGameCreationLangNames = nSelectedLine;
    gdwLastGameListClickTick = dwTickNow;
    return 0;
}

int __stdcall HandleGameCreation(D2ControlMsg * pControlMsg) {
    int32_t nSelectedLine = D2Win::Src::D2WinTextBox::GetSelectedLine(gpOOGGameListTextBox);
    D2Win::Src::D2WinTextBox::ClearAllLines(gpOogGameListDetailsPanelControl);
    if (nSelectedLine != -1) {
      if (pControlMsg->uMsg == 0x201 && OOGUTIL_IsGameListDoubleClick(nSelectedLine)) {
        ProcessGameListEntry(nullptr);
        return 0;
      }

      if (D2MCPClient::McpConnect::HasPeerName()) {
        uint16_t* pwszLineText = D2Win::Src::D2WinTextBox::GetSelectedLineText(gpOOGGameListTextBox);
        if (pwszLineText) {
          char szLineText[256];
          D2Lang::Unicode::UNISYS::WideToMultiByte(szLineText, pwszLineText, sizeof(szLineText));
          while (++CreateJoinGameRequestId == 0) {
          }
          SetPendingJoinGame(szLineText, CreateJoinGameRequestId);
          D2Win::Src::D2WinEditBox::SetTextWide(gpOogGamePasswordEditControl, pwszLineText);
          D2Win::Src::D2WinMain::SetFocusedControl(nullptr);
        }
      } else {
        sShowGameListEntryDetails(nSelectedLine);
      }
    }

    return 0;
}

// Applies the state of gUIGameListLevelRestrictionCheckbox to the create-game dialog: checked makes
// gUILevelRestrictionEditBox and gUIGameListLevelRestrictionUp/DownButton visible and active and
// gUIGameListLevelRestrictionInactiveImage/InactiveArrowButton inactive, unchecked the reverse; re-sets
// string 0x148b on gUIGameListLevelRestrictionLabel and 0x148c ("Levels") on
// gUIGameListLevelRestrictionLevelsLabel (alignment 4 checked, 5 unchecked), then calls RefreshGameList.
void __stdcall UpdateLevelRestrictionControls() {
    BOOL bLevelRestrictionChecked = D2Win::Src::D2WinButton::IsPressed(gUIGameListLevelRestrictionCheckbox);
    if (bLevelRestrictionChecked) {
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveImage, 0);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveArrowButton, 0);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionUpButton, 1);
      D2Win::Src::D2WinMain::SetControlActive(&gUIGameListLevelRestrictionDownButton->sControl, 1);
      D2Win::Src::D2WinMain::SetControlVisible(&gUILevelRestrictionEditBox->sControl, 1);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionUpButton, 1);
      D2Win::Src::D2WinMain::SetControlVisible(&gUIGameListLevelRestrictionDownButton->sControl, 1);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148b), 4, (bool)0, 0);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLevelsLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148c), 4, false, 0);
    } else {
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveImage, 1);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveArrowButton, 1);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionUpButton, 0);
      D2Win::Src::D2WinMain::SetControlActive(&gUIGameListLevelRestrictionDownButton->sControl, 0);
      D2Win::Src::D2WinMain::SetControlVisible(&gUILevelRestrictionEditBox->sControl, 0);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionUpButton, 0);
      D2Win::Src::D2WinMain::SetControlVisible(&gUIGameListLevelRestrictionDownButton->sControl, 0);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148b), 5, false, 0);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLevelsLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148c), 5, false, 0);
    }

    RefreshGameList();
}

// Loads the LVL_REST registry value (key "Diablo II", default 4) into the create-game level-restriction
// controls. If the value is missing it saves the default and returns. 0x29a means off: releases
// gUIGameListLevelRestrictionCheckbox; otherwise prints the value into gUILevelRestrictionEditBox and presses
// the checkbox. Both paths end in UpdateLevelRestrictionControls.
void __stdcall LoadLevelRestrictionSetting() {
    int nLevelRestriction = 4;
    int bRegReadOk = Storm::Source::SReg::SRegLoadValue("Diablo II", "LVL_REST", 0, &nLevelRestriction);
    if (!bRegReadOk) {
      Storm::Source::SReg::SRegSaveValue("Diablo II", "LVL_REST", 0, nLevelRestriction);
      return;
    }

    char szLevelBuf[4] = "4";
    if (nLevelRestriction == 0x29a) {
      D2Win::Src::D2WinButton::SetPressed(gUIGameListLevelRestrictionCheckbox, 0);
    } else {
      Storm::Source::SSTR::SStrPrintf(szLevelBuf, sizeof(szLevelBuf), "%d", nLevelRestriction);
      D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUILevelRestrictionEditBox, szLevelBuf);
      D2Win::Src::D2WinButton::SetPressed(gUIGameListLevelRestrictionCheckbox, 1);
    }

    UpdateLevelRestrictionControls();
}

// Creates the "waiting in queue" dialog when creating a game on Battle.net. Retrieves the user's queue
// position from the MCP join timestamp, formats a localized message showing their position in line (locale
// 11026 "Your position in line is:"), and displays it in a textbox. Uses a 400-byte wide-char buffer to
// construct the final message by concatenating locale strings and the numeric position.
void __stdcall UIMenuWaitInLine() {
    static FORMS_PredefinedFormStrc gtFormCreateGameDlgTitle = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1f0, 0x79, 0xc8, 0x16 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
    /* .nFlagsOrType = */ 0x2
};
    static FORMS_PredefinedFormStrc gtFormCreateGameWaitMessage = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1ab, 0xea, 0x12c, 0x64 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormWaitInLineCancelButton = {
    /* .neD2FormType = */ FORM_Button,
    /* .aParams = */ { 0x1b1, 0x1b1, 0x60, 0x20 },
    /* .nExtraParam = */ 0xd,
    /* .nLabelAsLocaleStringId = */ 0x13ef,
    /* .pDC6 = */ &gpLauncherImageResource2,
    /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressWaitInLineCancel,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormWaitInLineRefreshTimer = {
    /* .neD2FormType = */ FORM_Timer,
    /* .aParams = */ { 0x2, 0x0, 0x0, 0x0 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnTimerRefreshWaitInLine,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};

    int nClearIter;
    uint16_t wszMessageBuffer[200];
    uint16_t wszPositionString[100];
    char szTimestampBuffer[100];
    char szNumberBuffer[4];
    uint16_t wszSingleChar[3];
    gpCtlCreateGameDlgBackground = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x19);
    /* Create game */ gpCtlCreateGameDlgTitle = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormCreateGameDlgTitle);
    uint16_t* pwszClearCursor = D2Lang::StrTable::strtable::GetLocaleString(0x141e);
    D2Win::Src::D2WinImage::SetTextW(gpCtlCreateGameDlgTitle, pwszClearCursor);
    /* locale 11023 - You are in line to create a game. Try joining a game to avoid
                         waiting.
                          */ gpCtlGameNameLabelOrQueueStatus = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormCreateGameWaitMessage);
    pwszClearCursor = D2Lang::StrTable::strtable::GetLocaleString(0x2b0f);
    D2Win::Src::D2WinImage::SetTextW(gpCtlGameNameLabelOrQueueStatus, pwszClearCursor);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpCtlGameNameLabelOrQueueStatus, " ", 0);
    for (nClearIter = 0; nClearIter < (int)_countof(wszMessageBuffer); nClearIter++) {
      wszMessageBuffer[nClearIter] = L'\0';
    }

    for (nClearIter = 0; nClearIter < (int)_countof(wszPositionString); nClearIter++) {
      wszPositionString[nClearIter] = L'\0';
    }

    uint32_t dwJoinTimestamp = D2MCPClient::McpConnect::GetJoinTimestamp();
    sprintf(szTimestampBuffer, "%d ", dwJoinTimestamp);
    D2Lang::toUnicode(wszPositionString, szTimestampBuffer, 0x32);
    /* locale 11026 - Your position in line is: */ pwszClearCursor = D2Lang::StrTable::strtable::GetLocaleString(0x2b12);
    D2Lang::Unicode::UNISYS::strcpy(wszMessageBuffer, pwszClearCursor);
    pwszClearCursor = D2Lang::StrTable::strtable::GetLocaleString(0xf9a);
    D2Lang::Unicode::UNISYS::toUnicode(wszMessageBuffer, pwszClearCursor);
    wszSingleChar[0] = L'\0';
    wszSingleChar[1] = L'\0';
    wszSingleChar[2] = L'\0';
    wsprintfA(szNumberBuffer, "%d", 0);
    D2Lang::Unicode::UNISYS::win2Unicode(wszSingleChar, szNumberBuffer, _countof(wszSingleChar) - 1);
    D2Lang::Unicode::UNISYS::toUnicode(wszMessageBuffer, wszSingleChar);
    D2Lang::Unicode::UNISYS::toUnicode(wszMessageBuffer, wszPositionString);
    D2Win::Src::D2WinImage::SetTextW(gpCtlGameNameLabelOrQueueStatus, wszMessageBuffer);
    gpCtlCreateGameDlgCancelButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormWaitInLineCancelButton);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpCtlCreateGameDlgCancelButton);
    gUIGameListCreateButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormWaitInLineRefreshTimer);
    ChatDlg::LauncherSetGameListCacheActive(0);
}

// Callback of the FORM_Timer record (created by UIMenuWaitInLine): destroys all chat forms (FreeAllForms) and
// rebuilds the wait-in-line dialog (UIMenuWaitInLine), refreshing the queue position; returns 1.
BOOL __stdcall OnTimerRefreshWaitInLine(D2ControlMsg * pControlMsg) {
    ChatDlg::FreeAllForms();
    UIMenuWaitInLine();
    return 1;
}

// OnPress handler of the create-game level-restriction checkbox gUIGameListLevelRestrictionCheckbox
// (FORM_Button, toggle flag 0x2). Same body as UpdateLevelRestrictionControls: checked makes
// gUILevelRestrictionEditBox and gUIGameListLevelRestrictionUp/DownButton visible and active and
// gUIGameListLevelRestrictionInactiveImage/InactiveArrowButton inactive, unchecked the reverse; re-sets
// string 0x148b on gUIGameListLevelRestrictionLabel and 0x148c ("Levels") on
// gUIGameListLevelRestrictionLevelsLabel (alignment 4 checked, 5 unchecked), then calls RefreshGameList;
// returns 1.
BOOL __stdcall OnPressLevelRestrictionCheckbox(D2ControlMsg * pControlMsg) {
    BOOL bLevelRestrictionChecked = D2Win::Src::D2WinButton::IsPressed(gUIGameListLevelRestrictionCheckbox);
    if (bLevelRestrictionChecked) {
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveImage, 0);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveArrowButton, 0);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionUpButton, 1);
      D2Win::Src::D2WinMain::SetControlActive(&gUIGameListLevelRestrictionDownButton->sControl, 1);
      D2Win::Src::D2WinMain::SetControlVisible(&gUILevelRestrictionEditBox->sControl, 1);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionUpButton, 1);
      D2Win::Src::D2WinMain::SetControlVisible(&gUIGameListLevelRestrictionDownButton->sControl, 1);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148b), 4, (bool)0, 0);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLevelsLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148c), 4, false, 0);
    } else {
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveImage, 1);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveArrowButton, 1);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionUpButton, 0);
      D2Win::Src::D2WinMain::SetControlActive(&gUIGameListLevelRestrictionDownButton->sControl, 0);
      D2Win::Src::D2WinMain::SetControlVisible(&gUILevelRestrictionEditBox->sControl, 0);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionUpButton, 0);
      D2Win::Src::D2WinMain::SetControlVisible(&gUIGameListLevelRestrictionDownButton->sControl, 0);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148b), 5, false, 0);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLevelsLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148c), 5, false, 0);
    }

    RefreshGameList();
    return 1;
}

int __stdcall EditboxCallbackOOGUtilRefreshGameList(void * pUnknown) {
    RefreshGameList();
    return 1;
}

int __stdcall EditBoxInputRefreshGameListForMaxPlayers(void * pUnknown) {
    RefreshGameList();
    return 1;
}

int __stdcall EditBoxInputRefreshGameListForLevelRestriction(void * pUnknown) {
    RefreshGameList();
    return 1;
}

// Prepares and sends MCP game creation packet (0x02). Validates game name input, reads difficulty/max
// players/level restrictions from UI controls, converts wide strings to multibyte, applies title casing, and
// constructs the 71-byte mcp0x03data packet. For Battle.net connections, saves registry settings and displays
// "Please Wait" message. For TCP/IP, creates the game directly via CreateGame with local IP.
BOOL __stdcall MCPPrepareGameCreatePacket(D2ControlStrc * pControl) {
    char szGameName[256];
    mcp0x03data sGameCreatePacket;
    char szNumberBuffer[8];
    char szDifficultyAndDescription[512];
    if (!D2Win::Src::D2WinMain::GetControlVisible(gUIGameListCreateButton)) {
      return 0;
    }

    uint16_t* pwszGameName = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpOogGameNameEditControl->sControl);
    if (pwszGameName) {
      D2Lang::Unicode::UNISYS::WideToMultiByte(szGameName, pwszGameName, 0xff);
      if (strlen(szGameName) < 1) {
        return 0;
      }

      uint16_t* pwszPassword = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListGameNameEditBox->sControl);
      uint16_t* pwszDescription = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListGamePasswordEditBox->sControl);
      if (D2MCPClient::McpConnect::HasPeerName()) {
        uint16_t* pwszMaxPlayers = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListMaxPlayersEditBox->sControl);
        sGameCreatePacket.nAlways1 = 1;
        if (D2Win::Src::D2WinButton::IsPressed(gUIGameListLevelRestrictionCheckbox)) {
          uint16_t* pwszLevelRestriction = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUILevelRestrictionEditBox->sControl);
          D2Lang::Unicode::UNISYS::WideToMultiByte(szNumberBuffer, pwszLevelRestriction, 3);
          (uint8_t&)sGameCreatePacket.nDifference = atoi(szNumberBuffer);
        } else {
          (uint8_t&)sGameCreatePacket.nDifference = 0xff;
        }
        D2Lang::Unicode::UNISYS::WideToMultiByte(szNumberBuffer, pwszMaxPlayers, 3);
        sGameCreatePacket.nMaxPlayers = atoi(szNumberBuffer);
      }

      D2Lang::Unicode::UNISYS::WideToMultiByte(sGameCreatePacket.szGameName, pwszGameName, 0x10);
      D2Lang::Unicode::UNISYS::WideToMultiByte(sGameCreatePacket.szGamePassword, pwszPassword, 0x10);
      D2Lang::Unicode::UNISYS::WideToMultiByte(sGameCreatePacket.szGameDescription, pwszDescription, 0x20);
      sGameCreatePacket.nGameFlags = 0;
      Fog::Src::String::FogString::SMemTitleCaseString(sGameCreatePacket.szGameName);
      Fog::Src::String::FogString::SMemTitleCaseString(sGameCreatePacket.szGamePassword);
      sGameCreatePacket.nGameFlags = sGameCreatePacket.nGameFlags & 0b11111111111111111000111111111111U | CreateGameDifflevel << 0xc;
      if (strlen(sGameCreatePacket.szGameName) < 1) {
        return 0;
      }

      if (!D2MCPClient::McpConnect::HasPeerName()) {
        BOOL bHardcore = D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore;
        BOOL bExpansion = D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion;
        if (bHardcore) {
          D2IniData_multiplayer->eArenaFlags |= ARENAFLAG_Hardcore;
        }
        if (bExpansion) {
          D2IniData_multiplayer->eArenaFlags |= ARENAFLAG_Expansion;
        }

        szDifficultyAndDescription[0] = (bHardcore ? 3 : 0) + CreateGameDifflevel + '1';
        Storm::Source::SSTR::SStrCopy(szDifficultyAndDescription + 1, sGameCreatePacket.szGameDescription, 0x7fffffff);
        int nFlags = 0;
        if (D2IniData_multiplayer->nDifficulty == 1) {
          nFlags = 1;
        }
        if (D2IniData_multiplayer->nDifficulty == 2) {
          nFlags |= 2;
        }
        if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore) {
          nFlags |= 4;
        }
        if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
          nFlags |= 8;
        }

        pNetworkUnknown->pfnSendStartAdvEx3(sGameCreatePacket.szGameName, sGameCreatePacket.szGamePassword, szDifficultyAndDescription, nFlags);
        /* Please Wait */ ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(D2Lang::StrTable::strtable::GetLocaleString(0x147b), nullptr);
        D2Win::Src::D2WinMain::MessagePump(EnterChatPumpCallback);
        ChatDlg::FormsFreeListEx();
        uint32_t dwResponseFlags;
        pNetworkUnknown->pfnGetEnterChatResponseFlags(&dwResponseFlags);
        if (!dwResponseFlags) {
          /* A Game Already Exists With That Name */ ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(D2Lang::StrTable::strtable::GetLocaleString(0x1412), nullptr);
          return 1;
        }
      } else {
        char szValue[5];
        uint16_t* pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUIGameListMaxPlayersEditBox->sControl);
        D2Lang::WideCharToUTF8(szValue, (const UnicodeChar*)pwszValue, 5);
        Storm::Source::SReg::SRegSaveValue("Diablo II", "MAX_PLAYER", 0, atoi(szValue));
        Storm::Source::SReg::SRegSaveValue("Diablo II", "DIFF_LEVEL", 0, CreateGameDifflevel);
        if (!D2Win::Src::D2WinButton::IsPressed(gUIGameListLevelRestrictionCheckbox)) {
          Storm::Source::SReg::SRegSaveValue("Diablo II", "LVL_REST", 0, 0x29a);
        } else {
          pwszValue = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gUILevelRestrictionEditBox->sControl);
          D2Lang::WideCharToUTF8(szValue, (const UnicodeChar*)pwszValue, 5);
          Storm::Source::SReg::SRegSaveValue("Diablo II", "LVL_REST", 0, atoi(szValue));
        }
      }

      ChatDlg::CreateGame(&sGameCreatePacket, Fog::Src::Safesock::GetLocalIp());
      if (!D2MCPClient::McpConnect::HasPeerName()) {
        ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(D2Lang::StrTable::strtable::GetLocaleString(0x147b), nullptr);
        UpdateGameListFilter();
        return 1;
      }

      gnMCPCreateGamePendingFlag = 0;
      ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(D2Lang::StrTable::strtable::GetLocaleString(0x147b), (ChatDlgCallback)UIMenuTitleClickCallback);
      D2Win::Src::D2WinMain::MessagePump(PollMCPJoinD2GSPump);
      ChatDlg::FormsFreeListEx();
      if (gnMCPCreateGamePendingFlag) {
        ChatDlg::CancelGameCreate();
      }
      UpdateGameListFilter();
      if (D2MCPClient::McpConnect::GetIsMPCJoinSuccesfull()) {
        UIMenuWaitInLine();
      }
    }

    return 1;
}

// Opens the editable profile dialog for the logged-in account (D2IniData_multiplayer->szLastBnetAccount).
// ReadUserProfile reads the current sex, location and description; on success the edit forms are created
// (gnProfileDialogMode = 2) with edit limits 8, 40 and 200, focus goes to the sex box (all empty) or the
// description box, and sSetProfileUser records szCharacterName and the hardcore/expansion flags.
// OnPressProfileOK writes the edits back.
void __fastcall CreateEditProfileDialog(char * szCharacterName, int nHardcoreFlag, int nExpansionFlag) {
    static FORMS_PredefinedFormStrc gtFormProfileEditBackground = {
    /* .neD2FormType = */ FORM_Image,
    /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ &gpDC6PlayerProfileBckg2,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileEditAccountName = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1b0, 0x93, 0x9b, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileEditSex = {
    /* .neD2FormType = */ FORM_EditBox,
    /* .aParams = */ { 0x2c3, 0x9b, 0x37, 0x14 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileEditLocation = {
    /* .neD2FormType = */ FORM_EditBox,
    /* .aParams = */ { 0x1b0, 0xcf, 0x103, 0x14 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileEditDescription = {
    /* .neD2FormType = */ FORM_EditBox,
    /* .aParams = */ { 0x1b0, 0x183, 0x147, 0x96 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x8
};

    char szDescription[204];
    char szLocation[44];
    char szSex[12];
    char* pszLastAccount = D2IniData_multiplayer->szLastBnetAccount;
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    uint32_t bProfileRead = ChatDlg::ReadUserProfile(pszLastAccount, szSex, szLocation, szDescription);
    if (!bProfileRead) {
      return;
    }

    ChatDlg::FreeAllForms();
    gnProfileDialogMode = 2;
    gpProfileEditBackground = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileEditBackground);
    gpProfileEditAccountName = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileEditAccountName);
    D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpProfileEditAccountName, pszLastAccount);
    gpProfileEditSex = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileEditSex);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gpProfileEditSex, szSex);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpProfileEditSex, 8);
    gpProfileEditLocation = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileEditLocation);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gpProfileEditLocation, szLocation);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpProfileEditLocation, 0x28);
    gpProfileEditDescription = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileEditDescription);
    D2Win::Src::D2WinEditBox::SetTextFromAnsi(gpProfileEditDescription, szDescription);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpProfileEditDescription, 200);
    gpProfileCloseButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileCloseButton);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpProfileCloseButton);
    gpProfileOKButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileOkButton);
    if (!gbIsChannelScreen) {
      gpProfileLadderButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileLadderButton);
    }

    UIMenuPlayerProfileLabels();
    D2Win::Src::D2WinEditBox::LinkTabOrder(gpProfileEditDescription, gpProfileEditSex);
    D2Win::Src::D2WinEditBox::LinkTabOrder(gpProfileEditSex, gpProfileEditLocation);
    D2Win::Src::D2WinEditBox::LinkTabOrder(gpProfileEditLocation, gpProfileEditDescription);
    if (szSex[0] == '\0' && szLocation[0] == '\0' && szDescription[0] == '\0') {
      D2Win::Src::D2WinMain::SetFocusedControl(&gpProfileEditSex->sControl);
    } else {
      D2Win::Src::D2WinMain::SetFocusedControl(&gpProfileEditDescription->sControl);
      D2Win::Src::D2WinEditBox::SelectAll(gpProfileEditDescription);
    }

    sSetProfileUser(nHardcoreFlag, nExpansionFlag, szCharacterName);
}

// Opens the read-only profile dialog for another chat user. szUserName is the clicked "Character*Account"
// string; GetAccountName takes the account, ReadUserProfile reads its sex, location and description, and on
// success the view forms are created (gnProfileDialogMode = 1), the description is shown one CR LF line at a
// time, and sSetProfileUser records szCharacterName and the hardcore/expansion flags for the ladder button.
void __fastcall CreateViewProfileDialog(char * szUserName, char * szCharacterName, int nHardcoreFlag, int nExpansionFlag) {
    static FORMS_PredefinedFormStrc gtFormProfileViewBackground = {
    /* .neD2FormType = */ FORM_Image,
    /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ &gpDC6PlayerProfileBckg,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ nullptr,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileViewAccountName = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1b0, 0x93, 0x9b, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x0
};
    static FORMS_PredefinedFormStrc gtFormProfileViewSex = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x2c3, 0x93, 0x37, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x22
};
    static FORMS_PredefinedFormStrc gtFormProfileViewLocation = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1b0, 0xc7, 0x103, 0xc },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x20
};
    static FORMS_PredefinedFormStrc gtFormProfileViewDescription = {
    /* .neD2FormType = */ FORM_TextBox,
    /* .aParams = */ { 0x1b0, 0x183, 0x147, 0x96 },
    /* .nExtraParam = */ 0x0,
    /* .nLabelAsLocaleStringId = */ 0x0,
    /* .pDC6 = */ nullptr,
    /* .fpOnPressCallback = */ nullptr,
    /* .pTypeData = */ nullptr,
    /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
    /* .nFlagsOrType = */ 0x0
};

    char szDescription[204];
    char szLocation[44];
    char szSex[12];
    char* pszAccountName = GetAccountName(szUserName);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    uint32_t bProfileRead = ChatDlg::ReadUserProfile(pszAccountName, szSex, szLocation, szDescription);
    if (!bProfileRead) {
      return;
    }

    ChatDlg::FreeAllForms();
    gnProfileDialogMode = 1;
    gpProfileViewBackground = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileViewBackground);
    gpProfileViewAccountName = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileViewAccountName);
    D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpProfileViewAccountName, pszAccountName);
    gpProfileViewSex = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileViewSex);
    D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpProfileViewSex, szSex);
    gpProfileViewLocation = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileViewLocation);
    D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpProfileViewLocation, szLocation);
    gpProfileViewDescription = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileViewDescription);
    char szDelim[] = "\r\n";
    char* pszDescLine = strtok(szDescription, szDelim);
    while (pszDescLine) {
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpProfileViewDescription, pszDescLine);
      pszDescLine = strtok(nullptr, szDelim);
    }

    gpProfileOKButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileOkButton);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpProfileOKButton);
    if (!gbIsChannelScreen) {
      gpProfileLadderButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(&gtFormProfileLadderButton);
    }

    UIMenuPlayerProfileLabels();
    ChatDlg::LauncherRestoreFocusToControl();
    sSetProfileUser(nHardcoreFlag, nExpansionFlag, szCharacterName);
}

void __stdcall UIMenuJoinGame() {
    static uint32_t gdwJoinGameListRefreshTick;

    uint16_t* pwszLocale;
    int nServerDownState = ChatDlg::IsServerDown();
    if (nServerDownState == -1) {
      pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x1413);
      ChatDlg::UIMenuDrawSpecificJoinGameError(pwszLocale, nullptr);
      return;
    }

    gpOOGJoinGameButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x2a);
    /* Join game label */ gpCtlJoinGameLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x2b);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x141f);
    D2Win::Src::D2WinImage::SetTextW(gpCtlJoinGameLabel, pwszLocale);
    /* Game name box */ pUIGameUsername = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x2c);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x149a);
    D2Win::Src::D2WinImage::SetTextW(pUIGameUsername, pwszLocale);
    /* game password box */ pUIGamePassword = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x2d);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x1469);
    D2Win::Src::D2WinImage::SetTextW(pUIGamePassword, pwszLocale);
    /* Game name players labewl */ pUIGamePlayers = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x2e);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x149b);
    D2Win::Src::D2WinImage::SetTextW(pUIGamePlayers, pwszLocale);
    gpCtlGameListStatus = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x32);
    gpOOGLobbyControl2 = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 100);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpOOGLobbyControl2);
    gpOogGamePasswordEditControl = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x2f);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpOogGamePasswordEditControl, 0x10);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gpOogGamePasswordEditControl, (fpD2WinEditBoxFilter)SendGamePassword);
    D2Win::Src::D2WinEditBox::SetChangeCallback(gpOogGamePasswordEditControl, EditboxCallbackOOGUtilSetJoinGameError);
    gpCtlGameListTop = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x30);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpCtlGameListTop, 0x10);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gpCtlGameListTop, (fpD2WinEditBoxFilter)FilterPrintableAsciiChar);
    D2Win::Src::D2WinEditBox::LinkTabOrder(gpOogGamePasswordEditControl, gpCtlGameListTop);
    D2Win::Src::D2WinEditBox::LinkTabOrder(gpCtlGameListTop, gpOogGamePasswordEditControl);
    gpOOGGameListTextBox = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x31);
    int32_t bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
    if (bHasPeerName) {
      D2Win::Src::D2WinTextBox::SetColumnCount(gpOOGGameListTextBox, 2);
      D2Win::Src::D2WinTextBox::SetColumnWidth(gpOOGGameListTextBox, 1, 0x87);
    }

    gpOogGameListDetailsPanelControl = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x37);
    DWORD dwElapsed = GetTickCount() - gdwJoinGameListRefreshTick;
    if (dwElapsed >= 5000) {
      gdwJoinGameListRefreshTick += dwElapsed;
      RequestGameList();
    }

    D2Win::Src::D2WinMain::SetFocusedControl(&gpOogGamePasswordEditControl->sControl);
    gnFilteredGameListCount = 0;
    nGameListDifficultyFilter = 0;
    SetJoinGameError();
}

// Opens the Battle.net CREATE GAME dialog (title string 0x141e): if isServerDown returns -1 shows "Server
// Down" (0x1413) instead; if an MCP join is in progress runs UIMenuWaitInLine instead. Otherwise creates the
// dialog forms (game name edit box, max players when HasPeerName, level restriction, difficulty) and loads
// LVL_REST and MAX_PLAYER via LoadLevelRestrictionSetting and LoadMaxPlayersSetting.
void __stdcall OpenCreateGameDialog() {
    uint16_t* pwszLocale;
    int bRegReadOk = ChatDlg::IsServerDown();
    if (bRegReadOk == -1) {
      pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x1413);
      ChatDlg::UIMenuDrawSpecificJoinGameError(pwszLocale, nullptr);
      return;
    }

    BOOL bJoinSucceeded = D2MCPClient::McpConnect::GetIsMPCJoinSuccesfull();
    if (bJoinSucceeded) {
      UIMenuWaitInLine();
      return;
    }

    D2IniData_multiplayer->nDifficulty = 0;
    gpCtlCreateGameDlgBackground = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x40);
    gpCtlCreateGameDlgTitle = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x41);
    /* CREATE GAME */ pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x141e);
    D2Win::Src::D2WinImage::SetTextW(gpCtlCreateGameDlgTitle, pwszLocale);
    gpCtlGameNameLabelOrQueueStatus = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x42);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x149a);
    D2Win::Src::D2WinImage::SetTextW(gpCtlGameNameLabelOrQueueStatus, pwszLocale);
    gpCtlCreateGamePasswordLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x43);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x1488);
    D2Win::Src::D2WinImage::SetTextW(gpCtlCreateGamePasswordLabel, pwszLocale);
    gUIGameListServerMessageText = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x44);
    pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x1489);
    D2Win::Src::D2WinImage::SetTextW(gUIGameListServerMessageText, pwszLocale);
    int32_t bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
    if (bHasPeerName) {
      gUIGameListMaxPlayersLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x45);
      /* Max. Number of Players: */ pwszLocale = D2Lang::StrTable::strtable::GetLocaleString(0x148a);
      D2Win::Src::D2WinImage::SetTextW(gUIGameListMaxPlayersLabel, pwszLocale);
    }

    gUIGameListCreateButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4d);
    gpCtlCreateGameDlgCancelButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 100);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpCtlCreateGameDlgCancelButton);
    gpOogGameNameEditControl = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x48);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpOogGameNameEditControl, 0x10);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gpOogGameNameEditControl, (fpD2WinEditBoxFilter)SendPasswordPacket);
    D2Win::Src::D2WinEditBox::SetChangeCallback(gpOogGameNameEditControl, EditboxCallbackOOGUtilRefreshGameList);
    gUIGameListGameNameEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x49);
    D2Win::Src::D2WinEditBox::SetMaxLength(gUIGameListGameNameEditBox, 0x10);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gUIGameListGameNameEditBox, (fpD2WinEditBoxFilter)FilterPrintableAsciiChar);
    gUIGameListGamePasswordEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4a);
    D2Win::Src::D2WinEditBox::SetMaxLength(gUIGameListGamePasswordEditBox, 0x20);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gUIGameListGamePasswordEditBox, (fpD2WinEditBoxFilter)IsFirstCharPrintableAscii);
    sprintf(gszOogLevelRestrictionText, "%d", 4);
    sprintf(gszOogMaxPlayersText, "%d", 4);
    bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
    if (bHasPeerName) {
      gUIGameListMaxPlayersEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4b);
      D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUIGameListMaxPlayersEditBox, gszOogMaxPlayersText);
      D2Win::Src::D2WinEditBox::SetMaxLength(gUIGameListMaxPlayersEditBox, 3);
      D2Win::Src::D2WinEditBox::SetFilterCallback(gUIGameListMaxPlayersEditBox, (fpD2WinEditBoxFilter)D2Win::Src::D2WinEditBox::FilterDigitChar);
      D2Win::Src::D2WinEditBox::SetChangeCallback(gUIGameListMaxPlayersEditBox, EditBoxInputRefreshGameListForMaxPlayers);
      gUIGameListLevelRestrictionCheckbox = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4e);
      D2Win::Src::D2WinButton::SetPressed(gUIGameListLevelRestrictionCheckbox, 1);
      gUIGameListLevelRestrictionInactiveImage = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4f);
      gUILevelRestrictionEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4c);
      D2Win::Src::D2WinEditBox::SetTextFromAnsi(gUILevelRestrictionEditBox, gszOogLevelRestrictionText);
      D2Win::Src::D2WinEditBox::SetMaxLength(gUILevelRestrictionEditBox, 3);
      D2Win::Src::D2WinEditBox::SetFilterCallback(gUILevelRestrictionEditBox, (fpD2WinEditBoxFilter)D2Win::Src::D2WinEditBox::FilterDigitChar);
      D2Win::Src::D2WinEditBox::SetChangeCallback(gUILevelRestrictionEditBox, EditBoxInputRefreshGameListForLevelRestriction);
      D2Win::Src::D2WinMain::SetControlVisible(&gUILevelRestrictionEditBox->sControl, 0);
      gUIGameListLevelRestrictionLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x46);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148b), 5, (bool)0, 0);
      gUIGameListLevelRestrictionLevelsLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x47);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLevelsLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148c), 5, (bool)0, 0);
      gUIGameListMaxPlayersUpButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x56);
      gUIGameListMaxPlayersDownButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x57);
      gUIGameListLevelRestrictionUpButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x58);
      gUIGameListLevelRestrictionDownButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x59);
      gUIGameListLevelRestrictionInactiveArrowButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x5a);
      D2Win::Src::D2WinButton::SetImageIndex(gUIGameListMaxPlayersDownButton, 2);
      D2Win::Src::D2WinButton::SetImageIndex(gUIGameListLevelRestrictionDownButton, 2);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveArrowButton, 1);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionInactiveArrowButton, 0);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionUpButton, 0);
      D2Win::Src::D2WinMain::SetControlActive(&gUIGameListLevelRestrictionDownButton->sControl, 0);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionUpButton, 0);
      D2Win::Src::D2WinMain::SetControlVisible(&gUIGameListLevelRestrictionDownButton->sControl, 0);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gpOogGameNameEditControl, gUIGameListGameNameEditBox);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gUIGameListGameNameEditBox, gUIGameListGamePasswordEditBox);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gUIGameListGamePasswordEditBox, gUIGameListMaxPlayersEditBox);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gUIGameListMaxPlayersEditBox, gUILevelRestrictionEditBox);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gUILevelRestrictionEditBox, gpOogGameNameEditControl);
      LoadLevelRestrictionSetting();
      LoadMaxPlayersSetting();
    } else {
      D2Win::Src::D2WinEditBox::LinkTabOrder(gpOogGameNameEditControl, gUIGameListGameNameEditBox);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gUIGameListGameNameEditBox, gUIGameListGamePasswordEditBox);
      D2Win::Src::D2WinEditBox::LinkTabOrder(gUIGameListGamePasswordEditBox, gpOogGameNameEditControl);
      gUIGameListMaxPlayersLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x45);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListMaxPlayersLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148a), 5, (bool)0, 0);
      gUIGameListLevelRestrictionLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x46);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148b), 5, false, 0);
      gUIGameListLevelRestrictionLevelsLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x47);
      D2Win::Src::D2WinTextBox::SetText(gUIGameListLevelRestrictionLevelsLabel, D2Lang::StrTable::strtable::GetLocaleString(0x148c), 5, false, 0);
      gUIGameListLevelRestrictionInactiveImage = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x4f);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveImage, 1);
      gUIGameListLevelRestrictionInactiveArrowButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x5a);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListLevelRestrictionInactiveArrowButton, 1);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListLevelRestrictionInactiveArrowButton, 0);
      gUIGameListMaxPlayersInactiveImage = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x5b);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListMaxPlayersInactiveImage, 1);
      gUIGameListMaxPlayersInactiveArrowButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x5c);
      D2Win::Src::D2WinMain::SetControlActive(gUIGameListMaxPlayersInactiveArrowButton, 1);
      D2Win::Src::D2WinMain::SetControlVisible(gUIGameListMaxPlayersInactiveArrowButton, 0);
    }

    int nDifficultySelected = 0;
    unsigned long nRegValue = 0;
    bRegReadOk = Storm::Source::SReg::SRegLoadValue("Diablo II", "DIFF_LEVEL", 0, (int32_t*)&nRegValue);
    if (!bRegReadOk) {
      Storm::Source::SReg::SRegSaveValue("Diablo II", "DIFF_LEVEL", 0, 0);
    }

    int nActLevel = (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & 0x1f00) >> 8;
    gUIGameListDifficultyHellButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x52);
    gUIGameListActLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x55);
    gUIGameListDifficultyNightmareButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x51);
    gUIGameListPlayerListText = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x54);
    int nExpansion = *(uint8_t*)&D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & 0x20;
    if (!nExpansion && nActLevel >= 8 || nActLevel >= 10) {
      D2Win::Src::D2WinTextBox::SetText(gUIGameListActLabel, D2Lang::StrTable::strtable::GetLocaleString(0x2720), 4, false, 0);
      if (nRegValue == 2) {
        D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyHellButton, 1);
        CreateGameDifflevel = 2;
        D2IniData_multiplayer->nDifficulty = 2;
        nDifficultySelected = 1;
      }
    } else {
      D2Win::Src::D2WinTextBox::SetText(gUIGameListActLabel, D2Lang::StrTable::strtable::GetLocaleString(0x2720), 5, false, 0);
      ChatDlg::SetControlParent(&gUIGameListDifficultyHellButton->sControl);
    }

    if (!nExpansion && nActLevel >= 4 || nActLevel >= 5) {
      D2Win::Src::D2WinTextBox::SetText(gUIGameListPlayerListText, D2Lang::StrTable::strtable::GetLocaleString(0x2721), 4, false, 0);
      if (nRegValue == 1) {
        D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNightmareButton, 1);
        CreateGameDifflevel = 1;
        D2IniData_multiplayer->nDifficulty = 1;
        nDifficultySelected = 1;
      }
    } else {
      D2Win::Src::D2WinTextBox::SetText(gUIGameListPlayerListText, D2Lang::StrTable::strtable::GetLocaleString(0x2721), 5, false, 0);
      ChatDlg::SetControlParent(&gUIGameListDifficultyNightmareButton->sControl);
    }

    gUIGameListStatusLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x53);
    D2Win::Src::D2WinTextBox::SetText(gUIGameListStatusLabel, D2Lang::StrTable::strtable::GetLocaleString(0x2722), 4, false, 0);
    gUIGameListDifficultyNormalButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x50);
    if (!nDifficultySelected) {
      D2Win::Src::D2WinButton::SetPressed(gUIGameListDifficultyNormalButton, 1);
      CreateGameDifflevel = 0;
    }

    D2Win::Src::D2WinMain::SetFocusedControl(&gpOogGameNameEditControl->sControl);
    bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
    if (!bHasPeerName) {
      return;
    }

    OnPressLevelRestrictionCheckbox(nullptr);
}

// Returns the account part of a Battle.net user string "Character*Account": the text after '*', or szUserName
// itself when there is no '*' or nothing follows it.
char * __fastcall GetAccountName(char * szUserName) {
    char* pszAccountName;
    char* pszSep = Storm::Source::SSTR::SStrChr(szUserName, '*');
    if (!(!pszSep || (pszAccountName = pszSep + 1 , pszSep[1] == '\0'))) {
      return pszAccountName;
    }

    pszAccountName = szUserName;
    return pszAccountName;
}

void __fastcall CopyChannelName(char * szText1, char * szText2) {
    if (*szText1 != '*') {
      char* pszChannel;
      pszChannel = Storm::Source::SSTR::SStrChr(szText1, '*');
      if (pszChannel) {
        memcpy(szText2, szText1, (intptr_t)pszChannel - (intptr_t)szText1);
        szText2[(intptr_t)pszChannel - (intptr_t)szText1] = '\0';
        return;
      }
    }

    Storm::Source::SSTR::SStrCopy(szText2, szText1, 0x7fffffff);
}

int __stdcall CheckUsername1(D2ControlMsg * pControlMsg) {
    char szMessage[256];
    uint16_t* pwszInput = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpChatDlgInputEditBox->sControl);
    if (!pwszInput) {
      return 1;
    }

    int32_t nLength = D2Lang::Unicode::UNISYS::strlen(pwszInput);
    if (nLength) {
      int nSendResult;
      D2Lang::Unicode::UNISYS::WideToMultiByte(szMessage, (uint16_t*)pwszInput, 0x100);
      nSendResult = ChatDlg::SendChatMessage(szMessage, 0);
      return nSendResult;
    }

    return 1;
}

int __stdcall CheckUsername2(D2ControlMsg * pControlMsg) {
    char szMessage[256];
    uint16_t* pwszInput = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpChatDlgInputEditBox->sControl);
    if (!pwszInput) {
      return 1;
    }

    int32_t nLength = D2Lang::Unicode::UNISYS::strlen(pwszInput);
    if (nLength) {
      int nSendResult;
      D2Lang::Unicode::UNISYS::WideToMultiByte(szMessage, (uint16_t*)pwszInput, 0x100);
      nSendResult = ChatDlg::SendChatMessage(szMessage, 1);
      return nSendResult;
    }

    return 1;
}

int __stdcall CheckUsername3(D2ControlMsg * pControlMsg) {
    DWORD dwTickNow;
    char szFormattedMsg[300];
    char szMessage[300];
    uint16_t* pwszInput = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpChatDlgInputEditBox->sControl);
    if (pwszInput) {
      int32_t nLength;
      nLength = D2Lang::Unicode::UNISYS::strlen(pwszInput);
      if (nLength) {
        D2Lang::Unicode::UNISYS::WideToMultiByte(szMessage, (uint16_t*)pwszInput, 300);
        if (szMessage[0] != '/') {
          dwTickNow = GetTickCount();
          if (dwTickNow >= gdwLastChatSendTick + 1000) {
            gdwLastChatSendTick = dwTickNow;
            sprintf(szFormattedMsg, "/me %s", szMessage);
            ChatDlg::SendChatMessage(szFormattedMsg, 0);
          }
        }
      }
    }

    return 1;
}

void __stdcall AppendChatText(uint16_t * wszText) {
    uint16_t* pwszMatch;
    int32_t nTotalLen;
    int32_t nLength = D2Lang::Unicode::UNISYS::strlen(wszText);
    if (!(nLength < 500)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x300);
      exit(-1);
    }

    {
      uint16_t* pwszNewlineToken;
      pwszNewlineToken = D2Lang::StrTable::strtable::GetLocaleString(0xf9a);
      nLength = D2Lang::Unicode::UNISYS::strlen(pwszNewlineToken);
      pwszMatch = (uint16_t*)D2Lang::Unicode::UNISYS::strstr((uint16_t*)wszText, (uint16_t*)pwszNewlineToken);
      while (pwszMatch && pwszMatch[nLength] != L'\0') {
        nTotalLen = D2Lang::Unicode::UNISYS::strlen(pwszMatch);
        memmove(pwszMatch, pwszMatch + nLength + 1, (nTotalLen - nLength) * sizeof(uint16_t));
        pwszMatch = (uint16_t*)D2Lang::Unicode::UNISYS::strstr((uint16_t*)wszText, (uint16_t*)pwszNewlineToken);
      }

      return;
    }
}

} // namespace D2Multi::OOGUtilities