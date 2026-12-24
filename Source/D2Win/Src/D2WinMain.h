#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlStrc;
struct D2UIMouseMsgStrc;
struct D2WinEditBox;
struct DC6;
struct FORMS_PredefinedFormStrc;
typedef uint32_t eD2FormType;
typedef int32_t eD2RendererMode;
#ifndef D2_DEFINED_FN_pfnFramePump
#define D2_DEFINED_FN_pfnFramePump
typedef int (__stdcall *pfnFramePump)(int nFrameIndex);
#endif
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif

typedef struct HMONITOR__ * HMONITOR;

struct JPEG_CORE_PROPERTIES {
    int UseJPEGPROPERTIES;
    BYTE * DIBBytes;
    DWORD DIBWidth;
    int DIBHeight;
    DWORD DIBPadBytes; // row padding to a 4-byte boundary; computes ((3*w+3)&~3)-3*w
    DWORD DIBChannels;
    int DIBColor; // IJL_COLOR; 1 = IJL_RGB
    int DIBSubsampling;
    char * JPGFile;
    BYTE * JPGBytes;
    DWORD JPGSizeBytes;
    DWORD JPGWidth;
    int JPGHeight;
    DWORD JPGChannels;
    int JPGColor;
    int JPGSubsampling;
    DWORD JPGThumbWidth;
    int JPGThumbHeight;
    int cconversion_reqd;
    int upsampling_reqd;
    int jquality; // 0..100; D2 writes 0x64
    uint8_t unmodelled_tail[19948]; // IJL jprops/JPEGodesc/quant+huffman tables. NOT reversed - only the 21 head fields above are proven. Total 0x4e40 is fixed by the memset.
};

struct tagMONITORINFO {
    DWORD cbSize;
    RECT rcMonitor;
    RECT rcWork;
    DWORD dwFlags;
};

struct tagTRACKMOUSEEVENT {
    DWORD cbSize;
    DWORD dwFlags;
    HWND hwndTrack;
    DWORD dwHoverTime;
};

namespace D2Win::Src::D2WinMain {

// Sets gnWindowInitState background DC6 pointer, returns 1
BOOL __stdcall SetBackgroundDC6(struct DC6 * pBackgroundDC6);
// Sets gpCursorDC6 cursor DC6 pointer, returns 1
BOOL __stdcall SetCursorDC6(struct DC6 * pCursorDC6);
// Sets gpfnExitCallback exit callback function pointer
void __stdcall SetExitCallback(pfnVoidNoArgCallback pfnExitCallback);
// Clears gbMessageLoopActive message loop flag to 0, returns 1
BOOL __stdcall ClearMessageLoopFlag();
// Sets control field at offset +4 to specified value, returns 1
BOOL __stdcall SetControlField4(struct D2ControlStrc * pControl, struct DC6 * dwValue);
// Sets pFormSecond to the specified control, defocusing previous control if different
BOOL __stdcall SetFocusedControl(struct D2ControlStrc * pControl);
struct D2ControlStrc * __stdcall FormsCreateAnyForm(struct FORMS_PredefinedFormStrc * pForm);
BOOL __stdcall FormsFreeAnyForm(struct D2ControlStrc * * pForm);
// Sets or clears bit 0 of control flags (offset +8), controlling visibility/enabled state
void __fastcall SetControlVisible(struct D2ControlStrc * pControl, BOOL bVisible);
// Returns bit 0 of control flags (offset +8), checking visibility/enabled state. Halts on null pointer.
BOOL __fastcall GetControlVisible(struct D2ControlStrc * pControl);
void __fastcall SetControlActive(struct D2ControlStrc * pControl, BOOL bActive);
// Tests if the current mouse position (gptMouse) is inside the specified RECT using PtInRect
BOOL __stdcall TestMouseInRect(RECT * pRect);
void __stdcall RendererDrawOutOfGameScene();
// Sets gbCursorVisible cursor visibility flag
void __stdcall SetCursorVisible(BOOL bVisible);
void __stdcall SetUnsetFlag0x08(struct D2ControlStrc * pControl, int32_t bSet);
// Sets pFormFourth global to the specified control
void __stdcall ControlSetEscapeButton(struct D2ControlStrc * pButton);
BOOL __stdcall FormsSetGlobalFormImage(struct D2ControlStrc * pControl, int32_t nInitialFormState);
// Returns first element from linked list (dereferences pointer if non-null)
eD2FormType __stdcall ControlGetType(struct D2ControlStrc * pControl);
BOOL __stdcall PreSetupBeforeCreatingWindow(HINSTANCE hInstance, eD2RendererMode eRenderedMode, BOOL bWindowed, BOOL bDontUseCompression);
BOOL __stdcall FreeInGameGFX();
BOOL __stdcall MessagePump(pfnFramePump pfnFrameCallback);
void __stdcall TakeScreenshot();
::D2WinEditBox * __stdcall FormsGetFormTextAndEditBox();
BOOL __stdcall FormsAddControlToGlobalList(struct D2ControlStrc * pControl);
BOOL __fastcall FormsAppendFormToDestroyQueue(struct D2ControlStrc * pControl);
BOOL __stdcall FreeLeadingFormControls();
BOOL __stdcall FormsFreeControl(struct D2ControlStrc * pControl);
void __stdcall DrawCursorOOG();
void __stdcall DrawUISprites();
LRESULT __stdcall WndProc(HWND hWnd, uint32_t uMsg, WPARAM nWParam, LPARAM lParam);
void __stdcall InputFormKeyHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputFormKeyDownHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputCtrlKeyDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputCtrlKeyUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall HandleSystemCommand(struct D2UIMouseMsgStrc * pMsg);
void __stdcall HandleActivation(struct D2UIMouseMsgStrc * pMsg);
void __stdcall ToggleMusicOptions(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputFormMouseWheel(struct D2UIMouseMsgStrc * pMsg);
// Returns gnWinMainState global value
uint32_t __stdcall IsMouseButtonDown();
// Returns pFormImage global control pointer
struct D2ControlStrc * __stdcall GetFormImage();
void __stdcall HandleCursorHide(struct D2UIMouseMsgStrc * pMsg);
void __stdcall HandleMouseLeave(struct D2UIMouseMsgStrc * pMsg);
void __stdcall MouseCaptureMousePosition(struct D2UIMouseMsgStrc * phWnd);
void __stdcall InputFormEscapeKey(struct D2UIMouseMsgStrc * pMsg);
void __stdcall TakeScreenshotMsgHandler(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputFormMouseHandler(struct D2UIMouseMsgStrc * pMsg);
// 2 internal functions (defined in .cpp)

} // namespace D2Win::Src::D2WinMain