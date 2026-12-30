// The language of the loot filter (D2Client/UI/LootRules.cpp), on items that are only a table of answers.
#include "OpenD2/Server/test/engine/engine_test.h"

#include "Source/D2Client/UI/LootRules.h"

#include <chrono>
#include <map>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace D2Client::UI::LootRules;

namespace {

struct Thing : Item {
    std::string sCode;
    std::map<int, int64_t> aNumbers;
    std::map<int, int64_t> aStats;
    bool bIdentified = true;

    explicit Thing(const char * sz, std::map<int, int64_t> a = {}) : sCode(sz), aNumbers(std::move(a)) {}
    const std::string & Code() const override { return sCode; }
    eAnswer Ask(eWord eWhat, int nStat, int64_t * p) const override {
        if (eWhat >= WORD_ED && !bIdentified) return ANSWER_UNKNOWN;
        if (eWhat == WORD_STAT) {
            const auto it = aStats.find(nStat);
            *p = it == aStats.end() ? 0 : it->second;
            return ANSWER_VALUE;
        }
        const auto it = aNumbers.find(eWhat);
        if (it == aNumbers.end() && (eWhat == WORD_GOLD || eWhat == WORD_RUNE || eWhat == WORD_GEM)) return ANSWER_NONE;
        *p = it == aNumbers.end() ? 0 : it->second;
        return ANSWER_VALUE;
    }
};

struct Filter {
    Rules rules;
    std::vector<std::string> aSaid;
    explicit Filter(const std::string & sText) {
        static const std::set<std::string> aCodes = {"cap", "rin", "gld", "r01", "7cr", "hp1", "isc", "amu"};
        rules.Read(sText, [](const std::string & s) { return aCodes.count(s) != 0; }, [this](const std::string & s) { aSaid.push_back(s); });
    }
    bool Hides(const Thing & t) const { return rules.Hides(t); }
};

const Thing kCap("cap", {{WORD_NMAG, 1}, {WORD_NORM, 1}, {WORD_HELM, 1}, {WORD_ARMOR, 1}, {WORD_SOCK, 2}, {WORD_ILVL, 30}});
const Thing kRing("rin", {{WORD_RARE, 1}, {WORD_JEWELRY, 1}, {WORD_RES, 12}});
const Thing kGold("gld", {{WORD_GOLD, 250}});
const Thing kRune("r01", {{WORD_RUNE, 1}});

} // namespace

TEST_CASE("loot rules: without rules nothing is hidden") {
    for (const char * sz : {"", "\n\n", "// a comment\n   \n"}) {
        const Filter f(sz);
        CHECK(f.rules.Count() == 0);
        CHECK(f.aSaid.empty());
        CHECK_FALSE(f.Hides(kCap));
    }
}

TEST_CASE("loot rules: the first rule that fits decides, and no text hides") {
    const Filter f("ItemDisplay[cap SOCK=2]: show\n"
                   "ItemDisplay[cap]:\n"
                   "ItemDisplay[NMAG]: show\n"
                   "ItemDisplay[NMAG]:\n");
    CHECK(f.rules.Count() == 4);
    CHECK(f.aSaid.empty());
    CHECK_FALSE(f.Hides(kCap));
    CHECK(f.Hides(Thing("cap", {{WORD_NMAG, 1}, {WORD_SOCK, 1}})));
    CHECK_FALSE(f.Hides(Thing("hp1", {{WORD_NMAG, 1}})));
    CHECK_FALSE(f.Hides(kRing));
}

TEST_CASE("loot rules: AND, OR, NOT and parentheses") {
    struct { const char * szIf; bool bCap, bRing; } aCases[] = {
        {"", true, true},
        {"cap", true, false},
        {"cap rin", false, false},
        {"cap AND NMAG", true, false},
        {"cap OR rin", true, true},
        {"!cap", false, true},
        {"NOT cap", false, true},
        {"!!cap", true, false},
        {"!(cap OR rin)", false, false},
        {"rin OR cap SOCK=1", false, true},      // OR binds least
        {"(rin OR cap) SOCK=1", false, false},
        {"(rin OR cap) !RARE", true, false},
        {"NOT cap OR NMAG", true, true},
        {"cap(SOCK=2)", true, false},
    };
    for (const auto & t : aCases) {
        CAPTURE(t.szIf);
        const Filter f(std::string("ItemDisplay[") + t.szIf + "]:");
        CHECK(f.aSaid.empty());
        CHECK(f.Hides(kCap) == t.bCap);
        CHECK(f.Hides(kRing) == t.bRing);
    }
}

