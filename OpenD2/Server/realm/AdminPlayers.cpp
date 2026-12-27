/*
 * The host's channel (Admin.cpp): characters, games and messages.
 *
 *   character <account> <character>         what its save says of it
 *   character-delete <account> <character>  into the bin (Bin.h); {"busy":true} while it leaves a game
 *   bin [<from>]                            50 of what is in the bin, newest first
 *   bin-restore <id>
 *   bin-delete <id>                         for good
 *   game-end <game>                         everybody in it is saved and put out
 *   message <text>                          to everybody in a channel or in a game
 *   account-make <account> <password>
 */
#include <stdlib.h>

#include "AdminParts.h"
#include "Bin.h"
#include "Games.h"
#include "Srp.h"
#include "Store.h"

namespace Realm {

namespace {

constexpr size_t kPage = 50;
constexpr size_t kMaxMessage = 200;
/* What the client's password box takes (MainMenus.cpp: 13, its end included). */
constexpr size_t kMinPassword = 4, kMaxPassword = 12;

/* The save (Fog/Save.h D2SaveFileHeaderStrc, then quests, waypoints, NPCs, stats, skills and
   items). Every read is bounds-checked: a damaged save gives less, never more. */
constexpr size_t kHeader = 0x14f;
constexpr size_t kStats = kHeader + 298 + 80 + 52;
constexpr size_t kSkills = 30;
constexpr size_t kItemLeast = 11; /* bytes: no item is shorter */

struct Bits {
    const std::vector<uint8_t>& a;
    size_t nBit;
    bool bOk = true;

