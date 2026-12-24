#include "Source/D2Common/Logging/Logging.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Logging {

// Opens the log file for writing, in text mode.
static inline FILE * LoggingOpenFile(char * szLogFileName) {
    return fopen(szLogFileName, "wt");
}

// Closes the log file.
static inline void CloseFile(FILE * pFile) {
    fclose(pFile);
}

static void __fastcall StoreLogging(FILE * pFile, uint32_t nThreadId, uint32_t nLogLevel, uint32_t nComponent, uint32_t nSubsystem, char * szContext, uint32_t nSequence, char * szFormat, va_list pArgs) {
    SYSTEMTIME sLocalTime;
    char szLogLineBuf[500];
    char* pszWrite;
    int nRemaining;
    int nLen;

    if (bLOGFILE_ENABLED) {
      GetLocalTime(&sLocalTime);
      nLen = Storm::Source::SSTR::SStrPrintf(szLogLineBuf, sizeof(szLogLineBuf), "%02u:%02u:%02u.%03u\t", (uint32_t)sLocalTime.wHour, (uint32_t)sLocalTime.wMinute, (uint32_t)sLocalTime.wSecond, (uint32_t)sLocalTime.wMilliseconds);
      pszWrite = szLogLineBuf + nLen;
      nRemaining = 500 - nLen;
      nLen = Storm::Source::SSTR::SStrPrintf(pszWrite, nRemaining, "%01lu\t%01lu\t%01lu\t%02lu\t%.50s\t%.5lu\t", (unsigned long)nThreadId, (unsigned long)nLogLevel, (unsigned long)nComponent, (unsigned long)nSubsystem, szContext, (unsigned long)nSequence);
      pszWrite += nLen;
      nRemaining -= nLen;
      nLen = Storm::Source::SSTR::SStrVPrintf(pszWrite, nRemaining, szFormat, pArgs);
      strcat(pszWrite + nLen, "\n");
      fwrite(szLogLineBuf, strlen(szLogLineBuf), 1, pFile);
      fflush(pFile);
    }
}

void LogLine(int32_t nGame, int32_t nFrame, int32_t nClient, int32_t nLogType, char * szFilename, int32_t nLine, char * szFormatString, ...) {
    va_list __va;
    va_start(__va, szFormatString);
    if (!pLOGFILE) {
      return;
    }

    EnterCriticalSection(&gLoggingCritSect);
    StoreLogging(pLOGFILE, nGame, nFrame, nClient, nLogType, szFilename, nLine, szFormatString, __va);
    LeaveCriticalSection(&gLoggingCritSect);
}

int32_t __fastcall OpenLogFile(char * szLogFileName) {
    if (pLOGFILE) {
      return 1;
    }

    pLOGFILE = LoggingOpenFile(szLogFileName);
    if (!pLOGFILE) {
      return 0;
    }

    InitializeCriticalSection(&gLoggingCritSect);
    LogLine(1, 8, 2, 0x80000, ".\\Logging\\Logging.cpp", 0xf9, "Log Started");
    return 1;
}

void __stdcall CloseLogging() {
    if (!pLOGFILE) {
      return;
    }

    CloseFile(pLOGFILE);
    DeleteCriticalSection(&gLoggingCritSect);
    pLOGFILE = 0;
}

} // namespace D2Common::Logging