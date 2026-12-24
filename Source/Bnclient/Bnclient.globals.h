// Data of module Bnclient that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside Bnclient.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BNetGatewayAccessStr;

namespace Bnclient {
// lpCriticalSection parameter of InitializeCriticalSection
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
// lpCriticalSection parameter of DeleteCriticalSection
extern _RTL_CRITICAL_SECTION gBnMessQueueCritSect;
extern uint32_t g_nBattleNetConnectionState;
extern uint8_t g_IDEAKeySchedules[312];
} // namespace Bnclient
namespace Bnclient::_net_sid {
extern uint8_t gaNetSidSubstitutionBox[480];
extern char g_szBnetConnectionStateString[128];
extern uintptr_t g_nBattleNetConnectionData;
} // namespace Bnclient::_net_sid
namespace Bnclient::BnDownload {
extern unsigned int gnNetworkSendState;
extern char gbBnetFtpFileTransferActive[256];
extern char gszBNetChatInputBuffer[260];
// lpCriticalSection parameter of LeaveCriticalSection
// lpCriticalSection parameter of EnterCriticalSection
extern _RTL_CRITICAL_SECTION gBnDownloadCritSect;
} // namespace Bnclient::BnDownload
namespace Bnclient::Bnet {
extern int gnBnetLogFileHandle;
extern unsigned int gbBnetLogInitialized;
} // namespace Bnclient::Bnet
namespace Bnclient::BnSend {
extern D2BNetGatewayAccessStr ActualRealmInfo;
} // namespace Bnclient::BnSend
