#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct DC6;
typedef uint32_t eD2FormType;
struct D2ControlStrc;
#ifndef D2_DEFINED_FN_Draw
#define D2_DEFINED_FN_Draw
typedef BOOL (__fastcall *Draw)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_DrawAnim
#define D2_DEFINED_FN_DrawAnim
typedef BOOL (__fastcall *DrawAnim)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_DrawEx
#define D2_DEFINED_FN_DrawEx
typedef BOOL (__fastcall *DrawEx)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_Key
#define D2_DEFINED_FN_Key
typedef BOOL (__stdcall *Key)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_ListCheck
#define D2_DEFINED_FN_ListCheck
typedef BOOL (__stdcall *ListCheck)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_Mouse
#define D2_DEFINED_FN_Mouse
typedef BOOL (__stdcall *Mouse)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_Push
#define D2_DEFINED_FN_Push
typedef BOOL (__stdcall *Push)(struct D2ControlMsg * pControlMsg);
#endif

#ifndef D2_DEFINED_D2ControlStrc
#define D2_DEFINED_D2ControlStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ControlStrc {
    eD2FormType neD2FormType;
    struct DC6 * pDC6;
    int dwState;
    int dwPosX;
    int dwPosY;
    int dwSizeX;
    int dwSizeY;
    BOOL (__fastcall *fpDraw)(struct D2ControlStrc *);
    BOOL (__fastcall *fpDrawEx)(struct D2ControlStrc *);
    BOOL (__stdcall *fpPush)(struct D2ControlMsg *);
    BOOL (__stdcall *fpMouse)(struct D2ControlMsg *);
    BOOL (__stdcall *fpListCheck)(struct D2ControlMsg *);
    BOOL (__stdcall *fpKey)(struct D2ControlMsg *);
    BOOL (__stdcall *fpOnPress)(struct D2ControlMsg *);
    BOOL (__fastcall *fpHitTest)(struct D2ControlStrc *);
    struct D2ControlStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ControlStrc