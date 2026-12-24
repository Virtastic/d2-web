#include "Source/Fog/Src/Excel/Excel.h"
#include "Source/D2Common/D2BinFieldExcelStrc.h"
#include "Source/D2Common/Txt/D2TxtLinkNodeStrc.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/Fog/BitBuffer.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/String/FogString.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Headers/D2Arch.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_REALLOC_POOL_AT
#define D2_REALLOC_POOL_AT(pPool, p, size, szFile, nLine) Fog::Memory::ReAllocServerMemory((pPool), (p), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_DEFINED_FN_PFN_TxtFieldLinker
#define D2_DEFINED_FN_PFN_TxtFieldLinker
typedef void (__fastcall *PFN_TxtFieldLinker)(char * szText, void * pRecord, int nOffset, int nSize, int nTxtRow, int nTxtColumn);
#endif
#ifndef D2_DEFINED_FN_PFN_TxtKeyToWord
#define D2_DEFINED_FN_PFN_TxtKeyToWord
typedef uint16_t (__fastcall *PFN_TxtKeyToWord)(char * szKey);
#endif

static char * gnExcelRecordFieldNotFound = (char*)"\?\?\?";

namespace Fog::Src::Excel {

void __stdcall FreeBinFieldExcel(D2BinFieldExcelStrc * pBinFieldExcel) {
    D2_FREE_AT(pBinFieldExcel->pD2Archive, ".\\Src\\Excel\\Excel.cpp", 0x9a);
    D2_FREE_POOL_AT(nullptr, pBinFieldExcel, ".\\Src\\Excel\\Excel.cpp", 0x9b);
}

uint32_t __stdcall GetLinesCountFromBinFieldExcel(D2BinFieldExcelStrc * pBinFieldExcel) {
    return pBinFieldExcel->nLinesCount;
}

// Maps each column of the txt header to its field index in pBinFieldInput (0x7fff when no field has
// that name), then appends the fields no column named. Returns the number of entries written.
static __attribute__((noinline)) int __stdcall ParseBinField(short * pOutMapping, D2BinFieldExcelStrc * pBinFieldExcel, D2BinFieldInputStrc * pBinFieldInput) {
    D2BinFieldHashNodeStrc* aHashBuckets[256];
    D2BinFieldHashNodeStrc aFieldHashNodes[280];
    uint32_t nFieldCount = 0;
    int nOutputIndex = 0;

    D2BinFieldInputStrc* pFieldCheck = pBinFieldInput;
    if (pFieldCheck->eType != FIELDTYPE_END) {
      do {
        if (pFieldCheck->eType == FIELDTYPE_BOOL) {
          for (uint32_t nBoolIndex = 1; nBoolIndex < pFieldCheck->nSize; nBoolIndex++) {
            pFieldCheck++;
            if (pFieldCheck->eType != FIELDTYPE_BOOL) {
              ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xc4);
              exit(-1);
            }
          }
        }
        pFieldCheck++;
      } while (pFieldCheck->eType != FIELDTYPE_END);
    }

    Storm::Source::SMem::SMemZero(aHashBuckets, sizeof(aHashBuckets));

    D2BinFieldInputStrc* pField = pBinFieldInput;
    if (pField->eType != FIELDTYPE_END) {
      D2BinFieldHashNodeStrc* pNextFreeNode = aFieldHashNodes;
      do {
        if (nFieldCount >= _countof(aFieldHashNodes)) {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xcc);
          exit(-1);
        }

        nFieldCount++;
        D2BinFieldHashNodeStrc* pNode = pNextFreeNode++;
        char* szFieldName = pField->szName;
        uint32_t nHash = Storm::Source::SSTR::SStrHash(szFieldName, 0, 0);
        uint32_t nBucket = ((nHash >> 8 ^ nHash) >> 0x10 ^ nHash >> 8 ^ nHash) & 0xff;
        pNode->nHash = nHash;
        pNode->pField = pField;
        pNode->pNext = aHashBuckets[nBucket];
        aHashBuckets[nBucket] = pNode;
        pField++;
      } while (pField->eType != FIELDTYPE_END);
    }

    char* szColumnName = pBinFieldExcel->pD2Archive;
    for (uint32_t nColumnIndex = 0; nColumnIndex < pBinFieldExcel->nColumnCount; nColumnIndex++) {
      uint32_t nHash = Storm::Source::SSTR::SStrHash(szColumnName, 0, 0);
      uint32_t nBucket = (((nHash >> 8 ^ nHash) >> 8 ^ nHash) >> 8 ^ nHash) & 0xff;
      for (D2BinFieldHashNodeStrc* pNode = aHashBuckets[nBucket]; pNode; pNode = pNode->pNext) {
        if (pNode->nHash == nHash && !Storm::Source::SSTR::SStrCmpI(szColumnName, pNode->pField->szName, 0x7fffffff)) {
          pNode->nHash = 0;
          pOutMapping[nOutputIndex++] = (short)(pNode->pField - pBinFieldInput);
          goto NextColumn;
        }
      }

      pOutMapping[nOutputIndex++] = 0x7fff;
NextColumn:
      while (*szColumnName) {
        szColumnName++;
      }
      szColumnName++;
    }

    for (uint32_t nNodeIndex = 0; nNodeIndex < nFieldCount; nNodeIndex++) {
      if (aFieldHashNodes[nNodeIndex].nHash) {
        pOutMapping[nOutputIndex] = (short)(aFieldHashNodes[nNodeIndex].pField - pBinFieldInput);
        nOutputIndex++;
      }
    }

    return nOutputIndex;
}

