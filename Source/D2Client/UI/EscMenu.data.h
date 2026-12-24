#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2EscMenuUIFlagStrc;

// 38 records of {nEnabled,nHideable,nSavedState}. Split into three labels, so opening the ESC menu wrote 456
// bytes past a 4-byte object and read its per-flag config from garbage.
extern D2EscMenuUIFlagStrc gaEscMenuUIFlags[38];
