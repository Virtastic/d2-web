#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2TimerListStrc;
struct D2TimerQueueStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_fpTimerFunction
#define D2_DEFINED_FN_fpTimerFunction
typedef void (__fastcall *fpTimerFunction)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
#endif
#ifndef D2_DEFINED_FN_fpTimerFunctionUnit
#define D2_DEFINED_FN_fpTimerFunctionUnit
typedef BOOL (__fastcall *fpTimerFunctionUnit)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType, int32_t nEventKey, int32_t nEventData);
#endif

struct D2EventStrc;

struct D2EventControlStrc {
    uint8_t field_0x0;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint8_t field_0x18;
    uint8_t field_0x19;
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    uint8_t field_0x1c;
    uint8_t field_0x1d;
    uint8_t field_0x1e;
    uint8_t field_0x1f;
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
    uint8_t field_0x34;
    uint8_t field_0x35;
    uint8_t field_0x36;
    uint8_t field_0x37;
    uint8_t field_0x38;
    uint8_t field_0x39;
    uint8_t field_0x3a;
    uint8_t field_0x3b;
    uint8_t field_0x3c;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    uint8_t field_0x40;
    uint8_t field_0x41;
    uint8_t field_0x42;
    uint8_t field_0x43;
    uint8_t field_0x44;
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    uint8_t field_0x48;
    uint8_t field_0x49;
    uint8_t field_0x4a;
    uint8_t field_0x4b;
    uint8_t field_0x4c;
    uint8_t field_0x4d;
    uint8_t field_0x4e;
    uint8_t field_0x4f;
    uint8_t field_0x50;
    uint8_t field_0x51;
    uint8_t field_0x52;
    uint8_t field_0x53;
    uint8_t field_0x54;
    uint8_t field_0x55;
    uint8_t field_0x56;
    uint8_t field_0x57;
    uint8_t field_0x58;
    uint8_t field_0x59;
    uint8_t field_0x5a;
    uint8_t field_0x5b;
    uint8_t field_0x5c;
    uint8_t field_0x5d;
    uint8_t field_0x5e;
    uint8_t field_0x5f;
    uint8_t field_0x60;
    uint8_t field_0x61;
    uint8_t field_0x62;
    uint8_t field_0x63;
    uint8_t field_0x64;
    uint8_t field_0x65;
    uint8_t field_0x66;
    uint8_t field_0x67;
    uint8_t field_0x68;
    uint8_t field_0x69;
    uint8_t field_0x6a;
    uint8_t field_0x6b;
    uint8_t field_0x6c;
    uint8_t field_0x6d;
    uint8_t field_0x6e;
    uint8_t field_0x6f;
    uint8_t field_0x70;
    uint8_t field_0x71;
    uint8_t field_0x72;
    uint8_t field_0x73;
    uint8_t field_0x74;
    uint8_t field_0x75;
    uint8_t field_0x76;
    uint8_t field_0x77;
    uint8_t field_0x78;
    uint8_t field_0x79;
    uint8_t field_0x7a;
    uint8_t field_0x7b;
    uint8_t field_0x7c;
    uint8_t field_0x7d;
    uint8_t field_0x7e;
    uint8_t field_0x7f;
    uint8_t field_0x80;
    uint8_t field_0x81;
    uint8_t field_0x82;
    uint8_t field_0x83;
    uint8_t field_0x84;
    uint8_t field_0x85;
    uint8_t field_0x86;
    uint8_t field_0x87;
    uint8_t field_0x88;
    uint8_t field_0x89;
    uint8_t field_0x8a;
    uint8_t field_0x8b;
    uint8_t field_0x8c;
    uint8_t field_0x8d;
    uint8_t field_0x8e;
    uint8_t field_0x8f;
    uint8_t field_0x90;
    uint8_t field_0x91;
    uint8_t field_0x92;
    uint8_t field_0x93;
    uint8_t field_0x94;
    uint8_t field_0x95;
    uint8_t field_0x96;
    uint8_t field_0x97;
    uint8_t field_0x98;
    uint8_t _pad0x99[0x41];
    uint8_t field_0xda;
    uint8_t field_0xdb;
    uint8_t field_0xdc;
    uint8_t field_0xdd;
    uint8_t field_0xde;
    uint8_t field_0xdf;
    uint8_t field_0xe0;
    uint8_t field_0xe1;
    uint8_t field_0xe2;
    uint8_t field_0xe3;
    uint8_t field_0xe4;
    uint8_t field_0xe5;
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t field_0xe8;
    uint8_t field_0xe9;
    uint8_t field_0xea;
    uint8_t field_0xeb;
    uint8_t field_0xec;
    uint8_t field_0xed;
    uint8_t field_0xee;
    uint8_t field_0xef;
    uint8_t field_0xf0;
    uint8_t field_0xf1;
    uint8_t field_0xf2;
    uint8_t field_0xf3;
    uint8_t field_0xf4;
    uint8_t field_0xf5;
    uint8_t field_0xf6;
    uint8_t field_0xf7;
    uint8_t field_0xf8;
    uint8_t field_0xf9;
    uint8_t field_0xfa;
    uint8_t field_0xfb;
    uint8_t field_0xfc;
    uint8_t field_0xfd;
    uint8_t field_0xfe;
    uint8_t field_0xff;
    uint8_t field_0x100;
    uint8_t field_0x101;
    uint8_t field_0x102;
    uint8_t field_0x103;
    uint8_t field_0x104;
    uint8_t field_0x105;
    uint8_t field_0x106;
    uint8_t field_0x107;
    uint8_t field_0x108;
    uint8_t field_0x109;
    uint8_t field_0x10a;
    uint8_t field_0x10b;
    uint8_t field_0x10c;
    uint8_t field_0x10d;
    uint8_t field_0x10e;
    uint8_t field_0x10f;
    uint8_t field_0x110;
    uint8_t field_0x111;
    uint8_t field_0x112;
    uint8_t field_0x113;
    uint8_t field_0x114;
    uint8_t field_0x115;
    uint8_t field_0x116;
    uint8_t field_0x117;
    uint8_t field_0x118;
    uint8_t field_0x119;
    uint8_t field_0x11a;
    uint8_t field_0x11b;
    uint8_t field_0x11c;
    uint8_t _pad0x11D[0x341];
    uint8_t field_0x45e;
    uint8_t field_0x45f;
    uint8_t field_0x460;
    uint8_t field_0x461;
    uint8_t field_0x462;
    uint8_t field_0x463;
    uint8_t field_0x464;
    uint8_t field_0x465;
    uint8_t field_0x466;
    uint8_t field_0x467;
    uint8_t field_0x468;
    uint8_t _pad0x469[0x581];
    uint8_t field_0x9ea;
    uint8_t field_0x9eb;
    uint8_t field_0x9ec;
    uint8_t field_0x9ed;
    uint8_t field_0x9ee;
    uint8_t field_0x9ef;
    uint8_t field_0x9f0;
    uint8_t field_0x9f1;
    uint8_t field_0x9f2;
    uint8_t field_0x9f3;
    uint8_t field_0x9f4;
    uint8_t field_0x9f5;
    uint8_t field_0x9f6;
    uint8_t field_0x9f7;
    uint8_t field_0x9f8;
    uint8_t field_0x9f9;
    uint8_t field_0x9fa;
    uint8_t field_0x9fb;
    uint8_t field_0x9fc;
    uint8_t field_0x9fd;
    uint8_t field_0x9fe;
    uint8_t field_0x9ff;
    uint8_t field_0xa00;
    uint8_t field_0xa01;
    uint8_t field_0xa02;
    uint8_t field_0xa03;
    uint8_t field_0xa04;
    uint8_t field_0xa05;
    uint8_t field_0xa06;
    uint8_t field_0xa07;
    uint8_t field_0xa08;
    uint8_t field_0xa09;
    uint8_t field_0xa0a;
    uint8_t field_0xa0b;
    uint8_t field_0xa0c;
    uint8_t field_0xa0d;
    uint8_t field_0xa0e;
    uint8_t field_0xa0f;
    uint8_t field_0xa10;
    uint8_t field_0xa11;
    uint8_t field_0xa12;
    uint8_t field_0xa13;
    uint8_t field_0xa14;
    uint8_t field_0xa15;
    uint8_t field_0xa16;
    uint8_t field_0xa17;
    uint8_t field_0xa18;
    uint8_t field_0xa19;
    uint8_t field_0xa1a;
    uint8_t field_0xa1b;
    struct D2EventStrc * pEvent;
};

#ifndef D2_DEFINED_D2EventEntryStrc
#define D2_DEFINED_D2EventEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2EventEntryStrc {
    eD2TimerType nTimerType; // type of timer, varies between unit types
    uint8_t pad_0x1;
    short nFlags;
    int nFrame;
    struct D2UnitStrc * pUnit; // unit the timer is assigned to
    int nUnitGUID; // global unique identifier of the unit
    eD2UnitType eUnitType; // unit type of the unit this timer is assigned to
    int nUnitGid; // Mostly 0, sometimes set as item uid
    struct D2TimerListStrc * pPreviousTimer; // previous timer overall
    struct D2TimerListStrc * pNextTimerList; // next timer overall
    struct D2TimerListStrc * pPreviousTimerOnUnit; // previous timer assigned to this unit
    struct D2TimerListStrc * pNextTimerOnUnit; // next timer assigned to this unit
    struct D2TimerListStrc * pTimerList; // timer list this timer belongs to
    void (__fastcall *nfpTimerFunction)(::SGAMEDATA *, struct D2UnitStrc *);
}; D2_PACKED_END

#endif // D2_DEFINED_D2EventEntryStrc
#ifndef D2_DEFINED_D2TimerStrc
#define D2_DEFINED_D2TimerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TimerStrc {
    eD2TimerType nTimerType; // the type of the timer, this varies between unit types
    uint8_t field_0x1;
    uint16_t nFlags;
    int nFrame;
    struct D2UnitStrc * pUnit; // the unit the timer is assigned to
    int nUnitGUID; // the global unique identifier of the unit the list is assigned to
    eD2UnitType eUnitType; // the unit type of the unit this timer is assigned to
    int32_t nEventKey; // passed to the timer callback as arg 4; mostly 0, sometimes an item GUID
    int32_t nEventData; // Second timer argument, passed to the callback as nEventData
    struct D2TimerStrc * pNextTimerList; // next timer in the type/frame bucket list; also the free-list link inside a pool
    struct D2TimerStrc * pPrevTimerList; // previous timer in the type/frame bucket list (sRemoveAndRecycleTimer, SetEventInternal)
    struct D2TimerStrc * pNextTimerOnUnit; // the next timer assigned to this unit
    struct D2TimerStrc * pPrevTimerOnUnit; // previous timer on the same unit: sAllocTimerToUnit links it
    BOOL (__fastcall *nfpTimerFunction)(::SGAMEDATA *, struct D2UnitStrc *, eD2TimerTypeDWORD, int32_t, int32_t); // function called when the timer ends
}; D2_PACKED_END

