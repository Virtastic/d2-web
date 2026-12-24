// A hash of the game's state at each server tick, to show that two runs did the same: with
// D2_STATE_HASH=<file>, one line a tick. The units of the server's game and of the client, each
// with its seed, mode, position and animation frame, and the game's seeds.
//
// D2_STATE_CLICKS="tick:x:y;..." clicks at those server ticks, so that two runs take their input
// at the same point in the game whatever the clock did.

#include "Source/D2Client/Game/SmoothFrames.h"

#include <stdio.h>
#include <stdlib.h>

#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Headers/D2UnitAccess.h"

extern void (*gpfnServerTickHook)(SGAMEDATA* pGame);

namespace D2Client::GAME::SmoothFrames {
namespace {

struct Hash {
    uint64_t n = 0xcbf29ce484222325ull;
    int nUnits = 0;
    void Add(const void* pData, size_t nBytes) {
        const uint8_t* p = (const uint8_t*)pData;
        for (size_t i = 0; i < nBytes; i++) {
            n = (n ^ p[i]) * 0x100000001b3ull;
        }
    }
    template <class T>
    void Add(const T& tValue) {
        T tCopy = tValue;
        Add(&tCopy, sizeof(tCopy));
    }
};

void AddTable(Hash& tHash, D2UnitStrc* (*pTable)[128], int nTypes) {
    for (int nType = 0; nType < nTypes; nType++) {
        for (int nBucket = 0; nBucket < 128; nBucket++) {
            for (D2UnitStrc* pUnit = pTable[nType][nBucket]; pUnit; pUnit = pUnit->pListNext) {
                tHash.nUnits++;
                tHash.Add(pUnit->eUnitType);
                tHash.Add(pUnit->nUnitGUID);
                tHash.Add(pUnit->nClassId);
                tHash.Add(pUnit->eAnimMode);
                tHash.Add(pUnit->sSeed);
                tHash.Add(pUnit->nSeqFrame);
                tHash.Add(pUnit->nGfxCurrentFrame);
                if (pUnit->pPath.pStaticPath) {
                    tHash.Add(D2Common::Units::GetScreenX(pUnit));
                    tHash.Add(D2Common::Units::GetScreenY(pUnit));
                }
            }
        }
    }
}

struct Click {
    int nTick, nX, nY;
};

// A button goes down at its tick and up two ticks on.
void SendClicks(int nTick) {
    const char* sz = getenv("D2_STATE_CLICKS");
    Click tClick;
    int nRead = 0;
    while (sz && sscanf(sz, "%d:%d:%d%n", &tClick.nTick, &tClick.nX, &tClick.nY, &nRead) == 3) {
        HWND hWnd = D2gfx::D2GFX::GetHwnd();
        LPARAM lPos = MAKELPARAM(tClick.nX, tClick.nY);
        if (nTick == tClick.nTick) {
            PostMessageA(hWnd, WM_MOUSEMOVE, 0, lPos);
            PostMessageA(hWnd, 0x0201, 1, lPos);  // WM_LBUTTONDOWN, MK_LBUTTON
        } else if (nTick == tClick.nTick + 2) {
            PostMessageA(hWnd, 0x0202, 0, lPos);  // WM_LBUTTONUP
        }
        sz += nRead;
        sz += *sz == ';';
    }
}

FILE* s_pFile;

void LogState(SGAMEDATA* pGame) {
    Hash tServer, tClient;
    AddTable(tServer, pGame->pUnitList, 5);
    AddTable(tClient, UNIT::CUnit::ClientSideUnitHashTables, 6);
    fprintf(s_pFile,"%d seed %08x:%08x %08x:%08x server %d %016llx client %d %016llx\n", pGame->dwGameFrame,
            (unsigned)pGame->pInitSeed.nSeedHigh, (unsigned)pGame->pInitSeed.nSeedLow,
            (unsigned)pGame->pGameSeed.nSeedHigh, (unsigned)pGame->pGameSeed.nSeedLow, tServer.nUnits,
            (unsigned long long)tServer.n, tClient.nUnits, (unsigned long long)tClient.n);
    fflush(s_pFile);
    SendClicks(pGame->dwGameFrame);
}

// The server's tick calls this when the log is asked for (Server.cpp).
const bool s_bHooked = [] {
    const char* szFile = getenv("D2_STATE_HASH");
    if (szFile && *szFile && (s_pFile = fopen(szFile, "w"))) {
        gpfnServerTickHook = &LogState;
    }
    return true;
}();

}  // namespace

}  // namespace D2Client::GAME::SmoothFrames

