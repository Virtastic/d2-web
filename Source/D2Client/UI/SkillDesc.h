#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2Common.h"

// Forward declarations
struct D2ItemStatCostTxt;
struct D2MonTypeTxt;
struct D2QuestLogStrc;
struct D2SkillDescTxt;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2UnitStrc;
typedef uint32_t eD2ElementalDamageTypeDWORD;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
#ifndef D2_DEFINED_FN_pfnSkillDescWeaponDmgCalc
#define D2_DEFINED_FN_pfnSkillDescWeaponDmgCalc
typedef void (__fastcall *pfnSkillDescWeaponDmgCalc)(struct D2UnitStrc * pUnit, int * pnMinDamage, uint32_t * pnOut1, int32_t * pnElemType, uint32_t nBonusPct, int32_t nSkillLevel, struct D2SkillStrc * pSkill, uint32_t dwUnused, struct D2UnitStrc * pUnit2);
#endif

#ifndef D2_DEFINED_D2ElemDmgStatTripleStrc
#define D2_DEFINED_D2ElemDmgStatTripleStrc
struct D2ElemDmgStatTripleStrc {
    int nMinDamageStat;
    int nMaxDamageStat;
    int nMasteryStat;
};

#endif // D2_DEFINED_D2ElemDmgStatTripleStrc
#ifndef D2_DEFINED_D2GemsTxt
#define D2_DEFINED_D2GemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2GemsTxt {
    char name[32]; // binfields FIELDTYPE_ASCII
    char letter[6]; // binfields FIELDTYPE_ASCII
    uint8_t field_0x26;
    uint8_t field_0x27;
    int code; // binfields FIELDTYPE_CODE_INT
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    char nummods; // binfields FIELDTYPE_CHAR
    char transform; // binfields FIELDTYPE_CHAR
    D2MagixAffixModStrc aWeaponMods[3]; // binfields FIELDTYPE_NAME_INT
    D2MagixAffixModStrc aHelmMods[3]; // binfields FIELDTYPE_NAME_INT
    D2MagixAffixModStrc aShieldMods[3]; // binfields FIELDTYPE_NAME_INT
}; D2_PACKED_END

#endif // D2_DEFINED_D2GemsTxt
#ifndef D2_DEFINED_D2MonStatsInitStrc
#define D2_DEFINED_D2MonStatsInitStrc
struct D2MonStatsInitStrc {
    int nMinHP;
    int nMaxHP;
    int nAC;
    int nTH; // to-hit, rewritten by each attack group (flags 0x8/0x10/0x20)
    int nExp;
    int nA1MinD;
    int nA1MaxD;
    int nA2MinD;
    int nA2MaxD;
    int nS1MinD;
    int nS1MaxD;
    int nElMinD;
    int nElMaxD;
    int nElDur;
};

#endif // D2_DEFINED_D2MonStatsInitStrc
#ifndef D2_DEFINED_D2SkillChargeDescStrc
#define D2_DEFINED_D2SkillChargeDescStrc
struct D2SkillChargeDescStrc {
    int32_t nFileIndex; // matched against the item file index and tested as a stat id (6..11 are >>8 shifted)
    int32_t nDescFunc;
    uint16_t wDescStrPos; // string id when the value is positive
    uint16_t wDescStrNeg; // string id when the value is negative
    int32_t nDescVal;
};

#endif // D2_DEFINED_D2SkillChargeDescStrc
union SKILLDESC_DrawSkillDmgProgressive_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2SkillDescTxt * pSkillDescTxt;
    int32_t nElemColorIdx;
};

