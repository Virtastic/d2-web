#include "Source/D2Net/Src/Server.h"
#include "Source/D2Net/Src/Client.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Net/D2Net.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Net/Src/Server.data.h"
#include "Source/D2Net/Src/Client.data.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/DataTbls/ObjectTbls.h"
#include "Source/D2Common/D2Common.globals.h"
#include <string.h>

#ifndef D2_DEFINED_FN_fpD2QServerLineHook
#define D2_DEFINED_FN_fpD2QServerLineHook
typedef void (__fastcall *fpD2QServerLineHook)(uint32_t nIpAddress, char * szFile, int nLine);
#endif

int NET_D2GS_CLIENT_INCOMING_SIZE[181] = {
    0x1,
    0x8,
    0x1,
    0xc,
    0x1,
    0x1,
    0x1,
    0x6,
    0x6,
    0xb,
    0x6,
    0x6,
    0x9,
    0xd,
    0xc,
    0x10,
    0x10,
    0x8,
    0x1a,
    0xe,
    0x12,
    0xb,
    -0x1,
    0x0,
    0xf,
    0x2,
    0x2,
    0x3,
    0x5,
    0x3,
    0x4,
    0x6,
    0xa,
    0xc,
    0xc,
    0xd,
    0x5a,
    0x5a,
    -0x1,
    0x28,
    0x67,
    0x61,
    0xf,
    0x0,
    0x8,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    -0x1,
    0x8,
    0xd,
    0x0,
    0x6,
    0x0,
    0x0,
    0xd,
    0x0,
    0xb,
    0xb,
    0x0,
    0x0,
    0x0,
    0x10,
    0x11,
    0x7,
    0x1,
    0xf,
    0xe,
    0x2a,
    0xa,
    0x3,
    0x0,
    0x0,
    0xe,
    0x7,
    0x1a,
    0x28,
    -0x1,
    0x5,
    0x6,
    0x26,
    0x5,
    0x7,
    0x2,
    0x7,
    0x15,
    0x0,
    0x7,
    0x7,
    0x10,
    0x15,
    0xc,
    0xc,
    0x10,
    0x10,
    0xa,
    0x1,
    0x1,
    0x1,
    0x1,
    0x1,
    0x20,
    0xa,
    0xd,
    0x6,
    0x2,
    0x15,
    0x6,
    0xd,
    0x8,
    0x6,
    0x12,
    0x5,
    0xa,
    0x0,
    0x14,
    0x1d,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x0,
    0x2,
    0x6,
    0x6,
    0xb,
    0x7,
    0xa,
    0x21,
    0xd,
    0x1a,
    0x6,
    0x8,
    -0x1,
    0xd,
    0x9,
    0x1,
    0x7,
    0x10,
    0x11,
    0x7,
    -0x1,
    -0x1,
    0x7,
    0x8,
    0xa,
    0x7,
    0x8,
    0x18,
    0x3,
    0x8,
    -0x1,
    0x7,
    -0x1,
    0x7,
    -0x1,
    0x7,
    -0x1,
    0x0,
    -0x1,
    -0x1,
    0x1,
    0x0,
    0x35,
    -0x1,
    0x5
};
static D2QServerStrc * gpQServer = 0;
static uint32_t gnDefaultClientGameToken = 0;
#if D2_TARGET_SERVER
// Set by QSERVER_CreateAndInitServer (below). Nonzero: the stream to every client is
// the raw one, every packet sent as SendPacketToClient sends a mode-2 packet.
static int gbServerRawStream = 0;
#endif

namespace D2Net::Game::Server {

SendPacketHook gpfnSendPacketHook = nullptr;

int __stdcall CreateThreadClientSocketOrSingleplayer() {
    BOOL bSinglePlayer = CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      return 2;
    }

