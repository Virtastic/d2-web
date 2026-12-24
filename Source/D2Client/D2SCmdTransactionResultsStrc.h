#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SCmdTransactionResultsStrc
#define D2_DEFINED_D2SCmdTransactionResultsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdTransactionResultsStrc {
    uint8_t nPacketId;
    uint8_t nTradeType;
    uint8_t nResult;
    uint8_t field_0x3;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    int nUnitGUID;
    int nGold;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdTransactionResultsStrc