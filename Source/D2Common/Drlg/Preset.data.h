#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgPresetTypeTablesStrc;

extern D2DrlgPresetTypeTablesStrc gPresetTypeTables;

namespace D2Common::Drlg::Preset {
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
extern _RTL_CRITICAL_SECTION gDrlgFileCritSect;
} // namespace D2Common::Drlg::Preset
