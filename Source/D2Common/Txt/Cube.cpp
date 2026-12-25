#include "Source/D2Common/Txt/Cube.h"
#include "Source/D2Common/DataTbls/DataTbls.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/DataTbls/ArenaTbls.data.h"
#include "Source/D2Common/DataTbls/FieldTbls.data.h"

namespace D2Common::Txt::Cube {
int nTxtCubeMainSize = 0;

// Pads item code strings with spaces to 4 characters. Copies input string to output buffer and fills
// remaining characters with spaces (0x20). Used when parsing cube recipe item codes from CubMain.txt to
// normalize them for comparison.
static void sPadItemCodeString(char * szText1, char * szText2) {
    char cLast;
    if (*szText1 == '\0') {
      cLast = ' ';
      *szText2 = ' ';
      szText2[1] = ' ';
      szText2[2] = ' ';
    } else {
      *szText2 = *szText1;
      if (szText1[1] == '\0') {
        szText2[1] = ' ';
        szText2[2] = ' ';
        szText2[3] = ' ';
        return;
      }

      szText2[1] = szText1[1];
      if (szText1[2] == '\0') {
        szText2[2] = ' ';
        szText2[3] = ' ';
        return;
      }

      szText2[2] = szText1[2];
      cLast = szText1[3];
      if (cLast == '\0') {
        szText2[3] = ' ';
        return;
      }
    }

    szText2[3] = cLast;
}

// Tokenizes a comma-delimited string and parses the first token as an integer. Updates the input pointer to
// point past the parsed token. Used for parsing multi-value cube output fields.
static int32_t sTokenizeAndParseInt(char * * ppszText, char * szText) {
    long int nParsedValue;
    char* _Str = *ppszText;
    size_t nSpanLen = strcspn(_Str, szText);
    *ppszText += nSpanLen;
    if (**ppszText != '\0') {
      **ppszText = '\0';
      (*ppszText)++;
    } else {
      *ppszText = 0;
    }

    nParsedValue = atoi(_Str);
    return nParsedValue;
}

// Skips a leading quote and cuts the field at every other quote; returns the unquoted field.
static inline char * StripQuotesInline(char * szText) {
    if (*szText == '"') {
      ++szText;
    }

    for (char* pszCursor = szText; *pszCursor; ++pszCursor) {
      if (*pszCursor == '"') {
        *pszCursor = '\0';
      }
    }

    return szText;
}

static inline uint32_t CUBE_StringToCode(char * szText) {
    uint32_t dwCode;
    sPadItemCodeString(szText, (char*)&dwCode);
    return dwCode;
}

static D2_FORCEINLINE BOOL CUBE_FindUniqueOrSetInputItem(D2CubeInputStrc * pInput, char * szText, int * pnItemClassId) {
    int nLinkIndex = -1;
    if (DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItemsLink) {
      nLinkIndex = Fog::Src::Excel::GetLinkNodeIndex(DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItemsLink, szText, 0);
    }

    if (nLinkIndex >= 0) {
      DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItems[nLinkIndex].dwItemCode, pnItemClassId);
      pInput->wFlagsAndUpgrade |= 0x41;
      pInput->nQuality = QUALITY_UNIQUE;
      pInput->nUniqueItemId = nLinkIndex + 1;
      pInput->nItemClassId = *pnItemClassId;
      return TRUE;
    }

    int nSetIndex = -1;
    if (DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItemsLink) {
      nSetIndex = Fog::Src::Excel::GetLinkNodeIndex(DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItemsLink, szText, 0);
    }

    if (nSetIndex < 0) {
      return FALSE;
    }

    DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItems[nSetIndex].dwItemCode, pnItemClassId);
    pInput->wFlagsAndUpgrade |= 0x41;
    pInput->nQuality = QUALITY_SET;
    pInput->nUniqueItemId = nSetIndex + 1;
    pInput->nItemClassId = *pnItemClassId;
    return TRUE;
}

