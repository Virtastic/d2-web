// Win32Posix: the scripted run - input and screenshots from a file, for a run with nobody at the keyboard (a test).
//
// One step a line, at a time in milliseconds since the first message pump; '#' starts a comment.
//   <ms> move <x> <y>           the mouse to a point of the main window's client area
//   <ms> click <x> <y> [right]  move there, then press and release the button
//   <ms> down <x> <y> [right]   move there and press the button (held: walking, a drag)
//   <ms> up <x> <y> [right]     move there and release it
//                               "panel" after the numbers of move, click, down or up: x,y is a
//                               place of the in-game 800x600 screen, which a wider view (WideScreen.h)
//                               keeps in its middle (and a higher one, its bar at the bottom). The
//                               menus before a game are 800x600: no "panel".
//                               "redge" instead: a place by the right edge of that screen, as the
//                               right button's skill and its list, which stay by the right edge.
//                               The left ones stay where they are and take neither word.
//   <ms> type <text>            the text as typed, through SDL text input (WM_CHAR)
//   <ms> key <name>             press and release a key, by its SDL name ("Return", "Escape", "A")
//   <ms> keydown <name>         press a key and keep it down ("Left Shift" to attack in place)
//   <ms> keyup <name>           release it
//   <ms> shot <path>            save the next presented frame as a BMP (the renderer's side:
//                               Win32Posix_TakeShotRequest)
//   <ms> focus lost|gained      the window loses or regains the keyboard focus, as switching
//                               to another application and back does
//   <ms> size <w> <h>           resize the window to w x h points, as dragging its edge does
//   <ms> wclick <x> <y> [right] click at a point of the window in points, as the OS reports a
//                               real click: it goes through the window-to-client mapping
//   <ms> quit                   ask the main window to close
//   <ms> exit <code>            call exit(code) on the main thread, as the game's fatal paths do
// The file is read again while the game runs: a line appended later as `+<ms> <verb> ...` runs
// that long after it is read, so a run can be driven step by step (append, wait for the shot,
// look, append). At most kMaxSteps steps are kept. The input goes through the same translation
// as SDL's own events, so it reaches the game as the window messages a person's would.
// The verbs that wait on the game's state (waitfor, npc, travel, kill, ...) are ScriptGame.cpp's.

#include "Source/Win32Posix/ScriptGame.h"
#include "Source/Win32Posix/UserInternal.h"
#include "Source/Win32Posix/WideScreen.h"
#include "Source/Win32Posix/Win32PosixLockstep.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The servers take this file without the client, and so without ScriptGame.cpp.
__attribute__((weak)) Win32PosixScript::Status Win32PosixScript::GameStep(const char*, const char*, const Input&, bool, uint64_t) {
    return kFailed;
}

