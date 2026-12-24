// The state records of a lockstep run (Win32PosixLockstep.h), for comparing one session between
// two builds. Linked into the game only with OPEND2_LOCKSTEP; does nothing unless one of these
// is set:
//   D2_LOCKSTEP_RECORD=<log>    record the server's state after every frame it runs, and the
//                               packets it sent, with the Recorder
//   D2_LOCKSTEP_COMPARE=<log>   compare this run, frame by frame, with another run's log
//   D2_LOCKSTEP_REPORT=<file>   where the comparison is written
// Record 0 is the state after the first frame (the log's frame zero), record n after the nth
// further frame. Every field that differs counts: nothing is masked but what the log format
// itself leaves out (ReplayState.h), and nothing is written back into the game.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <map>
#include <string>
#include <vector>

#include "OpenD2/Replay/ReplayGame.h"
#include "OpenD2/Replay/ReplayHost.h"
#include "OpenD2/Replay/ReplaySession.h"
#include "OpenD2/Replay/ReplayTreeHost.h"

#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Net/Src/Client.h"
#include "Source/D2Net/Src/Server.h"

namespace D2Game::GAME::Server {
extern void (*gpfnLockstepGameFrame)(::SGAMEDATA * pGame);
}  // namespace D2Game::GAME::Server

