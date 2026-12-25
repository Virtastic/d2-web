#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2McpGameInfoStrc;
struct MCPPacketSrv0x04;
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

D2_PACKED_BEGIN struct __attribute__((packed)) MCP_CHARCREATE {
    char nPacketId;
    DWORD dwCharClass;
    WORD wCharFlags;
    char szCharName[1025];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) MCP_CREATEGAME {
    char nPacketId;
    short RequestId;
    int nGameFlags;
    char nAlways1;
    char nDifference;
    char nMaxPlayers;
    char szStrings[1026];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketClt0x01 {
    char nPacketId;
    int MCPCookie;
    int MCPStatus;
    uint32_t MCPChunk1[2];
    uint32_t MCPChunk2[12];
    char BnetName[1027];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketClt0x05 {
    uint8_t nPacketId;
    uint16_t wRequestId;
    uint32_t dwGameField;
    char szData[1025];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketClt0x16 {
    uint8_t nPacketId;
    uint32_t bHardcore;
    uint32_t nLadderRequestMode;
    char szData[1027];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketClt0x19 {
    uint8_t nPacketId;
    uint32_t nRequestedCount; // characters requested (MCP 0x19 CHARLIST2)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketCltStr {
    uint8_t nPacketId;
    uint16_t wRequestId;
    char szData[1025];
}; D2_PACKED_END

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
BOOL __fastcall IncomingReturn(char * pBytes, uint32_t nSize);
void __stdcall SetListGameSuccess(BOOL bSuccess);
void __stdcall SetCharDeleteSuccess(BOOL bSuccess);
void __stdcall SetGameNameAndPassword(int32_t nDifficulty, char * szGameName, char * szPassword);
void __stdcall SetCharUpgradeSuccess(BOOL bSuccess);
void __stdcall SetCharCreateSuccess(BOOL bSuccess);
void __stdcall SetD2GSConnectReady(BOOL bReady);
void __stdcall SetJoinTimestamp(uint32_t nJoinTimestamp);
void __stdcall McpConnectionLoop(int * pnStartupInfo);
// lpStartAddress parameter of CreateThread
uint32_t __stdcall ThreadHandler();
int32_t __fastcall SendStartUp(int * pnStartupInfo);
void __fastcall SendCharCreate2(char * szCharName, DWORD dwCharClassFlags, WORD dwUnused);
void __fastcall SendCharLogon(char * szText);
void __fastcall SendPacket0x08(char * szText, uint16_t wRequestIdArg);
void __fastcall SendPacket0x0B(char * szText1, char * szText2);
BOOL __fastcall IncomingReturn4(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingSetD2GSJoinResultAndSignal(char * pPacket);
BOOL __fastcall ReceiveCharCreate(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCharLogon(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCreateGame(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveJoinGame(struct MCPPacketSrv0x04 * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveGameInfo(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceivePacket0x08(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceivePacket0x09(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCharDelete(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCharUpgrade(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceivePacket0x0B(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceivePacket0x0C(char * pBytes, uint32_t nSize);
// Handles incoming MCP packet 0x0E. Parses the null-terminated string starting at offset 1 of the packet data and forwards it with its computed length.
BOOL __fastcall ReceiveGameNameAndPassword(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceivePacket0x0D(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceivePacket0x0F(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveGameServerAddress(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveLadderData(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveMotd(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCreateQueue(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCharList(char * pBytes, uint32_t nSize);
BOOL __fastcall ReceiveCharList2(char * pBytes, uint32_t nSize);
BOOL __fastcall HandleIncomingPacket(char * pBytes, uint32_t nSize);
BOOL __fastcall SocketCallbackDispatch(uint8_t * pPacketBuf, int nPacketSize, void * pContext);
void __stdcall SanitizeWideString(uint16_t * wszText);
BOOL __fastcall ReceiveGameList(char * pBytes, uint32_t nSize);
// 1 internal function (defined in .cpp)

} // namespace D2MCPClient::McpConnect