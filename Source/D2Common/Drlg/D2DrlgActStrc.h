#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Drlg/D2DrlgTileDataStrc.h"

// Forward declarations
struct D2DrlgStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
typedef uint32_t eD2LevelId;
#ifndef D2_DEFINED_FN_ACTCALLBACKFN
#define D2_DEFINED_FN_ACTCALLBACKFN
typedef void (__fastcall *ACTCALLBACKFN)(struct D2RoomStrc * pRoom);
#endif

struct D2DrlgEnvironmentStrc;

#ifndef D2_DEFINED_D2DrlgActStrc
#define D2_DEFINED_D2DrlgActStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgActStrc {
    eD2LevelId eLevelIdFirst; // First level in the act (used by client)
    struct D2DrlgEnvironmentStrc * pEnvironment; // Day/night environment cycle
    eD2LevelId nLevelId; // Server-side initial level ID
    int dwInitSeed; // Map generation seed
    struct D2RoomStrc * pRoom; // Head of active room linked list
    uint8_t nActNo; // Act number (0-4)
    uint8_t pad15[3]; // Padding/alignment
    D2DrlgTileDataStrc sTileCache; // Cached tile data, initialized via InitCache
    struct D2DrlgStrc * pDrlg; // DRLG act misc controller
    void (__fastcall *pCallback)(struct D2RoomStrc *); // Room allocation callback function
    int bClientSide; // BOOL - TRUE if client-side act
    int bRoomDirty; // BOOL - Set to 1 when a room is allocated (AllocRoom)
    int bDrlgDeleteIsSet; // BOOL - Set when DRLG delete is pending
    struct D2PoolManagerStrc * pMemory; // Server memory pool manager
}; D2_PACKED_END

#endif // D2_DEFINED_D2DrlgActStrc
#ifndef D2_DEFINED_D2DrlgEnvironmentStrc
#define D2_DEFINED_D2DrlgEnvironmentStrc
struct D2DrlgEnvironmentStrc {
    int nTimeIndex; // Current cycle index (0-5), wraps at 6
    int nEnvironmentData; // Current period-of-day value from environment data table
    int nTicks; // Current tick count within the cycle phase
    int nGlobalLightIntensity; // Light intensity (0-255), clamped per act
    uint32_t dwInitTick; // GetTickCount() at allocation time
    int nUnused; // Unused field, set to 0 at alloc
    uint8_t nGlobalLightRed; // Red channel of global light color
    uint8_t nGlobalLightGreen; // Green channel of global light color
    uint8_t nGlobalLightBlue; // Blue channel of global light color
    uint8_t nPad1B; // Padding
    float fCos; // Negative cosine of light angle (for intensity calculation)
    float fLast; // Previous light value, always set to 0.0
    float fSin; // Sine of light angle (for intensity calculation)
    int nTimeRate; // Current time rate multiplier from gnTimeRates table
    int nTimeRateIndex; // Index into gnTimeRates[] (0-2), cycles via SetNextTimeRate
    int bEclipse; // BOOL - TRUE during Tainted Sun quest eclipse effect
    int nLastBaseTime; // Last base time (nTicks/nTimeRate), used for change detection in UpdateCycleIndex
};

#endif // D2_DEFINED_D2DrlgEnvironmentStrc