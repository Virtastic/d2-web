#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdLinkDeadBodyStrc
#define D2_DEFINED_D2SCmdLinkDeadBodyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdLinkDeadBodyStrc {
    uint8_t nPacketId;
    bool nAssign;
    int nOwnerGUID;
    int nCorpseGUID;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdLinkDeadBodyStrc