#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Storm::Source::SSTR {

char * __stdcall SStrChr(char * szText, char cTarget);
char * __stdcall SStrChrR(char * szText, char cTarget);
int32_t __stdcall SStrCmp(char * str_1, char * str_2, uint32_t nMaxCount);
int32_t __stdcall SStrCmpI(char * str_1, char * str_2, uint32_t nMaxCount);
uint32_t __stdcall SStrCopy(char * szBufferOutput, char * szBufferInput, int32_t nBufferOutputLength);
uint32_t __stdcall SStrLen(char * szText);
uint32_t __stdcall SStrPack(LPSTR szText, char * szSource, uint32_t nBufferLength);
uint32_t SStrPrintf(char * szOutput, uint32_t nSize, char * Format, ...);
uint32_t SStrVPrintf(char * szOutput, uint32_t nSize, char * szFormatString, va_list vaArgs);
void __stdcall SStrTokenize(char * * ppszCursor, char * szTokenOut, uint32_t nMaxLen, char * szDelimiters, uint32_t * pbWasQuoted);
uint32_t __stdcall SStrHash(char * pszText, uint8_t bCaseSensitive, uint32_t nSeed);
int __stdcall SStrHashHT(uint8_t * pszText);
void __stdcall SStrUpper(char * szText);
void __stdcall SStrLower(char * szText);
char * __stdcall SStrDup(char * szText);
int __stdcall SUniConvertUTF16to8(uint8_t * pbUTF8, int nOutMaxChars, uint16_t * pszUTF16Out, int nInBytes, int * pnCharsWritten, int * pnBytesRead);
int __stdcall Utf8ToUTF16(WCHAR * pszUTF16Out, int nOutMaxCodeUnits, uint8_t * pbUTF8In, int nInBytes, int * pnCodeUnitsWritten, int * pnBytesRead);
int __stdcall TransTblLatin1ToUnicode(uint16_t * dest, uint8_t * src, int count);
char * __stdcall FindChar(char * szText, char cTarget, int32_t bFromEnd);
// Signed conversion. Its neighbour has no sign handling at all and is SStrToUnsigned.
int32_t __stdcall SStrToInt(char * szText);
uint32_t __stdcall SStrToUnsigned(char * szText);
ULONGLONG __stdcall SStrHash64(uint8_t * pszText, uint8_t bCaseSensitive, ULONGLONG qwSeed);
// Bob Jenkins hash over a byte buffer.
uint32_t __fastcall Bjhash(uint8_t * pData, uint32_t nLength, uint32_t nInitVal);
double __fastcall _Pow_int(uint32_t nValue, double dBase);
// Scales dBase by a power of ten. Returns a double in ST(0), not through a hidden return pointer, so dBase sits at Stack[0x4] and nExp at Stack[0xc].
double PowDoubleInt(double dBase, int nExp);
void __stdcall InitializeFloatDigits();
void __stdcall SStrInitialize();
int64_t __stdcall SStrToInt64(char * pStr);
double __stdcall SStrToDouble(char * pStr);
// Converts a decimal string to a float.
float __stdcall SStrToFloat(char * pStr);
int __stdcall Utf16CalcUTF8Length(uint16_t * pszUTF16, int nMaxChars, int * pnCharsRead);
int __stdcall Utf8CalcUTF16Length(char * szText, int nMaxBytes, int * pnBytesRead);
uint32_t __stdcall Utf8DecodeNextChar(uint8_t * pbText, int * pnBytesRead);
void __stdcall SUniSPutUTF8(uint32_t uCodepoint, uint8_t * pbOut);
int __stdcall Utf8StepBackOneChar(uint8_t * str_base, int position);
int __stdcall Utf8StepForwardOneChar(uint8_t * str_base, int position);
void __stdcall TransTblUnicodeToLatin1(uint8_t * pbOut, uint16_t * pSrcUTF16, int nCount);
void __stdcall TransTblUnicodeToLatin2(uint8_t * pbOut, uint16_t * pSrcUTF16, int nCount);
void __stdcall TransTblUnicodeToKorean(uint8_t * pbOut, uint16_t * pSrcUTF16, int nCount);
void __stdcall TransTblLatin2ToUnicode(uint16_t * dest, uint8_t * src, int count);
void __stdcall TransTblKoreanToUnicode(uint16_t * dest, uint8_t * src, int count);
// 4 internal functions (defined in .cpp)

} // namespace Storm::Source::SSTR