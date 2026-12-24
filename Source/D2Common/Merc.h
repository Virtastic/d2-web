#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2HirelingHireData;
struct D2MonSeqMonsterTbls;
struct D2UnitStrc;

#ifndef D2_DEFINED_D2HirelingHireData
#define D2_DEFINED_D2HirelingHireData
D2_PACKED_BEGIN struct __attribute__((packed)) D2HirelingHireData {
    int32_t nId;
    int32_t nLevel;
    int32_t nHp;
    int32_t nStrength;
    int32_t nDexterity;
    int32_t nCost;
    int32_t nExperience;
    int32_t nDefense;
    int32_t nMinDamage;
    int32_t nMaxDamage;
    int32_t nShare;
    int32_t nResists;
    int32_t nHireDescription;
    int32_t field13_0x34;
    int16_t field14_0x38;
}; D2_PACKED_END

#endif // D2_DEFINED_D2HirelingHireData
#ifndef D2_DEFINED_D2MercBaseStrc
#define D2_DEFINED_D2MercBaseStrc
struct D2MercBaseStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t nBaseAttackRating;
    uint32_t nBaseDefense;
};

#endif // D2_DEFINED_D2MercBaseStrc
#ifndef D2_DEFINED_D2MercDifficultyStrc
#define D2_DEFINED_D2MercDifficultyStrc
struct D2MercDifficultyStrc {
    int nExpModifier;
    int nArmorModifier;
    int nDamageModifier;
    int nResistMult;
    int nHealthMult;
    int nLifeModifier;
    int nDamageFinalMult;
};

#endif // D2_DEFINED_D2MercDifficultyStrc
#ifndef D2_DEFINED_D2MercQuaternaryStrc
#define D2_DEFINED_D2MercQuaternaryStrc
struct D2MercQuaternaryStrc {
    uint32_t nState;
    int nDefenseFlag;
    uint32_t nDamageBonus;
    uint32_t nArmorBonus;
    int nHealthBonus;
    int nDefenseBonus;
};

#endif // D2_DEFINED_D2MercQuaternaryStrc
#ifndef D2_DEFINED_D2MercQuinaryStrc
#define D2_DEFINED_D2MercQuinaryStrc
struct D2MercQuinaryStrc {
    uint32_t nAbility;
    int nHealthBonus;
    int nArmorBonus;
    uint32_t nSecondary;
    int field_10;
};

#endif // D2_DEFINED_D2MercQuinaryStrc
struct D2MercRolledStatsStrc {
    int nMercClass; // Merc class/variant (input, <4)
    uint32_t nSecDamage; // from Secondary table .damage
    uint32_t nTerArmor; // from Tertiary table .armor
    int nStateA; // Quaternary state (set when class<3)
    int nAbilityActiveFlag; // 1 if quinary ability id in [9,11]
    int nStateB; // Quaternary state (set when class>=3)
    int nSecArmor; // from Secondary .armor; += difficulty exp mod
    int nTerDefense; // from Tertiary .defense; += difficulty armor mod
    int nDefense; // base defense + bonuses; += difficulty damage mod
    int nQuatDamageBonus; // Quaternary damage bonus; *= difficulty resist mult
    int nQuatArmorBonus; // Quaternary armor bonus; *= difficulty health mult
    uint32_t nQuinAbility; // Quinary ability id
    int nQuinSecondary; // Quinary secondary; += difficulty life mod
    int nAttackRating; // base AR + bonuses; *= difficulty dmgFinal mult
    uint16_t wFlags; // bit0 set when quaternary defenseFlag==0
    uint16_t _pad3a; // padding
    int field_3C; // buffer tail (pHirelingList[15], unused here)
};

#ifndef D2_DEFINED_D2MercSecondaryStrc
#define D2_DEFINED_D2MercSecondaryStrc
struct D2MercSecondaryStrc {
    uint32_t nDamage;
    uint32_t nArmor;
    int nDefenseBonus;
    int nArmorBonus;
};

#endif // D2_DEFINED_D2MercSecondaryStrc
#ifndef D2_DEFINED_D2MercTertiaryStrc
#define D2_DEFINED_D2MercTertiaryStrc
struct D2MercTertiaryStrc {
    uint32_t nArmor;
    uint32_t nDefense;
    int nDefenseBonus;
    int nArmorBonus;
};

#endif // D2_DEFINED_D2MercTertiaryStrc
#ifndef D2_DEFINED_D2MercWeaponAnimMapStrc
#define D2_DEFINED_D2MercWeaponAnimMapStrc
struct D2MercWeaponAnimMapStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int32_t nAnimIndex;
    int32_t nWeaponClass;
};