    DWORD dwWaitResult = WaitForSingleObject(SERVER_THREAD, 100);
    if (!dwWaitResult) {
      if (SRC::Client::CLIENT_SocketToServer != -1) {
        bSinglePlayer = CheckIfConnectionTypeIsSinglePlayer();
        if (!bSinglePlayer) {
          EnterCriticalSection(&gNetClientCritSect);
          SRC::Client::gbClientConnected = 1;
          LeaveCriticalSection(&gNetClientCritSect);
        }

        hClientConnectionThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)SRC::Client::ThreadClientToServer, (LPVOID)0x0, 0, (LPDWORD)&SRC::Client::gdwNetThreadId);
        SetThreadPriority(hClientConnectionThread, 1);
        return 2;
      }

      return 0;
    }

    return 1;
}

int32_t __fastcall HandleIncomingPacketBuffer(D2QServerStrc * pQServer, char * pBytes, uint32_t nSize) {
    SRC::Client::HandleIncomingBufferAndCreatePacket(pBytes, nSize);
    return 1;
}

// Validates an incoming client packet before dispatch. Returns 3 if buffer empty or size indeterminate, 4 if
// opcode is out-of-range or packet too large (> 0x204). On success, fills pnPacketSize, pnPacketClass
// (0=game-phase, 1=pre-game, 2=QServer-token-gated opcodes >= 0x71), and pnTimeoutMs (100 ms). QServer-gated
// packets additionally checked against the game token via QServer::MatchesGameTokenFilter.
int32_t __fastcall CheckIfPacketSizeIsCorrect(uint8_t * pbPacket, size_t nSize, uint32_t * pnPacketSize, int * pnUnknown, int * pnPacketClass, int * pnTimeoutMs, uint32_t dwClientToken, uint32_t dwServerToken, uint32_t dwClientIpAddress) {
    if (nSize < 1) {
      return 3;
    }

    uint8_t byOpcode = *pbPacket;
    int32_t pPacketEnd;
    int32_t nPacketSizeResult = GetOutgoingPacketSizeFromTableAndVariableSize((char*)pbPacket, nSize, &pPacketEnd);
    if (!nPacketSizeResult) {
      return 3;
    }
    if (byOpcode >= 0x71 && byOpcode != 0xff || (uint16_t)pPacketEnd > 0x204) {
      return 4;
    }
    if ((int)(uint16_t)pPacketEnd <= (int)nSize) {
      int nTokenMatch;
      *pnUnknown = 0;
      *pnPacketSize = (uint16_t)pPacketEnd;
      if (byOpcode < 0x67) {
        *pnPacketClass = 1;
      } else if (byOpcode < 0x71) {
        *pnPacketClass = 0;
      } else {
        nTokenMatch = Fog::Src::MatchesGameTokenFilterThunk(gpQServer, dwClientIpAddress);
        if (!nTokenMatch) {
          return 4;
        }

        *pnPacketClass = 2;
      }

      *pnTimeoutMs = 100;
      nTokenMatch = *pnPacketClass;
      if (!nTokenMatch) {
        return 2;
      }
      if (nTokenMatch == 1) {
        return 1;
      }

      return nTokenMatch != 2 ? 2 : 1;
    }

    return 3;
}

void __stdcall SetPlayersCount(int32_t nCount) {
    Fog::Src::SetPerIpConnectionLimit(gpQServer, nCount);
}

void __stdcall SetUseQServerHack(BOOL bResult) {
    Fog::Src::SetHackMode(gpQServer, bResult);
}

void QServerFreeAndSend0xB0ToEveryone() {
    uint8_t nShutdownCmd;
    nShutdownCmd = 0xb0;
    Fog::Src::Shutdown(gpQServer, (char*)&nShutdownCmd, 1);
    gpQServer = 0;
}

int __stdcall DequeueModePacketMode1(char * pBytes, uint32_t nSize) {
    int nResult = Fog::Src::DequeueModePacket(gpQServer, 1, pBytes, nSize);
    return nResult;
}

int32_t __stdcall DequeueModePacketMode0(char * pBytes, uint32_t nSize) {
    int nResult = Fog::Src::DequeueModePacket(gpQServer, 0, pBytes, nSize);
    return nResult;
}

int __stdcall DequeueModePacketMode2(char * pBytes, uint32_t nSize) {
    int nResult = Fog::Src::DequeueModePacket(gpQServer, 2, pBytes, nSize);
    return nResult;
}

// Low-level server-to-client packet send. In single-player mode, loops the packet back via
// HandleIncomingBufferAndCreatePacket. In multiplayer: skips logging/compression for opcode 0xAF (handshake)
// or nMode==2; otherwise compresses the packet (up to 1032 bytes) and sends via QServer::SendPacketByClientId
// with a 1- or 2-byte length prefix. Halts if raw packet exceeds 0x204 bytes.
int32_t __stdcall SendPacketToClient(uint8_t nMode, int32_t nClientId, char * pBytes, uint32_t nSize) {
    const uint8_t* pPacket = (const uint8_t*)pBytes;
    void* hClient = (void*)(intptr_t)nClientId;
    if (nSize > 0x204) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x158);
      exit(-1);
    }

    if (gpfnSendPacketHook) {
      return gpfnSendPacketHook(nMode, nClientId, (const char*)pPacket, nSize);
    }
    if (CheckIfConnectionTypeIsSinglePlayer()) {
      SRC::Client::HandleIncomingBufferAndCreatePacket((char*)pPacket, nSize);
      return nSize;
    }

    if (nMode != 0 || *pPacket != 0xaf) {
      Fog::Src::D2Net::LogSentPacket((char*)pPacket, nSize);
      if (nMode != 2
#if D2_TARGET_SERVER
          && !gbServerRawStream
#endif
          ) {
        uint8_t aFrame[1036];
        uint32_t nFrameSize = Fog::Src::D2Net::CompressPacket((char*)&aFrame[2], 1032, (char*)pPacket, nSize);
        if (!nFrameSize) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x178);
          exit(-1);
        }

        if (++nFrameSize < 0xf0) {
          aFrame[1] = (uint8_t)nFrameSize;
          return Fog::Src::SendPacketByClientId(gpQServer, (int32_t)(intptr_t)hClient, (char*)&aFrame[1], nFrameSize) != 0 ? nFrameSize : 0;
        }

        ++nFrameSize;
        aFrame[0] = (uint8_t)((nFrameSize >> 8) | 0xf0);
        aFrame[1] = (uint8_t)nFrameSize;
        return Fog::Src::SendPacketByClientId(gpQServer, (int32_t)(intptr_t)hClient, (char*)aFrame, nFrameSize) != 0 ? nFrameSize : 0;
      }
    }

    return Fog::Src::SendPacketByClientId(gpQServer, (int32_t)(intptr_t)hClient, (char*)pPacket, nSize) != 0 ? nSize : 0;
}

void __stdcall QServerFindIpAddressByClientIdForQServer(int32_t nClientId, char * szIpAddress, int32_t nBufferSize) {
    Fog::Src::GetClientIpStringByClientId(gpQServer, nClientId, szIpAddress, nBufferSize);
}

void __stdcall GetClientSocketByToken(uint32_t nToken) {
    Fog::Src::GetClientSocketByToken(gpQServer, nToken);
}

void __stdcall AddClientToHackList(int32_t nClientId, char * szText, int32_t nBanFlags) {
    Fog::Src::QSHackList(gpQServer, nClientId, szText, nBanFlags);
}

void __stdcall QServerKillConnection(int32_t nClientId) {
    Fog::Src::QSrvCloseRemoteConnectionThunk(gpQServer, nClientId, ".\\SRC\\Server.cpp", 0x1d4);
}

void __stdcall SetQServerCallbackFunc(void * pfnCallback) {
    Fog::Src::SetReservedHook(gpQServer, pfnCallback);
}

void __stdcall AssignClientToToken(int32_t nClientId, uint32_t nToken) {
    if (nClientId) {
      Fog::Src::SetClientServerTokenByClientId(gpQServer, nClientId, nToken);
      return;
    }

    gnDefaultClientGameToken = nToken;
}

#if D2_TARGET_SERVER
// An addition (D2Net.h).
BOOL __stdcall QServerIsClientConnectionOpen(uint32_t nClientId) {
    return Fog::Src::IsClientConnectionOpen(gpQServer, nClientId);
}
#endif

