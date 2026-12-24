#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2InventoryStrc;
struct D2ItemsTxt;
struct D2SkillStrc;
struct D2UIMouseMsgStrc;
struct D2UiPartyStrc;
struct D2UnitStrc;
typedef uint32_t eD2BodyLocDWORD;
typedef uint32_t eD2UnitStat;

#ifndef D2_DEFINED_D2BeltsEntryStrc
#define D2_DEFINED_D2BeltsEntryStrc
struct D2BeltsEntryStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
};

#endif // D2_DEFINED_D2BeltsEntryStrc
#ifndef D2_DEFINED_D2BeltsTxt
#define D2_DEFINED_D2BeltsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2BeltsTxt {
    uint8_t nIndex;
    uint8_t pad0x01[3];
    uint8_t nBoxes;
    uint8_t pad0x05[3];
    D2BeltsEntryStrc beltBoxes[16];
}; D2_PACKED_END

#endif // D2_DEFINED_D2BeltsTxt
namespace D2Client::UI::Panel {

// Thunk to CmdUseBeltSlot1. In the key-command handler table.
void __stdcall CmdUseBeltSlot1Thunk();
// Thunk to CmdUseBeltSlot2. In the key-command handler table.
void __stdcall CmdUseBeltSlot2Thunk();
// Thunk to CmdUseBeltSlot3. In the key-command handler table.
void __stdcall CmdUseBeltSlot3Thunk();
// Thunk to CmdUseBeltSlot4. In the key-command handler table.
void __stdcall CmdUseBeltSlot4Thunk();
void __stdcall LoadPanelImages();
void __stdcall FreePanelImages();
void __stdcall DrawHostileIndicator();
void __fastcall DrawSkillIcon(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, int32_t nScreenX, int32_t nScreenY, int32_t bIsLeftHand);
void __stdcall DrawSkillIcons();
void __stdcall DrawHealthOrb();
void __stdcall DrawManaOrb();
void __stdcall InitStaminaColorLow();
void __stdcall InitStaminaColorNormal();
void __stdcall InitStaminaColorBlue();
void __stdcall InitBeltColors();
void __stdcall ShowRunButtonTooltip();
void __stdcall DrawRunButton();
void __stdcall DrawStaminaBar();
void __stdcall DrawMenuButton();
uint32_t __stdcall GetBeltSlotHoverFlag();
int __stdcall CheckBeltUseBlocked();
void __stdcall DrawExperienceBar();
void __stdcall DrawBeltSlots(int32_t nFrameNumber);
void __stdcall DrawEquipmentNeedArrows();
void __stdcall DrawEquipmentNeedToRepairBody();
void __stdcall DrawPanelLayout();
void __stdcall DrawLife();
void __stdcall DrawBorderLeft();
void __stdcall DrawBorderRight();
void __stdcall CmdUseBeltSlot1();
void __stdcall CmdUseBeltSlot2();
void __stdcall CmdUseBeltSlot3();
void __stdcall CmdUseBeltSlot4();
void __fastcall SetBeltSlotHasItem(uint32_t nIndex, int bHasItem);
void __stdcall ClearBeltSlotHover();
BOOL __fastcall CalcBeltSlotIndex(struct D2UIMouseMsgStrc * pMsg);
void __stdcall SetBottomPanelGlobals1();
void __stdcall SetBottomPanelGlobals2();
void __stdcall DrawGoldAmount();
// Renders bottom UI panel - belt slots, expanded rows animation, item highlights, hotkey text
void __stdcall DrawBottomPanel();
void __stdcall DrawBordersAndOrbsAndFillers();
void __stdcall InputPanelLeftClickDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputPanelLeftClickUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall UpdatePanelFromMode(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputPanelRightClick(struct D2UIMouseMsgStrc * pMsg);
// 12 internal functions (defined in .cpp)

} // namespace D2Client::UI::Panel