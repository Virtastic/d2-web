#include "Source/Fog/Source/SFile.h"
#include "Source/Fog/Debug.h"
#include "Source/Fog/Engine/Application.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/Safesock.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Src/ErrorManager.data.h"

static BOOL D2Ini_bUseDirect = 0x0;

namespace Fog::Source::SFile {

void __fastcall InitFileSystem(BOOL bResult, BOOL bSeekOptimization) {
    uint32_t dwSysOptionBuf[2];
    Storm::Source::SFile::SFileSetBasePath(".\\");
    Storm::Source::SFile::SFileEnableDirectAccess(bResult);
    Storm::Source::SFile::SFileSetIoErrorMode(0, nullptr);
    Storm::Source::SFile::SFileEnableSeekOptimization(bSeekOptimization);
    D2Ini_bUseDirect = bResult;
    dwSysOptionBuf[0] = 0x8000;
    Storm::Source::SSystem::SetSystemOption(2, dwSysOptionBuf, 4);
    dwSysOptionBuf[1] = 1;
    Storm::Source::SSystem::SetSystemOption(1, dwSysOptionBuf + 1, 4);
    Storm::Source::SSystem::SetSystemOption(3, dwSysOptionBuf + 1, 4);
}

int32_t __fastcall SFileOpenFileThunk(char * szFilename, D2MPQFileStrc * * ppFile) {
    int32_t nResult = Storm::Source::SFile::SFileOpenFile(szFilename, ppFile);
    return nResult;
}

void __fastcall ErrorManagerFCloseFile(D2MPQFileStrc * pMPQFile) {
    Storm::Source::SFile::SFileCloseFile(pMPQFile);
}

int __fastcall ErrorManagerFReadFile(D2MPQFileStrc * pFileHandle, void * pOutputBuffer, uint32_t nBytesToRead, uint32_t * pBytesRead, LPOVERLAPPED lpOverlapped, D2StormAsyncCompletionStrc * pCompletion, int dwReadFlags) {
    int nResult = Storm::Source::SFile::SFileReadFileEx2(pFileHandle, pOutputBuffer, nBytesToRead, pBytesRead, lpOverlapped, dwReadFlags, pCompletion);
    return nResult;
}

// Thunk to Storm's SFILE_GetFileSize.
DWORD __fastcall ErrorManagerFGetFileSize(D2MPQFileStrc * pFileHandle, LPDWORD pdwFileSize) {
    DWORD dwResult = Storm::Source::SFile::SFileGetFileSize(pFileHandle, pdwFileSize);
    return dwResult;
}

DWORD __fastcall SetFilePointerThunk(D2MPQFileStrc * pFileHandle, int32_t nOffset, int * pnOffsetHigh, uint32_t dwMoveMethod) {
    DWORD dwResult = Storm::Source::SFile::SFileSetFilePointer(pFileHandle, nOffset, pnOffsetHigh, dwMoveMethod);
    return dwResult;
}

HANDLE __fastcall CreateFileAThunk(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplateFile) {
    HANDLE hFile = CreateFileA(lpFileName, dwDesiredAccess, dwShareMode, lpSecurityAttributes, dwCreationDisposition, dwFlagsAndAttributes, hTemplateFile);
    return hFile;
}

void __fastcall DeleteFileAThunk(LPCSTR szText) {
    DeleteFileA(szText);
}

BOOL __fastcall Win32CloseHandle(HANDLE hObject) {
    BOOL bResult = CloseHandle(hObject);
    return bResult;
}

BOOL __fastcall ReadFileThunk(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, LPOVERLAPPED lpOverlapped) {
    BOOL bResult = ReadFile(hFile, lpBuffer, nNumberOfBytesToRead, lpNumberOfBytesRead, lpOverlapped);
    return bResult;
}

BOOL __fastcall WriteFileThunk(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, LPOVERLAPPED lpOverlapped) {
    BOOL bResult = WriteFile(hFile, lpBuffer, nNumberOfBytesToWrite, lpNumberOfBytesWritten, lpOverlapped);
    return bResult;
}

DWORD __fastcall Win32SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod) {
    DWORD dwFilePointer = SetFilePointer(hFile, lDistanceToMove, lpDistanceToMoveHigh, dwMoveMethod);
    return dwFilePointer;
}

