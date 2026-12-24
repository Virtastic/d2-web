#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2McpGameInfoStrc;
struct D2QSSocketStrc;
typedef void (__fastcall *pfnMCPPacketCallback)(uint16_t wPacketField, char * pPayload);
#ifndef D2_DEFINED_FN_pfnMCPGameListEntry
#define D2_DEFINED_FN_pfnMCPGameListEntry
typedef void (__fastcall *pfnMCPGameListEntry)(uint32_t nEntryField0, uint32_t nEntryCount, uint32_t nEntryField2, uint8_t nListFlag, void * pEntryData);
#endif
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif
#ifndef D2_DEFINED_FN_pfnMCPMessage
#define D2_DEFINED_FN_pfnMCPMessage
typedef void (__fastcall *pfnMCPMessage)(uint32_t nMessageId, uint32_t nDataLength, void * pMessageData);
#endif

extern D2McpGameInfoStrc g_CharSelectBuffer;
extern pfnMCPPacketCallback g_pfnMCPCallback1;
extern pfnMCPPacketCallback g_pfnMCPCallback2;
extern uint8_t gMCPGameListBuffer[28680];
extern uint16_t nMcpPacketSequence;
extern HANDLE pMCPEventHandle;
extern pfnMCPGameListEntry g_pfnMCPGameListCallback;
extern pfnVoidNoArgCallback g_pfnMCPGameListCompleteCallback;
extern pfnMCPMessage g_pfnMCPMessageCallback;

namespace D2MCPClient::McpConnect {
extern uint16_t D2GSRequestId;
extern uint32_t D2GSGameHash;
extern uint32_t D2GSGameToken;
extern D2QSSocketStrc * MCPD2QSSocket;
extern uint32_t D2GSJoinResult;
extern char D2GSConnectIp[18];
extern uint8_t * CharListPacket;
} // namespace D2MCPClient::McpConnect
