#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
#ifndef D2_DEFINED_FN_fnCUnitEventCallback
#define D2_DEFINED_FN_fnCUnitEventCallback
typedef int32_t (__fastcall *fnCUnitEventCallback)(int nClientEvent, struct D2UnitStrc * pOwnerUnit, struct D2UnitStrc * pMissile, uint32_t dwEventArg, uint32_t dwEventData1, uint32_t dwEventData2);
#endif

#ifndef D2_DEFINED_D2CUnitEventStrc
#define D2_DEFINED_D2CUnitEventStrc
struct D2CUnitEventStrc {
    int nClientEvent;
    int nEventType;
    int nEventState;
    uint32_t dwEventData1;
    uint32_t dwEventData2;
    int32_t (__fastcall *pfnCallback)(int, struct D2UnitStrc *, struct D2UnitStrc *, uint32_t, uint32_t, uint32_t);
    struct D2CUnitEventStrc * pNext;
    struct D2CUnitEventStrc * pPrev;
};

#endif // D2_DEFINED_D2CUnitEventStrc
namespace D2Client::UNIT::CUnitEvent {

void __fastcall FreeEventList(struct D2UnitStrc * pUnit);
struct D2CUnitEventStrc * __fastcall Alloc(struct D2UnitStrc * pUnit, int nClientEvent, uint32_t dwEventData1, uint32_t dwEventData2, fnCUnitEventCallback pfnCallback, int nEventType, int nEventState);
void __fastcall RemoveByTypeAndState(struct D2UnitStrc * pUnit, int32_t nEventType, int32_t nEventState);

} // namespace D2Client::UNIT::CUnitEvent