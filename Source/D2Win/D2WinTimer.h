#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

D2_PACKED_BEGIN struct __attribute__((packed)) D2WinTimer {
    D2ControlStrc sControl;
    int nTimeoutInSeconds;
    int nCreationTickCount;
}; D2_PACKED_END
