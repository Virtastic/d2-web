#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
#ifndef D2_DEFINED_FN_pfnTextMessageCompare
#define D2_DEFINED_FN_pfnTextMessageCompare
typedef int32_t (__fastcall *pfnTextMessageCompare)(uint16_t * pnCodeA, uint16_t * pnCodeB);
#endif

#ifndef D2_DEFINED_D2SCmdPresetTalkMessageStrc
#define D2_DEFINED_D2SCmdPresetTalkMessageStrc
struct D2SCmdPresetTalkMessageStrc {
    short nMessage;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int nType;
    struct D2SCmdPresetTalkMessageStrc * pPrev;
};

#endif // D2_DEFINED_D2SCmdPresetTalkMessageStrc
#ifndef D2_DEFINED_D2SCmdPresetTalkMessageListStrc
#define D2_DEFINED_D2SCmdPresetTalkMessageListStrc
struct D2SCmdPresetTalkMessageListStrc {
    struct D2PoolManagerStrc * pMemory;
    uint16_t nCount;
    uint8_t field_0x6;
    uint8_t field_0x7;
    struct D2SCmdPresetTalkMessageStrc * pMessage;
};

#endif // D2_DEFINED_D2SCmdPresetTalkMessageListStrc
namespace D2Common::Text {

struct D2SCmdPresetTalkMessageListStrc * __stdcall AllocTxtMessageForPacket0x27(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxtMessageForPacket0x27(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text);
void __stdcall AddNewGossipText(struct D2SCmdPresetTalkMessageListStrc * pGossipText, int32_t nStringIndex, int32_t bMenu);
int32_t __stdcall CountMessagesOfType2(struct D2SCmdPresetTalkMessageListStrc * pMsgList);
uint16_t __stdcall GetMessageByIndex(struct D2SCmdPresetTalkMessageListStrc * pMsgList, int32_t nTargetIndex);
uint16_t __stdcall OverheadGetMessageType0(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text, int32_t nIndex);
uint16_t __stdcall OverheadGetMessageType1(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text, int32_t nTargetIndex);
void __stdcall BuildPacket0x27Messages(struct D2SCmdPresetTalkMessageListStrc * pTxtMsg, uint8_t * pOutMessageData);
void __stdcall StoreMessages(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text, uint8_t * pPacketData);
void __stdcall SortMessageList(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text);
void __stdcall RemoveMessageById(struct D2SCmdPresetTalkMessageListStrc * ppPoolManager, int16_t nMessageId);
int32_t __fastcall CompareMessagesByCode(uint16_t * pnCodeA, uint16_t * pnCodeB);
void __thiscall SortMessages(uint16_t nCount, uint16_t * pEntries, pfnTextMessageCompare pfnCompare);
// 1 internal function (defined in .cpp)

} // namespace D2Common::Text