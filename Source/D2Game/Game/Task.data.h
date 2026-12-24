#pragma once

#include "Source/D2Headers/d2_platform.h"

// lpFrequency parameter of QueryPerformanceFrequency
extern LARGE_INTEGER gnPerformanceFrequency;
extern uint32_t gbPerformanceCounterAvailable;
extern CRITICAL_SECTION aTaskQueueCriticalSections[32];
