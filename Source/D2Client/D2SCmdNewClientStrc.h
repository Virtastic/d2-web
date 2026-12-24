#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdNewClientStrc
#define D2_DEFINED_D2SCmdNewClientStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewClientStrc {
    uint8_t nPacketId;
    short nPacketLength;
    int nPlayerGUID;
    uint8_t nCharType;
    char szPlayerName[16];
    short nPlayerLevel;
    uint16_t nPartyId;
    short nUnused;
    short bInParty;
    short nGuildFlags;
    char szGuildTag[256];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdNewClientStrc