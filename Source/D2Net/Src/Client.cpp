#include "Source/D2Net/Src/Client.h"
#include "Source/D2Net/Src/Server.h"
#include "Source/D2Net/Src/D2Net.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Net/D2Net.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Net/Src/Client.data.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

static D2PacketsClientStrc * pD2PacketsClientBuffer = 0;
HANDLE hClientConnectionThread = 0;
static D2OnePacketClientStrc * pD2PacketClient_from_0xAF = 0;
HANDLE SERVER_THREAD = 0;
static D2OnePacketClientStrc * pD2PacketClient_to_0xAE = 0;
_RTL_CRITICAL_SECTION gNetClientCritSect = {};
static uint32_t gbClientConnectionShutdown = 0;

namespace D2Net::SRC::Client {

// The longest packet (D2OnePacketClientStrc), and the receive buffer's count once the
// server has sent something that is no packet.
static constexpr uint32_t kMaxPacketSize = 0x204;
static constexpr int kBadStream = kMaxPacketSize + 1;

// Sets client connection timeout value in gnNetConnectionTimeoutMs. Thread-safe update via critical section. Only applies to non-singleplayer modes.
void __fastcall SetConnected(int32_t bConnected) {
    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      return;
    }

    EnterCriticalSection(&gNetClientCritSect);
    ::D2Net::SRC::Client::gbClientConnected = bConnected;
    LeaveCriticalSection(&gNetClientCritSect);
}

// Gets client connection timeout value from gnNetConnectionTimeoutMs. Thread-safe read via critical section. Returns 1 for singleplayer, 0 if no packet buffer.
int32_t __stdcall IsConnected() {
    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      return 1;
    }
    if (!pD2PacketsClientBuffer) {
      return 0;
    }

    EnterCriticalSection(&gNetClientCritSect);
    int nTimeoutMs = ::D2Net::SRC::Client::gbClientConnected;
    LeaveCriticalSection(&gNetClientCritSect);
    return nTimeoutMs;
}

// lpStartAddress parameter of CreateThread
static sockaddr_in gClientSockAddr;
DWORD __stdcall ServerConnectionThreadLpStartAddress(void * lpThreadParam) {
    static WSADATA gWSAData;

    gbClientConnectionShutdown = 0;
    WSAStartup(0x101, &gWSAData);
    ::D2Net::SRC::Client::CLIENT_SocketToServer = socket(2, 1, 0);
    if (::D2Net::SRC::Client::CLIENT_SocketToServer == -1) {
      WSAGetLastError();
    }

    memset(&gClientSockAddr, 0, sizeof(gClientSockAddr));
    gClientSockAddr.sin_family = AF_INET;
    u_short wPortNetOrder = ntohs(4000);
    gClientSockAddr.sin_port = wPortNetOrder;
    char* szResolvedIp = Fog::Src::Safesock::InetNameToIp((char*)lpThreadParam);
    gClientSockAddr.sin_addr = inet_addr(szResolvedIp);
    int nConnectResult = connect(::D2Net::SRC::Client::CLIENT_SocketToServer, (sockaddr*)&gClientSockAddr, sizeof(gClientSockAddr));
    if (nConnectResult == -1) {
      ::D2Net::SRC::Client::CLIENT_SocketToServer = -1;
    }

    return 1;
}

void __stdcall ConnectToServer(eD2GSConnectionType neD2GSConnectionType, char * szIpAddress) {
    pD2PacketClient_to_0xAE = 0;
    pD2PacketClient_from_0xAF = 0;
    InitializeCriticalSection(&gNetClientCritSect);
    pD2PacketsClientBuffer = D2_NEW_AT(D2PacketsClientStrc, ".\\SRC\\Client.cpp", 200);
    memset(pD2PacketsClientBuffer, 0, sizeof(D2PacketsClientStrc));
    ::D2Net::Game::Server::SetD2GSConnectionType(neD2GSConnectionType);
    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      ::D2Net::Game::Server::SendStartLogon();
      return;
    }

    SERVER_THREAD = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)ServerConnectionThreadLpStartAddress, szIpAddress, 0, (LPDWORD)&::D2Net::SRC::Client::gdwNetThreadId);
}

