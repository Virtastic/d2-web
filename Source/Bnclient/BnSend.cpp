#include "Source/Bnclient/BnSend.h"
#include "Source/Bnclient/BNGatewayAccess.h"
#include "Source/Bnclient/BnDownload.h"
#include "Source/Bnclient/BnMessQueue.h"
#include "Source/Bnclient/Bnet.h"
#include "Source/Bnclient/Cache.h"
#include "Source/Bnclient/Debug.h"
#include "Source/D2Headers/D2MinMax.h"
#include "Source/D2Client/D2BNetGatewayAccessStr.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Chat/Ignorelist/IgnoreList.h"
#include "Source/Fog/Fog.h"
#include "Source/globals/globals.h"
#include "Source/Bnclient/Bnclient.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/Bnclient/BnSend.data.h"
#include "Source/Bnclient/net_sid.data.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_pfnNewsEntryCallback
#define D2_DEFINED_FN_pfnNewsEntryCallback
typedef void (__fastcall *pfnNewsEntryCallback)(uint32_t dwEntryId, char * szMessage);
#endif
#ifndef D2_DEFINED_FN_pfnVoidNoArgCallback
#define D2_DEFINED_FN_pfnVoidNoArgCallback
typedef void (__stdcall *pfnVoidNoArgCallback)();
#endif

namespace Bnclient::BnSend {
char gszTypeNameNewsTableItem[24] = {
    '.',
    '?',
    'A',
    'U',
    'I',
    't',
    'e',
    'm',
    '@',
    'N',
    'e',
    'w',
    's',
    'T',
    'a',
    'b',
    'l',
    'e',
    '@',
    '@',
    '\x00',
    '\x00',
    '\x00',
    '\x00'
};
} // namespace Bnclient::BnSend
uint32_t g_nBNetServerToken = 0;
uint32_t g_nBNetClientToken = 0;
static char * g_pBNetChannelListData = 0;
static void * gpRealmQueryData = 0;
void * g_pBNetGameListData = 0;
void * gpBNetWriteUserData = 0;
static D2BnReadUserDataStrc * g_pBNetReadUserData = 0;
static void * g_pBNetCDKeyHashData = 0;
static uint32_t g_nBNetConnectionState = 0;
static D2NetDataStrc * g_pBNetSocketData = 0;
static LONG gnBnetReadInProgress = 0;
static uint32_t gbBNetSocketConnected = 0;
static LONG gbBnetDisconnectRequested = 0;
static LONG gnBnetConnectInProgress = 0;
static uint32_t g_nBNetThreadInitFlag = 0;
uint32_t g_pfnNewsChannelCallback = 0;
pfnNewsEntryCallback g_pfnMotdCallback = (pfnNewsEntryCallback)0;
pfnVoidNoArgCallback g_pfnNewsCallback = (pfnVoidNoArgCallback)0;
D2BnNewsTableStrc g_nNewsMaxCacheSize = {};
uint32_t g_nFirstUnreadNewsIndex = 0;
uint32_t g_dwNewsTimestamp = 0;

