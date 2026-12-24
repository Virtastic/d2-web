#include "Source/D2Lang/Unicode/UNISYS.h"
#include "Source/D2Lang/Unicode/UnicodeChar.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Lang/D2LangRoot.h"
#include "Source/D2Lang/StrTable/strtable.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Lang/D2Lang.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Lang/Unicode/UNISYS.inline.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

static uint16_t gnUnicodeKamapEntryCount = 0;
static uint8_t gnUnicodeKamapGroupCount = 0;
static D2UnicodeKamapEntryStrc * gpUnicodeKamapToCodeTable = 0;
struct D2UnicodeKamapRangeStrc {
    uint8_t bLow;
    uint8_t bHigh;
};
static D2UnicodeKamapRangeStrc * g_pUnicodeKamapTable = 0;
static uint16_t * gpUnicodeCodeToMapTable = 0;

namespace D2Lang::Unicode::UNISYS {

int32_t __fastcall StringCompareWideStrings(uint16_t * wszText1, uint16_t * wszText2) {
    uint16_t wCurChar = *wszText1;
    while (wCurChar != L'\0' && *wszText2 != L'\0' && wCurChar == *wszText2) {
      uint16_t* pWNext;
      pWNext = wszText1 + 1;
      wCurChar = *pWNext;
      wszText1++;
      wszText2++;
    }

    if ((uint16_t)*wszText2 > (uint16_t)*wszText1) {
      return -1;
    }

    return (uint32_t)((uint16_t)*wszText1 > (uint16_t)*wszText2);
}

int32_t __fastcall CompareWideStringsN(uint16_t * wszFirst, uint16_t * wszSecond, int32_t nMaxChars) {
    uint16_t wChar2;
    uint16_t wChar1 = *wszFirst;
    if (wChar1) {
      unsigned int nRemaining = (unsigned int)nMaxChars;
      do {
        if (!(wChar2 = *wszSecond) || !nRemaining--) {
          break;
        }

        wszFirst++;
        wszSecond++;
        if (wChar1 != wChar2) {
          return wChar1 < wChar2 ? -1 : 1;
        }

        wChar1 = *wszFirst;
      } while (wChar1);
    }

    return 0;
}

int32_t __fastcall CompareWideStringsNoCase(uint16_t * pwszText1, uint16_t * pwszText2) {
    uint16_t wChar1 = *pwszText1;
    while (wChar1) {
      uint16_t wChar2 = *pwszText2;
      if (wChar2) {
        uint16_t wFold1 = wChar1 < 0x100 ? CharacterLookupTable[wChar1] : wChar1;
        uint16_t wFold2 = wChar2 < 0x100 ? CharacterLookupTable[wChar2] : wChar2;
        if (wFold1 != wFold2) {
          return wFold1 < wFold2 ? -1 : 1;
        }
      } else {
        if (!*pwszText1) {
          break;
        }

        return 1;
      }

      wChar1 = *++pwszText1;
      pwszText2++;
    }

    return *pwszText2 != 0 ? -1 : 0;
}

int32_t __fastcall CompareWideStringsNNoCase(const UnicodeChar * pwszText1, const UnicodeChar * pwszText2, uint32_t nMaxChars) {
    UnicodeChar wUpper1 = pwszText1->toUpper();
    UnicodeChar wUpper2 = pwszText2->toUpper();
    while (pwszText1->wChar && pwszText2->wChar && nMaxChars-- && wUpper1.wChar == wUpper2.wChar) {
      wUpper1 = (*pwszText1++).toUpper();
      wUpper2 = (*pwszText2++).toUpper();
    }
    if (wUpper1.wChar < wUpper2.wChar) {
      return -1;
    }
    return wUpper1.wChar > wUpper2.wChar;
}

uint16_t * __thiscall FindWideChar(uint16_t * pThis, uint16_t wCharToFind) {
    while (*pThis && *pThis != wCharToFind) {
      pThis++;
    }

    if (!*pThis) {
      return nullptr;
    }

    return pThis;
}

uint16_t * __fastcall toUnicode(uint16_t * wszText1, uint16_t * wszText2) {
    uint16_t* pwszResult = wszText1;
    while (*pwszResult != L'\0') {
      pwszResult++;
    }

    do {
      *pwszResult = *wszText2;
      pwszResult++;
    } while (*wszText2++ != L'\0');

    return wszText1;
}

uint16_t * __fastcall AppendWideStringN(uint16_t * pwszDst, uint16_t * pwszSrc, int32_t nMaxChars) {
    uint16_t* pwszCur = pwszDst;
    while (*pwszCur) {
      pwszCur++;
    }

    while (nMaxChars-- && *pwszSrc) {
      *pwszCur++ = *pwszSrc++;
    }

    *pwszCur = 0;
    return pwszDst;
}

uint16_t * __fastcall strncpy(uint16_t * pDestination, uint16_t * wszChar, size_t nSizeMaybe) {
    uint16_t* pWritePtr = pDestination;
    while (nSizeMaybe-- && *wszChar) {
      *pWritePtr++ = *wszChar++;
    }

    while (nSizeMaybe-- != (size_t)-1) {
      *pWritePtr++ = L'\0';
    }

    return pDestination;
}

uint16_t * __fastcall strcpy(uint16_t * wDestination, uint16_t * wSource) {
    uint16_t* pDest = wDestination;
    do {
      *pDest = *wSource;
      pDest++;
    } while (*wSource++ != L'\0');

    return wDestination;
}

uint16_t * __fastcall strstri(uint16_t * pwszHaystack, uint16_t * pwszNeedle) {
    if (!pwszHaystack || !pwszNeedle) {
      return nullptr;
    }

    struct WideChar {
      uint16_t wChar;
    };

    // the haystack character is carried across passes and not reloaded after a partial match: the original's behaviour
    WideChar wHayCur = *(WideChar*)pwszHaystack;
    while (true) {
      const WideChar wNeedleFirst = *(WideChar*)pwszNeedle;
      while (true) {
        const uint16_t wHayMapped = wHayCur.wChar < 0x100 ? CharacterLookupTable[wHayCur.wChar] : wHayCur.wChar;
        const uint16_t wNeedleMapped = wNeedleFirst.wChar < 0x100 ? CharacterLookupTable[wNeedleFirst.wChar] : wNeedleFirst.wChar;
        if (wHayMapped == wNeedleMapped) {
          break;
        }

        wHayCur = *(WideChar*)++pwszHaystack;
        if (wHayCur.wChar == L'\0') {
          return nullptr;
        }
      }

      int nMatchOffset = 0;
      while (true) {
        const uint16_t wHay = *pwszHaystack;
        const uint16_t wNeedle = *pwszNeedle;
        const uint16_t wHayMapped = wHay < 0x100 ? CharacterLookupTable[wHay] : wHay;
        const uint16_t wNeedleMapped = wNeedle < 0x100 ? CharacterLookupTable[wNeedle] : wNeedle;
        if (wHayMapped != wNeedleMapped || wHay == L'\0') {
          break;
        }
        if (wNeedle == L'\0') {
          goto found;
        }

        pwszHaystack++;
        pwszNeedle++;
        nMatchOffset++;
      }

      if (*pwszNeedle == L'\0') {
found:
        return pwszHaystack - nMatchOffset;
      }
      if (*pwszHaystack == L'\0') {
        return nullptr;
      }

      pwszHaystack = pwszHaystack - nMatchOffset + 1;
      pwszNeedle -= nMatchOffset;
    }
}

uint16_t * __fastcall strstr(uint16_t * pwszHaystack, uint16_t * pwszNeedle) {
    if (!pwszHaystack || !pwszNeedle) {
      return nullptr;
    }

    while (true) {
      uint16_t wFirst = *pwszNeedle;
      while (*pwszHaystack != wFirst) {
        if (!*pwszHaystack) {
          return nullptr;
        }
        pwszHaystack++;
      }
      if (!*pwszHaystack) {
        return nullptr;
      }

      int nMatchOffset = 0;
      while (*pwszHaystack == *pwszNeedle && *pwszHaystack) {
        if (!*pwszNeedle) {
          break;
        }
        pwszHaystack++;
        pwszNeedle++;
        nMatchOffset++;
      }

      if (!*pwszNeedle) {
        return pwszHaystack - nMatchOffset;
      }
      if (!*pwszHaystack) {
        return nullptr;
      }

      pwszHaystack += 1 - nMatchOffset;
      pwszNeedle -= nMatchOffset;
    }
}

static D2_FORCEINLINE int UNICODE_WideLenInl(const uint16_t * pwszText) {
    int nLen = 0;
    if (pwszText) {
      while (*pwszText) {
        ++pwszText;
        ++nLen;
      }
    }
    return nLen;
}

static D2_FORCEINLINE void UNICODE_WideCopyInl(uint16_t * pwszDest, const uint16_t * pwszSource) {
    do {
      *pwszDest++ = *pwszSource;
    } while (*pwszSource++);
}

void sprintf(int32_t nMaxChars, uint16_t * wszDst, uint16_t * wszFmt, ...) {
    va_list __va;
    va_start(__va, wszFmt);
    // Linux's va_list (arm64, x86-64) is a record, not a pointer to them: they are read out into such an
    // array first, one per % of the format (and one more).
    uint16_t* apVarArgs[33] = {};
#if D2_OS_WEB
    // wasm packs variable arguments by their own sizes: an int takes 4 bytes, not a slot. Each is
    // read by the conversion that will use it, one per % pair as the walk below counts them.
    if (wszFmt) {
      int nVarArgs = 0;
      for (uint16_t* p = wszFmt; *p != L'\0' && nVarArgs < 32; p++) {
        if (*p != L'%' || p[1] == L'\0') {
          continue;
        }
        ++p;
        apVarArgs[nVarArgs++] = *p == L's' ? va_arg(__va, uint16_t*) : (uint16_t*)(uintptr_t)(uint32_t)va_arg(__va, int);
      }
    }
#else
    if (wszFmt) {
      int nVarArgs = 1;
      for (uint16_t* p = wszFmt; *p != L'\0' && nVarArgs < 32; p++) {
        nVarArgs += *p == L'%';
      }
      for (int i = 0; i < nVarArgs; i++) {
        apVarArgs[i] = va_arg(__va, uint16_t*);
      }
    }
#endif
    if (!wszFmt) {
      return;
    }

    // the argument slot as an integer: a number for %d and %u, a string pointer for %s
    intptr_t nVarSlot = (intptr_t)apVarArgs[0];
    *wszDst = L'\0';
    int nCharCount = 0;
    uint16_t* pFmtSpecPos = nullptr;
    if (*wszFmt == L'\0') {
      return;
    }

    struct WideChar {
      uint16_t wChar;
    };

    uint16_t wszPercent[2];
    wszPercent[0] = L'%';
    wszPercent[1] = L'\0';
    WideChar wSpec;
    intptr_t* pnArgCur = (intptr_t*)apVarArgs;
    do {
      wSpec.wChar = L'\0';
      uint16_t* pNext = strstr(wszFmt, wszPercent);
      if (pNext) {
        pFmtSpecPos = pNext;
        wSpec = *(WideChar*)&pNext[1];
      }

      while (wszFmt != pFmtSpecPos && *wszFmt != L'\0') {
        if (nCharCount >= nMaxChars) {
          wszDst[-1] = L'\0';
          return;
        }
        *wszDst++ = *wszFmt++;
        ++nCharCount;
      }

      if (nCharCount >= nMaxChars) {
        wszDst[-1] = L'\0';
        return;
      }
      if (*wszFmt == L'\0') {
        *wszDst = L'\0';
        return;
      }
      if (!pFmtSpecPos) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x10d);
        exit(-1);
      }