D2TxtLinkStrc * __stdcall CreateTxtLinkStrc(char * szFile, int nLine) {
    D2TxtLinkStrc* structTxtLink = (D2TxtLinkStrc*)Memory::AllocServerMemory(nullptr, sizeof(D2TxtLinkStrc), szFile, nLine, 0);
    memset(structTxtLink, 0, sizeof(*structTxtLink));
    return structTxtLink;
}

void __fastcall FreeTxtLinkNode(D2TxtLinkNodeStrc * pTxtLinkNode) {
    if (pTxtLinkNode->pPrevious) {
      FreeTxtLinkNode(pTxtLinkNode->pPrevious);
    }
    if (pTxtLinkNode->pNext) {
      FreeTxtLinkNode(pTxtLinkNode->pNext);
    }

    D2_FREE_POOL_AT(nullptr, pTxtLinkNode, ".\\Src\\Excel\\Excel.cpp", 0x346);
}

void __stdcall FreeTxtLink(D2TxtLinkStrc * pTxtLink) {
    if (!pTxtLink) {
      return;
    }

    D2TxtLinkNodeStrc* pTxtLinkNode = pTxtLink->pTxtLinkNode;
    if (pTxtLinkNode) {
      if (pTxtLinkNode->pPrevious) {
        FreeTxtLinkNode(pTxtLinkNode->pPrevious);
      }
      if (pTxtLinkNode->pNext) {
        FreeTxtLinkNode(pTxtLinkNode->pNext);
      }

      D2_FREE_POOL_AT(nullptr, pTxtLinkNode, ".\\Src\\Excel\\Excel.cpp", 0x346);
    }
    if (pTxtLink->pTxtLinkSub0x08) {
      D2_FREE_POOL_AT(nullptr, pTxtLink->pTxtLinkSub0x08, ".\\Src\\Excel\\Excel.cpp", 0x35d);
    }

    D2_FREE_POOL_AT(nullptr, pTxtLink, ".\\Src\\Excel\\Excel.cpp", 0x360);
}

int32_t __stdcall GetClassIdFromName(D2TxtLinkStrc * pTxtLink, uint32_t pItemsTxt, uint32_t dwUnused) {
    int nLow = 0;
    int nHigh = pTxtLink->nRecords;
    D2TxtLinkSub0x08Strc* pEntries = pTxtLink->pTxtLinkSub0x08;
    while (nLow < nHigh) {
      int nMid = (nHigh - nLow) / 2 + nLow;
      uint32_t dwCode = *(uint32_t*)pEntries[nMid].szItemCode;
      if (pItemsTxt > dwCode) {
        nLow = nMid + 1;
      } else if (pItemsTxt < dwCode) {
        nHigh = nMid;
      } else {
        return pEntries[nMid].nRecords;
      }
    }

    return -1;
}

BOOL __stdcall GetTxtLinkRecord(D2TxtLinkStrc * pTxtLink, int nRecordId, char * pResult) {
    D2TxtLinkSub0x08Strc* pSubRecord = pTxtLink->pTxtLinkSub0x08;
    if (!pSubRecord) {
      return FALSE;
    }
    if (nRecordId < 0 || nRecordId >= pTxtLink->nRecords) {
      return FALSE;
    }

    for (int nSearchIdx = 0; nSearchIdx < pTxtLink->nRecords; nSearchIdx++) {
      if (nRecordId == pSubRecord[nSearchIdx].nRecords) {
        char* szCode = pSubRecord[nSearchIdx].szItemCode;
        pResult[0] = szCode[0] != ' ' ? szCode[0] : 0;
        pResult[1] = szCode[1] != ' ' ? szCode[1] : 0;
        pResult[2] = szCode[2] != ' ' ? szCode[2] : 0;
        pResult[3] = szCode[3] != ' ' ? szCode[3] : 0;
        pResult[4] = '\0';
        return TRUE;
      }
    }

    return FALSE;
}

