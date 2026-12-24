#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2UnitStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) D2SrvSysJoinEntryStrc {
    uint8_t nPacketId; // 0xB2
    char szPlayerName[48];
    uint16_t nUniqueCode;
    uint16_t nGuildFlags;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SrvSysErrorStrc {
    uint8_t nPacketId; // 0xB4
    int32_t nReason;
}; D2_PACKED_END

namespace D2Game::GAME::Server::ServerCmd {

void __fastcall WriteValueBySize(struct D2BitBufferStrc * pBitBuffer, uint32_t nValue);
int __fastcall SendBufferToClient(int32_t nClientId, uint16_t wGuildFlags, uint16_t wUniqueCode, char * szPlayerName);
void __fastcall SendConnectionTerminated(int32_t nClientId);
void __fastcall SendSingleBytePacket(int32_t nClientId);
void __fastcall SendConnectionRefused(int32_t nClientId, int32_t nReason);

} // namespace D2Game::GAME::Server::ServerCmd