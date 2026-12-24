#include "Source/D2MCPClient/Src/McpConnect.h"
#include "Source/D2Client/MCPPacketSrv0x04.h"
#include "Source/D2Client/mcp0x03data.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Multi/OOGUtilities.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2MCPClient/Src/McpConnect.data.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_D2NET_CLIENT_MCPtoCLT
#define D2_DEFINED_FN_D2NET_CLIENT_MCPtoCLT
typedef BOOL (__fastcall *D2NET_CLIENT_MCPtoCLT)(char * pBytes, uint32_t nSize);
#endif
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

static char g_szMCPGamePassword[28] = {};
static uint32_t IsMcpGameJoinSuccesful = 0;
namespace D2MCPClient::McpConnect {
uint16_t D2GSRequestId = 0;
} // namespace D2MCPClient::McpConnect
namespace D2MCPClient::McpConnect {
uint32_t D2GSGameHash = 0;
} // namespace D2MCPClient::McpConnect
uint16_t nMcpPacketSequence = 0;
namespace D2MCPClient::McpConnect {
uint32_t D2GSGameToken = 0;
D2QSSocketStrc * MCPD2QSSocket = 0;
} // namespace D2MCPClient::McpConnect
static uint32_t gMCPConnectionState[0x52] = {};
static uint32_t g_nMCPJoinTimestamp = 0;
D2McpGameInfoStrc g_CharSelectBuffer = {};
static char g_szMCPGameName[4] = {};
static uint32_t g_bMCPJoinGameSuccess = 0;
namespace D2MCPClient::McpConnect {
uint32_t D2GSJoinResult = 0;
} // namespace D2MCPClient::McpConnect
static HANDLE MCPThread = 0;
namespace D2MCPClient::McpConnect {
char D2GSConnectIp[18] = {};
} // namespace D2MCPClient::McpConnect
static uint32_t g_bMCPCharLogonSuccess = 0;
static uint32_t g_bMCPConnectionEstablished = 0;
HANDLE pMCPEventHandle = 0;
static uint32_t g_bMCPCreateGameSuccess = 0;
namespace D2MCPClient::McpConnect {
uint8_t * CharListPacket = 0;
} // namespace D2MCPClient::McpConnect
pfnMCPPacketCallback g_pfnMCPCallback1 = (pfnMCPPacketCallback)0;
pfnMCPPacketCallback g_pfnMCPCallback2 = (pfnMCPPacketCallback)0;
pfnMCPGameListEntry g_pfnMCPGameListCallback = (pfnMCPGameListEntry)0;
pfnVoidNoArgCallback g_pfnMCPGameListCompleteCallback = (pfnVoidNoArgCallback)0;
pfnMCPMessage g_pfnMCPMessageCallback = (pfnMCPMessage)0;
uint8_t gMCPGameListBuffer[28680] = {};

