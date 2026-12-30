#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CoordStrc;
struct D2SCmdPresetTalkStrc;
struct D2SCmdPresetTalkMessageListStrc;
struct D2SCmdQuestDataStrc;
struct D2SCmdChatEndStrc;
struct D2GameViewStrc;
struct D2HoverTextStrc;
struct D2ItemsTxt;
struct D2SCmdSystemMsgStrc;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct EHExceptionRecord;
struct EHRegistrationNode;
struct MessageStrc;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;
#ifndef D2_DEFINED_FN_pfnTextScrollComplete
#define D2_DEFINED_FN_pfnTextScrollComplete
typedef int (__fastcall *pfnTextScrollComplete)(void * pUserParam, uint32_t nReason, int bDismissed);
#endif

struct ScreenMessage_t;
struct D2TextLineStrc;

#ifndef D2_DEFINED_D2ScreenMessageListStrc
#define D2_DEFINED_D2ScreenMessageListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ScreenMessageListStrc {
    struct ScreenMessage_t * pHead; // singly linked
    uint16_t nCount; // word; FreeAllScreenMessages asserts it equals the freed count
}; D2_PACKED_END

#endif // D2_DEFINED_D2ScreenMessageListStrc
#ifndef D2_DEFINED_D2TextBoxStrc
#define D2_DEFINED_D2TextBoxStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TextBoxStrc {
    struct D2TextLineStrc * pLineList; // head of the 8-byte line nodes {WCHAR *pwszLine; next} from ParseMultilineString / WordWrapString; freed by sFreeTextLineList
    int nLineCount; // line count written by ParseMultilineString / WordWrapString
    int nScrollPos; // zeroed by sRecalcTextBoxDimensions
    int nScrollRateCopy; // sRecalcTextBoxDimensions copies nScrollRate here (+8 is zeroed beside it)
    uint16_t nWidth; // widest line + 0x14 (sRecalcTextBoxDimensions), 0x145 before the recalc
    uint16_t nHeight; // nLineCount*0xf + 6 (sRecalcTextBoxDimensions), 0x70 before the recalc
    uint16_t nScrollRate; // first text line parsed as a number by ParseMultilineString (8 when it is not numeric)
    int nState; // 0 scrolling (ShowScrollingText/ShowNpcDialog), 1 static popup (ShowStaticTextPopup), 2 closing (sUpdateScrollingText)
    uint32_t dwUnused1A; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint32_t dwUnused1E; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint32_t dwUnused22; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint32_t dwUnused26; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint16_t wUnused2A; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
}; D2_PACKED_END

#endif // D2_DEFINED_D2TextBoxStrc
#ifndef D2_DEFINED_D2TextLineStrc
#define D2_DEFINED_D2TextLineStrc
struct D2TextLineStrc {
    uint16_t * wszLine; // line text; sFreeTextLineList frees it before the node
    struct D2TextLineStrc * pNext; // next line
};

#endif // D2_DEFINED_D2TextLineStrc
#ifndef D2_DEFINED_ScreenMessage_t
#define D2_DEFINED_ScreenMessage_t
D2_PACKED_BEGIN struct __attribute__((packed)) ScreenMessage_t {
    uint16_t * apwszLines[6]; // Array of up to 6 wide string pointers (one per display line)
    uint16_t nLineCount; // Number of active lines in apwszLines
    int color; // text colour passed to D2WinFontDrawText
    uint32_t dwMessageExpiration; // tick when the message expires; set to GetTickCount()+10000
    struct ScreenMessage_t * pNext; // next message
}; D2_PACKED_END

#endif // D2_DEFINED_ScreenMessage_t
union TEXT_DrawScrollingTextBox_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t nFirstVisibleYOffset;
    struct D2TextLineStrc * pBottomLine;
};

union TEXT_FindNonOverlappingRect_Slotmc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    RECT * pExistingRect;
    int32_t nDistY;
};

