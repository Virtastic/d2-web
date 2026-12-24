#pragma once

#include "Source/D2Common/Units/Units.inline.h"

namespace D2Common::Units {

static D2_FORCEINLINE int32_t GetXPosFromDynamicPathUnitInline(D2UnitStrc * pUnit) {
  int32_t nUnitType = pUnit->eUnitType;
  switch (nUnitType) {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_WARP:
      return pUnit->pPath.pStaticPath->nPosX;
  }

  if (pUnit->pPath.pDynamicPath) {
    return PATH::DynamicPath::GetXPos(pUnit->pPath.pDynamicPath);
  }

  return 0;
}

static D2_FORCEINLINE int32_t GetYPosFromDynamicPathUnitInline(D2UnitStrc * pUnit) {
  int32_t nUnitType = pUnit->eUnitType;
  switch (nUnitType) {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_WARP:
      return pUnit->pPath.pStaticPath->nPosY;
  }

  if (pUnit->pPath.pDynamicPath) {
    return PATH::DynamicPath::GetYPos(pUnit->pPath.pDynamicPath);
  }

  return 0;
}

static inline eD2UnitType GetTypeInline(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return UNIT_COUNT;
    }

    return pUnit->eUnitType;
}

static inline uint32_t CheckFlagsInline(D2UnitStrc * pUnit, eD2UnitFlags nFlags) {
    if (!pUnit) {
      return 0;
    }

    return (uint32_t)((pUnit->eUnitFlags & nFlags) != 0);
}

static inline uint32_t GetGUIDInline(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return -1;
    }

    return pUnit->nUnitGUID;
}

static inline int32_t GetClassIdInline(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return -1;
    }

    return pUnit->nClassId;
}

// The mode word is one union for every unit type, so this returns the raw mode and callers compare it with
// the enumerators of the unit type they hold (eD2ItemAnimMode_ns for an item, eD2ObjectAnimMode_ns for an
// object).
static inline uint32_t GetAnimModeInline(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return Death;
    }

    return pUnit->eAnimMode.ePlayerMode;
}

} // namespace D2Common::Units
