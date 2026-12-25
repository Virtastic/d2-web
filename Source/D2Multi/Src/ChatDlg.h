#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2ControlMsg;
struct D2IniConfigStrc;
struct D2WinEditBox;
struct D2WinTextBox;
struct DC6;
struct mcp0x03data;
typedef uint32_t eD2FormType;
#ifndef D2_DEFINED_FN_ChatDlgCallback
#define D2_DEFINED_FN_ChatDlgCallback
typedef int (__stdcall *ChatDlgCallback)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_Mouse
#define D2_DEFINED_FN_Mouse
typedef BOOL (__stdcall *Mouse)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(struct D2IniConfigStrc * pD2IniConfig);
#endif

struct D2WinButton;
struct D2WinSmack;

#ifndef D2_DEFINED_D2ChatDlgUnknown_0x10
#define D2_DEFINED_D2ChatDlgUnknown_0x10
struct D2ChatDlgUnknown_0x10 {
    char * pszText;
    int32_t nColor;
    int32_t nLength;
    struct D2ChatDlgUnknown_0x10 * pNext;
};

#endif // D2_DEFINED_D2ChatDlgUnknown_0x10
struct D2LadderRowBufStrc {
    uint16_t wszCell[256]; // cleared as 0x80 dwords; ladder cell text
    char szName[256];
};

#ifndef D2_DEFINED_D2LobbyControlsStrc
#define D2_DEFINED_D2LobbyControlsStrc
struct D2LobbyControlsStrc {
    struct D2ControlStrc * pLobbyForm0;
    struct D2ControlStrc * pLobbyForm1;
    struct D2ControlStrc * pLobbyForm2;
    struct D2ControlStrc * pLobbyForm3;
    struct D2ControlStrc * pLobbyForm4;
    struct D2ControlStrc * pLobbyForm5;
    struct D2WinButton * pCtlLobbyCreateButton; // also gpCtlLobbyJoinGame
    struct D2WinButton * pCtlLobbyChannelButton; // also gpCtlLobbyConfirmJoin
    struct D2WinButton * pCtlLobbyJoinButton; // also gpCtlLobbyCreateGame
    struct D2WinButton * pCtlLobbyLadderButton; // also gpCtlLobbyChannelList
    struct D2ControlStrc * pCtlLobbyGameModePanel;
    struct D2ControlStrc * pCtlLobbyUserListPrevPageButton; // also gpCtlLobbyUserListPanel
    struct D2ControlStrc * pCtlLobbyUserListNextPageButton; // also gpCtlLobbyUserListPanel2
    struct D2ControlStrc * pCtlLobbyUserListPrevLineButton; // also gpCtlLobbyFormD
    struct D2ControlStrc * pCtlLobbyUserListNextLineButton; // also gpCtlLobbyFormE
    struct D2ControlStrc * pCtlLobbyUnknownPanel;
    struct D2WinSmack * pCtlLobbyLadderMode;
};

#endif // D2_DEFINED_D2LobbyControlsStrc
#ifndef D2_DEFINED_D2SmackerContextStrc
#define D2_DEFINED_D2SmackerContextStrc
struct D2SmackerContextStrc {
    void * hSmack; // struct Smack*; NULL = not open. Passed straight to SmackWait/SmackDoFrame/SmackNextFrame. Fields read off it match the published RAD Smack layout: +0x04 Width, +0x08 Height, +0x0C Frames, +0x68 NewPalette, +0x6C Palette, +0x374 FrameNum.
    char eMode; // 's'=smk video, 'p'=pcx/bitmap static
    uint8_t nPad[3]; // alignment padding
    int nX; // screen X / width used by blit functions
    int nY; // screen Y / height used by blit functions
};

