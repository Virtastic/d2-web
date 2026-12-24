#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2GridCellFlags;

#ifndef D2_DEFINED_D2DrlgGridStrc
#define D2_DEFINED_D2DrlgGridStrc
struct D2DrlgGridStrc {
    eD2GridCellFlags * pCellsFlags; // Pointer to array of cell flags. NULL if grid not initialized.
    int * pCellsRowOffsets; // Array of row start offsets into pCellsFlags (one per nHeight rows).
    int nWidth; // Number of cells per row (X dimension).
    int nHeight; // Number of rows (Y dimension).
    int bIsSubGrid; // If nonzero, pCellsFlags is shared/embedded in another buffer and not freed by FreeGrid.
};

#endif // D2_DEFINED_D2DrlgGridStrc