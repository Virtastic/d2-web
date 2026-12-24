#include "Source/Bnclient/BnDownload.h"
#include "Source/Bnclient/BNGatewayAccess.h"
#include "Source/Bnclient/BnMessQueue.h"
#include "Source/Bnclient/BnSend.h"
#include "Source/Bnclient/Cache.h"
#include "Source/Bnclient/Debug.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/Fog/Fog.h"
#include "Source/Bnclient/Bnclient.globals.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

typedef BOOL (__fastcall *pfnExtraWork)(SID_C2S_ExtraWork * pPacket);

static unsigned int gbBnetDownloadCancelFlag = {};
static char gszPatchFileName[260] = {};
static LONG gnActiveDownloadCount = 0;

namespace Bnclient::BnDownload {

// A name with no folder part: nothing a server names can leave the folder it is written to.
static bool sIsPlainFileName(const char * szName) {
    return szName && szName[0] && !strpbrk(szName, "/\\:") && strcmp(szName, ".") && strcmp(szName, "..");
}

static void __stdcall sWriteFileWithTimestamp(LPCSTR pThis, LPCVOID pData, DWORD nNumberOfBytesToWrite, FILETIME * pFileTime) {
    DWORD nBytesWritten;
    HANDLE hFile = Fog::Source::SFile::CreateFileAThunk(pThis, 0x40000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 2, 0x80, nullptr);
    if (hFile == (HANDLE)-1) {
      return;
    }

    Fog::Source::SFile::WriteFileThunk(hFile, pData, nNumberOfBytesToWrite, &nBytesWritten, (LPOVERLAPPED)0x0);
    SetFileTime(hFile, pFileTime, pFileTime, pFileTime);
    Fog::Source::SFile::Win32CloseHandle(hFile);
}

static BOOL __stdcall sCopyDllFromArchive(D2ArchiveStrc * pArchive, LPSTR szText, char * pszSrcFileName) {
    void* lpBuffer;
    HANDLE hFile;
    BOOL pMpqFile = 0;
    D2MPQFileStrc* pMpqFileLocal = 0;
    char* pExtDot;
    int nStrLen;
    nStrLen = (int)strlen(pszSrcFileName);
    DWORD dwFileSize = GetTempPathA(0x104 - (int)nStrLen, szText);
    if (!dwFileSize) {
      Fog::Src::LogManager::LogFileWriteStringToFile("Failed to create temp file!");
    } else {
      int bOpenOk;
      Storm::Source::SSTR::SStrPack(szText, pszSrcFileName, 0x104);
      pExtDot = strrchr(szText, 0x2e);
      if (pExtDot) {
        *pExtDot = '\0';
      }

      Storm::Source::SSTR::SStrPack(szText, ".dll", 0x104);
      bOpenOk = Storm::Source::SFile::SFileOpenFileEx(pArchive, szText + dwFileSize, 0, (void**)&pMpqFileLocal);
      if (bOpenOk) {
        dwFileSize = Storm::Source::SFile::SFileGetFileSize(pMpqFileLocal, (LPDWORD)0x0);
        lpBuffer = Storm::Source::SMem::SMemAlloc(dwFileSize, ".\\BnDownload.cpp", 0xf7, 0);
        if (lpBuffer) {
          Storm::Source::SFile::SFileReadFile(pMpqFileLocal, lpBuffer, dwFileSize, nullptr, (LPOVERLAPPED)0x0);
          hFile = Fog::Source::SFile::CreateFileAThunk(szText, 0x40000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 2, 0x80, nullptr);
          if (hFile != (HANDLE)-1) {
            Fog::Source::SFile::WriteFileThunk(hFile, lpBuffer, dwFileSize, (LPDWORD)&pArchive, (LPOVERLAPPED)0x0);
            Fog::Source::SFile::Win32CloseHandle(hFile);
            pMpqFile = 1;
          }

          Storm::Source::SMem::SMemFree(lpBuffer, ".\\BnDownload.cpp", 0x111, 0);
        }
      }
    }
    if (pMpqFileLocal) {
      Storm::Source::SFile::SFileCloseFile(pMpqFileLocal);
    }

    return pMpqFile;
}

void __stdcall SetCancelFlag() {
    gbBnetDownloadCancelFlag = 1;
}

uint32_t __stdcall HasActiveDownloads() {
    return (uint32_t)((intptr_t)gnActiveDownloadCount > 0);
}

static BOOL __stdcall sReceiveExact(SOCKET hSocket, char * pBuffer, uint32_t nLen) {
    int nRecvResult;
    uint32_t nBytesReceived;
    for (nBytesReceived = 0; nLen > nBytesReceived; nBytesReceived += nRecvResult) {
      nRecvResult = recv(hSocket, pBuffer + nBytesReceived, nLen - nBytesReceived, 0);
      if (nRecvResult == -1 || nRecvResult <= 0) {
        return 0;
      }
    }

    return 1;
}

// Opens szText; when its last-write FILETIME is within 0x2625a00 (40,000,000 x 100 ns = 4 s) of *pftCompare
// in either direction, returns its size, else 0.
static DWORD sGetCachedFileSize(LPCSTR szText, FILETIME * pftCompare) {
    _FILETIME ftLastWrite;
    HANDLE hFile = Fog::Source::SFile::CreateFileAThunk(szText, 0x80000000, 3, (LPSECURITY_ATTRIBUTES)0x0, 3, 0x8000000, nullptr);
    if (hFile == (HANDLE)-1) {
      return 0;
    }

    GetFileTime(hFile, (LPFILETIME)0x0, (LPFILETIME)0x0, &ftLastWrite);
    LARGE_INTEGER nAgeDiff;
    nAgeDiff.QuadPart = *(__int64*)&ftLastWrite - *(__int64*)pftCompare;
    if (nAgeDiff.QuadPart < 0) {
      nAgeDiff.QuadPart = -nAgeDiff.QuadPart;
    }
    if (!nAgeDiff.HighPart && nAgeDiff.LowPart <= 0x2625a00) {
      DWORD dwCachedSize = GetFileSize(hFile, (LPDWORD)0x0);
      Fog::Source::SFile::Win32CloseHandle(hFile);
      return dwCachedSize;
    }

    Fog::Source::SFile::Win32CloseHandle(hFile);
    return 0;
}

static void __fastcall ExtractFileFromArchive(char * szFileName, D2ArchiveStrc * pArchive, LPCSTR szFilePath) {
    D2MPQFileStrc* pMpqFile;
    if (!Storm::Source::SFile::SFileOpenFileEx(pArchive, szFileName, 0, (void**)&pMpqFile)) {
      return;
    }

    DWORD nSize = Storm::Source::SFile::SFileGetFileSize(pMpqFile, nullptr);
    void* lpBuffer = Storm::Source::SMem::SMemAlloc(nSize, ".\\BnDownload.cpp", 0x583, 0);
    if (Storm::Source::SFile::SFileReadFile(pMpqFile, lpBuffer, nSize, nullptr, nullptr)) {
      HANDLE hFile = Fog::Source::SFile::CreateFileAThunk(szFilePath, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
      if (hFile != INVALID_HANDLE_VALUE) {
        DWORD nWritten;
        Fog::Source::SFile::WriteFileThunk(hFile, lpBuffer, nSize, &nWritten, nullptr);
        Fog::Source::SFile::Win32CloseHandle(hFile);
      }
    }

    Storm::Source::SMem::SMemFree(lpBuffer, ".\\BnDownload.cpp", 0x592, 0);
    Storm::Source::SFile::SFileCloseFile(pMpqFile);
}

static BOOL sLaunchVerifiedExecutables(LPCSTR szFileList, LPCSTR szDirectory) {
    while (*szFileList) {
      if (!D2Hell::D2FileVerifyFileSignature(szFileList)) {
        return 0;
      }
      if ((intptr_t)ShellExecuteA(nullptr, (LPCSTR)0x0, szFileList, (LPCSTR)0x0, szDirectory, 1) <= 0x20) {
        return 0;
      }

      szFileList += Storm::Source::SSTR::SStrLen((char*)szFileList) + 1;
    }

    return 1;
}

void __fastcall ResetState(uint32_t nResetValue) {
    EnterCriticalSection(&gBnDownloadCritSect);
    gbBnetFtpFileTransferActive[0] = '\0';
    gbBnetFtpFileTransferActive[1] = '\0';
    gnNetworkSendState = nResetValue;
    LeaveCriticalSection(&gBnDownloadCritSect);
}

int __stdcall GetProgress() {
    return gnNetworkSendState;
}

int __fastcall SetPatchFilename(char * szText) {
    Storm::Source::SSTR::SStrCopy(gszPatchFileName, szText, 0x7fffffff);
    return 1;
}

static BOOL __stdcall sBnetDownloadFile(SOCKET hSocket, char * szText, FILETIME * pTimestamp, int32_t nProgressMode, uint32_t bWriteFlags, uint8_t * * ppOutBuffer, uint32_t nFileSize) {
    int nRecvResult;
    uint8_t* pRecvBuf = (uint8_t*)Storm::Source::SMem::SMemAlloc(nFileSize, ".\\BnDownload.cpp", 0x385, 8);
    *ppOutBuffer = pRecvBuf;
    uint32_t nBytesReceived = 0;
    if (nFileSize > 0) {
      uint32_t len;
      do {
        len = nFileSize - nBytesReceived;
        if (len > 0x5b4) {
          len = 0x5b4;
        }

        nRecvResult = recv(hSocket, (char*)(*ppOutBuffer + nBytesReceived), len, 0);
        if (nRecvResult == -1 || nRecvResult <= 0 || gbBnetDownloadCancelFlag) {
          Storm::Source::SMem::SMemFree(*ppOutBuffer, ".\\BnDownload.cpp", 0x38f, 0);
          *ppOutBuffer = 0;
          Debug::BnclientDebugTrace3("<ERROR: Failed to recv file  %s in DOWNLOADTOANY, filebytes = %ld, currpos = %ld, bytes = %d", szText, nFileSize, nBytesReceived, nRecvResult);
          return 0;
        }

        nBytesReceived += nRecvResult;
        if (nProgressMode == -0x7ffffffe) {
          gnNetworkSendState = nBytesReceived * 100 / nFileSize;
        }
      } while (nBytesReceived < nFileSize);
    }
    if (bWriteFlags & 1) {
      Cache::WriteData(szText, (LPCVOID)*ppOutBuffer, nFileSize, pTimestamp, 0x13c680, 0x278d00);
    }
    if (bWriteFlags & 2) {
      sWriteFileWithTimestamp(szText, (LPCVOID)*ppOutBuffer, nFileSize, pTimestamp);
    }

    return 1;
}

static int32_t __stdcall sReceiveFileFromSocket(SOCKET hSocket, LPCSTR pThis, FILETIME * pFileTime, uint32_t nOffset, uint32_t nTotalSize, int32_t nProgressMode) {
    uint32_t len;
    DWORD nNumberOfBytesToWrite;
    DWORD nBytesWritten;
    char szRecvChunk[1460];
    HANDLE hFile = Fog::Source::SFile::CreateFileAThunk(pThis, 0x40000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 4, 0x80, nullptr);
    if (hFile == (HANDLE)-1) {
      return 0;
    }
    if (nOffset) {
      Fog::Source::SFile::Win32SetFilePointer(hFile, nOffset, (PLONG)0x0, 0);
    }
    if (nProgressMode == -0x7ffffffe) {
      gnNetworkSendState = nOffset * 100 / nTotalSize;
      Sleep(0);
    }

    while (true) {
      if (nOffset < nTotalSize) {
        len = nTotalSize - nOffset;
        if (len > 0x5b4) {
          len = 0x5b4;
        }

        nNumberOfBytesToWrite = recv(hSocket, szRecvChunk, len, 0);
        if (nNumberOfBytesToWrite == -1 || (int)nNumberOfBytesToWrite <= 0 || gbBnetDownloadCancelFlag) {
          break;
        }

        Fog::Source::SFile::WriteFileThunk(hFile, (LPCVOID)szRecvChunk, nNumberOfBytesToWrite, &nBytesWritten, (LPOVERLAPPED)0x0);
        SetFileTime(hFile, pFileTime, pFileTime, pFileTime);
        nOffset += nNumberOfBytesToWrite;
        if (nProgressMode == -0x7ffffffe) {
          gnNetworkSendState = nOffset * 100 / nTotalSize;
        }
      } else {
        Fog::Source::SFile::Win32CloseHandle(hFile);
        return 1;
      }
    }

    Fog::Source::SFile::Win32CloseHandle(hFile);
    return 0;
}

// Processes BNet prepatch.lst from downloaded MPQ archive - executes patches, extracts files, launches updates
int __fastcall ProcessPrepatchList(int * pResultOut) {
    if (!pResultOut) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x4b5);
      exit(-1);
    }