// Shuts down client-server connection. Frees packet buffer, sets shutdown flag, waits for thread (6s
// timeout), frees both packet queues (0xAF/0xAE), deletes critical section, closes socket for
// non-singleplayer.
void __stdcall ShutdownConnection() {
    EnterCriticalSection(&gNetClientCritSect);
    if (pD2PacketsClientBuffer) {
      D2_FREE_AT(pD2PacketsClientBuffer, ".\\SRC\\Client.cpp", 0xda);
    }

    pD2PacketsClientBuffer = 0;
    gbClientConnectionShutdown = 1;
    LeaveCriticalSection(&gNetClientCritSect);
    WaitForSingleObject(hClientConnectionThread, 6000);
    ::D2Net::SRC::D2Net::FreeAllClientD2Packets(&gNetClientCritSect, &pD2PacketClient_from_0xAF);
    ::D2Net::SRC::D2Net::FreeAllClientD2Packets(&gNetClientCritSect, &pD2PacketClient_to_0xAE);
    DeleteCriticalSection(&gNetClientCritSect);
    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      return;
    }

    int nCloseSocketResult = Fog::Src::Safesock::CloseSocket(::D2Net::SRC::Client::CLIENT_SocketToServer);
    ::D2Net::SRC::Client::CLIENT_SocketToServer = -1;
    if (nCloseSocketResult != -1) {
      return;
    }

    WSAGetLastError();
}

uint32_t __stdcall ExtractPacketSizeTo0xAE(char * pBytes, uint32_t nSize) {
    uint32_t nPacketSize = ::D2Net::SRC::D2Net::ExtractPacketSize((LPCRITICAL_SECTION*)&gNetClientCritSect, &pD2PacketClient_to_0xAE, pBytes, nSize);
    return nPacketSize;
}

uint32_t __stdcall ExtractPacketSizeFrom0xAE(char * pBytes, uint32_t nSize) {
    uint32_t nPacketSize = ::D2Net::SRC::D2Net::ExtractPacketSize((LPCRITICAL_SECTION*)&gNetClientCritSect, &pD2PacketClient_from_0xAF, pBytes, nSize);
    return nPacketSize;
}

int __stdcall ParseReceiveBufferIntoPacketQueues() {
    uint32_t nRemaining = pD2PacketsClientBuffer->nCount;
    char* pCursor = pD2PacketsClientBuffer->pBytes;
    int bHasCompressionPacket = 0;
    bool bBadStream = false;
    while (nRemaining >= 1) {
      int nPacketSize;
      D2OnePacketClientStrc* pNewPacket;
      if (!::D2Net::Game::Server::GetIncomingPacketSizeFromTableAndVariableSize(pCursor, nRemaining, &nPacketSize)) {
        break;
      }
      // A length the client cannot take ends the connection (the original game halts on a long one and
      // loops for ever on 0).
      if (nPacketSize <= 0 || nPacketSize > (int)kMaxPacketSize) {
        bBadStream = true;
        break;
      }
      if (nPacketSize > (int)nRemaining) {
        break;
      }
      // 0xAF 0x81 replaces the decompression table, and the table builder writes past its
      // arrays on lengths that are no prefix code. No server of this tree sends it.
      if (nPacketSize >= 2 && pCursor[0] == -0x51 && pCursor[1] == -0x7f) {
        bBadStream = true;
        break;
      }

      pNewPacket = D2_NEW_AT(D2OnePacketClientStrc, ".\\SRC\\Client.cpp", 300);
      pNewPacket->nSize = nPacketSize;
      pNewPacket->nTickCount = 0;
      pNewPacket->pD2PacketClientNext = 0;
      memcpy(pNewPacket, pCursor, nPacketSize);
      if (pCursor[0] == -0x51 && pCursor[1]) {
        bHasCompressionPacket = 1;
      } else if (pCursor[0] == -0x71) {
        *(DWORD*)(pNewPacket->pBytes + 0xd) = GetTickCount();
      }

      D2OnePacketClientStrc** ppTailNext = &pD2PacketClient_to_0xAE;
      if ((uint8_t)pCursor[0] >= 0xaf) {
        ppTailNext = &pD2PacketClient_from_0xAF;
      }

      while (*ppTailNext) {
        ppTailNext = &(*ppTailNext)->pD2PacketClientNext;
      }

      *ppTailNext = pNewPacket;
      pCursor += nPacketSize;
      nRemaining -= nPacketSize;
    }

    if (bBadStream) {
      pD2PacketsClientBuffer->nCount = kBadStream;
      return bHasCompressionPacket;
    }
    pD2PacketsClientBuffer->nCount = nRemaining;
    if (nRemaining && pCursor != pD2PacketsClientBuffer->pBytes) {
      memmove(pD2PacketsClientBuffer, pCursor, nRemaining);
    }

    return bHasCompressionPacket;
}