namespace D2MCPClient::McpConnect {

BOOL __fastcall IncomingReturn(char * pBytes, uint32_t nSize) {
    return 1;
}

HANDLE __stdcall GetMCPThread() {
    return MCPThread;
}

void __stdcall FreeMCP() {
    if (MCPD2QSSocket) {
      Fog::Src::D2QSSocket::FreeD2QSSocket(MCPD2QSSocket);
      MCPD2QSSocket = 0;
    }
    if (MCPThread) {
      WaitForSingleObject(MCPThread, -1);
      CloseHandle(MCPThread);
      MCPThread = nullptr;
    }
    if (!pMCPEventHandle) {
      return;
    }

    CloseHandle(pMCPEventHandle);
    pMCPEventHandle = nullptr;
}

int32_t __stdcall HasPeerName() {
    sockaddr sPeerAddr;
    D2NetDataStrc* pNetData = Fog::Src::D2QSSocket::GetSafesock(MCPD2QSSocket);
    if (!pNetData) {
      return 0;
    }

    int nAddrLen = sizeof(sPeerAddr);
    return Fog::Src::Safesock::GetPeerNameDoesReturn(pNetData, &sPeerAddr, &nAddrLen);
}

BOOL __stdcall ReadAndParsePacket() {
    char szPacketBuf[1024];
    if (!MCPD2QSSocket) {
      return 0;
    }

    short int nBytesRead = Fog::Src::D2QSSocket::ReadBytesFromSocket(MCPD2QSSocket, szPacketBuf, 0x400);
    if (nBytesRead) {
      /* At self point nSize is removed from packet structure */ HandleIncomingPacket(szPacketBuf, (uint16_t)nBytesRead);
    }

    return 1;
}

char * __stdcall GetD2GSConnectIp() {
    return D2GSConnectIp;
}

int16_t __stdcall GetD2GSRequestId() {
    return D2GSRequestId;
}

int32_t __stdcall GetD2GSGameToken() {
    return D2GSGameToken;
}

void __stdcall SetD2GSJoinResult(int32_t nResult) {
    D2GSJoinResult = nResult;
}

int32_t __stdcall GetD2GSJoinResult() {
    return D2GSJoinResult;
}

BOOL __stdcall GetConnectionEstablished() {
    return g_bMCPConnectionEstablished;
}

void __stdcall SetConnectionEstablished(BOOL bEstablished) {
    g_bMCPConnectionEstablished = bEstablished;
}

BOOL __stdcall GetCharLogonSuccess() {
    return g_bMCPCharLogonSuccess;
}

void __stdcall SetCharLogonSuccess(BOOL bSuccess) {
    g_bMCPCharLogonSuccess = bSuccess;
}

BOOL __stdcall GetJoinGameSuccess() {
    return g_bMCPJoinGameSuccess;
}

void __stdcall SetJoinGameSuccess(BOOL bSuccess) {
    g_bMCPJoinGameSuccess = bSuccess;
}

BOOL __stdcall GetCreateGameSuccess() {
    return g_bMCPCreateGameSuccess;
}

void __stdcall SetCreateGameSuccess(BOOL bSuccess) {
    g_bMCPCreateGameSuccess = bSuccess;
}

void __stdcall SetListGameSuccess(BOOL bSuccess) {
}

void __stdcall SetCharDeleteSuccess(BOOL bSuccess) {
}

void __stdcall SetGameNameAndPassword(int32_t nDifficulty, char * szGameName, char * szPassword) {
    // The realm's two strings are kept to the room there is for them.
    Storm::Source::SSTR::SStrCopy((char*)g_szMCPGameName, szGameName, sizeof(g_szMCPGameName));
    Storm::Source::SSTR::SStrCopy((char*)g_szMCPGamePassword, szPassword, sizeof(g_szMCPGamePassword));
}

D2McpGameInfoStrc * __stdcall GetCharSelectBuffer() {
    return &g_CharSelectBuffer;
}

void __stdcall ClearCharSelectBuffer() {
    memset(&g_CharSelectBuffer, 0, sizeof(D2McpGameInfoStrc));
}

void __stdcall SetCharUpgradeSuccess(BOOL bSuccess) {
}

void __stdcall SetCharCreateSuccess(BOOL bSuccess) {
}

void __stdcall SetD2GSConnectReady(BOOL bReady) {
}

uint32_t __stdcall GetD2GSGameHash() {
    return D2GSGameHash;
}

void __stdcall SendCharCreate(char * szCharName, uint32_t dwClassId, uint32_t dwStatus) {
    SendCharCreate2(szCharName, dwClassId, (WORD)dwStatus);
}

void __stdcall SendCharLogonThunk(char * szText) {
    SendCharLogon(szText);
}

uint32_t __stdcall GetJoinTimestamp() {
    return g_nMCPJoinTimestamp;
}

void __stdcall SetJoinTimestamp(uint32_t nJoinTimestamp) {
    g_nMCPJoinTimestamp = nJoinTimestamp;
}

BOOL __stdcall GetIsMPCJoinSuccesfull() {
    return IsMcpGameJoinSuccesful;
}

void __stdcall SetIsMPCJoinSuccesfull(BOOL bSuccess) {
    IsMcpGameJoinSuccesful = bSuccess;
}

void * __stdcall GetCharListPacket() {
    return CharListPacket;
}

void __stdcall CopyCharListToGlobal(char * pBytes, uint32_t nSize) {
    uint8_t* pszCursor;
    if (CharListPacket) {
      D2_FREE_AT(CharListPacket, ".\\Src\\McpConnect.cpp", 0x21e);
      CharListPacket = 0;
    }
    if (!nSize) {
      return;
    }

    // A list whose names and portraits do not end inside it is not kept; the original game
    // reads on past its copy. (0x17: a count at +7, then for each a dword and two strings. 0x19 too.)
    if (*pBytes == '\x17' || *pBytes == '\x19') {
      if (nSize < 9) {
        return;
      }
      uint32_t nAt = 9;
      for (int nString = 0; nString < 2 * *(uint16_t*)(pBytes + 7); nString++) {
        nAt += (nString & 1) ? 0 : 4;
        const char* pNul = nAt < nSize ? (const char*)memchr(pBytes + nAt, 0, nSize - nAt) : nullptr;
        if (!pNul) {
          return;
        }
        nAt = (uint32_t)(pNul - pBytes) + 1;
      }
      // It halts on a count of 256 or more; such a list is not kept.
      for (uint32_t nWord = 1; nWord < 9; nWord += 2) {
        if (*(const uint16_t*)(pBytes + nWord) >= 0x100) {
          return;
        }
      }
    }

    CharListPacket = (uint8_t*)D2_ALLOC_AT(nSize, ".\\Src\\McpConnect.cpp", 0x227);
    memcpy(CharListPacket, pBytes, nSize);
    if (*pBytes == '\x17') {
      if (!(*(uint16_t*)(CharListPacket + 1) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x233);
        exit(-1);
      }
      if (!(*(uint16_t*)(CharListPacket + 3) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x234);
        exit(-1);
      }
      if (!(*(uint16_t*)(CharListPacket + 5) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x235);
        exit(-1);
      }
      if (!(*(uint16_t*)(CharListPacket + 7) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x236);
        exit(-1);
      }

      return;
    } else if (*pBytes == '\x19') {
      if (!(*(uint16_t*)(CharListPacket + 1) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x242);
        exit(-1);
      }
      if (!(*(uint16_t*)(CharListPacket + 3) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x243);
        exit(-1);
      }
      if (!(*(uint16_t*)(CharListPacket + 5) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x244);
        exit(-1);
      }
      if (!(*(uint16_t*)(CharListPacket + 7) < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x245);
        exit(-1);
      }

      pszCursor = CharListPacket + 9;
      for (int nChar = 0; nChar < *(uint16_t*)(CharListPacket + 7); nChar++) {
        pszCursor += 4;
        while (*pszCursor++) {
        }

        while (*pszCursor++) {
        }
      }

      return;
    } else {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x254);
      exit(-1);
    }
}

