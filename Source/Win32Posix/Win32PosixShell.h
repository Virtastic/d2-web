// Win32Posix: what a POSIX process needs around the Win32 surface - the shell calls (opening a URL or a
// file), the process entry that stands where WinMain does, the crash path that stands where SEH and the crash
// dump do, and the taskbar. Read through Win32Posix.h.
#pragma once

// As on Windows, a value above 32 is success; SE_ERR_FNF (2) when there is no such file, SE_ERR_NOASSOC (31)
// when it could not be started. The process is not waited for.
HINSTANCE ShellExecuteA(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile, LPCSTR lpParameters, LPCSTR lpDirectory,
                        INT nShowCmd);
int STORM_LaunchURL(char* szURL);
// S_OK, or E_FAIL for any other folder; the directory is created when missing.
HRESULT SHGetFolderPathA(HWND hwnd, int nFolder, HANDLE hToken, DWORD dwFlags, LPSTR pszPath);

float POSIX_GetSystemVersion(void);
const char* POSIX_GetSystemRelease(void);

// Fog's error manager installs it (InitErrorManager).
typedef void (*POSIX_CRASHPROC)(int nSignal, void* pFaultAddress);
void POSIX_SetCrashHandler(POSIX_CRASHPROC pfnCrash);
// The calling thread's stack, one line per frame (module, address, symbol + offset, without a
// line break), innermost first after nSkipFrames of the writer's callers.
typedef void (*POSIX_LINEPROC)(void* pContext, const char* szLine);
void POSIX_WriteBacktrace(POSIX_LINEPROC pfnLine, void* pContext, int nSkipFrames);

// ---- the game data ----
// Finds the player's game data before the game starts (GameData.cpp): nonzero when the MPQ
// directory holds d2data.mpq, if need be after asking for the folder with the native folder
// picker (the choice is kept for the next launch); 0 when the player cancelled, after a message
// box saying the files of their own Diablo II install are needed.
int POSIX_LocateGameData(void);

const char* POSIX_SettingsFile(void);

// The process entry is Game/Main.cpp's main(), which hands the command line to
// PreInitApplication as WinMain does. The taskbar has no POSIX counterpart: D2gfx keeps
// empty bodies for it (D2GFX.cpp).