      switch (wSpec.wChar) {
        case L'd':
        case L'u': {
          uint16_t wszNumBuf[15];
          char szNumBuf[16];
          memset(wszNumBuf, 0, sizeof(wszNumBuf));
          if (wSpec.wChar == L'd') {
            _itoa((int)nVarSlot, szNumBuf, 10); // the vararg slot holds an int for %d: its low 32 bits on x64
          } else {
            _ultoa((uint32_t)nVarSlot, szNumBuf, 10);
          }
          D2Lang::toUnicode(wszNumBuf, szNumBuf, _countof(wszNumBuf));
          const int nLen = UNICODE_WideLenInl(wszNumBuf);
          if (nLen + nCharCount + 1 >= nMaxChars) {
            return;
          }
          UNICODE_WideCopyInl(wszDst, wszNumBuf);
          nCharCount += nLen;
          wszDst += nLen;
          break;
        }

        case L's': {
          const uint16_t* pwszArg = (const uint16_t*)nVarSlot;
          const int nLen = UNICODE_WideLenInl(pwszArg);
          if (!nLen || nLen + nCharCount + 1 >= nMaxChars) {
            AppendWideStringN(wszDst, (uint16_t*)pwszArg, nMaxChars - nCharCount - 1);
            return;
          }
          UNICODE_WideCopyInl(wszDst, pwszArg);
          wszDst += nLen;
          nCharCount += nLen;
          break;
        }

        case L'%':
          if (nCharCount + 1 >= nMaxChars) {
            return;
          }
          UNICODE_WideCopyInl(wszDst, wszPercent);
          ++wszDst;
          ++nCharCount;
          break;

        case L'\0':
          strcpy(wszDst, wszPercent);
          return;

        default:
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x154);
          exit(-1);
      }

      wszFmt += 2;
      ++pnArgCur;
      nVarSlot = *pnArgCur;
    } while (*wszFmt != L'\0');
}