uint32_t __stdcall QServerGetClientGameToken(uint32_t nClientId) {
    if (nClientId) {
      uint32_t nToken;
      nToken = Fog::Src::GetClientServerTokenByClientId(gpQServer, nClientId);
      return nToken;
    }

    return gnDefaultClientGameToken;
}

void __fastcall EnqueueClientPacket(char * szText, uint16_t nSize, int32_t nClientId) {
    if (nSize > 0x204) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x209);
      exit(-1);
    }

    Fog::Src::EnqueueClientPacket(gpQServer, szText, (uint32_t)nSize, nClientId);
}

uint32_t __fastcall EnqueueLocalClientPacket(char * pPacket, uint16_t nSize) {
    if (nSize > 0x204) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x217);
      exit(-1);
    }

    int nSendResult = Fog::Src::EnqueueClientPacket(gpQServer, pPacket, (uint32_t)nSize, 0);
    return (uint32_t)(nSendResult != 0);
}

void __stdcall NoOpQServer() {
    Fog::Src::NoOpQServer(gpQServer);
}

void __stdcall NoOpQServerDword(uint32_t dwUnused) {
    Fog::Src::NoOpQServerDword2(gpQServer, dwUnused);
}

int32_t __fastcall SendStartLogonCompressed(D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine) {
    uint8_t aPacketFrame[4];
    aPacketFrame[0] = 0xaf;
    aPacketFrame[1] = 1;
    SendPacketToClient('\0', nClientId, (char*)aPacketFrame, 2);
    return 1;
}

int32_t __fastcall SendRemoveClient(D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine) {
    uint8_t nPacketId;
    nPacketId = 0x70;
    Fog::Src::EnqueueClientPacket(gpQServer, (char*)&nPacketId, 1, nClientId);
    return 1;
}

void __stdcall SendStartLogon() {
    uint8_t aPacket[4];
    aPacket[0] = 0xaf;
    aPacket[1] = 0;
    SendPacketToClient('\0', 0, (char*)aPacket, 2);
}

// Wrapper that creates and stores the global QServer instance. Calls QSInit with port 4000, three packet
// modes (setup/in-game/system), and registers four callbacks: packet size classifier, client accepted
// (0xAF01), client freed (0x70), and single-player packet handler. Stores result in global pQServer variable.
void __stdcall QServerCreateAndInit(eD2GSConnectionType neD2GSConnectionType, eD2GSGameType eD2GameType) {
    gpQServer = Fog::Src::QSInit(neD2GSConnectionType, 3, 4000, eD2GameType, CheckIfPacketSizeIsCorrect, SendStartLogonCompressed, SendRemoveClient, HandleIncomingPacketBuffer);
}

#if D2_TARGET_SERVER
// For the dedicated server's host (OpenD2/Server): not in the original game, whose game server
// listens on TCP 4000 and greets each client with 0xAF01, after which every packet goes out
// Huffman-compressed behind a length prefix.
//
// The greeting a raw stream starts with: 0xAF00 to the client just accepted, the packet the
// single-player connection gets (SendStartLogon). It puts the client in its
// unframed receive path, which reads the packets as they are.
static int32_t __fastcall NET_D2GS_SERVER_Send_0xAF00ToClient(D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine) {
    uint8_t aPacketFrame[4];
    aPacketFrame[0] = 0xaf;
    aPacketFrame[1] = 0;
    SendPacketToClient('\0', nClientId, (char*)aPacketFrame, 2);
    return 1;
}

// QServerCreateAndInit with the listener's port as an argument, and with bRawStream the raw
// stream: the 0xAF00 greeting, then every packet as SendPacketToClient sends a
// mode-2 one, uncompressed and unframed.
void __stdcall QSERVER_CreateAndInitServer(eD2GSConnectionType neD2GSConnectionType, eD2GSGameType eD2GameType, uint16_t nPort, BOOL bRawStream) {
    gbServerRawStream = bRawStream ? 1 : 0;
    gpQServer = Fog::Src::QSInit(neD2GSConnectionType, 3, nPort, eD2GameType, CheckIfPacketSizeIsCorrect,
        bRawStream ? NET_D2GS_SERVER_Send_0xAF00ToClient : SendStartLogonCompressed, SendRemoveClient, HandleIncomingPacketBuffer);
}
#endif

