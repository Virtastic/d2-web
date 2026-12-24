#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;

namespace D2Multi::OOG {

int __stdcall PrintCallbackSetFlag(struct D2ControlMsg * pControlMsg);
int __stdcall DrawCallbackSetModeAndClearMsgLoop(struct D2ControlMsg * pControlMsg);

} // namespace D2Multi::OOG