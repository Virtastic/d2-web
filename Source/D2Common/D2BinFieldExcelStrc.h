#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2BinFieldExcelStrc
#define D2_DEFINED_D2BinFieldExcelStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BinFieldExcelStrc {
    char * pD2Archive;
    char * pDataStart; // Pointer to start of data rows in the TSV buffer (after the header row)
    uint32_t nLinesCount; // Number of data lines (rows), excluding header and Expansion-tagged rows
    int nColumnCount; // Number of tab-separated columns counted in the header row
}; D2_PACKED_END

#endif // D2_DEFINED_D2BinFieldExcelStrc