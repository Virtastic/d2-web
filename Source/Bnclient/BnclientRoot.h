#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BNetClientCallbacksStrc;
struct D2Srp;

namespace Bnclient {

// Initializes the BNet lobby chat message queue via Init, then returns a pointer to the global sgBNetClientCallbacks structure used for lobby chat callbacks.
struct D2BNetClientCallbacksStrc * __fastcall GetCallbacks();
void * __stdcall GetBnetLogFilestream();
void __fastcall IDEAEncryptDecrypt(int32_t nKeyScheduleIdx, uint16_t * pPlaintext, short * pCiphertext);
void __fastcall IdeaInitialize(int32_t nKeyScheduleIdx, int32_t bEncryptMode, uint32_t * pdwKeyMaterial);
void __fastcall SrpFreeContext(struct D2Srp * * ppContext);

} // namespace Bnclient