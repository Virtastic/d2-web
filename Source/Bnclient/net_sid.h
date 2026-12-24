#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Data types (__time32_t comes from the Win32 CRT, or off Windows from d2_platform.h)

struct D2CDKeyHashStrc {
    uint32_t nKeyLength; // CD key string length (16 or 26)
    uint32_t nPublic; // Public value from CD key
    uint32_t nProduct; // Product value from CD key
    uint32_t nUnused; // Always 0
    uint8_t abHash[20]; // SHA-1 hash of token data
};

#ifndef D2_DEFINED_D2SrpSaltVerifierStrc
#define D2_DEFINED_D2SrpSaltVerifierStrc
struct D2SrpSaltVerifierStrc {
    uint8_t aSalt[32]; // new-password SRP salt s
    uint8_t aVerifier[32]; // new-password SRP verifier v
};

#endif // D2_DEFINED_D2SrpSaltVerifierStrc
struct D2XSHA1Strc {
    DWORD h[5];
};

struct SID_C2S_AuthAccountUpgradeProof {
    DWORD dwClientToken;
    D2XSHA1Strc shaPasswordProof;
    D2SrpSaltVerifierStrc sSaltVerifier;
};

struct D2SidPasswordProofInputStrc {
    DWORD dwClientToken;
    DWORD dwServerToken;
    uint8_t abPasswordHash[20];
};

struct SID_C2S_AuthAccountCreate {
    uint8_t aSalt[32];
    uint8_t aVerifier[32];
    char szUsername[256];
};

struct SID_C2S_AuthAccountLogon {
    uint8_t aClientPublicKeyA[32];
    char szUsername[256];
};

struct SID_C2S_AuthInfo {
    uint32_t dwProtocolId;
    char szPlatform[4]; // '68XI' = IX86 as a little-endian dword
    uint32_t dwProductId; // D2DV or D2XP
    uint32_t dwVersion;
    char szLangAbbrev[4];
    uint32_t dwLocalIp;
    int nTzBias; // minutes, UTC minus local
    uint32_t dwLocaleId;
    uint32_t dwLanguageId;
    uint32_t dwCountryAbbrev; // three letters and a NUL, stored as one dword
    char szCountryName[256];
};