void ClearClientConnectedOnSocketError() {
    WSAGetLastError();
    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      return;
    }

    EnterCriticalSection(&gNetClientCritSect);
    ::D2Net::SRC::Client::gbClientConnected = 0;
    LeaveCriticalSection(&gNetClientCritSect);
}

void ClearClientConnected() {
    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      return;
    }

    EnterCriticalSection(&gNetClientCritSect);
    ::D2Net::SRC::Client::gbClientConnected = 0;
    LeaveCriticalSection(&gNetClientCritSect);
}

// lpStartAddress parameter of CreateThread
DWORD __stdcall ThreadClientToServer(void * lpThreadParam) {
    BOOL bCompressedMode = FALSE;
    uint32_t nBuffered = 0;
    uint8_t aCompressedBuf[2496];
    for (;;) {
      if (gbClientConnectionShutdown) {
        OutputDebugStringA("Client thread close #2\n");
        return 0;
      }

      fd_set fdSetRead;
      fdSetRead.fd_array[0] = ::D2Net::SRC::Client::CLIENT_SocketToServer;
      fdSetRead.fd_count = 1;
      timeval tvSelectTimeout;
      tvSelectTimeout.tv_sec = 0;
      tvSelectTimeout.tv_usec = 100000;

      int nResult = select(0x40, &fdSetRead, nullptr, nullptr, &tvSelectTimeout);
      if (nResult) {
        if (nResult == -1) {
          WSAGetLastError();
          if (!::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer()) {
            EnterCriticalSection(&gNetClientCritSect);
            ::D2Net::SRC::Client::gbClientConnected = 0;
            LeaveCriticalSection(&gNetClientCritSect);
          }
        } else if (__WSAFDIsSet(::D2Net::SRC::Client::CLIENT_SocketToServer, &fdSetRead)) {
          if (gbClientConnectionShutdown) {
            OutputDebugStringA("Client thread close #3\n");
            return 0;
          }

          EnterCriticalSection(&gNetClientCritSect);
          if (bCompressedMode) {
            nResult = recv(::D2Net::SRC::Client::CLIENT_SocketToServer, (char*)&aCompressedBuf[nBuffered], 1460, 0);
            if (nResult > 0) {
              nBuffered += nResult;
              int nOffset = 0;
              while (nBuffered >= 2) {
                const uint8_t nFirst = aCompressedBuf[nOffset];
                uint32_t nPacketSize;
                if (nFirst < 0xf0) {
                  nPacketSize = nFirst;
                } else {
                  nPacketSize = aCompressedBuf[nOffset + 1] + ((nFirst & 0xf) << 8);
                }
                // An empty frame never leaves the buffer, and one longer than the server
                // makes (1036 bytes) does not fit beside a read.
                if (!nPacketSize || nPacketSize > sizeof(aCompressedBuf) - 1460) {
                  pD2PacketsClientBuffer->nCount = kBadStream;
                  break;
                }
                if (nBuffered < nPacketSize) {
                  break;
                }

                const int nHeaderSize = nPacketSize < 0xf0 ? 1 : 2;
                const int nUsedBytes = pD2PacketsClientBuffer->nCount;
                nResult = Fog::Src::D2Net::DecompressPacket(&pD2PacketsClientBuffer->pBytes[nUsedBytes], (int)sizeof(pD2PacketsClientBuffer->pBytes) - nUsedBytes, (char*)&aCompressedBuf[nHeaderSize + nOffset], nPacketSize - nHeaderSize);
                nBuffered -= nPacketSize;
                nOffset += nPacketSize;
                if (nResult > 0) {
                  pD2PacketsClientBuffer->nCount += nResult;
                  ParseReceiveBufferIntoPacketQueues();
                  if (pD2PacketsClientBuffer->nCount > (int)kMaxPacketSize) {
                    break;
                  }
                }
              }
              if (nBuffered && nOffset) {
                memmove(aCompressedBuf, &aCompressedBuf[nOffset], nBuffered);
              }
            }
          } else {
            nResult = recv(::D2Net::SRC::Client::CLIENT_SocketToServer, &pD2PacketsClientBuffer->pBytes[pD2PacketsClientBuffer->nCount], 1460, 0);
            if (nResult > 0) {
              pD2PacketsClientBuffer->nCount += nResult;
              bCompressedMode = ParseReceiveBufferIntoPacketQueues();
            }
          }
          // Between reads only the start of one packet may be left. More is a stream the
          // client cannot read (an opcode with no size, or a bad length): the original game reads on past the buffer.
          const bool bBadStream = pD2PacketsClientBuffer->nCount > (int)kMaxPacketSize;
          if (bBadStream) {
            pD2PacketsClientBuffer->nCount = 0;
          }
          LeaveCriticalSection(&gNetClientCritSect);

          if (bBadStream) {
            ClearClientConnected();
            OutputDebugStringA("Client thread close: bad stream from the server\n");
            return 0;
          }

          if (nResult == -1) {
            WSAGetLastError();
            if (!::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer()) {
              EnterCriticalSection(&gNetClientCritSect);
              ::D2Net::SRC::Client::gbClientConnected = 0;
              LeaveCriticalSection(&gNetClientCritSect);
            }
            OutputDebugStringA("Client thread close #5\n");
            return 0;
          }
          if (!nResult) {
            if (!::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer()) {
              EnterCriticalSection(&gNetClientCritSect);
              ::D2Net::SRC::Client::gbClientConnected = 0;
              LeaveCriticalSection(&gNetClientCritSect);
            }
            OutputDebugStringA("Client thread close #6\n");
            return 0;
          }
        }
      }
    }
}

