#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

struct UnicodeChar;

#ifndef D2_DEFINED_D2Utf8DecodeRowStrc
#define D2_DEFINED_D2Utf8DecodeRowStrc
struct D2Utf8DecodeRowStrc {
    uint16_t wMask; // AND mask applied to the lead byte
    uint16_t wExpect; // Expected value of (leadByte & wMask) for this sequence length
    uint16_t wShift; // Bit shift for the lead byte's payload: 0, 6, 12, 18, 24, 30
    uint16_t wPad; // Padding to 4-byte alignment; always 0
    uint32_t dwCodePointMask; // Mask of the code-point bits a sequence of this length can carry
    uint32_t dwMinValue; // Smallest code point that legally uses this length; rejects overlong encodings
};

#endif // D2_DEFINED_D2Utf8DecodeRowStrc
namespace D2Lang {

void __stdcall UIFormatNumberWithCommas(uint16_t * wszText, int32_t nNumber, int32_t nMaxLen);
// Counts UTF-8 characters in string. Iterates via GetNextCharWidth, handles variable-width encoding. Returns character count (not byte count).
int32_t __fastcall Utf8GetStringLength(char * szUtf8, int32_t nMaxBytes);
uint16_t * __fastcall toUnicode(uint16_t * wszText, char * szText, int32_t nMaxWideChars);
// Converts a wide character (UTF-16) string to UTF-8. Returns pointer to destination buffer.
char * __fastcall WideCharToUTF8(char * pDest, const UnicodeChar * pSrc, int nMaxBytes);
int32_t __fastcall Utf8GetEncodedLength(const UnicodeChar * pwszStr, int32_t nMaxChars);
BOOL __stdcall UICompareCharsUsingLookupTable(uint16_t wChar1, uint16_t wChar2);
// 3 internal functions (defined in .cpp)

} // namespace D2Lang