uint32_t __stdcall AddTxtLinkRecord(D2TxtLinkStrc * pTxtLink, uint32_t nItemCode) {
    if (!pTxtLink) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x3d1);
      exit(-1);
    }

    if (pTxtLink->pTxtLinkNode) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x3d8);
      exit(-1);
    }

    if (pTxtLink->nCapacity <= pTxtLink->nRecords) {
      int nNewCapacity = pTxtLink->nCapacity + 0x40;
      D2TxtLinkSub0x08Strc* pNewEntries = (D2TxtLinkSub0x08Strc*)D2_REALLOC_POOL_AT(nullptr, pTxtLink->pTxtLinkSub0x08, nNewCapacity * sizeof(D2TxtLinkSub0x08Strc), ".\\Src\\Excel\\Excel.cpp", 0x3df);
      pTxtLink->pTxtLinkSub0x08 = pNewEntries;
      memset(pNewEntries + pTxtLink->nCapacity, 0, 0x40 * sizeof(*pNewEntries));
      pTxtLink->nCapacity = nNewCapacity;
    }

    D2TxtLinkSub0x08Strc* pEntries = pTxtLink->pTxtLinkSub0x08;
    while (true) {
      D2TxtLinkSub0x08Strc newEntry;
      *(uint32_t*)newEntry.szItemCode = nItemCode;

      int nLowIndex = 0;
      int nHighIndex = pTxtLink->nRecords;
      while (true) {
        if (nLowIndex >= nHighIndex) {
          if (nLowIndex < pTxtLink->nRecords) {
            memmove(pEntries + nLowIndex + 1, pEntries + nLowIndex, (pTxtLink->nRecords - nLowIndex) * sizeof(*pEntries));
          }

          *(uint32_t*)pTxtLink->pTxtLinkSub0x08[nLowIndex].szItemCode = *(uint32_t*)newEntry.szItemCode;
          pTxtLink->pTxtLinkSub0x08[nLowIndex].nRecords = pTxtLink->nRecords;
          newEntry.nRecords = pTxtLink->pTxtLinkSub0x08[nLowIndex].nRecords;
          pTxtLink->nRecords++;
          return newEntry.nRecords;
        }

        int nMidIndex = (nHighIndex - nLowIndex) / 2 + nLowIndex;
        uint32_t nMidItemCode = *(uint32_t*)pEntries[nMidIndex].szItemCode;
        if (*(uint32_t*)newEntry.szItemCode > nMidItemCode) {
          nLowIndex = nMidIndex + 1;
        } else if (*(uint32_t*)newEntry.szItemCode < nMidItemCode) {
          nHighIndex = nMidIndex;
        } else {
          break;
        }
      }

      nItemCode++;
    }
}

char * __fastcall GetRecordField(D2TxtLinkNodeStrc * pClientSideData, int nLinkIndex) {
    char* nSearchResult;
    if (!pClientSideData) {
      return gnExcelRecordFieldNotFound;
    }
    if (pClientSideData->nLinkIndex == nLinkIndex) {
      return pClientSideData->szText;
    }
    if (pClientSideData->pPrevious) {
      nSearchResult = GetRecordField(pClientSideData->pPrevious, nLinkIndex);
      if (nSearchResult != gnExcelRecordFieldNotFound) {
        return nSearchResult;
      }
    }
    if (!pClientSideData->pNext) {
      return gnExcelRecordFieldNotFound;
    }

    nSearchResult = GetRecordField(pClientSideData->pNext, nLinkIndex);
    if (nSearchResult == gnExcelRecordFieldNotFound) {
      return gnExcelRecordFieldNotFound;
    }

    return nSearchResult;
}

char * __stdcall ParseIntField(D2TxtLinkStrc * pTxtLink, int nLinkIndex, int bReturnNotFoundString) {
    char* pRecord = gnExcelRecordFieldNotFound;
    if (!(pTxtLink && nLinkIndex >= 0 && nLinkIndex < pTxtLink->nRecords)) {
      return pRecord;
    }

    {
      pRecord = GetRecordField(pTxtLink->pTxtLinkNode, nLinkIndex);
      if ((!pRecord || pRecord == gnExcelRecordFieldNotFound) && bReturnNotFoundString) {
        return gnExcelRecordFieldNotFound;
      }
    }
    return pRecord;
}