    uint32_t Read(int nCount) {
        uint32_t n = 0;
        for (int i = 0; i < nCount; i++, nBit++) {
            if (nBit / 8 >= a.size()) {
                bOk = false;
                return 0;
            }
            n |= (uint32_t)((a[nBit / 8] >> (nBit % 8)) & 1) << i;
        }
        return n;
    }
};

struct Item {
    uint32_t nMode = 0, nSlot = 0, nQuality = 0, nSockets = 0, nFlags = 0;
    std::string sCode; /* "ear" for an ear */
};

bool Marked(const std::vector<uint8_t>& a, size_t nAt, char c, char d) {
    return nAt + 2 <= a.size() && a[nAt] == (uint8_t)c && a[nAt + 1] == (uint8_t)d;
}

/* The item whose "JM" is at nAt (Items.cpp SerializeSimpleItem, SerializeComplexItem). */
bool ReadItem(const std::vector<uint8_t>& a, size_t nAt, Item& t) {
    if (!Marked(a, nAt, 'J', 'M')) {
        return false;
    }
    Bits tBits{a, (nAt + 2) * 8};
    t = Item();
    t.nFlags = tBits.Read(32);
    tBits.Read(10); /* version */
    t.nMode = tBits.Read(3);
    if (t.nMode == 3 || t.nMode == 5) {
        tBits.Read(32); /* a place on the ground */
    } else {
        t.nSlot = tBits.Read(4);
        tBits.Read(4 + 4 + 3);
    }
    if (t.nFlags & 0x10000) { /* an ear */
        t.sCode = "ear";
        return tBits.bOk;
    }
    for (int i = 0; i < 4; i++) {
        const char c = (char)tBits.Read(8);
        if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            t.sCode += c;
        } else if (c != ' ' || i < 2) {
            return false;
        }
    }
    if (!(t.nFlags & 0x200000)) { /* not a plain item, which ends with its code */
        t.nSockets = tBits.Read(3);
        tBits.Read(32 + 7);
        t.nQuality = tBits.Read(4);
    }
    return tBits.bOk;
}

/* Where the next item starts, from nAt on; the save's size when there is none. */
size_t NextItem(const std::vector<uint8_t>& a, size_t nAt) {
    Item t;
    while (nAt < a.size() && !ReadItem(a, nAt, t)) {
        nAt++;
    }
    return nAt < a.size() ? nAt : a.size();
}

struct Sheet {
    uint32_t nExperience = 0, nGold = 0, nStash = 0, nCarried = 0;
    std::vector<Item> aWorn;
    bool bDamaged = false;
};

Sheet ReadSheet(const std::vector<uint8_t>& a) {
    Sheet tSheet;
    if (a.size() <= kHeader) {
        return tSheet; /* made and never played */
    }
    tSheet.bDamaged = true;
    if (!Marked(a, kStats, 'g', 'f')) {
        return tSheet;
    }
    static const uint8_t kWidths[16] = {10, 10, 10, 10, 10, 8, 21, 21, 21, 21, 21, 21, 7, 32, 25, 25};
    Bits tBits{a, (kStats + 2) * 8};
    for (;;) {
        const uint32_t nStat = tBits.Read(9);
        if (!tBits.bOk || (nStat != 0x1ff && nStat >= 16)) {
            return tSheet;
        }
        if (nStat == 0x1ff) {
            break;
        }
        const uint32_t nValue = tBits.Read(kWidths[nStat]);
        if (nStat == 13) {
            tSheet.nExperience = nValue;
        } else if (nStat == 14) {
            tSheet.nGold = nValue;
        } else if (nStat == 15) {
            tSheet.nStash = nValue;
        }
    }
    size_t nAt = (tBits.nBit + 7) / 8;
    if (!Marked(a, nAt, 'i', 'f')) {
        return tSheet;
    }
    nAt += 2 + kSkills;
    if (!Marked(a, nAt, 'J', 'M') || nAt + 4 > a.size()) {
        return tSheet;
    }
    const uint32_t nItems = a[nAt + 2] | a[nAt + 3] << 8;
    nAt += 4;
    /* nSocketed: the items in the sockets of the one before, which are not counted in nItems. */
    uint32_t nSocketed = 0;
    for (uint32_t i = 0; i < nItems || nSocketed; ) {
        Item t;
        if (!ReadItem(a, nAt, t)) {
            return tSheet;
        }
        if (nSocketed) {
            nSocketed--;
        } else {
            i++;
            nSocketed = t.nSockets;
            if (t.nMode == 1 && t.nSlot >= 1 && t.nSlot <= 12) {
                if (tSheet.aWorn.size() < 16) {
                    tSheet.aWorn.push_back(t);
                }
            } else {
                tSheet.nCarried++;
            }
        }
        nAt = NextItem(a, nAt + kItemLeast);
    }
    tSheet.bDamaged = false;
    return tSheet;
}

uint32_t Level(const std::vector<uint8_t>& a) { return a[0x2b] ? a[0x2b] : 1; }

/* The header's part of a character, without the braces. */
std::string Header(const std::string& sName, const std::vector<uint8_t>& a) {
    return "\"name\":" + Quote(sName) + ",\"class\":" + std::to_string(a[0x28]) + ",\"level\":" +
        std::to_string(Level(a)) + ",\"hardcore\":" + Bool(a[0x24] & 0x04) + ",\"died\":" + Bool(a[0x24] & 0x08) +
        ",\"expansion\":" + Bool(a[0x24] & 0x20) + ",\"ladder\":" + Bool(a[0x24] & 0x40);
}

/* The account's character of that name, as it is spelled; empty when it has none. A save too
   damaged to be read is one all the same, so that it can be deleted. */
std::string Find(const std::string& sAccount, const std::string& sName) {
    uint8_t aSalt[32], aVerifier[32];
    if (!LoadAccount(sAccount, aSalt, aVerifier) || !ValidCharacterName(sName)) {
        return std::string();
    }
    for (const std::string& s : ListCharacters(sAccount)) {
        if (Lower(s) == Lower(sName)) {
            return s;
        }
    }
    return OwnerOf(sName) == Lower(sAccount) ? sName : std::string();
}

std::string Character(const std::string& sAccount, const std::string& sAsked) {
    const std::string sName = Find(sAccount, sAsked);
    if (sName.empty()) {
        return Error("There is no such character.");
    }
    std::vector<uint8_t> a;
    if (!LoadCharacterSave(sAccount, sName, a)) {
        return Error("The save of " + sName + " is damaged: nothing of it can be read.");
    }
    std::string sData;
    int64_t nSaved = 0;
    ReadDataFile("chars/" + Lower(sAccount) + "/" + Lower(sName) + ".d2s", sData, nSaved);
    const Sheet tSheet = ReadSheet(a);
    /* The difficulty last played has 0x80 in its byte, and the act there. */
    int nDifficulty = -1, nAct = 0;
    for (int i = 0; i < 3; i++) {
        if (a[0xa8 + i] & 0x80) {
            nDifficulty = i;
            nAct = a[0xa8 + i] & 0x7f;
        }
    }
    std::string sWorn;
    for (const Item& t : tSheet.aWorn) {
        sWorn += (sWorn.empty() ? "" : ",") + ("{\"slot\":" + std::to_string(t.nSlot)) + ",\"code\":" + Quote(t.sCode) +
            ",\"quality\":" + std::to_string(t.nQuality) + ",\"ethereal\":" + Bool(t.nFlags & 0x400000) +
            ",\"socketed\":" + Bool(t.nFlags & 0x800) + ",\"runeword\":" + Bool(t.nFlags & 0x4000000) + "}";
    }
    bool bPrivate = false;
    return "{" + Header(sName, a) + ",\"saved\":" + std::to_string(nSaved) + ",\"beaten\":" +
        std::to_string(a[0x25] & 0x1f) + ",\"difficulty\":" + std::to_string(nDifficulty) + ",\"act\":" +
        std::to_string(nAct < 5 ? nAct : 0) + ",\"played\":" + Bool(a.size() > kHeader) + ",\"experience\":" +
        std::to_string(tSheet.nExperience) + ",\"gold\":" + std::to_string(tSheet.nGold) + ",\"stash\":" +
        std::to_string(tSheet.nStash) + ",\"carried\":" + std::to_string(tSheet.nCarried) + ",\"worn\":[" + sWorn +
        "],\"damaged\":" + Bool(tSheet.bDamaged) + ",\"game\":" + Quote(GameOf(sName, bPrivate)) + "}";
}

std::string CharacterDelete(const std::string& sAccount, const std::string& sAsked) {
    const std::string sName = Find(sAccount, sAsked);
    if (sName.empty()) {
        return Error("There is no such character.");
    }
    KickCharacter(sName);
    /* Who has it chosen on the realm is put out with it. */
    for (Conn& tConn : Connections()) {
        if (!tConn.bDead && Lower(tConn.sAccount) == Lower(sAccount) && Lower(tConn.sCharacter) == Lower(sName)) {
            tConn.bDead = true;
        }
    }
    /* A game stores a character as it leaves, a moment after it was told to go. */
    if (CharacterBusy(sName)) {
        return "{\"busy\":true}";
    }
    const bool bOk = BinCharacter(sAccount, sName);
    Log("admin: character %s of %s %s", sName.c_str(), sAccount.c_str(), bOk ? "deleted" : "NOT deleted");
    return bOk ? "{}" : Error("The character could not be deleted.");
}

std::string Entry(const BinEntry& t) {
    std::string sHeroes;
    for (const std::string& sPath : t.aSaves) {
        std::string sData;
        int64_t nTime = 0;
        if (!ReadDataFile(sPath, sData, nTime) || sData.size() < kHeader) {
            continue;
        }
        const std::vector<uint8_t> a(sData.begin(), sData.end());
        std::string sName((const char*)a.data() + 0x14, strnlen((const char*)a.data() + 0x14, 15));
        sHeroes += (sHeroes.empty() ? "{" : ",{") + Header(sName, a) + "}";
    }
    /* Whether bringing it back takes a ladder flag: the season has ended since. */
    bool bEnded = false;
    for (const std::string& sPath : t.aSaves) {
        bEnded = bEnded || OfEndedSeason(sPath);
    }
    return "{\"id\":" + Quote(t.sId) + ",\"account\":" + Quote(t.sAccount) + ",\"name\":" + Quote(t.sName) +
        ",\"deleted\":" + std::to_string(t.nDeleted) + ",\"ended\":" + Bool(bEnded) + ",\"characters\":[" + sHeroes + "]}";
}

std::string BinList(size_t nFrom) {
    const std::vector<std::string> aIds = BinIds();
    std::string sList;
    for (size_t i = nFrom; i < aIds.size() && i - nFrom < kPage; i++) {
        BinEntry t;
        if (BinRead(aIds[i], t)) {
            sList += (sList.empty() ? "" : ",") + Entry(t);
        }
    }
    return "{\"days\":" + std::to_string(kBinDays) + ",\"all\":" + std::to_string(aIds.size()) + ",\"from\":" +
        std::to_string(nFrom) + ",\"entries\":[" + sList + "]}";
}

std::string BinDo(const std::string& sId, bool bRestore) {
    BinEntry t;
    if (!BinRead(sId, t)) {
        return Error("That is not in the bin any more.");
    }
    if (bRestore) {
        const std::string sWhy = BinRestore(sId);
        if (!sWhy.empty()) {
            return Error(sWhy);
        }
    } else if (!BinDelete(sId)) {
        return Error("Not all of it could be deleted.");
    }
    Log("admin: %s %s %s", t.sAccount.c_str(), t.sName.c_str(), bRestore ? "brought back" : "deleted for good");
    return "{\"account\":" + Quote(t.sAccount) + ",\"name\":" + Quote(t.sName) + "}";
}

std::string GameEnd(const std::string& sGame) {
    const bool bOk = EndGame(sGame);
    Log("admin: game %s", bOk ? "ended" : "not ended: there is none of that name");
    return bOk ? "{}" : Error("That game is over already.");
}

/* One chat event: the client shows it in a channel, and in a game as "<BattleNet>: ..."
   (D2Client/UI/Chat.cpp). */
std::string Message(const std::string& sText) {
    if (sText.empty() || sText.size() > kMaxMessage) {
        return Error("A message has 1 to " + std::to_string(kMaxMessage) + " letters.");
    }
    for (char c : sText) {
        if ((uint8_t)c < 0x20 || c == 0x7f) {
            return Error("A message is one line.");
        }
    }
    int nChat = 0, nGame = 0;
    for (Conn& tConn : Connections()) {
        if (tConn.bDead || tConn.eService != SERVICE_BNCS || tConn.sChatName.empty()) {
            continue;
        }
        const bool bGame = CharacterBusy(tConn.sCharacter);
        if (!bGame && tConn.sChannel.empty()) {
            continue;
        }
        Writer tEvent; /* SID_CHATEVENT, EID_INFO (Chat.cpp) */
        tEvent.U32(18).U32(0).U32(0).U32(0).U32(0).U32(0).Str(tConn.sChatName).Str("Host: " + sText);
        SendBncs(tConn, 0x0f, tEvent);
        (bGame ? nGame : nChat)++;
    }
    Log("admin: message to %d in chat and %d in games", nChat, nGame);
    return "{\"chat\":" + std::to_string(nChat) + ",\"games\":" + std::to_string(nGame) + "}";
}

/* The realm makes the salt and verifier the client would have made. The password is in no log. */
std::string AccountMake(const std::string& sName, const std::string& sPassword) {
    if (!ValidAccountName(sName)) {
        return Error("A name has 2 to 15 letters, digits, - and _, with at least one letter.");
    }
    bool bPlain = sPassword.size() >= kMinPassword && sPassword.size() <= kMaxPassword;
    for (char c : sPassword) {
        bPlain = bPlain && (uint8_t)c > 0x20 && (uint8_t)c < 0x7f;
    }
    if (!bPlain) {
        return Error("A password has " + std::to_string(kMinPassword) + " to " + std::to_string(kMaxPassword) +
            " letters, digits and signs, without spaces.");
    }
    uint8_t aSalt[32], aVerifier[32];
    RandomBytes(aSalt, sizeof(aSalt));
    SrpVerifier(sName, sPassword, aSalt, aVerifier);
    const StoreResult eResult = CreateAccount(sName, aSalt, aVerifier);
    if (eResult != STORE_OK) {
        return Error(eResult == STORE_EXISTS ? "There is an account of that name already." : "The account could not be made.");
    }
    Log("admin: account %s made", sName.c_str());
    return "{\"name\":" + Quote(sName) + "}";
}

}  // namespace