#endif // D2_DEFINED_D2TimerStrc
#ifndef D2_DEFINED_D2EventStrc
#define D2_DEFINED_D2EventStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2EventStrc {
    D2EventEntryStrc aEvents[600];
    struct D2EventStrc * pNext;
    struct D2EventStrc * pPrev;
}; D2_PACKED_END

#endif // D2_DEFINED_D2EventStrc
namespace D2Game::GAME::Event {

// Public API for scheduling a delayed timer. Calculates absolute frame number
// (dwGameFrame + nDelay), calls SetEventInternal with NULL fpFunction (use type's default callback). Most
// heavily used timer entry point. Used for skill durations, regen ticks, mode transitions, etc.
void __fastcall SetEvent(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, int eTimerType, int nDelay, int32_t nEventKey, int32_t nEventData);
// Walks pUnit's timer list (UNIT::SUnit::GetTimerList, then
// pNextTimerOnUnit) and removes and recycles (sRemoveAndRecycleTimer) every timer whose nTimerType equals
// nTimerType and, when nEventKey != 0, whose nEventKey equals nEventKey. It fires nothing;
// callers that want an immediate run call TriggerImmediate afterwards.
void __fastcall RemoveUnitTimersByType(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD nTimerType, int32_t nEventKey);
void __fastcall RemoveCustomTimer(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType, fpTimerFunctionUnit nfpTimerFunction);
void __fastcall FreeAllTimersForUnit(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall ClearTimerList(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit);
void __fastcall FreeTimerQueue(::SGAMEDATA * pGame);
void __fastcall AllocTimerQueue(::SGAMEDATA * pGame);
void __fastcall DispatchAllTimers(::SGAMEDATA * pGame);
uint32_t __fastcall GetTimerFrame(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType);
void __fastcall TriggerImmediate(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD nTimerType, int32_t nEventKey, int32_t nEventData);
void __fastcall SetEventMapReveal(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, eD2TimerTypeDWORD eTimerType, int32_t nFrame, fpTimerFunctionUnit fpFunction, int32_t nEventKey, int32_t nEventData);
// 12 internal functions (defined in .cpp)

} // namespace D2Game::GAME::Event