#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2HoverTextStrc;
struct D2PoolManagerStrc;
struct EHExceptionRecord;
struct EHRegistrationNode;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;

namespace D2Common::Chat {

struct D2HoverTextStrc * __stdcall Alloc(struct D2PoolManagerStrc * pMemory, char * szMessage, int32_t nDuration);
void __stdcall Free(struct D2PoolManagerStrc * pMemory, struct D2HoverTextStrc * pHoverText);
int32_t __stdcall GetExpireFrame(struct D2HoverTextStrc * pHover);
void __stdcall TextCopyHoverMessageString(struct D2HoverTextStrc * pHover, char * szMessageOut);
void * __stdcall HoverTextGetTextLineList(struct D2HoverTextStrc * pHover);
void __stdcall HoverTextSetTextLineList(struct D2HoverTextStrc * pHoverText, void * pTextLineList);
uint8_t __stdcall GetLanguageCode(struct D2HoverTextStrc * pHoverText);
void __stdcall SetLanguageCode(struct D2HoverTextStrc * pHover, uint8_t nLanguageCode);

} // namespace D2Common::Chat