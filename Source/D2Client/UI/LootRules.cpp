#include "Source/D2Client/UI/LootRules.h"

#include <stdlib.h>
#include <string.h>

#include <algorithm>

namespace D2Client::UI::LootRules {

namespace {

constexpr int kSaidMax = 20;
constexpr size_t kRulesMax = 5000;
constexpr size_t kNodesMax = 500;     // of a rule
constexpr int kDepthMax = 50;         // of parentheses
constexpr int64_t kLowest = INT64_MIN, kHighest = INT64_MAX;

const char * const kWords[WORD_COUNT] = {
    "INF", "NMAG", "SUP", "MAG", "SET", "RARE", "UNI", "CRAFT",
    "NORM", "EXC", "ELT", "ETH", "ID", "RW",
    "WEAPON", "ARMOR", "HELM", "CHEST", "SHIELD", "GLOVES", "BOOTS", "BELT", "CIRC",
    "AXE", "MACE", "SWORD", "DAGGER", "THROWING", "JAV", "SPEAR", "POLEARM", "BOW",
    "XBOW", "STAFF", "WAND", "SCEPTER", "CLAW", "ORB", "JEWELRY", "CHARM", "JEWEL",
    "QUIVER", "POTION", "KEY", "SCROLL",
    "SOCK", "GOLD", "RUNE", "GEM", "ILVL", "CLVL", "DIFF", "QTY", "DEF",
    "ED", "RES", "FRES", "CRES", "LRES", "PRES", "LIFE", "MANA", "STR", "DEX",
    "FCR", "FHR", "FBR", "IAS", "FRW", "MFIND", "GFIND", "ALLSK",
    "STAT",
};

bool IsSpace(char c) { return c == ' ' || c == '\t' || c == '\r'; }
bool IsDigit(char c) { return c >= '0' && c <= '9'; }
bool IsLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }

std::string Trim(const std::string & s) {
    size_t nFrom = 0, nTo = s.size();
    while (nFrom < nTo && IsSpace(s[nFrom])) nFrom++;
    while (nTo > nFrom && IsSpace(s[nTo - 1])) nTo--;
    return s.substr(nFrom, nTo - nFrom);
}

// Something out of the text, for a line of the log.
std::string Quoted(const std::string & s) {
    std::string sOut = "\"";
    for (size_t i = 0; i < s.size() && i < 40; i++) {
      sOut += (uint8_t)s[i] >= 0x20 && (uint8_t)s[i] < 0x7f ? s[i] : '?';
    }
    return sOut + (s.size() > 40 ? "...\"" : "\"");
}

} // namespace

// One line of the text.
class Reader {
public:
    using Node = Rules::Node;
    Reader(const std::string & sLine, const std::function<bool(const std::string &)> & fnKnownCode,
           const std::function<void(const std::string &)> & fnSay) : m_s(sLine), m_fnKnownCode(fnKnownCode), m_fnSay(fnSay) {}

    void Conditions(std::vector<Node> & aNodes) {
      m_pNodes = &aNodes;
      Next();
      if (m_eToken == END) {
        Add(Rules::OP_TRUE);  // ItemDisplay[]: every item
        return;
      }
      Or();
      if (m_eToken != END) {
        Wrong("the conditions cannot be read at " + Quoted(m_sToken));
      }
      // Half of it could say the opposite of the whole.
      if (m_bWrong) {
        aNodes.clear();
        Add(Rules::OP_UNKNOWN);
      }
    }

private:
    enum eToken { END, WORD, NUMBER, COMPARE, OPEN, CLOSE, NOT, OTHER };

    void Next() {
      while (m_nAt < m_s.size() && IsSpace(m_s[m_nAt])) m_nAt++;
      if (m_nAt >= m_s.size()) {
        m_eToken = END;
        m_sToken = "the end";
        return;
      }
      const size_t nFrom = m_nAt;
      const char c = m_s[m_nAt++];
      const auto fnMore = [&](auto fnIs) { while (m_nAt < m_s.size() && fnIs(m_s[m_nAt])) m_nAt++; };
      if (IsLetter(c) || IsDigit(c)) {
        fnMore([](char x) { return IsLetter(x) || IsDigit(x); });
        m_sToken = m_s.substr(nFrom, m_nAt - nFrom);
        m_eToken = std::all_of(m_sToken.begin(), m_sToken.end(), IsDigit) ? NUMBER : WORD;
        return;
      }
      m_eToken = c == '(' ? OPEN : c == ')' ? CLOSE : c == '!' ? NOT : strchr("=<>~", c) ? COMPARE : OTHER;
      if ((c == '<' || c == '>') && m_nAt < m_s.size() && m_s[m_nAt] == '=') {
        m_nAt++;
      }
      m_sToken = m_s.substr(nFrom, m_nAt - nFrom);
    }