    char szModulePath[260] = "";
    GetModuleFileNameA(nullptr, szModulePath, sizeof(szModulePath));
    szModulePath[259] = '\0';
    char* pSlash = szModulePath;
    while (*pSlash && Storm::Source::SSTR::SStrChr(pSlash + 1, '\\')) {
      pSlash = Storm::Source::SSTR::SStrChr(pSlash + 1, '\\');
    }
    *pSlash = '\0';

    char szPatches[1024] = "";
    if (!Storm::Source::SReg::SRegLoadData("Patch", "Patches", 2, (LPBYTE)szPatches, 0x3fe, nullptr) || !szPatches[0]) {
      *pResultOut = 0;
      return 0;
    }

    char szRunList[1024] = "";
    char* pRun = szRunList;
    char* szPatch = szPatches;
    while (*szPatch) {
      D2ArchiveStrc* pArchive;
      if (!Storm::Source::SFile::SFileOpenArchive(szPatch, 0, 0, &pArchive)) {
        DeleteFileA(szPatch);
        *pResultOut = -1;
        return 0;
      }

      uint32_t dwAuthResult;
      Storm::Source::SFile::SFileAuthenticateArchive(pArchive, &dwAuthResult);
      if (dwAuthResult && dwAuthResult < 5) {
        Storm::Source::SFile::SFileCloseArchive(pArchive);
        DeleteFileA(szPatch);
        *pResultOut = -1;
        return 0;
      }

      D2MPQFileStrc* pFile;
      if (Storm::Source::SFile::SFileOpenFileEx(pArchive, "Prepatch.lst", 0, (void**)&pFile)) {
        DWORD nSize = Storm::Source::SFile::SFileGetFileSize(pFile, nullptr);
        char* pBuffer = (char*)Storm::Source::SMem::SMemAlloc(nSize, ".\\BnDownload.cpp", 0x4f3, 0);
        if (Storm::Source::SFile::SFileReadFile(pFile, pBuffer, nSize, nullptr, nullptr)) {
          char* pCursor = pBuffer;
          while ((uint32_t)(pCursor - pBuffer) < nSize) {
            char szLine[256] = "";
            char* pOut = szLine;
            while ((uint32_t)(pCursor - pBuffer) < nSize && pOut - szLine < 255 && *pCursor && *pCursor != '\r' && *pCursor != '\n') {
              *pOut++ = *pCursor++;
              *pOut = '\0';
            }

            while ((uint32_t)(pCursor - pBuffer) < nSize && (*pCursor == '\r' || *pCursor == '\n')) {
              pCursor++;
            }

            char szEntryName[260] = "";
            char szDestPath[260] = "";
            if (Storm::Source::SSTR::SStrChr(szLine, ' ')) {
              pSlash = Storm::Source::SSTR::SStrChr(szLine, ' ') + 1;
              while (*pSlash == ' ') {
                pSlash++;
              }
              Storm::Source::SSTR::SStrCopy(szEntryName, pSlash, sizeof(szEntryName));
              wsprintfA(szDestPath, "%s\\%s", szModulePath, pSlash);
            }

            if (!_strnicmp(szLine, "delete ", 7)) {
              DeleteFileA(szDestPath);
            } else if (!_strnicmp(szLine, "extract ", 8)) {
              ExtractFileFromArchive(szEntryName, pArchive, szDestPath);
            } else if (!_strnicmp(szLine, "execute ", 8)) {
              pRun += Storm::Source::SSTR::SStrCopy(pRun, szDestPath, 0x7fffffff) + 1;
            }
          }
        }

        Storm::Source::SMem::SMemFree(pBuffer, ".\\BnDownload.cpp", 0x528, 0);
        Storm::Source::SFile::SFileCloseFile(pFile);
      }

      Storm::Source::SFile::SFileCloseArchive(pArchive);
      szPatch += Storm::Source::SSTR::SStrLen(szPatch) + 1;
    }

