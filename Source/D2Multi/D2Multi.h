// Public interface of D2Multi: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CharSelCompStrc;
struct D2ControlMsg;
struct D2ControlStrc;
struct D2IniConfigStrc;
struct D2WinButton;
struct D2WinSmack;
struct DC6;

#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(struct D2IniConfigStrc * pD2IniConfig);
#endif

#ifndef D2_DEFINED_D2ChannelUserNameNodeStrc
#define D2_DEFINED_D2ChannelUserNameNodeStrc
struct D2ChannelUserNameNodeStrc {
    char szUsername[50];
    char szFormattedName[18];
    struct D2ChannelUserNameNodeStrc * pNext;
};
#endif // D2_DEFINED_D2ChannelUserNameNodeStrc
#ifndef D2_DEFINED_D2ChannelUserStrc
#define D2_DEFINED_D2ChannelUserStrc
struct D2ChannelUserStrc {
    int nSortRank; // Sort rank or reserved; always zeroed on alloc
    char szUsername[50]; // Raw username with optional *clan prefix
    char szFormattedName[48]; // Formatted display name
    uint8_t pbCharData[16]; // Character visual data (class, items)
    char szCharItems[16]; // Item/equipment string data
    uint8_t nCharClassId; // Character class ID passed to AllocCharSelectComponent; 7=unknown
    uint8_t abCharLevel[3]; // +0 padding after nCharClassId, +1..+2 the uint16 character level
    uint16_t nFlags; // Bits: 0x8=moderator, 0x4=squelch, 0x20=expansion, 0x1F00=level tier
    int nCharLevel; // Char level/progress (low short) from ReadEncodedInt14Bit(+4)
    uint32_t nStatusFlags; // Bits: 0x1=DND, 0x2=away, 0x8=channel op, 0x20=friend
    bool bIsLadder; // Is a ladder character
    uint8_t abCharProgress[7]; // [0]=act/diff byte pbFieldPtr[7], [1]=pbFieldPtr[8] (0xff normalized to 0); [2..6] padding before pComposite
    struct D2CharSelCompStrc * pComposite; // Visual character composite
    int nHardcoreFlag; // Hardcore incompatibility flag
    int nDeadFlag; // Dead/death incompatibility flag (nFlags bit 0x8)
    int nExpansionFlag; // Expansion incompatibility flag
    int nLadderFlag; // Char flag from nFlags bit 0x40 (>>6 & 1)
    struct D2ChannelUserStrc * pNext; // Next user in linked list
};
#endif // D2_DEFINED_D2ChannelUserStrc
#ifndef D2_DEFINED_D2ChatDlgUnknown_0x10
#define D2_DEFINED_D2ChatDlgUnknown_0x10
struct D2ChatDlgUnknown_0x10 {
    char * pszText;
    int32_t nColor;
    int32_t nLength;
    struct D2ChatDlgUnknown_0x10 * pNext;
};
#endif // D2_DEFINED_D2ChatDlgUnknown_0x10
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

// Functions
namespace D2Multi::ChatDlg {
// App mode multiplayer init: stash module handle and return pointer to AppModeMultiplayerReturnAppModeCaller.
fnAppModeRun * (__fastcall AppModeMultiplayerInit)(HMODULE hModule);
// Multiplayer app mode shutdown (no-op).
void __stdcall AppModeMultiplayerShutdown();
// Battle.net game creation and joining functions - handle both realm and open bnet modes
BOOL __fastcall JoinGame(int16_t nJoinId, char * szGameName, char * szPassword, char * szServerIp);
} // namespace D2Multi::ChatDlg