int __fastcall IsLeftToRightChar(uint16_t * pChar) {
    if (!((*pChar < 0x590 || *pChar > 0x5ff) && (*pChar < 0x600 || *pChar > 0x6ff))) {
      return 0;
    }

    return 1;
}

BOOL __fastcall CheckLineBreakPosition(uint16_t * pWszText, int32_t nPos) {
    if (!nPos) {
      return 1;
    }

    const int32_t nLangCode = StrTable::strtable::GetLanguageCode();
    if (nLangCode != 6 && (nLangCode <= 7 || nLangCode > 9)) {
      if (pWszText[nPos] < 0x100 && isspace(pWszText[nPos])) {
        return 0;
      }
      const uint16_t* pPrevChar = &pWszText[nPos - 1];
      if (*pPrevChar < 0x100 && isspace(*pPrevChar)) {
        return 1;
      }
      return 0;
    }

    const uint16_t wChar = pWszText[nPos];
    if (wChar != 0x2026 && wChar != 0x3001 && wChar != 0x3002 && wChar != 0xff01 && wChar != 0xff0c && wChar != 0xff0e && wChar != 0xff1f && wChar != 0xff61 && wChar != 0xff64
        && (wChar < L'a' || wChar > L'z') && (wChar < 0xff41 || wChar > 0xff5a) && (wChar < L'A' || wChar > L'Z') && (wChar < 0xff21 || wChar > 0xff3a) && (wChar < L'0' || wChar > L'9')
        && (wChar < 0xff10 || wChar > 0xff19)) {
      return 1;
    }
    return 0;
}

