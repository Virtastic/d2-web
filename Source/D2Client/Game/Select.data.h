#pragma once

#include "Source/D2Headers/d2_platform.h"

extern int gnSelectExclusionRectLeft;
extern int gnSelectExclusionRectTop;
extern int gnSelectExclusionRectRight;

namespace D2Client::_Selection {
extern int nSelectedUnitGUID;
extern eD2UnitType eSelectedUnitType;
extern BOOL bHasSelectedUnit;
extern BOOL bCanSelectUnit;
} // namespace D2Client::_Selection