static int32_t sSendPacketToD2GSOnline(char * pBytes, uint32_t nSize) {
    int32_t nSendResult = send(::D2Net::SRC::Client::CLIENT_SocketToServer, pBytes, nSize, 0);
    if (nSendResult == -1) {
      BOOL bSinglePlayer;
      WSAGetLastError();
      bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
      if (!bSinglePlayer) {
        EnterCriticalSection(&gNetClientCritSect);
        ::D2Net::SRC::Client::gbClientConnected = 0;
        LeaveCriticalSection(&gNetClientCritSect);
      }

      nSendResult = 0;
    }

    return nSendResult;
}

uint32_t __stdcall SendPacketAfterChecks(uint32_t nSize, int32_t Unused, char * pBytes) {
    uint32_t nSendResult;
    if (!pD2PacketsClientBuffer) {
      return 0;
    }

    BOOL bSinglePlayer = ::D2Net::Game::Server::CheckIfConnectionTypeIsSinglePlayer();
    if (bSinglePlayer) {
      if ((uint16_t)nSize > 0x204) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1c6);
        exit(-1);
      }

      nSendResult = ::D2Net::Game::Server::EnqueueLocalClientPacket(pBytes, (uint16_t)nSize);
      return nSendResult;
    }

    nSendResult = sSendPacketToD2GSOnline(pBytes, nSize);
    return nSendResult;
}

void __fastcall HandleIncomingBufferAndCreatePacket(char * pBytes, size_t pBytesSize) {
    while ((int)pBytesSize > 0) {
      D2OnePacketClientStrc* pNewPacket = D2_NEW_AT(D2OnePacketClientStrc, ".\\SRC\\Client.cpp", 0x1fd);
      int nPacketSize;
      if (!::D2Net::Game::Server::GetIncomingPacketSizeFromTableAndVariableSize(pBytes, pBytesSize, &nPacketSize)) {
        break;
      }
      if (nPacketSize > sizeof(pNewPacket->pBytes)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x203);
        exit(-1);
      }
      if (nPacketSize <= 0) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x204);
        exit(-1);
      }

      memcpy(pNewPacket, pBytes, nPacketSize);
      pNewPacket->nSize = nPacketSize;
      pNewPacket->nTickCount = GetTickCount();
      pNewPacket->pD2PacketClientNext = 0;

      const uint8_t byOpcode = (uint8_t)pBytes[0];
      D2OnePacketClientStrc* pTail;
      if (byOpcode < 0xaf) {
        pTail = pD2PacketClient_to_0xAE;
      } else if (byOpcode < 0xb5) {
        pTail = pD2PacketClient_from_0xAF;
      } else {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x217);
        exit(-1);
      }

      if (!pTail) {
        if (byOpcode < 0xaf) {
          pD2PacketClient_to_0xAE = pNewPacket;
        } else if (byOpcode < 0xb5) {
          pD2PacketClient_from_0xAF = pNewPacket;
        } else {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x21e);
          exit(-1);
        }
      } else {
        while (pTail->pD2PacketClientNext) {
          pTail = pTail->pD2PacketClientNext;
        }
        pTail->pD2PacketClientNext = pNewPacket;
      }

      pBytes += nPacketSize;
      pBytesSize -= nPacketSize;
    }
}

} // namespace D2Net::SRC::Client