#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RoomExStrc;

namespace D2Common::Drlg::OutRoom {

void __fastcall FreeDrlgOutdoorRoomData(struct D2RoomExStrc * pRoomEx);
void __fastcall FreeOutRoomEx(struct D2RoomExStrc * pRoomEx);
void __fastcall AllocOutdoorRoomData(struct D2RoomExStrc * pRoomEx);

} // namespace D2Common::Drlg::OutRoom