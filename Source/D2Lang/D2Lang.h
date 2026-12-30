// Public interface of D2Lang: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct UnicodeChar;
struct D2PoolManagerStrc;

#ifndef D2_DEFINED_D2LangTableEntryStrc
#define D2_DEFINED_D2LangTableEntryStrc
struct D2LangTableEntryStrc {
    char * pszLangCode;
    char * pszLangCodeNormalized;
    char * pszLangNameEng;
    char * pszLangAbbrev;
    char szLangTag[4];
    uint32_t dwLangId;
};
#endif // D2_DEFINED_D2LangTableEntryStrc
#ifndef D2_DEFINED_D2StringTableTblFileStrc
#define D2_DEFINED_D2StringTableTblFileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StringTableTblFileStrc {
    uint16_t wCRC;
    uint16_t wIndexCount;
    int nNodeCount; // Hash table size = number of 17-byte nodes. Signed loop bound; hash modulus in HashString and (idx+1)%[+4].
    uint8_t bVersion; // not read
    uint32_t dwDataStartOffset;
    int nHashMaxTries; // Unaligned. Probe limit in sFindStringByKey.
    uint32_t dwFileSize;
}; D2_PACKED_END
#endif // D2_DEFINED_D2StringTableTblFileStrc
#ifndef D2_DEFINED_D2UnicodeKamapEntryStrc
#define D2_DEFINED_D2UnicodeKamapEntryStrc
struct D2UnicodeKamapEntryStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t wCode;
    uint16_t wUnicode;
};
#endif // D2_DEFINED_D2UnicodeKamapEntryStrc
#ifndef D2_DEFINED_D2UntranslatedStringCacheNodeStrc
#define D2_DEFINED_D2UntranslatedStringCacheNodeStrc
struct D2UntranslatedStringCacheNodeStrc {
    uint16_t * wszText;
    char * szKey;
    struct D2UntranslatedStringCacheNodeStrc * pNext;
};
#endif // D2_DEFINED_D2UntranslatedStringCacheNodeStrc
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

// Functions
namespace D2Lang {
void __stdcall UIFormatNumberWithCommas(uint16_t * wszText, int32_t nNumber, int32_t nMaxLen);
// Counts UTF-8 characters in string. Iterates via GetNextCharWidth, handles variable-width encoding. Returns character count (not byte count).
int32_t __fastcall Utf8GetStringLength(char * szUtf8, int32_t nMaxBytes);
uint16_t * __fastcall toUnicode(uint16_t * wszText, char * szText, int32_t nMaxWideChars);
// Converts a wide character (UTF-16) string to UTF-8. Returns pointer to destination buffer.
char * __fastcall WideCharToUTF8(char * pDest, const UnicodeChar * pSrc, int nMaxBytes);
} // namespace D2Lang
namespace D2Lang::StrTable::strtable {
uint16_t * __fastcall GetLocaleString(uint16_t nStringIndex);
uint16_t __stdcall FindString(uint8_t * pbKey, uint16_t * * ppwszText);
// A string the game's tables lack, in plain ASCII: the index GetLocaleString has it under, the same one
// every time; 0 when there is no room for it.
uint16_t AddString(const char * szText);
uint16_t * __fastcall GetStringByKey(uint8_t * szKey);
void __stdcall StringTableFreeStringTables();
int32_t __stdcall GetLanguageCode();
uint32_t __stdcall GetRegistryLanguage();
void __stdcall TablesGetLangAbbreviation(char * szOutAbbrev, int32_t nFormat);
void __stdcall FormatNumber(uint16_t * wszText, uint32_t nValue, int32_t nMaxLen);
void __stdcall FormatUInt64WithAbbrev(uint16_t * wszText, uint64_t nValue, int32_t nMaxLen);
int __fastcall TablesLoadStrings(struct D2PoolManagerStrc * pPoolManager, char * szText, int32_t isXpac);
} // namespace D2Lang::StrTable::strtable
namespace D2Lang::Unicode::UNISYS {
__attribute__((noinline)) inline void __fastcall StringZeroOneWCHAR(void * pBuffer);
int32_t __fastcall StringCompareWideStrings(uint16_t * wszText1, uint16_t * wszText2);
int32_t __fastcall CompareWideStringsN(uint16_t * wszFirst, uint16_t * wszSecond, int32_t nMaxChars);
int32_t __fastcall CompareWideStringsNoCase(uint16_t * pwszText1, uint16_t * pwszText2);
int32_t __fastcall CompareWideStringsNNoCase(const UnicodeChar * pwszText1, const UnicodeChar * pwszText2, uint32_t nMaxChars);
uint16_t * __thiscall FindWideChar(uint16_t * pThis, uint16_t wCharToFind);
uint16_t * __fastcall toUnicode(uint16_t * wszText1, uint16_t * wszText2);
uint16_t * __fastcall AppendWideStringN(uint16_t * pwszDst, uint16_t * pwszSrc, int32_t nMaxChars);
uint16_t * __fastcall strncpy(uint16_t * pDestination, uint16_t * wszChar, size_t nSizeMaybe);
uint16_t * __fastcall strcpy(uint16_t * wDestination, uint16_t * wSource);
int32_t __fastcall strlen(uint16_t * wszString);
uint16_t * __fastcall strstr(uint16_t * pwszHaystack, uint16_t * pwszNeedle);
void sprintf(int32_t nMaxChars, uint16_t * wszDst, uint16_t * wszFmt, ...);
BOOL __fastcall CheckLineBreakPosition(uint16_t * pWszText, int32_t nPos);
uint16_t * __fastcall StringConvertCharToWchar(uint16_t * pwszBuffer, char * pszBuffer, int32_t nSize);
uint16_t * __fastcall win2Unicode(uint16_t * pDestination, char * szSource, int32_t nSize);
char * __fastcall WideToMultiByte(char * pszDst, uint16_t * pwszSrc, int32_t nSize);
void __fastcall Personalize(uint16_t * wszText1, uint16_t * wszText2, uint16_t * wszSuffix, int32_t nMaxChars, int32_t nLang);
} // namespace D2Lang::Unicode::UNISYS

namespace D2Lang::Unicode::UNISYS {
extern uint16_t CharacterLookupTable[256];
} // namespace D2Lang::Unicode::UNISYS

namespace D2Lang::Unicode::UNISYS {
#ifndef D2_DEFINED_INLINE_StringZeroOneWCHAR
#define D2_DEFINED_INLINE_StringZeroOneWCHAR
__attribute__((noinline)) inline void __fastcall StringZeroOneWCHAR(void * pBuffer) {
    *(uint16_t*)pBuffer = 0;
}
#endif
} // namespace D2Lang::Unicode::UNISYS
