#pragma once

#include "Source/D2Headers/d2_platform.h"

extern int gLogMessageQueueCount;

// The high-res timer state: DeleteHighResTimerLock here, InitHighResTimer and
// GetHighResolutionTime in HighResTimer.cpp.
struct D2HighResTimestampStrc;
extern D2HighResTimestampStrc gHighResTimerInitTimestamp;
extern CRITICAL_SECTION gHighResTimerCS;
