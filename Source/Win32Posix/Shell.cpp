// Win32Posix: the shell calls (ShellExecuteA, SHGetFolderPathA, STORM_LaunchURL) and the crash path (the
// fatal-signal handler, the backtrace writer, the halt report) - Win32PosixShell.h.

#if !D2_WIN32POSIX_HEADLESS
#include <SDL3/SDL_misc.h>
#endif
#include <ctype.h>
#include <dlfcn.h>
#include <errno.h>
#if defined(__EMSCRIPTEN__)
#include <emscripten/emscripten.h>
#else
#include <execinfo.h>
#endif
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <sys/ucontext.h>
#include <sys/wait.h>
#include <unistd.h>
#include <thread>

#include "Source/Win32Posix/Win32PosixKernelPriv.h"

extern char** environ;

using namespace Win32Posix;

namespace {

constexpr intptr_t SE_ERR_FNF_VALUE = 2;
constexpr intptr_t SE_ERR_NOASSOC_VALUE = 31;
constexpr intptr_t SHELL_SUCCESS_VALUE = 33;  // ShellExecute's success is any value above 32

bool IsUrl(const char* sz) {
    const char* szColon = strchr(sz, ':');
    if (!szColon || szColon == sz) {
        return false;
    }
    for (const char* p = sz; p < szColon; ++p) {
        if (!(isalnum((unsigned char)*p) || *p == '+' || *p == '-' || *p == '.')) {
            return false;
        }
    }
    // "C:\..." is a drive, not a scheme.
    return szColon - sz > 1;
}

// Starts argv[0] in sDir (the current directory when empty) and reaps it on a thread of its
// own, so it never lingers as a zombie: ShellExecute does not wait.
bool Spawn(const std::vector<std::string>& aArgs, const std::string& sDir) {
#if defined(__EMSCRIPTEN__)
    (void)aArgs;  // a page starts no processes
    (void)sDir;
    return false;
#else
    std::vector<char*> aArgv;
    for (const std::string& s : aArgs) {
        aArgv.push_back(const_cast<char*>(s.c_str()));
    }
    aArgv.push_back(nullptr);
    posix_spawn_file_actions_t tActions;
    posix_spawn_file_actions_init(&tActions);
    if (!sDir.empty()) {
        posix_spawn_file_actions_addchdir_np(&tActions, sDir.c_str());
    }
    pid_t nPid = 0;
    int nError = posix_spawnp(&nPid, aArgv[0], &tActions, nullptr, aArgv.data(), environ);
    posix_spawn_file_actions_destroy(&tActions);
    if (nError != 0) {
        return false;
    }
    std::thread([nPid] {
        int nStatus = 0;
        while (waitpid(nPid, &nStatus, 0) < 0 && errno == EINTR) {
        }
    }).detach();
    return true;
#endif
}

}  // namespace

// ---- the shell ----

HINSTANCE ShellExecuteA(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile, LPCSTR lpParameters, LPCSTR lpDirectory,
                        INT nShowCmd) {
    (void)hwnd;
    (void)nShowCmd;
    if (lpOperation && *lpOperation && strcasecmp(lpOperation, "open") != 0) {
        return (HINSTANCE)SE_ERR_NOASSOC_VALUE;
    }
    if (!lpFile || !*lpFile) {
        return (HINSTANCE)SE_ERR_FNF_VALUE;
    }
    if (IsUrl(lpFile)) {
#if D2_WIN32POSIX_HEADLESS
        // No desktop and no browser: a headless process opens no URL.
        return (HINSTANCE)SE_ERR_NOASSOC_VALUE;
#else
        return (HINSTANCE)(SDL_OpenURL(lpFile) ? SHELL_SUCCESS_VALUE : SE_ERR_NOASSOC_VALUE);
#endif
    }
    std::string sDir = lpDirectory && *lpDirectory ? Path_ToPosix(lpDirectory) : std::string();
    std::string sPath = Path_ToPosix(lpFile);
    struct stat tStat;
    if (stat(sPath.c_str(), &tStat) != 0) {
        return (HINSTANCE)SE_ERR_FNF_VALUE;
    }
    std::vector<std::string> aArgs;
    if (S_ISREG(tStat.st_mode) && access(sPath.c_str(), X_OK) == 0) {
        aArgs.push_back(sPath);
        for (const char* p = lpParameters ? lpParameters : ""; *p;) {
            while (*p == ' ') {
                ++p;
            }
            const char* pEnd = p;
            while (*pEnd && *pEnd != ' ') {
                ++pEnd;
            }
            if (pEnd != p) {
                aArgs.emplace_back(p, pEnd);
            }
            p = pEnd;
        }
    } else {
        aArgs = {"xdg-open", sPath};
    }
    return (HINSTANCE)(Spawn(aArgs, sDir) ? SHELL_SUCCESS_VALUE : SE_ERR_NOASSOC_VALUE);
}

