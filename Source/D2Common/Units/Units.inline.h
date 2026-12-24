#pragma once

#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/Path/DynamicPath.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Units {

#if defined(__EMSCRIPTEN__)
__attribute__((used))  // other units call it: an optimised build must still emit it
#endif
inline eD2UnitType __fastcall GetType(D2UnitStrc * pUnit) {
    eD2UnitType eUnitType = UNIT_COUNT;
    if (pUnit) {
      eUnitType = pUnit->eUnitType;
    }

    return eUnitType;
}

__attribute__((noinline)) inline uint32_t __fastcall CheckFlags(D2UnitStrc * pUnit, eD2UnitFlags nFlagsC4) {
    if (!pUnit) {
      return 0;
    }

    return (uint32_t)((pUnit->eUnitFlags & nFlagsC4) != 0);
}

__attribute__((noinline)) inline int32_t __fastcall GetGUID(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return -1;
    }

    return pUnit->nUnitGUID;
}

__attribute__((noinline)) inline int32_t __fastcall GetClassId(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return -1;
    }

    return pUnit->nClassId;
}

inline eD2PlayerAnimMode __fastcall GetAnimMode(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return Death;
    }

    return pUnit->eAnimMode.ePlayerMode;
}

__attribute__((noinline)) inline int32_t __fastcall GetXPosFromDynamicPathUnit(D2UnitStrc * pUnit) {
    eD2UnitType eUnitType = pUnit->eUnitType;
    if (eUnitType != UNIT_OBJECT && ((int)eUnitType <= 3 || (int)eUnitType > 5)) {
      int32_t nXPos;
      if (pUnit->pPath.pDynamicPath) {
        nXPos = PATH::DynamicPath::GetXPos(pUnit->pPath.pDynamicPath);
        return nXPos;
      }

      return 0;
    }

    return pUnit->pPath.pStaticPath->nPosX;
}

__attribute__((noinline)) inline int32_t __fastcall GetYPosFromDynamicPathUnit(D2UnitStrc * pUnit) {
    eD2UnitType eUnitType = pUnit->eUnitType;
    if (eUnitType != UNIT_OBJECT && ((int)eUnitType <= 3 || (int)eUnitType > 5)) {
      int32_t nYPos;
      if (pUnit->pPath.pDynamicPath) {
        nYPos = PATH::DynamicPath::GetYPos(pUnit->pPath.pDynamicPath);
        return nYPos;
      }

      return 0;
    }

    return pUnit->pPath.pStaticPath->nPosY;
}

__attribute__((noinline)) inline uint32_t __fastcall CheckFlagWithMask(D2UnitStrc * pUnit, uint32_t dwMask) {
    if (!pUnit) {
      return 0;
    }

    return (uint32_t)((pUnit->eUnitFlagsEx & dwMask) != 0);
}

inline D2PoolManagerStrc * __fastcall GetMemPool(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return nullptr;
    }

    return pUnit->pMemory;
}

} // namespace D2Common::Units