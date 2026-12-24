#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GameRecordStrc;
typedef void (__stdcall *pfnFaultError)(LPCSTR szFile, int nLine, LPCSTR szExpression);

extern D2GameRecordStrc gsGameRecordContext;

namespace D2Client::GAME::Record {
extern pfnFaultError CleanUpFn;
extern uint32_t NotRecording;
extern BOOL SettedUp;
extern BOOL gbIsRecording;
extern BOOL gbIsPlaybackActive;
} // namespace D2Client::GAME::Record