uint16_t * __fastcall StringConvertCharToWchar(uint16_t * pwszBuffer, char * pszBuffer, int32_t nSize) {
    uint16_t* pwszSrc;
    int nWideLen;
    uint16_t wszBuffer[1024];
    int nStrLen;
    nStrLen = (int)::strlen(pszBuffer);
    int nCharsCopied = Storm::Source::SSTR::Utf8ToUTF16((WCHAR*)wszBuffer, 0x3ff, (uint8_t*)pszBuffer, (int)(nStrLen + 1), &nWideLen, nullptr);
    if (nCharsCopied) {
      nWideLen = 0;
    }

    wszBuffer[nWideLen] = L'\0';
    nCharsCopied = 0;
    if (nSize > 0) {
      uint16_t* pwszDst;
      do {
        pwszSrc = wszBuffer + nCharsCopied;
        if (*pwszSrc == L'\0') {
          break;
        }

        pwszDst = pwszBuffer + nCharsCopied;
        *pwszDst = *pwszSrc;
        nCharsCopied++;
      } while (nCharsCopied < nSize);
    }
    if (wszBuffer[nCharsCopied] != L'\0') {
      pwszBuffer[nCharsCopied - 1] = L'\0';
      return pwszBuffer;
    }

    pwszBuffer[nCharsCopied] = L'\0';
    return pwszBuffer;
}

uint16_t * __fastcall win2Unicode(uint16_t * pDestination, char * szSource, int32_t nSize) {
    int i;
    for (i = 0; i < nSize && szSource[i]; i++) {
      pDestination[i] = (uint16_t)(uint8_t)szSource[i];
    }

    if (szSource[i] != '\0') {
      pDestination[i - 1] = L'\0';
      return pDestination;
    }

    pDestination[i] = L'\0';
    return pDestination;
}

char * __fastcall WideToMultiByte(char * pszDst, uint16_t * pwszSrc, int32_t nSize) {
    char* pszCur = pszDst;
    while (nSize > 1 && *pwszSrc) {
      uint16_t* pwszCur = pwszSrc;
      pwszSrc++;
      *pszCur = (char)*pwszCur;
      nSize--;
      pszCur++;
    }

    *pszCur = '\0';
    return pszDst;
}

// Bidirectional class of a UTF-16 character, as the line layout needs it: strong left-to-right (Latin letters
// and digits, CJK, Indic, LRM), strong right-to-left (Hebrew and Arabic, RLM) or neutral.
enum D2BidiClass {
    BIDI_LEFT_TO_RIGHT = 0xf0,
    BIDI_RIGHT_TO_LEFT = 0xf1,
    BIDI_NEUTRAL = 0xf2,
};

int __fastcall GetBidiClass(const uint16_t * pChar) {
    if (*pChar >= 0x590 && *pChar <= 0x8ff) {
      return BIDI_RIGHT_TO_LEFT;
    }
    if (*pChar >= L'a' && *pChar <= L'z') {
      return BIDI_LEFT_TO_RIGHT;
    }
    if (*pChar >= L'@' && *pChar <= L'Z') {
      return BIDI_LEFT_TO_RIGHT;
    }
    if (*pChar >= L'0' && *pChar <= L'9') {
      return BIDI_LEFT_TO_RIGHT;
    }
    if (*pChar <= L'?') {
      return *pChar == L'&' ? BIDI_LEFT_TO_RIGHT : BIDI_NEUTRAL;
    }
    if (*pChar >= 0x3040 && *pChar <= 0x8bff) {
      return BIDI_LEFT_TO_RIGHT;
    }
    if (*pChar >= 0xc0 && *pChar <= 0x58f && *pChar != 0xd7 && *pChar != 0xf7) {
      return BIDI_LEFT_TO_RIGHT;
    }
    if (*pChar >= 0x900 && *pChar <= 0x10ff) {
      return BIDI_LEFT_TO_RIGHT;
    }
    if ((*pChar & 0xfe00) == 0x2000) {
      if (*pChar >= 0x2160 && *pChar <= 0x2182) {
        return BIDI_LEFT_TO_RIGHT;
      }
      if (*pChar >= 0x20d0 && *pChar <= 0x20ff) {
        return BIDI_LEFT_TO_RIGHT;
      }
      if (*pChar == 0x200e) {
        return BIDI_LEFT_TO_RIGHT;
      }
      if (*pChar == 0x200f) {
        return BIDI_RIGHT_TO_LEFT;
      }
    }

    return BIDI_NEUTRAL;
}

