#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Bnclient/net_sid.h"

// Forward declarations
struct D2BNetGatewayAccessStr;
struct sockaddr;
#ifndef D2_DEFINED_FN_pfnNewsEntryCallback
#define D2_DEFINED_FN_pfnNewsEntryCallback
typedef void (__fastcall *pfnNewsEntryCallback)(uint32_t dwEntryId, char * szMessage);
#endif
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif

D2_PACKED_BEGIN struct __attribute__((packed)) BnCDKeyHashInput26 {
    uint32_t dwClientToken;
    uint32_t dwServerToken;
    uint32_t dwProductId;
    uint32_t dwPublicValue;
    uint8_t abPrivateValue[10];
}; D2_PACKED_END

struct BnDoubleHashInput {
    uint32_t dwClientToken;
    uint32_t dwServerToken;
    uint8_t sHash[20];
};

#ifndef D2_DEFINED_D2BnNewsEntryStrc
#define D2_DEFINED_D2BnNewsEntryStrc
struct D2BnNewsEntryStrc {
    uint32_t dwFlags;
    uint32_t dwTimestamp;
    char szText[1024];
};

#endif // D2_DEFINED_D2BnNewsEntryStrc
#ifndef D2_DEFINED_D2BnNewsTableStrc
#define D2_DEFINED_D2BnNewsTableStrc
struct D2BnNewsTableStrc {
    uint32_t nCapacity; // unsigned
    uint32_t nCount;
    struct D2BnNewsEntryStrc * pEntries; // 0x408-byte entries; entry layout not modelled
    uint32_t nGrowStep; // 0 -> NewsRoundToPowerOfTwo sets 8
};

#endif // D2_DEFINED_D2BnNewsTableStrc
#ifndef D2_DEFINED_D2BnReadUserDataStrc
#define D2_DEFINED_D2BnReadUserDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BnReadUserDataStrc {
    uint32_t nAccountCount;
    uint32_t nKeyCount;
    uint32_t nRequestId;
    char szValues[0];
}; D2_PACKED_END

#endif // D2_DEFINED_D2BnReadUserDataStrc
struct SID_C2S_CheckAd {
    uint32_t dwPlatformId; // 'IX86'
    uint32_t dwProductId;
    uint32_t dwLastAdId;
    uint32_t dwTimestamp;
};

