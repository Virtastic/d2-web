#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArchiveStrc;
struct EHExceptionRecord;
struct EHRegistrationNode;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;

#ifndef D2_DEFINED_D2FogArchiveStrc
#define D2_DEFINED_D2FogArchiveStrc
struct D2FogArchiveStrc {
    struct D2ArchiveStrc * hArchive; // Storm archive opened by FindMpqFromDiskOrCd; ArchiveFreeMpqFile passes it to SFileCloseArchive
    char szArchivePath[260]; // full path FindMpqFromDiskOrCd resolved (written at +4)
};

#endif // D2_DEFINED_D2FogArchiveStrc
namespace Fog {

BOOL __stdcall D2CheckExpansionGame();
int32_t __stdcall GetAsyncFileCount();
void __stdcall Unknown7();
float __stdcall MathSinTableF32GetOffset(int32_t findex);
float __stdcall MathSinTableF32Get(uint32_t findex);
void __fastcall ThreadingDeleteCriticalSectionThunk(void * pElement);
void __stdcall Unknown1();
void __stdcall Unknown2();
int32_t __stdcall Unknown8();
void __stdcall Unknown3();
void __stdcall Unknown4();
void __stdcall Unknown5();
void __fastcall ThreadingEnterCriticalSectionThunk(void * pElement);
void __fastcall ThreadingLeaveCriticalSectionThunk(void * pElement);

} // namespace Fog