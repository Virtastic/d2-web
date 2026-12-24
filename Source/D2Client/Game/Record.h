#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2GameRecordEntryStrc
#define D2_DEFINED_D2GameRecordEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameRecordEntryStrc {
    int nGameIndex;
    uint32_t uMsg;
    WPARAM wParam;
    LPARAM lParam;
}; D2_PACKED_END

#endif // D2_DEFINED_D2GameRecordEntryStrc
#ifndef D2_DEFINED_D2GameRecordFileHeaderStrc
#define D2_DEFINED_D2GameRecordFileHeaderStrc
struct D2GameRecordFileHeaderStrc {
    int nVersion; // must be 1
    int nBlockCount; // signed
    int nLastBlockEntries;
    int nStepCount;
    uint32_t dwSeed; // SetupRecording pushes it after loading
};

#endif // D2_DEFINED_D2GameRecordFileHeaderStrc
#ifndef D2_DEFINED_D2GameRecordStrc
#define D2_DEFINED_D2GameRecordStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameRecordStrc {
    D2GameRecordEntryStrc pEntry[500];
    int nEntrySize;
    int nPlaybackIndex;
    struct D2GameRecordStrc * pNext;
}; D2_PACKED_END

#endif // D2_DEFINED_D2GameRecordStrc
namespace D2Client::GAME::Record {

void __stdcall AllocGameRecord();
void __stdcall AddGameEntry(uint32_t uMsg, WPARAM wParam, LPARAM lParam);
void __fastcall HandleWinProcMsg(uint32_t uMsg, WPARAM wParam, LPARAM lParam);
void __stdcall SaveGameRecordToFile();
void __stdcall LoadGameRecordFromFile();
void __stdcall FreeGameRecord();
void __fastcall ReplayRecordedWindowMessage(struct D2GameRecordEntryStrc * pIndex);
void __stdcall InitRecording();
BOOL __stdcall IsNotRecording();
void __stdcall CallCloseRecordingFunc(LPCSTR szFile, int nLine, LPCSTR szExpression);
void __stdcall SetCleanupFunc();
void __stdcall SetPlaybackActive();
BOOL __stdcall IsRecording();
BOOL __stdcall IsPlaybackActive();
void __stdcall StopRecordingSetFlags();
void __stdcall RecordCurrentStep();

} // namespace D2Client::GAME::Record