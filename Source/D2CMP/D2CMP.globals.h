// Data of module D2CMP that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2CMP.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

namespace D2CMP {
extern char gszTypeNameExplicitListCELLIST[48];
} // namespace D2CMP
namespace D2CMP::Draw {
extern char gszTypeNameHashObjectChunkCELLIST[52];
} // namespace D2CMP::Draw
namespace D2CMP::SRC::CelCmp {
extern char gszTypeNameTCELENTRY[16];
extern TSExportTableSync<::CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0> gCelCmpCacheHandler;
// lpCriticalSection parameter of DeleteCriticalSection
// lpCriticalSection parameter of InitializeCriticalSection
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
extern _RTL_CRITICAL_SECTION gCelDecompressCritSect;
} // namespace D2CMP::SRC::CelCmp
namespace D2CMP::SRC::CelCmp::CELLIST {
extern char gszTypeNameCELLIST[16];
} // namespace D2CMP::SRC::CelCmp::CELLIST
