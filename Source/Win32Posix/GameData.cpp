// Win32Posix: finding the game data (Win32PosixShell.h, POSIX_LocateGameData). The page mounts the
// player's archives before the game starts, and the folder is the game's InstallPath.

#include <stdio.h>

#include "Source/Win32Posix/Win32PosixKernelPriv.h"

using namespace Win32Posix;

int POSIX_LocateGameData(void) {
    if (!HasGameData(MpqDir())) {
        fprintf(stderr, "Win32Posix: no d2data.mpq in %s\n", MpqDir().c_str());
        return 0;
    }
    if (!InstallPath_Record()) {
        fprintf(stderr, "Win32Posix: could not keep InstallPath in the registry\n");
    }
    return 1;
}