// Parses one cube-recipe input-item token from cubemain.txt into a D2CubeInputStrc. Strips quotes, splits the
// leading code on the type-flag delimiters, and resolves it in order: "any" (wildcard, classid 0xffff), an
// item-type via GetClassIdFromName, an item code via ConvertItemCodeToClassIdAndGetItemsTxtLine, else a
// unique/set item by link-table lookup (sets quality 7/5 and nUniqueItemId). Then iterates the remaining
// comma/flag-separated tokens setting nQuality (low/nor/hiq/mag/set/rar/uni/crf/tmp = 1..9), quantity
// ("qty"=N), and the wFlagsAndUpgrade bitmask (nos/sock/noe/eth/upg/bas/exc/eli/nru). Returns 1 on success, 0
// if the code cannot be resolved.
static BOOL __stdcall sParseInputItem(char * pszField, D2CubeInputStrc * pInput) {
    static int gaCubeRecipeItemTypeFlags_8 = 0x796e61;

    pszField = StripQuotesInline(pszField);

    if (!*pszField) {
      return TRUE;
    }

    char* pszNext = &pszField[strcspn(pszField, ",")];
    if (*pszNext) {
      *pszNext = '\0';
      ++pszNext;
    } else {
      pszNext = nullptr;
    }

    int nItemClassId;
    if (strlen(pszField) <= 4 && !_stricmp(pszField, (char*)&gaCubeRecipeItemTypeFlags_8)) {
      pInput->wFlagsAndUpgrade |= 1;
      pInput->nItemClassId = 0xffff;
    } else {
      int nItemTypeId = -1;
      if (strlen(pszField) <= 4) {
        nItemTypeId = Fog::Src::Excel::GetClassIdFromName(DATATBLS::MonsterTbls::sgtDataTable.pTxtItemTypesLink, CUBE_StringToCode(pszField), 0);
      }

      if (nItemTypeId >= 0) {
        pInput->wFlagsAndUpgrade |= 2;
        pInput->nItemClassId = nItemTypeId;
      } else if (strlen(pszField) <= 4 && DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(CUBE_StringToCode(pszField), &nItemClassId)) {
        pInput->wFlagsAndUpgrade |= 1;
        pInput->nItemClassId = nItemClassId;
      } else if (!CUBE_FindUniqueOrSetInputItem(pInput, pszField, &nItemClassId)) {
        return FALSE;
      }
    }

    while (pszNext) {
      char* pszToken = pszNext;
      pszNext = &pszNext[strcspn(pszNext, "=,")];
      if (*pszNext) {
        *pszNext = '\0';
        ++pszNext;
      } else {
        pszNext = nullptr;
      }

      if (!pszToken) {
        return TRUE;
      }

      if (!strcmp(pszToken, "qty")) {
        char* pszValue = pszNext;
        pszNext = &pszNext[strcspn(pszNext, ",")];
        if (*pszNext) {
          *pszNext = '\0';
          ++pszNext;
        } else {
          pszNext = nullptr;
        }

        pInput->nQuantity = atoi(pszValue);
      } else if (!strcmp(pszToken, "low")) {
        pInput->nQuality = QUALITY_LOW;
      } else if (!strcmp(pszToken, "nor")) {
        pInput->nQuality = QUALITY_NORMAL;
      } else if (!strcmp(pszToken, "hiq")) {
        pInput->nQuality = QUALITY_SUPERIOR;
      } else if (!strcmp(pszToken, "mag")) {
        pInput->nQuality = QUALITY_MAGIC;
      } else if (!strcmp(pszToken, "set")) {
        pInput->nQuality = QUALITY_SET;
      } else if (!strcmp(pszToken, "rar")) {
        pInput->nQuality = QUALITY_RARE;
      } else if (!strcmp(pszToken, "uni")) {
        pInput->nQuality = QUALITY_UNIQUE;
      } else if (!strcmp(pszToken, "crf")) {
        pInput->nQuality = QUALITY_CRAFTED;
      } else if (!strcmp(pszToken, "tmp")) {
        pInput->nQuality = QUALITY_TAMPERED;
      } else if (!strcmp(pszToken, "nos")) {
        pInput->wFlagsAndUpgrade |= 4;
      } else if (!strcmp(pszToken, "sock")) {
        pInput->wFlagsAndUpgrade |= 8;
      } else if (!strcmp(pszToken, "noe")) {
        pInput->wFlagsAndUpgrade |= 0x20;
      } else if (!strcmp(pszToken, "eth")) {
        pInput->wFlagsAndUpgrade |= 0x10;
      } else if (!strcmp(pszToken, "upg")) {
        pInput->wFlagsAndUpgrade |= 0x80;
      } else if (!strcmp(pszToken, "bas")) {
        pInput->wFlagsAndUpgrade |= 0x100;
      } else if (!strcmp(pszToken, "exc")) {
        pInput->wFlagsAndUpgrade |= 0x200;
      } else if (!strcmp(pszToken, "eli")) {
        pInput->wFlagsAndUpgrade |= 0x400;
      } else if (!strcmp(pszToken, "nru")) {
        pInput->wFlagsAndUpgrade |= 0x800;
      } else {
        return TRUE;
      }
    }

    return TRUE;
}