int STORM_LaunchURL(char* szURL) {
#if D2_WIN32POSIX_HEADLESS
    (void)szURL;
    return 0;
#else
    // A Battle.net server names the ad's address: in a browser a "javascript:" one would run in the
    // page's own origin, and elsewhere a file or another program's scheme would be opened.
    return szURL && (!strncasecmp(szURL, "http://", 7) || !strncasecmp(szURL, "https://", 8)) && SDL_OpenURL(szURL);
#endif
}

HRESULT SHGetFolderPathA(HWND hwnd, int nFolder, HANDLE hToken, DWORD dwFlags, LPSTR pszPath) {
    (void)hwnd;
    (void)hToken;
    (void)dwFlags;
    constexpr HRESULT E_FAIL_VALUE = (HRESULT)0x80004005u;
    std::string sDir;
    switch (nFolder & 0xff) {  // the high bits are CSIDL_FLAG_CREATE and its kin
        case 0x1a:             // CSIDL_APPDATA
        case 0x1c:             // CSIDL_LOCAL_APPDATA
        case 0x23:             // CSIDL_COMMON_APPDATA
            sDir = AppSupportDir();
            break;
        case 0x05:  // CSIDL_PERSONAL
            sDir = HomeDir() + "/Documents";
            break;
        default:
            if (pszPath) {
                *pszPath = '\0';
            }
            return E_FAIL_VALUE;
    }
    mkdir(sDir.c_str(), 0755);
    std::string sWin = Path_ToWindows(sDir);
    if (!pszPath || sWin.size() >= MAX_PATH) {
        return E_FAIL_VALUE;
    }
    memcpy(pszPath, sWin.c_str(), sWin.size() + 1);
    return 0;
}

// ---- the crash path ----

namespace {

POSIX_CRASHPROC g_pfnCrash = nullptr;
std::atomic<int> g_nCrashing{0};
alignas(16) char g_aAltStack[256 * 1024];

void WriteToStderr(void* pContext, const char* szLine) {
    (void)pContext;
    fprintf(stderr, "  %s\n", szLine);
}

// The faulting instruction's address, from the signal's machine context.
void* FaultPc(void* pContext) {
#if defined(__linux__) && defined(__aarch64__)
    return pContext ? (void*)((ucontext_t*)pContext)->uc_mcontext.pc : nullptr;
#elif defined(__linux__) && defined(__x86_64__)
    return pContext ? (void*)((ucontext_t*)pContext)->uc_mcontext.gregs[REG_RIP] : nullptr;
#else
    (void)pContext;
    return nullptr;
#endif
}

void WriteFaultContext(void* pContext) {
    (void)pContext;
}

void OnFatalSignal(int nSignal, siginfo_t* pInfo, void* pContext) {
    // One report: a second fault (in the handler, or on another thread) takes the default
    // action, which SA_RESETHAND has put back.
    if (g_nCrashing.exchange(1) == 0) {
        // The signal, the address and the faulting instruction go to stderr first, with the
        // stack, so a report survives a game handler that faults or blocks in turn.
        fprintf(stderr, "[CRASH] signal %d, address %p, pc %p\n", nSignal, pInfo ? pInfo->si_addr : nullptr,
                FaultPc(pContext));
        POSIX_WriteBacktrace(WriteToStderr, nullptr, 0);
        WriteFaultContext(pContext);
        fflush(stderr);
        if (g_pfnCrash) {
            g_pfnCrash(nSignal, pInfo ? pInfo->si_addr : nullptr);
        }
    }
    signal(nSignal, SIG_DFL);
    raise(nSignal);
}

}  // namespace