int __fastcall SafeCreateDirectoryTree(char * szPath) {
    char szPartialPath[260];
    int bResult = 1;
    if (!szPath || *szPath == '\0') {
      return 0;
    }

    for (char* pNextSep = Storm::Source::SSTR::SStrChr(szPath + 1, '\\'); pNextSep; pNextSep = Storm::Source::SSTR::SStrChr(pNextSep + 1, '\\')) {
      uint32_t nSegmentLen = (uint32_t)(pNextSep - szPath);
      if (nSegmentLen >= 0x104) {
        bResult = 0;
        break;
      }

      memcpy(szPartialPath, szPath, nSegmentLen);
      szPartialPath[nSegmentLen] = '\0';
      if (!CreateDirectoryA(szPartialPath, NULL)) {
        DWORD dwError = GetLastError();
        if (dwError != 0xb7 && dwError != 5 || !(GetFileAttributesA(szPartialPath) & 0x10)) {
          bResult = 0;
          break;
        }
      }
    }

    return bResult;
}

int __fastcall EnsurePathEndsWithBackslash(char * szText1, uint32_t nMaxLen) {
    if (!(szText1 && nMaxLen)) {
      return 0;
    }

    uint32_t nLength = Storm::Source::SSTR::SStrLen(szText1);
    if (!(nLength <= 0 || szText1[nLength - 1] != '\\')) {
      return 1;
    }
    if (nLength + 1 == nMaxLen) {
      return 0;
    }

    szText1[nLength] = '\\';
    szText1[nLength + 1] = '\0';
    return 1;
}

int __fastcall GetExecutableDirectory(char * szText, DWORD nSize) {
    DWORD dwLength = GetModuleFileNameA((HMODULE)0x0, szText, nSize);
    if (dwLength && dwLength != nSize) {
      char* pszLastSlash;
      pszLastSlash = Storm::Source::SSTR::SStrChrR(szText, '\\');
      if (pszLastSlash) {
        pszLastSlash[1] = '\0';
      }

      return 1;
    }

    return 0;
}

int __fastcall GetInstallPath(LPSTR lpFilename, DWORD nSize) {
    int32_t bRegistryOk;
    bRegistryOk = Storm::Source::SReg::SRegLoadString("Diablo II", "InstallPath", 0, lpFilename, nSize);
    if (!bRegistryOk) {
      *lpFilename = '\0';
    }

    DWORD dwAttributes;
    dwAttributes = GetFileAttributesA(lpFilename);
    if (dwAttributes == -1) {
      *lpFilename = '\0';
    } else if (*lpFilename != '\0') {
      goto ensure_trailing_backslash;
    }

    dwAttributes = GetModuleFileNameA((HMODULE)0x0, lpFilename, nSize);
    if (!dwAttributes || dwAttributes == nSize) {
      return 0;
    }

    char* pszSlashOrEnd;
    pszSlashOrEnd = Storm::Source::SSTR::SStrChrR(lpFilename, '\\');
    if (pszSlashOrEnd) {
      pszSlashOrEnd[1] = '\0';
    }

    Storm::Source::SReg::SRegSaveString("Diablo II", "InstallPath", 0, lpFilename);
    ensure_trailing_backslash:
    if (!nSize) {
      return 0;
    }
    uint32_t nLen = Storm::Source::SSTR::SStrLen(lpFilename);
    if (!(nLen <= 0 || lpFilename[nLen - 1] != '\\')) {
      return 1;
    }
    if (nLen + 1 == nSize) {
      return 0;
    }

    lpFilename[nLen] = '\\';
    lpFilename[nLen + 1] = '\0';
    return 1;
}

// The Blizzard application-data path, save-game path and directory move use Windows shell and file calls the
// Win32 layer does not implement. They are under `#if defined(_WIN32)`.

int __fastcall GetBlizzardAppDataPath(char * szOutPath, uint32_t nMaxLen) {
    char szSupportPath[MAX_PATH];
    if (SHGetFolderPathA(0, 0x1c, 0, 0, szSupportPath) < 0) {
      return 0;
    }

    Storm::Source::SSTR::SStrPack(szSupportPath, "\\Blizzard", sizeof(szSupportPath));
    if (!nMaxLen || !FOG_AppendBackslash(szSupportPath, sizeof(szSupportPath)) || !SafeCreateDirectoryTree(szSupportPath)) {
      return 0;
    }

    Storm::Source::SSTR::SStrCopy(szOutPath, szSupportPath, nMaxLen);
    return Storm::Source::SSTR::SStrLen(szOutPath) == Storm::Source::SSTR::SStrLen(szSupportPath);
}