static inline char * NextToken(char * * ppszText, const char * szSet) {
    char* szToken = *ppszText;
    *ppszText += strcspn(szToken, szSet);
    if (**ppszText) {
      **ppszText = '\0';
      ++*ppszText;
    } else {
      *ppszText = nullptr;
    }

    return szToken;
}

static D2_FORCEINLINE BOOL CUBE_SetOutputItemByCode(D2CubeOutputStrc * pOutput, char * szText) {
    int nItemClassId;
    if (strlen(szText) <= 4 && DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(CUBE_StringToCode(szText), &nItemClassId)) {
      pOutput->nType = 0xfc;
      pOutput->nItemClassId = nItemClassId;
      return TRUE;
    }

    return FALSE;
}

static D2_FORCEINLINE BOOL CUBE_SetOutputItemByName(D2CubeOutputStrc * pOutput, char * szText) {
    int nLinkIndex;
    if (strlen(szText) <= 4 && (nLinkIndex = Fog::Src::Excel::GetClassIdFromName(DATATBLS::MonsterTbls::sgtDataTable.pTxtItemTypesLink, CUBE_StringToCode(szText), 0)) >= 0) {
      pOutput->nType = 0xfd;
      pOutput->nItemClassId = nLinkIndex;
      return TRUE;
    }

    nLinkIndex = -1;
    if (DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItemsLink) {
      nLinkIndex = Fog::Src::Excel::GetLinkNodeIndex(DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItemsLink, szText, 0);
    }

    if (nLinkIndex >= 0) {
      int nItemClassId;
      DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItems[nLinkIndex].dwItemCode, &nItemClassId);
      pOutput->wFlagsAndUpgrade |= 8;
      pOutput->nType = 0xfc;
      pOutput->nQuality = QUALITY_UNIQUE;
      pOutput->nUniqueItemId = nLinkIndex + 1;
      pOutput->nItemClassId = nItemClassId;
      pOutput->nILvl = DATATBLS::MonsterTbls::sgtDataTable.pTxtUniqueItems[nLinkIndex].lvl;
      return TRUE;
    }

    nLinkIndex = -1;
    if (DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItemsLink) {
      nLinkIndex = Fog::Src::Excel::GetLinkNodeIndex(DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItemsLink, szText, 0);
    }

    if (nLinkIndex >= 0) {
      int nItemClassId;
      DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItems[nLinkIndex].dwItemCode, &nItemClassId);
      pOutput->wFlagsAndUpgrade |= 8;
      pOutput->nType = 0xfc;
      pOutput->nQuality = QUALITY_SET;
      pOutput->nUniqueItemId = nLinkIndex + 1;
      pOutput->nItemClassId = nItemClassId;
      pOutput->nILvl = DATATBLS::MonsterTbls::sgtDataTable.pTxtSetItems[nLinkIndex].lvl;
    }

    return FALSE;
}

