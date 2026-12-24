#include "Source/Bnclient/Bnet.h"
#include "Source/Bnclient/BnclientRoot.h"
#include "Source/Storm/Storm.h"
#include "Source/Bnclient/Bnclient.globals.h"
#include "Source/D2Headers/d2_platform.h"

static _RTL_CRITICAL_SECTION gBnetLogCritSect = {};

namespace Bnclient::Bnet {

int LogIndent(int32_t nIndentAction, int32_t nDelta) {
    int nResult = 0;
    EnterCriticalSection(&gBnetLogCritSect);
    if (nIndentAction == 1) {
      if (!(gbBnetLogInitialized & 1)) {
        gbBnetLogInitialized |= 1;
        Storm::Source::SLog::SLogCreate("BnetLog.txt", 0, &gnBnetLogFileHandle);
        atexit(StaticFiniGnBnetLogFileHandle);
      }

      Storm::Source::SLog::SLogClose(gnBnetLogFileHandle);
      if (!(gbBnetLogInitialized & 1)) {
        gbBnetLogInitialized |= 1;
        Storm::Source::SLog::SLogCreate("BnetLog.txt", 0, &gnBnetLogFileHandle);
        atexit(StaticFiniGnBnetLogFileHandle);
      }

      Storm::Source::SLog::SLogCreate("BnetLog.txt", 0, &gnBnetLogFileHandle);
      nResult = 1;
    } else if (nIndentAction == 2) {
      Storm::Source::SLog::SLogSetIndent(*(uint32_t*)GetBnetLogFilestream(), nDelta);
    }

    LeaveCriticalSection(&gBnetLogCritSect);
    return nResult;
}

void WriteLine(char * Format, ...) {
    va_list __va;
    va_start(__va, Format);
    char szBuf[512];
    EnterCriticalSection(&gBnetLogCritSect);
    vsnprintf(szBuf, sizeof(szBuf), Format, __va);
    szBuf[0x1ff] = '\0';
    if (!(gbBnetLogInitialized & 1)) {
      gbBnetLogInitialized |= 1;
      Storm::Source::SLog::SLogCreate("BnetLog.txt", 0, &gnBnetLogFileHandle);
      atexit(StaticFiniGnBnetLogFileHandle);
    }

    Storm::Source::SLog::SLogWrite(gnBnetLogFileHandle, szBuf);
    LeaveCriticalSection(&gBnetLogCritSect);
}

void StaticInitBnetLogCriticalSection() {
    InitializeCriticalSection(&gBnetLogCritSect);
    atexit(StaticFiniBnetLogCriticalSection);
}

void StaticFiniBnetLogCriticalSection() {
    DeleteCriticalSection(&gBnetLogCritSect);
}

void StaticFiniGnBnetLogFileHandle() {
    Storm::Source::SLog::SLogClose(gnBnetLogFileHandle);
}

} // namespace Bnclient::Bnet