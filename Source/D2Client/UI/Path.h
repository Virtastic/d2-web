#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RoomStrc;
struct D2UnitStrc;

namespace D2Client::UI::Path {

uint32_t __stdcall DrawGetTypeOfBorder();
void __fastcall TypeOfUiOverlayOverWorld(uint32_t eBorderType);
int __stdcall GetMouseXOffset();
int __stdcall GetMouseYOffset();
int32_t __stdcall DrawGetWorldOffsetX();
int32_t __stdcall DrawGetWorldOffsetY();
void __fastcall ConvertCoordToPerspectiveView(int * pX, int * pY);
void __stdcall DrawUpdateMouseWorldOffsets();

} // namespace D2Client::UI::Path