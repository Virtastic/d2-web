#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2SCmdAddToMercenaryListStrc;
struct D2SCmdNpcHailStartStrc;
struct D2UnitStrc;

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
namespace D2Client::UI::npcmenu::Merc {

void __fastcall AddMercForHireToGlobalList(struct D2SCmdAddToMercenaryListStrc * pPacket);
void __fastcall SCmdInitMercenaryList(char * pBytes);
struct D2BitBufferStrc * __stdcall GetGameQuestRecord();
void __fastcall SetSelectedMercIndex(uint16_t wMercNameId);
void __fastcall MercItemFoundCallback(struct D2UnitStrc * pUnit);
void __fastcall HandleMercListPacket(struct D2SCmdNpcHailStartStrc * pPacket);
void __stdcall ResurrectMerc();
int __stdcall ShowMercResurrectDialog();
void __fastcall ClearHireInventory(struct D2UnitStrc * pUnit);

} // namespace D2Client::UI::npcmenu::Merc