#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct DC6;
typedef uint32_t GLOBALPALLETE;
typedef uint32_t eD2Skills;

#ifndef D2_DEFINED_D2ClassIconWithNameStrc
#define D2_DEFINED_D2ClassIconWithNameStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClassIconWithNameStrc {
    struct DC6 * pD2Archive;
    char szSpelliconPath[30];
}; D2_PACKED_END

#endif // D2_DEFINED_D2ClassIconWithNameStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SpellSelGridIndexStrc {
    uint8_t nCount;
    int dwTmp;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SpellSelGridRegionStrc
#define D2_DEFINED_D2SpellSelGridRegionStrc
struct D2SpellSelGridRegionStrc {
    int aSkillGrid[60];
    int aSkillGridRow2[60];
    int aLeftHandSlots[60];
    int aRightHandSlots[60];
    uint8_t sGridIndex[5];
    uint8_t pad_3c0[3]; // Padding: the object runs 968 bytes to gSpellSelectionSkillIDs
};

#endif // D2_DEFINED_D2SpellSelGridRegionStrc
namespace D2Client::UI::SpellSel {

void __stdcall Init();
void __stdcall Shutdown();
struct DC6 * __fastcall ArchiveLoadSpellsClassSkillicon(short * pSkillId);
void __fastcall SetMouseHandFlag(BOOL bLeftHand);
int32_t __fastcall GetSkillPalette(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
void __fastcall DrawSkillTooltip(short * pSkillId, int32_t bShowExpanded, int32_t nSkillDescId, int32_t nStatId, int32_t nIconX, int32_t nIconY);
void __fastcall DrawKeyBindingText(int32_t nCmdIndex, int32_t nX, int32_t nY, int32_t dwColor);
void __thiscall DrawSkillLevel(int32_t pThis, int32_t nScreenX, int32_t nIconY);
void __fastcall DrawSkillIconWithQuantity(struct DC6 * pDC6, short * pSkillId, int32_t nSkillId, int32_t nQuantity, GLOBALPALLETE nGlobalPaletteShift, int32_t nSkillIdSlot, int32_t nIconX, int32_t bIsLeftHand);
void __fastcall DrawSkillIcon(short * pSkillId, int32_t nSlotIndex, int32_t nSkillId, GLOBALPALLETE nGlobalPaletteShift, int32_t nIconX, int32_t nIconY, int32_t bIsLeftHand);
int __fastcall FindChargedSkill1(struct D2UnitStrc * pUnit, int32_t nTargetSkillId);
int __fastcall FindChargedSkill2(struct D2UnitStrc * pUnit, int32_t nTargetSkillId);
int __fastcall FindChargedSkill3(struct D2UnitStrc * pUnit, int32_t nTargetSkillId);
int __fastcall FindChargedSkill4(struct D2UnitStrc * pUnit, int32_t nTargetSkillId);
void __stdcall InputSpellSelectClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall ClearChargedSkillBindings();
void __fastcall HandleSkillSelection(int32_t nSlotIndex);
void __fastcall ActivateSkillSlot(int32_t nSlot);
void __fastcall SetSkillSlot(int32_t nSlotIndex, int32_t nSkillId, int32_t nRightHandBinding, int32_t nOwnerGUID);
void __fastcall DrawSkillRequirementTooltip(short * pwSkillId, int32_t bMouseOverIn, uint32_t nChargeCount, int32_t nScreenX, int32_t nBoxBottomY);
void __fastcall DrawSkillGrid(struct D2UnitStrc * pUnit, int32_t nGridStartX, BOOL bWeaponSwap, BOOL bShowTooltips, BOOL bChargedOnly);
void __fastcall CycleRightHandSkills(int32_t nSteps);
void __stdcall DrawAllSkillGrids();
void __stdcall ClearWaitingForSkillFlag2();
int __stdcall IsWaitingForSkill();
void __stdcall ArchiveLoadSpellsClassSkilltree();
void __stdcall FreeSkilltreeGraphic();
void __stdcall DrawSkilltreeBackground(struct DC6 * pDC6, int32_t nSkillTreeTab);
void __stdcall DrawSkillsWindowII();
void __stdcall GetColorFromPaletteCThunk();
void __stdcall DrawTabHighlight(int32_t nCurrentTab);
void __stdcall SkilltreeDrawBackground();
void __stdcall SkilltreeDrawSkillTree();
void __stdcall InputSkillTreeLeftClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall ClickOnScreenSkillWindow(struct D2UIMouseMsgStrc * pMsg);
void __stdcall SkilltreeFreeResources();
void __stdcall DrawSkillSkillsWithAvailableSkills();
void __stdcall SkilltreeDrawAllSkillNodes();
void __stdcall DrawSkillWindow();
// 10 internal functions (defined in .cpp)

} // namespace D2Client::UI::SpellSel