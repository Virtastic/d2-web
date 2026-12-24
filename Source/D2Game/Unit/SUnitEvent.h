#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DamageStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2Skills;
#ifndef D2_DEFINED_FN_D2ItemStatCostItemEventFunc
#define D2_DEFINED_FN_D2ItemStatCostItemEventFunc
typedef BOOL (__fastcall *D2ItemStatCostItemEventFunc)(::SGAMEDATA * pGame, uint32_t nUnitEvent, struct D2UnitStrc * pAttacker, struct D2UnitStrc * pTarget, struct D2DamageStrc * pDamage, eD2Skills eSkill, int nSkillLvl);
#endif

#ifndef D2_DEFINED_D2SUnitEventStrc
#define D2_DEFINED_D2SUnitEventStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SUnitEventStrc {
    uint8_t nUnitEvent;
    uint8_t field_0x1;
    uint16_t nFlags;
    int32_t nQueueNo; // 0 = one-shot, freed after dispatch
    int32_t nOwnerKey; // integer match key: unit GUID, packed stat id or row id, per registering caller
    eD2Skills eSkill; // callback arg 6: skill id, or packed stat id (layer<<16|stat) for item-stat events
    int32_t nSkillLevel; // callback arg 7
    BOOL (__fastcall *fpItemEventFunc)(::SGAMEDATA *, uint32_t, struct D2UnitStrc *, struct D2UnitStrc *, struct D2DamageStrc *, eD2Skills, int);
    struct D2SUnitEventStrc * pPrev; // back link toward the list head
    struct D2SUnitEventStrc * pNext; // forward link
}; D2_PACKED_END

#endif // D2_DEFINED_D2SUnitEventStrc
namespace D2Game::UNIT::SUnitEvent {

void __fastcall FreeAllEvents(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
struct D2SUnitEventStrc * __fastcall Alloc(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint8_t nUnitEvent, eD2Skills eSkill, int32_t nSkillLevel, D2ItemStatCostItemEventFunc fpItemEventFunc, int32_t nQueueNo, int32_t nOwnerKey);
void __fastcall RemoveEventsByQueueAndOwner(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int32_t nQueueNo, int32_t nOwnerKey);
struct D2SUnitEventStrc * __fastcall FindByCallbackParams(::SGAMEDATA * pGameStrc, struct D2UnitStrc * pUnit, int32_t nQueueNo, int32_t nOwnerKey, eD2Skills eSkill);
int32_t __fastcall DispatchEventsByType(::SGAMEDATA * pGame, uint32_t eEventType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOtherUnit, struct D2DamageStrc * pDamage);

} // namespace D2Game::UNIT::SUnitEvent