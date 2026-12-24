// Data of module D2Multi that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2Multi.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2IniConfigStrc;

namespace D2Multi::OOGUtilities {
extern char gszOogChatInputBuffer[512];
extern D2IniConfigStrc * D2IniData_multiplayer;
extern uint16_t LastGameRequestId;
extern int32_t gpChatFormList;
} // namespace D2Multi::OOGUtilities
