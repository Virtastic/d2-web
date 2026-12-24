#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2WinAnimImage;
struct DC6;
typedef uint32_t DRAWMODE;
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fpD2WinAnimImageNotify
#define D2_DEFINED_FN_fpD2WinAnimImageNotify
typedef void (__stdcall *fpD2WinAnimImageNotify)(void * pNotify);
#endif

#ifndef D2_DEFINED_FORMS_AnimFrameStrc
#define D2_DEFINED_FORMS_AnimFrameStrc
struct FORMS_AnimFrameStrc {
    struct DC6 * * ppBaseImage; // Address of a struct DC6* global (so the table sees the image once it loads). Semantically struct DC6**, but declared void* because the initializer emitter renders a double-pointer slot as (struct DC6*)&global - a hard 'cannot convert struct DC6* to struct DC6**'. Readers cast explicitly: D2WinAnimImage::Draw, DrawAnim.
    struct DC6 * * ppOverlayImage; // Second image drawn over the base, 0 when unused. void* for the same emitter reason as ppBaseImage.
    int32_t nDrawMode; // DRAWMODE passed to DrawImage for the overlay (row[2])
    int32_t nFrameDelay; // Frame interval scale: (row[3] * 1000) / 25 milliseconds
};

#endif // D2_DEFINED_FORMS_AnimFrameStrc
namespace D2Win {

// Returns the current animation state (field 0x14) from D2WinAnimImage. Validates form type is FORM_Image (2).
int32_t __fastcall GetCurrentState(::D2WinAnimImage * pAnimImage);
BOOL __fastcall TryAdvanceToPlaying(::D2WinAnimImage * pAnimImage);
BOOL __fastcall Draw(::D2WinAnimImage * pAnimImage);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
BOOL __stdcall SetAnimate(::D2WinAnimImage * pAnimImage, BOOL bAnimate);
::D2WinAnimImage * __fastcall D2WinAnimImage(int32_t nPosX, int32_t nPosY, int32_t nSizeX, int32_t nSizeY, struct DC6 * pDC6, int32_t nStaticFrameDelay, OnPress pfnOnPress, struct FORMS_AnimFrameStrc * pAnimFrames, DRAWMODE eDrawMode, fpD2WinAnimImageNotify pfnOnStateChange);
BOOL __fastcall FormsFreeD2WinAnimImage(::D2WinAnimImage * pWinAnimImage);
BOOL __fastcall HitTest(::D2WinAnimImage * pAnimImage);
// 1 internal function (defined in .cpp)

} // namespace D2Win