namespace D2Client::UI::SkillDesc {

struct D2QuestLogStrc * __fastcall InitMissileBuffers(struct D2QuestLogStrc * pQuestLog);
struct D2MonTypeTxt * __fastcall GetMonTypeLine(int32_t nMonType);
void __fastcall DamageToUndeadText(struct D2UnitStrc * pUnit, short * pwszOutputBuffer, int32_t nMaxBufferSize);
BOOL __stdcall CalcStatGroupMinMax(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nGroupValue, struct D2ItemStatCostTxt * pItemStatCostTxt, BOOL * pbIsFirstInGroup);
void __fastcall BuildStatBuffDesc(struct D2UnitStrc * pUnit, uint16_t * wszOutputBuffer, int32_t nMaxBufferSize, int32_t bIncludeUndeadDamage, eD2States eState, eD2States eState2, uint32_t eStatListFlags, int32_t bAppendNewline);
void __fastcall AppendStatBuffText(struct D2UnitStrc * pUnit, uint16_t * wszOutputBuffer, int32_t nMaxBufferSize, int32_t bAppendNewline, uint16_t * wszPrefixText);
void __fastcall AppendItemBuffText(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, uint16_t * wszOutputBuffer, int32_t nMaxBufferSize);
void __fastcall AppendSetBonusTextByStateValue(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint16_t * wszOutputBuffer, int32_t nMaxBufferSize);
void __fastcall FormatMagicPrefixDesc(struct D2UnitStrc * pUnit, struct D2GemsTxt * pD2MagicAffixTxt, uint32_t nMagicAffixId, uint16_t * wszText1, int32_t nMaxBufferSize, uint16_t * wszText2);
void __fastcall FormatMagicSuffixDesc(struct D2UnitStrc * pUnit, struct D2GemsTxt * pD2MagicAffixTxt, uint32_t nMagicAffixId, uint16_t * wszText1, int32_t nMaxBufferSize, uint16_t * wszText2);
void __fastcall BuildMagicAffixDesc(struct D2UnitStrc * pUnit, uint16_t * wszText, int32_t nMaxBufferSize);
uint16_t __fastcall GetStatNameString(int32_t nSkillId, int32_t nStatOffset);
int32_t __stdcall GetAuraBonusDamage();
int __stdcall AccumulateAuraBonusDmg(struct D2UnitStrc * pUnit, int * pnMinDmgAcc, int * pnMaxDmgAcc, uint32_t * pdwElemColorOut);
int __stdcall CalcElemDamageRange(struct D2UnitStrc * pUnit, int * pnMinDamage, int * pnMaxDamage, uint32_t * pnColor, struct D2SkillStrc * pSkill);
void __fastcall CalcAttackRateForWeapon(struct D2UnitStrc * pUnit, int * pnAttackRate, uint32_t * pnColor, int32_t * pnValue, uint32_t dwUnused, int32_t nSkillLevel, struct D2SkillStrc * pSkill, uint32_t dwUnused2, struct D2UnitStrc * pUnit2);
void __fastcall CalcEquippedAttackRate(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t * pnMinDamage, int32_t * pnMinColor, int32_t * pnMaxDamage, int32_t * pnMaxColor);
void __fastcall CalcCompareAttackRate(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t * pnMinDamage, int32_t * pnMinColor, int32_t * pnMaxDamage, int32_t * pnMaxColor);
void __fastcall CalcDualWieldWithAR(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t * pnMinDamage, int32_t * pnMinColor, int32_t * pnMaxDamage, int32_t * pnMaxColor);
void __fastcall CalcDualWieldWithARState(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t * pnMinDamage, int32_t * pnMinColor, int32_t * pnMaxDamage, int32_t * pnMaxColor);
void __fastcall CalcDualWieldSimple(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t * pnMinDamage, int32_t * pnMinColor, int32_t * pnMaxDamage, int32_t * pnMaxColor);
void __fastcall DrawDamageWithRange(struct D2UnitStrc * pUnit, int * pnMinDamage, int * pnMaxDamage, int32_t * pnColor, int32_t nDamagePctBonus, int32_t nFlatDamageBonus, struct D2SkillStrc * pSkill, uint32_t nSrcDamage, struct D2UnitStrc * pUnit2);
void __fastcall DrawTwoLineText(uint16_t * wszText1, uint16_t * wszText2, int32_t nXLeft, int32_t nYBase, int32_t nXRight, int32_t dwColor1, int32_t dwColor2);
void __fastcall DrawSkillDmgElemental(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgWithElem(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgType1(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgType2(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgType3(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgBasic(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall CalcAuraDamageRange(struct D2UnitStrc * pUnit, int * pnMinDamage, int * pnMaxDamage, int32_t * pElemType, int32_t nAuraBonusPct, uint32_t dwUnused, struct D2SkillStrc * pSkill, uint32_t dwUnused2, struct D2UnitStrc * pUnit2);
void __fastcall DrawSkillDmgAura(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgAuraElem(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgDualWield(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgComplex(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgElem2H(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgElem2H2(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgRanged(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgSimple(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgPoisonRange(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgBow(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgThrow(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgKick(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgFist(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgTrap(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgConversion(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgSummon(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgProgressive(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
void __fastcall DrawSkillDmgProgElem(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nXLeft, int32_t nY, int32_t nXRight);
BOOL __stdcall DescLineFormatMonster(uint16_t * wszText, struct D2SkillsTxt * pSkillsTxt, int32_t nSkillLevel, int32_t nMaxDmgBonus);
void __stdcall DescLineBonusList(int nChargedSkill, uint16_t wLabelStringId);
int __stdcall HasAnyClassSkill(struct D2UnitStrc * pUnit);
void __fastcall DrawSkillInfo(struct D2UnitStrc * pPlayerUnit, struct D2SkillStrc * pActiveSkill, int32_t nLayoutIndex);
void __fastcall DrawStatDamage(struct D2UnitStrc * pUnit);
BOOL __fastcall GetSkillBonusText(struct D2UnitStrc * pUnit, int32_t bLeftSkill);
BOOL __fastcall ProcessDescLine(struct D2UnitStrc * pUnit, uint16_t * pwszOutput, struct D2SkillsTxt * pSkillsTxt, eD2Skills eSkill, int32_t nSkillLevel, int32_t nCalcIndex, int32_t nDescLineIndex, int nColor);
void __fastcall BuildSkillTooltip(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t nCalcIndex, int32_t nScreenX, int32_t nScreenY);
void __fastcall BuildSkillTooltipNoMaxLevelCheck(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t nCalcIndex, int32_t nScreenX, int32_t nScreenY);
void __fastcall BuildSkillShortTooltip(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t nCalcIndex, int32_t nColor, int32_t nScreenX, int32_t nScreenY);
// 69 internal functions (defined in .cpp)

} // namespace D2Client::UI::SkillDesc