    void Wrong(const std::string & s) {
      if (!m_bWrong) {
        m_fnSay(s);
      }
      m_bWrong = true;
    }

    int Add(Rules::eOp eKind, int nLeft = -1, int nRight = -1) {
      if (m_pNodes->size() >= kNodesMax) {
        Wrong("there are too many conditions");
        return 0;
      }
      Node node;
      node.eKind = eKind;
      node.nLeft = nLeft;
      node.nRight = nRight;
      m_pNodes->push_back(node);
      return (int)m_pNodes->size() - 1;
    }

    int Or() {
      int n = And();
      while (!m_bWrong && m_eToken == WORD && m_sToken == "OR") {
        Next();
        const int nRight = And();
        n = Add(Rules::OP_OR, n, nRight);
      }
      return n;
    }

    int And() {
      int n = One();
      while (!m_bWrong && m_eToken != END && m_eToken != CLOSE && !(m_eToken == WORD && m_sToken == "OR")) {
        if (m_eToken == WORD && m_sToken == "AND") {
          Next();
        }
        const int nRight = One();
        n = Add(Rules::OP_AND, n, nRight);
      }
      return n;
    }

    int One() {
      if (m_nDepth >= kDepthMax) {
        Wrong("the conditions are nested too deep");
      }
      if (m_bWrong) {
        return 0;
      }
      if (m_eToken == NOT || (m_eToken == WORD && m_sToken == "NOT")) {
        Next();
        m_nDepth++;
        const int n = One();
        m_nDepth--;
        return Add(Rules::OP_NOT, n);
      }
      if (m_eToken == OPEN) {
        Next();
        m_nDepth++;
        const int n = Or();
        m_nDepth--;
        if (m_eToken != CLOSE) {
          Wrong("a parenthesis is not closed");
          return 0;
        }
        Next();
        return n;
      }
      // 7cr, 2ax: codes may begin with a digit, and 000 would be a number.
      if (m_eToken != WORD || m_sToken == "AND" || m_sToken == "OR") {
        Wrong("the conditions cannot be read at " + Quoted(m_sToken));
        return 0;
      }
      return Word();
    }

    int Word() {
      const std::string sWord = m_sToken;
      Next();
      int nWord = 0, nStat = 0;
      while (nWord < WORD_COUNT && sWord != kWords[nWord]) nWord++;
      if (sWord.size() > 4 && sWord.size() <= 8 && !sWord.compare(0, 4, "STAT") && std::all_of(sWord.begin() + 4, sWord.end(), IsDigit)) {
        nWord = WORD_STAT;
        nStat = atoi(sWord.c_str() + 4);
      } else if (nWord == WORD_STAT) {
        nWord = WORD_COUNT;
      }

      if (m_eToken == COMPARE) {
        int64_t nMin = kLowest, nMax = kHighest;
        if (!Range(nMin, nMax)) {
          Wrong("no number follows " + Quoted(sWord));
          return 0;
        }
        // A question of yes or no with a number is one nobody knows the answer to.
        const bool bKnown = nWord >= WORD_NUMBERS && nWord < WORD_COUNT;
        if (!bKnown) {
          m_fnSay(Quoted(sWord) + (nWord < WORD_NUMBERS ? " is not a number" : " is not known"));
        }
        const int n = Add(bKnown ? Rules::OP_COMPARE : Rules::OP_UNKNOWN);
        Node & node = (*m_pNodes)[n];
        node.eWhat = (eWord)nWord;
        node.nStat = nStat;
        node.nMin = nMin;
        node.nMax = nMax;
        return n;
      }

      if (nWord < WORD_NUMBERS) {
        const int n = Add(Rules::OP_COMPARE);
        Node & node = (*m_pNodes)[n];
        node.eWhat = (eWord)nWord;
        node.nMin = 1;
        node.nMax = kHighest;
        return n;
      }
      if (nWord < WORD_COUNT) {
        m_fnSay(Quoted(sWord) + " needs a comparison, as in " + sWord + ">0");
        return Add(Rules::OP_UNKNOWN);
      }
      if ((sWord.size() == 3 || sWord.size() == 4) && m_fnKnownCode(sWord)) {
        const int n = Add(Rules::OP_CODE);
        (*m_pNodes)[n].sCode = sWord;
        return n;
      }
      m_fnSay(Quoted(sWord) + " is not known");
      return Add(Rules::OP_UNKNOWN);
    }

    bool Range(int64_t & nMin, int64_t & nMax) {
      const std::string sHow = m_sToken;
      Next();
      int64_t n;
      if (!Number(n)) {
        return false;
      }
      if (sHow == "=" || sHow == "~" || sHow == ">=") nMin = n;
      if (sHow == "=" || sHow == "<=") nMax = n;
      if (sHow == ">") nMin = n + 1;
      if (sHow == "<") nMax = n - 1;
      if (sHow == "~") {
        if (m_eToken != OTHER || m_sToken != "-") {
          return false;
        }
        Next();
        return Number(nMax);
      }
      return true;
    }