BOOL __stdcall CheckIfConnectionTypeIsSinglePlayer() {
    if (nD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYER) {
      return 1;
    }

    return (uint32_t)(nD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYERUNCAPPED);
}

int IsSinglePlayerUncapped() {
    return (uint32_t)(nD2GSConnectionType == CONNECTIONTYPE_SINGLEPLAYERUNCAPPED);
}

void __fastcall SetD2GSConnectionType(eD2GSConnectionType neD2GSConnectionType) {
    nD2GSConnectionType = neD2GSConnectionType;
}

int __stdcall WSAGetLastError() {
    return ::WSAGetLastError();
}

// The string that follows szString in a packet's run of NUL-terminated strings.
static inline char* NET_D2GS_NextPacketString(char* szString) {
    return szString + Storm::Source::SSTR::SStrLen(szString) + 1;
}

// Determines the expected wire size of an inbound D2GS client packet. Reads opcode = pBytes[0]; if 0 bytes or
// opcode > 0xB4 returns 0 (invalid). Looks up NET_D2GS_CLIENT_INCOMING_SIZE[opcode] into *pExpectedSize: 0 =
// unknown (return 0), positive = fixed size (return 1). A negative (sentinel) table entry means
// variable-length: switches on opcode to compute the true size from header fields (e.g. 0x16/0x5b ushort@+1,
// 0x3e byte@+1, 0xae clamped ushort+3, 0xaf name-length, 0x94 (count+2)*3, 0x26 three SSTR string lengths).
// Returns 1 if the size was resolved (and the full packet is present in pBytesSize), 0 if truncated/invalid.
size_t __fastcall GetIncomingPacketSizeFromTableAndVariableSize(char * pBytes, size_t pBytesSize, int * pExpectedSize) {
    if (pBytesSize < 1) {
      return 0;
    }

    const uint8_t byOpcode = (uint8_t)pBytes[0];
    if (byOpcode >= 0xb5) {
      return 0;
    }

    *pExpectedSize = NET_D2GS_CLIENT_INCOMING_SIZE[byOpcode];
    if (*pExpectedSize == 0) {
      return 0;
    }

    if (*pExpectedSize < 0) {
      switch (byOpcode) {
        case 0x16:
          if (pBytesSize < 13) {
            return 0;
          }
          *pExpectedSize = *(uint16_t*)&pBytes[1];
          break;

        case 0x26: {
          if ((int)pBytesSize < 10) {
            return 0;
          }
          char* szName = &pBytes[10];
          // A name or text with no end inside the bytes is not measured past them.
          const char* pNameEnd = (const char*)memchr(szName, 0, pBytesSize - 10);
          if (!pNameEnd || !memchr(pNameEnd + 1, 0, pBytes + pBytesSize - (pNameEnd + 1))) {
            return 0;
          }
          int nPacketSize = Storm::Source::SSTR::SStrLen(szName) + 11;
          if ((int)pBytesSize < nPacketSize) {
            return 0;
          }
          char* szMessage = NET_D2GS_NextPacketString(szName);
          nPacketSize += Storm::Source::SSTR::SStrLen(szMessage) + 1;
          if ((int)pBytesSize < nPacketSize) {
            return 0;
          }
          *pExpectedSize = nPacketSize;
          break;
        }

        case 0x5b:
          if (pBytesSize < 34) {
            return 0;
          }
          *pExpectedSize = *(uint16_t*)&pBytes[1];
          break;

        case 0x94:
          if (pBytesSize < 9) {
            return 0;
          }
          *pExpectedSize = 3 * ((uint8_t)pBytes[1] + 2);
          break;

        case 0x9c:
          if (pBytesSize < 3) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[2];
          break;

        case 0x3e:
          if (pBytesSize < 2) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[1];
          break;

        case 0x9d:
          if (pBytesSize < 3) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[2];
          break;

        case 0xa6:
          if (pBytesSize < 4) {
            return 0;
          }
          *pExpectedSize = *(uint16_t*)&pBytes[2];
          break;

        case 0xa8:
          if (pBytesSize < 7) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[6];
          break;

        case 0xaa:
          if (pBytesSize < 7) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[6];
          break;

        case 0xac:
          if (pBytesSize < 13) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[12];
          break;

        case 0xae: {
          if (pBytesSize < 3) {
            return 0;
          }
          uint16_t nDataSize = *(uint16_t*)&pBytes[1];
          if (nDataSize > 0x1fd) {
            nDataSize = 0;
          }
          *pExpectedSize = nDataSize + 3;
          break;
        }

        case 0xaf:
          if (pBytesSize < 2) {
            return 0;
          }
          if (!pBytes[1]) {
            *pExpectedSize = 2;
          } else {
            *pExpectedSize = (uint8_t)pBytes[1] + 1;
          }
          break;

        case 0xb3:
          if (pBytesSize < 8) {
            return 0;
          }
          *pExpectedSize = (uint8_t)pBytes[1] + 7;
          break;

        default:
          *pExpectedSize = 0;
          break;
      }
    }

    return 1;
}