#endif // D2_DEFINED_D2MercWeaponAnimMapStrc
#ifndef D2_DEFINED_D2MonSeqTxt
#define D2_DEFINED_D2MonSeqTxt
struct D2MonSeqTxt {
    short sequence;
    uint8_t mode;
    uint8_t frame;
    uint8_t dir;
    uint8_t event;
};

#endif // D2_DEFINED_D2MonSeqTxt
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Common::Merc {

extern D2MonSeqTxt gaPlayerSeqSacrifice1HT[7];
extern D2MonSeqTxt gaPlayerSeqJab[21];
extern D2MonSeqTxt gaPlayerSeqSacrificeStf[8];
extern D2MonSeqTxt gaPlayerSeqChastise[16];
extern D2MonSeqTxt gaPlayerSeqCharge[16];
extern D2MonSeqTxt gaPlayerSeqDefiance[6];
extern D2MonSeqTxt gaPlayerSeqInferno[16];
extern D2MonSeqTxt gaPlayerSeqStrafe[33];
extern D2MonSeqTxt gaPlayerSeqImpale[45];
extern D2MonSeqTxt gaPlayerSeqFend[32];
extern D2MonSeqTxt gaPlayerSeqWhirlwind[8];
extern D2MonSeqTxt gaPlayerSeqDoubleSwing[17];
extern D2MonSeqTxt gaPlayerSeqLightning[20];
extern D2MonSeqTxt gaPlayerSeqLeap[16];
extern D2MonSeqTxt gaPlayerSeqLeapAttack[104];
extern D2MonSeqTxt gaPlayerSeqDoubleThrow[12];
extern D2MonSeqTxt gaPlayerSeqDragonClaw[28];
extern D2MonSeqTxt gaPlayerSeqProjection[20];
extern D2MonSeqTxt gaPlayerSeqDragonTalon[20];
extern D2MonSeqTxt gaPlayerSeqArcticBlast[16];
extern D2MonSeqTxt gaPlayerSeqDragonBreath[17];
extern D2MonSeqTxt gaPlayerSeqDragonFlight[24];
extern D2MonSeqTxt gaPlayerSeqShapeshift[16];
extern D2MonSeqTxt gaPlayerSeqBladeFury[20];

struct D2MonSeqTxt * __stdcall GetSequenceTxt(struct D2UnitStrc * pUnit);
int32_t __stdcall GetCounter1(struct D2UnitStrc * pUnit);
int32_t __stdcall GetCounter2(struct D2UnitStrc * pUnit);
void __stdcall AnimGetSequenceFrameInfo(struct D2MonSeqTxt * pSeqData, int32_t nStartFrame, int32_t nEndFrame, uint32_t * pnMode, uint32_t * pnFrame, uint32_t * pnDirection, uint32_t * pnEvent);
void __stdcall AnimGetEventFrame(struct D2MonSeqTxt * pSeqData, int32_t nFrameIdx, int32_t * pnEvent);
uint16_t * __fastcall GetMercTypeString(uint32_t nIndex);
int32_t __fastcall GetMercAct(BOOL bIsExpansion, int32_t nClassId, uint16_t nMercNameId);
int32_t __stdcall GetBaseExperience(int32_t nLevel, int32_t nExpPerLevel);
uint32_t __stdcall GetReviveCost(struct D2UnitStrc * pUnit);
BOOL __fastcall RollMercStats(int32_t nVersion, struct D2UnitStrc * pUnit, int32_t nMercSeed, int32_t nAct, int32_t nDifficulty, struct D2HirelingHireData * pHireData);
// Deterministically rolls a hireling's combat stats from a
// seed. Inputs: nSeed (per-merc rng seed), pMercStats (in/out; nMercClass 0-3 selects merc type:
// Rogue/DesertMerc/IronWolf/Barbarian), nDifficulty (0-2). Seeds a D2SeedStrc and runs five
// RandomRandomNumberSelector rolls indexing the merc data tables (secondary/tertiary/quaternary/quinary) to
// populate attack rating, defense, damage/armor bonuses, state(s) (nStateA for class<3 else nStateB), and
// quinary ability/secondary (sets nAbilityActiveFlag for ability ids 9-11). Finally applies the
// per-difficulty modifier table. Returns 1 on success, 0 if seed/ptr null, difficulty>=3, or merc class>=4.
uint32_t __fastcall GenerateStatsFromSeed(int32_t nSeed, struct D2MercRolledStatsStrc * pMercStats, uint8_t nDifficulty);
// 2 internal functions (defined in .cpp)

} // namespace D2Common::Merc