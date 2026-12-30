#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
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
#ifndef D2_DEFINED_D2UntranslatedStringCacheNodeStrc
#define D2_DEFINED_D2UntranslatedStringCacheNodeStrc
struct D2UntranslatedStringCacheNodeStrc {
    uint16_t * wszText;
    char * szKey;
    struct D2UntranslatedStringCacheNodeStrc * pNext;
};

#endif // D2_DEFINED_D2UntranslatedStringCacheNodeStrc
namespace D2Lang::StrTable::strtable {

uint16_t * __fastcall GetLocaleString(uint16_t nStringIndex);
uint16_t __stdcall FindString(uint8_t * pbKey, uint16_t * * ppwszText);
uint16_t AddString(const char * szText);
uint16_t * __fastcall GetStringByKey(uint8_t * szKey);
void __stdcall StringTableFreeStringTables();
int32_t __stdcall GetLanguageCode();
uint32_t __stdcall GetRegistryLanguage();
void __stdcall TablesGetLangAbbreviation(char * szOutAbbrev, int32_t nFormat);
void __stdcall FormatNumber(uint16_t * wszText, uint32_t nValue, int32_t nMaxLen);
void __stdcall FormatUInt64WithAbbrev(uint16_t * wszText, uint64_t nValue, int32_t nMaxLen);
int __fastcall TablesLoadStrings(struct D2PoolManagerStrc * pPoolManager, char * szText, int32_t isXpac);
uint32_t __stdcall HashString(char * szText, uint32_t nBucketCount);
uint16_t * __fastcall GetTranslatedString(uint8_t * pbKey);
void InitCRC(uint16_t * pwCRC);
void UpdateCRC(uint16_t * pwCRC, uint8_t byData);
uint16_t __fastcall ReturnArgument(uint16_t wValue);
void __stdcall CalcCRC(uint16_t * pwCRC, uint8_t * pBuffer, uint32_t nOffset, uint32_t nEndOffset);
void __fastcall NormalizeLanguageCode(char * szText);
uint32_t __fastcall GetLanguageId(char * szText);
void __stdcall FormatInt64(uint16_t * wszText, int64_t nValue, int32_t nMaxLen);
// 4 internal functions (defined in .cpp)

} // namespace D2Lang::StrTable::strtable