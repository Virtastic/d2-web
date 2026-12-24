#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinProgressBar {
    D2ControlStrc sControl;
    float fCurrentProgress;
}; D2_PACKED_END