bool __thiscall CheckTrailingPunctuation(char * szSourceFile, uint16_t * pwChar) {
    uint16_t wszTable[20];
    memset(wszTable, 0, sizeof(wszTable));
    int i;
    for (i = 0; i < (int)_countof(wszTable) && szSourceFile[i] != '\0'; i++) {
      wszTable[i] = (uint8_t)szSourceFile[i];
    }
    if (szSourceFile[i] != '\0') {
      wszTable[i - 1] = L'\0';
    } else {
      wszTable[i] = L'\0';
    }

    int32_t nPunctTableLen = strlen(wszTable);
    for (int j = 0; j < nPunctTableLen; j++) {
      if (*pwChar == wszTable[j]) {
        return true;
      }
    }

    return false;
}

static bool sCheckLeadingPunctuation(char * pszTable, uint16_t * wszText) {
    uint16_t wszTable[20];
    memset(wszTable, 0, sizeof(wszTable));
    int i;
    for (i = 0; i < (int)_countof(wszTable) && pszTable[i]; i++) {
      wszTable[i] = (uint8_t)pszTable[i];
    }

    if (pszTable[i]) {
      wszTable[i - 1] = L'\0';
    } else {
      wszTable[i] = L'\0';
    }

    int32_t nPunctTableLen = strlen(wszTable);
    int32_t nWideLen = strlen(wszText);
    for (int j = 0; j < nPunctTableLen; j++) {
      if (wszText[nWideLen - 1] == wszTable[j]) {
        return true;
      }
    }

    return false;
}

static D2_FORCEINLINE void UNICODE_WidenAsciiInl(uint16_t * pwszDest, const char * szSource, int32_t nMax) {
    int i;
    for (i = 0; i < nMax && szSource[i] != '\0'; ++i) {
      pwszDest[i] = (uint8_t)szSource[i];
    }
    if (szSource[i] != '\0') {
      pwszDest[i - 1] = L'\0';
    } else {
      pwszDest[i] = L'\0';
    }
}