static D2_FORCEINLINE BOOL CUBE_SetOutputItemBySpecialName(D2CubeOutputStrc * pOutput, char * szText) {
    if (!_stricmp(szText, "Cow Portal")) {
      pOutput->nType = 1;
      return TRUE;
    }

    if (!_stricmp(szText, "Pandemonium Portal")) {
      pOutput->nType = 2;
      return TRUE;
    }

    if (!_stricmp(szText, "Pandemonium Finale Portal")) {
      pOutput->nType = 3;
      return TRUE;
    }

    if (!strcmp(szText, "usetype")) {
      pOutput->nType = 0xff;
      return TRUE;
    }

    if (!strcmp(szText, "useitem")) {
      pOutput->nType = 0xfe;
      return TRUE;
    }

    return FALSE;
}

// sParseOutputItem Parses cubeserver output token into D2CubeOutputStrc (portals/useitem/usetype/item code,
// qty, pre/suf, quality, flags: eth/sock/mod/uns/rem/reg/exc/eli/rep/rch).
static BOOL __stdcall sParseOutputItem(D2CubeOutputStrc * pOutput, char * pszField) {
    char* szText = StripQuotesInline(pszField);

    char* pszNext = &szText[strcspn(szText, ",")];
    if (*pszNext) {
      *pszNext = '\0';
      ++pszNext;
    } else {
      pszNext = nullptr;
    }

    if (!CUBE_SetOutputItemBySpecialName(pOutput, szText) && !CUBE_SetOutputItemByCode(pOutput, szText) && !CUBE_SetOutputItemByName(pOutput, szText)) {
      return FALSE;
    }

    uint16_t* pPrefix;
    uint16_t* pSuffix;
    if (pszNext) {
      pSuffix = pOutput->wSuffixId;
      pPrefix = pOutput->wPrefixId;
      do {
        char* pszToken = NextToken(&pszNext, "=,");
        if (!pszToken) {
          break;
        }

        if (!strcmp(pszToken, "qty")) {
          pOutput->nQuantity = atoi(NextToken(&pszNext, ","));
        } else if (!strcmp(pszToken, "pre")) {
          *pPrefix = atoi(NextToken(&pszNext, ","));
          ++pPrefix;
        } else if (!strcmp(pszToken, "suf")) {
          *pSuffix = atoi(NextToken(&pszNext, ","));
          ++pSuffix;
        } else if (!strcmp(pszToken, "low")) {
          pOutput->nQuality = QUALITY_LOW;
        } else if (!strcmp(pszToken, "nor")) {
          pOutput->nQuality = QUALITY_NORMAL;
        } else if (!strcmp(pszToken, "hiq")) {
          pOutput->nQuality = QUALITY_SUPERIOR;
        } else if (!strcmp(pszToken, "mag")) {
          pOutput->nQuality = QUALITY_MAGIC;
        } else if (!strcmp(pszToken, "set")) {
          pOutput->nQuality = QUALITY_SET;
        } else if (!strcmp(pszToken, "rar")) {
          pOutput->nQuality = QUALITY_RARE;
        } else if (!strcmp(pszToken, "uni")) {
          pOutput->nQuality = QUALITY_UNIQUE;
        } else if (!strcmp(pszToken, "crf")) {
          pOutput->nQuality = QUALITY_CRAFTED;
        } else if (!strcmp(pszToken, "tmp")) {
          pOutput->nQuality = QUALITY_TAMPERED;
        } else if (!strcmp(pszToken, "eth")) {
          pOutput->wFlagsAndUpgrade |= 4;
        } else if (!strcmp(pszToken, "sock")) {
          pOutput->wFlagsAndUpgrade |= 2;
          pOutput->nQuantity = sTokenizeAndParseInt(&pszNext, ",");
        } else if (!strcmp(pszToken, "mod")) {
          pOutput->wFlagsAndUpgrade |= 1;
        } else if (!strcmp(pszToken, "uns")) {
          pOutput->wFlagsAndUpgrade |= 0x10;
        } else if (!strcmp(pszToken, "rem")) {
          pOutput->wFlagsAndUpgrade |= 0x20;
        } else if (!strcmp(pszToken, "reg")) {
          pOutput->wFlagsAndUpgrade |= 0x40;
          pOutput->nType = 0xff;
        } else if (!strcmp(pszToken, "exc")) {
          pOutput->wFlagsAndUpgrade |= 0x80;
        } else if (!strcmp(pszToken, "eli")) {
          pOutput->wFlagsAndUpgrade |= 0x100;
        } else if (!strcmp(pszToken, "rep")) {
          pOutput->wFlagsAndUpgrade |= 0x200;
        } else if (!strcmp(pszToken, "rch")) {
          pOutput->wFlagsAndUpgrade |= 0x400;
        } else {
          break;
        }
      } while (pszNext);
    }

    return TRUE;
}

