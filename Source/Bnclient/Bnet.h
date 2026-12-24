#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace Bnclient::Bnet {

int LogIndent(int32_t nIndentAction, int32_t nDelta);
void WriteLine(char * Format, ...);
void StaticInitBnetLogCriticalSection();
void StaticFiniBnetLogCriticalSection();
void StaticFiniGnBnetLogFileHandle();

} // namespace Bnclient::Bnet