    char szRegistryValue[900];
    char* pWrite = szRegistryValue;
    sprintf(pWrite, "%s\\Game.exe", szModulePath);
    Storm::Source::SReg::SRegSaveString("Patch", "Launcher", 2, pWrite);
    if (Fog::D2CheckExpansionGame()) {
      pWrite += sprintf(pWrite, "%s\\%s;", szModulePath, "d2exp.mpq");
    }

    sprintf(pWrite, "%s\\%s;%s\\%s", szModulePath, "d2data.mpq", szModulePath, "d2sfx.mpq");
    Storm::Source::SReg::SRegSaveString("Patch", "SrcData", 2, szRegistryValue);
    sprintf(szRegistryValue, "%s\\%s", szModulePath, "patch_d2.mpq");
    Storm::Source::SReg::SRegSaveString("Patch", "DstData", 2, szRegistryValue);
    if (pRun == szRunList) {
      wsprintfA(pRun, "%s\\bnupdate.exe", szModulePath);
      pRun += Storm::Source::SSTR::SStrLen(pRun) + 1;
    }

    *pRun = '\0';
    BNGatewayAccess::SaveAndUnload(&BnSend::ActualRealmInfo);
    if (!sLaunchVerifiedExecutables(szRunList, szModulePath)) {
      *pResultOut = -1;
      return 0;
    }

