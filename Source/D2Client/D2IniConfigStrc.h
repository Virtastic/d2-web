#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2ArenaFlags;
typedef uint32_t eD2GSGameType;
typedef uint8_t eD2PlayerClassID;
struct D2IniConfigStrc;
#ifndef D2_DEFINED_FN_fnApplyPrepatch
#define D2_DEFINED_FN_fnApplyPrepatch
typedef int (__fastcall *fnApplyPrepatch)(int * pdw);
#endif
#ifndef D2_DEFINED_FN_fnBnetLoadAndReturn
#define D2_DEFINED_FN_fnBnetLoadAndReturn
typedef void * (__stdcall *fnBnetLoadAndReturn)();
#endif
#ifndef D2_DEFINED_FN_fnCacheFreeMem
#define D2_DEFINED_FN_fnCacheFreeMem
typedef int (__fastcall *fnCacheFreeMem)(void * pMem, uint32_t dwSize);
#endif
#ifndef D2_DEFINED_FN_fnCacheReadData
#define D2_DEFINED_FN_fnCacheReadData
typedef BOOL (__fastcall *fnCacheReadData)(char * szKey, FILETIME * pFileTimeOut, uint32_t * * ppBuf, LPDWORD pSize);
#endif
#ifndef D2_DEFINED_FN_fnCacheWriteData
#define D2_DEFINED_FN_fnCacheWriteData
typedef BOOL (__fastcall *fnCacheWriteData)(char * szKey, void * pData, uint32_t nSize, FILETIME * pTime, uint32_t nExp, int nCacheExp);
#endif
#ifndef D2_DEFINED_FN_fnDequeueMessage
#define D2_DEFINED_FN_fnDequeueMessage
typedef int (__fastcall *fnDequeueMessage)(int * pTypeOut, void * pBufOut);
#endif
#ifndef D2_DEFINED_FN_fnGetConnectionState
#define D2_DEFINED_FN_fnGetConnectionState
typedef void (__fastcall *fnGetConnectionState)(int * pOut);
#endif
#ifndef D2_DEFINED_FN_fnGetGameVersion
#define D2_DEFINED_FN_fnGetGameVersion
typedef int (__stdcall *fnGetGameVersion)();
#endif
#ifndef D2_DEFINED_FN_fnGetStoredReadUserData
#define D2_DEFINED_FN_fnGetStoredReadUserData
typedef int (__fastcall *fnGetStoredReadUserData)(int nRow, int nCol, char * * ppOut, int * nMax);
#endif
#ifndef D2_DEFINED_FN_fnInitiatePatchDownload
#define D2_DEFINED_FN_fnInitiatePatchDownload
typedef uint32_t (__fastcall *fnInitiatePatchDownload)(uint8_t * pbData, uint32_t nSize);
#endif
#ifndef D2_DEFINED_FN_fnLogIndent
#define D2_DEFINED_FN_fnLogIndent
typedef int (*fnLogIndent)(int nAction, int nDelta);
#endif
#ifndef D2_DEFINED_FN_fnSendClickAd
#define D2_DEFINED_FN_fnSendClickAd
typedef int (__fastcall *fnSendClickAd)(uint32_t dwAdId, int bRequestType);
#endif
#ifndef D2_DEFINED_FN_fnSendGetChannelList
#define D2_DEFINED_FN_fnSendGetChannelList
typedef char * (__fastcall *fnSendGetChannelList)(int nProduct);
#endif
#ifndef D2_DEFINED_FN_fnSendGetFileTime
#define D2_DEFINED_FN_fnSendGetFileTime
typedef void (__fastcall *fnSendGetFileTime)(char * szFile, uint32_t dwTime);
#endif
#ifndef D2_DEFINED_FN_fnSendQueryRealms2
#define D2_DEFINED_FN_fnSendQueryRealms2
typedef void * (__fastcall *fnSendQueryRealms2)(int);
#endif
#ifndef D2_DEFINED_FN_fnSendStartAdvEx3
#define D2_DEFINED_FN_fnSendStartAdvEx3
typedef BOOL (__fastcall *fnSendStartAdvEx3)(char * szName, char * szPass, char * szDesc, int nFlags);
#endif