static bool SkillExists(const uint8_t * p) {
    return D2Common::ITEMS::Items::sgptDataTable &&
           (p[0] | (p[1] << 8)) < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillsCount;
}

// The handlers read their headers and strings as the server's own, so a message is asked
// once, before any of them runs. Ids the data tables' accessors range-check themselves (states,
// skills) are left to them.
bool __fastcall IsServerMessageSound(const char * pBytes, int32_t nSize) {
    const uint8_t * p = (const uint8_t *)pBytes;
    if (nSize < 1 || p[0] >= 0xaf) {
      return false;
    }
    const auto Terminated = [p](int32_t nAt, int32_t nRoom) { return memchr(p + nAt, 0, nRoom) != nullptr; };
    switch (p[0]) {
      // Departs from 1.14d in refusing what follows: each is an index past a table, or makes a
      // handler halt, and no honest server sends it.
      case 0x01:  // new game: one of three difficulties
        return nSize >= 2 && p[1] < 3;
      case 0x03:  // new act: one of five
        return nSize >= 2 && p[1] < 5;
      case 0x07:  // room added or removed: a row of levels.txt
      case 0x08:
        return nSize >= 6 && D2Common::ITEMS::Items::sgptDataTable &&
               p[5] < D2Common::ITEMS::Items::sgptDataTable->nTxtLevelsSize;
      case 0x21:  // skill messages: a row of skills.txt
        return nSize >= 9 && SkillExists(p + 7);
      case 0x22:
        return nSize >= 9 && SkillExists(p + 7);
      case 0x23:
        return nSize >= 9 && SkillExists(p + 7);
      case 0x28:  // npc or quest record: a monster's (1) or the record alone (6)
        return nSize >= 0x67 && (p[1] == UNIT_MONSTER || p[1] == 6);
      // A skill cast. The item casts (99, 9a) write the caster's path, which only players, monsters
      // and missiles have in the shape they write.
      case 0x99:
        if (nSize < 2 || !(p[1] == UNIT_PLAYER || p[1] == UNIT_MONSTER || p[1] == UNIT_MISSILE)) {
          return false;
        }
        [[fallthrough]];
      case 0x4c:
        return nSize >= 16 && SkillExists(p + 6);
      case 0x9a:
        if (nSize < 2 || !(p[1] == UNIT_PLAYER || p[1] == UNIT_MONSTER || p[1] == UNIT_MISSILE)) {
          return false;
        }
        [[fallthrough]];
      case 0x4d:  // the skill is four bytes here
        return nSize >= 17 && SkillExists(p + 6) && !p[8] && !p[9];
      case 0x63:  // waypoints: a signature the client halts on unless it is one of these
        if (nSize < 21) {
          return false;
        } else {
          const int32_t nSignature = p[5] | (p[6] << 8);
          return nSignature == 0 || nSignature == 0x101 || nSignature == 0x102;
        }
      case 0x27:  // overhead text: at most seven lines
        return nSize >= 7 && p[6] < 8;
      case 0x61:  // cut scene: one of eight
        return nSize >= 2 && p[1] < 8;
      case 0x89:  // quest event: one of twenty
        return nSize >= 2 && p[1] < 20;
      case 0x93:  // skill tab bonus: a change of nothing halts
        return nSize >= 8 && p[5] != 0;
      case 0xae:  // warden: code from the server. Refused whole, never loaded or run.
        return false;
      case 0x16:  // count, then 9 bytes a unit
        return nSize >= 4 && p[3] != 0 && nSize >= 4 + 9 * p[3];
      case 0x26: {  // chat: name and text after a 10 byte header
        if (nSize < 12 || !Terminated(10, nSize - 10)) {
          return false;
        }
        const int32_t nText = 10 + (int32_t)strlen(pBytes + 10) + 1;
        return nText < nSize && Terminated(nText, nSize - nText);
      }
      case 0x3e:  // item stat: a bit stream of the length named, less its two byte header
        return nSize >= 3 && p[1] >= 3 && p[1] <= nSize;
      case 0x51: {  // new object: a unit type, a row of objects.txt, one of its 8 modes
        if (nSize < 14) {
          return false;
        }
        const int32_t nClass = p[6] | (p[7] << 8);
        if (p[1] != UNIT_OBJECT || nClass >= D2Common::DATATBLS::ObjectTbls::nTxtObjectsSize || p[12] >= 8) {
          return false;
        }
        // A mode the row has no graphics for halts the client as it loads the object.
        const D2ObjectsTxt * pRow = D2Common::DATATBLS::ObjectTbls::ObjectsGetLine(nClass);
        return pRow && pRow->Mode[p[12]];
      }
      case 0x59:  // new player: a 16 byte name
        return nSize >= 26 && Terminated(6, 16);
      case 0x5a:  // event message: two names
        return nSize >= 40 && Terminated(8, 16) && Terminated(24, 16);
      case 0x5b: {  // player joined: a name, then a guild tag of 4 bytes and a guild name of 28
        if (nSize < 36 || !Terminated(8, 16) || !Terminated(34, nSize - 34 < 4 ? nSize - 34 : 4)) {
          return false;
        }
        const int32_t nName = 34 + (int32_t)strlen(pBytes + 34) + 1;
        return nName < nSize && Terminated(nName, nSize - nName < 28 ? nSize - nName : 28);
      }
      case 0x94:  // skill list: 3 bytes a skill
        return nSize >= 6 && nSize >= 6 + 3 * p[1];
      case 0x9c:  // item actions; the handlers halt on any other
        return nSize >= 8 && (p[1] <= 4 || (p[1] >= 0xa && p[1] <= 0x10) || p[1] == 0x12) &&
               D2Common::ITEMS::Items::IsItemStreamSound((uint8_t *)p + 8, nSize - 8);
      case 0x9d:
        return nSize >= 13 && ((p[1] >= 5 && p[1] <= 9) || p[1] == 0x11 || (p[1] >= 0x13 && p[1] <= 0x17)) &&
               D2Common::ITEMS::Items::IsItemStreamSound((uint8_t *)p + 13, nSize - 13);
      case 0xa6:
        return nSize >= 4;
      case 0xa8:
        return nSize >= 8;
      case 0xaa:
        return nSize >= 7;
      case 0xac: {  // new monster: its class indexes monstats
        if (nSize < 13) {
          return false;
        }
        const int32_t nClass = p[5] | (p[6] << 8);
        return D2Common::ITEMS::Items::sgptDataTable && nClass < D2Common::ITEMS::Items::sgptDataTable->nTxtMonStatsSize;
      }
      default:
        return true;
    }
}

