#include "Source/D2Client/UI/LootFilter.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <string>
#include <unordered_map>

#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/UI/LootRules.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Game/Player/AutoGold.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Headers/d2_enums.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Win32Posix/WebHost.h"

namespace D2Client::UI::LootFilter {

namespace {

using namespace LootRules;
namespace Items = D2Common::ITEMS::Items;

constexpr size_t kTextMax = 256 * 1024;
constexpr size_t kJudgedMax = 2000;  // items remembered

Rules gRules;
uint32_t gnSeen = 0;  // the page's word as last looked at
bool gbGoldOffered = false;
uint32_t gnGoldSent = 0;

// What was decided for an item, until something it depends on is different.
struct Judged {
    uint32_t nClass, nFlags;
    int nPlayerLevel, nDifficulty;
    bool bHide;
};
std::unordered_map<uint32_t, Judged> gJudged;

int64_t Stat(D2UnitStrc * pUnit, int nStat) {
    const int64_t n = D2Common::Stats::StatsEx::StatsGetCurrentStat(pUnit, (eD2UnitStat)nStat, 0);
    return nStat >= UNITSTAT_hitpoints && nStat <= UNITSTAT_maxstamina ? n >> 8 : n;
}

class GroundItem : public Item {
public:
    explicit GroundItem(D2UnitStrc * pItem) : m_pItem(pItem), m_pTxt(D2Common::DATATBLS::ItemTbls::ItemsGetLine(UnitGetClass(pItem))) {
      for (int i = 0; m_pTxt && i < 4; i++) {
        const char c = (char)((uint32_t)m_pTxt->dwCode >> i * 8);
        if (c && c != ' ') {
          m_sCode += c;
        }
      }
      m_eQuality = Items::GetItemQuality(pItem);
    }

    const D2ItemsTxt * Txt() const { return m_pTxt; }
    const std::string & Code() const override { return m_sCode; }

    int RuneNumber() const { return Is(ITEMTYPE_Rune) && m_sCode.size() == 3 ? atoi(m_sCode.c_str() + 1) : 0; }

    eAnswer Ask(eWord eWhat, int nStat, int64_t * pValue) const override {
      if (eWhat < WORD_NUMBERS) {
        *pValue = YesOrNo(eWhat);
        return ANSWER_VALUE;
      }
      switch (eWhat) {
        case WORD_SOCK:
          *pValue = Items::GetSocketsCount(m_pItem);
          return ANSWER_VALUE;
        case WORD_GOLD:
          *pValue = Stat(m_pItem, UNITSTAT_gold);
          return Items::GetItemDataType(m_pItem) == ITEMTYPE_Gold ? ANSWER_VALUE : ANSWER_NONE;
        case WORD_RUNE:
          *pValue = RuneNumber();
          return *pValue ? ANSWER_VALUE : ANSWER_NONE;
        case WORD_GEM:
          for (int i = 0; i < 5; i++) {
            if (Is((eD2ItemTypes)(ITEMTYPE_ChippedGem + i))) {
              *pValue = i + 1;
              return ANSWER_VALUE;
            }
          }
          return ANSWER_NONE;
        case WORD_ILVL:
          *pValue = Items::GetItemDataItemLevel(m_pItem);
          return ANSWER_VALUE;
        case WORD_CLVL:
          *pValue = PlayerLevel();
          return ANSWER_VALUE;
        case WORD_DIFF:
          *pValue = GAME::Game::GetDificulity();
          return ANSWER_VALUE;
        case WORD_QTY:
          *pValue = Stat(m_pItem, UNITSTAT_quantity);
          return ANSWER_VALUE;
        case WORD_DEF:
          *pValue = Stat(m_pItem, UNITSTAT_armorclass);
          return ANSWER_VALUE;
        default:
          break;
      }

      // The rest is what identifying tells.
      if (!Flag(ITEMFLAG_IDENTIFIED)) {
        return ANSWER_UNKNOWN;
      }
      const auto fnStat = [this](int n) { return Stat(m_pItem, n); };
      switch (eWhat) {
        case WORD_ED:
          *pValue = std::max({fnStat(UNITSTAT_item_armor_percent), fnStat(UNITSTAT_item_maxdamage_percent), fnStat(UNITSTAT_item_mindamage_percent)});
          break;
        case WORD_RES:
          *pValue = std::min({fnStat(UNITSTAT_fireresist), fnStat(UNITSTAT_coldresist), fnStat(UNITSTAT_lightresist), fnStat(UNITSTAT_poisonresist)});
          break;
        case WORD_FRES: *pValue = fnStat(UNITSTAT_fireresist); break;
        case WORD_CRES: *pValue = fnStat(UNITSTAT_coldresist); break;
        case WORD_LRES: *pValue = fnStat(UNITSTAT_lightresist); break;
        case WORD_PRES: *pValue = fnStat(UNITSTAT_poisonresist); break;
        case WORD_LIFE: *pValue = fnStat(UNITSTAT_maxhp); break;
        case WORD_MANA: *pValue = fnStat(UNITSTAT_maxmana); break;
        case WORD_STR: *pValue = fnStat(UNITSTAT_strength); break;
        case WORD_DEX: *pValue = fnStat(UNITSTAT_dexterity); break;
        case WORD_FCR: *pValue = fnStat(UNITSTAT_item_fastercastrate); break;
        case WORD_FHR: *pValue = fnStat(UNITSTAT_item_fastergethitrate); break;
        case WORD_FBR: *pValue = fnStat(UNITSTAT_item_fasterblockrate); break;
        case WORD_IAS: *pValue = fnStat(UNITSTAT_item_fasterattackrate); break;
        case WORD_FRW: *pValue = fnStat(UNITSTAT_item_fastermovevelocity); break;
        case WORD_MFIND: *pValue = fnStat(UNITSTAT_item_magicbonus); break;
        case WORD_GFIND: *pValue = fnStat(UNITSTAT_item_goldbonus); break;
        case WORD_ALLSK: *pValue = fnStat(UNITSTAT_item_allskills); break;
        case WORD_STAT:
          if (nStat < 0 || nStat >= 359) {  // the statistics 1.14d has
            return ANSWER_NONE;
          }
          *pValue = fnStat(nStat);
          break;
        default:
          return ANSWER_UNKNOWN;
      }
      return ANSWER_VALUE;
    }