namespace Bnclient::BnSend {

static D2NetDataStrc* __stdcall CompareExchangeSocketData(D2NetDataStrc* nExchange, D2NetDataStrc* nComparand);

int __fastcall SendLogonResponse2(char * szText1, char * szText2) {
    SID_C2S_LogonResponse dwClientToken;
    BnDoubleHashInput dwTickCount;
    char szPasswordLower[256];
    _net_sid::ResetRequireResponse(0x3a);
    Storm::Source::SSTR::SStrCopy(szPasswordLower, szText2, sizeof(szPasswordLower));
    uint32_t nLen = Storm::Source::SSTR::SStrLen(szPasswordLower);
    CharLowerBuffA(szPasswordLower, nLen);
    dwTickCount.dwClientToken = GetTickCount();
    dwTickCount.dwServerToken = g_nBNetServerToken;
    _net_sid::XSHA1((D2XSHA1Strc*)dwTickCount.sHash, szPasswordLower, nLen);
    dwClientToken.dwClientToken = dwTickCount.dwClientToken;
    dwClientToken.dwServerToken = dwTickCount.dwServerToken;
    _net_sid::XSHA1(&dwClientToken.sPasswordHash, (char*)&dwTickCount, 0x1c);
    uint32_t nUsernameLen = Storm::Source::SSTR::SStrCopy(dwClientToken.szUsername, szText1, sizeof(dwClientToken.szUsername));
    nUsernameLen += 0x1d;
    Send(0x3a, (char*)&dwClientToken, nUsernameLen);
    return 1;
}

int __fastcall SendCreateAccount2(char * szText1, char * szText2) {
    D2XSHA1Strc sha1Password;
    char szUsername[256];
    char szPasswordLower[256];
    Storm::Source::SSTR::SStrCopy(szPasswordLower, szText2, sizeof(szPasswordLower));
    uint32_t nLen = Storm::Source::SSTR::SStrLen(szPasswordLower);
    CharLowerBuffA(szPasswordLower, nLen);
    _net_sid::XSHA1(&sha1Password, szPasswordLower, nLen);
    uint32_t nUsernameLen = Storm::Source::SSTR::SStrCopy(szUsername, szText1, sizeof(szUsername));
    nUsernameLen += 0x15;
    Send(0x3d, (char*)&sha1Password, nUsernameLen);
    return 1;
}

int __fastcall SendChangePassword(char * szText1, char * szText2, char * szNewPassword) {
    // Frame slots -596..-8 are ONE object: &dwClientToken is passed out and the callee reaches the rest by
    // byte offset.
    struct __frame0_t {
      uint32_t dwClientToken;
      uint32_t dwServerToken;
      D2XSHA1Strc sha1OldCombined;
      D2XSHA1Strc sha1NewPassword;
      char szUsername[256];
      BnDoubleHashInput dwTickCount;
      char szPasswordLower[256];
    };
    __frame0_t __frame0;
    Storm::Source::SSTR::SStrCopy(__frame0.szPasswordLower, szText2, sizeof(__frame0.szPasswordLower));
    uint32_t nLen = Storm::Source::SSTR::SStrLen(__frame0.szPasswordLower);
    CharLowerBuffA(__frame0.szPasswordLower, nLen);
    __frame0.dwTickCount.dwClientToken = GetTickCount();
    __frame0.dwTickCount.dwServerToken = g_nBNetServerToken;
    _net_sid::XSHA1((D2XSHA1Strc*)__frame0.dwTickCount.sHash, __frame0.szPasswordLower, nLen);
    Storm::Source::SSTR::SStrCopy(__frame0.szPasswordLower, szNewPassword, sizeof(__frame0.szPasswordLower));
    uint32_t nStrLen = Storm::Source::SSTR::SStrLen(__frame0.szPasswordLower);
    CharLowerBuffA(__frame0.szPasswordLower, nStrLen);
    __frame0.dwClientToken = __frame0.dwTickCount.dwClientToken;
    __frame0.dwServerToken = __frame0.dwTickCount.dwServerToken;
    _net_sid::XSHA1(&__frame0.sha1OldCombined, (char*)&__frame0.dwTickCount, 0x1c);
    _net_sid::XSHA1(&__frame0.sha1NewPassword, __frame0.szPasswordLower, nStrLen);
    nStrLen = Storm::Source::SSTR::SStrCopy(__frame0.szUsername, szText1, sizeof(__frame0.szUsername));
    nStrLen += 0x31;
    Send(0x31, (char*)&__frame0.dwClientToken, nStrLen);
    return 1;
}

void __fastcall StoreCDKeyHashData(void * pKeyHashData, uint32_t nSize) {
    if (g_pBNetCDKeyHashData) {
      Storm::Source::SMem::SMemFree(g_pBNetCDKeyHashData, ".\\BnSend.cpp", 0x188, 0);
    }

    // The address that starts 4 bytes in is a server's string, so there is one to
    // read and it ends, whatever the answer's size.
    g_pBNetCDKeyHashData = Storm::Source::SMem::SMemAlloc(nSize + 5, ".\\BnSend.cpp", 0x189, 0);
    memset(g_pBNetCDKeyHashData, 0, nSize + 5);
    memcpy(g_pBNetCDKeyHashData, pKeyHashData, nSize);
}

char * __fastcall SendQueryAdURL(uint32_t dwAdId) {
    uint32_t dwAdType = dwAdId;
    _net_sid::ResetRequireResponse(0x41);
    int32_t nSendResult = Send(0x41, (char*)&dwAdType, 4);
    if (nSendResult < 0) {
      return nullptr;
    }

    _net_sid::WaitForPacketId(0x41);
    if (!g_pBNetCDKeyHashData) {
      return nullptr;
    }

    return (char*)((char*)g_pBNetCDKeyHashData + 4);
}

// SID_QUERYREALMS2 (0x40) client request sender. Queries available Battle.net realms. Packet format: empty
// (no payload). Sends request, waits for 0x40 response containing realm list with names and descriptions.
// Returns gpRealmQueryData on success, 0 on send failure.
void * __stdcall SendQueryRealms2() {
    _net_sid::ResetRequireResponse(0x40);
    int32_t nSendResult = Send(0x40, nullptr, 0);
    if (nSendResult < 0) {
      return nullptr;
    }

    _net_sid::WaitForPacketId(0x40);
    return gpRealmQueryData;
}

void __stdcall FreeChannelListData() {
    if (g_pBNetChannelListData) {
      D2_FREE_AT(g_pBNetChannelListData, ".\\BnSend.cpp", 0x1ef);
    }

    g_pBNetChannelListData = 0;
}

char * __fastcall SendGetChannelList(int32_t bIsExpansionChar) {
    uint32_t dwChannelFlags = 0;
    BOOL bIsExpansion = BnSend::D2CheckExpansionGame();
    if (bIsExpansion && !bIsExpansionChar) {
      dwChannelFlags |= 1;
    }

    _net_sid::ResetRequireResponse(0xb);
    Send(0xb, (char*)&dwChannelFlags, 4);
    _net_sid::WaitForPacketId(0xb);
    return g_pBNetChannelListData;
}

// SID_JOINCHANNEL (0x0C): the join flags, then the channel name.
struct D2SidJoinChannelPacketStrc {
    uint32_t dwJoinFlags;
    char szChannel[256];
};

BOOL __fastcall SendJoinChannel(char * szText, int32_t bForceJoin, int32_t nJoinType) {
    D2SidJoinChannelPacketStrc sPacket;
    memset(&sPacket, 0, sizeof(sPacket));
    if (szText && *szText) {
      sPacket.dwJoinFlags = bForceJoin ? 2 : 0;
      Storm::Source::SSTR::SStrCopy(sPacket.szChannel, szText, sizeof(sPacket.szChannel));
    } else {
      sPacket.dwJoinFlags = 1;
      if (BnSend::D2CheckExpansionGame() && !nJoinType) {
        sPacket.dwJoinFlags |= 4;
      }
      Storm::Source::SSTR::SStrCopy(sPacket.szChannel, "Diablo II", sizeof(sPacket.szChannel));
    }

    Send(0xc, (char*)&sPacket, strlen(sPacket.szChannel) + 5);
    return TRUE;
}

BOOL __fastcall SendGetChannelList0x0AEnterChat(char * szText1, char * szText2, char * dwProductCode) {
    int dwProductVersion = BnSend::D2CheckExpansionGame() ? 0x44325850 : 0x44324456;
    Send(0xb, (char*)&dwProductVersion, 4);
    char szPacketBuf[512] = {0};
    Storm::Source::SSTR::SStrCopy(szPacketBuf, szText1, 0x100);
    Storm::Source::SSTR::SStrCopy(szPacketBuf + strlen(szPacketBuf) + 1, szText2, 0x100);
    return Send(10, szPacketBuf, (uint32_t)(strlen(szPacketBuf) + 1 + strlen(szPacketBuf + strlen(szPacketBuf) + 1) + 1)) >= 0;
}

uint32_t __fastcall SendLeaveChat() {
    int32_t nSendResult = Send(0x10, nullptr, 0);
    return (uint32_t)(nSendResult >= 0);
}

BOOL __fastcall SendChatCommand(uint8_t * szChatText) {
    uint16_t wUnicodeBuf[512];
    uint8_t szUtf8Buf[512];
    if (!szChatText || !strlen((char*)szChatText)) {
      return FALSE;
    }

    uint32_t nLength = Storm::Source::SSTR::TransTblLatin1ToUnicode(wUnicodeBuf, szChatText, 0x1ff);
    if (!nLength) {
      return FALSE;
    }

    wUnicodeBuf[nLength] = 0;
    if (Storm::Source::SSTR::SUniConvertUTF16to8(szUtf8Buf, 0x1ff, wUnicodeBuf, 0x1ff, (int*)&nLength, nullptr)) {
      return FALSE;
    }

    szUtf8Buf[nLength] = 0;
    return Send(0xe, (char*)szUtf8Buf, nLength) >= 0;
}

int __stdcall SendCheckAd() {
    SID_C2S_CheckAd aGameTag;
    aGameTag.dwPlatformId = 0x49583836; // 'IX86'
    BOOL bIsExpansion = BnSend::D2CheckExpansionGame();
    aGameTag.dwProductId = bIsExpansion ? 0x44325850 : 0x44324456;
    aGameTag.dwLastAdId = g_dwLastAdId;
    aGameTag.dwTimestamp = _time32(nullptr);
    Send(0x15, (char*)&aGameTag, 0x10);
    return 1;
}

int __fastcall SendDisplayAd(char * szDestPath, void * pPoolMgr) {
    struct __frame0_t {
      char acPlatformId[4];
      int nGameCode;
      uint32_t dwLastAdId;
      uint8_t byReserved0;
      uint8_t byReserved1;
      uint8_t __pad14[1278];
    };
    __frame0_t __frame0;
    memcpy(__frame0.acPlatformId, "68XI", sizeof(__frame0.acPlatformId));
    BOOL bIsExpansion = BnSend::D2CheckExpansionGame();
    __frame0.nGameCode = bIsExpansion ? 0x44325850 : 0x44324456;
    __frame0.dwLastAdId = g_dwLastAdId;
    __frame0.byReserved0 = 0;
    __frame0.byReserved1 = 0;
    Send(0x21, __frame0.acPlatformId, 0xe);
    return 1;
}

BOOL __fastcall SendStartAdVex3(char * szGameName, char * szGamePassword, char * szGameDescription, int32_t nFlags) {
    SID_C2S_StartAdvex3 adwHeader;
    adwHeader.dwState = 0;
    adwHeader.dwTimeSinceStart = 0;
    adwHeader.dwGameType = nFlags;
    adwHeader.dwProviderVersion = 0;
    adwHeader.dwLadderType = 0;
    if (!szGameName) {
      szGameName = "";
    }
    if (!szGamePassword) {
      szGamePassword = "";
    }
    if (!szGameDescription) {
      szGameDescription = "";
    }
    if (*szGamePassword) {
      adwHeader.dwState = 1;
    }

    char* pCursor = adwHeader.szStrings;
    pCursor += Storm::Source::SSTR::SStrCopy(pCursor, szGameName, 0x100) + 1;
    pCursor += Storm::Source::SSTR::SStrCopy(pCursor, szGamePassword, 0x100) + 1;
    size_t nPacketSize = pCursor - adwHeader.szStrings + Storm::Source::SSTR::SStrCopy(pCursor, szGameDescription, 0x100) + 0x15;
    Send(0x1c, (char*)&adwHeader, (uint32_t)nPacketSize);
    return 1;
}

DWORD __stdcall SendKeepAlive() {
    Send(2, nullptr, 0);
    return 1;
}

int __stdcall SendLeaveGame() {
    ::IgnoreList* ppIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
    ppIgnoreList->ClearAccountMappings();
    Send(0x1f, nullptr, 0);
    return 1;
}

BOOL __fastcall GetEnterChatResponseFlags(uint32_t * pOutFlags) {
    uint32_t dwFlags = _net_sid::GetPacketResponseFlag(0x1c);
    *pOutFlags = dwFlags;
    BOOL bRequiredAnswer = _net_sid::GetRequiredAnswer(0x1c);
    return bRequiredAnswer;
}

void __stdcall FreeGameListData() {
    if (g_pBNetGameListData) {
      D2_FREE_AT(g_pBNetGameListData, ".\\BnSend.cpp", 0x36a);
    }

    g_pBNetGameListData = 0;
}

void * __fastcall SendGetAdvListEx(char * szText1, char * szText2, uint32_t dwUnused, uint32_t dwUnused2) {
    SID_C2S_GetAdvListEx aPacketBuf;
    aPacketBuf.dwCondition1 = 0;
    aPacketBuf.dwCondition2 = 0;
    aPacketBuf.dwCondition3 = 0;
    aPacketBuf.dwMaxGames = 0x19;
    char* pCursor = aPacketBuf.szData;
    if (szText1) {
      pCursor += Storm::Source::SSTR::SStrCopy(pCursor, szText1, 0x100) + 1;
    } else {
      pCursor += Storm::Source::SSTR::SStrCopy(pCursor, "", 0x100) + 1;
    }
    if (szText2) {
      pCursor += Storm::Source::SSTR::SStrCopy(pCursor, szText2, 0x100) + 1;
    } else {
      pCursor += Storm::Source::SSTR::SStrCopy(pCursor, "", 0x100) + 1;
    }
    size_t nPacketSize = pCursor - aPacketBuf.szData + Storm::Source::SSTR::SStrCopy(pCursor, "", 0x100) + 0x11;
    _net_sid::ResetRequireResponse(9);
    Send(9, (char*)&aPacketBuf, (uint32_t)nPacketSize);
    _net_sid::WaitForPacketId(9);
    return g_pBNetGameListData;
}

BOOL __fastcall SendNotifyJoin(char * szText1, char * szText2) {
    char szData[512];
    int adwHeader[2];
    BOOL bIsExpansion = BnSend::D2CheckExpansionGame();
    adwHeader[0] = bIsExpansion ? 0x44325850 : 0x44324456;
    adwHeader[1] = 0xe;
    char* pCursor = szData;
    pCursor += Storm::Source::SSTR::SStrCopy(pCursor, szText1, 0x100) + 1;
    uint32_t nLength = Storm::Source::SSTR::SStrCopy(pCursor, szText2, 0x100);
    nLength += (pCursor - szData) + 9;
    Send(0x22, (char*)adwHeader, nLength);
    return 1;
}

void __fastcall StoreUserProfileData(uint8_t * pbProfileData, uint32_t nDataSize) {
    if (gpBNetWriteUserData) {
      D2_FREE_AT(gpBNetWriteUserData, ".\\BnSend.cpp", 0x3b2);
    }

    gpBNetWriteUserData = 0;
    gpBNetWriteUserData = D2_ALLOC_AT(nDataSize + sizeof(uint32_t), ".\\BnSend.cpp", 0x3bb);
    // A 4-byte length header ahead of the data (size_t was 8 bytes on a 64-bit target).
    *(uint32_t*)gpBNetWriteUserData = nDataSize;
    memcpy((void*)((char*)gpBNetWriteUserData + 4), pbProfileData, nDataSize);
    if (!(nDataSize != 8 && nDataSize >= 0x48)) {
      return;
    }

    uint32_t* pHostShortField = (uint32_t*)((char*)gpBNetWriteUserData + 0x18);
    u_short wNetShort = htons(*(u_short*)((char*)gpBNetWriteUserData + 0x18));
    *pHostShortField = (uint32_t)wNetShort;
}

// SID_LOGONREALMEX (0x3E) client request sender. Computes double-SHA1 password hash for realm logon. Packet
// format: (DWORD)ClientToken, (BYTE[20])PasswordHash, (STRING)RealmName. Hash computed as
// SHA1(SHA1(ClientToken, ServerToken, Password)). Sends request, waits for 0x3E response containing MCP
// server connection info. Increments gnBNetRealmClientToken client token counter.
void * __fastcall SendLogonRealmEx(char * szRealmName, char * szPassword) {
    static uint32_t gnBNetRealmClientToken;

    int32_t nSendLen;
    void* pUserData;
    char abPacketBuf[280];
    char abHashInput[28];
    if (!szRealmName) {
      return nullptr;
    }

    *(uint32_t*)abHashInput = ++gnBNetRealmClientToken;
    *(uint32_t*)(abHashInput + 4) = g_nBNetServerToken;
    _net_sid::XSHA1((D2XSHA1Strc*)(abHashInput + 8), szPassword, (int)strlen(szPassword));
    *(uint32_t*)abPacketBuf = gnBNetRealmClientToken;
    _net_sid::XSHA1((D2XSHA1Strc*)(abPacketBuf + 4), abHashInput, 0x1c);
    int nRealmLen = Storm::Source::SSTR::SStrCopy(abPacketBuf + 0x18, szRealmName, 0x100) + 1;
    _net_sid::ResetRequireResponse(0x3e);
    nSendLen = Send(0x3e, abPacketBuf, nRealmLen + 0x18);
    if (nSendLen < 0) {
      return nullptr;
    }

    _net_sid::WaitForPacketId(0x3e);
    pUserData = gpBNetWriteUserData;
    return pUserData;
}

int __fastcall SendClickAd(uint32_t dwAdId, int32_t bRequestType) {
    SID_C2S_ClickAd sPacket;
    sPacket.dwAdId = dwAdId;
    sPacket.dwRequestType = (uint32_t)(bRequestType != 0);
    Send(0x16, (char*)&sPacket, 8);
    return 1;
}

uint32_t __fastcall SendWriteUserData(char * szAccount, uint32_t nCount, char * * pszKeys, char * * pszValues) {
    uint32_t nIdx;
    int nStringsSize = Storm::Source::SSTR::SStrLen(szAccount) + 1;
    for (nIdx = 0; nIdx < nCount; nIdx++) {
      nStringsSize += Storm::Source::SSTR::SStrLen(pszKeys[nIdx]) + 1;
      nStringsSize += Storm::Source::SSTR::SStrLen(pszValues[nIdx]) + 1;
    }

    uint32_t* pPacketBuf = (uint32_t*)D2_ALLOC_AT(nStringsSize + 2 * sizeof(uint32_t), ".\\BnSend.cpp", 0x4c4);
    pPacketBuf[0] = 1;
    pPacketBuf[1] = nCount;
    char* szBufferOutput = (char*)(pPacketBuf + 2);
    szBufferOutput += Storm::Source::SSTR::SStrCopy(szBufferOutput, szAccount, 0x7fffffff) + 1;
    for (nIdx = 0; nIdx < nCount; nIdx++) {
      szBufferOutput += Storm::Source::SSTR::SStrCopy(szBufferOutput, pszKeys[nIdx], 0x7fffffff) + 1;
    }

    for (nIdx = 0; nIdx < nCount; nIdx++) {
      szBufferOutput += Storm::Source::SSTR::SStrCopy(szBufferOutput, pszValues[nIdx], 0x7fffffff) + 1;
    }

    _net_sid::ResetRequireResponse(0x27);
    uint32_t bSent = Send(0x27, (char*)pPacketBuf, (uint32_t)(szBufferOutput - (char*)pPacketBuf)) >= 0;
    D2_FREE_AT(pPacketBuf, ".\\BnSend.cpp", 0x4e0);
    return bSent;
}

void __fastcall StoreReadUserData(uint8_t * pbReadData, uint32_t nSize) {
    if (g_pBNetReadUserData) {
      D2_FREE_AT(g_pBNetReadUserData, ".\\BnSend.cpp", 0x4ec);
    }

    g_pBNetReadUserData = (D2BnReadUserDataStrc*)D2_ALLOC_AT(nSize, ".\\BnSend.cpp", 0x4ed);
    memcpy(g_pBNetReadUserData, pbReadData, nSize);
}

uint32_t __fastcall SendReadUserData(char * szAccount, uint32_t nCount, uint32_t nRequestId, char * * pszKeys) {
    uint32_t nIdx;
    uint32_t nLen = Storm::Source::SSTR::SStrLen(szAccount);
    int nStringsSize = nLen + 1;
    for (nIdx = 0; nIdx < nCount; nIdx++) {
      nLen = Storm::Source::SSTR::SStrLen(pszKeys[nIdx]);
      nStringsSize = nStringsSize + 1 + nLen;
    }

    char* pPacketBuf = (char*)D2_ALLOC_AT(nStringsSize + 3 * sizeof(uint32_t), ".\\BnSend.cpp", 0x506);
    *(uint32_t*)pPacketBuf = 1;
    *(uint32_t*)(pPacketBuf + 4) = nCount;
    *(uint32_t*)(pPacketBuf + 8) = nRequestId;
    char* szBufferOutput = pPacketBuf + 0xc;
    nLen = Storm::Source::SSTR::SStrCopy(szBufferOutput, szAccount, 0x7fffffff);
    szBufferOutput += nLen + 1;
    for (nRequestId = 0; nRequestId < nCount; nRequestId++) {
      nLen = Storm::Source::SSTR::SStrCopy(szBufferOutput, pszKeys[nRequestId], 0x7fffffff);
      szBufferOutput += nLen + 1;
    }

    _net_sid::ResetRequireResponse(0x26);
    BOOL bResult = Send(0x26, pPacketBuf, (uint32_t)((intptr_t)szBufferOutput - (intptr_t)pPacketBuf)) >= 0;
    D2_FREE_AT(pPacketBuf, ".\\BnSend.cpp", 0x521);
    return bResult != FALSE;
}

// Retrieves stored user data from previous SID_READUSERDATA (0x26) response. Copies string array data into output buffers.
int __fastcall GetStoredReadUserData(int32_t nKeyCount, int32_t nRequestId, char * * ppszOutBufs, int * pnMaxLens) {
    if (!_net_sid::GetRequiredAnswer(0x26)) {
      return 0;
    }
    if (g_pBNetReadUserData && g_pBNetReadUserData->nAccountCount == 1 && g_pBNetReadUserData->nKeyCount == nKeyCount && g_pBNetReadUserData->nRequestId == nRequestId) {
      char* pszSrc = (char*)(g_pBNetReadUserData + 1);
      for (uint32_t i = 0; i < (uint32_t)nKeyCount; i++) {
        if (*pszSrc) {
          strncpy(ppszOutBufs[i], pszSrc, pnMaxLens[i]);
          ppszOutBufs[i][pnMaxLens[i]] = '\0';
        } else {
          ppszOutBufs[i][0] = '\0';
        }

        pszSrc += Storm::Source::SSTR::SStrLen(pszSrc) + 1;
      }

      return 1;
    }

    return 0;
}

BOOL __fastcall SendSetEmail(char * szText) {
    uint32_t nStrLen;
    char szEmailBuf[256];
    int32_t nLine;
    if (!szText) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x55d);
      exit(-1);
    } else {
      nStrLen = Storm::Source::SSTR::SStrLen(szText);
      if (!(nStrLen < 0x100)) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x565);
        exit(-1);
      }

      memcpy(szEmailBuf, szText, nStrLen);
      szEmailBuf[nStrLen] = '\0';
      nLine = Send(0x59, szEmailBuf, nStrLen + 1);
      return (uint32_t)(nLine >= 0);
    }
}