TEST_CASE("loot rules: comparisons") {
    struct { const char * szIf; bool bTrue; } aCases[] = {
        {"ILVL=30", true}, {"ILVL=31", false}, {"ILVL>29", true}, {"ILVL>30", false}, {"ILVL<31", true}, {"ILVL<30", false},
        {"ILVL>=30", true}, {"ILVL>=31", false}, {"ILVL<=30", true}, {"ILVL<=29", false}, {"ILVL~20-40", true},
        {"ILVL~31-40", false}, {"ILVL~30-30", true}, {"ILVL > 29", true}, {"ILVL>-5", true}, {"ILVL=-30", false},
        {"STAT31>10", true}, {"STAT31>12", false}, {"STAT7=0", true},
    };
    Thing cap = kCap;
    cap.aStats[31] = 12;
    for (const auto & t : aCases) {
        CAPTURE(t.szIf);
        const Filter f(std::string("ItemDisplay[") + t.szIf + "]:");
        CHECK(f.aSaid.empty());
        CHECK(f.Hides(cap) == t.bTrue);
    }
}

TEST_CASE("loot rules: gold, runes and gems have a number, other things none") {
    const Filter f("ItemDisplay[GOLD<500]:\nItemDisplay[RUNE<5]:\nItemDisplay[GEM=0]:\n");
    CHECK(f.Hides(kGold));
    CHECK(f.Hides(kRune));
    CHECK_FALSE(f.Hides(kCap));
    CHECK(Filter("ItemDisplay[!(RUNE>0)]:").Hides(kCap));
    CHECK_FALSE(Filter("ItemDisplay[!(RUNE>0)]:").Hides(kRune));
}

TEST_CASE("loot rules: a number nobody can see yet keeps the item shown") {
    const std::string s = "ItemDisplay[RARE RES>10]: good\nItemDisplay[RARE]:\n";
    Thing unidentified = kRing;
    unidentified.bIdentified = false;
    const Filter f(s);
    CHECK_FALSE(f.Hides(kRing));
    CHECK(f.Hides(Thing("rin", {{WORD_RARE, 1}, {WORD_RES, 5}})));
    CHECK_FALSE(f.Hides(unidentified));
    // Not when the rule cannot fit whatever the number is, nor when it would have hidden the item.
    CHECK(Filter("ItemDisplay[SET RES>10]: good\nItemDisplay[RARE]:\n").Hides(unidentified));
    CHECK(Filter("ItemDisplay[RES<10]:\nItemDisplay[RARE]:\n").Hides(unidentified));
}

TEST_CASE("loot rules: the names and colours of filters made elsewhere only show the item") {
    for (const char * sz : {"%RED%Big %NAME%%WHITE% (%SOCKETS%)", "%NEON%", "\xc3\xbf" "c4gold", "100% sure", "a // a comment", "a{the description}", "{one} a {two}", "\xe2\x98"}) {
        CAPTURE(sz);
        const Filter f(std::string("ItemDisplay[cap]: ") + sz + "\nItemDisplay[cap]:");
        CHECK(f.aSaid.empty());
        CHECK_FALSE(f.Hides(kCap));
    }
    CHECK(Filter("ItemDisplay[cap]: // only a comment").Hides(kCap));
}

TEST_CASE("loot rules: %CONTINUE% decides nothing, nor does a description alone") {
    for (const char * sz : {"%NAME% [%SOCKETS%]%CONTINUE%", "%CONTINUE%", "{text}", "{text"}) {
        CAPTURE(sz);
        const std::string s = std::string("ItemDisplay[cap]: ") + sz + "\n";
        CHECK_FALSE(Filter(s).Hides(kCap));
        CHECK(Filter(s + "ItemDisplay[cap]:").Hides(kCap));
        CHECK_FALSE(Filter(s + "ItemDisplay[cap]: show\nItemDisplay[cap]:").Hides(kCap));
    }
}

