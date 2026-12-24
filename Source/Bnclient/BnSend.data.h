#pragma once

#include "Source/D2Headers/d2_platform.h"

extern uint32_t g_nBNetServerToken;
extern uint32_t g_nBNetClientToken;
extern void * g_pBNetGameListData;
extern void * gpBNetWriteUserData;
extern uint32_t g_dwNewsTimestamp;

namespace Bnclient::BnSend {
extern char gszTypeNameNewsTableItem[24];
} // namespace Bnclient::BnSend
extern uint32_t g_pfnNewsChannelCallback;
extern pfnNewsEntryCallback g_pfnMotdCallback;
extern pfnVoidNoArgCallback g_pfnNewsCallback;
extern D2BnNewsTableStrc g_nNewsMaxCacheSize;
extern uint32_t g_nFirstUnreadNewsIndex;
