// The NPC speech-entry lookup. It reads npcmenu's speech table and its count.

#include "Source/D2Client/UI/npcmenu.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/npcmenu.data.h"

namespace D2Client::UI::npcmenu {

BOOL __stdcall CheckSpeachVersusInteractedUnit() {
    int nSpeechIdx = 0;
    BOOL bFound = FALSE;
    while (nSpeechIdx < D2NPCSpeechCount) {
      if (bFound) {
        break;
      }
      if (D2NPCSpeech[nSpeechIdx].nNpcID == gNpcMenuState.nCurrentInteractedNpcClassId) {
        bFound = TRUE;
      } else {
        nSpeechIdx++;
      }
    }

    if (bFound == TRUE) {
      return nSpeechIdx;
    }

    return 0;
}

} // namespace D2Client::UI::npcmenu
