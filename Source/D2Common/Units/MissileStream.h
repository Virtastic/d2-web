#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
#ifndef D2_DEFINED_FN_fpCreate
#define D2_DEFINED_FN_fpCreate
typedef int (__fastcall *fpCreate)(struct D2UnitStrc *, int, int, int, int, int, uint8_t nDirection);
#endif
#ifndef D2_DEFINED_FN_fpUnknownMissileStream
#define D2_DEFINED_FN_fpUnknownMissileStream
typedef void (__fastcall *fpUnknownMissileStream)(int);
#endif

union MissileStream_Update_Slotm14 {
    uint8_t nDirection;
    uint32_t dwPushed;
};

namespace D2Common::Units::MissileStream {

void __stdcall FreeMissileStream(struct D2UnitStrc * pUnit);
int32_t __fastcall CanHitUnit(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __stdcall Update(struct D2UnitStrc * pUnit, struct D2UnitStrc * pMissile, int32_t nTotalDamage, int32_t nDamageStep, fpCreate nfpCreate, fpUnknownMissileStream nfpUnknown);

} // namespace D2Common::Units::MissileStream