#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2ControlStrc;
struct D2IniConfigStrc;
struct D2WinEditBox;

struct _STARTUPINFOA {
    DWORD cb;
    LPSTR lpReserved;
    LPSTR lpDesktop;
    LPSTR lpTitle;
    DWORD dwX;
    DWORD dwY;
    DWORD dwXSize;
    DWORD dwYSize;
    DWORD dwXCountChars;
    DWORD dwYCountChars;
    DWORD dwFillAttribute;
    DWORD dwFlags;
    WORD wShowWindow;
    WORD cbReserved2;
    LPBYTE lpReserved2;
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2LanGameEntryStrc {
    uint8_t field_0x0;
    char szGameName[16];
    char szGameDesc[34];
    uint16_t nPort;
    uint8_t field_0x35[2];
    uint32_t dwIpAddress;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2McpGameInfoStrc
#define D2_DEFINED_D2McpGameInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2McpGameInfoStrc {
    int nHasMoreData; // 1 if bytes remain after this game's strings
    uint16_t wRequestId;
    uint16_t wPad06;
    uint32_t dwGameId;
    uint32_t dwElapsedSeconds;
    uint8_t nLevelMin;
    uint8_t nLevelRange;
    uint8_t nMaxPlayers;
    uint8_t nPad13;
    int32_t nPlayerCount;
    int32_t nGameToken;
    char szGameName[16];
    char szGameDescription[32];
    uint16_t awPlayerClass[16];
    uint16_t awPlayerLevel[16];
    char aszPlayerName[16][16];
}; D2_PACKED_END

#endif // D2_DEFINED_D2McpGameInfoStrc
namespace D2Multi::OOGUtilities {

int __stdcall DisableControlCallback(struct D2ControlMsg * pControlMsg);
// Edit-box key filter installed via SetMaxLength (set site) (fpFilterCallback). Clears the TCP/IP game-list selection then returns 1.
int __stdcall EditboxCallbackD2WinTextBoxSetSelectedLine(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
int __stdcall WaitMCPThreadDonePump(int nFrameIndex);
int __stdcall PollMCPCharLogonPump(int nFrameIndex);
int __stdcall OpenBrowserWithURL(struct D2ControlMsg * pControlMsg);
void __stdcall OpenChannelDialog();
void __fastcall JoinChannelAndFreeForms(char * szChannelName);
int __stdcall JoinChannelFromInput(struct D2ControlStrc * dwUnused);
int __stdcall JoinDefaultChannel(struct D2ControlMsg * pControlMsg);
int __stdcall HandleChannelListDoubleClick(struct D2ControlMsg * pControlMsg);
void __stdcall AbleToJoinGameOrBanned(int32_t bBanned);
int __stdcall JoinOrCreateGame(DWORD dwUnused);
// Attempts to restore MCP connection: displays connection message, creates thread if peer data exists, sends CharLogon packet. Returns 1 on success, 0 on failure.
uint32_t __stdcall RestoreMCPConnection();
int32_t __fastcall AppModeMultiplayerReturnAppModeCaller(struct D2IniConfigStrc * pD2IniConfig);
int __stdcall ChatSendOutOfGameMessage();
BOOL __stdcall OnPressChatWarningOk(struct D2ControlMsg * pControlMsg);
int __stdcall SendChatMessageWide(uint16_t * wszText);
int __fastcall SetBits12To14(uint32_t * pFlags, int nValue);
char * __fastcall GetStringEnd(char * szText);
uint32_t __fastcall CheckCharacterLevel(uint8_t * pszLevelChars);
void __fastcall AddGameToCache(struct D2McpGameInfoStrc * pGameInfo);
void __stdcall RefreshGameListDisplay();
void __fastcall SetPendingJoinGame(char * szText, uint16_t wRequestId);
void __stdcall RequestGameInfo();
void __fastcall DisplayGameDetails(struct D2McpGameInfoStrc * pGameInfo);
void __stdcall UIMenuDestroyLobbyAndJoinGameForms();
void __stdcall LoadMaxPlayersSetting();
void __stdcall UpdateGameListFilter();
BOOL __stdcall OnPressMaxPlayersUp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressMaxPlayersDown(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLevelRestrictionUp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLevelRestrictionDown(struct D2ControlMsg * pControlMsg);
BOOL __stdcall SendPasswordPacket(DWORD dwEditBox, DWORD dwPosition, char * szText);
BOOL __stdcall IsFirstCharPrintableAscii(DWORD dwEditBox, DWORD dwPosition, char * szText);
BOOL __stdcall FilterPrintableAsciiChar(DWORD dwEditBox, DWORD dwPosition, char * szText);
void __stdcall RefreshGameList();
void __stdcall SetJoinGameError();
int __stdcall EnterChatPumpCallback(int nFrameIndex);
int __stdcall UIMenuTitleClickCallback(void * pUnused);
int __stdcall PollMCPJoinD2GSPump(int nFrameIndex);
BOOL __stdcall OnPressWaitInLineCancel(struct D2ControlMsg * pControlMsg);
int32_t __fastcall HandleGameListEntry(char * szText1, char * szText2, struct D2LanGameEntryStrc * pEntry);
int __stdcall ProcessGameListEntry(struct D2ControlStrc * pControl);
// OnPress handler that does nothing and returns 1.
BOOL __stdcall OnPressNoAction(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressDifficultyNormal(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressDifficultyNightmare(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressDifficultyHell(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuPlayerProfileLabels();
void __stdcall CloseProfileDialog();
BOOL __stdcall OnPressProfileLadder(struct D2ControlMsg * pControlMsg);
void __fastcall GetProfileCharacterName(char * szDest);
BOOL __stdcall OnPressProfileClose(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressProfileOK(struct D2ControlMsg * pControlMsg);
int __stdcall UIMenuDialogWindowChatCommands();
int __stdcall FreeChatCommandsDialog();
void __stdcall RequestGameListFromServer();
void __stdcall RequestGameList();
BOOL __stdcall SendGamePassword(DWORD dwEditBox, DWORD dwPosition, char * szText);
int __stdcall EditboxCallbackOOGUtilSetJoinGameError(void * pUnknown);
int __stdcall HandleGameCreation(struct D2ControlMsg * pControlMsg);
void __stdcall UpdateLevelRestrictionControls();
void __stdcall LoadLevelRestrictionSetting();
void __stdcall UIMenuWaitInLine();
BOOL __stdcall OnTimerRefreshWaitInLine(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLevelRestrictionCheckbox(struct D2ControlMsg * pControlMsg);
int __stdcall EditboxCallbackOOGUtilRefreshGameList(void * pUnknown);
int __stdcall EditBoxInputRefreshGameListForMaxPlayers(void * pUnknown);
int __stdcall EditBoxInputRefreshGameListForLevelRestriction(void * pUnknown);
BOOL __stdcall MCPPrepareGameCreatePacket(struct D2ControlStrc * pControl);
void __fastcall CreateEditProfileDialog(char * szCharacterName, int nHardcoreFlag, int nExpansionFlag);
void __fastcall CreateViewProfileDialog(char * szUserName, char * szCharacterName, int nHardcoreFlag, int nExpansionFlag);
void __stdcall UIMenuJoinGame();
void __stdcall OpenCreateGameDialog();
char * __fastcall GetAccountName(char * szUserName);
void __fastcall CopyChannelName(char * szText1, char * szText2);
int __stdcall CheckUsername1(struct D2ControlMsg * pControlMsg);
int __stdcall CheckUsername2(struct D2ControlMsg * pControlMsg);
int __stdcall CheckUsername3(struct D2ControlMsg * pControlMsg);
void __stdcall AppendChatText(uint16_t * wszText);
// 3 internal functions (defined in .cpp)

} // namespace D2Multi::OOGUtilities