void __stdcall McpConnectionLoop(int * pnStartupInfo) {
    if (!pMCPEventHandle) {
      pMCPEventHandle = CreateEventA((LPSECURITY_ATTRIBUTES)0x0, 0, 0, (LPCSTR)0x0);
    }

    if (SendStartUp(pnStartupInfo) == -1) {
      D2GSJoinResult = 0xb;
      return;
    }

    DWORD dwEndTick = GetTickCount() + 60000;
    while (true) {
      if (!HasPeerName()) {
        break;
      }
      if (GetTickCount() >= dwEndTick) {
        break;
      }

      DWORD dwWaitResult = WaitForSingleObject(pMCPEventHandle, 0);
      if (dwWaitResult == 0) {
        return;
      }
      if (dwWaitResult != WAIT_TIMEOUT) {
        break;
      }

      Sleep(10);
    }

    D2GSJoinResult = 2;
}

// lpStartAddress parameter of CreateThread
uint32_t __stdcall ThreadHandler() {
    char bySendByte;
    char* szIpAddress = Fog::Src::Safesock::MakeIPV4AddressHumanFriendly(gMCPConnectionState[4]);
    D2GSJoinResult = 0;
    D2QSSocketStrc* NET_MCP_CLIENT_D2QSSocket = Fog::Src::D2QSSocket::D2QSSocketInit(szIpAddress, gMCPConnectionState[5], "clt->mcp");
    MCPD2QSSocket = NET_MCP_CLIENT_D2QSSocket;
    Fog::Src::D2QSSocket::SetCallbackHandler1(NET_MCP_CLIENT_D2QSSocket, (void*)SocketCallbackDispatch, nullptr);
    Fog::Src::D2QSSocket::MCPCreateConnectionThread(NET_MCP_CLIENT_D2QSSocket);
    int nSocketStatus = 0;
    D2NetDataStrc* pNetData = Fog::Src::D2QSSocket::GetSafesock(NET_MCP_CLIENT_D2QSSocket);
    if (pNetData) {
      int nWsaResult;
      Fog::Src::Safesock::GetSocketStatusAndWsaResultToArguments(pNetData, &nSocketStatus, &nWsaResult);
      if (!nSocketStatus) {
        if (NET_MCP_CLIENT_D2QSSocket != MCPD2QSSocket) {
          Fog::Src::D2QSSocket::BlockSocketIfValid(NET_MCP_CLIENT_D2QSSocket);
          return 0;
        }

        bySendByte = '\x01';
        Fog::Src::D2QSSocket::SendWithTimeout(NET_MCP_CLIENT_D2QSSocket, &bySendByte, 1);
        McpConnectionLoop((int*)gMCPConnectionState);
        return (uint32_t)!D2GSJoinResult;
      }
    }

    D2GSJoinResult = 2;
    return 0;
}

void __stdcall MCPConnectCreateThread(uint32_t * pSrcState) {
    if (MCPThread) {
      return;
    }

    memcpy(gMCPConnectionState, pSrcState, sizeof(gMCPConnectionState));
    MCPThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)ThreadHandler, (LPVOID)0x0, 0, (LPDWORD)&pSrcState);
}

} // namespace D2MCPClient::McpConnect