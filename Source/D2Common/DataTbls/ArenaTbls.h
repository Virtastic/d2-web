#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArenaTxt;
struct D2PoolManagerStrc;

#ifndef D2_DEFINED_D2ArenaTxt
#define D2_DEFINED_D2ArenaTxt
struct D2ArenaTxt {
    int dwSuicide;
    int dwPlayerKill;
    int dwPlayerKillPercent;
    int dwMonsterKill;
    int dwPlayerDeath;
    int dwPlayerDeathPercent;
    int dwMonsterDeath;
};

#endif // D2_DEFINED_D2ArenaTxt
#ifndef D2_DEFINED_D2CharItemStrc
#define D2_DEFINED_D2CharItemStrc
struct D2CharItemStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int dwItemCode;
    char nBodyLoc;
    uint8_t nItemCount;
    uint8_t field_0x6;
    uint8_t field_0x7;
};

#endif // D2_DEFINED_D2CharItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CharTemplateTxt {
    char Name[29];
    char NameNul; // the NUL CompileTxt writes after column Name
    uint8_t _class; // CharTemplate.txt column 'class' - character class id, linked through pTxtPlayerClassLink (FIELDTYPE_CODE_CHAR). Underscore-prefixed: 'class' is a C++ keyword.
    uint8_t level;
    char act;
    char str;
    char dex;
    char _int; // CharTemplate.txt column 'int' - the stat D2 displays as Energy (UNITSTAT_energy); a Diablo 1 Magic/Intelligence holdover. Underscore-prefixed: 'int' is a C++ keyword.
    char vit;
    char Mana;
    char Hitpoints;
    char ManaRegenBonus;
    char Velocity;
    char AttackRate;
    char OtherRate;
    uint8_t field_0x2b;
    int RightSkill;
    int Skill[9];
    int SkillLevel[9];
    D2CharItemStrc pItems[15];
}; D2_PACKED_END

namespace D2Common::DATATBLS::ArenaTbls {

struct D2ArenaTxt * __fastcall GetArenaTxtRecord(int32_t nArenaType);
uint32_t __fastcall GetClassFromCharTemplateTxt(int32_t nTemplate, int32_t nLevel);
// In: pMemory pool.
void __fastcall LoadArenaTxt(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeArenaTxt();
void __fastcall LoadCharTemplateTxt(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeCharTemplateTxt();
// Returns sgpTxtCharTemplate[sgCharTemplateLevelIndex[nLevelIndex] + nTemplate - 1]; halts when nTemplate < 1 and past nTxtCharTemplateSize.
struct D2CharTemplateTxt * __fastcall CharTemplateGetLine(int nTemplate, int nLevelIndex);
// 1 internal function (defined in .cpp)

} // namespace D2Common::DATATBLS::ArenaTbls