D2_PACKED_BEGIN struct __attribute__((packed)) SID_S2C_AuthCheck {
    uint32_t dwResultCode; // Low byte=version status, high nibble=key flags. 0=ok, 0x100=upgrade, 0x101=wrong ver, 0x200=invalid key, 0x201=in use
    char szAdditionalInfo; // null-terminated: username (in-use) or patch filename (upgrade)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) SID_S2C_AuthInfo {
    uint32_t dwServerToken;
    uint32_t dwClientToken;
    uint32_t dwUdpValue;
    uint32_t ftArchiveTimeLow;
    uint32_t ftArchiveTimeHigh;
    char szArchiveFilename; // null-terminated; szCheckRevisionFormula follows after null terminator
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2SidAuthCheckPacketStrc {
    uint32_t dwClientToken;
    uint32_t dwExeVersion;
    uint32_t dwExeHash;
    uint32_t dwKeyCount;
    uint32_t dwSpawnKeyFlag;
    D2CDKeyHashStrc sClassicKeyHash;
    D2CDKeyHashStrc sExpansionKeyHash; // classic build overwrites this with the exe-info string instead
    char szTail[512]; // exe-info string then CD-key owner name, both NUL terminated
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) SID_C2S_AuthAccountChangeProof {
    uint8_t aClientProofM1[20];
    D2SrpSaltVerifierStrc sNewSaltVerifier;
}; D2_PACKED_END

struct D2XSHA1ContextStrc {
    D2XSHA1Strc state;
    uint32_t aBlock[16];
};

namespace Bnclient::_net_sid {

// SHA-0 block transform (plain XOR schedule, no rotate).
void __stdcall TransformHash(uint32_t * pShaCtx);
void __stdcall ShaDestroy();
void __stdcall IdeaDestroy();
int __fastcall GetStateAndClear(intptr_t * pOutState);
int __fastcall GetState(intptr_t * pOutState);
int __fastcall SetChannelName(char * szChannelName);
void * __stdcall GetChannelNamePtr();
BOOL __fastcall IncomingChatEvent(char * pBytes, uint32_t nSize);
void __fastcall XSHA1Transform(struct D2XSHA1ContextStrc * pShaCtx);
void __fastcall XSHA1(struct D2XSHA1Strc * pOutput, char * szInput, uint32_t nInputSize);
BOOL __stdcall SetReadyFlag();
BOOL __stdcall GetReadyFlag();
uint32_t __stdcall GetResponseCount2();
uint32_t __stdcall GetResponseCount1();
int __stdcall InitProtocolState();
BOOL __fastcall WaitForPacketId(uint8_t nPacketId);
BOOL __fastcall GetRequiredAnswer(uint8_t nPacketId);
void __fastcall ResetRequireResponse(uint8_t nPacketId);
uint32_t __fastcall GetPacketResponseFlag(uint8_t nPacketId);
BOOL __fastcall IncomingReturn(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingCreateAccount(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingCreateAccount2(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingChangePassword(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingClientId(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingLogonChallenge(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingStartAdvEx3(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingLogonChallengeEx(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingLogonResponse(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingLogonResponse2(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingReportVersion(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingStartVersioning(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingPing(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingCDKey3(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingServerList(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingGetChannelList(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingGetAdvListEx(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingAnnouncement(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingEnterChat(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingGetFileTime(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingCheckAd(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingQueryRealms2(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingQueryAdURL(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingLogonRealmEx(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingReadUserData(char * pBytes, uint32_t nSize);
// BATTLE.NET SID_NEWS_INFO (0x46) HANDLER Receives news content from Battle.net server containing news entry
// count, timestamp, motd timestamp, and array of news entries (each with entry_id, timestamp, message text).
// Delegates to the large 446-byte news parser ReceiveNewsInfo which maintains a sorted cache of news entries
// and invokes registered callbacks to display news in the UI.
BOOL __fastcall IncomingNewsInfo(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingAuthInfo(struct SID_S2C_AuthInfo * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthCheck(struct SID_S2C_AuthCheck * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountCreate(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountLogon(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountLogonProof(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountChange(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountChangeProof(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountUpgrade(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingAuthAccountUpgradeProof(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingSetEmail(char * pPacketData, uint32_t nPacketSize);
BOOL __fastcall IncomingOptionalWork(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingRequiredWork(char * pBytes, uint32_t nSize);
BOOL __fastcall IncomingPacketHandler(uint8_t nPacketId, char * pBytes, uint32_t nSize);
void __stdcall InitSRP();
// Frees the SRP context allocated by InitSRP, releasing the safe prime/generator parameters and any ephemeral key material.
void __stdcall FreeSRP();
int __stdcall SendAuthInfo();
int32_t __stdcall SendAuthCheck();
int __fastcall SendAuthAccountLogon(char * pUsername, char * pPassword);
int32_t __stdcall SendAuthAccountLogon2();
int32_t __fastcall SendAuthAccountLogonProof(void * pSalt, void * pServerPublicKeyB);
int __fastcall SendAuthAccountCreate(char * pUsername, char * pPassword);
int __fastcall SendAuthAccountChange(char * pUsername, char * pOldPassword, char * pNewPassword);
int32_t __fastcall SendAuthAccountChangeProof(void * pSalt, void * pServerPublicKeyB);
BOOL __fastcall SendAuthAccountUpgrade(int32_t bIncrementFlag);
int __fastcall SendAuthAccountUpgradeProof(uint32_t nServerToken);
int32_t __fastcall VerifyServerProof(void * pM2ServerProof);
BOOL __stdcall GetSIDFlag2();
void __stdcall ClearSrpPassword();
void __fastcall SetCDKeyNibble(uint32_t * pCdKeyData, uint32_t nNibbleIndex, uint8_t nNibbleValue);
void __fastcall SetCDKeyBit(uint32_t * pCdKeyData, uint32_t nBitIndex, uint8_t nBitValue);
uint32_t __fastcall BigNumMultiplyAccumulate(int32_t nWords, uint32_t multiplier, uint32_t * pSrc, uint32_t * pDst, uint32_t carryIn);
void __fastcall ExpandCdKeyToBase5(char * pCdKeyString, uint8_t * pOutBase5);
void __stdcall SubstitutionBoxShuffle(uint32_t * pToken);
void __fastcall TransformCdKeyToken(char * nCdKeyValue, uint32_t * pOutPublic, uint32_t * pOutProduct, uint16_t * pOutHash);
void __fastcall GenerateRandomString(char * szOutBuf, int32_t nLength);
void __thiscall InitializeKeys(char * pThis, int32_t nSeed);
int32_t __fastcall DecodeFile(int * pnData, uint32_t nDataSize, char * szCDKey);
void __stdcall DecodeAndLoadKeys();
void __stdcall FreeKeys();
char * __stdcall GetCdKeyOwner();
char * __fastcall GetCdKeyByType(int32_t nProductType);
void __fastcall ShaGetLastHash(int32_t nCtxIndex, uint32_t * pdwStateOut);
void __fastcall ShaHash(int32_t nCtxIndex, uint32_t * pdwBlock, uint32_t * pdwOutHash);
void __fastcall ShaInitialize(int32_t nCtxIndex);
uint32_t __fastcall IDEAMultInverse(uint32_t value);
void __fastcall IDEAExpandKey(uint16_t * pUserKey, uint16_t * pExpandedSubkeys);
void __fastcall IDEAInvertKey(uint16_t * pEncryptKey, uint16_t * pDecryptKey);
void __fastcall IDEACrypt(uint16_t * pPlaintext, short * pCiphertext, uint16_t * pSubkeys);
// 5 internal functions (defined in .cpp)

} // namespace Bnclient::_net_sid