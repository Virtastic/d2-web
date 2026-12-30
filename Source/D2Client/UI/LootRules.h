#pragma once

// A loot filter's text, read and applied to one item at a time. Nothing here knows the game: LootFilter.cpp
// answers for the item. The language is the one of the filters players already have, a rule a line:
//
//   ItemDisplay[conditions]: text      // comment
//
// The first rule that fits decides: no text hides the item, any text shows it. The text itself is not used:
// an item shown has the game's own name and colour. A text with %CONTINUE% decides nothing. Conditions side
// by side must all hold; AND, OR, NOT or ! and parentheses work as usual, OR binding least.
//
// What cannot be told is neither true nor false: a word nobody knows, or a number of an item that is not
// identified. A rule that might have shown the item then keeps the later ones from hiding it.

#include <stdint.h>

#include <functional>
#include <string>
#include <vector>

namespace D2Client::UI::LootRules {

enum eWord : uint8_t {
    // Yes or no.
    WORD_INF, WORD_NMAG, WORD_SUP, WORD_MAG, WORD_SET, WORD_RARE, WORD_UNI, WORD_CRAFT,
    WORD_NORM, WORD_EXC, WORD_ELT, WORD_ETH, WORD_ID, WORD_RW,
    WORD_WEAPON, WORD_ARMOR, WORD_HELM, WORD_CHEST, WORD_SHIELD, WORD_GLOVES, WORD_BOOTS, WORD_BELT, WORD_CIRC,
    WORD_AXE, WORD_MACE, WORD_SWORD, WORD_DAGGER, WORD_THROWING, WORD_JAV, WORD_SPEAR, WORD_POLEARM, WORD_BOW,
    WORD_XBOW, WORD_STAFF, WORD_WAND, WORD_SCEPTER, WORD_CLAW, WORD_ORB, WORD_JEWELRY, WORD_CHARM, WORD_JEWEL,
    WORD_QUIVER, WORD_POTION, WORD_KEY, WORD_SCROLL,
    // Numbers, which need a comparison.
    WORD_NUMBERS,
    WORD_SOCK = WORD_NUMBERS, WORD_GOLD, WORD_RUNE, WORD_GEM, WORD_ILVL, WORD_CLVL, WORD_DIFF, WORD_QTY, WORD_DEF,
    WORD_ED, WORD_RES, WORD_FRES, WORD_CRES, WORD_LRES, WORD_PRES, WORD_LIFE, WORD_MANA, WORD_STR, WORD_DEX,
    WORD_FCR, WORD_FHR, WORD_FBR, WORD_IAS, WORD_FRW, WORD_MFIND, WORD_GFIND, WORD_ALLSK,
    WORD_STAT,  // STAT<number>, of ItemStatCost.txt
    WORD_COUNT
};

enum eAnswer : uint8_t {
    ANSWER_VALUE,
    ANSWER_NONE,     // a helmet has no amount of gold: GOLD<100 is not true of it
    ANSWER_UNKNOWN,  // to the player
};

// The item, as the game tells it.
class Item {
public:
    virtual ~Item() = default;
    // Three or four characters, without the spaces the tables have after them.
    virtual const std::string & Code() const = 0;
    virtual eAnswer Ask(eWord eWhat, int nStat, int64_t * pValue) const = 0;
};

class Rules {
public:
    // Replaces the rules. fnKnownCode says whether a code is an item's; each line that could not be read whole
    // goes to fnSay, as "line 12: ...", up to 20 of them.
    void Read(const std::string & sText, const std::function<bool(const std::string &)> & fnKnownCode,
              const std::function<void(const std::string &)> & fnSay);
    size_t Count() const { return m_aRules.size(); }
    bool Hides(const Item & item) const;

private:
    enum eOp : uint8_t { OP_UNKNOWN, OP_CODE, OP_TRUE, OP_COMPARE, OP_NOT, OP_AND, OP_OR };
    // A condition as a tree, in the order it is worked out; the last one is the whole.
    struct Node {
        eOp eKind = OP_UNKNOWN;
        eWord eWhat = WORD_COUNT;
        int nStat = 0;
        int64_t nMin = 0, nMax = 0;
        int nLeft = -1, nRight = -1;
        std::string sCode;
    };
    struct Rule {
        std::vector<Node> aNodes;
        bool bHide = false, bContinue = false;
    };
    friend class Reader;
    std::vector<Rule> m_aRules;
};

} // namespace D2Client::UI::LootRules
