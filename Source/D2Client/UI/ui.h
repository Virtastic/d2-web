#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2CharStatsTxt;
struct D2UIMouseMsgStrc;
struct D2UnitStrc;
struct DC6;
struct EHExceptionRecord;
struct EHRegistrationNode;
typedef int _EXCEPTION_DISPOSITION;
typedef uint32_t eD2LevelId;
struct _CONTEXT;

#ifndef D2_DEFINED_D2ConfigControlDescStrc
#define D2_DEFINED_D2ConfigControlDescStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ConfigControlDescStrc {
    int nCmdIndex; // Command index (0x39 = separator/header row)
    uint16_t wStrId; // Locale string ID for this control's label
    uint8_t _pad[4]; // Padding to 10 bytes
}; D2_PACKED_END

#endif // D2_DEFINED_D2ConfigControlDescStrc
#ifndef D2_DEFINED_D2QuestAreaIntroStrc
#define D2_DEFINED_D2QuestAreaIntroStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestAreaIntroStrc {
    int nLevelId;
    int nQuestId;
    char szDC6Name[5];
}; D2_PACKED_END

#endif // D2_DEFINED_D2QuestAreaIntroStrc
#ifndef D2_DEFINED_D2UberBossImmunityStrc
#define D2_DEFINED_D2UberBossImmunityStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UberBossImmunityStrc {
    int nStat;
    uint16_t nStringId;
    uint32_t nColor;
}; D2_PACKED_END

#endif // D2_DEFINED_D2UberBossImmunityStrc
#ifndef D2_DEFINED_D2UIFlagInitStrc
#define D2_DEFINED_D2UIFlagInitStrc
struct D2UIFlagInitStrc {
    int32_t eEventType; // 0=Message, 1=Command, 2=KeyUp, 3=KeyDown
    int32_t nMessageOrKeyCode; // Windows message ID or virtual key code
    void (__stdcall *pfHandler)(struct D2UIMouseMsgStrc *); // Event handler callback function
};

#endif // D2_DEFINED_D2UIFlagInitStrc
#ifndef D2_DEFINED_D2UIKeyBindingSetStrc
#define D2_DEFINED_D2UIKeyBindingSetStrc
struct D2UIKeyBindingSetStrc {
    int32_t nHandlerIdx_Cmd26_Exp; // Index into pHandlers patched with the key bound to command 0x26 (expansion); -1 = absent. Default 0x1b (VK_ESCAPE)
    int32_t nHandlerIdx_Cmd16_Exp; // Index into pHandlers patched with the key bound to command 0x16 (expansion); -1 = absent. Default 0xc0
    int32_t nHandlerIdx_Cmd26_Classic; // Index into pHandlers patched with the key bound to command 0x26 (classic); -1 = absent. Default 0x1b
    int32_t nHandlerIdx_Cmd16_Classic; // Index into pHandlers patched with the key bound to command 0x16 (classic); -1 = absent. Default 0xc0
    int32_t nHandlerIdx_Cmd29_Exp; // Index into pHandlers patched with the key bound to command 0x29 (expansion); -1 = absent. Default 0x4e
    int32_t nHandlerIdx_Cmd29_Classic; // Index into pHandlers patched with the key bound to command 0x29 (classic); -1 = absent. Default 0x4e
    int32_t nHandlerIdx_Cmd2C_Exp; // Index into pHandlers patched with the key bound to command 0x2c (expansion only); -1 = absent. Default 0x57
    int32_t nHandlerIdx_Cmd2C_Classic; // Index into pHandlers patched with the key bound to command 0x2c (classic); -1 = absent. Default 0x57
    struct D2UIFlagInitStrc * pHandlers; // The D2UIFlagInitStrc array whose nMessageOrKeyCode fields are rewritten
};

#endif // D2_DEFINED_D2UIKeyBindingSetStrc
union DRAW_UI_StatWindow_I_Slotm10 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint32_t nStatRowOffset;
    struct D2CharStatsTxt * pCharStatsTxt;
};

union UI_ShowGoldTransactionDialog_Slotm14 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int32_t nTransactionTypeSaved;
    void * pAllocCtx;
};

