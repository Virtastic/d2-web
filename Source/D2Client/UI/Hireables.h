#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct DC6;

#ifndef D2_DEFINED_D2HireablesListStrc
#define D2_DEFINED_D2HireablesListStrc
struct D2HireablesListStrc {
    struct DC6 * pIcon;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
};

#endif // D2_DEFINED_D2HireablesListStrc
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Client::UI::Hireables {

extern struct D2HireablesListStrc * gpHireablesList;

uint32_t __stdcall IsNotInMercPurchaseMode();
void __stdcall LoadClassIcons();
void __stdcall FreeHireablesList();
void __fastcall InitHealthBarColors(int32_t nForce);
void __stdcall UnsetHealthBarInit();
void __stdcall DrawSummonCount(int32_t nSummonCount, int32_t nDrawPositionX);
struct DC6 * __fastcall GetRosterIcon(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t * pRosterGUID, uint32_t * pFlagOut);
void __stdcall DrawOverlayPetsAndPartyMembers();
void __stdcall InputHireableInteract(struct D2UIMouseMsgStrc * pMsg);
int32_t __stdcall CheckItemCanEquipToHireling(int32_t bPlaySound);
void __stdcall InputHireableHireClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall HandleHirelingTooltipHoverTimer(struct D2UIMouseMsgStrc * pMsg);
void __stdcall ToggleHirelingIconsVisibility();
void __stdcall InputHireableLongPress(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InitHirelingIconsUI();
void __stdcall DrawHireableIcons();
// 10 internal functions (defined in .cpp)

} // namespace D2Client::UI::Hireables