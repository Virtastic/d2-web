// Public interface of D2MCPClient: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2McpGameInfoStrc;
struct mcp0x03data;

#ifndef D2_DEFINED_FN_pfnMCPGameListEntry
#define D2_DEFINED_FN_pfnMCPGameListEntry
typedef void (__fastcall *pfnMCPGameListEntry)(uint32_t nEntryField0, uint32_t nEntryCount, uint32_t nEntryField2, uint8_t nListFlag, void * pEntryData);
#endif
#ifndef D2_DEFINED_FN_pfnMCPMessage
#define D2_DEFINED_FN_pfnMCPMessage
typedef void (__fastcall *pfnMCPMessage)(uint32_t nMessageId, uint32_t nDataLength, void * pMessageData);
#endif
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif

// Functions
namespace D2MCPClient::McpConnect {
HANDLE __stdcall GetMCPThread();
void __stdcall FreeMCP();
int32_t __stdcall HasPeerName();
BOOL __stdcall ReadAndParsePacket();
char * __stdcall GetD2GSConnectIp();
int16_t __stdcall GetD2GSRequestId();
int32_t __stdcall GetD2GSGameToken();
void __stdcall SetD2GSJoinResult(int32_t nResult);
int32_t __stdcall GetD2GSJoinResult();
BOOL __stdcall GetConnectionEstablished();
void __stdcall SetConnectionEstablished(BOOL bEstablished);
BOOL __stdcall GetCharLogonSuccess();
void __stdcall SetCharLogonSuccess(BOOL bSuccess);
BOOL __stdcall GetJoinGameSuccess();
void __stdcall SetJoinGameSuccess(BOOL bSuccess);
BOOL __stdcall GetCreateGameSuccess();
void __stdcall SetCreateGameSuccess(BOOL bSuccess);
struct D2McpGameInfoStrc * __stdcall GetCharSelectBuffer();
void __stdcall ClearCharSelectBuffer();
uint32_t __stdcall GetD2GSGameHash();
void __stdcall SendCharCreate(char * szCharName, uint32_t dwClassId, uint32_t dwStatus);
void __stdcall SendCharLogonThunk(char * szText);
uint32_t __stdcall GetJoinTimestamp();
BOOL __stdcall GetIsMPCJoinSuccesfull();
void __stdcall SetIsMPCJoinSuccesfull(BOOL bSuccess);
void * __stdcall GetCharListPacket();
void __stdcall CopyCharListToGlobal(char * pBytes, uint32_t nSize);
void __stdcall MCPConnectCreateThread(uint32_t * pSrcState);
void __fastcall SendCreateGame(mcp0x03data * pMcpData, int16_t nRequestId);
void __fastcall SendJoinGame(char * szGameName, char * szGamePassword, uint16_t nRequestId);
void __fastcall SendGameList(char * szText, uint16_t wRequestIdArg);
void __fastcall SendGameInfo(char * szText, uint16_t wRequestIdArg);
void __fastcall SendCharDelete(char * szCharName, uint16_t wRequestIdArg);
void __fastcall SendCharUpgrade(char * szCharName);
void __fastcall SendRequestLadderData(uint8_t nLadderFilterMode, uint16_t wRequestId);
void __stdcall SendMotd();
void __stdcall SendCancelGameCreate();
int __stdcall SendCharList2();
void __fastcall SendCharRank(char * szText, uint32_t bHardcore, uint32_t nLadderRequestMode);
void __fastcall SetGameListCallbacks(pfnMCPGameListEntry pfnEntryCallback, pfnVoidNoArgCallback pfnCompleteCallback);
void __fastcall SetMessageCallback(pfnMCPMessage pfnCallback);
} // namespace D2MCPClient::McpConnect

extern uint8_t gMCPGameListBuffer[28680];
