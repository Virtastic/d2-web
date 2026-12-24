// Public interface of D2Net: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2OnePacketClientStrc
#define D2_DEFINED_D2OnePacketClientStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2OnePacketClientStrc {
    char pBytes[516];
    uint32_t nSize;
    DWORD nTickCount;
    struct D2OnePacketClientStrc * pD2PacketClientNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2OnePacketClientStrc
#ifndef D2_DEFINED_D2PacketsClientStrc
#define D2_DEFINED_D2PacketsClientStrc
struct D2PacketsClientStrc {
    char pBytes[1976];
    int nCount;
};
#endif // D2_DEFINED_D2PacketsClientStrc

// Functions
namespace D2Net::Game::Server {
int __stdcall CreateThreadClientSocketOrSingleplayer();
void __stdcall SetPlayersCount(int32_t nCount);
void __stdcall SetUseQServerHack(BOOL bResult);
void QServerFreeAndSend0xB0ToEveryone();
int __stdcall DequeueModePacketMode1(char * pBytes, uint32_t nSize);
int32_t __stdcall DequeueModePacketMode0(char * pBytes, uint32_t nSize);
int __stdcall DequeueModePacketMode2(char * pBytes, uint32_t nSize);
int32_t __stdcall SendPacketToClient(uint8_t nMode, int32_t nClientId, char * pBytes, uint32_t nSize);
void __stdcall QServerFindIpAddressByClientIdForQServer(int32_t nClientId, char * szIpAddress, int32_t nBufferSize);
void __stdcall AddClientToHackList(int32_t nClientId, char * szText, int32_t nBanFlags);
void __stdcall QServerKillConnection(int32_t nClientId);
void __stdcall SetQServerCallbackFunc(void * pfnCallback);
void __stdcall AssignClientToToken(int32_t nClientId, uint32_t nToken);
uint32_t __stdcall QServerGetClientGameToken(uint32_t nClientId);
void __stdcall QServerCreateAndInit(eD2GSConnectionType neD2GSConnectionType, eD2GSGameType eD2GameType);
#if D2_TARGET_SERVER
// QServerCreateAndInit with the listener's port, and with bRawStream the raw stream
// (the 0xAF00 greeting, every packet uncompressed and unframed). The dedicated server's only.
void __stdcall QSERVER_CreateAndInitServer(eD2GSConnectionType neD2GSConnectionType, eD2GSGameType eD2GameType, uint16_t nPort, BOOL bRawStream);
// Whether the client's connection is open (not closed by its peer and not gone).
BOOL __stdcall QServerIsClientConnectionOpen(uint32_t nClientId);
#endif
int __stdcall WSAGetLastError();
size_t __fastcall GetIncomingPacketSizeFromTableAndVariableSize(char * pBytes, size_t pBytesSize, int * pExpectedSize);
} // namespace D2Net::Game::Server
namespace D2Net::SRC::Client {
// Gets client connection timeout value from gnNetConnectionTimeoutMs. Thread-safe read via critical section. Returns 1 for singleplayer, 0 if no packet buffer.
int32_t __stdcall IsConnected();
void __stdcall ConnectToServer(eD2GSConnectionType neD2GSConnectionType, char * szIpAddress);
void __stdcall ShutdownConnection();
uint32_t __stdcall ExtractPacketSizeTo0xAE(char * pBytes, uint32_t nSize);
uint32_t __stdcall ExtractPacketSizeFrom0xAE(char * pBytes, uint32_t nSize);
uint32_t __stdcall SendPacketAfterChecks(uint32_t nSize, int32_t Unused, char * pBytes);
} // namespace D2Net::SRC::Client
