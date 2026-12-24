// The crash report file Fog's error manager writes Crash.txt through: open makes
// <temp>/Blizzard Error/<YYYY-MM-DD HH.MM.SS>/ and opens the named file in it, printf writes
// to it, add_attachment records a path (copying the file into the report directory first when
// asked), close and the destructor close it. IsDebuggerPresent asks the kernel layer. Fog's crash
// path (ErrorManager.cpp, CrashFillupCrashTxt) names the report in the log.
//
// The report's paths are POSIX paths; an attachment's path arrives Windows-spelled, as the
// game spells every path, and is mapped by the kernel layer.

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "Source/Win32Posix/Win32PosixKernelPriv.h"

#include "3rdparty/crashy/include/crashy/crashy.h"
#include "3rdparty/crashy/src/Utils.h"
#include "3rdparty/crashy/crashy.globals.h"

namespace {

// The report directory's parent: the temporary directory's "Blizzard Error".
std::string ReportRoot() {
    const char* szTmp = getenv("TMPDIR");
    std::string s = szTmp && *szTmp ? szTmp : "/tmp";
    while (s.size() > 1 && s.back() == '/') {
        s.pop_back();
    }
    return s + "/Blizzard Error";
}

bool MakeDirs(const std::string& sPath) {
    for (size_t i = 1; i <= sPath.size(); ++i) {
        if (i == sPath.size() || sPath[i] == '/') {
            if (mkdir(sPath.substr(0, i).c_str(), 0755) != 0 && errno != EEXIST) {
                return false;
            }
        }
    }
    return true;
}

bool CopyFileBytes(const char* szFrom, const char* szTo) {
    int nIn = open(szFrom, O_RDONLY);
    if (nIn < 0) {
        return false;
    }
    int nOut = open(szTo, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (nOut < 0) {
        close(nIn);
        return false;
    }
    char aBuffer[16384];
    ssize_t nRead;
    bool bOk = true;
    while ((nRead = read(nIn, aBuffer, sizeof(aBuffer))) > 0) {
        if (write(nOut, aBuffer, (size_t)nRead) != nRead) {
            bOk = false;
            break;
        }
    }
    close(nIn);
    close(nOut);
    return bOk && nRead == 0;
}

// Copies s into a report path slot, as crashy's bounded copies do: false when it does not fit.
bool StorePath(char* pSlot, size_t nSlotSize, const std::string& s) {
    if (s.size() + 1 > nSlotSize) {
        return false;
    }
    memcpy(pSlot, s.c_str(), s.size() + 1);
    return true;
}

}  // namespace

namespace Fog::_3rdparty::crashy {

Report::Report() {
    pFile = nullptr;
    nAttachmentCount = 0;
    szReportDir[0] = '\0';
    szFilePath[0] = '\0';
}

Report::~Report() {
    if (pFile) {
        fclose(pFile);
        pFile = nullptr;
    }
}

bool Report::open(char* szFileName) {
    time_t tNow = ::time(nullptr);
    struct tm tLocal;
    localtime_r(&tNow, &tLocal);
    char szStamp[32];
    strftime(szStamp, sizeof(szStamp), "%Y-%m-%d %H.%M.%S", &tLocal);
    std::string sDir = ReportRoot() + "/" + szStamp;
    if (!MakeDirs(sDir) || !StorePath(szReportDir, sizeof(szReportDir), sDir) ||
        !StorePath(szFilePath, sizeof(szFilePath), sDir + "/" + szFileName)) {
        return false;
    }
    pFile = fopen(szFilePath, "w");
    return pFile != nullptr;
}

int8_t Report::close() {
    if (pFile) {
        fclose(pFile);
        pFile = nullptr;
    }
    return 1;
}

bool Report::is_open() {
    return pFile != nullptr;
}

int8_t Report::add_attachment(char* szPath, int8_t bCopyToReportDir) {
    const int nSlots = (int)(sizeof(aszAttachmentPaths) / sizeof(aszAttachmentPaths[0]));
    if (nAttachmentCount >= nSlots || !szPath) {
        return 0;
    }
    std::string sPath = Win32Posix::Path_ToPosix(szPath);
    if (bCopyToReportDir && szReportDir[0]) {
        size_t nSlash = sPath.find_last_of('/');
        std::string sCopy = std::string(szReportDir) + "/" +
                            (nSlash == std::string::npos ? sPath : sPath.substr(nSlash + 1));
        if (!CopyFileBytes(sPath.c_str(), sCopy.c_str())) {
            return 0;
        }
        sPath = sCopy;
    }
    if (!StorePath(aszAttachmentPaths[nAttachmentCount], sizeof(aszAttachmentPaths[0]), sPath)) {
        return 0;
    }
    nAttachmentCount++;
    return 1;
}

int32_t Report::printf(char* szFormat, ...) {
    if (!pFile) {
        return 0;
    }
    va_list tArgs;
    va_start(tArgs, szFormat);
    int nWritten = vfprintf(pFile, szFormat, tArgs);
    va_end(tArgs);
    return nWritten;
}

// The thread the crash path treats as the main one (Fog/Debug.cpp), set by the last of the
// game's static initialisers (OpenD2/d2_static_init.cpp).
uint32_t dwCurrentThreadId = 0;

void __stdcall StaticInitS_mainThread() {
    dwCurrentThreadId = ::GetCurrentThreadId();
}

uint32_t __stdcall IsDebuggerPresent() {
    return ::IsDebuggerPresent() ? 1 : 0;
}

}  // namespace Fog::_3rdparty::crashy

