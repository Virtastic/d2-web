#include "Source/D2Common/Chat/Ignorelist/IgnoreList.h"
#include "Source/D2Common/Chat/Ignorelist.h"
#include "Source/D2Common/Chat/Ignorelist/MappingEntryNode.h"
#include "Source/D2Common/Chat/Ignorelist/StringEntryNode.h"
#include "Source/Fog/Fog.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Chat/Chat.h"
#include "Source/D2Common/Chat/Ignorelist/ChatIgnoreList.h"

int32_t IgnoreList::GetPersistentSetting() {
    return this->nPersistentIgnore;
}

void IgnoreList::SavePersistentSetting(int32_t nPersistent) {
    this->nPersistentIgnore = nPersistent;
    Storm::Source::SReg::SRegSaveValue("Diablo II", "Persistent Ignore", 0, nPersistent);
}

namespace D2Common::Chat::Ignorelist::IgnoreList {

int32_t __thiscall AppendLineToFile(::IgnoreList * pThis, char * szLine) {
    int32_t bIsEnabled;
    FILE* _File;
    int nCloseResult;
    uint32_t bSuccess;
    char szPath[256];
    if (szLine && *szLine != '\0') {
      bIsEnabled = pThis->GetPersistentSetting();
      if (bIsEnabled) {
        bSuccess = 0;
        Storm::Source::SSTR::SStrCopy(szPath, szLine, sizeof(szPath));
        Storm::Source::SSTR::SStrPack(szPath, "\n", sizeof(szPath));
        _File = fopen(pThis->szIgnoreFilePath, "at+");
        pThis->pAppendFile = _File;
        if (_File) {
          fwrite(szPath, Storm::Source::SSTR::SStrLen(szPath), 1, _File);
          nCloseResult = fclose(pThis->pAppendFile);
          bSuccess = (uint32_t)!nCloseResult;
        }

        return bSuccess;
      }
    }

    return 0;
}

} // namespace D2Common::Chat::Ignorelist::IgnoreList