#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2IniConfigStrc;
struct D2PoolManagerStrc;
struct DC6;
#ifndef D2_DEFINED_FN_fpRequiredUserAction
#define D2_DEFINED_FN_fpRequiredUserAction
typedef BOOL (*fpRequiredUserAction)();
#endif

namespace D2Win::Src::D2WinArchive {

struct DC6 * __fastcall ImageLoadDC6(char * szFilename, BOOL bUseDccExtension);
void __fastcall ImageFreeImage(struct DC6 * pDC6);
BOOL MessageBoxAInsertExpansionDisc();
BOOL __stdcall MessageBoxAInsertPlayDisc();
BOOL __stdcall MPQLoadAllDataMpqFiles();
struct D2PoolManagerStrc * __stdcall GetMemoryPool();
uint32_t __stdcall GetArchiveHandle();
BOOL __fastcall MPQLoadVideoMpqFiles(::fpRequiredUserAction nfpRequiredUserAction, int32_t nZero, BOOL bExpansion);
void __stdcall MPQUnloadAllMediaMpqFiles();
void __stdcall MPQUnloadAllDataMpqFiles();
BOOL __fastcall MPQLoadAllMediaMpqFiles(::fpRequiredUserAction fpInsertPlayCd, ::fpRequiredUserAction fpInsertExpansionCd, int32_t nZero, struct D2IniConfigStrc * D2IniData);

} // namespace D2Win::Src::D2WinArchive