// The high-res timer's start-up and read side.

#include "Source/Fog/Src/LogManager.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Src/LogManager.data.h"

namespace Fog::Src::LogManager {

void InitHighResTimer() {
    InitializeCriticalSection(&gHighResTimerCS);
    int64_t qwTestTarget = 0;
    int64_t qwTestValue = (int64_t)0x29aull;
    int64_t qwResult = (int64_t)0xffffffffffffffffull;
    Atomic64Store(&qwTestTarget, &qwTestValue);
    Atomic64Load(&qwResult, &qwTestTarget);
    if (qwResult != 0x29a) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x3c);
      exit(-1);
    }

    D2HighResTimestampStrc tInitTimestamp;
    tInitTimestamp.nSeconds = _time32(nullptr);
    tInitTimestamp.dwTick = GetTickCount();
    Atomic64Store((int64_t*)&gHighResTimerInitTimestamp, (int64_t*)&tInitTimestamp);
}

// Every 30 s it takes a fresh base.
uint32_t GetHighResolutionTime() {
    D2HighResTimestampStrc tBase;
    DWORD dwNowTick = GetTickCount();
    Atomic64Load((int64_t*)&tBase, (int64_t*)&gHighResTimerInitTimestamp);
    if (dwNowTick - tBase.dwTick > 30000) {
      int nPriority = GetThreadPriority(GetCurrentThread());
      if (nPriority != THREAD_PRIORITY_ERROR_RETURN) {
        SetThreadPriority(GetCurrentThread(), nPriority);
      }

      D2HighResTimestampStrc tRefresh;
      tRefresh.nSeconds = _time32(nullptr);
      tRefresh.dwTick = GetTickCount();
      Atomic64Store((int64_t*)&gHighResTimerInitTimestamp, (int64_t*)&tRefresh);
    }

    return (dwNowTick - tBase.dwTick) / 1000 + tBase.nSeconds;
}

} // namespace Fog::Src::LogManager
