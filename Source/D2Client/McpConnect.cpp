#include "Source/D2Client/McpConnect.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2MCPClient/Src/McpConnect.data.h"

#ifndef D2_DEFINED_FN_pfnMCPMessage
#define D2_DEFINED_FN_pfnMCPMessage
typedef void (__fastcall *pfnMCPMessage)(uint32_t nMessageId, uint32_t nDataLength, void * pMessageData);
#endif
#ifndef D2_DEFINED_FN_pfnMCPPacketCallback
#define D2_DEFINED_FN_pfnMCPPacketCallback
typedef void (__fastcall *pfnMCPPacketCallback)(uint16_t wPacketField, char * pPayload);
#endif

