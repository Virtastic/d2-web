#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;

typedef struct HIMC__ * HIMC;

typedef struct HKL__ * HKL;

typedef uint16_t LANGID;

typedef struct tagCANDIDATELIST * LPCANDIDATELIST;

D2_PACKED_BEGIN struct __attribute__((packed)) ChatCommandProcessor_Slotm580_At208 {
    BYTE _pad0[520];
    uint16_t wszMsgBuffer4[260]; // WCHAR[260], CONTAINER_InitializeBuffer(2, 0x104)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) ChatCommandProcessor_Slotm990_At208 {
    BYTE _pad0[520];
    uint16_t wszMsgBuffer2[260]; // WCHAR[260], CONTAINER_InitializeBuffer(2, 0x104)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) ChatCommandProcessor_Slotm990_At30c {
    BYTE _pad0[780];
    char szCommandParam[260]; // sExtractCommandParameter(0x104)
}; D2_PACKED_END

struct D2BNetChatEventStrc {
    int nEventId; // 0x00 chat event id; ProcessBattleNetMessage switches on it (4/6/10 whisper/broadcast/whisper-sent)
    uint32_t nUserFlags; // SID_CHATEVENT user flags
    uint32_t nPing; // SID_CHATEVENT ping
    uint32_t nIpAddress; // SID_CHATEVENT IP address (defunct)
    uint32_t nAccountNumber; // SID_CHATEVENT account number (defunct)
    uint32_t nRegAuthority; // SID_CHATEVENT registration authority (defunct)
    char szUserAndText[464]; // 0x18 packed strings: the user name, then the text right after its NUL
};

#ifndef D2_DEFINED_D2ChatCommandStrc
#define D2_DEFINED_D2ChatCommandStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ChatCommandStrc {
    char * pszCommand; // command text, e.g. "/players"
    short nCommandType; // 3 = whole-line match, otherwise prefix match; low byte is the value returned through pbCommandType
    int bTakesParameter; // non-zero: tokenize a parameter after the command
    int bAllowedInSinglePlayer; // zero: skipped unless the game type is not GAMETYPE_SINGLEPLAYER
}; D2_PACKED_END

#endif // D2_DEFINED_D2ChatCommandStrc
#ifndef D2_DEFINED_D2ChatPacketBuildStrc
#define D2_DEFINED_D2ChatPacketBuildStrc
struct D2ChatPacketBuildStrc {
    uint8_t nCmd; // 0x15 chat, 0x14 overhead
    uint8_t nMsgType; // 1 normal (ParseCommand out), 2 whisper
    uint8_t nIMEMode;
    char szMsg[256]; // the last character is forced NUL
    char szTarget[17]; // whisper target; Send_Chat copies up to 16
};

#endif // D2_DEFINED_D2ChatPacketBuildStrc
#ifndef D2_DEFINED_D2ChatPlayerNameNodeStrc
#define D2_DEFINED_D2ChatPlayerNameNodeStrc
struct D2ChatPlayerNameNodeStrc {
    char szName[512];
    int32_t nPlayerId;
    struct D2ChatPlayerNameNodeStrc * pNext;
};

#endif // D2_DEFINED_D2ChatPlayerNameNodeStrc
union ChatCommandProcessor_Slotm580 {
    uint16_t wszMsgBuffer3[520]; // WCHAR[520], CONTAINER_InitializeBuffer(2, 0x208)
    ChatCommandProcessor_Slotm580_At208 sMsgBuffer4;
};

union ChatCommandProcessor_Slotm990 {
    uint16_t wszMsgBuffer1[520]; // WCHAR[520], CONTAINER_InitializeBuffer(2, 0x208)
    ChatCommandProcessor_Slotm990_At208 sMsgBuffer2;
    ChatCommandProcessor_Slotm990_At30c sCommandParam;
};

namespace D2Client::UI::Chat {

void __stdcall InputHandleIMENotify(struct D2UIMouseMsgStrc * pMsg);
uint8_t __stdcall CheckIMELanguage();
void __stdcall ResetIMEState(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InitIME();
void __stdcall ShutdownIME();
void __stdcall InitEmpty2();
void __stdcall ShutdownEmpty();
void __stdcall DrawIMEComposition(int32_t nPosX, int32_t nPosY);
void __stdcall DrawIMECandidates();
void __stdcall DrawChatInput();
void __stdcall RestoreFromHistory();
void __stdcall ScrollHistory(int32_t nDirection);
BOOL __stdcall ParseCommand(char * * ppszText, uint8_t * pbCommandType, char * szOutParam);
void __stdcall CheckChatboxBounds(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleChatScroll(struct D2UIMouseMsgStrc * pMsg);
bool __fastcall IsWideStringASCII(uint16_t * wszText);
void __stdcall InitHistoryIndices();
void __stdcall ClearInput();
// Routes incoming BNet chat packet by type - handles whispers, emotes, broadcasts, system messages
BOOL __stdcall ProcessBattleNetMessage();
void __stdcall InputHandleChatCharInput(struct D2UIMouseMsgStrc * pMsg);
void StaticInitGwszChatInputText();
void StaticInitGaChatHistoryBuffer();
void StaticInitGwcIMECompositionString();
void StaticInitGwcImeCompositionBuffer();
// 10 internal functions (defined in .cpp)

} // namespace D2Client::UI::Chat