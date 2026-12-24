#include "Source/D2Game/Game/Server/ServerCmd.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Net/D2Net.h"
#include "Source/Fog/Fog.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Headers/D2UnitAccess.h"
#if D2_TARGET_SERVER
#include "Source/D2Game/Game/Server.h"  // The dedicated server's refusal hook
#endif

namespace D2Game::GAME::Server::ServerCmd {

void __fastcall WriteValueBySize(D2BitBufferStrc * pBitBuffer, uint32_t nValue) {
    if (nValue < 0x100) {
      Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, 0, 1);
      Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, nValue, 8);
      return;
    }

    Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, 1, 1);
    if (nValue < 0x10000) {
      Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, 0, 1);
      Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, nValue, 0x10);
      return;
    }

    Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, 1, 1);
    Fog::BitBuffer::WriteValueToBitBuffer(pBitBuffer, nValue, 0x20);
}

int __fastcall SendBufferToClient(int32_t nClientId, uint16_t wGuildFlags, uint16_t wUniqueCode, char * szPlayerName) {
    D2SrvSysJoinEntryStrc sPacket;
    sPacket.nGuildFlags = wGuildFlags;
    sPacket.nPacketId = 0xb2;
    sPacket.nUniqueCode = wUniqueCode;
    Storm::Source::SSTR::SStrCopy(sPacket.szPlayerName, szPlayerName, 0x10);
    int32_t nSendResult = D2Net::Game::Server::SendPacketToClient('\0', nClientId, (char*)&sPacket, 0x35);
    return nSendResult;
}

void __fastcall SendConnectionTerminated(int32_t nClientId) {
    uint8_t nPacketId = 0xb0;
    D2Net::Game::Server::SendPacketToClient('\0', nClientId, (char*)&nPacketId, 1);
}

void __fastcall SendSingleBytePacket(int32_t nClientId) {
    uint8_t nPacketId = 6;
    D2Net::Game::Server::SendPacketToClient('\x01', nClientId, (char*)&nPacketId, 1);
}

void __fastcall SendConnectionRefused(int32_t nClientId, int32_t nReason) {
    D2SrvSysErrorStrc sPacket;
    sPacket.nPacketId = 0xb4;
    sPacket.nReason = nReason;
    D2Net::Game::Server::SendPacketToClient('\0', nClientId, (char*)&sPacket, 5);
#if D2_TARGET_SERVER
    // The dedicated server's host hears of the refusal (Server.h).
    if (gpfnServerJoinRefusedHook) {
      gpfnServerJoinRefusedHook(nClientId, 0, nullptr, nReason);
    }
#endif
}

} // namespace D2Game::GAME::Server::ServerCmd