BOOL __fastcall SendResetPassword(char * szText1, char * szText2) {
    int32_t nSendResult;
    uint32_t nSize1;
    uint32_t nSize2;
    char szPacketBuf[512];
    if (!szText1) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x578);
      exit(-1);
    }
    if (*szText1 == '\0') {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x579);
      exit(-1);
    }
    if (!szText2 || *szText2 == '\0') {
      return 0;
    }

    nSize1 = Storm::Source::SSTR::SStrLen(szText1);
    nSize1 += 1;
    if (!(nSize1 <= 0x100)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x581);
      exit(-1);
    }

    memcpy(szPacketBuf, szText1, nSize1);
    nSize2 = Storm::Source::SSTR::SStrLen(szText2);
    nSize2 += 1;
    if (!(nSize2 <= 0x100)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x588);
      exit(-1);
    }

    memcpy(szPacketBuf + nSize1, szText2, nSize2);
    nSendResult = Send(0x5a, szPacketBuf, nSize2 + nSize1);
    return (uint32_t)(nSendResult >= 0);
}

BOOL __fastcall SendChangeEmail(char * szText1, char * szText2, char * szNewEmail) {
    char szPacketBuf[768];
    if (!szText1) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x599);
      exit(-1);
    }
    if (*szText1 == '\0') {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x59a);
      exit(-1);
    }
    if (!szText2 || *szText2 == '\0' || !szNewEmail || *szNewEmail == '\0') {
      return 0;
    }

    uint32_t nSize1 = Storm::Source::SSTR::SStrLen(szText1) + 1;
    if (!(nSize1 <= 0x100)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5a4);
      exit(-1);
    }
    if (nSize1 > 0x100) {
      nSize1 = 0x100;
    }

    memcpy(szPacketBuf, szText1, nSize1);
    char* pCursor = szPacketBuf + nSize1;
    uint32_t nSize2 = Storm::Source::SSTR::SStrLen(szText2) + 1;
    if (!(nSize2 <= 0x100)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5ac);
      exit(-1);
    }
    if (nSize2 > 0x100) {
      nSize2 = 0x100;
    }

    memcpy(pCursor, szText2, nSize2);
    pCursor += nSize2;
    uint32_t nSize3 = Storm::Source::SSTR::SStrLen(szNewEmail) + 1;
    if (!(nSize3 <= 0x100)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x5b4);
      exit(-1);
    }
    if (nSize3 > 0x100) {
      nSize3 = 0x100;
    }

    memcpy(pCursor, szNewEmail, nSize3);
    return Send(0x5b, szPacketBuf, nSize3 + nSize2 + nSize1) >= 0;
}

