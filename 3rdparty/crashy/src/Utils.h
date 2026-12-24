#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

struct D2FogDebugModuleEntryStrc;
struct D2FogDebugModuleTableStrc;
struct D2SkillsTxt;

#include "3rdparty/crashy/include/crashy/crashy.h"

#ifdef LoadLibrary
#undef LoadLibrary
#endif

namespace Fog::_3rdparty::crashy {

void __stdcall StaticInitS_mainThread();

} // namespace Fog::_3rdparty::crashy

namespace Fog::_3rdparty::crashy::StackFrame {
uint32_t * __fastcall StackFrame(uint32_t * pStruct);
} // namespace Fog::_3rdparty::crashy::StackFrame
namespace Fog::_3rdparty::crashy::ModuleInfo {
struct D2SkillsTxt * __fastcall ModuleInfo(struct D2SkillsTxt * pSkillsTxt);
} // namespace Fog::_3rdparty::crashy::ModuleInfo

namespace Fog::_3rdparty::crashy::NDebugHelp {
bool __stdcall LoadLibrary();
void __stdcall Initialize();
void __stdcall Terminate();
} // namespace Fog::_3rdparty::crashy::NDebugHelp