namespace D2Client::UI::ui {

void __stdcall ControlConfigCalcColumnBounds();
void __stdcall DrawConfigControlsMenu();
int ReturnZero();
void __stdcall InputClearChatMessages(struct D2UIMouseMsgStrc * pMsg);
struct DC6 * __fastcall ArchiveLoadOverlayImageUsedInGame(char * pFilename);
void __stdcall InitGlobalsWithColors();
void * __fastcall MoveArgumentToEAX(void * pValue);
void __fastcall TranslateWideCharacterLookup(uint16_t * wszText);
uint16_t * __fastcall AppendAsWideChar(uint16_t * wszText, int nColor);
uint16_t * __fastcall AppendColorCodeToString(uint16_t * wszText, int nColor);
uint16_t * __fastcall RemoveColorCodesFromString(uint16_t * wszText);
void __fastcall SetTooltipAttributesWithCustomField(uint16_t * wszText, int32_t nX, int32_t nY, int32_t nColor, int32_t nAlignment, int32_t nBarFill);
void __fastcall StoreGlobalUIText(uint16_t * wszText, DWORD dwTextColor);
BOOL __fastcall GetUniqueMonsterName(struct D2UnitStrc * pUnit, uint16_t nNameMode);
int32_t __fastcall GetMonsterHpBarValue(struct D2UnitStrc * pUnit);
void __fastcall FormatItemNameWithQuality(struct D2UnitStrc * pUnit, uint16_t * wszText, int32_t nMaxLength);
void __stdcall DrawMercenaryHealthBar();
void __fastcall DrawDirectRectFrame(RECT * pRect);
void __stdcall DrawStoredTooltip();
void __stdcall DrawDeathMessage();
void __fastcall DrawPlayerNameOverhead(struct D2UnitStrc * pUnit);
void __stdcall DrawPlayerStateOverlays();
BOOL __fastcall GetUIFlag(eD2UIvars eUI);
BOOL __fastcall GetFlag(eD2UIvars eUI);
struct DC6 * __stdcall GetCursorIconIndex();
struct DC6 * __stdcall GetCursorIconDC6();
void __stdcall ClearCursorAnimationState();
void __stdcall SetCursorAnimationFlag();
void __stdcall UpdateCursorAnimationTimer();
void __stdcall SendMouseMoveMessage();
void __stdcall DrawArenaKillCount();
void __stdcall LoadAllPanelAssets();
void __stdcall FreeAllPanelAssets();
uint16_t * __fastcall GetLevelNameByLevelId(eD2LevelId eLevel);
void __stdcall DropCursorItemOnGround();
void __stdcall CloseCurrentDialog();
int __stdcall DialogCloseCallback();
int GoldInputOnEnterCallback();
int __stdcall GoldDialogScrollCallback();
int GoldDialogConfirmCallback();
int ButtonCallbackCloseDialog();
void __fastcall ShowGoldTransactionDialog(int32_t nTransactionType);
void __fastcall RegisterAutoMapEventHandlers(int32_t bRegister);
struct DC6 * __stdcall GetBuySellBtnDC6();
void __stdcall PaletteLoadLoadingScreenPalette();
void __fastcall SetActNo(int32_t nActNo);
void __stdcall CleanupAfterLoadingAct();
int32_t __stdcall DrawGetLastPanelId();
BOOL __stdcall DrawCheckTickRateLimiter();
uint32_t __fastcall DrawGetVisibleViewportBounds(int * pnBounds);
int32_t __stdcall DrawGetBottomPanelY();
void __stdcall DrawRegisterDrawHandlers();
void __fastcall DrawRefreshNpcDialog(int32_t nScreenMode);
uint32_t __stdcall DrawIsDialogActive();
uint32_t * __fastcall Clear0x50Words(uint32_t * pData);
void __stdcall DrawMonsterUnderCursorImmunites();
void __fastcall DrawMonsterHealthBar(struct D2UnitStrc * pUnit);
// Draw UI label showing unit name/life under mouse cursor during gameplay
void __fastcall DrawUnitUnderMouse(struct D2UnitStrc * pUnit);
void __stdcall DrawUnitUModsUnderCursor();
void __stdcall DrawOverlayEnteringAreaX();
void __fastcall SetUiFlagInit(eD2UIvars eUIVar);
void __fastcall UnregisterHandlersForPanel(eD2UIvars ePanel);
DWORD __fastcall SetUIFlag(eD2UIvars eUI, eD2UIvarsSetType neD2UIvarsSetType, DWORD bAdjustMouse);
BOOL __fastcall CloseActivePanels(int32_t bForceAutomap, int32_t bAdjustMouse);
void __stdcall NoOp();
void __fastcall NoOpTwoArgs(int32_t nUnused, int32_t nUnused2);
void __stdcall ToggleHelpScreen();
void __stdcall ToggleBeltRows();
void __stdcall InitStatDescriptionPointers();
int __stdcall GetControlConfigRowCount();
void __fastcall ScrollConfigListVertical(int32_t nSteps);
void __fastcall ScrollConfigListHorizontal(int32_t nSteps);
uint32_t __stdcall IsMouseInRightColumn(int32_t nMouseX);
uint32_t __fastcall AreOtherControlConfigRegionsIdle(int32_t nIgnoredRegion);
void __stdcall UpdateConfigControlsState(int32_t nMouseXStack, int32_t nMouseYStack);
void __fastcall UIActionResetKeyBindingsToDefaults();
void ControlConfigSaveAndCancel();
void ControlConfigRevertAndClose();
void __stdcall ControlConfigInit();
void __stdcall ControlConfigShutdown();
void __fastcall ControlConfigOnToggleUI(int32_t bClose);
void __stdcall InitConfigUiFlags(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputSkillTreeScroll(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputSkillTreeNavigateUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputSkillTreeNavigateDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigToggleLeft(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigToggleRight(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigAcceptBinding(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigCancel(struct D2UIMouseMsgStrc * pMsg);
void __stdcall ConfigKeyBindModeEnable();
void __stdcall ConfigKeyBindModeDisable(int32_t bRestoreDrawHandlers);
void __stdcall ConfigKeyBindModeCancelAndRevert();
void __stdcall InputConfigMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigConfirmEntry(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigScreenOpen(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigKeyBind(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigKeyBindAlternate(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigMouseClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigMouseButtonHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputConfigMouseWheelScroll(struct D2UIMouseMsgStrc * pMsg);
void __stdcall LoadLevelUpPanelImages();
void __stdcall FreeLevelUpPanelImages();
void __stdcall UpdateNewStatSkillIcons();
BOOL __fastcall IsMouseOnStatButton(int32_t nPanelMode, int32_t nMouseX, int32_t nMouseY);
int __stdcall GetNewStatPointsCount();
BOOL __fastcall IsMouseOnSkillButton(int32_t nPanelMode, int32_t nMouseX, int32_t nMouseY);
int __stdcall GetNewSkillPointsCount();
void __stdcall InputStatScreenButtonDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputSkillTreeButtonDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputStatScreenButtonUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputSkillTreeButtonUp(struct D2UIMouseMsgStrc * pMsg);
bool __stdcall CanAllocStatPoint(int32_t nBorderType);
void __stdcall DrawLevelUpButtonLeft();
void __stdcall DrawNewStatPointsII();
bool __stdcall GetNewSkillPointsForClass(int32_t nCharClass);
void __stdcall DrawLevelUpButtonRight();
void __stdcall DrawUINewStatPoints();
void __fastcall DrawTextCentered(int32_t nPositionXStart, int32_t nPositionY, int32_t nPositionXEnd, uint16_t * wszMessage, int32_t dwColor);
int32_t __stdcall GetStatValueForDisplay(int32_t nUnit);
int32_t __stdcall BuildStatWindowDescriptions();
int __fastcall AppendColorCodeToString(uint16_t * pWszString, uint16_t * * pNextLineOut);
void __stdcall InputStatScreenMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputStatScreenMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall ClearGoldStashMode();
void __stdcall SetGoldStashMode();
void __stdcall PrecomputeStatDescriptionWidths();
void __stdcall CharFreePanelAssets();
void __stdcall DrawStatWindowI();
void __stdcall ResetTradeGlobals();
void __stdcall DrawTradePrompt();
void __stdcall InitTradeState();
void __fastcall CloseTradeWindow(int32_t bToggleInventory);
int __stdcall TradeGetTradeStatus();
void __stdcall FreeHoradricCubeAssets();
void __stdcall PacketSendUnitInteraction0x44(struct D2UIMouseMsgStrc * pMsg);
void __stdcall DrawCash();
BOOL __stdcall NPCShopIsRepairTabActive();
void __stdcall ShowHoradricCubeTransmuteDialog();
BOOL __stdcall NPCShopIsRepairTabActiveThunk();
void __stdcall InputGambleRepairClick(struct D2UIMouseMsgStrc * pMsg);
void __fastcall HandleHoradricCubePacket(uint8_t * pPacket);
void __fastcall OpenHoradricCubeWithNpcInteraction(int nNpcShopTab);
void StaticInitStoredTooltipText();
void StaticInitGU16ImmunityStringBuffer1();
void StaticInitGU16ImmunityStringBuffer2();
void StaticInitGnMonsterHealthBarValue();
void StaticInitWindowSizeX();
void StaticInitWindowSizeY();
void StaticInitGnUICtrlConfigScrollPosition();
// 28 internal functions (defined in .cpp)

} // namespace D2Client::UI::ui