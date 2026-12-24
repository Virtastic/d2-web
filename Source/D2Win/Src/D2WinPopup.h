#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
struct D2WinPopup;
struct D2WinPopupEntry;

namespace D2Win::Src::D2WinPopup {

BOOL __fastcall DrawEx(::D2WinPopup * pPopup);
BOOL __fastcall Draw(::D2WinPopup * pPopup);
void __stdcall D2WinPopup();
// Destroys the global popup control if it exists. Calls FormsFreeControl and clears the global pointer.
BOOL __stdcall Free();
BOOL __stdcall IsActiveAndVisible();
BOOL __stdcall HandleClick(struct D2UIMouseMsgStrc * pMsg);

} // namespace D2Win::Src::D2WinPopup