    static int PlayerLevel() {
      D2UnitStrc * pPlayer = UNIT::Player::GetPlayerUnitUI();
      return pPlayer ? (int)Stat(pPlayer, UNITSTAT_level) : 0;
    }

private:
    bool Is(eD2ItemTypes eType) const { return Items::ITEMSIsA(m_pItem, eType) != 0; }
    bool Flag(uint32_t eFlag) const { return Items::CheckItemFlag(m_pItem, (eD2ItemFlag)eFlag, __LINE__, const_cast<char*>(__FILE__)) != 0; }

    // 1 normal, 2 exceptional, 3 elite; 0 for what has no such versions.
    int Grade() const {
      if (!m_pTxt || !(Is(ITEMTYPE_Weapon) || Is(ITEMTYPE_AnyArmor))) {
        return 0;
      }
      return m_pTxt->dwCode == m_pTxt->dwUltraCode ? 3 : m_pTxt->dwCode == m_pTxt->dwUberCode ? 2 : 1;
    }

    bool YesOrNo(eWord eWhat) const {
      switch (eWhat) {
        case WORD_INF: return m_eQuality == QUALITY_LOW;
        case WORD_NMAG: return m_eQuality <= QUALITY_SUPERIOR && !Flag(ITEMFLAG_RUNEWORD);
        case WORD_SUP: return m_eQuality == QUALITY_SUPERIOR;
        case WORD_MAG: return m_eQuality == QUALITY_MAGIC;
        case WORD_SET: return m_eQuality == QUALITY_SET;
        case WORD_RARE: return m_eQuality == QUALITY_RARE;
        case WORD_UNI: return m_eQuality == QUALITY_UNIQUE;
        case WORD_CRAFT: return m_eQuality == QUALITY_CRAFTED;
        case WORD_NORM: return Grade() == 1;
        case WORD_EXC: return Grade() == 2;
        case WORD_ELT: return Grade() == 3;
        case WORD_ETH: return Flag(ITEMFLAG_ETHEREAL);
        case WORD_ID: return Flag(ITEMFLAG_IDENTIFIED);
        case WORD_RW: return Flag(ITEMFLAG_RUNEWORD);
        case WORD_WEAPON: return Is(ITEMTYPE_Weapon);
        case WORD_ARMOR: return Is(ITEMTYPE_AnyArmor);
        case WORD_HELM: return Is(ITEMTYPE_Helm);
        case WORD_CHEST: return Is(ITEMTYPE_Armor);
        case WORD_SHIELD: return Is(ITEMTYPE_AnyShield);
        case WORD_GLOVES: return Is(ITEMTYPE_Gloves);
        case WORD_BOOTS: return Is(ITEMTYPE_Boots);
        case WORD_BELT: return Is(ITEMTYPE_Belt);
        case WORD_CIRC: return Is(ITEMTYPE_Circlet);
        case WORD_AXE: return Is(ITEMTYPE_Axe);
        case WORD_MACE: return Is(ITEMTYPE_Mace) || Is(ITEMTYPE_Club) || Is(ITEMTYPE_Hammer);
        case WORD_SWORD: return Is(ITEMTYPE_Sword);
        case WORD_DAGGER: return Is(ITEMTYPE_Knife);
        case WORD_THROWING: return Is(ITEMTYPE_ThrowingKnife) || Is(ITEMTYPE_ThrowingAxe);
        case WORD_JAV: return Is(ITEMTYPE_Javelin);
        case WORD_SPEAR: return Is(ITEMTYPE_Spear);
        case WORD_POLEARM: return Is(ITEMTYPE_Polearm);
        case WORD_BOW: return Is(ITEMTYPE_Bow);
        case WORD_XBOW: return Is(ITEMTYPE_Crossbow);
        case WORD_STAFF: return Is(ITEMTYPE_Staff);
        case WORD_WAND: return Is(ITEMTYPE_Wand);
        case WORD_SCEPTER: return Is(ITEMTYPE_Scepter);
        case WORD_CLAW: return Is(ITEMTYPE_HandtoHand) || Is(ITEMTYPE_HandtoHand2);
        case WORD_ORB: return Is(ITEMTYPE_Orb);
        case WORD_JEWELRY: return Is(ITEMTYPE_Ring) || Is(ITEMTYPE_Amulet);
        case WORD_CHARM: return Is(ITEMTYPE_Charm);
        case WORD_JEWEL: return Is(ITEMTYPE_Jewel);
        case WORD_QUIVER: return Is(ITEMTYPE_BowQuiver) || Is(ITEMTYPE_CrossbowQuiver);
        case WORD_POTION: return Is(ITEMTYPE_Potion) || Is(ITEMTYPE_MissilePotion);
        case WORD_KEY: return Is(ITEMTYPE_Key);
        case WORD_SCROLL: return Is(ITEMTYPE_Scroll);
        default: return false;
      }
    }