BOOL __stdcall GetUseDirectCommand() {
    return D2Ini_bUseDirect;
}

// Appends a backslash unless the path already ends in one or has no room left for it.
BOOL FOG_AppendBackslash(char * szPath, size_t nSize) {
    if (!szPath || !nSize) {
      return 0;
    }

    uint32_t nLength = Storm::Source::SSTR::SStrLen(szPath);
    if (nLength > 0 && szPath[nLength - 1] == '\\') {
      return 1;
    }

    if (nLength + 1 == nSize) {
      return 0;
    }

    szPath[nLength] = '\\';
    szPath[nLength + 1] = '\0';
    return 1;
}

BOOL FOG_GetInstallPath(char * szPath, size_t nSize) {
    if (!GetExecutableDirectory(szPath, nSize)) {
      return 0;
    }

    return FOG_AppendBackslash(szPath, nSize);
}

int FOG_GetSavePath(char * szPath, size_t nSize) {
    if (FOG_GetInstallPath(szPath, nSize)) {
        Storm::Source::SSTR::SStrPack(szPath, "Save\\", nSize);
        if (FOG_AppendBackslash(szPath, nSize)) {
            return SafeCreateDirectoryTree(szPath);
        }
    }
    return 0;
}

uint32_t * __fastcall ClearFourDwords(uint32_t * pData) {
    *pData = 0;
    pData[1] = 0;
    pData[2] = 0;
    pData[3] = 0;
    return pData;
}

char * __fastcall AddEightBytes(char * pPathStorage) {
    return pPathStorage + 8;
}

int __fastcall Add0x408(int nBase) {
    return nBase + 0x408;
}

int __fastcall ReadDwordAt0x808(intptr_t pBase) {
    return *(int*)(pBase + 0x808);
}

int32_t __thiscall CalcBufferOffset(int32_t pThis, int32_t nBufferOffset) {
    return nBufferOffset * 0x400 + 0x80c + pThis;
}

char * ErrorManagerSprintfToBuffer(char * szText1, char * szText2, ...) {
    va_list __va;
    va_start(__va, szText2);
    vsprintf(szText1, szText2, __va);
    return szText1;
}

char * ErrorManagerSnprintfTerminated(char * szText1, size_t nSize, char * szText2, ...) {
    va_list __va;
    va_start(__va, szText2);
    vsnprintf(szText1, nSize, szText2, __va);
    szText1[nSize - 1] = '\0';
    return szText1;
}

D2SystemInfoStrc * __stdcall GetGlobalPointer() {
    return gSystemInfo.bInitialized ? (D2SystemInfoStrc*)&gSystemInfo : nullptr;
}

int32_t __fastcall JulianDayNumber(int32_t nYear, int32_t nMonth, int32_t nDay) {
    int nJulian;
    int32_t nYearAdj = nYear;
    if (!nYearAdj) {
      return 0;
    }

    if (nYear < 0) {
      nYearAdj = nYear + 1;
    }
    if (nMonth > 2) {
      nJulian = nMonth + 1;
    } else {
      nYearAdj--;
      nJulian = nMonth + 0xd;
    }

    const double fAdjustedYear = static_cast<double>(nYearAdj);
    long double fMonthDays = floor((double)nJulian * 30.6001);
    long double fYearDays = floor(fAdjustedYear * 365.25);
    nJulian = (int)(fYearDays + (long double)(double)fMonthDays + (long double)nDay + (long double)1720995.0);
    if ((nMonth + nYear * 0xc) * 0x1f + nDay >= 0x8fc1d) {
      int nCentury;
      nCentury = (int)(fAdjustedYear * 0.01);
      nJulian += 2 - (int)((double)nCentury * -0.25) - nCentury;
    }

    return nJulian;
}

