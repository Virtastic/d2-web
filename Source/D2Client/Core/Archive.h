#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct DC6;

namespace D2Client::Core::Archive {

struct DC6 * __fastcall ImageLoadDC6Ex(char * szFilename, BOOL bUseDccExtension);
struct DC6 * __fastcall ImageLoadWeatherDC6ToPointer(char * szFilename, uint32_t * pnSize, BOOL bUseDccExtension);
void __fastcall DC6FreeAndDelete(struct DC6 * pDC6);

} // namespace D2Client::Core::Archive