// Computes the byte length of an outgoing client->server packet from its leading command byte in pBytes
// (nSize = bytes available). 0xFF returns fixed 16; opcodes >0x70 are invalid (0). Otherwise looks up
// NET_D2GS_CLIENT_OUTGOING_SIZE[opcode]: a positive entry is the fixed size, negative means variable-length,
// computed per-opcode (0x14/0x15 sum nested Storm string lengths; 0x66 word length+3 capped at 0x1fd; 0x6c
// byte length+7). Writes the size to *pSize and returns it (0 = unknown/incomplete/needs more data).
int32_t __fastcall GetOutgoingPacketSizeFromTableAndVariableSize(char * pBytes, size_t nSize, int * pSize) {
    static int NET_D2GS_CLIENT_OUTGOING_SIZE[113] = {
    0x0,
    0x5,
    0x9,
    0x5,
    0x9,
    0x5,
    0x9,
    0x9,
    0x5,
    0x9,
    0x9,
    0x1,
    0x5,
    0x9,
    0x9,
    0x5,
    0x9,
    0x9,
    0x1,
    0x9,
    -0x1,
    -0x1,
    0xd,
    0x5,
    0x11,
    0x5,
    0x9,
    0x9,
    0x3,
    0x9,
    0x9,
    0x11,
    0xd,
    0x9,
    0x5,
    0x9,
    0x5,
    0x9,
    0xd,
    0x9,
    0x9,
    0x9,
    0x9,
    0x0,
    0x0,
    0x1,
    0x3,
    0x9,
    0x9,
    0x9,
    0x11,
    0x11,
    0x5,
    0x11,
    0x9,
    0x5,
    0xd,
    0x5,
    0x3,
    0x3,
    0x9,
    0x5,
    0x5,
    0x3,
    0x1,
    0x1,
    0x1,
    0x1,
    0x11,
    0x9,
    0xd,
    0xd,
    0x1,
    0x9,
    0x0,
    0x9,
    0x5,
    0x3,
    0x0,
    0x7,
    0x9,
    0x9,
    0x5,
    0x1,
    0x1,
    0x0,
    0x0,
    0x0,
    0x3,
    0x11,
    0x0,
    0x0,
    0x0,
    0x7,
    0x6,
    0x5,
    0x1,
    0x3,
    0x5,
    0x5,
    0x0,
    0x0,
    -0x1,
    0x2e,
    0x25,
    0x1,
    0x1,
    0x1,
    -0x1,
    0xd,
    0x1,
    0x0,
    0x1
};

    if (nSize < 1) {
      return 0;
    }

    const uint8_t byOpcode = (uint8_t)pBytes[0];
    if (byOpcode == 0xff) {
      *pSize = 16;
      return 1;
    }
    if (byOpcode >= 0x71) {
      return 0;
    }

    *pSize = NET_D2GS_CLIENT_OUTGOING_SIZE[byOpcode];
    if (!*pSize) {
      return 0;
    }

    if (*pSize < 0) {
      switch (byOpcode) {
        case 0x14:
        case 0x15: {
          // Three NUL-terminated strings after the 3-byte header, each found within the
          // received bytes. The shipped code took strlen past them and added the third
          // string's first (signed) byte instead of its length, so a short packet left the
          // handler reading the previous packet's bytes in the shared dequeue buffer.
          if ((int)nSize < 5) {
            return 0;
          }
          int nPacketSize = 3;
          for (int nString = 0; nString < 3; nString++) {
            const char* pNul = (const char*)memchr(pBytes + nPacketSize, 0, nSize - nPacketSize);
            if (!pNul) {
              return 0;
            }
            nPacketSize = (int)(pNul - pBytes) + 1;
          }
          *pSize = nPacketSize;
          break;
        }

        case 0x66: {
          if (nSize < 3) {
            return 0;
          }
          uint16_t nLength = *(uint16_t*)(pBytes + 1);
          if (nLength > 0x1fd) {
            nLength = 0;
          }
          *pSize = nLength + 3;
          break;
        }

        case 0x6c:
          if (nSize < 6) {
            return 0;
          }
          *pSize = (uint8_t)pBytes[1] + 7;
          break;

        default:
          *pSize = 0;
          break;
      }
    }

    return *pSize;
}

} // namespace D2Net::Game::Server