#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2QServerStrc;
typedef uint32_t eD2GSConnectionType;
typedef uint32_t eD2GSGameType;
#ifndef D2_DEFINED_FN_fpD2QServerLineHook
#define D2_DEFINED_FN_fpD2QServerLineHook
typedef void (__fastcall *fpD2QServerLineHook)(uint32_t nIpAddress, char * szFile, int nLine);
#endif

namespace D2Net::Game::Server {

int __stdcall CreateThreadClientSocketOrSingleplayer();
void __stdcall SetPlayersCount(int32_t nCount);
void __stdcall SetUseQServerHack(BOOL bResult);
void QServerFreeAndSend0xB0ToEveryone();
int __stdcall DequeueModePacketMode1(char * pBytes, uint32_t nSize);
int32_t __stdcall DequeueModePacketMode0(char * pBytes, uint32_t nSize);
int __stdcall DequeueModePacketMode2(char * pBytes, uint32_t nSize);
int32_t __stdcall SendPacketToClient(uint8_t nMode, int32_t nClientId, char * pBytes, uint32_t nSize);
// The network as a host replaces it (OpenD2/Replay records and replays what the
// server sends here). Null by default; when set, SendPacketToClient hands every packet to it after
// the size check and returns what it returns (the bytes sent, 0 for a failed send).
using SendPacketHook = int32_t (*)(uint8_t nMode, int32_t nClientId, const char * pBytes, uint32_t nSize);
extern SendPacketHook gpfnSendPacketHook;
void __stdcall QServerFindIpAddressByClientIdForQServer(int32_t nClientId, char * szIpAddress, int32_t nBufferSize);
void __stdcall AddClientToHackList(int32_t nClientId, char * szText, int32_t nBanFlags);
void __stdcall QServerKillConnection(int32_t nClientId);
void __stdcall SetQServerCallbackFunc(void * pfnCallback);
void __stdcall AssignClientToToken(int32_t nClientId, uint32_t nToken);
uint32_t __stdcall QServerGetClientGameToken(uint32_t nClientId);
void __stdcall QServerCreateAndInit(eD2GSConnectionType neD2GSConnectionType, eD2GSGameType eD2GameType);
int __stdcall WSAGetLastError();
size_t __fastcall GetIncomingPacketSizeFromTableAndVariableSize(char * pBytes, size_t pBytesSize, int * pExpectedSize);
// Whether a whole game-server message of nSize bytes (the size above) holds what the
// client's handler takes on trust: its fixed header, terminated names, a known item action and a
// monster class of the tables.
bool __fastcall IsServerMessageSound(const char * pBytes, int32_t nSize);
int32_t __fastcall HandleIncomingPacketBuffer(struct D2QServerStrc * pQServer, char * pBytes, uint32_t nSize);
int32_t __fastcall CheckIfPacketSizeIsCorrect(uint8_t * pbPacket, size_t nSize, uint32_t * pnPacketSize, int * pnUnknown, int * pnPacketClass, int * pnTimeoutMs, uint32_t dwClientToken, uint32_t dwServerToken, uint32_t dwClientIpAddress);
void __stdcall GetClientSocketByToken(uint32_t nToken);
void __fastcall EnqueueClientPacket(char * szText, uint16_t nSize, int32_t nClientId);
uint32_t __fastcall EnqueueLocalClientPacket(char * pPacket, uint16_t nSize);
void __stdcall NoOpQServer();
void __stdcall NoOpQServerDword(uint32_t dwUnused);
int32_t __fastcall SendStartLogonCompressed(struct D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine);
int32_t __fastcall SendRemoveClient(struct D2QServerStrc * pQServer, uint32_t nClientId, char * pszSourceFile, int nLine);
void __stdcall SendStartLogon();
BOOL __stdcall CheckIfConnectionTypeIsSinglePlayer();
int IsSinglePlayerUncapped();
void __fastcall SetD2GSConnectionType(eD2GSConnectionType neD2GSConnectionType);
int32_t __fastcall GetOutgoingPacketSizeFromTableAndVariableSize(char * pBytes, size_t nSize, int * pSize);

} // namespace D2Net::Game::Server