// Wrapper for parsing a single input item field from CubMain.txt. Calls sParseInputItem to populate a
// D2CubeInputStrc at the specified index in the recipe's pInputItem array. Used during CubMain.txt loading.
void __fastcall ParseInputItemField(char * pszField, D2CubeMainTxt * pLine, int32_t index, uint32_t dwUnused1, uint32_t dwUnused2, uint32_t dwUnused3) {
    if (!(pLine && pszField && *pszField != '\0')) {
      return;
    }

    sParseInputItem(pszField, pLine->pInputItem + index);
}

// Wrapper for parsing a single output item field from CubMain.txt. Calls sParseOutputItem to populate a
// D2CubeOutputStrc at the specified index in the recipe's pOutputItem array. Used during CubMain.txt loading.
void __fastcall ParseOutputItemField(char * pszField, D2CubeMainTxt * pLine, int32_t index, uint32_t dwUnused1, uint32_t dwUnused2, uint32_t dwUnused3) {
    if (!(pLine && pszField && *pszField != '\0')) {
      return;
    }

    sParseOutputItem(pLine->pOutputItem + index, pszField);
}

void __fastcall DataTblsLinkerItemStatCost(char * pszStatName, int32_t * pnStatId, int32_t nUnused, int32_t nUnused2, int32_t nUnused3, int32_t nUnused4) {
    int32_t nStatIndex;
    if (!(pnStatId && pszStatName)) {
      return;
    }

    char cFirstChar = *pszStatName;
    if (cFirstChar == '\0') {
      return;
    }
    if (cFirstChar == '-' || cFirstChar >= '0' && cFirstChar <= '9') {
      nStatIndex = atoi(pszStatName);
    } else {
      if (!DATATBLS::MonsterTbls::sgtDataTable.pTxtItemStatCostLink) {
        *pnStatId = 0;
        return;
      }

      nStatIndex = Fog::Src::Excel::GetLinkNodeIndex(DATATBLS::MonsterTbls::sgtDataTable.pTxtItemStatCostLink, pszStatName, 0);
      if (nStatIndex < 0) {
        *pnStatId = 0;
        return;
      }
    }

    *pnStatId = nStatIndex;
}