int32_t __stdcall GetLinkNodeIndex(D2TxtLinkStrc * pLink, char * szItemCode, uint32_t dwUnused) {
    int nCmpResult;
    int32_t nFoundIndex;
    uint8_t szUpperItemCode[32];
    Storm::Source::SSTR::SStrCopy((char*)szUpperItemCode, szItemCode, sizeof(szUpperItemCode));
    String::FogString::SMemStringToUppercase((char*)szUpperItemCode, 0x20);
    D2TxtLinkNodeStrc* pCurNode = pLink->pTxtLinkNode;
    if (pLink->nRecords) {
      if (!pCurNode) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x475);
        exit(-1);
      }
    } else {
      if (!pCurNode) {
        return -1;
      }
    }

    do {
      nCmpResult = strcmp((char*)szUpperItemCode, pCurNode->szText);
      if (!nCmpResult) {
        nFoundIndex = pCurNode->nLinkIndex;
        return nFoundIndex;
      }
      if (nCmpResult < 0) {
        pCurNode = pCurNode->pPrevious;
      } else {
        pCurNode = pCurNode->pNext;
      }
    } while (pCurNode);

    return -1;
}

static void __fastcall CheckBytePtr(D2TxtLinkNodeStrc * * ppNode, D2TxtLinkNodeStrc * pKey) {
    while (*ppNode) {
      D2TxtLinkNodeStrc* pNode = *ppNode;
      int nCmpResult = strcmp(pKey->szText, pNode->szText);
      if (nCmpResult < 0) {
        ppNode = &pNode->pPrevious;
      } else {
        if (nCmpResult <= 0) {
          D2_FREE_POOL_AT(nullptr, pKey, ".\\Src\\Excel\\Excel.cpp", 0x4a7);
          return;
        }

        ppNode = &pNode->pNext;
      }
    }

    *ppNode = pKey;
}

int __stdcall ParseStringField(D2TxtLinkStrc * pTxtLink, char * szText) {
    int nRecordIndex;
    if (!pTxtLink) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x4b2);
      exit(-1);
    } else {
      uint8_t* pKey;
      if (pTxtLink->pTxtLinkSub0x08) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x4b6);
        exit(-1);
      }

      pKey = (uint8_t*)D2_ALLOC_POOL_AT(nullptr, sizeof(D2TxtLinkNodeStrc), ".\\Src\\Excel\\Excel.cpp", 0x4b9);
      memset(pKey, 0, sizeof(D2TxtLinkNodeStrc));
      Storm::Source::SSTR::SStrCopy(((D2TxtLinkNodeStrc*)pKey)->szText, szText, sizeof(((D2TxtLinkNodeStrc*)pKey)->szText));
      String::FogString::SMemStringToUppercase(((D2TxtLinkNodeStrc*)pKey)->szText, sizeof(((D2TxtLinkNodeStrc*)pKey)->szText));
      ((D2TxtLinkNodeStrc*)pKey)->nLinkIndex = pTxtLink->nRecords;
      CheckBytePtr(&pTxtLink->pTxtLinkNode, (D2TxtLinkNodeStrc*)pKey);
      nRecordIndex = pTxtLink->nRecords;
      pTxtLink->nRecords = nRecordIndex + 1;
      return nRecordIndex;
    }
}

int __fastcall ParseTxtLink(D2TxtLinkStrc * pTxtLink, char * szText) {
    uint8_t* pKey;
    if (!pTxtLink) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x4cc);
      exit(-1);
    } else {
      int nRecordIndex;
      if (pTxtLink->pTxtLinkSub0x08) {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x4d0);
        exit(-1);
      }

      nRecordIndex = GetLinkNodeIndex(pTxtLink, szText, 0);
      if (nRecordIndex < 0) {
        pKey = (uint8_t*)D2_ALLOC_POOL_AT(nullptr, sizeof(D2TxtLinkNodeStrc), ".\\Src\\Excel\\Excel.cpp", 0x4d9);
        memset(pKey, 0, sizeof(D2TxtLinkNodeStrc));
        Storm::Source::SSTR::SStrCopy(((D2TxtLinkNodeStrc*)pKey)->szText, szText, sizeof(((D2TxtLinkNodeStrc*)pKey)->szText));
        String::FogString::SMemStringToUppercase(((D2TxtLinkNodeStrc*)pKey)->szText, sizeof(((D2TxtLinkNodeStrc*)pKey)->szText));
        ((D2TxtLinkNodeStrc*)pKey)->nLinkIndex = pTxtLink->nRecords;
        CheckBytePtr(&pTxtLink->pTxtLinkNode, (D2TxtLinkNodeStrc*)pKey);
        nRecordIndex = pTxtLink->nRecords;
        pTxtLink->nRecords = nRecordIndex + 1;
      }

      return nRecordIndex;
    }
}