TEST_CASE("loot rules: what cannot be read is said, and hides nothing it should not") {
    const Filter f("ItemDisplay[FOO]: a\n"
                   "\n"
                   "ItemDisplay[cap FOO]: b\n"
                   "Something else\n"
                   "ItemDisplay[(cap]:\n"
                   "ItemDisplay[ILVL]:\n"
                   "ItemDisplay[ILVL>]:\n"
                   "ItemDisplay[RARE>3]:\n"
                   "ItemDisplay[cap]:\n"
                   "ItemDisplay[rin AND]:\n"
                   "ItemDisplay[CAP]:\n"
                   "ItemDisplay[AMU]: c\n");
    REQUIRE(f.aSaid.size() == 10);
    CHECK(f.aSaid[0] == "line 1: \"FOO\" is not known");
    CHECK(f.aSaid[1] == "line 3: \"FOO\" is not known");
    CHECK(f.aSaid[2] == "line 4: this is not a rule: \"Something else\"");
    CHECK(f.aSaid[3] == "line 5: a parenthesis is not closed");
    CHECK(f.aSaid[4] == "line 6: \"ILVL\" needs a comparison, as in ILVL>0");
    CHECK(f.aSaid[5] == "line 7: no number follows \"ILVL\"");
    CHECK(f.aSaid[6] == "line 8: \"RARE\" is not a number");
    CHECK(f.aSaid[7] == "line 10: the conditions cannot be read at \"the end\"");
    CHECK(f.aSaid[8] == "line 11: \"CAP\" is not known");
    // Line 1 might have shown the cap, so line 9 does not hide it.
    CHECK_FALSE(f.Hides(kCap));
    CHECK_FALSE(f.Hides(kRing));
}

TEST_CASE("loot rules: the log and the rules have an end") {
    std::string s;
    for (int i = 0; i < 6000; i++) s += "ItemDisplay[FOO]: a\r\n";
    const Filter f(s);
    CHECK(f.rules.Count() == 5000);
    CHECK(f.aSaid.size() == 21);
    CHECK(f.aSaid.back().find("more like these") != std::string::npos);

    CHECK_FALSE(Filter("ItemDisplay[" + std::string(100000, '(') + "cap]:").Hides(kCap));
    CHECK_FALSE(Filter("ItemDisplay[" + std::string(100000, '!') + "cap]:").Hides(kCap));
}

TEST_CASE("loot rules: any text can be read") {
    static const char * const aBits[] = {"ItemDisplay", "[", "]", ":", "(", ")", "!", "NOT ", " AND ", " OR ", "cap", "ILVL", "RES", ">", "=", "~", "-",
                                         "5", "99999999999999", "%", "%NAME%", "%CONTINUE%", "{", "}", "//", "\n", "\r", " ", "\xc3", "\xbf", "\xff",
                                         "STAT", "STAT7", "\xc3\xbf" "c1", "ItemDisplay[cap]: "};
    std::mt19937 random(1114);
    for (int i = 0; i < 20000; i++) {
        std::string s;
        for (int n = (int)(random() % 40); n >= 0; n--) s += aBits[random() % std::size(aBits)];
        const Filter f(s);
        const bool bHides = f.Hides(kCap);
        CHECK(f.Hides(kCap) == bHides);
    }
}

TEST_CASE("loot rules: a long filter is quick") {
    std::string s;
    for (int i = 0; i < 3000; i++) s += "ItemDisplay[RARE rin ILVL>" + std::to_string(i % 90 + 1) + " (FCR>10 OR RES>30)]: x\n";
    const Filter f(s);
    const auto tFrom = std::chrono::steady_clock::now();
    for (int i = 0; i < 100; i++) {
        CHECK_FALSE(f.Hides(kCap));
    }
    const auto nMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - tFrom).count();
    MESSAGE("100 items through 3000 rules: " << nMs << " ms");
    CHECK(nMs < 1000);
}
