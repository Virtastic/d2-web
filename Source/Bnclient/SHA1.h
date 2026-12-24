#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BnSha1ContextStrc;

namespace Bnclient::SHA1 {

void __fastcall SHA1Init(struct D2BnSha1ContextStrc * context);
void __fastcall SHA1Update(struct D2BnSha1ContextStrc * context, void * data, uint32_t len);
void __fastcall SHA1Final(uint8_t * digest, struct D2BnSha1ContextStrc * context);
// 1 internal function (defined in .cpp)

} // namespace Bnclient::SHA1