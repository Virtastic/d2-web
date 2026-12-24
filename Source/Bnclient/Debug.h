#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2IniConfigStrc;

namespace Bnclient::Debug {

void __fastcall SetLoggingFlag(struct D2IniConfigStrc * nLoggingFlag);
void BnclientDebugTrace3(char * str, ...);
// 1 internal function (defined in .cpp)

} // namespace Bnclient::Debug