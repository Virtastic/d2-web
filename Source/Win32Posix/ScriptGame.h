// Win32Posix: the scripted run's state-aware verbs (ScriptGame.cpp), used by UserScript.cpp.
// Plain types only: UserScript.cpp reads the host headers, ScriptGame.cpp the game's.
#pragma once

#include <stdint.h>

namespace Win32PosixScript {

enum Status {
    kUnknown,  // not one of the game verbs
    kRunning,
    kDone,
    kFailed,
};

// The only way the verbs act: the same input a player gives.
struct Input {
    void (*pfnMove)(int nX, int nY);
    void (*pfnButton)(int nX, int nY, bool bRight, bool bDown);
    void (*pfnKey)(const char* szName, bool bPress, bool bRelease);
};

// One turn of a verb; bFirst on the first. Called again while it answers kRunning.
Status GameStep(const char* szVerb, const char* szArgs, const Input& tInput, bool bFirst, uint64_t nNowMs);

// The level the player stands in, 0 outside a game. Only read, for what the page fetches ahead.
int PlayerArea();

}  // namespace Win32PosixScript