struct SID_C2S_ClickAd {
    SID_C2S_ClickAd() = default;
    SID_C2S_ClickAd(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    SID_C2S_ClickAd(uint32_t dwId, uint32_t dwType) : dwAdId(dwId), dwRequestType(dwType) {}

    uint32_t dwAdId;
    uint32_t dwRequestType;
};

struct SID_C2S_ClientId2 {
    uint32_t dwServerVersion;
    uint32_t dwRegVersion;
    uint32_t dwRegAuthority;
    uint32_t dwClientId;
    uint32_t dwClientToken;
    char szComputerName[1];
    char szUserName[1023];
};

struct SID_C2S_DisplayAd {
    uint32_t dwPlatformId;
    uint32_t dwProductId;
    uint32_t dwAdId;
    char szFilename[1];
    char szUrl[1279];
};

struct SID_C2S_GetAdvListEx {
    uint32_t dwCondition1;
    uint32_t dwCondition2;
    uint32_t dwCondition3;
    uint32_t dwMaxGames;
    char szData[256]; // game name, password, statstring
};

struct SID_C2S_GetFileTime {
    uint32_t dwRequestId;
    uint32_t dwUnknown;
    char szFilename[260];
};

D2_PACKED_BEGIN struct __attribute__((packed)) SID_C2S_LogonResponse {
    uint32_t dwClientToken;
    uint32_t dwServerToken;
    D2XSHA1Strc sPasswordHash;
    char szUsername[256];
}; D2_PACKED_END

struct SID_C2S_ReportVersion {
    uint32_t dwPlatformId; // 'IX86'
    uint32_t dwProductId; // 'D2DV' or 'D2XP'
    uint32_t dwVersionByte;
    uint32_t dwExeVersion;
    uint32_t dwExeChecksum;
    char szExeInfo[256];
};

struct SID_C2S_StartAdvex3 {
    uint32_t dwState;
    uint32_t dwTimeSinceStart;
    uint32_t dwGameType;
    uint32_t dwProviderVersion;
    uint32_t dwLadderType;
    char szStrings[256]; // name\0password\0statstring\0 via 3x SStrCopy 0x100
};

struct SID_C2S_StartVersioning {
    uint32_t dwPlatformId; // 'IX86'
    uint32_t dwProductId;
    uint32_t dwVersionByte;
    uint32_t dwUnknown; // always 0
};

D2_PACKED_BEGIN struct __attribute__((packed)) SID_C2S_LocaleInfo {
    FILETIME ftSystemTime;
    FILETIME ftLocalTime;
    LONG nTimeZoneBias;
    LCID dwSystemLCID;
    LCID dwUserLCID;
    uint32_t dwUserLangId;
    char szStrings[256];
}; D2_PACKED_END

namespace Bnclient::BnSend {

void __fastcall SetServerToken(uint32_t nServerToken);
// Returns cached Battle.net server token (g_nBNetServerToken) received from SID_AUTH_INFO. Used during CD key authentication.
uint32_t __stdcall GetServerToken();
void __fastcall SetClientToken(DWORD nClientToken);
DWORD __stdcall GetBNetClientToken();
int __fastcall SendLogonResponse2(char * szText1, char * szText2);
int __fastcall SendCreateAccount2(char * szText1, char * szText2);
int __fastcall SendChangePassword(char * szText1, char * szText2, char * szNewPassword);
void __fastcall StoreCDKeyHashData(void * pKeyHashData, uint32_t nSize);
char * __fastcall SendQueryAdURL(uint32_t dwAdId);
void * __stdcall SendQueryRealms2();
void __stdcall FreeChannelListData();
char * __fastcall SendGetChannelList(int32_t bIsExpansionChar);
BOOL __fastcall SendJoinChannel(char * szText, int32_t bForceJoin, int32_t nJoinType);
BOOL __fastcall SendGetChannelList0x0AEnterChat(char * szText1, char * szText2, char * dwProductCode);
uint32_t __fastcall SendLeaveChat();
BOOL __fastcall SendChatCommand(uint8_t * szChatText);
int __stdcall SendCheckAd();
int __fastcall SendDisplayAd(char * szDestPath, void * pPoolMgr);
BOOL __fastcall SendStartAdVex3(char * szGameName, char * szGamePassword, char * szGameDescription, int32_t nFlags);
DWORD __stdcall SendKeepAlive();
int __stdcall SendLeaveGame();
BOOL __fastcall GetEnterChatResponseFlags(uint32_t * pOutFlags);
void __stdcall FreeGameListData();
void * __fastcall SendGetAdvListEx(char * szText1, char * szText2, uint32_t dwUnused, uint32_t dwUnused2);
BOOL __fastcall SendNotifyJoin(char * szText1, char * szText2);
void __fastcall StoreUserProfileData(uint8_t * pbProfileData, uint32_t nDataSize);
void * __fastcall SendLogonRealmEx(char * szRealmName, char * szPassword);
int __fastcall SendClickAd(uint32_t dwAdId, int32_t bRequestType);
uint32_t __fastcall SendWriteUserData(char * szAccount, uint32_t nCount, char * * pszKeys, char * * pszValues);
void __fastcall StoreReadUserData(uint8_t * pbReadData, uint32_t nSize);
uint32_t __fastcall SendReadUserData(char * szAccount, uint32_t nCount, uint32_t nRequestId, char * * pszKeys);
// Retrieves stored user data from previous SID_READUSERDATA (0x26) response. Copies string array data into output buffers.
int __fastcall GetStoredReadUserData(int32_t nKeyCount, int32_t nRequestId, char * * ppszOutBufs, int * pnMaxLens);
BOOL __fastcall SendSetEmail(char * szText);
BOOL __fastcall SendResetPassword(char * szText1, char * szText2);
BOOL __fastcall SendChangeEmail(char * szText1, char * szText2, char * szNewEmail);
BOOL __stdcall SendReportCrash();
void __fastcall StoreRealmQueryData(uint8_t * pbRealmData, uint32_t nSize);
void __fastcall StoreChannelListData(uint8_t * pbChannelData, uint32_t nSize);
void __fastcall StoreGameListData(uint8_t * pbGameData, uint32_t nSize);
BOOL __stdcall D2CheckExpansionGame();
void __fastcall SetConnectionState(int nConnectionState);
// lpStartAddress parameter of CreateThread
DWORD __stdcall GetDnsResults(void * lpThreadParam);
void __fastcall GetDnsRecordSync(char * * ppszDnsOutput, char * pszHost);
struct D2BNetGatewayAccessStr * __stdcall BnetLoadAndReturn();
void __fastcall GetBnetIp(char * szText, int32_t nBufferOutputLength);
// Returns current Battle.net connection state into output parameter. Validates param is non-null.
void __fastcall GetConnectionState(uint32_t * pdwOutState);
int __fastcall SendLogonRequest(char * szUsername, char * szPassword);
BOOL __stdcall WaitForLogonResponse();
int __fastcall SendCreateAccountRequest(char * szUsername, char * szPassword);
BOOL __fastcall WaitForCreateAccountResponse(uint32_t * pOutResponseCount);
int __fastcall SendChangePasswordRequest(char * szUsername, char * szOldPassword, char * szNewPassword);
BOOL __fastcall WaitForChangePasswordResponse(uint32_t * pOutResponseCount);
int __fastcall EnterChatAndJoinChannel(char * szUsername, char * szStatstring, char * szAccountName, char * szChannelName, uint32_t dwFlags);
int __stdcall SendLeaveChatThunk();
BOOL __stdcall Disconnect();
int32_t __fastcall Send(uint8_t nPacketId, char * pBytes, uint32_t nSizeNoHeader);
void __fastcall EnqueueMessage(char * szText);
uint32_t __fastcall IncomingPacketHandlerLoop(char * pBytes, uint32_t nSize);
DWORD __stdcall BnetReadFunc(uint32_t dwThreadParam);
uint32_t __fastcall GetSocketPeerName(sockaddr * pSockAddr, int * pAddrLen);
// Thread-safe wrapper around Fog::Safesock::GetSockNameDoesReturn. Returns local socket address info for Battle.net connection. Used by SID_AUTH_INFO sender.
uint32_t __fastcall GetSocketAddress(sockaddr * pOutAddr, int * pOutAddrLen);
int32_t __stdcall GetGameVersion();
char __stdcall GetProtocolVersionChar();
BOOL __stdcall IsSocketConnected();
DWORD __stdcall GetBNetThreadInitFlag();
void __fastcall SetGlobalFlag(DWORD dwThreadInitFlag);
BOOL __stdcall LogonSequence(char * szServerList);
// lpStartAddress parameter of CreateThread
int __stdcall BattleConnectFastest();
HANDLE __fastcall ConnectingToBattleNet();
void __fastcall NewsSetNewsChannel(int bIsClassic);
uint32_t __thiscall NewsRoundToPowerOfTwo(struct D2BnNewsTableStrc * pNewsTable, uint32_t dwSize);
BOOL __stdcall NewsSaveToCache();
void __stdcall NewsInvokeCallbacks();
void __fastcall TSFixedArrayUiDestructor(struct D2BnNewsTableStrc * pArray);
void __thiscall NewsReallocateNewsTable(struct D2BnNewsTableStrc * pNewsTable, uint32_t dwNewCapacity);
void __fastcall TSFixedArrayUiDestructor2(struct D2BnNewsTableStrc * pArray);
BOOL __stdcall NewsShutdown();
void __thiscall NewsSetNewsEntryCount(struct D2BnNewsTableStrc * pNewsTable, uint32_t dwNewCount);
BOOL __fastcall ReceiveNewsInfo(char * pBytes, uint32_t nSize);
BOOL __stdcall NewsLoadCachedNews();
int __fastcall SendNewsInfo(pfnNewsEntryCallback pfnMotdCallback, pfnVoidNoArgCallback pfnNewsCallback);
// Hashes CD key data using Storm SBig (SHA-1-like) algorithm. Used for both 16-char and 26-char CD keys. Produces 20-byte hash output.
void __fastcall HashCDKeyData(void * pOutHash, void * pTokenData, uint32_t nDataLength);
int __fastcall DecodeCDKeyString(uint32_t * pOutProduct, uint32_t * pOutPublic, char * szCDKey, uint32_t * pOutPrivate);
BOOL __stdcall NewsDecodeCDKeys();
// High-level CD key hash helper. Gets server token, retrieves CD key by type (0=classic, 1=expansion), and prepares hash structure for SID_AUTH_CHECK.
void __fastcall HashCDKeyByType(struct D2CDKeyHashStrc * pOutHash, uint32_t nToken, int32_t nCDKeyType);
int __fastcall SendRawBytes(void * pBytes, uint32_t nSize);
int __fastcall SendString(char * szString);
BOOL __fastcall SendGetFileTime(char * szText, uint32_t dwRequestId);
void StaticInitGpBNetNewsCache();
void StaticFiniGpBNetNewsCache();
// 6 internal functions (defined in .cpp)

} // namespace Bnclient::BnSend