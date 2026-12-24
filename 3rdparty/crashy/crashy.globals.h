// Data of module crashy that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside crashy.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

namespace Fog::_3rdparty::crashy {
extern uint32_t dwCurrentThreadId;
} // namespace Fog::_3rdparty::crashy

