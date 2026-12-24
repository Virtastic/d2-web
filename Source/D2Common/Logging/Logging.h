#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Logging {

void LogLine(int32_t nGame, int32_t nFrame, int32_t nClient, int32_t nLogType, char * szFilename, int32_t nLine, char * szFormatString, ...);
int32_t __fastcall OpenLogFile(char * szLogFileName);
void __stdcall CloseLogging();
// 1 internal function (defined in .cpp)

} // namespace D2Common::Logging