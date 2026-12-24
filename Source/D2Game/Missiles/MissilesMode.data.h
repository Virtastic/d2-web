#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2MissileSrvDoFuncData;
struct D2UnitStrc;
typedef int (__fastcall *fpMissileSrvDoFuncData)(D2UnitStrc * pUnit, void * pContext);

extern D2MissileSrvDoFuncData gaMissileSrvDoFuncTable[9];