#endif // D2_DEFINED_D2SmackerContextStrc
struct D2UiLevelLineTextStrc {
    uint16_t wszLevelLine[100];
    char szNameAndTitle[100];
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinButton {
    D2ControlStrc sControl;
    int nButtonFlags; // Button behaviour flags. Bits 0x3 (either bit): Push fires fpOnPress on mouse down, Mouse skips the release and the release callback, Draw pins bPressedInside to 1 while pressed. Bit1 0x2 additionally toggles bPressed/bPressedInside on each Push. Bit2 0x4 skips button.wav. Bits 3-6 unverified (scroll_up, scroll_down, transparent, hotkey_label).
    BOOL bPressed; // Set by Push (mouse down; toggled for flag bit1 buttons), cleared by Mouse (mouse up) unless nButtonFlags & 3. Was pDC6Hover: never a DC6, only 0/1.
    BOOL bPressedInside; // Set with bPressed; while held Draw refreshes it from sIsPointInside unless nButtonFlags & 3 (then pinned to 1); Mouse fires fpOnPress on release only if set. Was pDC6Click: never a DC6, only 0/1.
    int nClickAnimState; // Click animation counter: 0=idle, 1=clicked, 2=releasing
    int nHotkeyVK; // Hotkey virtual-key code (0 = none). A key message other than WM_CHAR (0x102) whose wParam equals it runs fpPush then fpMouse, i.e. a click (HandleHotkey); set from D2WinButton nHotkeyVK, which also installs that handler as fpKey only when non-zero.
    int nFrameOffsetSecondary; // Additional frame offset for secondary/alternate image set
    int nFrameOffsetDisabled; // Frame offset when button is disabled/not hovering
    int nCurrentImageIndex; // Current active image/frame index (set via SetImageIndex)
    int nFontId; // Font ID for label text rendering
    uint16_t wszLabel[256]; // Wide-char label text buffer (512 bytes, set via SetTextWithFont or SetLocalizedTextWithFont)
    int nTextColor; // Text color index for label rendering
    BOOL (__stdcall *fpHoverCallback)(struct D2ControlMsg *); // Optional callback invoked each frame when mouse is over button
    int bMouseOver; // Bool: 1 if mouse is currently over button, updated each Draw frame
    int32_t nHotkeyStringId; // String table ID for hotkey label (rendered below main label when flag bit6 set)
}; D2_PACKED_END

#ifndef D2_DEFINED_FORMS_PredefinedFormStrc
#define D2_DEFINED_FORMS_PredefinedFormStrc
D2_PACKED_BEGIN struct __attribute__((packed)) FORMS_PredefinedFormStrc {
    eD2FormType neD2FormType;
    int aParams[4];
    int32_t nExtraParam; // AnimImage = D2WinAnimImage nStaticFrameDelay (40 ms units; records 0xb2/0xb3 give 1); struct DC6* for ImageEx; Button = hotkey virtual-key code passed as D2WinButton nHotkeyVK (0xd VK_RETURN on OK buttons, 0x1b VK_ESCAPE on Cancel/back buttons, 0x26/0x28 arrow keys, 0 = none); generic int for others
    int nLabelAsLocaleStringId;
    struct DC6 * * pDC6;
    BOOL (__stdcall *fpOnPressCallback)(struct D2ControlMsg *);
    void * pTypeData; // Constructor argument whose meaning depends on neD2FormType (FormsCreateAnyForm): EditBox = fpD2WinEditBoxSubmit* submit callback (e.g. SendChatMessageWide); Image = struct D2WinImageHitArea*; AnimImage = FORMS_AnimFrameStrc[5] state table, D2WinAnimImage pAnimFrames (e.g. gaCharSelectAnimFramesAmazon); TextBox = int[3] scrollbar geometry x,y,height (gaMultiTextBoxScrollbarGeom*); Button = initial image index 0/2/4/6 (D2WinButton nCurrentImageIndex); List = item array. Unused (0) for the other types.
    void * pFontOrCallback; // Constructor argument whose meaning depends on neD2FormType (FormsCreateAnyForm): EditBox = font id pair (gaMenuFormFontParams*); Image = Key* handler; AnimImage = fpD2WinAnimImageNotify* (e.g. SetAmazonDescription); TextBox = font params (gaMenuFormFontParams*/gaMultiFormFontParams*); Button = Mouse* hover callback (e.g. DisableControlIfDataNonZero); List = font id pointer; AccountList = font data. Unused (0) for the other types.
    uint32_t nFlagsOrType; // Button = nButtonFlags (D2WinButton bit flags: 0, 1, 2, 4, 6, 8, 0x10, 0x20, 0x40 occur); uint32 flags/count for TextBox/EditBox/AccountList
}; D2_PACKED_END

#endif // D2_DEFINED_FORMS_PredefinedFormStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinSmack {
    D2ControlStrc sControl;
    char szFilePath[256]; // strncpy(pSmack->szFilePath, szFilePath, 0x100) at LoadAndDecodeSmacker
    D2SmackerContextStrc sSmackerCtx; // embedded smacker context buffer (hSmack+eMode+nX+nY)
}; D2_PACKED_END