namespace Replay {
namespace {

struct Cause {
    uint32_t nRecords = 0;
    uint32_t nFields = 0;
    uint32_t nFirstRecord = 0;
    int nLastRecord = -1;
};

struct Run {
    Recorder * pRecorder = nullptr;
    Player * pPlayer = nullptr;
    std::string sReport;       // the report's path
    std::string sFirsts;       // the first record of each cause, as found
    std::vector<PacketOut> aSent;                                 // since the last frame
    std::map<std::string, std::vector<uint8_t>> aSharedRecorded;   // the reference's latest values
    std::map<std::string, Cause> aCauses;
    uint32_t nRecords = 0;
    uint32_t nCompared = 0;
    uint32_t nDiffering = 0;
    uint32_t nBeyond = 0;       // records this run has and the reference has not
    uint32_t nFirstDiffering = 0;
};

Run * gpRun = nullptr;

// The whole report, rewritten after each record: a run ends by exit() or a kill, and the browser
// build runs no handler then.
void Report() {
    const Run & r = *gpRun;
    FILE * f = r.sReport.empty() ? nullptr : fopen(r.sReport.c_str(), "w");
    if (!f) {
        return;
    }
    fputs(r.sFirsts.c_str(), f);
    for (const auto & it : r.aCauses) {
        fprintf(f, "cause %s: %u records, %u fields, first record %u\n", it.first.c_str(), it.second.nRecords, it.second.nFields,
            it.second.nFirstRecord);
    }
    fprintf(f, "summary: %u records, %u compared, %u differing, %u beyond the reference", r.nRecords, r.nCompared, r.nDiffering, r.nBeyond);
    if (r.nDiffering) {
        fprintf(f, ", first differing record %u", r.nFirstDiffering);
    }
    fprintf(f, "\n");
    fclose(f);
}

// A field's path without its indices: one cause.
std::string CauseOf(const std::string & sPath) {
    std::string s;
    bool bIndex = false;
    for (char c : sPath) {
        if (c == '[') {
            bIndex = true;
            s += "[]";
        } else if (c == ']') {
            bIndex = false;
        } else if (!bIndex) {
            s += c;
        }
    }
    // A list walked link by link is one field.
    for (size_t k; (k = s.find("pNext->pNext")) != std::string::npos;) {
        s.erase(k, 7);
    }
    return s;
}

// One difference of record n: counted under its cause, written out the first time.
void Differs(Run & r, uint32_t n, uint32_t nGameFrame, const std::string & sCause, const std::string & sDetail) {
    Cause & c = r.aCauses[sCause];
    if (!c.nFields) {
        c.nFirstRecord = n;
        r.sFirsts += "first: record " + std::to_string(n) + " game frame " + std::to_string(nGameFrame) + ": " + sDetail + "\n";
    }
    c.nFields++;
    if (c.nLastRecord != (int)n) {
        c.nLastRecord = (int)n;
        c.nRecords++;
    }
}

void Count(Run & r, uint32_t n, const FrameResult & t, uint32_t nShared) {
    r.nCompared++;
    // What the replay compare would pass over is counted too: two builds of one source get no mask.
    const uint32_t nPassed = t.tState.nUnread + t.tState.nAbsent + t.tState.nStaleOther + t.tState.nStaleDangling + t.nPacketMasked;
    const bool bDiffers = t.tState.nFields || t.tState.bShape || t.nPacketMismatches || nShared || nPassed;
    if (!bDiffers) {
        return;
    }
    if (!r.nDiffering++) {
        r.nFirstDiffering = n;
    }
    for (const Mismatch & m : t.tState.aMismatches) {
        Differs(r, n, t.nGameFrame, CauseOf(m.sPath), m.sPath + " reference " + m.sRecorded + " here " + m.sLive);
    }
    if (t.tState.bShape) {
        Differs(r, n, t.nGameFrame, "shape (objects or pointers)", t.tState.sShape);
    }
    if (t.nPacketMismatches) {
        Differs(r, n, t.nGameFrame, "server packets", t.sPacketReport);
    }
    if (t.nPacketMasked) {
        Differs(r, n, t.nGameFrame, "packet bytes the schema masks", std::to_string(t.nPacketMasked) + " bytes");
    }
    if (t.tState.nUnread) {
        Differs(r, n, t.nGameFrame, "fields the schema labels unread", std::to_string(t.tState.nUnread) + " fields");
    }
    if (t.tState.nAbsent + t.tState.nStaleOther + t.tState.nStaleDangling) {
        Differs(r, n, t.nGameFrame, "absent or stale fields", std::to_string(t.tState.nAbsent) + " absent, " +
            std::to_string(t.tState.nStaleOther) + " stale at another object, " + std::to_string(t.tState.nStaleDangling) + " dangling" +
            (t.tState.sStaleOther.empty() ? "" : " (" + t.tState.sStaleOther + ")"));
    }
}

int32_t SendTap(uint8_t, int32_t nClientId, const char * pBytes, uint32_t nSize) {
    gpRun->aSent.push_back(PacketOut{(uint32_t)nClientId, std::vector<uint8_t>((const uint8_t *)pBytes, (const uint8_t *)pBytes + nSize)});
    // Single player's delivery, as SendPacketToClient does it without a hook.
    D2Net::SRC::Client::HandleIncomingBufferAndCreatePacket((char *)pBytes, nSize);
    return (int32_t)nSize;
}

uint32_t CompareShared(Run & r, uint32_t n, uint32_t nGameFrame, const SharedValues & aRecorded) {
    for (const auto & v : aRecorded) {
        r.aSharedRecorded[v.first] = v.second;
    }
    uint32_t nDiffer = 0;
    for (const SharedGlobal & g : Game::FrameGlobals()) {
        const auto it = r.aSharedRecorded.find(g.sName);
        if (it != r.aSharedRecorded.end() && it->second.size() == g.nSize && memcmp(it->second.data(), g.pAddr, g.nSize) != 0) {
            Differs(r, n, nGameFrame, "global " + g.sName, g.sName);
            nDiffer++;
        }
    }
    return nDiffer;
}

void GameFrame(::SGAMEDATA * pGame) {
    Run & r = *gpRun;
    const uint32_t nGameFrame = (uint32_t)pGame->dwGameFrame;
    const uint32_t n = r.nRecords++;
    if (n == 0) {
        D2Net::Game::Server::gpfnSendPacketHook = SendTap;
        if (r.pRecorder) {
            r.pRecorder->FrameZero(pGame, nGameFrame, Game::SharedGlobals());
        }
        if (r.pPlayer) {
            r.pPlayer->tOptions.nMaxReport = 1u << 20;
            r.pPlayer->tOptions.bPointStale = false;
            Count(r, 0, r.pPlayer->FrameZero(pGame, false), 0);
        }
        r.aSent.clear();
        Report();
        return;
    }
    if (r.pRecorder) {
        r.pRecorder->BeginFrame(nGameFrame);
        for (const PacketOut & p : r.aSent) {
            r.pRecorder->Outgoing(p.nClientId, p.aBytes);
        }
        r.pRecorder->EndFrame(pGame, nGameFrame);
    }
    if (r.pPlayer) {
        FrameInputs tInputs;
        if (r.pPlayer->NextFrame(&tInputs)) {
            const FrameResult t = r.pPlayer->EndFrame(pGame, r.aSent, false);
            Count(r, n, t, CompareShared(r, n, nGameFrame, tInputs.aShared));
        } else {
            r.nBeyond++;
        }
    }
    r.aSent.clear();
    Report();
}

const char * Env(const char * szName) {
    const char * sz = getenv(szName);
    return sz && *sz ? sz : nullptr;
}

// The first frame decides: the environment is the page's by then.
void Start(::SGAMEDATA * pGame) {
    const char * szRecord = Env("D2_LOCKSTEP_RECORD");
    const char * szCompare = Env("D2_LOCKSTEP_COMPARE");
    const char * szReport = Env("D2_LOCKSTEP_REPORT");
    if (!szRecord && !szCompare) {
        D2Game::GAME::Server::gpfnLockstepGameFrame = nullptr;
        return;
    }
    SetHost(TreeHost());
    gpRun = new Run();
    gpRun->sReport = szReport ? szReport : "";
    if (szRecord) {
        gpRun->pRecorder = new Recorder();
        gpRun->pRecorder->bCaptureClock = false;  // the lockstep clock is a function of the frames
        gpRun->pRecorder->bCaptureUnwritten = false;
        gpRun->pRecorder->bCaptureOutside = false;  // the hook runs after the tick
        if (!gpRun->pRecorder->Open(szRecord, {{"run", "lockstep"}})) {
            fprintf(stderr, "lockstep: cannot write %s\n", szRecord);
            exit(3);
        }
    }
    if (szCompare) {
        std::string sError;
        gpRun->pPlayer = new Player();
        if (!gpRun->pPlayer->Open(szCompare, &sError)) {
            fprintf(stderr, "lockstep: cannot compare with %s: %s\n", szCompare, sError.c_str());
            exit(3);
        }
    }
    D2Game::GAME::Server::gpfnLockstepGameFrame = GameFrame;
    GameFrame(pGame);
}

[[maybe_unused]] const bool gbInstalled = (D2Game::GAME::Server::gpfnLockstepGameFrame = Start, true);

}  // namespace
}  // namespace Replay