// Loads and parses CubMain.txt (or cubeserver.txt/bin) into the pTxtCubeMain table. Allocates D2CubeMainTxt
// array, parses each line with 50+ fields including enabled, ladder, difficulty, class, op/param/value
// (conditions), nNumInputs, wVersion, 7 input descriptors (item code, quality, quantity, sockets, ethereal,
// etc.), and 3 output descriptors (type, level, quality, affixes, mods). Stores result in pTxtCubeMain
// global.
void __fastcall LoadCubeMainTable(D2PoolManagerStrc * pMemory) {
    BOOL _bFileExists;
    void* pFileData;
    char szFilePath[260];
    D2BinFieldInputStrc cubemain[104] = {
      {"enabled", FIELDTYPE_CHAR, 0, 0, 0},
      {"ladder", FIELDTYPE_CHAR, 0, 1, 0},
      {"min diff", FIELDTYPE_CHAR, 0, 2, 0},
      {"op", FIELDTYPE_CHAR, 0, 4, 0},
      {"param", FIELDTYPE_INT, 0, 8, (void*)DataTblsLinkerItemStatCost},
      {"value", FIELDTYPE_INT, 0, 0xc, 0},
      {"class", FIELDTYPE_CODE_CHAR, 0, 3, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPlayerClassLink},
      {"numinputs", FIELDTYPE_CHAR, 0, 0x10, 0},
      {"version", FIELDTYPE_SHORT, 0, 0x12, 0},
      {"input 1", FIELDTYPE_LINKER_BIT, 0, 0, (void*)ParseInputItemField},
      {"input 2", FIELDTYPE_LINKER_BIT, 0, 1, (void*)ParseInputItemField},
      {"input 3", FIELDTYPE_LINKER_BIT, 0, 2, (void*)ParseInputItemField},
      {"input 4", FIELDTYPE_LINKER_BIT, 0, 3, (void*)ParseInputItemField},
      {"input 5", FIELDTYPE_LINKER_BIT, 0, 4, (void*)ParseInputItemField},
      {"input 6", FIELDTYPE_LINKER_BIT, 0, 5, (void*)ParseInputItemField},
      {"input 7", FIELDTYPE_LINKER_BIT, 0, 6, (void*)ParseInputItemField},
      {"output", FIELDTYPE_LINKER_BIT, 0, 0, (void*)ParseOutputItemField},
      {"lvl", FIELDTYPE_CHAR, 0, 0x55, 0},
      {"plvl", FIELDTYPE_CHAR, 0, 0x56, 0},
      {"ilvl", FIELDTYPE_CHAR, 0, 0x57, 0},
      {"mod 1", FIELDTYPE_NAME_INT, 0, 100, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"mod 1 chance", FIELDTYPE_CHAR, 0, 0x6e, 0},
      {"mod 1 param", FIELDTYPE_SHORT, 0, 0x68, 0},
      {"mod 1 min", FIELDTYPE_SHORT, 0, 0x6a, 0},
      {"mod 1 max", FIELDTYPE_SHORT, 0, 0x6c, 0},
      {"mod 2", FIELDTYPE_NAME_INT, 0, 0x70, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"mod 2 chance", FIELDTYPE_CHAR, 0, 0x7a, 0},
      {"mod 2 param", FIELDTYPE_SHORT, 0, 0x74, 0},
      {"mod 2 min", FIELDTYPE_SHORT, 0, 0x76, 0},
      {"mod 2 max", FIELDTYPE_SHORT, 0, 0x78, 0},
      {"mod 3", FIELDTYPE_NAME_INT, 0, 0x7c, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"mod 3 chance", FIELDTYPE_CHAR, 0, 0x86, 0},
      {"mod 3 param", FIELDTYPE_SHORT, 0, 0x80, 0},
      {"mod 3 min", FIELDTYPE_SHORT, 0, 0x82, 0},
      {"mod 3 max", FIELDTYPE_SHORT, 0, 0x84, 0},
      {"mod 4", FIELDTYPE_NAME_INT, 0, 0x88, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"mod 4 chance", FIELDTYPE_CHAR, 0, 0x92, 0},
      {"mod 4 param", FIELDTYPE_SHORT, 0, 0x8c, 0},
      {"mod 4 min", FIELDTYPE_SHORT, 0, 0x8e, 0},
      {"mod 4 max", FIELDTYPE_SHORT, 0, 0x90, 0},
      {"mod 5", FIELDTYPE_NAME_INT, 0, 0x94, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"mod 5 chance", FIELDTYPE_CHAR, 0, 0x9e, 0},
      {"mod 5 param", FIELDTYPE_SHORT, 0, 0x98, 0},
      {"mod 5 min", FIELDTYPE_SHORT, 0, 0x9a, 0},
      {"mod 5 max", FIELDTYPE_SHORT, 0, 0x9c, 0},
      {"output b", FIELDTYPE_LINKER_BIT, 0, 1, (void*)ParseOutputItemField},
      {"b lvl", FIELDTYPE_CHAR, 0, 0xa9, 0},
      {"b plvl", FIELDTYPE_CHAR, 0, 0xaa, 0},
      {"b ilvl", FIELDTYPE_CHAR, 0, 0xab, 0},
      {"b mod 1", FIELDTYPE_NAME_INT, 0, 0xb8, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"b mod 1 chance", FIELDTYPE_CHAR, 0, 0xc2, 0},
      {"b mod 1 param", FIELDTYPE_SHORT, 0, 0xbc, 0},
      {"b mod 1 min", FIELDTYPE_SHORT, 0, 0xbe, 0},
      {"b mod 1 max", FIELDTYPE_SHORT, 0, 0xc0, 0},
      {"b mod 2", FIELDTYPE_NAME_INT, 0, 0xc4, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"b mod 2 chance", FIELDTYPE_CHAR, 0, 0xce, 0},
      {"b mod 2 param", FIELDTYPE_SHORT, 0, 200, 0},
      {"b mod 2 min", FIELDTYPE_SHORT, 0, 0xca, 0},
      {"b mod 2 max", FIELDTYPE_SHORT, 0, 0xcc, 0},
      {"b mod 3", FIELDTYPE_NAME_INT, 0, 0xd0, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"b mod 3 chance", FIELDTYPE_CHAR, 0, 0xda, 0},
      {"b mod 3 param", FIELDTYPE_SHORT, 0, 0xd4, 0},
      {"b mod 3 min", FIELDTYPE_SHORT, 0, 0xd6, 0},
      {"b mod 3 max", FIELDTYPE_SHORT, 0, 0xd8, 0},
      {"b mod 4", FIELDTYPE_NAME_INT, 0, 0xdc, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"b mod 4 chance", FIELDTYPE_CHAR, 0, 0xe6, 0},
      {"b mod 4 param", FIELDTYPE_SHORT, 0, 0xe0, 0},
      {"b mod 4 min", FIELDTYPE_SHORT, 0, 0xe2, 0},
      {"b mod 4 max", FIELDTYPE_SHORT, 0, 0xe4, 0},
      {"b mod 5", FIELDTYPE_NAME_INT, 0, 0xe8, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"b mod 5 chance", FIELDTYPE_CHAR, 0, 0xf2, 0},
      {"b mod 5 param", FIELDTYPE_SHORT, 0, 0xec, 0},
      {"b mod 5 min", FIELDTYPE_SHORT, 0, 0xee, 0},
      {"b mod 5 max", FIELDTYPE_SHORT, 0, 0xf0, 0},
      {"output c", FIELDTYPE_LINKER_BIT, 0, 2, (void*)ParseOutputItemField},
      {"c lvl", FIELDTYPE_CHAR, 0, 0xfd, 0},
      {"c plvl", FIELDTYPE_CHAR, 0, 0xfe, 0},
      {"c ilvl", FIELDTYPE_CHAR, 0, 0xff, 0},
      {"c mod 1", FIELDTYPE_NAME_INT, 0, 0x10c, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"c mod 1 chance", FIELDTYPE_CHAR, 0, 0x116, 0},
      {"c mod 1 param", FIELDTYPE_SHORT, 0, 0x110, 0},
      {"c mod 1 min", FIELDTYPE_SHORT, 0, 0x112, 0},
      {"c mod 1 max", FIELDTYPE_SHORT, 0, 0x114, 0},
      {"c mod 2", FIELDTYPE_NAME_INT, 0, 0x118, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"c mod 2 chance", FIELDTYPE_CHAR, 0, 0x122, 0},
      {"c mod 2 param", FIELDTYPE_SHORT, 0, 0x11c, 0},
      {"c mod 2 min", FIELDTYPE_SHORT, 0, 0x11e, 0},
      {"c mod 2 max", FIELDTYPE_SHORT, 0, 0x120, 0},
      {"c mod 3", FIELDTYPE_NAME_INT, 0, 0x124, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"c mod 3 chance", FIELDTYPE_CHAR, 0, 0x12e, 0},
      {"c mod 3 param", FIELDTYPE_SHORT, 0, 0x128, 0},
      {"c mod 3 min", FIELDTYPE_SHORT, 0, 0x12a, 0},
      {"c mod 3 max", FIELDTYPE_SHORT, 0, 300, 0},
      {"c mod 4", FIELDTYPE_NAME_INT, 0, 0x130, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"c mod 4 chance", FIELDTYPE_CHAR, 0, 0x13a, 0},
      {"c mod 4 param", FIELDTYPE_SHORT, 0, 0x134, 0},
      {"c mod 4 min", FIELDTYPE_SHORT, 0, 0x136, 0},
      {"c mod 4 max", FIELDTYPE_SHORT, 0, 0x138, 0},
      {"c mod 5", FIELDTYPE_NAME_INT, 0, 0x13c, &DATATBLS::MonsterTbls::sgtDataTable.pTxtPropertiesLink},
      {"c mod 5 chance", FIELDTYPE_CHAR, 0, 0x146, 0},
      {"c mod 5 param", FIELDTYPE_SHORT, 0, 0x140, 0},
      {"c mod 5 min", FIELDTYPE_SHORT, 0, 0x142, 0},
      {"c mod 5 max", FIELDTYPE_SHORT, 0, 0x144, 0},
      {"end", FIELDTYPE_END, 0, 0, 0}
    };
    wsprintfA(szFilePath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.bin");
    _bFileExists = D2Hell::CheckIfFileExists(pMemory, szFilePath, (D2MPQFileStrc**)&pFileData, 1);
    if (_bFileExists) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2f0);
      exit(-1);
    }

    wsprintfA(szFilePath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", "cubeserver.txt");
    _bFileExists = D2Hell::CheckIfFileExists(pMemory, szFilePath, (D2MPQFileStrc**)&pFileData, 1);
    if (_bFileExists) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2f4);
      exit(-1);
    }

    pTxtCubeMain = (D2CubeMainTxt*)DATATBLS::DataTbls::CompileTxt(pMemory, "cubemain", cubemain, &nTxtCubeMainSize, 0x148);
    return;
}