bool AnswerPlayers(const Words& a, std::string& sOut) {
    const std::string& sWhat = a[0];
    if (sWhat == "character" && a.size() == 3) {
        sOut = Character(a[1], a[2]);
    } else if (sWhat == "character-delete" && a.size() == 3) {
        sOut = CharacterDelete(a[1], a[2]);
    } else if (sWhat == "bin" && a.size() <= 2) {
        sOut = BinList(a.size() == 2 ? strtoul(a[1].c_str(), nullptr, 10) : 0);
    } else if ((sWhat == "bin-restore" || sWhat == "bin-delete") && a.size() == 2) {
        sOut = BinDo(a[1], sWhat == "bin-restore");
    } else if (sWhat == "game-end" && a.size() == 2) {
        sOut = GameEnd(a[1]);
    } else if (sWhat == "message" && a.size() == 2) {
        sOut = Message(a[1]);
    } else if (sWhat == "account-make" && a.size() == 3) {
        sOut = AccountMake(a[1], a[2]);
    } else {
        return false;
    }
    return true;
}

/* The bin is looked through once a minute, the first time at once. */
void TickPlayers() {
    static int64_t nNext = 0;
    if (NowMs() >= nNext) {
        nNext = NowMs() + 60 * 1000;
        BinExpire();
    }
}

}  // namespace Realm