    *pResultOut = 2;
    return 1;
}

int __fastcall ApplyPrepatch(BOOL * pbPatcherLaunched) {
    int nResult;
    ProcessPrepatchList(&nResult);
    switch (nResult) {
      case 0:
        return 1;
      case 1:
        return 1;
      case 2:
        *pbPatcherLaunched = 1;
        return 0;
    }

    return 0;
}

uint32_t __stdcall BnetDownloadFileII(void * lpThreadParam) {
    D2BnetDownloadStateStrc* pDownloadCtx = (D2BnetDownloadStateStrc*)lpThreadParam;
    uint8_t* pFileData = nullptr;
    D2BnFtpFileHeaderStrc* pHeader = nullptr;
    char* szCurrentIp = nullptr;
    int nRetryCount = 0;
    BOOL bRetriesExhausted = FALSE;
    char szDnsResult[512];
    char szBnetIp[256];
    sockaddr_in sAddr;
    int nAddrLen;
    SOCKET hSocket;
    uint32_t nKeepAlive;
    uint32_t nRecvTimeout;
    char nRequestType;
    D2BnetDownloadStateStrc sRequest;
    uint32_t nHeaderSize;
    DWORD nCachedSize;

    szDnsResult[0] = '\0';
    gbBnetDownloadCancelFlag = 0;
    nAddrLen = sizeof(sAddr);
    if (!BnSend::GetSocketPeerName((sockaddr*)&sAddr, &nAddrLen)) {
      BnSend::GetBnetIp(szBnetIp, sizeof(szBnetIp));
      BnSend::GetDnsRecordSync((char**)szDnsResult, szBnetIp);
      szCurrentIp = strtok(szDnsResult, " ,;");
      memset(&sAddr, 0, sizeof(sAddr));
      sAddr.sin_family = AF_INET;
      sAddr.sin_port = htons(6112);
      sAddr.sin_addr = inet_addr(szCurrentIp);
    } else {
      sAddr.sin_port = htons(6112);
      memset(sAddr.sin_zero, 0, sizeof(sAddr.sin_zero));
    }

    hSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (hSocket != INVALID_SOCKET)
    for (;;) {
      if (connect(hSocket, (sockaddr*)&sAddr, sizeof(sAddr)) == SOCKET_ERROR) {
        if (gbBnetDownloadCancelFlag || pDownloadCtx->dwRequestId != -0x7ffffffe) {
          Debug::BnclientDebugTrace3("Canceled download.");
          break;
        }

        Fog::Src::Safesock::CloseSocket(hSocket);
        hSocket = INVALID_SOCKET;
        if (++nRetryCount > 3) {
          bRetriesExhausted = TRUE;
          goto next_attempt;
        }

        Debug::BnclientDebugTrace3("WARNING: Failed to connect to download port. Retrying...");
        Sleep(1000);
        if (szDnsResult[0]) {
          if (!szCurrentIp) {
            szCurrentIp = strtok(szDnsResult, " ,;");
          } else {
            szCurrentIp = strtok(nullptr, " ,;");
          }
        }

        if (!szCurrentIp) {
          break;
        }

        sAddr.sin_addr = inet_addr(szCurrentIp);
        goto next_attempt;
      }

      nKeepAlive = 1;
      setsockopt(hSocket, 0xffff, 8, (char*)&nKeepAlive, sizeof(nKeepAlive));
      nRecvTimeout = 15000;
      setsockopt(hSocket, 0xffff, 0x1006, (char*)&nRecvTimeout, sizeof(nRecvTimeout));
      nRequestType = 2;
      if (send(hSocket, &nRequestType, 1, 0) != 1) {
        Debug::BnclientDebugTrace3("ERROR: Failed send to BNET for download.");
        break;
      }

      sRequest = *pDownloadCtx;
      if (send(hSocket, (char*)&sRequest, pDownloadCtx->nSendSize, 0) != pDownloadCtx->nSendSize) {
        Debug::BnclientDebugTrace3("ERROR: Failed send to BNET for download.");
        break;
      }

      nHeaderSize = 0;
      for (uint32_t nReceived = 0; nReceived < 4;) {
        int nResult = recv(hSocket, (char*)&nHeaderSize + nReceived, 4 - nReceived, 0);
        if (nResult == SOCKET_ERROR || nResult <= 0) {
          Debug::BnclientDebugTrace3("ERROR: Failed send to BNET for download.");
          goto cleanup;
        }
        nReceived += nResult;
      }

      if (nHeaderSize >= 0x100) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x2ee);
        exit(-1);
      }

      pHeader = (D2BnFtpFileHeaderStrc*)Storm::Source::SMem::SMemAlloc(nHeaderSize, ".\\BnDownload.cpp", 0x2ef, 0);
      if (!pHeader) {
        break;
      }

      if (!sReceiveExact(hSocket, (char*)&pHeader->dwFileSize, nHeaderSize - 4)) {
        Debug::BnclientDebugTrace3("ERROR: Failed recv from BNET for download.");
        break;
      }

      if (gbBnetDownloadCancelFlag) {
        Debug::BnclientDebugTrace3("Canceled download(2).");
        break;
      }

      // The name comes from the server and is written to. It ends inside the
      // header and names a file of this folder, nothing else.
      if (nHeaderSize <= offsetof(D2BnFtpFileHeaderStrc, szFileName) ||
          !memchr(pHeader->szFileName, 0, nHeaderSize - offsetof(D2BnFtpFileHeaderStrc, szFileName)) ||
          !sIsPlainFileName(pHeader->szFileName)) {
        Debug::BnclientDebugTrace3("ERROR: Bad file name from BNET.");
        break;
      }

      if (pDownloadCtx->dwDownloadFlags == 2) {
        nCachedSize = sGetCachedFileSize(pHeader->szFileName, &pHeader->ftFileTime);
        if (nCachedSize != pDownloadCtx->dwStartPosition) {
          pDownloadCtx->dwStartPosition = nCachedSize;
          Fog::Src::Safesock::CloseSocket(hSocket);
          Storm::Source::SMem::SMemFree(pHeader, ".\\BnDownload.cpp", 0x311, 0);
          pHeader = nullptr;
          goto next_attempt;
        }

        if (gbBnetDownloadCancelFlag) {
          Debug::BnclientDebugTrace3("Canceled download(3).");
          break;
        }
      }

      if (pDownloadCtx->dwDownloadFlags == 2) {
        if (!sReceiveFileFromSocket(hSocket, pHeader->szFileName, &pHeader->ftFileTime, pDownloadCtx->dwStartPosition, pHeader->dwFileSize, pDownloadCtx->dwRequestId)) {
          if (gbBnetDownloadCancelFlag) {
            Debug::BnclientDebugTrace3("ERROR: Cancelled download.");
            break;
          }

          Fog::Src::Safesock::CloseSocket(hSocket);
          Storm::Source::SMem::SMemFree(pHeader, ".\\BnDownload.cpp", 0x331, 0);
          pHeader = nullptr;
          Debug::BnclientDebugTrace3("WARNING: Failed to save to disk.");
          goto next_attempt;
        }
      } else {
        if (!sBnetDownloadFile(hSocket, pHeader->szFileName, &pHeader->ftFileTime, pDownloadCtx->dwRequestId, pDownloadCtx->dwDownloadFlags, &pFileData, pHeader->dwFileSize)) {
          if (gbBnetDownloadCancelFlag) {
            Debug::BnclientDebugTrace3("ERROR: Cancelled download(2).");
            break;
          }

          Fog::Src::Safesock::CloseSocket(hSocket);
          Storm::Source::SMem::SMemFree(pHeader, ".\\BnDownload.cpp", 0x34c, 0);
          pHeader = nullptr;
          Debug::BnclientDebugTrace3("ERROR: Failed to copy file.");
          goto next_attempt;
        }
      }

      ProcessFile(pDownloadCtx->dwRequestId, pDownloadCtx->dwDownloadFlags, pHeader->dwAdBannerId, pHeader->dwAdBannerExt, (LPCSTR)&pHeader->ftFileTime, pHeader->szFileName, pDownloadCtx->szOutputPath, pFileData, pHeader->dwFileSize, 0);
      break;

    next_attempt:
      if (bRetriesExhausted) {
        Debug::BnclientDebugTrace3("ERROR: Failed recv from BNET for download.");
        break;
      }

      hSocket = socket(AF_INET, SOCK_STREAM, 0);
      if (hSocket == INVALID_SOCKET) {
        break;
      }
    }

  cleanup:
    int nRequestId = pDownloadCtx->dwRequestId;
    if (hSocket != INVALID_SOCKET) {
      Fog::Src::Safesock::CloseSocket(hSocket);
    }
    if (pFileData) {
      Storm::Source::SMem::SMemFree(pFileData, ".\\BnDownload.cpp", 0x366, 0);
    }
    if (pHeader) {
      Storm::Source::SMem::SMemFree(pHeader, ".\\BnDownload.cpp", 0x367, 0);
    }

    Storm::Source::SMem::SMemFree(pDownloadCtx, ".\\BnDownload.cpp", 0x368, 0);
    if (nRequestId == -0x7ffffffe && gnNetworkSendState < 100) {
      EnterCriticalSection(&gBnDownloadCritSect);
      gbBnetFtpFileTransferActive[0] = '\0';
      gbBnetFtpFileTransferActive[1] = '\0';
      gnNetworkSendState = 0x65;
      LeaveCriticalSection(&gBnDownloadCritSect);
    }

    InterlockedDecrement(&gnActiveDownloadCount);
    return 0;
}

void __fastcall InitiateFileDownload(int32_t pDownloadCtx, uint32_t dwDownloadFlags, uint32_t eFileType, uint32_t nOpcode, FILETIME * pFileTime, char * szText1, char * szText2) {
    FILETIME ftCacheTime;
    uint32_t nThreadId;
    uint32_t* pCachedBuf;
    DWORD nCachedSize;
    char* szBufferInput = szText1;
    // The server names the file; see sIsPlainFileName. The request holds 260.
    if (!(sIsPlainFileName(szText1) && strlen(szText1) < sizeof(D2BnetDownloadStateStrc::szFileName))) {
      return;
    }
    if (!szText2) {
      szText2 = "";
    }

    BOOL bCacheHit = Cache::ReadData(szText1, &ftCacheTime, &pCachedBuf, &nCachedSize);
    if (bCacheHit) {
      LONG nTimeCmp;
      nTimeCmp = CompareFileTime(pFileTime, &ftCacheTime);
      if (!nTimeCmp) {
        if (dwDownloadFlags & 2) {
          sWriteFileWithTimestamp(szBufferInput, (LPCVOID)pCachedBuf, nCachedSize, pFileTime);
        }

        ProcessFile(pDownloadCtx, dwDownloadFlags, eFileType, nOpcode, (LPCSTR)pFileTime, szBufferInput, szText2, pCachedBuf, (int32_t)nCachedSize, 1);
        Cache::FreeMem(pCachedBuf, nCachedSize);
        return;
      }

      Cache::FreeMem(pCachedBuf, nCachedSize);
    }

    D2BnetDownloadStateStrc* pThreadCtx = (D2BnetDownloadStateStrc*)Storm::Source::SMem::SMemAlloc(sizeof(D2BnetDownloadStateStrc), ".\\BnDownload.cpp", 0xa6, 0);
    if (!pThreadCtx) {
      return;
    }

    memset(pThreadCtx, 0, sizeof(D2BnetDownloadStateStrc));
    pThreadCtx->nSendSize = (short int)(strlen(szBufferInput) + 0x21);
    pThreadCtx->dwAdBannerId = eFileType;
    pThreadCtx->byProtocolVersionLo = 0;
    pThreadCtx->byProtocolVersionHi = 1;
    pThreadCtx->dwPlatformId = 0x49583836; // 'IX86'
    pThreadCtx->dwProductId = 0x44324456;
    pThreadCtx->dwAdBannerExt = nOpcode;
    pThreadCtx->dwStartPosition = 0;
    pThreadCtx->dwRequestId = pDownloadCtx;
    pThreadCtx->dwDownloadFlags = dwDownloadFlags;
    pThreadCtx->ftFileTime.dwLowDateTime = pFileTime->dwLowDateTime;
    pThreadCtx->ftFileTime.dwHighDateTime = pFileTime->dwHighDateTime;
    Storm::Source::SSTR::SStrCopy(pThreadCtx->szFileName, szBufferInput, sizeof(pThreadCtx->szFileName));
    Storm::Source::SSTR::SStrCopy(pThreadCtx->szOutputPath, szText2, sizeof(pThreadCtx->szOutputPath));
    InterlockedIncrement(&gnActiveDownloadCount);
    HANDLE hObject = (HANDLE)_beginthreadex(nullptr, 0, BnetDownloadFileII, pThreadCtx, 0, &nThreadId);
    if (!hObject) {
      return;
    }

    CloseHandle(hObject);
}

// Processes downloaded BNFTP files: version info, cache files, ads, bnserver.ini, and ExtraWork DLLs. Handles
// extraction, loading, and cleanup.
void __fastcall ProcessFile(int32_t nOpcode, uint32_t nDownloadFlags, uint32_t eFileType, uint32_t pModTime, LPCSTR szSourcePath, char * szDestPath, char * pPoolMgr, void * nSize, int32_t bDeleteSource, int32_t bIsExtraWork) {
    switch (nOpcode) {
      case -0x7ffffffd: {
        D2BnAdInfoStrc sAdInfo;
        sAdInfo.nAdId = eFileType;
        sAdInfo.nExtension = pModTime;
        char* szFileNameCopy;
        if (szDestPath && strlen(szDestPath)) {
          szFileNameCopy = (char*)D2_ALLOC_AT(strlen(szDestPath) + 1, ".\\BnDownload.cpp", 0x179);
          strcpy(szFileNameCopy, szDestPath);
        } else {
          szFileNameCopy = nullptr;
        }
        sAdInfo.szFileName = szFileNameCopy;
        char* szUrlCopy;
        if (pPoolMgr && strlen(pPoolMgr)) {
          szUrlCopy = (char*)D2_ALLOC_AT(strlen(pPoolMgr) + 1, ".\\BnDownload.cpp", 0x182);
          strcpy(szUrlCopy, pPoolMgr);
        } else {
          szUrlCopy = nullptr;
        }
        sAdInfo.szUrl = szUrlCopy;
        void* pDataCopy;
        if (bDeleteSource && nSize) {
          pDataCopy = D2_ALLOC_AT(bDeleteSource, ".\\BnDownload.cpp", 0x18b);
          memcpy(pDataCopy, nSize, bDeleteSource);
        } else {
          pDataCopy = nullptr;
        }
        sAdInfo.pData = pDataCopy;
        sAdInfo.nDataSize = bDeleteSource;
        BnSend::SendDisplayAd(szDestPath, pPoolMgr);
        char szMessage[512];
        sprintf(szMessage, "<Received Ad: %s, %s>\n", sAdInfo.szFileName, sAdInfo.szUrl);
        EnqueueString(1, szMessage);
        EnqueueBytes(3, (char*)&sAdInfo, sizeof(sAdInfo));
        break;
      }
      case -0x7ffffffe: {
        EnterCriticalSection(&gBnDownloadCritSect);
        char* pEntry = gbBnetFtpFileTransferActive;
        while (*pEntry) {
          if (!_stricmp(pEntry, szDestPath)) {
            break;
          }
          pEntry += strlen(pEntry) + 1;
        }
        if (!*pEntry || !pEntry[strlen(pEntry) + 1]) {
          ResetState(0x65);
        } else {
          char* szNextFile = pEntry + strlen(pEntry) + 1;
          FILETIME sFileTime = { 0, 0 };
          InitiateFileDownload(-0x7ffffffe, 2, 0, 0, &sFileTime, szNextFile, nullptr);
        }
        LeaveCriticalSection(&gBnDownloadCritSect);
        break;
      }
      case -0x7fffffff:
        Debug::BnclientDebugTrace3("Processing Version file");
        strcpy(gszPatchFileName, szDestPath);
        break;
      case -0x7ffffffb:
        if (bIsExtraWork) {
          DeleteFileA(szDestPath);
          break;
        }
      case -0x7ffffffa: {
        D2ArchiveStrc* pArchive = nullptr;
        D2MPQFileStrc* pLocaleFile = nullptr;
        HMODULE hModule = nullptr;
        char szDllPath[260] = "";
        Debug::BnclientDebugTrace3("Processing ExtraWork file");
        if (!Storm::Source::SFile::SFileOpenArchive(szDestPath, 0, 0, &pArchive)) {
          break;
        }

        uint32_t dwAuthResult;
        Storm::Source::SFile::SFileAuthenticateArchive(pArchive, &dwAuthResult);
        if (dwAuthResult && dwAuthResult < 5) {
          Debug::BnclientDebugTrace3("<ERROR: Failed ExtraWork archive authentication!>");
        } else if (!sCopyDllFromArchive(pArchive, szDllPath, szDestPath)) {
          Debug::BnclientDebugTrace3("<ERROR: Failed to extract ExtraWork DLL!>");
        } else {
          hModule = LoadLibraryA(szDllPath);
          pfnExtraWork pExtraWork;
          uint8_t nLocale;
          uint32_t nRead;
          if (!hModule) {
            Debug::BnclientDebugTrace3("<ERROR: Failed to load ExtraWork DLL!>");
          } else if (!(pExtraWork = (pfnExtraWork)GetProcAddress(hModule, "ExtraWork"))) {
            Debug::BnclientDebugTrace3("<ERROR: Failed to get address of ExtraWork function!>");
          } else if (!Storm::Source::SFile::SFileOpenFile("data\\local\\use", &pLocaleFile)) {
            Debug::BnclientDebugTrace3("<ERROR: Failed to open game locale file!>");
          } else if (!Storm::Source::SFile::SFileReadFile(pLocaleFile, &nLocale, 1, &nRead, nullptr)) {
            Debug::BnclientDebugTrace3("<ERROR: Failed to read game locale file!>");
          } else if (nRead != 1) {
            Debug::BnclientDebugTrace3("<ERROR: Failed to read game locale file!>");
          } else {
            Storm::Source::SFile::SFileCloseFile(pLocaleFile);
            SID_C2S_ExtraWork sExtraWork;
            memset(&sExtraWork, 0, sizeof(sExtraWork));
            sExtraWork.wGameType = 1;
            sExtraWork.wLength = 4;
            *(uint32_t*)sExtraWork.abWorkData = nLocale;
            if (pExtraWork(&sExtraWork)) {
              BnSend::Send(0x4b, (char*)&sExtraWork, sExtraWork.wLength + 4);
            } else {
              Debug::BnclientDebugTrace3("<ERROR: ExtraWork DLL indicated failure!>");
            }
          }
        }
        if (hModule) {
          FreeLibrary(hModule);
        }
        if (pArchive) {
          Storm::Source::SFile::SFileCloseArchive(pArchive);
        }
        Sleep(50);
        DeleteFileA(szDestPath);
        if (szDllPath[0]) {
          DeleteFileA(szDllPath);
        }
        break;
      }
      case -0x7ffffffc: {
        Debug::BnclientDebugTrace3("Processing Bnserver.ini file");
        uint32_t nLength = Storm::Source::SSTR::SStrLen((char*)nSize);
        char* szIniText = (char*)Storm::Source::SMem::SMemAlloc(nLength + 1, ".\\BnDownload.cpp", 0x23f, 0);
        Storm::Source::SSTR::SStrCopy(szIniText, (char*)nSize, nLength + 1);
        BNGatewayAccess::UpdateGatewaysFromIni(&BnSend::ActualRealmInfo, szIniText);
        Storm::Source::SMem::SMemFree(szIniText, ".\\BnDownload.cpp", 0x245, 0);
        BNGatewayAccess::SaveAndUnload(&BnSend::ActualRealmInfo);
        break;
      }
    }
}

