#include "Source/Storm/Source/SCMD.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Storm/Source/SList.inline.h"
#include "Source/Storm/Source/SSystem.h"
#include "Source/Storm/Storm.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Headers/D2MinMax.h"
#include "Source/Storm/Source/SCMD.data.h"

#ifndef D2_DEFINED_FN_pfnSCmdErrorCallback
#define D2_DEFINED_FN_pfnSCmdErrorCallback
typedef int32_t (__stdcall *pfnSCmdErrorCallback)(uint32_t * pErrorInfo);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdUnknownArgCallback
#define D2_DEFINED_FN_pfnSCmdUnknownArgCallback
typedef int (__stdcall *pfnSCmdUnknownArgCallback)(char * szArg);
#endif
#ifndef D2_DEFINED_FN_SCMDCALLBACK
#define D2_DEFINED_FN_SCMDCALLBACK
typedef BOOL (__stdcall *SCMDCALLBACK)(CMDPARAMS * pParams, char * szCmdLine);
#endif

StormLinkedListStrc gStormCmdListHeadBackslash = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&gStormCmdListHeadBackslash.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};
StormLinkedListStrc gStormCmdListHeadSlash = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&gStormCmdListHeadSlash.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};
static uint32_t gbScmdHasPriorityCommand = 0;