    bool Number(int64_t & n) {
      const bool bMinus = m_eToken == OTHER && m_sToken == "-";
      if (bMinus) {
        Next();
      }
      if (m_eToken != NUMBER || m_sToken.size() > 12) {
        return false;
      }
      n = atoll(m_sToken.c_str());
      n = bMinus ? -n : n;
      Next();
      return true;
    }

    const std::string & m_s;
    const std::function<bool(const std::string &)> & m_fnKnownCode;
    const std::function<void(const std::string &)> & m_fnSay;
    std::vector<Node> * m_pNodes = nullptr;
    size_t m_nAt = 0;
    eToken m_eToken = END;
    std::string m_sToken;
    int m_nDepth = 0;
    bool m_bWrong = false;
};

void Rules::Read(const std::string & sText, const std::function<bool(const std::string &)> & fnKnownCode,
                 const std::function<void(const std::string &)> & fnSay) {
    m_aRules.clear();
    int nLine = 0, nSaid = 0;
    const std::function<void(const std::string &)> fnHere = [&](const std::string & s) {
      if (nSaid++ < kSaidMax) {
        fnSay("line " + std::to_string(nLine) + ": " + s);
      }
    };
    size_t nAt = !sText.compare(0, 3, "\xef\xbb\xbf") ? 3 : 0;
    while (nAt < sText.size()) {
      const size_t nEnd = std::min(sText.find('\n', nAt), sText.size());
      std::string sLine = sText.substr(nAt, nEnd - nAt);
      nAt = nEnd + 1;
      nLine++;
      sLine = Trim(sLine.substr(0, sLine.find("//")));
      if (sLine.empty()) {
        continue;
      }
      const size_t nOpen = sLine.find('['), nClose = sLine.find(']');
      const size_t nColon = nClose == std::string::npos ? nClose : sLine.find_first_not_of(" \t", nClose + 1);
      if (Trim(sLine.substr(0, nOpen)) != "ItemDisplay" || nOpen == std::string::npos || nColon == std::string::npos || sLine[nColon] != ':') {
        fnHere("this is not a rule: " + Quoted(sLine));
        continue;
      }
      if (m_aRules.size() >= kRulesMax) {
        fnHere("there are too many rules; the rest is left out");
        break;
      }

      Rule rule;
      const std::string sConditions = sLine.substr(nOpen + 1, nClose - nOpen - 1);
      Reader reader(sConditions, fnKnownCode, fnHere);
      reader.Conditions(rule.aNodes);
      // {...} alone is about the item's description and decides nothing either.
      const std::string sShown = Trim(sLine.substr(nColon + 1));
      rule.bContinue = sShown.find("%CONTINUE%") != std::string::npos || (!sShown.empty() && sShown.front() == '{' && sShown.find('}') >= sShown.size() - 1);
      rule.bHide = sShown.empty();
      m_aRules.push_back(std::move(rule));
    }
    if (nSaid > kSaidMax) {
      fnSay(std::to_string(nSaid - kSaidMax) + " more like these");
    }
}

bool Rules::Hides(const Item & item) const {
    enum { NO, UNSURE, YES };
    std::vector<uint8_t> aIs;
    bool bMightShow = false;
    for (const Rule & rule : m_aRules) {
      if (rule.bContinue) {
        continue;
      }
      aIs.assign(rule.aNodes.size(), UNSURE);
      for (size_t i = 0; i < rule.aNodes.size(); i++) {
        const Node & node = rule.aNodes[i];
        switch (node.eKind) {
          case OP_UNKNOWN:
            break;
          case OP_TRUE:
            aIs[i] = YES;
            break;
          case OP_CODE:
            aIs[i] = item.Code() == node.sCode ? YES : NO;
            break;
          case OP_COMPARE: {
            int64_t n = 0;
            const eAnswer eIs = item.Ask(node.eWhat, node.nStat, &n);
            if (eIs != ANSWER_UNKNOWN) {
              aIs[i] = eIs == ANSWER_VALUE && n >= node.nMin && n <= node.nMax ? YES : NO;
            }
            break;
          }
          case OP_NOT:
            aIs[i] = (uint8_t)(YES - aIs[node.nLeft]);
            break;
          case OP_AND:
            aIs[i] = std::min(aIs[node.nLeft], aIs[node.nRight]);
            break;
          case OP_OR:
            aIs[i] = std::max(aIs[node.nLeft], aIs[node.nRight]);
            break;
        }
      }

      const int nIs = aIs.empty() ? (int)UNSURE : aIs.back();
      if (nIs == YES) {
        return rule.bHide && !bMightShow;
      }
      bMightShow = bMightShow || (nIs == UNSURE && !rule.bHide);
    }
    return false;
}

} // namespace D2Client::UI::LootRules
