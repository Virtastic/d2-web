#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CharSelCompStrc;
struct D2ControlMsg;

struct D2BnBannerAdMsgStrc {
    uint32_t dwBannerId;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    char * szFileName;
    void * pAllocation;
    void * pFileData;
    uint32_t dwFileSize;
};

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
namespace D2Multi::ComCallback {

int __stdcall EditboxCallbackCOMCallbackClearChannelUserList(void * pUnused);
char * __stdcall GetCurrentChannelName();
BOOL __fastcall ReturnTrueCallback(uint32_t dwUserFlags, uint32_t dwPing, char * szText1, char * szText2);
void __fastcall AddOrUpdateChannelUser(char * szUsername, uint8_t * pbRawData);
void __fastcall FormatChatMessage(char * szText1, char * szText2, char * szFormattedOutput);
BOOL __fastcall HandleGameListError(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szChannelName);
BOOL __fastcall IgnoreChatEvent(uint32_t dwUserFlags, uint32_t dwPing, char * szText1, char * szText2);
void __stdcall ClearChannelUserList();
void __fastcall FormatWhisperFrom(uint16_t * wszText, int szSenderName);
void __fastcall FormatWhisperTo(uint16_t * wszText, int szTargetName);
BOOL __stdcall CheckGameJoinability();
BOOL __stdcall ChatDlgOpenChatCommandsDialogRestoreFocus2(struct D2ControlMsg * pControlMsg);
void __stdcall UpdateChannelUserList();
void __stdcall ClearChannelListView();
BOOL __fastcall HandleChannelJoin(uint32_t dwUserFlags, uint32_t dwPing, char * szUsername, uint8_t * pbRawData);
void __fastcall BroadcastChatMessage(char * szMessageBody);
BOOL __fastcall HandleWhisperMessage(uint32_t dwUserFlags, uint32_t dwPing, char * szUsername, char * szText);
BOOL __fastcall AppendErrorMessage(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szText);
BOOL __fastcall AppendInfoMessage(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szText);
BOOL __fastcall HandleInfoRequest1(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szInfoArg);
BOOL __fastcall HandleInfoRequest2(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szInfoArg);
BOOL __fastcall ProcessWhisperCommand(uint32_t dwUserFlags, uint32_t dwPing, char * szRawText, char * szWhisperText);
BOOL __fastcall HandleWhisperReply(uint32_t dwUserFlags, uint32_t dwPing, char * szText, char * szAccountName);
BOOL __fastcall ProcessEmoteCommand(uint32_t dwUserFlags, uint32_t dwPing, char * szText, char * szEmoteArg);
void __fastcall ScrollChannelUserList(int32_t nScrollDelta);
BOOL __stdcall HandleUserListClick(struct D2ControlMsg * pnClickMsg);
BOOL __stdcall HandleGameListError1(struct D2ControlMsg * pControlMsg);
BOOL __stdcall HandleGameListError2(struct D2ControlMsg * pControlMsg);
struct D2ChannelUserStrc * __stdcall CreateChannelUserEntry(char * szUsername, uint32_t * pCharDataAndItems, uint32_t dwStatusFlags);
BOOL __fastcall AddChannelUser(uint32_t dwUserFlags, uint32_t dwPing, uint32_t * pszUsername, uint32_t * pCharData);
BOOL __fastcall OnChannelUserJoinedCallback(uint32_t dwUserFlags, uint32_t dwPing, uint32_t * pszUsername, uint32_t * pCharData);
void __stdcall RemoveChannelUser(char * szUsername);
void __stdcall ClearAllChannelUsers();
BOOL __fastcall HandleChannelUserLeave(uint32_t dwUserFlags, uint32_t dwPing, uint32_t * pUnused, uint32_t dwUnused);
BOOL __fastcall HandleJoinedChannel(uint32_t dwUserFlags, uint32_t dwPing, uint32_t dwUnused, char * szChannelName);
void __fastcall RemoveUserFromList(char * nStrBase, uint32_t * pnCarryMask);
BOOL __fastcall DetectCDKeyInMessage(char * szChatText, uint32_t * pnKeyHi, uint32_t * pnKeyLo);
// 12 internal functions (defined in .cpp)

} // namespace D2Multi::ComCallback