// Mach-O prefixes C symbols with an underscore, ELF does not.
int ERRORMANAGER_ReturnFalse(void* pOutBuffer, uint32_t* pnBufferSize) __asm__("_ZN3Fog3Src12ErrorManager24ERRORMANAGER_ReturnFalseEPvPj");

BOOL __stdcall SendReportCrash() {
    char szCrashDumpBuf[1500];
    uint32_t nCrashDumpSize = 0x5dc;
    BOOL bHasCrashDump = ERRORMANAGER_ReturnFalse(szCrashDumpBuf, &nCrashDumpSize);
    if (!bHasCrashDump) {
      return 0;
    }

    int32_t nSendResult = Send(0x5d, szCrashDumpBuf, nCrashDumpSize);
    return (uint32_t)(nSendResult >= 0);
}

void __fastcall StoreRealmQueryData(uint8_t * pbRealmData, uint32_t nSize) {
    if (gpRealmQueryData) {
      D2_FREE_AT(gpRealmQueryData, ".\\BnSend.cpp", 0x19a);
    }

    gpRealmQueryData = 0;
    gpRealmQueryData = D2_ALLOC_AT(nSize, ".\\BnSend.cpp", 0x16b);
    memcpy(gpRealmQueryData, pbRealmData, nSize);
}

void __fastcall StoreChannelListData(uint8_t * pbChannelData, uint32_t nSize) {
    if (g_pBNetChannelListData) {
      D2_FREE_AT(g_pBNetChannelListData, ".\\BnSend.cpp", 0x1ef);
    }

    g_pBNetChannelListData = 0;
    g_pBNetChannelListData = (char*)D2_ALLOC_AT(nSize, ".\\BnSend.cpp", 0x1e6);
    memcpy(g_pBNetChannelListData, pbChannelData, nSize);
}

void __fastcall StoreGameListData(uint8_t * pbGameData, uint32_t nSize) {
    if (g_pBNetGameListData) {
      D2_FREE_AT(g_pBNetGameListData, ".\\BnSend.cpp", 0x36a);
    }

    g_pBNetGameListData = 0;
    g_pBNetGameListData = D2_ALLOC_AT(nSize, ".\\BnSend.cpp", 0x326);
    memcpy(g_pBNetGameListData, pbGameData, nSize);
}

static inline D2NetDataStrc* __stdcall CompareExchangeSocketData(D2NetDataStrc* nExchange, D2NetDataStrc* nComparand) {
    D2NetDataStrc* pSocketData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, nExchange, nComparand);
    return pSocketData;
}

BOOL __stdcall D2CheckExpansionGame() {
    return ::Fog::D2CheckExpansionGame();
}

void __fastcall SetConnectionState(int nConnectionState) {
    g_nBNetConnectionState = nConnectionState;
    Sleep(10);
}

// lpStartAddress parameter of CreateThread
DWORD __stdcall GetDnsResults(void * lpThreadParam) {
    static uint32_t gInAddrBnetLookupAddr;
    static char * gInAddrBnetLookupAddrList;
    static hostent gsHostentBnetLookup = {};

    char* szOutBuf = ((char**)lpThreadParam)[0];
    const char* szHost = ((char**)lpThreadParam)[1];
    hostent* pHostEnt;
    if (isdigit(*szHost)) {
      const uint32_t dwInetAddr = inet_addr(szHost);
      if (dwInetAddr == INADDR_NONE) {
        Bnet::WriteLine("ERROR GetServersList: inet_addr failed to convert IP (%d)", WSAGetLastError());
        return 0;
      }
      gsHostentBnetLookup.h_addr_list = &gInAddrBnetLookupAddrList;
      gInAddrBnetLookupAddrList = (char*)&gInAddrBnetLookupAddr;
      pHostEnt = &gsHostentBnetLookup;
      gInAddrBnetLookupAddr = dwInetAddr;
    } else {
      pHostEnt = gethostbyname(szHost);
      if (!pHostEnt) {
        Bnet::WriteLine("ERROR GetServersList: gethostbyname failed to get server list (%d)", WSAGetLastError());
        return 0;
      }
    }

    char** ppAddrList = pHostEnt->h_addr_list;
    int nAddrCount = 0;
    Debug::BnclientDebugTrace3("");
    Debug::BnclientDebugTrace3("Original servlist:");
    while (ppAddrList[nAddrCount]) {
      Debug::BnclientDebugTrace3("%d --> %s", nAddrCount, inet_ntoa(*(in_addr*)ppAddrList[nAddrCount]));
      ++nAddrCount;
    }
    Debug::BnclientDebugTrace3("");
    Debug::BnclientDebugTrace3("Scrambled servlist:");

    srand(GetTickCount());
    for (int i = 0; i < nAddrCount - 1; ++i) {
      const int nSwap = rand() * (nAddrCount - 1 - i) / 0x8000 + i;
      if (i > nSwap) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1ad);
        exit(-1);
      }
      Debug::BnclientDebugTrace3("%d <-> %d SWAP", i, nSwap);
      const uint32_t dwAddr = ((in_addr*)ppAddrList[i])->s_addr;
      ((in_addr*)ppAddrList[i])->s_addr = ((in_addr*)ppAddrList[nSwap])->s_addr;
      ((in_addr*)ppAddrList[nSwap])->s_addr = dwAddr;
    }
    Debug::BnclientDebugTrace3("");

    char* szWriteCursor = szOutBuf;
    for (char** ppAddr = pHostEnt->h_addr_list; *ppAddr; ++ppAddr) {
      szWriteCursor += Storm::Source::SSTR::SStrCopy(szWriteCursor, inet_ntoa(*(in_addr*)*ppAddr), 0x7fffffff);
      szWriteCursor += Storm::Source::SSTR::SStrCopy(szWriteCursor, ";", 0x7fffffff);
    }
    if (szWriteCursor > szOutBuf) {
      szWriteCursor[-1] = '\0';
    }
    return 1;
}

void __fastcall GetDnsRecordSync(char * * ppszDnsOutput, char * pszHost) {
    static D2DnsThreadParamStrc tDnsThreadParam = {};

    g_nBNetConnectionState = 1;
    Sleep(10);
    *(uint8_t*)ppszDnsOutput = 0;
    DWORD dwThreadId = 0;
    tDnsThreadParam.pszOut = (char*)ppszDnsOutput;
    tDnsThreadParam.pszHost = pszHost;
    HANDLE hThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)GetDnsResults, &tDnsThreadParam, 0, &dwThreadId);
    int nCancelFlag = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
    while (true) {
      DWORD dwWaitResult;
      if (nCancelFlag) {
        break;
      }

      dwWaitResult = WaitForSingleObject(hThread, 0);
      if (!dwWaitResult) {
        break;
      }

      Sleep(10);
      nCancelFlag = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
    }
}

D2BNetGatewayAccessStr * __stdcall BnetLoadAndReturn() {
    BNGatewayAccess::Load(&ActualRealmInfo);
    return &ActualRealmInfo;
}

