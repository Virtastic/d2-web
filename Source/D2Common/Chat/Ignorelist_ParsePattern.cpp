#include "Source/D2Common/Chat/Ignorelist.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Common/Chat/Ignorelist/IgnoreList.h"
#include "Source/D2Common/Chat/Ignorelist/MappingEntryNode.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Chat/Chat.h"
#include "Source/Storm/Storm.h"
#include "Source/Storm/H/stpl.h"
#include "Source/D2Common/Chat/Ignorelist/StringEntryNode.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Common/Chat/Ignorelist/ChatIgnoreList.h"
#include <new>

namespace D2Common::Chat::Ignorelist {

int __thiscall ParsePattern(::IgnoreList * pThis, char * szText1, char * szText2, int32_t nBufferSize) {
    if (!szText2) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1a0);
      exit(-1);
    }

    *szText2 = '\0';
    char cPatternBuf[256] = "";
    ExtractSuffix(pThis, szText1, cPatternBuf, 0x100);
    if (cPatternBuf[0] == '\0') {
      ExtractPrefix(pThis, szText1, cPatternBuf, 0x100);
    }

    Storm::Source::SSTR::SStrCopy(szText2, cPatternBuf, nBufferSize);
    return 0;
}

} // namespace D2Common::Chat::Ignorelist
