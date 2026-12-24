#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdLinkTownPortalStrc
#define D2_DEFINED_D2SCmdLinkTownPortalStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdLinkTownPortalStrc {
    uint8_t nPacketId; // Packet opcode (always 0x82)
    uint32_t nOwnerGUID; // GUID of the roster entry/player
    char szOwnerName[16]; // Null-terminated owner display name
    uint32_t nSourceObjectGUID; // GUID of the portal or object being updated
    uint32_t nPortalDestinationGUID; // GUID of the portal destination/level object
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdLinkTownPortalStrc