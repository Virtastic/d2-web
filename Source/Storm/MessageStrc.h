#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_MessageStrc
#define D2_DEFINED_MessageStrc
D2_PACKED_BEGIN struct __attribute__((packed)) MessageStrc {
    uint8_t packetId;
    uint8_t messageType;
    uint8_t language;
    uint8_t entityType;
    int id;
    uint8_t messageColor;
    uint8_t nameColor;
    char name[16];
    char message[256];
}; D2_PACKED_END

#endif // D2_DEFINED_MessageStrc