uintptr_t __fastcall InitiatePatchDownload(BYTE * pPatchList, uint32_t nSize) {
    FILETIME ftCacheTime;
    FILETIME ftZero;
    uint32_t nThreadId;
    uint32_t* pCacheData;
    DWORD dwCachedSize;
    BOOL bCacheHit = Fog::Src::Safesock::StartUp();
    if (!bCacheHit) {
      return 0;
    }

    gnNetworkSendState = 0;
    EnterCriticalSection(&gBnDownloadCritSect);
    Storm::Source::SMem::SMemCopy(gbBnetFtpFileTransferActive, pPatchList, nSize);
    gnNetworkSendState = 0;
    LeaveCriticalSection(&gBnDownloadCritSect);
    Storm::Source::SReg::SRegSaveData("Patch", "Patches", 0x82, pPatchList, nSize + 1);
    ftZero.dwLowDateTime = 0;
    ftZero.dwHighDateTime = 0;
    if (!(pPatchList && *pPatchList != '\0')) {
      return 0;
    }

    bCacheHit = Cache::ReadData((char*)pPatchList, &ftCacheTime, &pCacheData, &dwCachedSize);
    if (bCacheHit) {
      LONG nTimeCmp;
      nTimeCmp = CompareFileTime(&ftZero, &ftCacheTime);
      if (!nTimeCmp) {
        sWriteFileWithTimestamp((LPCSTR)pPatchList, (LPCVOID)pCacheData, dwCachedSize, &ftZero);
        ProcessFile(-0x7ffffffe, 2, 0, 0, (LPCSTR)&ftZero, (char*)pPatchList, nullptr, pCacheData, dwCachedSize, 1);
        Cache::FreeMem(pCacheData, dwCachedSize);
        return 0;
      }

      Cache::FreeMem(pCacheData, dwCachedSize);
    }

    D2BnetDownloadStateStrc* pThreadCtx = (D2BnetDownloadStateStrc*)Storm::Source::SMem::SMemAlloc(sizeof(D2BnetDownloadStateStrc), ".\\BnDownload.cpp", 0x698, 0);
    if (!pThreadCtx) {
      return 0;
    }

    memset(pThreadCtx, 0, sizeof(D2BnetDownloadStateStrc));
    uint8_t* pbNameEnd = pPatchList;
    pbNameEnd = pbNameEnd + strlen((char*)pbNameEnd) + 1;
    pThreadCtx->nSendSize = (short int)(uintptr_t)pbNameEnd - ((short int)(uintptr_t)pPatchList + 1) + 0x21;
    pThreadCtx->byProtocolVersionLo = '\0';
    pThreadCtx->byProtocolVersionHi = '\x01';
    pThreadCtx->dwPlatformId = 0x49583836; // 'IX86'
    pThreadCtx->dwProductId = 0x44324456;
    pThreadCtx->dwAdBannerId = 0;
    pThreadCtx->dwAdBannerExt = 0;
    pThreadCtx->dwStartPosition = 0;
    pThreadCtx->dwRequestId = -0x7ffffffe;
    pThreadCtx->dwDownloadFlags = 2;
    pThreadCtx->ftFileTime.dwLowDateTime = ftZero.dwLowDateTime;
    pThreadCtx->ftFileTime.dwHighDateTime = ftZero.dwHighDateTime;
    Storm::Source::SSTR::SStrCopy(pThreadCtx->szFileName, (char*)pPatchList, sizeof(pThreadCtx->szFileName));
    Storm::Source::SSTR::SStrCopy(pThreadCtx->szOutputPath, "", sizeof(pThreadCtx->szOutputPath));
    InterlockedIncrement(&gnActiveDownloadCount);
    uintptr_t nThreadHandle = _beginthreadex(nullptr, 0, BnetDownloadFileII, pThreadCtx, 0, &nThreadId);
    return nThreadHandle;
}

void StaticInitBnDownloadCriticalSection() {
    InitializeCriticalSection(&gBnDownloadCritSect);
    atexit(StaticFiniBnDownloadCriticalSection);
}

void StaticFiniBnDownloadCriticalSection() {
    DeleteCriticalSection(&gBnDownloadCritSect);
}

} // namespace Bnclient::BnDownload