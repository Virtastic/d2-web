#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ChannelUserStrc;

extern char gszCurrentChannelName[256];
extern D2ChannelUserStrc * gpCurrentChatRoomContext;
extern uint32_t gdwLastChatSendTick;
