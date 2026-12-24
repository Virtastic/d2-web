#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
typedef uint32_t eD2LevelId;

#ifndef D2_DEFINED_D2WaypointListEntryStrc
#define D2_DEFINED_D2WaypointListEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2WaypointListEntryStrc {
    eD2LevelId eLevelId;
    uint8_t bActivated;
}; D2_PACKED_END

#endif // D2_DEFINED_D2WaypointListEntryStrc
union DRAW_UI_Waypoint_Slotm8 {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int32_t nActsInGame;
    struct D2WaypointListEntryStrc * pWaypointEntry;
};

namespace D2Client::UI::Waypoint {

void __stdcall DrawWaypointGFXLoad();
void __stdcall FreeUiImages();
void __stdcall InitWaypoints();
void __stdcall SendClosePacket();
void __stdcall Shutdown();
void __stdcall PopulateList();
void __stdcall DrawWaypoint();
void __stdcall InputWaypointTravel(struct D2UIMouseMsgStrc * pMsg);
void __stdcall SendOpenPacket();
void __fastcall Init(uint8_t * pPacket);
void __stdcall InputWaypointMouseUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputWaypointMouseDown(struct D2UIMouseMsgStrc * pMsg);
// 3 internal functions (defined in .cpp)

} // namespace D2Client::UI::Waypoint