#ifndef D2_DEFINED_D2BNetClientCallbacksStrc
#define D2_DEFINED_D2BNetClientCallbacksStrc
struct D2BNetClientCallbacksStrc {
    void (__fastcall *pfnSetLoggingFlag)(struct D2IniConfigStrc *);
    HANDLE (__fastcall *pfnConnectToBattleNet)();
    int (__fastcall *pfnSendLogonRequest)(char *, char *);
    BOOL (__stdcall *pfnWaitForLogonResponse)();
    BOOL (__stdcall *pfnDisconnect)();
    BOOL (__fastcall *pfnSendChatCommand)(uint8_t *);
    void * (__stdcall *pfnGetChannelNamePtr)();
    BOOL (__fastcall *pfnSendJoinChannel)(char *, int, int);
    char * (__fastcall *pfnSendGetChannelList)(int);
    int (__fastcall *pfnDequeueMessage)(int *, void *);
    int (__fastcall *pfnGetStateAndClear)(intptr_t *);
    void (__fastcall *pfnSendGetFileTime)(char *, uint32_t);
    int (__stdcall *pfnSendCheckAd)();
    BOOL (__fastcall *pfnSendStartAdvEx3)(char *, char *, char *, int);
    void * (__fastcall *pfnSendGetAdvListEx)(char *, char *, uint32_t, uint32_t);
    BOOL (__fastcall *pfnSendNotifyJoin)(char *, char *);
    void * (__fastcall *pfnSendQueryRealms2)(int);
    void * (__fastcall *pfnSendLogonRealmEx)(char *, char *);
    int (__fastcall *pfnApplyPrepatch)(int *);
    int (__stdcall *pfnGetDownloadProgress)();
    uint32_t (__fastcall *pfnInitiatePatchDownload)(uint8_t *, uint32_t);
    int (__fastcall *pfnEnterChatAndJoinChannel)(char *, char *, char *, char *, uint32_t);
    int (__stdcall *pfnSendLeaveChat)();
    int (__stdcall *pfnGetGameVersion)();
    int (__fastcall *pfnSendCreateAccountRequest)(char *, char *);
    BOOL (__fastcall *pfnWaitForCreateAccountResponse)(uint32_t *);
    BOOL (__stdcall *pfnIsSocketConnected)();
    int (__fastcall *pfnSendClickAd)(uint32_t, int);
    void (__stdcall *pfnSetDownloadCancelFlag)();
    uint32_t (__fastcall *pfnSendWriteUserData)(char *, uint32_t, char * *, char * *);
    uint32_t (__fastcall *pfnSendReadUserData)(char *, uint32_t, uint32_t, char * *);
    int (__fastcall *pfnGetStoredReadUserData)(int, int, char * *, int *);
    void (__fastcall *pfnGetConnectionState)(int *);
    void (*pfnLogWriteLine)(char *, ...);
    int (*pfnLogIndent)(int, int);
    BOOL (__fastcall *pfnGetEnterChatResponseFlags)(uint32_t *);
    DWORD (__stdcall *pfnSendKeepAlive)();
    BOOL (__stdcall *pfnDecodeCDKeys)();
    void * (__stdcall *pfnBnetLoadAndReturn)();
    int (__fastcall *pfnSendChangePasswordRequest)(char *, char *, char *);
    BOOL (__fastcall *pfnWaitForChangePasswordResponse)(uint32_t *);
    char * (__fastcall *pfnSendQueryAdURL)(uint32_t);
    int (__fastcall *pfnSendNewsInfo)(void (__fastcall *)(uint32_t, char *), void (__stdcall *)());
    BOOL (__stdcall *pfnNewsShutdown)();
    char (__stdcall *pfnGetProtocolVersionChar)();
    DWORD (__stdcall *pfnIsEmailRequested)();
    BOOL (__fastcall *pfnSendSetEmail)(char *);
    BOOL (__fastcall *pfnSendResetPassword)(char *, char *);
    BOOL (__fastcall *pfnSendChangeEmail)(char *, char *, char *);
    int (__stdcall *pfnSendLeaveGame)();
    int (__fastcall *pfnCacheFreeMem)(void *, uint32_t);
    BOOL (__fastcall *pfnCacheReadData)(char *, FILETIME *, uint32_t * *, LPDWORD);
    BOOL (__fastcall *pfnCacheWriteData)(char *, void *, uint32_t, FILETIME *, uint32_t, int);
    void * pfnReserved;
};