namespace Win32Posix {

namespace {

// The C++ library's containers are not used here: they read <sys/types.h>, whose u_long and
// fd_set are not the Win32 surface's (UserInternal.h).
constexpr size_t kMaxSteps = 2048;
constexpr uint64_t kRereadMs = 200;
constexpr uint64_t kLateMs = 250;  // a step this late moves those after it

struct Step {
    uint64_t nAtMs;
    char szVerb[16];
    char szArg[512];  // the path or key name
    int nX, nY;
    bool bRight;
    int nShifts;  // of WideScreen_PanelShift: 1 for "panel", 2 for "redge"
};

struct Script {
    bool bLoaded;
    Step aSteps[kMaxSteps];
    size_t nSteps;
    size_t nNext;
    uint64_t nStartMs;
    bool bVerbRunning;     // a game verb holds the script
    char szShotPath[512];  // asked for, not yet taken
    char szPath[1024];     // the script, read again for appended steps
    long nReadOffset;      // the file offset read up to (whole lines only)
    uint64_t nLastReadMs;
};

Script& S() {
    static Script tScript;
    return tScript;
}

// Reads the whole lines from the read offset on; `+<ms>` times are taken from nNowMs.
void ReadSteps(Script& s, uint64_t nNowMs) {
    FILE* pFile = fopen(s.szPath, "r");
    if (!pFile) {
        return;
    }
    if (fseek(pFile, s.nReadOffset, SEEK_SET) != 0) {
        fclose(pFile);
        return;
    }
    char szLine[1024];
    while (fgets(szLine, sizeof(szLine), pFile)) {
        size_t nLineLen = strlen(szLine);
        if (nLineLen == 0 || szLine[nLineLen - 1] != '\n') {
            break;  // a line still being written: read it next time
        }
        s.nReadOffset += (long)nLineLen;
        char* pHash = strchr(szLine, '#');
        if (pHash) {
            *pHash = '\0';
        }
        const char* pText = szLine;
        while (*pText == ' ' || *pText == '\t') {
            pText++;
        }
        bool bRelative = *pText == '+';
        if (bRelative) {
            pText++;
        }
        unsigned long long nAt;
        char szVerb[32], szRest[960] = "";
        int nRead = sscanf(pText, "%llu %15s %959[^\n]", &nAt, szVerb, szRest);
        if (nRead < 2 || s.nSteps == kMaxSteps) {
            continue;
        }
        Step& t = s.aSteps[s.nSteps++];
        memset(&t, 0, sizeof(t));
        t.nAtMs = bRelative ? nNowMs + nAt : nAt;
        snprintf(t.szVerb, sizeof(t.szVerb), "%s", szVerb);
        if (!strcmp(t.szVerb, "move") || !strcmp(t.szVerb, "click") || !strcmp(t.szVerb, "down") ||
            !strcmp(t.szVerb, "up") || !strcmp(t.szVerb, "size") || !strcmp(t.szVerb, "wclick")) {
            char aszWord[2][16] = {"", ""};
            sscanf(szRest, "%d %d %15s %15s", &t.nX, &t.nY, aszWord[0], aszWord[1]);
            for (const char* szWord : aszWord) {
                t.bRight = t.bRight || !strcmp(szWord, "right");
                t.nShifts = !strcmp(szWord, "panel") ? 1 : !strcmp(szWord, "redge") ? 2 : t.nShifts;
            }
        } else {
            snprintf(t.szArg, sizeof(t.szArg), "%s", szRest);
            size_t nLen = strlen(t.szArg);
            while (nLen && (t.szArg[nLen - 1] == ' ' || t.szArg[nLen - 1] == '\r')) {
                t.szArg[--nLen] = '\0';
            }
        }
    }
    fclose(pFile);
}

void Load(Script& s) {
    s.bLoaded = true;
    const char* szPath = getenv("D2_POSIX_SCRIPT");
    if (!szPath || !*szPath) {
        return;
    }
    snprintf(s.szPath, sizeof(s.szPath), "%s", szPath);
    FILE* pFile = fopen(szPath, "r");
    if (!pFile) {
        fprintf(stderr, "Win32Posix: script %s: cannot open\n", szPath);
        s.szPath[0] = '\0';
        return;
    }
    fclose(pFile);
    s.nStartMs = Lockstep::Ticks(SDL_GetTicks());
    ReadSteps(s, 0);
    fprintf(stderr, "Win32Posix: script %s: %zu steps\n", szPath, s.nSteps);
}

void Mouse(Wnd* pWnd, const Step& t, bool bButton, bool bDown, bool bWindowPoints = false) {
    float fX = (float)t.nX, fY = (float)t.nY;
    if (!bWindowPoints) {
        ClientToSdl(pWnd, t.nX, t.nY, &fX, &fY);
    }
    SDL_Event tEvent;
    SDL_zero(tEvent);
    if (!bButton) {
        tEvent.type = SDL_EVENT_MOUSE_MOTION;
        tEvent.motion.windowID = pWnd->nSdlId;
        tEvent.motion.x = fX;
        tEvent.motion.y = fY;
    } else {
        tEvent.type = bDown ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
        tEvent.button.windowID = pWnd->nSdlId;
        tEvent.button.button = t.bRight ? SDL_BUTTON_RIGHT : SDL_BUTTON_LEFT;
        tEvent.button.down = bDown;
        tEvent.button.clicks = 1;
        tEvent.button.x = fX;
        tEvent.button.y = fY;
    }
    TranslateSdlEvent(tEvent);
}

void Text(Wnd* pWnd, const Step& t) {
    SDL_Event tEvent;
    SDL_zero(tEvent);
    tEvent.type = SDL_EVENT_TEXT_INPUT;
    tEvent.text.windowID = pWnd->nSdlId;
    tEvent.text.text = t.szArg;
    TranslateSdlEvent(tEvent);
}

void Key(Wnd* pWnd, const Step& t, bool bPress, bool bRelease) {
    SDL_Keycode nKey = SDL_GetKeyFromName(t.szArg);
    SDL_Scancode nScan = SDL_GetScancodeFromName(t.szArg);
    if (nKey == SDLK_UNKNOWN && nScan == SDL_SCANCODE_UNKNOWN) {
        fprintf(stderr, "Win32Posix: script: no key named \"%s\"\n", t.szArg);
        return;
    }
    for (int nPass = 0; nPass < 2; nPass++) {
        bool bDown = nPass == 0;
        if ((bDown && !bPress) || (!bDown && !bRelease)) {
            continue;
        }
        SDL_Event tEvent;
        SDL_zero(tEvent);
        tEvent.type = bDown ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        tEvent.key.windowID = pWnd->nSdlId;
        tEvent.key.key = nKey;
        tEvent.key.scancode = nScan;
        tEvent.key.down = bDown;
        TranslateSdlEvent(tEvent);
    }
}

void VerbMove(int nX, int nY) {
    Step t = {};
    t.nX = nX;
    t.nY = nY;
    if (Wnd* pWnd = WndFromHandle(MainWindow())) {
        Mouse(pWnd, t, false, false);
    }
}

void VerbButton(int nX, int nY, bool bRight, bool bDown) {
    Step t = {};
    t.nX = nX;
    t.nY = nY;
    t.bRight = bRight;
    if (Wnd* pWnd = WndFromHandle(MainWindow())) {
        Mouse(pWnd, t, true, bDown);
    }
}

void VerbKey(const char* szName, bool bPress, bool bRelease) {
    Step t = {};
    snprintf(t.szArg, sizeof(t.szArg), "%s", szName);
    if (Wnd* pWnd = WndFromHandle(MainWindow())) {
        Key(pWnd, t, bPress, bRelease);
    }
}

// Runs the game verb at the head of the script. True while the script must not go on.
bool RunVerb(Script& s, const Step& t, uint64_t nNow) {
    static const Win32PosixScript::Input tInput = {VerbMove, VerbButton, VerbKey};
    if (!s.bVerbRunning) {
        fprintf(stderr, "Win32Posix: script %llu ms: %s %s\n", (unsigned long long)nNow, t.szVerb, t.szArg);
    }
    Win32PosixScript::Status eStatus = Win32PosixScript::GameStep(t.szVerb, t.szArg, tInput, !s.bVerbRunning, nNow);
    s.bVerbRunning = eStatus == Win32PosixScript::kRunning;
    if (s.bVerbRunning) {
        return true;
    }
    // The steps after it keep their spacing from here.
    s.nStartMs += nNow - t.nAtMs;
    s.nNext++;
    if (eStatus == Win32PosixScript::kFailed) {
        fprintf(stderr, "script: FAIL %s %s\n", t.szVerb, t.szArg);
        // /shots is the browser build's folder; natively the frame goes beside the script.
#ifdef __EMSCRIPTEN__
        snprintf(s.szShotPath, sizeof(s.szShotPath), "/shots/fail.bmp");
#else
        const char* pSlash = strrchr(s.szPath, '/');
        snprintf(s.szShotPath, sizeof(s.szShotPath), "%.*sfail.bmp", pSlash ? (int)(pSlash + 1 - s.szPath) : 0, s.szPath);
#endif
        s.nNext = s.nSteps;
    }
    return true;
}

bool IsGameVerb(const char* szVerb) {
    static const char* const aVerbs[] = {"waitfor", "timeout", "state", "look", "items", "presets", "goto",
                                         "npc", "object", "travel", "kill", "clear", "pickup", "use", "end",
                                         "mark", "expect", "equip", "loot", "trade", "pick", "price", "put",
                                         "menu", "hurt", "mercfight", "corpse", "strike", "stashpage", "quick",
                                         "hover", "transmute"};
    for (const char* sz : aVerbs) {
        if (!strcmp(sz, szVerb)) {
            return true;
        }
    }
    return false;
}

}  // namespace

void RunScript() {
    Script& s = S();
    if (!s.bLoaded) {
        Load(s);
    }
    uint64_t nNow = Lockstep::Ticks(SDL_GetTicks()) - s.nStartMs;
    if (s.szPath[0] && nNow - s.nLastReadMs >= kRereadMs) {
        s.nLastReadMs = nNow;
        ReadSteps(s, nNow);
    }
    while (s.nNext < s.nSteps && (s.bVerbRunning || s.aSteps[s.nNext].nAtMs <= nNow)) {
        if (IsGameVerb(s.aSteps[s.nNext].szVerb)) {
            RunVerb(s, s.aSteps[s.nNext], nNow);
            break;  // one turn a pump
        }
        // A picture asked for is taken before the script goes on, or the next would replace it.
        if (s.szShotPath[0]) {
            break;
        }
        Step t = s.aSteps[s.nNext++];
        // The size now, not when the script was read: it follows the window. In a higher view the
        // bar at the bottom (the last 47 lines of 600) stays at the bottom, the rest in the middle.
        t.nX += t.nShifts * WideScreen_PanelShift();
        if (t.nShifts) {
            t.nY += t.nShifts == 2 || t.nY >= 553 ? WideScreen_BottomShift() : WideScreen_PanelShiftY();
        }
        // After a stall the steps keep their spacing, rather than all happen in one frame.
        if (uint64_t nLate = nNow - t.nAtMs; nLate > kLateMs) {
            s.nStartMs += nLate;
            nNow -= nLate;
        }
        Wnd* pWnd = WndFromHandle(MainWindow());
        fprintf(stderr, "Win32Posix: script %llu ms: %s %s\n", (unsigned long long)nNow, t.szVerb, t.szArg);
        if (!strcmp(t.szVerb, "shot")) {
            snprintf(s.szShotPath, sizeof(s.szShotPath), "%s", t.szArg);
        } else if (!strcmp(t.szVerb, "quit")) {
            SDL_Event tEvent;
            SDL_zero(tEvent);
            tEvent.type = SDL_EVENT_QUIT;
            TranslateSdlEvent(tEvent);
        } else if (!strcmp(t.szVerb, "exit")) {
            // The game's fatal path: exit() from the main thread while its other threads run.
            exit(atoi(t.szArg));
        } else if (!pWnd) {
            fprintf(stderr, "Win32Posix: script: no main window yet\n");
        } else if (!strcmp(t.szVerb, "move")) {
            Mouse(pWnd, t, false, false);
        } else if (!strcmp(t.szVerb, "click")) {
            Mouse(pWnd, t, false, false);
            Mouse(pWnd, t, true, true);
            Mouse(pWnd, t, true, false);
        } else if (!strcmp(t.szVerb, "wclick")) {
            int nCx, nCy, nW = 0, nH = 0;
            SdlToClient(pWnd, (float)t.nX, (float)t.nY, &nCx, &nCy);
            if (pWnd->pSdlWindow) {
                SDL_GetWindowSize(pWnd->pSdlWindow, &nW, &nH);
            }
            fprintf(stderr, "Win32Posix: script: wclick %d,%d of %dx%d lands at client %d,%d\n", t.nX, t.nY, nW, nH,
                    nCx, nCy);
            Mouse(pWnd, t, false, false, true);
            Mouse(pWnd, t, true, true, true);
            Mouse(pWnd, t, true, false, true);
        } else if (!strcmp(t.szVerb, "size")) {
            // SDL reports the new size as SDL_EVENT_WINDOW_RESIZED, as after a drag.
            if (pWnd->pSdlWindow) {
                SDL_SetWindowSize(pWnd->pSdlWindow, t.nX, t.nY);
                SDL_SyncWindow(pWnd->pSdlWindow);
            }
        } else if (!strcmp(t.szVerb, "down") || !strcmp(t.szVerb, "up")) {
            Mouse(pWnd, t, false, false);
            Mouse(pWnd, t, true, t.szVerb[0] == 'd');
        } else if (!strcmp(t.szVerb, "type")) {
            Text(pWnd, t);
        } else if (!strcmp(t.szVerb, "key")) {
            Key(pWnd, t, true, true);
        } else if (!strcmp(t.szVerb, "keydown")) {
            Key(pWnd, t, true, false);
        } else if (!strcmp(t.szVerb, "keyup")) {
            Key(pWnd, t, false, true);
        } else if (!strcmp(t.szVerb, "focus")) {
            SDL_Event tEvent;
            SDL_zero(tEvent);
            tEvent.type = strcmp(t.szArg, "lost") ? SDL_EVENT_WINDOW_FOCUS_GAINED : SDL_EVENT_WINDOW_FOCUS_LOST;
            tEvent.window.windowID = pWnd->nSdlId;
            TranslateSdlEvent(tEvent);
        }
    }
}

}  // namespace Win32Posix

using namespace Win32Posix;

bool Win32Posix_ShotWaiting() { return S().szShotPath[0] != '\0'; }

bool Win32Posix_TakeShotRequest(char* szPath, size_t nSize) {
    Script& s = S();
    if (!s.szShotPath[0] || nSize == 0) {
        return false;
    }
    snprintf(szPath, nSize, "%s", s.szShotPath);
    s.szShotPath[0] = '\0';
    return true;
}