namespace Storm::Source {

// Parses command-line boolean argument with optional +/- prefix. Updates bitmask in cmdDef based on flags
// (sets bits on +/true, clears bits on -/false). Also updates external bitmask pointer if provided.
static void __fastcall ConvertBool(CMDDEF * cmdDef, char * str, uint32_t * outConsumed) {
    BOOL bSetFlags;
    uint32_t* pTradeBitmask;
    if (*str == '-') {
      bSetFlags = FALSE;
      *outConsumed = 1;
    } else if (*str == '+') {
      bSetFlags = TRUE;
      *outConsumed = 1;
    } else {
      bSetFlags = ((uint8_t)cmdDef->nArgTypeFlags & 1) != 1;
    }

    cmdDef->uValue.dwUnsignedValue &= ~cmdDef->dwSetMask;
    if (bSetFlags) {
      cmdDef->uValue.dwUnsignedValue = cmdDef->dwSetValue | cmdDef->uValue.dwUnsignedValue;
    }

    pTradeBitmask = (uint32_t*)cmdDef->pVariable;
    if (!pTradeBitmask) {
      return;
    }

    *pTradeBitmask &= ~cmdDef->dwSetMask;
    if (!bSetFlags) {
      return;
    }

    *(uint32_t*)cmdDef->pVariable |= cmdDef->dwSetValue;
}

// Parses command-line integer argument using strtol (signed) or strtoul (unsigned) based on command
// definition flags. Stores parsed value and reports consumed character count. Copies result to external
// buffer if provided.
static void __stdcall ConvertNumber(CMDDEF * cmdDef, char * str, int * outConsumed) {
    uint32_t uParsedValue;
    char* pcParseEnd = 0;
    if (cmdDef->nArgTypeFlags & 1) {
      uParsedValue = strtol(str, &pcParseEnd, 0);
      cmdDef->uValue.bValue = uParsedValue;
    } else {
      uParsedValue = strtoul(str, &pcParseEnd, 0);
      cmdDef->uValue.bValue = uParsedValue;
    }
    if (pcParseEnd) {
      *outConsumed = (int)(pcParseEnd - str);
    } else {
      uint32_t pcStrEnd;
      pcStrEnd = SSTR::SStrLen(str);
      *outConsumed = pcStrEnd;
    }
    if (!cmdDef->pVariable) {
      return;
    }

    uint32_t nCopySize = cmdDef->dwVariableBytes;
    if (nCopySize > 4) {
      nCopySize = 4;
    }

    SMem::SMemCopy(cmdDef->pVariable, &cmdDef->uValue, nCopySize);
}

static void __stdcall ConvertString(CMDDEF * cmdDef, char * str, uint32_t * outConsumed) {
    uint32_t nLen = SSTR::SStrLen(str);
    *outConsumed = nLen;
    if (cmdDef->uValue.szStringValue) {
      SMem::SMemFree(cmdDef->uValue.szStringValue, ".\\SOURCE\\SCMD.CPP", 0x8b, 0);
    }

    uint32_t nFlags = 0;
    uint32_t nLine = 0x8c;
    char* szValueCopy = ".\\SOURCE\\SCMD.CPP";
    szValueCopy = (char*)SMem::SMemAlloc(SSTR::SStrLen(str) + 1, szValueCopy, nLine, nFlags);
    cmdDef->uValue.szStringValue = szValueCopy;
    SSTR::SStrCopy(szValueCopy, str, 0x7fffffff);
    if (!cmdDef->pVariable) {
      return;
    }

    SSTR::SStrCopy((char*)cmdDef->pVariable, str, cmdDef->dwVariableBytes);
}

static void __stdcall GenerateError(uint32_t errorCode, pfnSCmdErrorCallback pfnCallback, char * szItem) {
    char szFmtBuf[256];
    {
      int nMsgIdx;
      UINT uID;
      switch (errorCode) {
        case 0x85100065:
          nMsgIdx = 0;
          uID = 0x5201;
          break;
        case 0x8510006d:
          nMsgIdx = 1;
          uID = 0x5202;
          break;
        case 0x6e:
          nMsgIdx = 2;
          uID = 0x5203;
          break;
        default:
          return;
      }
      char szMsgBuf[256];
      szMsgBuf[0] = '\0';
      LoadStringA(SSystem::GetInstance(), uID, szMsgBuf, _countof(szMsgBuf));
      if (!szMsgBuf[0]) {
        SSTR::SStrCopy(szMsgBuf, gaSCMD_FallbackMessages[nMsgIdx], sizeof(szMsgBuf));
      }
      if (strstr(szMsgBuf, "%s")) {
        wsprintfA(szFmtBuf, szMsgBuf, szItem);
      } else {
        SSTR::SStrCopy(szFmtBuf, szMsgBuf, sizeof(szFmtBuf));
      }
      if (szFmtBuf[0]) {
        SSTR::SStrPack(szFmtBuf, "\n", sizeof(szFmtBuf));
      }
    }

    SErr::SErrSetLastError(errorCode);
    CMDERROR sCallbackArgs;
    sCallbackArgs.dwErrorCode = errorCode;
    sCallbackArgs.pszItem = szItem;
    sCallbackArgs.pszErrorText = szFmtBuf;
    (*pfnCallback)(&sCallbackArgs.dwErrorCode);
}

static BOOL __stdcall ProcessFile(char * filename, StormCmdProcessingStrc * pProcessing, CMDDEF * * dwCmdList, pfnSCmdUnknownArgCallback pfnCallback, pfnSCmdErrorCallback pfnErrorCallback) {
    DWORD dwBytesRead;
    HANDLE hFile = CreateFileA(filename, 0x80000000, 1, (LPSECURITY_ATTRIBUTES)0x0, 3, 0x8000000, nullptr);
    if (hFile == (HANDLE)-1) {
      if (pfnErrorCallback) {
        GenerateError(0x6e, pfnErrorCallback, filename);
      }

      return 0;
    }

    DWORD nNumberOfBytesToRead = GetFileSize(hFile, (LPDWORD)0x0);
    char* lpBuffer = (char*)SMem::SMemAlloc(nNumberOfBytesToRead + 1, ".\\SOURCE\\SCMD.CPP", 0x153, 0);
    ReadFile(hFile, lpBuffer, nNumberOfBytesToRead, &dwBytesRead, (LPOVERLAPPED)0x0);
    CloseHandle(hFile);
    lpBuffer[dwBytesRead] = '\0';
    char* pFileData = lpBuffer;
    BOOL nResult = ProcessString(&pFileData, pProcessing, dwCmdList, pfnCallback, pfnErrorCallback);
    SMem::SMemFree(lpBuffer, ".\\SOURCE\\SCMD.CPP", 0x164, 0);
    return nResult;
}

intptr_t __fastcall SourceNext(StormLinkStrc * pLink) {
    return pLink->pNext <= 0 ? 0 : pLink->pNext;
}

uintptr_t __fastcall TSLinkRawNext(StormLinkStrc * pLink) {
    return pLink->pNext;
}

intptr_t __fastcall InitTerminator(StormLinkedListStrc * pList) {
    StormLinkStrc* pHeadLink = &pList->head;
    pHeadLink->pPrevLink = pHeadLink;
    pList->head.pNext = ~(uintptr_t)pHeadLink;
    return ~(uintptr_t)pHeadLink;
}

intptr_t __fastcall SourceNext2(StormLinkStrc * pLink) {
    return pLink->pNext <= 0 ? 0 : pLink->pNext;
}

uintptr_t __fastcall TSListHead(StormLinkedListStrc * pList) {
    return (intptr_t)pList->head.pNext > 0 ? pList->head.pNext : 0;
}

StormLinkStrc * __fastcall TSLinkConstruct(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrev = pNode->pPrevLink;
    if (!pPrev) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrev;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

void __fastcall LinkedListUnlinkSelf2(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrev = pNode->pPrevLink;
    if (!pPrev) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrev;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

static CMDDEF * __stdcall FindFlagDef(CMDDEF * cmdList, char * str, int minLen) {
    int nStrLen = SSTR::SStrLen(str);
    int nBestLen = minLen - 1;
    CMDDEF* pBest = 0;
    for (CMDDEF* pCmd = cmdList; pCmd; pCmd = (intptr_t)pCmd->pNext <= 0 ? nullptr : pCmd->pNext) {
      int nCmdLen = pCmd->nTextLen;
      if (nCmdLen > nBestLen && nCmdLen <= nStrLen) {
        BOOL bMatch;
        if (pCmd->nArgTypeFlags & 0x100) {
          bMatch = !strncmp(pCmd->szName, str, nCmdLen);
        } else {
          bMatch = !_strnicmp(pCmd->szName, str, nCmdLen);
        }

        if (bMatch) {
          nBestLen = pCmd->nTextLen;
          pBest = pCmd;
        }
      }
    }

    return pBest;
}

StormLinkedListStrc * __fastcall Constructor(StormLinkedListStrc * pList) {
    TSLink_Construct(&pList->head);
    pList->head.pPrevLink = &pList->head;
    pList->nLinkOffset = 0;
    pList->head.pNext = ~(uintptr_t)&pList->head;
    return pList;
}

StormLinkStrc * __fastcall TSLinkConstruct2(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf3(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrev = pNode->pPrevLink;
    if (!pPrev) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrev;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

StormLinkStrc * __fastcall Constructor2(StormLinkStrc * pLink) {
    pLink->pPrevLink = 0;
    pLink->pNext = 0;
    return pLink;
}

void __fastcall LinkedListUnlinkSelf4(StormLinkStrc * pNode) {
    StormLinkStrc** ppPrevSlot;
    StormLinkStrc* pPrev = pNode->pPrevLink;
    if (!pPrev) {
      return;
    }

    ppPrevSlot = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
    *ppPrevSlot = pPrev;
    pNode->pPrevLink->pNext = pNode->pNext;
    pNode->pPrevLink = 0;
    pNode->pNext = 0;
}

CMDDEF * __thiscall SCmdFreeNode(CMDDEF * pThis, uint8_t bFreeMemory) {
    StormLinkStrc* pListHead = (StormLinkStrc*)pThis->pPrev;
    if (pListHead) {
      StormLinkStrc* pPrevLink;
      pPrevLink = (StormLinkStrc*)D2_StormNextLink(pThis, -1);
      pPrevLink->pPrevLink = pListHead;
      pThis->pPrev->pNext = pThis->pNext;
      pThis->pPrev = nullptr;
      pThis->pNext = nullptr;
    }
    if (bFreeMemory & 1) {
      SMem::SMemFree(pThis, "delete", -1, 0);
    }

    return pThis;
}

// Registers one command-line argument definition into Storm's command list.
BOOL __stdcall SCmdRegisterArgument(uint32_t dwFlags, uint32_t dwId, char * szText, void * pVariable, uint32_t dwVariableBytes, uint32_t dwSetValue, uint32_t dwSetMask, SCMDCALLBACK pfnCallback) {
    CMDDEF* ppBackslashCmdNode;
    CMDDEF** pCmdDef;
    CMDDEF** pCmdDef2;
    CMDDEF* pPrevLink;
    CMDDEF* pListHead;
    if (!szText) {
      szText = "";
    }

    int32_t nTextLen = SSTR::SStrLen(szText);
    D2_CHECKS_BEGIN;
    D2_CHECK(nTextLen < 0x10);
    D2_CHECK(!dwVariableBytes || pVariable);
    D2_CHECK((dwFlags & 0x3000000) != 0x2000000 || !gbScmdHasPriorityCommand);
    D2_CHECK((dwFlags & 0x3000000) || nTextLen > 0);
    D2_CHECK((dwFlags & 0x30000) || !pVariable || dwVariableBytes == 4);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);

    if (!(dwFlags & 0x3000000)) {
      CMDDEF* pNewNode;
      pNewNode = (CMDDEF*)SMem::SMemAlloc(sizeof(CMDDEF), gszTypeNameCMDDEF, -2, 8);
      if (pNewNode) {
        pNewNode->pPrev = 0;
        pNewNode->pNext = 0;
        pPrevLink = pNewNode;
      } else {
        pPrevLink = 0;
        pNewNode = (CMDDEF*)&gStormCmdListHeadSlash.head;
      }

      pListHead = pNewNode->pPrev;
      if (pListHead) {
        pCmdDef = (CMDDEF**)D2_StormNextLink(pNewNode, -1);
        *pCmdDef = pListHead;
        pNewNode->pPrev->pNext = pNewNode->pNext;
        pNewNode->pPrev = 0;
        pNewNode->pNext = 0;
      }

      StormLinkStrc* pTail = gStormCmdListHeadSlash.head.pPrevLink;
      pNewNode->pPrev = (CMDDEF*)pTail;
      pNewNode->pNext = (CMDDEF*)pTail->pNext;
      pTail->pNext = (intptr_t)pPrevLink;
      gStormCmdListHeadSlash.head.pPrevLink = (StormLinkStrc*)pNewNode;
    } else {
      ppBackslashCmdNode = (CMDDEF*)SMem::SMemAlloc(sizeof(CMDDEF), gszTypeNameCMDDEF, -2, 8);
      if (ppBackslashCmdNode) {
        ppBackslashCmdNode->pPrev = 0;
        ppBackslashCmdNode->pNext = 0;
        pPrevLink = ppBackslashCmdNode;
      } else {
        pPrevLink = 0;
        ppBackslashCmdNode = (CMDDEF*)&gStormCmdListHeadBackslash.head;
      }

      pListHead = ppBackslashCmdNode->pPrev;
      if (pListHead) {
        pCmdDef2 = (CMDDEF**)D2_StormNextLink(ppBackslashCmdNode, -1);
        *pCmdDef2 = pListHead;
        ppBackslashCmdNode->pPrev->pNext = ppBackslashCmdNode->pNext;
        ppBackslashCmdNode->pPrev = 0;
        ppBackslashCmdNode->pNext = 0;
      }

      StormLinkStrc* pTail = gStormCmdListHeadBackslash.head.pPrevLink;
      ppBackslashCmdNode->pPrev = (CMDDEF*)pTail;
      ppBackslashCmdNode->pNext = (CMDDEF*)pTail->pNext;
      pTail->pNext = (intptr_t)pPrevLink;
      gStormCmdListHeadBackslash.head.pPrevLink = (StormLinkStrc*)ppBackslashCmdNode;
    }

    SSTR::SStrCopy(pPrevLink->szName, szText, sizeof(pPrevLink->szName));
    pPrevLink->nCmdGroupId = dwId;
    pPrevLink->nTextLen = nTextLen;
    pPrevLink->nArgTypeFlags = dwFlags;
    pPrevLink->pVariable = pVariable;
    pPrevLink->dwVariableBytes = dwVariableBytes;
    pPrevLink->dwSetMask = dwSetMask;
    pPrevLink->dwSetValue = dwSetValue;
    pPrevLink->pfnCallback = pfnCallback;
    if (!(dwFlags & 0x30000) && dwFlags & 1) {
      pPrevLink->uValue.dwUnsignedValue = dwSetValue;
    } else {
      pPrevLink->uValue.bValue = 0;
    }
    if ((dwFlags & 0x3000000) == 0x1000000) {
      gbScmdHasPriorityCommand = 1;
    }

    return 1;
}

static BOOL __fastcall PerformConversion(char * str, CMDDEF * cmdDef, int * outConsumed) {
    StormLinkedListStrc* pListHead;
    uint32_t nLine;
    uint32_t nFlags;
    CMDPARAMS sParams;
    CMDDEF* pOtherCmd;
    char* szSrcFile;
    *outConsumed = 0;
    uint32_t nArgTypeFlags = cmdDef->nArgTypeFlags & 0x30000;
    if (nArgTypeFlags) {
      if (nArgTypeFlags != 0x10000) {
        if (nArgTypeFlags != 0x20000) {
          return 0;
        }

        ConvertString(cmdDef, str, (uint32_t*)outConsumed);
      } else {
        ConvertNumber(cmdDef, str, outConsumed);
      }
    } else {
      ConvertBool(cmdDef, str, (uint32_t*)outConsumed);
    }

    cmdDef->bSupplied = 1;
    if (cmdDef->pfnCallback) {
      BOOL nCbResult;
      sParams.dwFlags = cmdDef->nArgTypeFlags;
      sParams.dwId = cmdDef->nCmdGroupId;
      sParams.szName = cmdDef->szName;
      sParams.pVariable = cmdDef->pVariable;
      sParams.dwSetValue = cmdDef->dwSetValue;
      sParams.dwSetMask = cmdDef->dwSetMask;
      sParams.uValue = cmdDef->uValue;
      nCbResult = cmdDef->pfnCallback(&sParams, str);
      if (!nCbResult) {
        return 0;
      }
    }

    int i = 0;
    do {
      pListHead = &gStormCmdListHeadSlash;
      if (!i) {
        pListHead = &gStormCmdListHeadBackslash;
      }

      for (pOtherCmd = (CMDDEF*)pListHead->head.pNext; (intptr_t)pOtherCmd > 0; pOtherCmd = pOtherCmd->pNext) {
        if (pOtherCmd->nCmdGroupId == cmdDef->nCmdGroupId) {
          nArgTypeFlags = pOtherCmd->nArgTypeFlags & 0x30000;
          if (nArgTypeFlags == (cmdDef->nArgTypeFlags & 0x30000) && pOtherCmd != cmdDef) {
            pOtherCmd->bSupplied = 1;
            if (nArgTypeFlags == 0x20000) {
              if (pOtherCmd->uValue.szStringValue) {
                SMem::SMemFree(pOtherCmd->uValue.szStringValue, ".\\SOURCE\\SCMD.CPP", 0x120, 0);
              }

              nFlags = 0;
              nLine = 0x121;
              szSrcFile = ".\\SOURCE\\SCMD.CPP";
              szSrcFile = (char*)SMem::SMemAlloc(SSTR::SStrLen(cmdDef->uValue.szStringValue) + 1, szSrcFile, nLine, nFlags);
              pOtherCmd->uValue.szStringValue = szSrcFile;
              SSTR::SStrCopy(szSrcFile, cmdDef->uValue.szStringValue, 0x7fffffff);
            } else {
              pOtherCmd->uValue = cmdDef->uValue;
            }
          }
        }
      }

      i++;
    } while (i <= 1);

    return 1;
}

static BOOL __thiscall ProcessCurrentFlag(StormCmdProcessingStrc * pProcessing, char * szArgLine, int * outConsumed) {
    *outConsumed = 0;
    CMDDEF* cmdDef = pProcessing->pCmdDef;
    pProcessing->pCmdDef = 0;
    while (cmdDef) {
      int nArgConsumed;
      if (!PerformConversion(szArgLine, cmdDef, &nArgConsumed)) {
        return 0;
      }
      *outConsumed = *outConsumed > nArgConsumed ? *outConsumed : nArgConsumed;
      cmdDef = FindFlagDef((intptr_t)cmdDef->pNext <= 0 ? nullptr : cmdDef->pNext, pProcessing->szName, pProcessing->nNameLen);
    }
    return 1;
}

static BOOL __stdcall ProcessFlags(char * szText, StormCmdProcessingStrc * pProcessing, pfnSCmdErrorCallback pfnErrorCallback) {
    char szLastFlag[256];
    szLastFlag[0] = '\0';
    while (*szText) {
      // Find the best matching flag, combining it with the leading characters of the token's last flag where possible.
      int nTextLen = SSTR::SStrLen(szText);
      int nFlagLen = D2_MAX(1, SSTR::SStrLen(szLastFlag));
      CMDDEF* pCmdDef = nullptr;
      while (nFlagLen--) {
        if (nTextLen + nFlagLen < (int)sizeof(szLastFlag)) {
          SSTR::SStrCopy(szLastFlag + nFlagLen, szText, sizeof(szLastFlag));
          pCmdDef = FindFlagDef((CMDDEF*)STORMLIST_GetHead(&gStormCmdListHeadSlash), szLastFlag, 0);
          if (pCmdDef) {
            nFlagLen = pCmdDef->nTextLen;
            szLastFlag[nFlagLen] = '\0';
            break;
          }
        }
      }
      if (!pCmdDef) {
        if (pfnErrorCallback) {
          GenerateError(0x85100065, pfnErrorCallback, szText);
        }

        return 0;
      }

      szText += nFlagLen;
      while (SSTR::SStrChr("=:", *szText)) {
        ++szText;
      }

      pProcessing->pCmdDef = pCmdDef;
      pProcessing->nNameLen = nFlagLen;
      SSTR::SStrCopy(pProcessing->szName, szLastFlag, 0x7fffffff);
      // A flag that takes data and has none here waits for the next token.
      if (!*szText && (pCmdDef->nArgTypeFlags & 0x30000)) {
        return 1;
      }

      int nConsumed;
      if (!ProcessCurrentFlag(pProcessing, szText, &nConsumed)) {
        return 0;
      }

      szText += nConsumed;
    }

    return 1;
}

static BOOL __fastcall ProcessToken(char * str, int noFileExpand, StormCmdProcessingStrc * pProcessing, CMDDEF * * cmdDefPtr, pfnSCmdUnknownArgCallback unknownCb, pfnSCmdErrorCallback errorCb) {
    if (*str == '@' && !noFileExpand) {
      return ProcessFile(str + 1, pProcessing, cmdDefPtr, unknownCb, errorCb);
    }

    if (SSTR::SStrChr("-/", *str) && !noFileExpand) {
      pProcessing->pCmdDef = 0;
      return ProcessFlags(str + 1, pProcessing, errorCb);
    }

    if (pProcessing->pCmdDef) {
      int nDataChars;
      return ProcessCurrentFlag(pProcessing, str, &nDataChars);
    }

    if (*cmdDefPtr) {
      int nDataChars;
      if (!PerformConversion(str, *cmdDefPtr, &nDataChars)) {
        return 0;
      }
      *cmdDefPtr = (intptr_t)(*cmdDefPtr)->pNext <= 0 ? nullptr : (*cmdDefPtr)->pNext;
      return 1;
    }

    if (unknownCb) {
      return (*unknownCb)(str);
    }

    if (errorCb) {
      GenerateError(0x85100065, errorCb, str);
    }
    return 0;
}

uint32_t __stdcall SCmdCheckId(int nCmdId) {
    CMDDEF* pCmdNode;
    int nListIndex = 0;
    do {
      StormLinkedListStrc* pListHead;
      pListHead = &gStormCmdListHeadSlash;
      if (!nListIndex) {
        pListHead = &gStormCmdListHeadBackslash;
      }

      for (pCmdNode = (CMDDEF*)pListHead->head.pNext; (intptr_t)pCmdNode > 0; pCmdNode = pCmdNode->pNext) {
        if (pCmdNode->nCmdGroupId == nCmdId) {
          return pCmdNode->bSupplied;
        }
      }

      nListIndex++;
    } while (nListIndex <= 1);

    return 0;
}

// Tears the SCmd module down: frees the allocated string value of every string-typed command node in
// both lists, frees every node in both lists, and clears gbScmdHasPriorityCommand. No arguments.
uint32_t __stdcall SCmdDestroy() {
    intptr_t pNode;
    int nListIndex = 0;
    do {
      StormLinkedListStrc* pListHead;
      pListHead = &gStormCmdListHeadSlash;
      if (!nListIndex) {
        pListHead = &gStormCmdListHeadBackslash;
      }

      for (pNode = pListHead->head.pNext; pNode > 0; pNode = (intptr_t)((CMDDEF*)pNode)->pNext) {
        if ((((CMDDEF*)pNode)->nArgTypeFlags & 0x30000) == 0x20000 && ((CMDDEF*)pNode)->uValue.szStringValue) {
          SMem::SMemFree(((CMDDEF*)pNode)->uValue.szStringValue, ".\\SOURCE\\SCMD.CPP", 0x212, 0);
          ((CMDDEF*)pNode)->uValue.szStringValue = 0;
        }
      }

      nListIndex++;
    } while (nListIndex <= 1);

    ((TSList<CMDDEF, TSGetLink<CMDDEF>>*)&gStormCmdListHeadBackslash)->Clear();
    ((TSList<CMDDEF, TSGetLink<CMDDEF>>*)&gStormCmdListHeadSlash)->Clear();
    gbScmdHasPriorityCommand = 0;
    return 1;
}

// Internal helper. Walks both registered-command lists for the node whose id equals dwCmdId and returns that node's value, or 0.
int __stdcall SCmdGetNum(int nCmdId) {
    CMDDEF* pCmdNode;
    int nListIndex = 0;
    do {
      StormLinkedListStrc* pListHead;
      pListHead = &gStormCmdListHeadSlash;
      if (!nListIndex) {
        pListHead = &gStormCmdListHeadBackslash;
      }

      for (pCmdNode = (CMDDEF*)pListHead->head.pNext; (intptr_t)pCmdNode > 0; pCmdNode = pCmdNode->pNext) {
        if (pCmdNode->nCmdGroupId == nCmdId) {
          return pCmdNode->uValue.bValue;
        }
      }

      nListIndex++;
    } while (nListIndex <= 1);

    return 0;
}

// Retrieves the string value stored for a registered command id. Clears the caller's buffer, walks both
// command lists for the node whose id matches, and SStrCopy's the node's value pointer into
// the buffer.
uint32_t __stdcall SCmdGetString(int dwCmdId, char * szText, int dwBufferSize) {
    CMDDEF* pCmdNode;
    if (szText) {
      *szText = '\0';
    }

    D2_CHECKS_BEGIN;
    D2_CHECK(szText);
    D2_CHECK(dwBufferSize);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    int nListIndex = 0;
    do {
      StormLinkedListStrc* pListHead;
      pListHead = &gStormCmdListHeadSlash;
      if (!nListIndex) {
        pListHead = &gStormCmdListHeadBackslash;
      }

      for (pCmdNode = (CMDDEF*)pListHead->head.pNext; (intptr_t)pCmdNode > 0; pCmdNode = pCmdNode->pNext) {
        if (pCmdNode->nCmdGroupId == dwCmdId) {
          if (pCmdNode->uValue.szStringValue) {
            SSTR::SStrCopy(szText, pCmdNode->uValue.szStringValue, dwBufferSize);
          }

          return 1;
        }
      }

      nListIndex++;
    } while (nListIndex <= 1);

    return 0;
}

// Registers an array of dwCount command-argument definitions by calling SCmdRegisterArgument once per 16-byte
// record. NULL list -> SetLastError(0x57); stops and returns FALSE on the first failed registration.
BOOL __stdcall SCmdRegisterArgList(ARGLIST * pArgList, uint32_t nCount) {
    D2_CHECKS_BEGIN;
    D2_CHECK(pArgList);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    uint32_t nIndex = 0;
    if (nCount <= 0) {
      return 1;
    }

    do {
      BOOL bRegistered;
      bRegistered = SCmdRegisterArgument(pArgList->dwFlags, pArgList->dwId, pArgList->szName, nullptr, 0, 1, -1, pArgList->pfnCallback);
      if (!bRegistered) {
        return 0;
      }

      nIndex++;
      pArgList++;
    } while (nIndex < nCount);

    return 1;
}

BOOL __fastcall ProcessString(char * * ppszCursor, StormCmdProcessingStrc * pProcessing, CMDDEF * * pCmdList, pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback) {
    while (**ppszCursor) {
      char* pszNext = *ppszCursor;
      char szTokenBuf[256];
      BOOL bQuoted = FALSE;
      SSTR::SStrTokenize(&pszNext, szTokenBuf, 0x100, " ,;\"\t\n\r\x1a", (uint32_t*)&bQuoted);
      if (szTokenBuf[0] && !ProcessToken(szTokenBuf, bQuoted, pProcessing, pCmdList, pfnUnknownCallback, pfnErrorCallback)) {
        break;
      }
      *ppszCursor = pszNext;
    }
    return !**ppszCursor;
}

// Returns TRUE when the registered command with this id has a non-zero value.
BOOL __stdcall SCmdGetBool(int nCmdId) {
    int nCmdValue = SCmdGetNum(nCmdId);
    return (uint32_t)(nCmdValue != 0);
}

// Tokenises a command string and dispatches each token against the registered command list, optionally
// skipping the first token. Reports 0x8510006d through the error callback when a required argument was not
// supplied.
int __stdcall SCmdProcess(char * szCommandLine, int bSkipFirstToken, pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback) {
    D2_CHECKS_BEGIN;
    D2_CHECK(szCommandLine);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    if (bSkipFirstToken) {
      SSTR::SStrTokenize(&szCommandLine, nullptr, 0, " ,;\"\t\n\r\x1a", nullptr);
    }

    StormCmdProcessingStrc sProcessing;
    SMem::SMemZero(&sProcessing, sizeof(sProcessing));
    CMDDEF* pNextArg = (CMDDEF*)(gStormCmdListHeadBackslash.head.pNext <= 0 ? 0 : gStormCmdListHeadBackslash.head.pNext);
    if (!ProcessString(&szCommandLine, &sProcessing, &pNextArg, pfnUnknownCallback, pfnErrorCallback)) {
      return 0;
    }

    BOOL bAllFilled = TRUE;
    while (pNextArg && bAllFilled) {
      if ((pNextArg->nArgTypeFlags & 0x3000000) == 0x2000000) {
        bAllFilled = FALSE;
      } else {
        pNextArg = (intptr_t)pNextArg->pNext <= 0 ? nullptr : pNextArg->pNext;
      }
    }
    if (pfnErrorCallback && !bAllFilled) {
      GenerateError(0x8510006d, pfnErrorCallback, "");
    }
    return bAllFilled;
}

// Processes the process's own command line: GetCommandLineA() then SCmdProcess(cmdline, 1, pfnUnknownCallback, pfnErrorCallback).
void __stdcall SCmdProcessCommandLine(pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback) {
    int bSkipFirstToken = 1;
    SCmdProcess(GetCommandLineA(), bSkipFirstToken, pfnUnknownCallback, pfnErrorCallback);
}

void StaticInitGStormCmdListBackslash() {
    gStormCmdListHeadBackslash.head.pNext = ~(uintptr_t)&gStormCmdListHeadBackslash.head;
    atexit(StaticFiniGStormCmdListBackslash);
}

void StaticInitGStormCmdListSlash() {
    gStormCmdListHeadSlash.head.pNext = ~(uintptr_t)&gStormCmdListHeadSlash.head;
    atexit(StaticFiniGStormCmdListSlash);
}

// Runs at exit: removes every element from the Storm command-argument list gStormCmdListHeadBackslash, then unlinks the list head itself.
void StaticFiniGStormCmdListBackslash() {
    StormLinkStrc** pBackLink;
    ((TSList<CMDDEF, TSGetLink<CMDDEF>>*)&gStormCmdListHeadBackslash)->UnlinkAll();
    if (!gStormCmdListHeadBackslash.head.pPrevLink) {
      return;
    }

    pBackLink = (StormLinkStrc**)D2_StormNextLink(&gStormCmdListHeadBackslash.head, -1);
    *pBackLink = gStormCmdListHeadBackslash.head.pPrevLink;
    gStormCmdListHeadBackslash.head.pPrevLink->pNext = gStormCmdListHeadBackslash.head.pNext;
    gStormCmdListHeadBackslash.head.pPrevLink = 0;
    gStormCmdListHeadBackslash.head.pNext = 0;
}

// Runs at exit: removes every element from the Storm command-argument list gStormCmdListHeadSlash, then unlinks the list head itself.
void StaticFiniGStormCmdListSlash() {
    StormLinkStrc** pBackLink;
    ((TSList<CMDDEF, TSGetLink<CMDDEF>>*)&gStormCmdListHeadSlash)->UnlinkAll();
    if (!gStormCmdListHeadSlash.head.pPrevLink) {
      return;
    }

    pBackLink = (StormLinkStrc**)D2_StormNextLink(&gStormCmdListHeadSlash.head, -1);
    *pBackLink = gStormCmdListHeadSlash.head.pPrevLink;
    gStormCmdListHeadSlash.head.pPrevLink->pNext = gStormCmdListHeadSlash.head.pNext;
    gStormCmdListHeadSlash.head.pPrevLink = 0;
    gStormCmdListHeadSlash.head.pNext = 0;
}

} // namespace Storm::Source