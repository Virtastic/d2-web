#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Game/Game/Event.h"

#ifndef D2_DEFINED_D2TimerListStrc
#define D2_DEFINED_D2TimerListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TimerListStrc {
    D2TimerStrc pTimerList[600]; // allocated in realtime
    struct D2TimerStrc * pFirstList; // head of this pool's free-timer list (initially &pTimerList[0])
    struct D2TimerListStrc * pNextList; // unknown whenever it actually points to another TimerList, always NULL
}; D2_PACKED_END

#endif // D2_DEFINED_D2TimerListStrc