void __fastcall GregorianCalendarFromJulian(int32_t nJulianDay, int * pYear, int * pMonth, int * pDay) {
    int nAdjustedDay = nJulianDay;
    if (nJulianDay >= 0x8fc1d) {
      int nCenturies = (int)(((double)(nJulianDay - 1867216) - 0.25) / 36524.25);
      nAdjustedDay = nJulianDay + 1 + nCenturies - (int)(0.25 * nCenturies);
    }

    int nShiftedDay = nAdjustedDay + 1524;
    int nYearCount = (int)(6680.0 + ((double)(nShiftedDay - 2439870) - 122.1) / 365.25);
    int nDaysBeforeYear = (int)(365 * nYearCount + (0.25 * nYearCount));
    int nMonthIndex = (int)((nShiftedDay - nDaysBeforeYear) / 30.6001);
    *pDay = nShiftedDay - nDaysBeforeYear - (int)(30.6001 * nMonthIndex);
    *pMonth = nMonthIndex - 1;
    if (*pMonth > 12) {
      *pMonth -= 12;
    }

    *pYear = nYearCount - 4715;
    if (*pMonth > 2) {
      --*pYear;
    }
    if (*pYear <= 0) {
      --*pYear;
    }
}

void __fastcall DeleteOldLogFiles(char * szLogPrefix) {
    _SYSTEMTIME systemTime;
    char szFilePath[4096];
    char szLogDir[4096];
    char* szFileNamePrefix = szLogPrefix;
    GetLocalTime(&systemTime);
    szLogDir[0] = '\0';
    BOOL bHaveFolder = Debug::FileToolsGetExecutableFolderPath(szLogDir, 0x1000);
    if (bHaveFolder) {
      Storm::Source::SSTR::SStrPack(szLogDir, "\\", sizeof(szLogDir));
      SafeCreateDirectoryTree(szLogDir);
    }

    uint32_t nYear = (uint32_t)systemTime.wYear;
    uint32_t nMonth = (uint32_t)systemTime.wMonth;
    uint32_t nDay = (uint32_t)systemTime.wDay;
    int32_t nTodayJulian = JulianDayNumber(nYear, nMonth, nDay);
    int nJulianDay = nTodayJulian - 5;
    for (int iCount = 0; iCount < 10; iCount++) {
      GregorianCalendarFromJulian(nJulianDay, (int*)&nYear, (int*)&nMonth, (int*)&nDay);
      Storm::Source::SSTR::SStrPrintf(szFilePath, sizeof(szFilePath), "%s%s%02d%02d%02d.txt", szLogDir, szFileNamePrefix, (int)nYear % 100, nMonth, nDay);
      DeleteFileA(szFilePath);
      nJulianDay--;
    }
}

void __stdcall LogFileStoreGameStartupInfo() {
    _SYSTEMTIME systemTime;
    char szAppPath[4096];
    char szComputerName[64];
    Src::LogManager::LogFileWriteStringToFile("------------------------------------------------------");
    GetLocalTime(&systemTime);
    Src::LogManager::LogFileWriteStringToFile("%04d-%02d-%02d %02d:%02d:%02d", (uint32_t)systemTime.wYear, (uint32_t)systemTime.wMonth, (uint32_t)systemTime.wDay, (uint32_t)systemTime.wHour, (uint32_t)systemTime.wMinute, (uint32_t)systemTime.wSecond);
    Src::LogManager::LogFileWriteStringToFile("%s running under %s (Kernel %s)", "Diablo II", "Linux", POSIX_GetSystemRelease());
    Src::LogManager::LogFileWriteStringToFile("Total Physical Memory: %.2fMB", (float)gSystemInfo.dwTotalPhysicalMemory * 9.5367431640625e-7);
    BOOL bGotName = Debug::FileToolsGetExecutableFolderPath(szAppPath, 0x1000);
    if (bGotName) {
      Src::LogManager::LogFileWriteStringToFile("Application Path: %s", szAppPath);
    }

    char* pszArg = Src::Safesock::GetLocalIp();
    Src::LogManager::LogFileWriteStringToFile("Local IP: %s", pszArg);
    DWORD nNameSize = 0x40;
    bGotName = GetComputerNameA(szComputerName, &nNameSize);
    if (!bGotName) {
      szComputerName[0] = '\0';
    }

    Src::LogManager::LogFileWriteStringToFile("Computer name: %s", szComputerName);
    Src::LogManager::LogFileWriteStringToFile("------------------------------------------------------");
    Src::LogManager::LogFileWriteStringToFile("");
}

void __fastcall FileToolsSetLogFilePathWithoutDateAndExtension2(char * szSuffix) {
    ::Fog::Src::LogManager::FileToolsSetLogFilePathWithoutDateAndExtension2(szSuffix);
}

} // namespace Fog::Source::SFile