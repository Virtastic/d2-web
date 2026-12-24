#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Multi::OOG::ChatDlg {

void __stdcall GameListCallback();
int __stdcall PrintCallbackSetFlag(uint32_t dwUnused);

} // namespace D2Multi::OOG::ChatDlg