void __fastcall GetBnetIp(char * szText, int32_t nBufferOutputLength) {
    char szRegistryBuf[256];
    *szText = '\0';
    BNGatewayAccess::Load(&ActualRealmInfo);
    int32_t bHasRegistryOverride = nBufferOutputLength;
    Storm::Source::SSTR::SStrCopy(szText, BNGatewayAccess::DNS(&ActualRealmInfo, ActualRealmInfo.nCurGatewayIdx), bHasRegistryOverride);
    bHasRegistryOverride = Storm::Source::SReg::SRegLoadString("Diablo II", "BNETIP", 0, szRegistryBuf, sizeof(szRegistryBuf));
    if (bHasRegistryOverride) {
      Storm::Source::SSTR::SStrCopy(szText, szRegistryBuf, nBufferOutputLength);
    }
}

// Returns current Battle.net connection state into output parameter. Validates param is non-null.
void __fastcall GetConnectionState(uint32_t * pdwOutState) {
    if (!pdwOutState) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x280);
      exit(-1);
    }

    *pdwOutState = g_nBNetConnectionState;
}

int __fastcall SendLogonRequest(char * szUsername, char * szPassword) {
    int nSendResult;
    DWORD dwClientToken = GetBNetClientToken();
    switch (dwClientToken) {
      case 0:
        {
          _net_sid::ResetRequireResponse(0x3a);
          SendLogonResponse2(szUsername, szPassword);
          return 1;
        }
      case 1:
        {
          _net_sid::ResetRequireResponse(0x54);
          nSendResult = _net_sid::SendAuthAccountLogon(szUsername, szPassword);
          return nSendResult;
        }
      default:
        {
          return 0;
        }
    }
}

BOOL __stdcall WaitForLogonResponse() {
    if (_net_sid::GetReadyFlag()) {
      SetStateIfZero(0x12);
      return 0;
    }

    switch (GetBNetClientToken()) {
      case 0:
        return _net_sid::GetRequiredAnswer(0x3a);
      case 1:
        return _net_sid::GetRequiredAnswer(0x54);
    }

    return 0;
}

int __fastcall SendCreateAccountRequest(char * szUsername, char * szPassword) {
    int nSendResult;
    DWORD dwClientToken = GetBNetClientToken();
    switch (dwClientToken) {
      case 0:
        {
          _net_sid::ResetRequireResponse(0x3d);
          SendCreateAccount2(szUsername, szPassword);
          return 1;
        }
      case 1:
        {
          _net_sid::ResetRequireResponse(0x52);
          nSendResult = _net_sid::SendAuthAccountCreate(szUsername, szPassword);
          return nSendResult;
        }
      default:
        {
          return 0;
        }
    }
}

BOOL __fastcall WaitForCreateAccountResponse(uint32_t * pOutResponseCount) {
    BOOL bGotAnswer;
    uint32_t nResponseCount = _net_sid::GetResponseCount2();
    *pOutResponseCount = nResponseCount;
    DWORD dwClientToken = GetBNetClientToken();
    switch (dwClientToken) {
      case 0:
        {
          bGotAnswer = _net_sid::GetRequiredAnswer(0x3d);
          return bGotAnswer;
        }
      case 1:
        {
          bGotAnswer = _net_sid::GetRequiredAnswer(0x52);
          return bGotAnswer;
        }
      default:
        {
          return 0;
        }
    }
}

int __fastcall SendChangePasswordRequest(char * szUsername, char * szOldPassword, char * szNewPassword) {
    int nSendResult;
    DWORD dwClientToken = GetBNetClientToken();
    switch (dwClientToken) {
      case 0:
        {
          _net_sid::ResetRequireResponse(0x31);
          SendChangePassword(szUsername, szOldPassword, szNewPassword);
          return 1;
        }
      case 1:
        {
          _net_sid::ResetRequireResponse(0x56);
          nSendResult = _net_sid::SendAuthAccountChange(szUsername, szOldPassword, szNewPassword);
          return nSendResult;
        }
      default:
        {
          return 0;
        }
    }
}

BOOL __fastcall WaitForChangePasswordResponse(uint32_t * pOutResponseCount) {
    BOOL bGotAnswer;
    uint32_t nResponseCount = _net_sid::GetResponseCount1();
    *pOutResponseCount = nResponseCount;
    DWORD dwClientToken = GetBNetClientToken();
    switch (dwClientToken) {
      case 0:
        {
          bGotAnswer = _net_sid::GetRequiredAnswer(0x31);
          return bGotAnswer;
        }
      case 1:
        {
          bGotAnswer = _net_sid::GetRequiredAnswer(0x56);
          return bGotAnswer;
        }
      default:
        {
          return 0;
        }
    }
}

int __fastcall EnterChatAndJoinChannel(char * szUsername, char * szStatstring, char * szAccountName, char * szChannelName, uint32_t dwFlags) {
    NewsSetNewsChannel(dwFlags & 1);
    _net_sid::ResetRequireResponse(10);
    SendGetChannelList0x0AEnterChat(szUsername, szStatstring, szAccountName);
    if (dwFlags & 2) {
      SendJoinChannel(szChannelName, 1, dwFlags & 1);
    }

    _net_sid::WaitForPacketId(10);
    BOOL bReadyFlag = _net_sid::GetReadyFlag();
    if (bReadyFlag) {
      SetStateIfZero(0xe);
    } else {
      SetStateFlag1(0);
    }

    return 1;
}

int __stdcall SendLeaveChatThunk() {
    SendLeaveChat();
    return 1;
}

BOOL __stdcall Disconnect() {
    FreeChannelListData();
    FreeGameListData();
    Cache::FreeAll();
    ClearAll();
    _net_sid::FreeSRP();
    InterlockedExchange(&gbBnetDisconnectRequested, 1);
    int nAtomicVal = InterlockedCompareExchange(&gnBnetReadInProgress, 0, 0);
    while (nAtomicVal) {
      Sleep(10);
      nAtomicVal = InterlockedCompareExchange(&gnBnetReadInProgress, 0, 0);
    }

    D2NetDataStrc* pNetData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (pNetData) {
      D2NetDataStrc* pOldNetData;
      _net_sid::SetReadyFlag();
      nAtomicVal = InterlockedCompareExchange(&gnBnetConnectInProgress, 0, 0);
      while (nAtomicVal) {
        Sleep(10);
        nAtomicVal = InterlockedCompareExchange(&gnBnetConnectInProgress, 0, 0);
      }

      pOldNetData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, pNetData);
      if (pOldNetData == pNetData) {
        Fog::Src::Safesock::Free(pNetData);
      }
    }

    BnDownload::SetCancelFlag();
    uint32_t bHasActiveDownloads = BnDownload::HasActiveDownloads();
    while (bHasActiveDownloads) {
      Sleep(10);
      bHasActiveDownloads = BnDownload::HasActiveDownloads();
    }

    LONG nReceiveThreadFlag = InterlockedCompareExchange(&gnBnetConnectInProgress, 0, 0);
    if (!nReceiveThreadFlag) {
      return 1;
    }

    nAtomicVal = 0;
    do {
      nAtomicVal += 100;
      Sleep(10);
      if (nAtomicVal > 0x3c) {
        return 0;
      }

      nReceiveThreadFlag = InterlockedCompareExchange(&gnBnetConnectInProgress, 0, 0);
    } while (nReceiveThreadFlag);

    return 1;
}

int32_t __fastcall Send(uint8_t nPacketId, char * pBytes, uint32_t nSizeNoHeader) {
    int32_t nBytesSent;
    char chHeader[4];
    char chRealPacket[8192];
    chHeader[0] = -1;
    chHeader[1] = nPacketId;
    *(uint16_t*)((char*)&chHeader + 2) = (short int)nSizeNoHeader + 4;
    D2NetDataStrc* pSafesock = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (pSafesock) {
      LONG lInterlockedReadyFlag;
      lInterlockedReadyFlag = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
      if (!lInterlockedReadyFlag) {
        if (!pBytes) {
          nSizeNoHeader = 0;
        }

        uint32_t nPacketSize = nSizeNoHeader + 4;
        Storm::Source::SMem::SMemCopy(chRealPacket, chHeader, sizeof(chHeader));
        if (pBytes && nPacketSize < 0x2000) {
          Storm::Source::SMem::SMemCopy(chRealPacket + 4, pBytes, nSizeNoHeader);
        }

        nBytesSent = Fog::Src::Safesock::WSASocket2Send(pSafesock, chRealPacket, nPacketSize);
        return nBytesSent;
      }
    }

    _net_sid::SetReadyFlag();
    return 0;
}

void __fastcall EnqueueMessage(char * szText) {
    EnqueueString(1, szText);
}

// BATTLE.NET PACKET DISPATCH LOOP Iterates over received network buffer, scanning for 0xFF packet start
// markers and dispatching complete packets to IncomingPacketHandler. For each packet: validates 4-byte header
// (0xFF, ID, size_lo, size_hi), checks if buffer contains full packet based on 2-byte little-endian size
// field, dispatches packet data (excluding 4-byte header) to handler, advances buffer pointer by packet size.
// Returns pointer to remaining unparsed buffer data for next iteration.
uint32_t __fastcall IncomingPacketHandlerLoop(char * pBytes, uint32_t nSize) {
    int nBytesProcessed;
    char* pScanPtr = pBytes;
    do {
      if (*pScanPtr != -1) {
        nBytesProcessed = (int)(pScanPtr - pBytes);
        do {
          if (nBytesProcessed >= (int)nSize) {
            break;
          }

          pScanPtr++;
          nBytesProcessed++;
        } while (*pScanPtr != -1);
      }
      uint16_t wPacketSize = *(uint16_t*)(pScanPtr + 2);
      size_t nRemaining = pBytes - pScanPtr + nSize;
      if (nRemaining < 4 || (int)nRemaining < (int)wPacketSize) {
        uint32_t nLeftover = (uint32_t)(pBytes - pScanPtr + nSize);
        memcpy(pBytes, pScanPtr, nLeftover);
        return nLeftover;
      }

      _net_sid::IncomingPacketHandler(pScanPtr[1], pScanPtr + 4, wPacketSize - 4);
      pScanPtr += wPacketSize;
    } while (true);
}

