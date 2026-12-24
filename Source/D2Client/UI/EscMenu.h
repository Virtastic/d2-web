#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Launch/Src/MainMenus.h"

// Forward declarations
struct DC6;
typedef uint32_t DRAWMODE;
struct D2EscMenuItemStrc;
struct D2UIMouseMsgStrc;
#ifndef D2_DEFINED_FN_pfnEscMenuItemVisible
#define D2_DEFINED_FN_pfnEscMenuItemVisible
typedef BOOL (__stdcall *pfnEscMenuItemVisible)();
#endif

#ifndef D2_DEFINED_D2EscMenuHeaderStrc
#define D2_DEFINED_D2EscMenuHeaderStrc
struct D2EscMenuHeaderStrc {
    int nItemCount; // Number of menu items in this menu
    int nVerticalSpacing; // Vertical spacing between menu items in pixels
    int nRowHeight; // Height of each menu row
    int nStarOffset; // Horizontal offset for rotating star decoration
    int nBarYOffset;
};

#endif // D2_DEFINED_D2EscMenuHeaderStrc
#ifndef D2_DEFINED_D2EscMenuItemStrc
#define D2_DEFINED_D2EscMenuItemStrc
struct D2EscMenuItemStrc {
    int nMenuItemType; // 0=centered, 1=split_dual, 2=progress_bar, -1=disabled
    int nExpansionOnly; // 0=always visible, 1=expansion only
    int nYPosition; // Calculated Y position on screen
    char szLocalizedImagePath[260]; // Path to main localized DC6 image
    BOOL (__stdcall *fpVisibilityCheck)(); // Returns whether the row is available on this system; called with no arguments
    void (__fastcall *fpClickCallback)(struct D2EscMenuItemStrc *, struct D2UIMouseMsgStrc *);
    void (__fastcall *fpInitCallback)(struct D2EscMenuItemStrc *, struct D2UIMouseMsgStrc *); // Invoked once from LoadLocalizedImages to seed nImageIndex from the live setting
    void (__fastcall *fpDrawCallback)(struct D2EscMenuItemStrc *, struct D2UIMouseMsgStrc *); // Invoked every frame from DrawEscMenu to refresh nImageIndex before the row is drawn
    uint32_t nSubImageCount; // Number of sub-images (max 4)
    uint32_t nImageIndex; // Current image index or state
    int bSelected; // Boolean: is this item selected
    char szSubImagePath[4][260]; // Paths of the sub-images (nSubImageCount of them, max 4)
    struct DC6 * pDC6Main; // Loaded main DC6 image
    struct DC6 * pDC6SubImages[4]; // Array of loaded sub-image DC6 pointers
};

#endif // D2_DEFINED_D2EscMenuItemStrc
#ifndef D2_DEFINED_D2EscMenuUIFlagStrc
#define D2_DEFINED_D2EscMenuUIFlagStrc
struct D2EscMenuUIFlagStrc {
    int nEnabled;
    int nHideable;
    int nSavedState;
};

#endif // D2_DEFINED_D2EscMenuUIFlagStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UIMouseMsgStrc {
    HWND hWnd; // HWND the message was delivered to. Built by Storm::WindowHandle::WND_DispatchWindowMessage as its local hMsgWnd at Stack[-0x24], which it passes to SEvtDispatch as the opaque pData.
    uint32_t uMsg; // Windows message id. WND_DispatchWindowMessage local uMsgL at Stack[-0x20].
    WPARAM nWParam; // WPARAM. WND_DispatchWindowMessage local nMsgWParam at Stack[-0x1c]. Read as a byte virtual-key code by InputFormKeyHandler/INPUT_FormKeyUpHandler.
    D2UIMsgLParamUnion uLParam; // LPARAM. Built by Storm::WindowHandle::WND_DispatchWindowMessage as its local dwMsgLParam at Stack[-0x18]. For mouse messages the low half is the cursor x and the high half the cursor y (76 handlers read it as a ushort pair); for key messages the whole dword is the keyboard flag word, and 14 handlers test bit 30 (0x40000000, auto-repeat). Modelled as the raw LPARAM because that is the only reading true at every site.
    uint32_t nCmdCode; // WM_COMMAND notification code, HIWORD(wParam), else 0. WND_DispatchWindowMessage local nCmdCode at Stack[-0x14].
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint32_t bHandled; // Handler sets 1 to mark the message consumed. Returned to the caller through WND_DispatchWindowMessage's pdwResult1.
    LRESULT dwResult; // Handler result, returned through WND_DispatchWindowMessage's pdwResult2.
}; D2_PACKED_END

namespace D2Client::UI::EscMenu {

void __fastcall SliderApplyMasterVolumeFromSlider(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyMasterVolume(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyMusicVolumeFromSlider(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyMusicVolume(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall Init3DSoundItem(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyPositionalBiasFromSlider(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyPositionalBias(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall InitEaxSoundItem(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyNpcSpeech(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderLoadAndApplyNpcSpeech(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyLightQuality(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitLightQuality(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyBlendedShadows(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitBlendedShadows(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyResolution(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderLoadAndApplyResolution(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyPerspective(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderLoadAndApplyPerspective(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall StoreGamma(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitGamma(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyContrast(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitContrast(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyAutomapMode(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitAutomapMode(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyAutomapFade(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitAutomapFade(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyAutomapCenters(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall InitAutomapCenterItem(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderApplyAutomapParty(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall InitAutomapPartyItem(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SliderInitAutomapParty(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuMouseDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuNavigateNext(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuNavigatePrev(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuOptionDecrease(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuOptionIncrease(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputEscMenuExecuteSelection(struct D2UIMouseMsgStrc * pMsg);
void __fastcall LoadLocalizedImages(int * pMenuHeader, struct D2EscMenuItemStrc * pMenuTable);
void __stdcall Init();
void __fastcall FreeLoadedImages(int * pnItemCount, struct D2EscMenuItemStrc * pMenuTable);
void __stdcall Shutdown();
void __fastcall ShowMenu(int32_t bHideUI, int32_t nMenuIndex);
void __fastcall RestoreUIState(int32_t bRestoreFlags);
void __stdcall DrawProgressBar(struct D2EscMenuItemStrc * pMenuItem, int32_t nBaseY, DRAWMODE eDrawMode, int32_t bIsOptionsMenu);
void __stdcall DrawEscMenu();
void __fastcall SwitchToMainMenu(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall CloseWindowAndRestoreUI(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall BackToGame(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SwitchToSaveExitMenu(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SwitchToDeleteCharMenu(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SwitchToExpansionSaveExitMenu(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall ShowControlConfig(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SwitchToMainMenuAlt(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
void __fastcall SwitchToOptionsMenu(struct D2EscMenuItemStrc * pItem, struct D2UIMouseMsgStrc * pMsg);
// 6 internal functions (defined in .cpp)

} // namespace D2Client::UI::EscMenu