    D2UnitStrc * m_pItem;
    D2ItemsTxt * m_pTxt;
    std::string m_sCode;
    int m_eQuality;
};

void ReadRules() {
    std::string sText;
    FILE * pFile = fopen("/loot.txt", "rb");
    if (pFile) {
      char a[4096];
      size_t n;
      while (sText.size() < kTextMax && (n = fread(a, 1, sizeof(a), pFile))) {
        sText.append(a, std::min(n, kTextMax - sText.size()));
      }
      fclose(pFile);
    }
    gJudged.clear();
    gRules.Read(sText, [](const std::string & sCode) {
      uint32_t dwCode = 0x20202020;
      memcpy(&dwCode, sCode.data(), std::min(sCode.size(), sizeof(dwCode)));
      int nClass;
      return D2Common::DATATBLS::ItemTbls::ConvertItemCodeToClassIdAndGetItemsTxtLine(dwCode, &nClass) != nullptr;
    }, [](const std::string & s) { fprintf(stderr, "loot: %s\n", s.c_str()); });
    fprintf(stderr, "loot: %d rules\n", (int)gRules.Count());
}

} // namespace

void Poll() {
#if defined(__EMSCRIPTEN__)
    const uint32_t nNow = WebHost_Loot();
    if (nNow >> 1 != gnSeen >> 1) {
      ReadRules();
    }
    gnSeen = nNow;
    if (gbGoldOffered && (nNow & 1) != gnGoldSent) {
      gnGoldSent = nNow & 1;
      GAME::Msg::D2GSSendShortShortShort(0x4f, D2Game::PLAYER::AutoGold::BUTTON_CHOICE, 0, (int16_t)gnGoldSent);
    }
#endif
}

void Reset() {
    gbGoldOffered = false;
    gJudged.clear();  // another game's items have the same numbers
}

void OnGoldOffer() {
    gbGoldOffered = true;
    gnGoldSent = 0;
}

bool Hides(D2UnitStrc * pItem) {
    if (!gRules.Count()) {
      return false;
    }
    const uint32_t nId = UnitGetId(pItem);
    const Judged now = {(uint32_t)UnitGetClass(pItem), (uint32_t)Items::GetItemDataD2ItemFlag(pItem), GroundItem::PlayerLevel(), GAME::Game::GetDificulity(), false};
    const auto it = gJudged.find(nId);
    if (it != gJudged.end() && it->second.nClass == now.nClass && it->second.nFlags == now.nFlags &&
        it->second.nPlayerLevel == now.nPlayerLevel && it->second.nDifficulty == now.nDifficulty) {
      return it->second.bHide;
    }
    if (gJudged.size() >= kJudgedMax) {
      gJudged.clear();
    }
    Judged & judged = gJudged[nId];
    judged = now;
    const GroundItem item(pItem);
    judged.bHide = item.Txt() && !item.Txt()->bQuest && gRules.Hides(item);
    return judged.bHide;
}

int RuleCount() { return (int)gRules.Count(); }
bool GoldOffered() { return gbGoldOffered; }

} // namespace D2Client::UI::LootFilter