DWORD __stdcall BnetReadFunc(uint32_t dwThreadParam) {
    DWORD dwResult = 1;
    int32_t nBytesRead;
    DWORD dwCurrentTick;
    char chRecvBuf[8196];
    LONG lInterlockedResult = InterlockedIncrement(&gnBnetReadInProgress);
    if (lInterlockedResult > 1) {
      InterlockedDecrement(&gnBnetReadInProgress);
      return 1;
    }

    int nPollResult = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
    while (!nPollResult && !gbBNetSocketConnected) {
      Sleep(10);
      nPollResult = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
    }

    DWORD dwLastKeepaliveTick = GetTickCount();
    uint32_t pBufPos = 0;
    D2NetDataStrc* pSafesock = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    do {
      if (!pSafesock) {
        break;
      }
      if (pSafesock->bBlocked) {
        break;
      }

      lInterlockedResult = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
      if (lInterlockedResult) {
        break;
      }

      nPollResult = Fog::Src::Safesock::PollReadReady(pSafesock);
      pSafesock = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
      if (!pSafesock) {
        break;
      }
      if (pSafesock->bBlocked) {
        break;
      }

      lInterlockedResult = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
      if (lInterlockedResult) {
        break;
      }
      if (nPollResult) {
        nBytesRead = Fog::Src::Safesock::WSASocket2Read(pSafesock, chRecvBuf + pBufPos, 0x2000 - pBufPos);
        if (nBytesRead <= 0) {
          _net_sid::SetReadyFlag();
          dwResult = 0;
          break;
        }

        pBufPos = IncomingPacketHandlerLoop(chRecvBuf, nBytesRead + pBufPos);
      }

      dwCurrentTick = GetTickCount();
      if (dwCurrentTick - dwLastKeepaliveTick >= 180000) {
        Send(0, nullptr, 0);
        dwLastKeepaliveTick = dwCurrentTick;
      }

      pSafesock = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    } while (true);

    InterlockedDecrement(&gnBnetReadInProgress);
    return dwResult;
}

uint32_t __fastcall GetSocketPeerName(sockaddr * pSockAddr, int * pAddrLen) {
    D2NetDataStrc* pNetData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (pNetData) {
      uint32_t nResult;
      nResult = Fog::Src::Safesock::GetPeerNameDoesReturn(pNetData, pSockAddr, pAddrLen);
      return nResult;
    }

    return 0;
}

// Thread-safe wrapper around Fog::Safesock::GetSockNameDoesReturn. Returns local socket address info for Battle.net connection. Used by SID_AUTH_INFO sender.
uint32_t __fastcall GetSocketAddress(sockaddr * pOutAddr, int * pOutAddrLen) {
    D2NetDataStrc* pNetData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (pNetData) {
      uint32_t nResult;
      nResult = Fog::Src::Safesock::GetSockNameDoesReturn(pNetData, pOutAddr, pOutAddrLen);
      return nResult;
    }

    return 0;
}

int32_t __stdcall GetGameVersion() {
    return 0xe;
}

char __stdcall GetProtocolVersionChar() {
    return 'G';
}

// Bnclient was built against winsock.h, whose FD_SET appends while the set has room. The
// winsock2.h macro scans for a duplicate first, which the original never does.
#define BNCLIENT_FD_SET(fd, set) do { if (((fd_set*)(set))->fd_count < FD_SETSIZE) ((fd_set*)(set))->fd_array[((fd_set*)(set))->fd_count++] = (fd); } while (0)

BOOL __stdcall IsSocketConnected() {
    intptr_t nSIDState[2];
    _net_sid::GetState(nSIDState);
    BOOL nReadyFlag = _net_sid::GetReadyFlag();
    if (!nReadyFlag && !nSIDState[0]) {
      D2NetDataStrc* pSocketData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
      if (pSocketData) {
        return 1;
      }
    }
    return 0;
}

DWORD __stdcall GetBNetThreadInitFlag() {
    return g_nBNetThreadInitFlag;
}

void __fastcall SetGlobalFlag(DWORD dwThreadInitFlag) {
    g_nBNetThreadInitFlag = dwThreadInitFlag;
}

// Battle.net connection orchestrator. Manages full logon sequence: server selection via fastest-connect test
// (select on 64 candidate sockets, 5-second timeout per batch), protocol init (0x01 byte), SID_AUTHINFO
// (0x50) handshake, SID_AUTHCHECK (0x51) version/CD-key verification. Uses non-blocking socket multiplexing
// across up to 32 server candidates. Connection state machine: 2=searching, 3=accessing accounts, 4=checking
// version. Stores final socket in g_pBNetSocketData via InterlockedCompareExchange.
BOOL __stdcall LogonSequence(char * szServerList) {
    // One server being raced: its host name and the socket opened to it.
    struct D2BnServerCandidateStrc {
      char szHost[0x100];
      D2NetDataStrc* pNetData;
      uint32_t dwUnused;
    };
    D2BnServerCandidateStrc aCandidates[32];

    Debug::BnclientDebugTrace3("sFastestConnect()");
    memset(aCandidates, 0, sizeof(aCandidates));
    BnDownload::ResetState(0x66);
    if (!szServerList) {
      return 1;
    }

    gbBNetSocketConnected = 0;
    g_nBNetConnectionState = 2;
    Sleep(10);
    Bnet::WriteLine("searching for the fastest server");

    char* pszToken = strtok(szServerList, " ,;");
    int nCandidateCount = 0;
    DWORD dwLastTick = GetTickCount() - 5000;
    timeval tvTimeout;
    tvTimeout.tv_sec = 1;
    tvTimeout.tv_usec = 0;
    int nSelectTimeouts = 0;
    D2NetDataStrc* pWinner = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (!pWinner) {
      D2BnServerCandidateStrc* pNextCandidate = aCandidates;
      do {
        if (InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0)) {
          break;
        }

        if (GetTickCount() - dwLastTick >= 5000) {
          dwLastTick = GetTickCount();
          if (pszToken && *pszToken && nCandidateCount < 32) {
            Debug::BnclientDebugTrace3("  Try to connect to %s", pszToken);
            strcpy(pNextCandidate->szHost, pszToken);
            pNextCandidate->pNetData = Fog::Src::Safesock::Create(pNextCandidate->szHost, 6112, (LPTHREAD_START_ROUTINE)BnetReadFunc, nullptr, "Client->BNet", 1);
            ++nCandidateCount;
            ++pNextCandidate;
            pszToken = strtok(nullptr, " ,;");
          }
        }

        fd_set fdWriteSet;
        fd_set fdExceptSet;
        FD_ZERO(&fdWriteSet);
        FD_ZERO(&fdExceptSet);
        int nActive = 0;
        for (int i = 0; i < nCandidateCount; ++i) {
          if (aCandidates[i].pNetData) {
            SOCKET hSocket = aCandidates[i].pNetData->hSocket;
            BNCLIENT_FD_SET(hSocket, &fdWriteSet);
            BNCLIENT_FD_SET(hSocket, &fdExceptSet);
            ++nActive;
          }
        }

        if (!nActive) {
          if (!pszToken || !*pszToken) {
            break;
          }
          Sleep(10);
          continue;
        }

        int nResult = select(0x40, nullptr, &fdWriteSet, &fdExceptSet, &tvTimeout);
        if (!nResult) {
          if (nSelectTimeouts++ > 60) {
            break;
          }
        } else if (nResult == SOCKET_ERROR) {
          WSAGetLastError();
        } else {
          for (int i = 0; i < nCandidateCount; ++i) {
            if (aCandidates[i].pNetData && __WSAFDIsSet(aCandidates[i].pNetData->hSocket, &fdExceptSet)) {
              Fog::Src::Safesock::Free(aCandidates[i].pNetData);
              aCandidates[i].pNetData = nullptr;
            }
          }

          for (int i = 0; i < nCandidateCount; ++i) {
            if (aCandidates[i].pNetData && __WSAFDIsSet(aCandidates[i].pNetData->hSocket, &fdWriteSet)) {
              if (!InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, aCandidates[i].pNetData, 0)) {
                pWinner = aCandidates[i].pNetData;
                pWinner->bConnected = 1;
                pWinner->bInit = 0;
              }
              break;
            }
          }

          if (pWinner) {
            break;
          }
        }
      } while (!(pWinner = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0)));
    }

    for (int i = 0; i < nCandidateCount; ++i) {
      if (aCandidates[i].pNetData && aCandidates[i].pNetData != pWinner) {
        Fog::Src::Safesock::Free(aCandidates[i].pNetData);
        aCandidates[i].pNetData = nullptr;
      }
    }

    if (!pWinner) {
      Bnet::WriteLine("no servers found");
      return 0;
    }

    gbBNetSocketConnected = 1;
    if (!IsSocketConnected()) {
      Debug::BnclientDebugTrace3("  Error, not connected.");
      return 0;
    }

    int nAddrLen = sizeof(sockaddr_in);
    sockaddr_in sPeer;
    D2NetDataStrc* pSocketData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (pSocketData && Fog::Src::Safesock::GetPeerNameDoesReturn(pSocketData, (sockaddr*)&sPeer, &nAddrLen)) {
      Bnet::WriteLine("Connected to server %s", inet_ntoa(sPeer.sin_addr));
    }

    g_nBNetConnectionState = 3;
    Sleep(10);
    Bnet::WriteLine("accessing accounts");
    Fog::Src::Safesock::SetSocketNonBlocking(pWinner, 0);
    char bProtocolByte = 1;
    if (Fog::Src::Safesock::WSASocket2Send(pWinner, &bProtocolByte, 1) <= 0) {
      Debug::BnclientDebugTrace3("  Failed send.");
      return 0;
    }

    _net_sid::ResetRequireResponse(0x50);
    _net_sid::SendAuthInfo();
    if (!_net_sid::WaitForPacketId(0x50) && !IsSocketConnected()) {
      Fog::Src::Safesock::Free(pWinner);
      InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, pWinner);
      return 0;
    }

    if (_net_sid::GetReadyFlag()) {
      SetStateFlag1(0xb);
      return 1;
    }

    g_nBNetConnectionState = 4;
    Sleep(10);
    Bnet::WriteLine("Checking for the latest version");
    BnDownload::ResetState(0x66);
    _net_sid::ResetRequireResponse(0x51);
    if (!_net_sid::SendAuthCheck()) {
      return 0;
    }
    if (!_net_sid::WaitForPacketId(0x51)) {
      return 0;
    }

    intptr_t nSIDState[2];
    _net_sid::GetState(nSIDState);
    if (!nSIDState[0] && _net_sid::GetPacketResponseFlag(0x51)) {
      SendGetFileTime("bnserver-D2DV.ini", 0x80000004);
      Bnet::WriteLine("Connected to Battle.net");
    }
    return 1;
}

