#include "Source/D2Common/Src/LogManager.h"
#include "Source/D2Common/Logging/Logging.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::Src::LogManager {

void __fastcall LoggingEnableLogFile(BOOL bEnable) {
    Logging::bLOGFILE_ENABLED = bEnable;
    if (bEnable) {
      Logging::OpenLogFile("d2log.txt");
      return;
    }
    if (!Logging::pLOGFILE) {
      return;
    }

    fclose(Logging::pLOGFILE);
    DeleteCriticalSection(&Logging::gLoggingCritSect);
    Logging::pLOGFILE = 0;
}

} // namespace D2Common::Src::LogManager