#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TextLineStrc;
struct DC6;

struct D2FontTableHeaderStrc;
struct D2FontGlyphStrc;

#ifndef D2_DEFINED_D2FontCacheEntryStrc
#define D2_DEFINED_D2FontCacheEntryStrc
struct D2FontCacheEntryStrc {
    struct DC6 * pFontDC6; // struct DC6* font sprite image, freed by ImageFreeImage
    void * pFontTable; // Allocated font table/cache data, freed by FreeClientMemory
    struct D2FontTableHeaderStrc * pFontTableHeader; // The loaded font .tbl (same buffer as pFontTable): +8 glyph count, +0xa line height
    struct D2FontGlyphStrc * pGlyphs; // Glyph array of the loaded .tbl, pFontTableHeader + 0xc
    uint32_t dwLRUTimestamp; // GetTickCount >> 10, used for LRU eviction
};

#endif // D2_DEFINED_D2FontCacheEntryStrc
#ifndef D2_DEFINED_D2FontGlyphStrc
#define D2_DEFINED_D2FontGlyphStrc
struct D2FontGlyphStrc {
    uint16_t wCharCode; // sorted key for the binary search
    uint8_t abUnverified[12];
};

#endif // D2_DEFINED_D2FontGlyphStrc
#ifndef D2_DEFINED_D2FontTableHeaderStrc
#define D2_DEFINED_D2FontTableHeaderStrc
struct D2FontTableHeaderStrc {
    uint8_t abUnverified[8]; // signature and version bytes, unread
    uint16_t nGlyphCount; // glyph entries after the header (binary search bound in FindGlyphEntry)
    uint8_t nLineHeight; // read by every line-height computation in D2WinFont
    uint8_t nUnverified0b;
};

#endif // D2_DEFINED_D2FontTableHeaderStrc
#ifndef D2_DEFINED_D2TooltipTextStrc
#define D2_DEFINED_D2TooltipTextStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TooltipTextStrc {
    uint16_t wszString[1024];
    int nX;
    int nY;
    int nColor;
    int nCenterFlag;
    int nLoadProgress;
}; D2_PACKED_END

#endif // D2_DEFINED_D2TooltipTextStrc
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Win::Src::D2WinFont {

extern D2TooltipTextStrc DisplayedTooltip;

void __stdcall FreeFontCache();
int32_t __fastcall GetStringPixelWidthN(uint16_t * pwszString, int32_t nMaxChars);
int32_t __fastcall DrawText0(uint16_t * wszText);
uint32_t __stdcall GetCurrentFontHeight();
void __fastcall DrawVerticalCroppedText(uint16_t * wszText, int32_t nX, uint32_t nY, int32_t nUnused, int32_t nCropStartY, int32_t nCropHeight);
void __fastcall TextTooltipSetAttributes(uint16_t * wszBuffer, int32_t nTooltipX, int32_t nTooltipY, int32_t nTooltipColor, int32_t nCenterFlag);
// Sets tooltip attributes (text, position, size, alignment) and custom field 0x810. Wrapper around TextTooltipSetAttributes.
void __fastcall SetTooltipAttributesWithCustomField(uint16_t * wszText, int32_t nX, int32_t nY, int32_t nColor, int32_t nAlignment, int32_t nBarFill);
void __fastcall D2WinFontDrawText(uint16_t * wMessage, int32_t nX, int32_t nY, int32_t dwColor, BOOL bMultiLineCenter);
void __fastcall DrawTextWithBackgroundRect(uint16_t * wszText, uint32_t nX, int32_t nY, DWORD dwBackgroundColor, DRAWMODE eDrawMode, GLOBALPALLETE eGlobalPalette);
void __fastcall TextCalcTextDimensions(uint16_t * szBuffer, int * nSizeX, int * nSizeY);
BOOL __fastcall IsFontCharacterValid(char nCharCode);
void __fastcall ImageDrawDC6ImageOnScreen(struct DC6 * pDC6, int32_t nPosX, int32_t nPoxY, int32_t nAlignment, DRAWMODE eDrawMode, GLOBALPALLETE nGlobalPaletteShift);
void __fastcall FreeWordWrapList(void * * ppNodeList);
struct D2TextLineStrc * __fastcall WordWrapString(uint16_t * wszText, int * pnLineCount, int32_t nMaxWidth);
int32_t __fastcall SetAndReturnLastFont(int32_t nFontId);
void __stdcall DrawUnitNameUnderCursor();
struct D2FontGlyphStrc * __fastcall FontGetCharWidthCallback(uint16_t wCharCode);
struct D2FontGlyphStrc * __fastcall FindGlyphEntry(uint16_t wCharCode);
int32_t __fastcall GetStringPixelWidth(uint16_t * pwszString, int32_t nSize);
void __fastcall DrawTickerText(uint16_t * wszText, int32_t nXStart, int32_t nY, GLOBALPALLETE eGlobalPalette, uint32_t nScrollOffsetX, uint32_t nClipWidth);
// Draws text with optional background box. If bDrawBackground is non-zero, calculates text width and adds 8px padding. Forwards to DrawWideStringWithDrawMode.
void __fastcall DrawTextWithOptionalBackground(uint16_t * wszText, int32_t nX, int32_t nY, GLOBALPALLETE eGlobalPalette, int32_t bDrawBackground, DRAWMODE eDrawMode);
void __fastcall DrawTextWithSimpleBackground(uint16_t * wszText, int32_t nX, int32_t nY, DWORD dwBackgroundColor, DRAWMODE eDrawMode, GLOBALPALLETE eGlobalPalette);
void __fastcall DrawTextWithOffsetBackground(uint16_t * wszText, int32_t nX, int32_t nY, int32_t nWidth, DWORD dwBackgroundColor, DRAWMODE eDrawMode, GLOBALPALLETE eGlobalPalette);
struct D2TextLineStrc * __stdcall AllocWordWrapNode(uint16_t * pwszText, uint32_t nSize, int32_t bTrimLeadingSpace);
intptr_t __fastcall Clear0x200Dwords(intptr_t pBuffer);
void __stdcall InitFontSystem();
void StaticInitDisplayedTooltip();
void StaticInitGwFontHeightDefault();
void StaticInitGnFontTableCharWidthCache();
// 10 internal functions (defined in .cpp)

} // namespace D2Win::Src::D2WinFont