void __fastcall Personalize(uint16_t * wszText1, uint16_t * wszText2, uint16_t * wszSuffix, int32_t nMaxChars, int32_t nLang) {
    const int32_t nOwnerLen = strlen(wszText2);
    const int32_t nItemLen = strlen(wszSuffix);
    if (nItemLen + nOwnerLen + 5 > nMaxChars) {
      if (nItemLen < nMaxChars) {
        strcpy(wszText1, wszSuffix);
      }
      return;
    }

    // the joiner is cleared one character at a time,
    uint16_t wszJoiner[10];
    wszJoiner[0] = L'\0';
    wszJoiner[1] = L'\0';
    wszJoiner[2] = L'\0';
    wszJoiner[3] = L'\0';
    wszJoiner[4] = L'\0';
    wszJoiner[5] = L'\0';
    wszJoiner[6] = L'\0';
    wszJoiner[7] = L'\0';
    wszJoiner[8] = L'\0';
    wszJoiner[9] = L'\0';
    char szJoiner[10];
    switch (nLang) {
      case 0:
      case 0xc:
        strcpy(wszText1, wszText2);
        if (sCheckLeadingPunctuation("s", wszText2)) {
          ::strcpy(szJoiner, "' ");
        } else {
          ::strcpy(szJoiner, "'s ");
        }
        win2Unicode(wszJoiner, szJoiner, ::strlen(szJoiner));
        toUnicode(wszText1, wszJoiner);
        toUnicode(wszText1, wszSuffix);
        break;

      case 1:
        strcpy(wszText1, wszSuffix);
        ::strcpy(szJoiner, " de ");
        win2Unicode(wszJoiner, szJoiner, ::strlen(szJoiner));
        toUnicode(wszText1, wszJoiner);
        toUnicode(wszText1, wszText2);
        break;

      case 2:
        strcpy(wszText1, wszText2);
        if (sCheckLeadingPunctuation("sz", wszText2)) {
          ::strcpy(szJoiner, "' ");
        } else {
          ::strcpy(szJoiner, "s ");
        }
        win2Unicode(wszJoiner, szJoiner, ::strlen(szJoiner));
        toUnicode(wszText1, wszJoiner);
        toUnicode(wszText1, wszSuffix);
        break;

      case 3:
        strcpy(wszText1, wszSuffix);
        if (CheckTrailingPunctuation("aeiou", wszText2)) {
          ::strcpy(szJoiner, " d'");
        } else {
          ::strcpy(szJoiner, " de ");
        }
        win2Unicode(wszJoiner, szJoiner, ::strlen(szJoiner));
        toUnicode(wszText1, wszJoiner);
        toUnicode(wszText1, wszText2);
        break;

      case 5:
        strcpy(wszText1, wszSuffix);
        ::strcpy(szJoiner, " di ");
        win2Unicode(wszJoiner, szJoiner, ::strlen(szJoiner));
        toUnicode(wszText1, wszJoiner);
        toUnicode(wszText1, wszText2);
        break;

      case 10: {
        uint16_t wszChar[2];
        char szChar[2];
        Fog::File::CONTAINER_InitializeBuffer(wszChar, 2, 2, StringZeroOneWCHAR);
        strcpy(wszText1, wszSuffix);
        ::strcpy(szChar, "(");
        win2Unicode(wszChar, szChar, _countof(wszChar));
        toUnicode(wszText1, wszChar);
        toUnicode(wszText1, wszText2);
        ::strcpy(szChar, ")");
        win2Unicode(wszChar, szChar, _countof(wszChar));
        toUnicode(wszText1, wszChar);
        ::strcpy(szChar, " ");
        win2Unicode(wszChar, szChar, _countof(wszChar));
        toUnicode(wszText1, wszChar);
        break;
      }

      default: {
        uint16_t wszChar[2];
        wszChar[0] = L'\0';
        wszChar[1] = L'\0';
        char szChar[2];
        ::strcpy(szChar, "(");
        UNICODE_WidenAsciiInl(wszChar, szChar, 2);
        strcpy(wszText1, wszChar);
        toUnicode(wszText1, wszText2);
        ::strcpy(szChar, ")");
        UNICODE_WidenAsciiInl(wszChar, szChar, 2);
        toUnicode(wszText1, wszChar);
        ::strcpy(szChar, " ");
        UNICODE_WidenAsciiInl(wszChar, szChar, 2);
        toUnicode(wszText1, wszChar);
        toUnicode(wszText1, wszSuffix);
        break;
      }
    }
}

void __thiscall ReadByteRange(void * pThis, uint8_t * pByteRange) {
    ((D2UnicodeKamapEntryStrc*)pThis)->wCode = (uint16_t)*pByteRange;
    ((D2UnicodeKamapEntryStrc*)pThis)->wUnicode = (uint16_t)pByteRange[2];
}

uint32_t __thiscall CheckByteInRange(void * pThis, uint8_t byValue) {
    if (((D2UnicodeKamapRangeStrc*)pThis)->bLow <= byValue && byValue <= ((D2UnicodeKamapRangeStrc*)pThis)->bHigh) {
      return 1;
    }

    return 0;
}

static int32_t __stdcall IsControlChar(uint8_t byChar) {
    if (byChar < 0x20) {
      return 0;
    }

    for (int32_t i = 0; i < gnUnicodeKamapGroupCount; i++) {
      if (g_pUnicodeKamapTable[i].bLow <= byChar && byChar <= g_pUnicodeKamapTable[i].bHigh) {
        return 0;
      }
    }

    return 1;
}

void __stdcall unloadSysMap() {
    if (g_pUnicodeKamapTable) {
      Storm::Source::SMem::SMemFree(g_pUnicodeKamapTable, "delete[]", -1, 0);
      g_pUnicodeKamapTable = 0;
    }
    if (gpUnicodeKamapToCodeTable) {
      Storm::Source::SMem::SMemFree(gpUnicodeKamapToCodeTable, "delete[]", -1, 0);
      gpUnicodeKamapToCodeTable = 0;
    }
    if (!gpUnicodeCodeToMapTable) {
      return;
    }

    Storm::Source::SMem::SMemFree(gpUnicodeCodeToMapTable, "delete[]", -1, 0);
    gpUnicodeCodeToMapTable = 0;
}

// D2Lang's operator new[] is SMemAlloc with "new[]" (AllocBuffer).
} // namespace D2Lang::Unicode::UNISYS

namespace {
enum D2LangNewArray { D2LANG_NEW_ARRAY };
}
inline void * operator new[](size_t nSize, D2LangNewArray) {
    return Storm::Source::SMem::SMemAlloc((uint32_t)nSize, "new[]", -1, 0);
}

