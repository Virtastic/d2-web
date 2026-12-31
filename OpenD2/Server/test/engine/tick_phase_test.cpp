// How a client's ticks follow a server's messages (Source/D2Client/Game/TickPhase.h): a server that
// sends every 40 ms over a link with a varying delay, and a client whose ticks run up to 2 ms late.
#include "Source/D2Client/Game/TickPhase.h"
#include "OpenD2/Server/test/engine/engine_test.h"

#include <algorithm>
#include <random>
#include <vector>

namespace {

struct Followed {
    double fHold = 0.0;  // how long a message waits for a tick, on average, once settled
    bool bLocked = false;
    int nSettled = 0;  // ticks until the first lock
};

Followed Follow(double fJitter, double fStart) {
    std::mt19937 tRandom(1);
    auto Upto = [&](double f) { return f * tRandom() / 4294967296.0; };
    std::vector<double> aArrivals;
    for (int i = 0; i < 4000; i++) {
        aArrivals.push_back(i * 40.0 + 7.0 + Upto(fJitter));
    }
    std::sort(aArrivals.begin(), aArrivals.end());
    D2Client::GAME::TickPhase tPhase;
    Followed tResult;
    double fBeat = fStart;
    size_t nSeen = 0;
    int nHeld = 0;
    for (int nTick = 0; nSeen < aArrivals.size() - 10; nTick++) {
        const int nLate = (int)Upto(2.0);
        const double fNow = fBeat + nLate;
        for (; nSeen < aArrivals.size() && aArrivals[nSeen] <= fNow; nSeen++) {
            const double fAge = fNow - aArrivals[nSeen];
            tPhase.Add(nLate - fAge);
            if (nTick > 1000) {
                tResult.fHold += fAge;
                nHeld++;
            }
        }
        const int nStep = tPhase.Step(nLate);
        CHECK(nStep <= nLate);  // never past the clock: the next tick would come at once
        CHECK(nStep >= -1);
        if (tPhase.IsLocked() && !tResult.nSettled) {
            tResult.nSettled = nTick;
        }
        fBeat += 40.0 + nStep;
    }
    tResult.fHold /= nHeld;
    tResult.bLocked = tPhase.IsLocked();
    return tResult;
}

}  // namespace

TEST_CASE("tick phase: on an even link the ticks come just after the messages, wherever they began") {
    for (double fStart : {0.0, 10.0, 20.0, 30.0}) {
        for (double fJitter : {0.0, 2.0, 5.0}) {
            const Followed t = Follow(fJitter, fStart);
            CHECK(t.bLocked);
            CHECK(t.nSettled < 100);
            CHECK(t.fHold < 12.0);
        }
    }
}

TEST_CASE("tick phase: on an uneven link the beat is left alone") {
    const Followed t = Follow(80.0, 10.0);
    CHECK(!t.bLocked);
}

TEST_CASE("tick phase: cleared, it follows nothing until it has heard enough again") {
    D2Client::GAME::TickPhase tPhase;
    for (int i = 0; i < 60; i++) {
        tPhase.Add(5.0);
    }
    CHECK(tPhase.Step(2) == 1);
    CHECK(tPhase.IsLocked());
    tPhase.Clear();
    CHECK(tPhase.Step(2) == 0);
    CHECK(!tPhase.IsLocked());
}