// Frees the CubMain.txt table from memory. Called during game shutdown to clean up cube recipe data.
void __stdcall FreeCubeMainTable() {
    DATATBLS::DataTbls::UnloadBin(pTxtCubeMain);
}

// Returns a pointer to a cube recipe by index. Validates index against nTxtCubeMainSize and returns pTxtCubeMain[index]. Returns NULL if index is out of bounds.
D2CubeMainTxt * __stdcall GetRecipeByIndex(int32_t nIndex) {
    if (!pTxtCubeMain) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x34e);
      exit(-1);
    } else {
      if (!(nIndex < nTxtCubeMainSize)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x34f);
        exit(-1);
      }

      return pTxtCubeMain + nIndex;
    }
}

// Returns the total number of cube recipes loaded from CubMain.txt. Returns nTxtCubeMainSize global.
int32_t __stdcall GetRecipeCount() {
    return nTxtCubeMainSize;
}

void __stdcall NoOpUnitDword(D2UnitStrc * pUnit, uint32_t dwUnused) {

}

void __stdcall DebugTraceHitRoll(D2UnitStrc * pUnit, uint32_t dwUnused) {

}

void __stdcall FieldTblsAllocPlayerData2(D2UnitStrc * dwUnused) {

}

void __fastcall FieldTblsFreePlayerData8(D2UnitStrc * pUnit) {

}

void __fastcall FieldTblsInitTxtFiles(D2PoolManagerStrc * pMemory) {

}

void __stdcall FieldTblsFreeTables() {

}

void __stdcall HaltAlways() {
    Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x65);
    exit(-1);
}

} // namespace D2Common::Txt::Cube

// =============================================================================
// Co-located global data definitions
// =============================================================================

namespace D2Common::Txt::Cube {

// Initialized scalars

D2CubeMainTxt * pTxtCubeMain = 0;

} // namespace D2Common::Txt::Cube