namespace D2Lang::Unicode::UNISYS {

BOOL __fastcall loadSysMap(D2PoolManagerStrc * pMemory, char * szFilename) {
    static uint8_t szUnicodeKamapVersion[40] = {};

    char szVersionBuf[40];
    uint8_t* pFileData = (uint8_t*)D2Hell::D2FileAllocAndLoadD2File(pMemory, szFilename, nullptr, ".\\Unicode\\UNISYS.CPP", 0x61);
    if (strncmp((char*)pFileData, "KAMAP\n", 5)) {
      D2_FREE_AT(pFileData, ".\\Unicode\\UNISYS.CPP", 0x65);
      return 0;
    }

    uint8_t* pCursor = pFileData + 6;
    int nVersionLen = 0;
    BOOL bFoundMarker = FALSE;
    do {
      if (pCursor[nVersionLen] != '\x1a') {
        nVersionLen++;
      } else {
        bFoundMarker = TRUE;
      }
      if (nVersionLen >= 0x28) {
        D2_FREE_AT(pFileData, ".\\Unicode\\UNISYS.CPP", 0x79);
        return 0;
      }
    } while (!bFoundMarker);

    ::strncpy(szVersionBuf, (char*)pCursor, nVersionLen + 1);
    szVersionBuf[nVersionLen + 1] = '\0';
    strtok(szVersionBuf, "\n");

    pCursor += nVersionLen + 5;
    uint16_t* pnEntryCount = (uint16_t*)pCursor;
    pCursor += sizeof(*pnEntryCount);
    uint8_t* pnGroupCount = pCursor;
    pCursor += 1;

    if (g_pUnicodeKamapTable) {
      Storm::Source::SMem::SMemFree(g_pUnicodeKamapTable, "delete[]", -1, 0);
    }
    D2UnicodeKamapRangeStrc* pRanges = new (D2LANG_NEW_ARRAY) D2UnicodeKamapRangeStrc[*pnGroupCount];
    g_pUnicodeKamapTable = pRanges;
    if (!pRanges) {
      D2_FREE_AT(pFileData, ".\\Unicode\\UNISYS.CPP", 0x91);
      return 0;
    }

    memcpy(pRanges, pCursor, *pnGroupCount * sizeof(D2UnicodeKamapRangeStrc));
    pCursor += *pnGroupCount * sizeof(D2UnicodeKamapRangeStrc);

    if (gpUnicodeKamapToCodeTable) {
      Storm::Source::SMem::SMemFree(gpUnicodeKamapToCodeTable, "delete[]", -1, 0);
    }
    D2UnicodeKamapEntryStrc* pEntries = new (D2LANG_NEW_ARRAY) D2UnicodeKamapEntryStrc[*pnEntryCount];
    gpUnicodeKamapToCodeTable = pEntries;
    if (!pEntries) {
      D2_FREE_AT(pFileData, ".\\Unicode\\UNISYS.CPP", 0x9e);
      return 0;
    }

    for (int i = 0; i < *pnEntryCount; ++i) {
      pEntries[i].wCode = pCursor[0];
      pEntries[i].wUnicode = pCursor[2];
      pCursor += sizeof(D2UnicodeKamapEntryStrc);
    }

    if (gpUnicodeCodeToMapTable) {
      Storm::Source::SMem::SMemFree(gpUnicodeCodeToMapTable, "delete[]", -1, 0);
    }
    uint16_t* pwCodeToMapTable = new (D2LANG_NEW_ARRAY) uint16_t[*pnEntryCount];
    gpUnicodeCodeToMapTable = pwCodeToMapTable;
    if (!pwCodeToMapTable) {
      D2_FREE_AT(pFileData, ".\\Unicode\\UNISYS.CPP", 0xb0);
      return 0;
    }

    for (int i = 0; i < *pnEntryCount; ++i) {
      pwCodeToMapTable[i] = *(uint16_t*)pCursor;
      pCursor += sizeof(uint16_t);
    }

    gnUnicodeKamapEntryCount = *pnEntryCount;
    gnUnicodeKamapGroupCount = *pnGroupCount;
    ::strcpy((char*)szUnicodeKamapVersion, szVersionBuf);
    D2_FREE_AT(pFileData, ".\\Unicode\\UNISYS.CPP", 0xbe);
    return 1;
}

static uint32_t MapCharacterToCode(uint16_t wChar) {
    if (wChar < 0x20) {
      return wChar;
    }

    int nLo = 0;
    int nHi = gnUnicodeKamapEntryCount - 1;
    int nIndex;
    if (wChar < gpUnicodeKamapToCodeTable[gpUnicodeCodeToMapTable[0]].wCode || wChar > gpUnicodeKamapToCodeTable[gpUnicodeCodeToMapTable[nHi]].wCode) {
      nIndex = -1;
    } else if (wChar == gpUnicodeKamapToCodeTable[gpUnicodeCodeToMapTable[nHi]].wCode) {
      nIndex = nHi;
    } else {
      int nMid = nHi >> 1;
      do {
        if (wChar < gpUnicodeKamapToCodeTable[gpUnicodeCodeToMapTable[nMid]].wCode) {
          nHi = nMid;
        } else {
          nLo = nMid;
        }

        nMid = (nHi + nLo) >> 1;
      } while (nHi - nLo > 1);

      nIndex = gpUnicodeKamapToCodeTable[gpUnicodeCodeToMapTable[nMid]].wCode == wChar ? nMid : -1;
    }

    if (nIndex < 0) {
      return -1;
    }

    return gpUnicodeKamapToCodeTable[gpUnicodeCodeToMapTable[nIndex]].wUnicode;
}

int CompareKamapEntry(LPCVOID pKey, LPCVOID pEntry) {
    return (uint32_t)((const D2UnicodeKamapEntryStrc*)pKey)->wUnicode - (uint32_t)((const D2UnicodeKamapEntryStrc*)pEntry)->wUnicode;
}

static inline int32_t sBinarySearchKamap(uint16_t wChar) {
    uint16_t aSearchKey[2];
    if (wChar < 0x20) {
      return wChar;
    }

    aSearchKey[1] = wChar;
    uint16_t* pFoundEntry = (uint16_t*)bsearch(aSearchKey, gpUnicodeKamapToCodeTable, (uint32_t)gnUnicodeKamapEntryCount, 4, CompareKamapEntry);
    if (!pFoundEntry) {
      return -1;
    }

    return *pFoundEntry;
}

uint16_t * __fastcall ConvertMultiByteToWide(uint16_t * wszText, uint8_t * szSource, int32_t nSize) {
    if (!gpUnicodeCodeToMapTable) {
      return win2Unicode(wszText, (char*)szSource, nSize);
    }

    int i = 0;
    while (i < nSize && *szSource) {
      uint8_t byChar = *szSource;
      uint16_t wChar;
      if (IsControlChar(byChar)) {
        wChar = (uint16_t)(byChar << 8 | szSource[1]);
        szSource += sizeof(wChar);
      } else {
        wChar = byChar;
        szSource++;
      }

      int32_t nCode = MapCharacterToCode(wChar);
      if (nCode < 0) {
        i--;
      } else {
        wszText[i] = (uint16_t)nCode;
      }

      i++;
    }

    if (!*szSource && i < nSize) {
      wszText[i] = L'\0';
    }

    return wszText;
}

char * __fastcall ConvertWideToMultiByte(char * szDest, uint16_t * wszSource, int32_t nSize) {
    if (!gpUnicodeKamapToCodeTable) {
      return WideToMultiByte(szDest, wszSource, nSize);
    }

    int i = 0;
    while (i < nSize && *wszSource) {
      int32_t nCode = sBinarySearchKamap(*wszSource);
      if (nCode >= 0) {
        uint16_t wChar = (uint16_t)nCode;
        if (wChar & 0xff00 || IsControlChar((uint8_t)wChar)) {
          szDest[i] = (char)(wChar >> 8);
          i++;
        }

        szDest[i] = (char)wChar;
        i++;
      }

      wszSource++;
    }

    if (!*wszSource && i < nSize) {
      szDest[i] = '\0';
    }

    return szDest;
}

int32_t __fastcall GetMultiByteLength(uint16_t * wszText, int32_t nMaxChars) {
    if (!gpUnicodeKamapToCodeTable) {
      return strlen(wszText);
    }

    int32_t nByteLen = 0;
    for (int i = 0; i < nMaxChars; i++) {
      if (!wszText[i]) {
        break;
      }

      int32_t nCode = sBinarySearchKamap(wszText[i]);
      if (nCode >= 0) {
        uint16_t wChar = (uint16_t)nCode;
        if (wChar & 0xff00 || IsControlChar((uint8_t)wChar)) {
          nByteLen += 2;
        } else {
          nByteLen++;
        }
      }
    }

    return nByteLen;
}

int32_t __fastcall unicodeWidth(char * szText, int32_t szSourceFile) {
    if (!gpUnicodeCodeToMapTable) {
      return (int32_t)::strlen(szText);
    }

    int nCount = 0;
    for (int i = 0; i < szSourceFile; nCount++) {
      if (!szText[i]) {
        break;
      }

      if (IsControlChar(szText[i])) {
        i += 2;
      } else {
        i++;
      }
    }

    return nCount;
}

} // namespace D2Lang::Unicode::UNISYS