D2BinFieldExcelStrc * __stdcall CreateBinFieldExcelAndFillData(char * pD2Archive, size_t nSize) {
    char* pCur = pD2Archive;
    char* pEnd = pCur + nSize;
    D2BinFieldExcelStrc* pBinFieldExcel = D2_NEW_POOL_AT(nullptr, D2BinFieldExcelStrc, ".\\Src\\Excel\\Excel.cpp", 0x4d);
    pBinFieldExcel->pD2Archive = pCur;
    pBinFieldExcel->pDataStart = 0;
    pBinFieldExcel->nLinesCount = 0;
    pBinFieldExcel->nColumnCount = 0;

    while (pCur < pEnd) {
      char cChar = *pCur++;
      if (cChar == '\t') {
        pCur[-1] = '\0';
        pBinFieldExcel->nColumnCount++;
      } else if (cChar == '\r') {
        pCur[-1] = '\0';
        if (*pCur != '\n') {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x5c);
          exit(-1);
        }

        pBinFieldExcel->nColumnCount++;
        pCur++;
        break;
      }
    }

    if (pCur >= pEnd) {
      D2_FREE_AT(pBinFieldExcel->pD2Archive, ".\\Src\\Excel\\Excel.cpp", 0x9a);
      D2_FREE_POOL_AT(nullptr, pBinFieldExcel, ".\\Src\\Excel\\Excel.cpp", 0x9b);
      return nullptr;
    }
    if ((uint32_t)pBinFieldExcel->nColumnCount > 0x118) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x67);
      exit(-1);
    }

    pBinFieldExcel->pDataStart = pCur;
    while (pCur < pEnd) {
      char* pLineStart = pCur;
      while (pCur < pEnd) {
        char cChar = *pCur++;
        if (cChar == '\t') {
          pCur[-1] = '\0';
        } else if (cChar == '\r') {
          pCur[-1] = '\0';
          if (*pCur != '\n') {
            ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x75);
            exit(-1);
          }

          pCur++;
          pBinFieldExcel->nLinesCount++;
          break;
        }
      }

      if (!Storm::Source::SSTR::SStrCmp(pLineStart, "Expansion", 10)) {
        pBinFieldExcel->nLinesCount--;
        Storm::Source::SMem::SMemCopy(pLineStart, pCur, pEnd - pCur);
        pEnd += pLineStart - pCur;
        pCur = pLineStart;
      }
    }

    return pBinFieldExcel;
}

// Skips the rest of the current cell and its terminating NUL.
#define TXT_SKIP_CELL(pCursor) { while (*pCursor) { ++pCursor; } ++pCursor; }
// Reads up to four characters of a code cell into a zeroed buffer, then skips the cell.
#define TXT_READ_CODE(pCursor, uCode) { \
    *(uint32_t*)(uCode) = 0; \
    int nCodeLen = 0; \
    while (*pCursor) { \
      if (nCodeLen >= 4) { \
        while (*pCursor) { ++pCursor; } \
        break; \
      } \
      (uCode)[nCodeLen++] = *pCursor++; \
    } \
    ++pCursor; \
  }
// Copies a code into pDst, padding the characters after its end with spaces.
#define TXT_PAD_CODE(pDst, uCode) { \
    (pDst)[3] = ' '; \
    if (!(uCode)[0]) { \
      (pDst)[0] = ' '; (pDst)[1] = ' '; (pDst)[2] = ' '; \
    } else { \
      (pDst)[0] = (uCode)[0]; \
      if (!(uCode)[1]) { \
        (pDst)[1] = ' '; (pDst)[2] = ' '; \
      } else { \
        (pDst)[1] = (uCode)[1]; \
        if (!(uCode)[2]) { \
          (pDst)[2] = ' '; \
        } else { \
          (pDst)[2] = (uCode)[2]; \
          if ((uCode)[3]) { (pDst)[3] = (uCode)[3]; } \
        } \
      } \
    } \
  }