// lpStartAddress parameter of CreateThread
int __stdcall BattleConnectFastest() {
    static char RealmDNS[256] = {};
    static char EntireDnsRecordOfServers[512] = {};

    Debug::BnclientDebugTrace3("BattleConnectFastest()");
    LONG lInterlockedResult = InterlockedIncrement(&gnBnetConnectInProgress);
    if (lInterlockedResult > 1) {
      InterlockedDecrement(&gnBnetConnectInProgress);
      return 0;
    }

    BnDownload::ResetState(0x66);
    GetBnetIp(RealmDNS, 0x100);
    Debug::BnclientDebugTrace3("   connect to: %s", RealmDNS);
    Bnet::LogIndent(2, 4);
    Bnet::WriteLine("querying gateway %s", RealmDNS);
    EntireDnsRecordOfServers[0] = '\0';
    BOOL bWinsockOk = Fog::Src::Safesock::StartUp();
    if (bWinsockOk) {
      GetDnsRecordSync((char**)EntireDnsRecordOfServers, RealmDNS);
    }
    if (EntireDnsRecordOfServers[0] == '\0') {
      InterlockedDecrement(&gnBnetConnectInProgress);
      SetStateFlag1(0xc);
      Debug::BnclientDebugTrace3("   failed to get server list");
      Bnet::LogIndent(2, -4);
      return 0;
    }

    SetStateFlag1(0);
    LogonSequence(EntireDnsRecordOfServers);
    Bnet::LogIndent(2, -4);
    D2NetDataStrc* pSocketResult = CompareExchangeSocketData(0, 0);
    if (!pSocketResult) {
      lInterlockedResult = InterlockedCompareExchange(&gbBnetDisconnectRequested, 0, 0);
      if (!lInterlockedResult) {
        SetStateFlag1(0xc);
      }
    }

    InterlockedDecrement(&gnBnetConnectInProgress);
    return 1;
}

HANDLE __fastcall ConnectingToBattleNet() {
    HANDLE hThread;
    DWORD dwThreadId;
    Bnet::WriteLine("Connecting to Battle.net...");
    D2NetDataStrc* pSocketData = (D2NetDataStrc*)InterlockedCompareExchangePointer((PVOID*)&g_pBNetSocketData, 0, 0);
    if (pSocketData) {
      Debug::BnclientDebugTrace3("   already connected");
    } else {
      BOOL bDisconnected;
      bDisconnected = Disconnect();
      if (bDisconnected) {
        InterlockedExchange(&gbBnetDisconnectRequested, 0);
        g_nBNetConnectionState = 0;
        Sleep(10);
        Cache::Open();
        _net_sid::InitProtocolState();
        _net_sid::InitSRP();
        g_nBNetThreadInitFlag = 0;
        hThread = CreateThread((LPSECURITY_ATTRIBUTES)0x0, 0, (LPTHREAD_START_ROUTINE)BattleConnectFastest, (LPVOID)0x0, 0, &dwThreadId);
        return hThread;
      }
    }

    return nullptr;
}

int __fastcall SendNewsInfo(pfnNewsEntryCallback pfnMotdCallback, pfnVoidNoArgCallback pfnNewsCallback) {
    g_pfnNewsChannelCallback = 1;
    g_pfnMotdCallback = pfnMotdCallback;
    g_pfnNewsCallback = pfnNewsCallback;
    if (g_nNewsMaxCacheSize.pEntries) {
      Storm::Source::SMem::SMemFree(g_nNewsMaxCacheSize.pEntries, gszTypeNameNewsTableItem, -2, 0);
    }

    g_nNewsMaxCacheSize.nCapacity = 0;
    g_nNewsMaxCacheSize.nCount = 0;
    g_nNewsMaxCacheSize.pEntries = 0;
    g_dwNewsTimestamp = 0;
    g_nFirstUnreadNewsIndex = 0;
    BOOL bCacheLoaded = NewsLoadCachedNews();
    if (bCacheLoaded) {
      NewsInvokeCallbacks();
    }

    uint32_t dwTimestampPacket = g_dwNewsTimestamp;
    Send(0x46, (char*)&dwTimestampPacket, 4);
    return 1;
}

// Hashes CD key data using Storm SBig (SHA-1-like) algorithm. Used for both 16-char and 26-char CD keys. Produces 20-byte hash output.
void __fastcall HashCDKeyData(void * pOutHash, void * pTokenData, uint32_t nDataLength) {
    D2Sha1ContextStrc aSHA1Ctx;
    Storm::Source::SSignature::Sha1Init(&aSHA1Ctx);
    Storm::Source::SSignature::Sha1Append(&aSHA1Ctx, (uint8_t*)pTokenData, nDataLength);
    Storm::Source::SSignature::Sha1Finalize(&aSHA1Ctx, (uint8_t*)pOutHash);
}

// The value of a CD-key character, -1 for a character a key cannot hold.
static inline int FindCDKeyChar(uint8_t chKey) {
    static uint8_t gaCDKeyCharLookup[256] = {
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0x0,
    0xff,
    0x1,
    0xff,
    0x2,
    0x3,
    0x4,
    0x5,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0x6,
    0x7,
    0x8,
    0x9,
    0xa,
    0xb,
    0xc,
    0xff,
    0xd,
    0xe,
    0xff,
    0xf,
    0x10,
    0xff,
    0x11,
    0xff,
    0x12,
    0xff,
    0x13,
    0xff,
    0x14,
    0x15,
    0x16,
    0xff,
    0x17,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0x6,
    0x7,
    0x8,
    0x9,
    0xa,
    0xb,
    0xc,
    0xff,
    0xd,
    0xe,
    0xff,
    0xf,
    0x10,
    0xff,
    0x11,
    0xff,
    0x12,
    0xff,
    0x13,
    0xff,
    0x14,
    0x15,
    0x16,
    0xff,
    0x17,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff
};

    return (char)gaCDKeyCharLookup[chKey];
}

// Calculates checksum byte for CD key validation. Uses lookup table. Iterates through 8 pairs of hex characters, accumulating checksum as bit flags.
static void sCalcCDKeyChecksum(char * szCDKey, uint32_t * pOutChecksum) {
    uint32_t nBitFlag = 1;
    *pOutChecksum = 0;
    uint8_t* pKeyPair = (uint8_t*)(szCDKey + 1);
    int nPairCount = 8;
    do {
      uint32_t nByteVal = FindCDKeyChar(pKeyPair[-1]) * 0x18 + FindCDKeyChar(*pKeyPair);
      if (nByteVal >= 0x100) {
        nByteVal -= 0x100;
        *pOutChecksum |= nBitFlag;
      }

      uint32_t nNibble = nByteVal >> 4 & 0xf;
      pKeyPair[-1] = nNibble >= 10 ? nNibble + 0x37 : nNibble + 0x30;
      nNibble = nByteVal & 0xf;
      *pKeyPair = nNibble >= 10 ? nNibble + 0x37 : nNibble + 0x30;
      pKeyPair += 2;
      nBitFlag *= 2;
    } while (--nPairCount);
}