float POSIX_GetSystemVersion(void) {
    // Linux: the kernel's release ("6.8.0-45-generic").
    struct utsname tName;
    if (uname(&tName) != 0) {
        return 0.0f;
    }
    const char* szVersion = tName.release;
    int nMajor = 0, nMinor = 0;
    sscanf(szVersion, "%d.%d", &nMajor, &nMinor);
    return (float)nMajor + (float)nMinor / (nMinor >= 10 ? 100.0f : 10.0f);
}

const char* POSIX_GetSystemRelease(void) {
    static char s_szRelease[sizeof(((struct utsname*)nullptr)->release)] = "";
    if (!s_szRelease[0]) {
        struct utsname tName;
        snprintf(s_szRelease, sizeof(s_szRelease), "%s", uname(&tName) == 0 ? tName.release : "unknown");
    }
    return s_szRelease;
}

void POSIX_SetCrashHandler(POSIX_CRASHPROC pfnCrash) {
    g_pfnCrash = pfnCrash;
    // The handler runs on an alternate stack, so a stack overflow on this thread is reported
    // too. Other threads fault on their own stacks.
    stack_t tStack;
    memset(&tStack, 0, sizeof(tStack));
    tStack.ss_sp = g_aAltStack;
    tStack.ss_size = sizeof(g_aAltStack);
    sigaltstack(&tStack, nullptr);
    struct sigaction tAction;
    memset(&tAction, 0, sizeof(tAction));
    tAction.sa_sigaction = OnFatalSignal;
    tAction.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_RESETHAND;
    sigemptyset(&tAction.sa_mask);
    for (int nSignal : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) {
        sigaction(nSignal, &tAction, nullptr);
    }
}

void POSIX_WriteBacktrace(POSIX_LINEPROC pfnLine, void* pContext, int nSkipFrames) {
#if defined(__EMSCRIPTEN__)
    // The browser's own stack text, one frame a line; the first is this function.
    char szStack[8192];
    emscripten_get_callstack(EM_LOG_C_STACK, szStack, sizeof(szStack));
    int nFrame = 0;
    for (char* pLine = szStack; *pLine; ++nFrame) {
        char* pEnd = strchr(pLine, '\n');
        if (pEnd) {
            *pEnd = 0;
        }
        if (nFrame > (nSkipFrames > 0 ? nSkipFrames : 0)) {
            pfnLine(pContext, pLine);
        }
        if (!pEnd) {
            break;
        }
        pLine = pEnd + 1;
    }
    return;
#else
    void* aFrames[64];
    int nFrames = backtrace(aFrames, (int)(sizeof(aFrames) / sizeof(aFrames[0])));
    char** pszSymbols = backtrace_symbols(aFrames, nFrames);
    // Frame 0 is this function.
    for (int i = 1 + (nSkipFrames > 0 ? nSkipFrames : 0); i < nFrames; ++i) {
        char szFallback[32];
        if (!pszSymbols) {
            snprintf(szFallback, sizeof(szFallback), "%p", aFrames[i]);
        }
        pfnLine(pContext, pszSymbols ? pszSymbols[i] : szFallback);
    }
    free(pszSymbols);
#endif
}

// Crash.txt follows from the error handler.
extern "C" void D2CRASH_ReportHalt(int nLine, void * nAddress) {
    fprintf(stderr, "[HALT] line %d, call site %p\n", nLine, nAddress);
    POSIX_WriteBacktrace(WriteToStderr, nullptr, 1);
    fflush(stderr);
}