// Two passes over the txt rows: pass 1 resolves link-type columns (CODE*/NAME_I*), pass 2 parses every
// mapped column into the record and pass 2b default-fills the mapped fields that had no column.
void __stdcall ParseDataAndPutIntoStructure(D2BinFieldExcelStrc * pBinFieldExcel, D2BinFieldInputStrc * pBinFieldInput, char * pRecord, uint32_t nLinesCount, int nEndOffset) {
    uint16_t aColumnFieldMap[280];
    char szCell[32];
    char szCode[4];

    if (!(nLinesCount > 0)) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x112);
      exit(-1);
    }
    if (!((uint32_t)nEndOffset > 0)) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x113);
      exit(-1);
    }

    int nMappedFieldCount = ParseBinField((short*)aColumnFieldMap, pBinFieldExcel, pBinFieldInput);
    BOOL bHasLinkFields = FALSE;
    for (int nColumn = 0; nColumn < pBinFieldExcel->nColumnCount; ++nColumn) {
      if (aColumnFieldMap[nColumn] != 0x7fff) {
        switch (pBinFieldInput[aColumnFieldMap[nColumn]].eType) {
          case FIELDTYPE_CODE4:
          case FIELDTYPE_CODE1:
          case FIELDTYPE_CODE2:
          case FIELDTYPE_NAME_I:
          case FIELDTYPE_NAME_I_WORD:
          case FIELDTYPE_NAME_I_INT:
            bHasLinkFields = TRUE;
            break;
        }
      }
    }

    char* pFirstRecord = pRecord;
    char* pCursor;
    int nRow;
    int nColumn;
    if (bHasLinkFields) {
      pCursor = pBinFieldExcel->pDataStart;
      for (nRow = 0; nRow < (int)pBinFieldExcel->nLinesCount; pRecord += nEndOffset, ++nRow) {
        for (nColumn = 0; nColumn < pBinFieldExcel->nColumnCount; ++nColumn) {
          if (aColumnFieldMap[nColumn] == 0x7fff) {
            TXT_SKIP_CELL(pCursor);
            continue;
          }

          D2BinFieldInputStrc* pField = &pBinFieldInput[aColumnFieldMap[nColumn]];
          char* pDst = pRecord + pField->nOffset;
          switch (pField->eType) {
            case FIELDTYPE_CODE4:
            case FIELDTYPE_CODE1:
            case FIELDTYPE_CODE2: {
              TXT_READ_CODE(pCursor, szCell);
              TXT_PAD_CODE(szCode, szCell);
              uint32_t nIndex = AddTxtLinkRecord(*(D2TxtLinkStrc**)pField->fpLinker, *(uint32_t*)szCode);
              switch (pField->eType) {
                case FIELDTYPE_CODE4:
                  *(uint32_t*)pDst = *(uint32_t*)szCode;
                  break;
                case FIELDTYPE_CODE1:
                  if ((int)nIndex > 0xff) {
                    ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x156);
                    exit(-1);
                  }
                  *pDst = szCode[0];
                  break;
                case FIELDTYPE_CODE2:
                  if ((int)nIndex > 0xffff) {
                    ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x15a);
                    exit(-1);
                  }
                  *(uint16_t*)pDst = *(uint16_t*)szCode;
                  break;
              }
              break;
            }
            case FIELDTYPE_NAME_I: {
              char* pName = pDst;
              char* pNameEnd = pDst + pField->nSize - 1;
              while (*pCursor && pDst < pNameEnd) {
                *pDst++ = *pCursor++;
              }
              *pDst = '\0';
              TXT_SKIP_CELL(pCursor);
              ParseStringField(*(D2TxtLinkStrc**)pField->fpLinker, pName);
              break;
            }
            case FIELDTYPE_NAME_I_WORD:
            case FIELDTYPE_NAME_I_INT: {
              char szName[32];
              char* pName = szName;
              while (*pCursor && pName < szName + 31) {
                *pName++ = *pCursor++;
              }
              *pName = '\0';
              TXT_SKIP_CELL(pCursor);
              int nIndex = ParseTxtLink(*(D2TxtLinkStrc**)pField->fpLinker, szName);
              char* pLinkDst = pRecord + pField->nOffset;
              if (pField->eType == FIELDTYPE_NAME_I_WORD) {
                *(uint16_t*)pLinkDst = (uint16_t)nIndex;
              } else {
                *(int32_t*)pLinkDst = nIndex;
              }
              break;
            }
            default:
              TXT_SKIP_CELL(pCursor);
              break;
          }
        }

        if (*pCursor != '\n') {
          ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x185);
          exit(-1);
        }
        ++pCursor;
      }
    }

    pRecord = pFirstRecord;
    pCursor = pBinFieldExcel->pDataStart;
    for (nRow = 0; nRow < (int)pBinFieldExcel->nLinesCount; pRecord += nEndOffset, ++nRow) {
      for (nColumn = 0; nColumn < pBinFieldExcel->nColumnCount; ++nColumn) {
        if (aColumnFieldMap[nColumn] == 0x7fff) {
          TXT_SKIP_CELL(pCursor);
          continue;
        }

        char* pCellStart = pCursor;
        D2BinFieldInputStrc* pField = &pBinFieldInput[aColumnFieldMap[nColumn]];
        int nOffset = pField->nOffset;
        char* pDst = pRecord + pField->nOffset;
        uint32_t nSize = pField->nSize;
        eD2BinFieldInputType eType = pField->eType;
        char* pDstEnd = pDst + nSize;
        switch (eType) {
          case FIELDTYPE_ASCII:
          case FIELDTYPE_ASCII2:
            while (*pCursor) {
              if (pDst >= pDstEnd) {
                while (*pCursor) {
                  ++pCursor;
                }
                break;
              }
              *pDst++ = *pCursor++;
            }
            ++pCursor;
            *pDst = '\0';
            break;
          case FIELDTYPE_RAW4:
            TXT_READ_CODE(pCursor, szCell);
            if (!szCell[0]) {
              pDst[0] = ' '; pDst[1] = ' '; pDst[2] = ' '; pDst[3] = ' ';
            } else {
              pDst[0] = szCell[0];
              if (!szCell[1]) {
                pDst[1] = ' '; pDst[2] = ' '; pDst[3] = ' ';
              } else {
                pDst[1] = szCell[1];
                if (!szCell[2]) {
                  pDst[2] = ' '; pDst[3] = ' ';
                } else {
                  pDst[2] = szCell[2];
                  if (!szCell[3]) {
                    pDst[3] = ' ';
                  } else {
                    pDst[3] = szCell[3];
                  }
                }
              }
            }
            break;
          case FIELDTYPE_CODE4:
          case FIELDTYPE_CODE1:
          case FIELDTYPE_CODE2:
          case FIELDTYPE_NAME_I:
          case FIELDTYPE_NAME_I_WORD:
          case FIELDTYPE_NAME_I_INT:
            TXT_SKIP_CELL(pCursor);
            break;
          case FIELDTYPE_CODE_INT:
          case FIELDTYPE_CODE_CHAR:
          case FIELDTYPE_CODE_SHORT: {
            TXT_READ_CODE(pCursor, szCell);
            TXT_PAD_CODE(szCode, szCell);
            int32_t nIndex = GetClassIdFromName(*(D2TxtLinkStrc**)pField->fpLinker, *(uint32_t*)szCode, 1);
            switch (pField->eType) {
              case FIELDTYPE_CODE_INT:
                *(int32_t*)pDst = nIndex;
                break;
              case FIELDTYPE_CODE_CHAR:
                *pDst = (char)nIndex;
                break;
              case FIELDTYPE_CODE_SHORT:
                *(uint16_t*)pDst = (uint16_t)nIndex;
                break;
            }
            break;
          }
          case FIELDTYPE_NAME_INT:
          case FIELDTYPE_NAME_SHORT:
          case FIELDTYPE_NAME_CHAR: {
            char* pName = szCell;
            while (*pCursor && pName < szCell + 31) {
              *pName++ = *pCursor++;
            }
            *pName = '\0';
            TXT_SKIP_CELL(pCursor);
            int32_t nIndex = GetLinkNodeIndex(*(D2TxtLinkStrc**)pField->fpLinker, szCell, 1);
            switch (pField->eType) {
              case FIELDTYPE_NAME_INT:
                *(int32_t*)pDst = nIndex;
                break;
              case FIELDTYPE_NAME_SHORT:
                *(uint16_t*)pDst = (uint16_t)nIndex;
                break;
              case FIELDTYPE_NAME_CHAR:
                *pDst = (char)nIndex;
                break;
            }
            break;
          }
          case FIELDTYPE_INT:
          case FIELDTYPE_SHORT:
          case FIELDTYPE_CHAR:
          case FIELDTYPE_BOOL:
          case FIELDTYPE_BYTE:
          case FIELDTYPE_UINT:
          case FIELDTYPE_BIT: {
            if (*pCursor == '-') {
              ++pCursor;
            }
            int nValue = 0;
            while (*pCursor) {
              nValue = nValue * 10 + *pCursor++ - '0';
            }
            if (*pCellStart == '-') {
              nValue = -nValue;
            }
            ++pCursor;
            switch (eType) {
              case FIELDTYPE_INT:
              case FIELDTYPE_UINT:
                *(int32_t*)pDst = nValue;
                break;
              case FIELDTYPE_SHORT:
                *(uint16_t*)pDst = (uint16_t)nValue;
                break;
              case FIELDTYPE_CHAR:
              case FIELDTYPE_BYTE:
                *pDst = (char)nValue;
                break;
              case FIELDTYPE_BOOL:
                if (pCellStart + 1 != pCursor) {
                  *pDst = (char)nValue;
                }
                break;
              case FIELDTYPE_BIT:
                if (nValue) {
                  BitBuffer::SetBitAtOffset(pDst, nSize);
                } else {
                  BitBuffer::UnsetBitAtOffset(pDst, nSize);
                }
                break;
            }
            break;
          }
          case FIELDTYPE_KEY_WORD: {
            char szText[256];
            char* pText = szText;
            while (*pCursor) {
              if (pText >= szText + 256) {
                while (*pCursor) {
                  ++pCursor;
                }
                break;
              }
              *pText++ = *pCursor++;
            }
            ++pCursor;
            *pText = '\0';
            if (pField->fpLinker) {
              *(uint16_t*)pDst = ((PFN_TxtKeyToWord)pField->fpLinker)(szText);
            }
            break;
          }
          case FIELDTYPE_LINKER_BIT:
          case FIELDTYPE_LINKER_UNK:
          case FIELDTYPE_LINKER_INT: {
            char szText[256];
            char* pText = szText;
            while (*pCursor) {
              if (pText >= szText + 256) {
                while (*pCursor) {
                  ++pCursor;
                }
                break;
              }
              *pText++ = *pCursor++;
            }
            if (pField->fpLinker) {
              ++pCursor;
            } else {
              ++pCursor;
            }
            *pText = '\0';
            if (pField->fpLinker) {
              ((PFN_TxtFieldLinker)pField->fpLinker)(szText, pRecord, nOffset, nSize, nRow, nColumn);
            }
            break;
          }
          default:
            break;
        }
      }

      for (; nColumn < nMappedFieldCount; ++nColumn) {
        D2BinFieldInputStrc* pField = &pBinFieldInput[aColumnFieldMap[nColumn]];
        char* pDst = pRecord + pField->nOffset;
        switch (pField->eType) {
          case FIELDTYPE_ASCII:
            *pDst = 0;
            break;
          case FIELDTYPE_INT:
            *(int32_t*)pDst = 0;
            break;
          case FIELDTYPE_SHORT:
            *(uint16_t*)pDst = 0;
            break;
          case FIELDTYPE_CHAR:
            *pDst = 0;
            break;
          case FIELDTYPE_BOOL:
            *pDst = 0;
            break;
          case FIELDTYPE_BYTE:
            *pDst = 0;
            break;
          case FIELDTYPE_ASCII2:
            *pDst = 0;
            break;
          case FIELDTYPE_UINT:
            *(uint32_t*)pDst = 0;
            break;
          case FIELDTYPE_RAW4:
            *(uint32_t*)pDst = 0;
            break;
          case FIELDTYPE_CODE4:
            *(uint32_t*)pDst = 0;
            break;
          case FIELDTYPE_CODE_INT:
            *(int32_t*)pDst = -1;
            break;
          case FIELDTYPE_CODE1:
            *pDst = 0;
            break;
          case FIELDTYPE_CODE_CHAR:
            *pDst = -1;
            break;
          case FIELDTYPE_CODE2:
            *(uint16_t*)pDst = 0;
            break;
          case FIELDTYPE_CODE_SHORT:
            *(uint16_t*)pDst = 0xffff;
            break;
          case FIELDTYPE_NAME_I:
            *pDst = 0;
            break;
          case FIELDTYPE_NAME_I_WORD:
            *(uint16_t*)pDst = 0;
            break;
          case FIELDTYPE_NAME_I_INT:
            *(int32_t*)pDst = 0;
            break;
          case FIELDTYPE_NAME_INT:
            *(uint32_t*)pDst = 0xffffffff;
            break;
          case FIELDTYPE_NAME_SHORT:
            *(uint16_t*)pDst = 0xffff;
            break;
          case FIELDTYPE_NAME_CHAR:
            *pDst = -1;
            break;
          case FIELDTYPE_KEY_WORD:
            *(uint16_t*)pDst = 0;
            break;
          case FIELDTYPE_LINKER_BIT:
          case FIELDTYPE_LINKER_UNK:
          case FIELDTYPE_LINKER_INT:
            if (pField->fpLinker) {
              ((PFN_TxtFieldLinker)pField->fpLinker)(nullptr, pRecord, pField->nOffset, pField->nSize, nRow, nColumn);
            }
            break;
          case FIELDTYPE_BIT:
            break;
          default:
            break;
        }
      }

      if (*pCursor != '\n') {
        ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x286);
        exit(-1);
      }
      ++pCursor;
    }
}

} // namespace Fog::Src::Excel