#endif // D2_DEFINED_D2BNetClientCallbacksStrc
#ifndef D2_DEFINED_D2CharSelSaveDataStrc
#define D2_DEFINED_D2CharSelSaveDataStrc
struct D2CharSelSaveDataStrc {
    uint16_t wEncodedVersion; // WriteEncodedInt14Bit(0xe) = appearance data version
    uint8_t abEquipmentSlot1[11]; // Character component appearance data set 1 (helmet/armor/etc)
    uint8_t nClassId; // Raw class ID byte
    uint8_t abEquipmentSlot2[11]; // Character component appearance data set 2 (weapons/etc)
    uint8_t nDifficulty; // Difficulty progression byte
    uint16_t wEncodedLevel; // Character level encoded via WriteEncodedInt14Bit
    uint16_t wEncodedCharFlags; // Character flags encoded via WriteEncodedInt14Bit
    uint8_t bPad1; // Set to 0xff
    uint8_t bPad2; // Set to 0xff
    uint8_t bPad3; // Set to 0xff
    char szRealmTag[3]; // 3-byte realm tag string
    uint8_t abReserved[220]; // Unused reserved bytes
};

#endif // D2_DEFINED_D2CharSelSaveDataStrc
#ifndef D2_DEFINED_D2IniConfigStrc
#define D2_DEFINED_D2IniConfigStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2IniConfigStrc {
    char bD2ExpMpqExistsOrLanugageCode[4];
    BOOL bCRASHAPP;
    bool bWINDOW;
    bool bASPECT;
    bool bQUALITY;
    int nGAMMA;
    bool bVSYNC;
    int nFRAMERATE;
    eD2GSGameType nGAMETYPE;
    short nJOINID;
    char szGAMENAME[24];
    char szSERVERIP[24];
    char szBATTLENETIP[24];
    char szMCPIP[24];
    uint8_t padding_0x7F[4];
    bool bNOPK;
    bool bOPENC;
    bool bAMAZON;
    bool bPALADIN;
    bool bSORCERESS;
    bool bNECROMANCER;
    bool bBARBARIAN;
    bool bDRUID;
    bool bASSASSIN;
    bool bINVINCIBLE;
    char szLastBnetAccount[24];
    char szBnetPassword[24];
    char szNAME[24];
    char szREALM[24];
    D2CharSelSaveDataStrc CharSelSaveDataStrc;
    char nCTEMP_MaybePlayerClass;
    eD2PlayerClassID eCTEMP_eD2PlayerClassID;
    eD2PlayerStatus eCTEMP_eD2PlayerStatus;
    bool bNOMONSTERS;
    int nMONSTERCLASS;
    bool bMONSTERINFO;
    int nMONSTERDEBUG;
    bool bRARE;
    bool bUNIQUE;
    short padding_0x1FD;
    int nACT;
    bool bNOPREDLOAD;
    bool bDIRECT;
    bool bLOWEND;
    bool bNOCOMPRESS;
    short wArenaReserved; // Sent in packet 0x67 as wUnused - unused server-side
    eD2ArenaFlags eArenaFlags;
    uint8_t nArenaTemplate; // Arena map template selector - stored on D2GameStrc.nTemplate and D2ArenaControlStrc.nTemplate
    uint8_t nArenaReserved1; // Sent in packet 0x67 as nUnused2B - unused server-side
    uint8_t nArenaReserved2; // Sent in packet 0x67 as nUnused2C - unused server-side
    uint8_t nDifficulty;
    BOOL (__stdcall *pTrueFunction)();
    bool bTXT;
    bool bLOG;
    bool bMSGLOG;
    bool bSAFEMODE;
    bool bNOSAVE;
    int nSEED;
    bool bCHEATS;
    bool bTEEN;
    bool bNOSOUND;
    bool bQuEsTs;
    uint8_t padding_0x222;
    bool bBUILD;
    bool bSOUNDBKG;
    struct D2BNetClientCallbacksStrc * pBNetClientCallbacks; // Type 'D2UnknownSequence *' was deleted
    int nCOMINT;
    char szCharacterRealm[24];
    char szGamePassword[24];
    char szGameDescription[256];
    bool bSKIPTOBNET;
    uint8_t nScreenToShow;
    bool bMainMenuEntered; // set once the main menu has been entered (after the intro, or on SKIPTOBNET); MainMenus halts if already set
    uint8_t padding_0x360;
    char szChannel[32]; // current chat channel
    char szFirstChannel[32]; // first channel joined; listed first in the channel dialog
    uint8_t abSelCharEquip1[16]; // selected character's appearance (abEquipSlot1)
    uint8_t abSelCharEquip2[16]; // selected character's appearance (abEquipSlot2)
    uint8_t nSelCharLevel; // selected character's level (1 for a new character)
    uint8_t isLadder;
    uint8_t abPasswordHashAndLength[8];
    eD2PlayerStatus neD2PlayerStatus;
}; D2_PACKED_END

#endif // D2_DEFINED_D2IniConfigStrc