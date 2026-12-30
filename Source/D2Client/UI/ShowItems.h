#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

#ifndef D2_DEFINED_D2GroundItemLabelStrc
#define D2_DEFINED_D2GroundItemLabelStrc
struct D2GroundItemLabelStrc {
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    struct D2UnitStrc * pItem;
    uint16_t wszName[128]; // filled by FormatItemNameWithQuality with cap 0x100 bytes
    int nColorKey;
    int nDrawPosition;
    int nTextColor;
};

#endif // D2_DEFINED_D2GroundItemLabelStrc
namespace D2Client::UI::ShowItems {

BOOL __fastcall DrawGroundItemTooltip(int * pnX, int * pnY, int * pnRight, int * pnBottom, int32_t nPlacementMode, int32_t nMaxX, int32_t nMinX);
void __stdcall DrawAltItems();
// How many names the last DrawAltItems drew, for a script's checks.
int LabelCount();
void StaticInitGaGroundItemLabels();
void StaticInitRegisterEmptyFini();
void StaticFiniEmpty();

} // namespace D2Client::UI::ShowItems