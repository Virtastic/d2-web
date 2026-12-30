#pragma once

// The terror zones' decisions, apart from the engine calls (TerrorZones.cpp), so each can be tested without
// a game: which areas belong together, whose turn it is, and what level a monster there gets.

#include <stdint.h>

#include <algorithm>
#include <array>
#include <utility>

namespace D2Game::GAME::TerrorZones::Rules {

constexpr int kAreas = 137;            // Levels.txt's ids
constexpr int kMostAreas = 13;         // of one zone
constexpr int64_t kSeconds = 30 * 60;  // a zone's turn, from each full and half hour

struct Zone {
    const char * szName;
    std::array<uint8_t, kMostAreas> aAreas;  // 0 after the last
};

inline constexpr Zone gaZones[] = {
    {"Blood Moor and the Den of Evil", {2, 8}},
    {"Cold Plains and the Cave", {3, 9, 13}},
    {"Burial Grounds, the Crypt and the Mausoleum", {17, 18, 19}},
    {"Stony Field and Tristram", {4, 38}},
    {"Dark Wood and the Underground Passage", {5, 10, 14}},
    {"Black Marsh, the Hole and the Forgotten Tower", {6, 11, 15, 20, 21, 22, 23, 24, 25}},
    {"Tamoe Highland, the Pit and the Outer Cloister", {7, 12, 16, 26, 27}},
    {"Barracks and the Jail", {28, 29, 30, 31}},
    {"Inner Cloister, the Cathedral and the Catacombs", {32, 33, 34, 35, 36, 37}},
    {"The Secret Cow Level", {39}},
    {"Sewers of Lut Gholein", {47, 48, 49}},
    {"Rocky Waste and the Stony Tomb", {41, 55, 59}},
    {"Dry Hills and the Halls of the Dead", {42, 56, 57, 60}},
    {"Far Oasis and the Maggot Lair", {43, 62, 63, 64}},
    {"Lost City, the Valley of Snakes and the Ancient Tunnels", {44, 45, 58, 61, 65}},
    {"Harem, the Palace Cellar and the Arcane Sanctuary", {50, 51, 52, 53, 54, 74}},
    {"Canyon of the Magi and Tal Rasha's Tombs", {46, 66, 67, 68, 69, 70, 71, 72, 73}},
    {"Spider Forest, the Arachnid Lair and the Spider Cavern", {76, 84, 85}},
    {"Great Marsh", {77}},
    {"Flayer Jungle, the Swampy Pit and the Flayer Dungeon", {78, 86, 87, 88, 89, 90, 91}},
    {"Kurast, its Sewers and its Temples", {79, 80, 81, 82, 92, 93, 94, 95, 96, 97, 98, 99}},
    {"Travincal", {83}},
    {"Durance of Hate", {100, 101, 102}},
    {"Outer Steppes and the Plains of Despair", {104, 105}},
    {"City of the Damned and the River of Flame", {106, 107}},
    {"Chaos Sanctuary", {108}},
    {"Bloody Foothills, the Frigid Highlands and Abaddon", {110, 111, 125}},
    {"Arreat Plateau and the Pit of Acheron", {112, 126}},
    {"Crystalline Passage and the Frozen River", {113, 114}},
    {"Glacial Trail and the Drifter Cavern", {115, 116}},
    {"Frozen Tundra and the Infernal Pit", {117, 127}},
    {"Ancients' Way and the Icy Cellar", {118, 119}},
    {"Nihlathak's Temple and its Halls", {121, 122, 123, 124}},
    {"Worldstone Keep and the Throne of Destruction", {128, 129, 130, 131, 132}},
};
constexpr int kZones = (int)std::size(gaZones);

// The zone an area belongs to, -1 for none: towns, the Arreat Summit and the Pandemonium Event's areas.
inline int ZoneOf(uint32_t nArea) {
    static const std::array<int8_t, kAreas> gaZoneOf = [] {
        std::array<int8_t, kAreas> a;
        a.fill(-1);
        for (int i = 0; i < kZones; i++) {
            for (uint8_t n : gaZones[i].aAreas) {
                if (n) {
                    a[n] = (int8_t)i;
                }
            }
        }
        return a;
    }();
    return nArea < kAreas ? gaZoneOf[nArea] : -1;
}

inline int64_t WindowAt(int64_t nUnixSeconds) { return std::max<int64_t>(nUnixSeconds, 0) / kSeconds; }

// Minutes until the next change, begun ones counted.
inline int MinutesLeft(int64_t nUnixSeconds) {
    return (int)((kSeconds - std::max<int64_t>(nUnixSeconds, 0) % kSeconds + 59) / 60);
}

// The order of one round, in which every zone has one turn.
inline std::array<uint8_t, kZones> OrderOfRound(int64_t nRound) {
    std::array<uint8_t, kZones> a;
    for (int i = 0; i < kZones; i++) {
        a[i] = (uint8_t)i;
    }
    uint64_t nState = (uint64_t)nRound * 0x9e3779b97f4a7c15u + 0x6f70656e64320001u;
    for (int i = kZones - 1; i > 0; i--) {
        nState += 0x9e3779b97f4a7c15u;
        uint64_t n = nState;
        n = (n ^ n >> 30) * 0xbf58476d1ce4e5b9u;
        n = (n ^ n >> 27) * 0x94d049bb133111ebu;
        std::swap(a[i], a[(n ^ n >> 31) % (uint64_t)(i + 1)]);
    }
    return a;
}

// The clock alone decides, so every game everywhere has the same zone. None comes twice running.
inline int ZoneInWindow(int64_t nWindow) {
    const int64_t nRound = nWindow / kZones;
    std::array<uint8_t, kZones> a = OrderOfRound(nRound);
    if (nRound > 0 && a[0] == OrderOfRound(nRound - 1)[kZones - 1]) {
        std::swap(a[0], a[1]);
    }
    return a[nWindow % kZones];
}

// What a terrorized area makes of a monster's level. The game then adds its own 2 for champions, 3 for uniques.
inline int LevelFor(int nDifficulty, int nHostLevel, int nOwn) {
    constexpr int aLeast[] = {3, 40, 70};
    constexpr int aMost[] = {45, 71, 96};
    const int i = std::clamp(nDifficulty, 0, 2);
    return std::max({nOwn, aLeast[i], std::min(nHostLevel + 2, aMost[i])});
}
constexpr int kBossesMore = 3;  // bosses with a level of their own, whom the game gives no more

inline int Experience(int n) { return n + n / 4; }

} // namespace D2Game::GAME::TerrorZones::Rules
