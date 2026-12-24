#pragma once

#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/Path.h"

// Direction from a point to one of its 8 neighbours, laid out [dy + 1][dx + 1]; -1 at the centre.
extern int32_t gaPathDirectionLookupTable[9];