namespace D2Client::UI::Text {

void __stdcall ClearChatMessagesThunk();
void __stdcall FreeTextBox(struct D2TextBoxStrc * pTextBox);
void __stdcall InitTextDisplaySettings();
void __stdcall FreeAllScreenMessages(struct D2ScreenMessageListStrc * pList);
// The messages on screen now, oldest first (a script reads them).
const struct ScreenMessage_t * ScreenMessages();
void __fastcall SetTextDisplayMode(int32_t nDisplayMode);
int __fastcall GetScrollTextLineY(int nValue);
void __fastcall DrawTextBoxAtPosition(struct D2TextBoxStrc * pTextBox, int32_t nScreenX, int32_t nScreenY);
void __stdcall OnClickCloseNpcDialog(struct D2UIMouseMsgStrc * pMsg);
void __fastcall SetNpcMenuSelection(struct D2UnitStrc * pUnit);
void __stdcall ClearNpcMenuSelection();
int __fastcall IsDwordAt0x16ZeroOrOne(uint8_t * pData);
struct ScreenMessage_t * __fastcall AllocScreenMessage(struct ScreenMessage_t * ppwszText);
void __fastcall InsertScreenMessage(struct ScreenMessage_t * ppwszText);
void __stdcall DrawChatMessages();
void __stdcall DrawPartyMessages();
void __stdcall FreeStaticTextBox();
void __stdcall DrawAllMessageLog();
void __fastcall PrintGameString(uint16_t * wMessage, uint8_t nColor);
void __fastcall PrintPartyMessage(uint16_t * wszText, uint8_t byColor);
void __fastcall SetScrollCompleteCallback(pfnTextScrollComplete pfnCallback, void * pUserParam);
void __stdcall SetTextBoxExclusionRect();
struct D2UnitStrc * __stdcall GetOverheadSpeakerUnit();
void __fastcall HandleEventMessagePacket(struct D2SCmdSystemMsgStrc * pMessageCtx);
void __fastcall FreeHoverText(struct D2HoverTextStrc * pHover);
// Converts and displays game message - handles player names, ignore lists, colored text formatting
void __fastcall ProcessChatMessage(struct MessageStrc * pMessage);
void __fastcall ClearUnitHoverText(struct D2SCmdChatEndStrc * pPacket);
struct D2SCmdPresetTalkMessageListStrc * __stdcall GetOverheadGlobalPointer();
uint16_t * __fastcall FindSoundStringIndex(uint16_t nSoundId);
void __stdcall CloseScrollingText();
void __stdcall DrawScrollBackground();
void __stdcall DrawQuestScrollAnimation(int32_t bDraw);
void __stdcall FreeScrollDC6Images();
void __stdcall OnClickCloseQuestScroll(struct D2UIMouseMsgStrc * pMsg);
void __stdcall OnPanelUnregister5();
void __stdcall DrawQuestScrollUI();
void __fastcall HandleScrollLinePacket(struct D2SCmdQuestDataStrc * pPacket);
void __fastcall OpenQuestScroll(struct D2UnitStrc * pUnit, struct D2ItemsTxt * pTextBlock);
uint32_t __stdcall IsScrollingTextActive();
void __stdcall FreeChatAndLogMessages();
int __stdcall CloseMessageLogDialog();
void __stdcall OpenMessageLogDialog();
void __stdcall FreeMessageLogDialog();
void __stdcall ClearChatMessages();
void __fastcall SetUnitOverheadFromSoundTable(struct D2UnitStrc * pUnitAnim, uint32_t nSoundId);
void __stdcall CloseMessageUI();
// Ours: a speech being shown moves with the middle of the screen (ClientModeInGame::ApplyWidth).
void Recentre(int nShift);
struct D2TextLineStrc * __stdcall ParseMultilineString(uint16_t * pwszInput, int * pnLineCount, uint16_t * pnScrollRate);
struct D2TextBoxStrc * __fastcall AllocTextBox(uint16_t * wszText, int32_t nWrapMode);
void __stdcall FreeEverything();
void __stdcall CloseNpcInteraction();
int __stdcall HandleEscapeKey();
void __fastcall DrawMonsterHoverText(struct D2UnitStrc * pUnit);
void __fastcall DrawObjectHoverText(struct D2UnitStrc * pUnit);
void __fastcall DrawMessageLogAndOverhead(struct D2GameViewStrc * pGameView);
void __fastcall ShowNpcDialog(struct D2UnitStrc * pUnit, uint16_t wDialogStringId, uint32_t dwUnused);
void __fastcall ShowScrollingText(uint16_t wDialogStringId, int32_t bAlignToPanel, int32_t bShowImage);
void __fastcall ShowStaticTextPopup(uint16_t wStringId);
void __fastcall HandleOverheadTextPacket(struct D2SCmdPresetTalkStrc * pPacket);
void __stdcall CloseNpcDialog();
int __stdcall HandleEscapeKeyThunk();
void __stdcall InputTextDismiss(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputTextClickHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputTextKeyHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputTextKeyFilter(struct D2UIMouseMsgStrc * pMsg);
void StaticInitGnTextBoxExclusionX();
// 11 internal functions (defined in .cpp)

} // namespace D2Client::UI::Text