namespace D2Multi::ChatDlg {

// App mode multiplayer init: stash module handle and return pointer to AppModeMultiplayerReturnAppModeCaller.
fnAppModeRun * (__fastcall AppModeMultiplayerInit)(HMODULE hModule);
// Multiplayer app mode shutdown (no-op).
void __stdcall AppModeMultiplayerShutdown();
// Battle.net game creation and joining functions - handle both realm and open bnet modes
BOOL __fastcall JoinGame(int16_t nJoinId, char * szGameName, char * szPassword, char * szServerIp);
int __fastcall GetFlag0x04(int nFlags);
void __stdcall ImageLoadPredefinedImagesExEx();
void __stdcall LauncherFreeLauncherImages();
void __stdcall LauncherRestoreFocusToControl();
BOOL __stdcall OnPressUserListPrevPage(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressUserListNextPage(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressUserListPrevLine(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressUserListNextLine(struct D2ControlMsg * pControlMsg);
// Sets the active state of the game-list cache control pGameListCache via SetControlActive.
BOOL __fastcall LauncherSetGameListCacheActive(BOOL bActive);
BOOL __stdcall IsLobbyInitialized();
void __stdcall LauncherFreeLauncherForms();
int __stdcall IsServerDown();
void __stdcall UIMenuCantTestItBeacuseItCrash();
void __stdcall FreeLobbyChatForms();
void __stdcall ProcessPendingMessages();
int __fastcall DisplayTimestampedMessage(uint32_t nUnixTime, char * pszMessage);
int __stdcall EnqueueClearMessage();
int __fastcall AppendTextToTextBox(uint16_t * wszText, int32_t nLineStyle);
BOOL __fastcall AppendTextToTextBoxForComCallback(uint16_t * wszText, int32_t nLineStyle);
int __fastcall FormsDisplayBattleNetNews(uint16_t * wszText);
void __stdcall UpdateChannelOkButtonState();
BOOL __stdcall DetectCDKeyInString(char * szText);
void __stdcall FormsFreeListEx();
void __fastcall UIMenuDrawTitleAndSubtitleOnCenterScreen(uint16_t * wszTitle, uint16_t * wszSubTitle);
int __stdcall FreeListCallback(struct D2ControlMsg * pControlMsg);
BOOL __stdcall InvokeCallbackIfSet(struct D2ControlMsg * pControlMsg);
void __stdcall OpenLadderTypeMenu();
int __stdcall UpdateButtonVisibility();
void __fastcall RequestLadderRank(char * szText, int32_t bHardcore, int32_t nLadderRequestMode);
// Scrolls the ladder board up one page: selected rank -= gnLadderScrollPageSize, clamped at 0.
BOOL __stdcall OnPressLadderPageUp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderPageDown(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuLadderBoardPrintClassButtonLabels();
void __stdcall DisableAllLadderButtons();
void __stdcall ClearLadderBoard();
BOOL __stdcall OnPressLadderOverall(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderAmazon(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderSorceress(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderNecromancer(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderPaladin(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderBarbarian(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderDruid(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderAssassin(struct D2ControlMsg * pControlMsg);
void __stdcall ClearChatHistory();
void __fastcall SetControlParent(struct D2ControlStrc * pControl);
int __stdcall PollUserProfileReply(int nFrameIndex);
uint32_t __fastcall SendProfileData(char * szAccount, char * szSex, char * szLocation, char * szDescription);
BOOL __stdcall ToggleLadderNews(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressChatCommandsOK(struct D2ControlMsg * pControlMsg);
void __stdcall RefreshGameNameDisplay();
void __stdcall FreePlayerNameList();
int __stdcall CancelGameCreate();
void __stdcall FreeAllForms();
BOOL __stdcall SetDestroyCallback(uint32_t dwUnused, ChatDlgCallback pfnCallback);
int __stdcall HandleTabCompletion(::D2WinEditBox * pEditBox, int nSize, char * szText);
int __fastcall UIMenuDrawSpecificJoinGameError(uint16_t * wszText, ChatDlgCallback pfnCallback);
void __stdcall ResetButtonsAndForms();
void __stdcall CreateAllForms();
// Battle.net game creation and joining functions - handle both realm and open bnet modes
uint32_t __fastcall CreateGame(mcp0x03data * pMcpData, char * szServerIp);
// Change callback of gpCtlChannelNameEditBox: calls UpdateChannelOkButtonState and returns 1.
int __stdcall EditboxCallbackChatDlgUpdateChannelOkButtonState(void * pUnknown);
BOOL __stdcall OnPressChatWarningCancel(struct D2ControlMsg * pControlMsg);
void __fastcall UIMenuDrawTitleOnCenterSmaller(uint16_t * wszTitle, ChatDlgCallback pCallback);
void __fastcall UIMenuPrintSmallTitleOnCenterScreen(uint16_t * wszText, ChatDlgCallback pCallback);
// OnPress handler: UpdateButtonVisibility, then FreeAllForms; returns 1.
BOOL __stdcall OnPressCloseDialog(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressCloseLadderBoard(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UpdateChatRoomList();
BOOL __stdcall OnTimerRequestLadderData(struct D2ControlMsg * pControlMsg);
// Updates ladder board display after player click - renders rank cells with class colors and experience
void __fastcall HandleChatListClick(int32_t nStartRank, int32_t nRankCount, int32_t nEntryIndex, char nFilterMode, uint8_t * nLadderData);
void __stdcall UIMenuLadderBoardPrintClassesAndTableHeaders();
void __stdcall OpenLadderClassicSoftcore();
void __stdcall OpenLadderClassicHardcore();
void __stdcall OpenLadderExpansionSoftcore();
void __stdcall OpenLadderExpansionHardcore();
BOOL __stdcall OnPressLadderClassicSoftcore(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderExpansionSoftcore(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressLadderExpansionHardcore(struct D2ControlMsg * pControlMsg);
uint32_t __fastcall ReadUserProfile(char * szAccount, char * szSex, char * szLocation, char * szDescription);
void __fastcall StorePlayerName(uint32_t nPlayerId, uint32_t nDataLength, void * pMessageData);
int __fastcall RunChatLobbyScreen(struct D2IniConfigStrc * pD2IniConfig);
BOOL __stdcall OnPressLadderClassicHardcore(struct D2ControlMsg * pControlMsg);
void __fastcall HandleChatCommands(char * szText);
int __fastcall SendChatMessage(char * szText, int32_t bUseChannelPrefix);
void StaticInitChatMultiplayerUIActive();
void StaticInitGbChatLobbyInitialize();
// 16 internal functions (defined in .cpp)

} // namespace D2Multi::ChatDlg