// Decodes 16-character CD key string into three components (Product: 3 hex digits, Public: 7 hex digits,
// Private: 9 hex digits). Validates checksum and performs character shuffling/XOR transformations. Returns 1
// on success, 0 on failure.
int __fastcall DecodeCDKeyString(uint32_t * pOutProduct, uint32_t * pOutPublic, char * szCDKey, uint32_t * pOutPrivate) {
    *pOutProduct = 0;
    *pOutPublic = 0;
    *pOutPrivate = 0;
    if (!szCDKey) {
      return 0;
    }

    char szKeyBuf[0x20];
    Storm::Source::SSTR::SStrCopy(szKeyBuf, szCDKey, sizeof(szKeyBuf));

    uint32_t nValue;
    sCalcCDKeyChecksum(szKeyBuf, &nValue);

    uint32_t nChecksum = 3;
    for (uint32_t i = 0; i < 0x10; ++i) {
      char chLower = tolower(szKeyBuf[i]);
      int nDigit = chLower >= 'a' ? chLower - ('a' - 10) : chLower - '0';
      nChecksum += (nChecksum * 2) ^ nDigit;
    }

    if ((uint8_t)nChecksum != nValue) {
      return 0;
    }

    for (int i = 15; i >= 0; --i) {
      int j = (i + 7) & 15;
      char chSwap = szKeyBuf[i];
      szKeyBuf[i] = szKeyBuf[j];
      szKeyBuf[j] = chSwap;
    }

    nValue = 0x13ac9741;
    for (int i = 15; i >= 0; --i) {
      char chUpper = toupper(szKeyBuf[i]);
      szKeyBuf[i] = chUpper;
      if (chUpper <= '7') {
        szKeyBuf[i] = (nValue & 7) ^ chUpper;
        nValue >>= 3;
      } else if (chUpper < 'A') {
        szKeyBuf[i] = (i & 1) ^ chUpper;
      }
    }

    char szPublicBuf[7];
    char szPrivateBuf[9];
    Storm::Source::SSTR::SStrCopy((char*)&nValue, szKeyBuf, 3);
    Storm::Source::SSTR::SStrCopy(szPublicBuf, &szKeyBuf[2], sizeof(szPublicBuf));
    Storm::Source::SSTR::SStrCopy(szPrivateBuf, &szKeyBuf[8], sizeof(szPrivateBuf));
    *pOutProduct = strtoul((char*)&nValue, nullptr, 0x10);
    *pOutPublic = strtoul(szPublicBuf, nullptr, 0x10);
    *pOutPrivate = strtoul(szPrivateBuf, nullptr, 0x10);
    return 1;
}

// Prepares CD key hash structure for authentication. Supports both 16-char (classic) and 26-char (expansion)
// CD keys. Output structure contains: key length, public value, product value, and 20-byte SHA-1 hash.
static int32_t __stdcall sPrepareCDKeyHash(D2CDKeyHashStrc * pOutHash, char * szCDKey, uint32_t nToken, uint32_t nServerToken) {
    int bDecodeOk;
    uint32_t aCDKeyHashInput[6];
    uint32_t nPublic2;
    BnCDKeyHashInput26 sHashInput26;
    uint32_t pKeyLenPtr = Storm::Source::SSTR::SStrLen(szCDKey);
    switch (pKeyLenPtr) {
      case 0x10:
        {
          aCDKeyHashInput[0] = nToken;
          aCDKeyHashInput[1] = nServerToken;
          bDecodeOk = DecodeCDKeyString(aCDKeyHashInput + 2, &nPublic2, szCDKey, aCDKeyHashInput + 5);
          if (!bDecodeOk) {
            break;
          }

          aCDKeyHashInput[3] = nPublic2;
          aCDKeyHashInput[4] = 0;
          pKeyLenPtr = Storm::Source::SSTR::SStrLen(szCDKey);
          pOutHash->nProduct = aCDKeyHashInput[3];
          pOutHash->nKeyLength = pKeyLenPtr;
          pOutHash->nUnused = aCDKeyHashInput[4];
          pOutHash->nPublic = aCDKeyHashInput[2];
          _net_sid::XSHA1((D2XSHA1Strc*)pOutHash->abHash, (char*)aCDKeyHashInput, 0x18);
          return 1;
        }
      case 0x1a:
        {
          sHashInput26.dwClientToken = nToken;
          sHashInput26.dwServerToken = nServerToken;
          if (szCDKey) {
            _net_sid::TransformCdKeyToken(szCDKey, &sHashInput26.dwProductId, &nPublic2, (uint16_t*)sHashInput26.abPrivateValue);
            sHashInput26.dwPublicValue = nPublic2;
            pKeyLenPtr = Storm::Source::SSTR::SStrLen(szCDKey);
            pOutHash->nPublic = sHashInput26.dwProductId;
            pOutHash->nProduct = sHashInput26.dwPublicValue;
            pOutHash->nKeyLength = pKeyLenPtr;
            pOutHash->nUnused = 0;
            HashCDKeyData(pOutHash->abHash, &sHashInput26, 0x1a);
            return 1;
          }

          break;
        }
    }

    return 0;
}

// SID_AUTH_CHECK (0x42) payloads: one CD key for classic, two for the expansion; the EXE info string follows the keys.
struct BnAuthCheckClassicPacket {
    uint32_t dwClientToken;
    uint32_t nKeyCount;
    uint32_t dwExeHash;
    D2CDKeyHashStrc aKeys[1];
    char szExeInfo[256];
};
struct BnAuthCheckExpansionPacket {
    uint32_t dwClientToken;
    uint32_t nKeyCount;
    uint32_t dwExeHash;
    D2CDKeyHashStrc aKeys[2];
    char szExeInfo[256];
};

// Decodes the CD key of one type into its product and public values.
static inline BOOL BNSEND_DecodeCDKeyOfType(int nCDKeyType, uint32_t * pOutProduct, uint32_t * pOutPublic, uint32_t * pOutPrivate, uint16_t * pOutHash) {
    char* szCDKey = _net_sid::GetCdKeyByType(nCDKeyType);
    uint32_t nKeyLength = Storm::Source::SSTR::SStrLen(szCDKey);
    if (nKeyLength != 16) {
      if (nKeyLength != 26) {
        return FALSE;
      }
      if (!szCDKey) {
        return FALSE;
      }

      _net_sid::TransformCdKeyToken(szCDKey, pOutProduct, pOutPublic, pOutHash);
      return TRUE;
    }

    return DecodeCDKeyString(pOutProduct, pOutPublic, szCDKey, pOutPrivate);
}

BOOL __stdcall NewsDecodeCDKeys() {
    uint32_t nProduct;
    uint32_t nPublic;
    uint32_t nPrivate;
    uint16_t aHash[6];
    _net_sid::DecodeAndLoadKeys();
    BOOL bResult = BNSEND_DecodeCDKeyOfType(0, &nProduct, &nPublic, &nPrivate, aHash);
    if (bResult && BnSend::D2CheckExpansionGame()) {
      bResult = BNSEND_DecodeCDKeyOfType(1, &nProduct, &nPublic, &nPrivate, aHash);
    }
    _net_sid::FreeKeys();
    return bResult;
}

// High-level CD key hash helper. Gets server token, retrieves CD key by type (0=classic, 1=expansion), and prepares hash structure for SID_AUTH_CHECK.
void __fastcall HashCDKeyByType(D2CDKeyHashStrc * pOutHash, uint32_t nToken, int32_t nCDKeyType) {
    sPrepareCDKeyHash(pOutHash, _net_sid::GetCdKeyByType(nCDKeyType), nToken, GetServerToken());
}

int __fastcall SendRawBytes(void * pBytes, uint32_t nSize) {
    EnterCriticalSection(&BnDownload::gBnDownloadCritSect);
    Storm::Source::SMem::SMemCopy(BnDownload::gbBnetFtpFileTransferActive, pBytes, nSize);
    BnDownload::gnNetworkSendState = 0;
    LeaveCriticalSection(&BnDownload::gBnDownloadCritSect);
    return 1;
}

int __fastcall SendString(char * szString) {
    Storm::Source::SSTR::SStrCopy(BnDownload::gszBNetChatInputBuffer, szString, 0x104);
    return 1;
}

BOOL __fastcall SendGetFileTime(char * szText, uint32_t dwRequestId) {
    SID_C2S_GetFileTime dwFileTimeParam;
    dwFileTimeParam.dwRequestId = dwRequestId;
    dwFileTimeParam.dwUnknown = 0;
    char* pEnd = dwFileTimeParam.szFilename + Storm::Source::SSTR::SStrCopy(dwFileTimeParam.szFilename, szText, sizeof(dwFileTimeParam.szFilename)) + 1;
    Send(0x33, (char*)&dwFileTimeParam, (uint32_t)(pEnd - (char*)&dwFileTimeParam));
    return 1;
}

void StaticInitGpBNetNewsCache() {
    atexit(StaticFiniGpBNetNewsCache);
}

void StaticFiniGpBNetNewsCache() {
    if (!g_nNewsMaxCacheSize.pEntries) {
      return;
    }

    Storm::Source::SMem::SMemFree(g_nNewsMaxCacheSize.pEntries, gszTypeNameNewsTableItem, -2, 0);
}

} // namespace Bnclient::BnSend