// Public interface of D2Client: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Game/D2Game.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct ButtonImplementation;
struct ButtonImplementationVtable;
struct ButtonWrapper;
struct ButtonWrapperVtable;
struct D2AiGeneralStrc;
struct D2AutomapCellStrc;
struct D2BNetClientCallbacksStrc;
struct D2BNetSystemInfoStrc;
struct D2BeltsEntryStrc;
struct D2BitBufferStrc;
struct D2CharSelSaveDataStrc;
struct D2ClientHotKeyStrc;
struct D2ClientSoundChannelStrc;
struct D2ClientStrc;
struct D2ClientVisibilityBufferStrc;
struct D2ClientVisibilityEntryStrc;
struct D2CofTextureCacheEntryStrc;
struct D2ControlMsg;
struct D2ControlStrc;
struct D2DialogStringData;
struct D2DialogSubStrc;
struct D2DrlgRoomCoordsStrc;
struct D2SCmdPresetTalkEntryStrc;
struct D2GameNpcArrayStrc;
struct D2GameRecordEntryStrc;
struct D2GameViewStrc;
struct D2GfxLightExStrc;
struct D2GfxLightStrc;
struct D2IniConfigStrc;
struct D2ItemsTxt;
struct D2LightMapStrc;
struct D2ListBoxItemStrc;
struct D2MPQFileStrc;
struct D2MonStats2Txt;
struct D2MonStatsTxt;
struct D2MonsterAiParameterStruct;
struct D2NpcMenuOptions;
struct D2ObjectControlSub0x1110;
struct D2ObjectRngShrines;
struct D2ObjectRngStrc;
struct D2PacketListStrc;
struct D2PalShiftEntryStrc;
struct D2ParticleOffset3DVectorStrc;
struct D2PlayerBasicsData;
struct D2PlayerListStrc;
struct D2PlayerListSubStrc;
struct D2PoolManagerStrc;
struct D2QServerClientStrcExt;
struct D2QuestDataStrc;
struct D2QuestLogEntryStrc;
struct D2QuestTimerStrc;
struct D2RoomStrc;
struct D2RosterLinkListStrc;
struct D2RosterPetSeedStrc;
struct D2RosterStrc;
struct D2SaveFileHeaderStrc;
struct D2SkillStrc;
struct D2SoundChannelStrc;
struct D2SoundListNodeStrc;
struct D2SoundSmpStrc;
struct D2SoundsTxt;
struct D2SpeechBankStrc;
struct D2SpriteCache;
struct D2TextLineStrc;
struct D2TileLibraryEntryStrc;
struct D2TimerListStrc;
struct D2TimerStrc;
struct D2UIFlagInitStrc;
struct D2UIMouseMsgStrc;
struct D2UiPartyBoxStrc;
struct D2UnitPartyControlSub;
struct D2UnitPartyControlSubSub;
struct D2UnitStrc;
struct D2Wall2CellStrc;
struct D2Wall2DrawEntryStrc;
struct D2Wall2DrawListStrc;
struct D2WaypointStrc;
struct DC6;
struct DC6Block;
struct EditBoxImplementation;
struct EditBoxImplementationVtable;
struct EditBoxWrapper;
struct EditBoxWrapperVtable;
struct IDirectSound3DBuffer;
struct IDirectSound3DBufferVtbl;
struct IDirectSoundBuffer;
struct IKsPropertySet;
struct IKsPropertySetVtbl;
struct ListBoxImplementation;
struct ListBoxImplementationVtable;
struct ListBoxWrapper;
struct ListBoxWrapperVtable;
struct SGAMEDATA;
struct ScreenMessage_t;
struct SpinnerImplementation;
struct SpinnerImplementationVtable;
struct SpinnerWrapper;
struct SpinnerWrapperVtable;
struct UIWidget;
struct UIWidgetVtable;

#ifndef D2_DEFINED_FN_ACTCALLBACKFN
#define D2_DEFINED_FN_ACTCALLBACKFN
typedef void (__fastcall *ACTCALLBACKFN)(struct D2RoomStrc * pRoom);
#endif
#ifndef D2_DEFINED_FN_D2NpcMenuOptionFunc
#define D2_DEFINED_FN_D2NpcMenuOptionFunc
typedef int (__stdcall *D2NpcMenuOptionFunc)();
#endif
#ifndef D2_DEFINED_FN_Draw
#define D2_DEFINED_FN_Draw
typedef BOOL (__fastcall *Draw)(struct D2ControlStrc * pControl);
#endif
#ifndef D2_DEFINED_FN_WndProcB
#define D2_DEFINED_FN_WndProcB
typedef LRESULT (__stdcall *WndProcB)(HWND hWnd, uint32_t uMsg, WPARAM wParam, LPARAM lParam);
#endif
#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(struct D2IniConfigStrc * pD2IniConfig);
#endif
#ifndef D2_DEFINED_FN_fpGameLoopFunction
#define D2_DEFINED_FN_fpGameLoopFunction
typedef uint32_t (__stdcall *fpGameLoopFunction)(uint32_t nTickIndex);
#endif
#ifndef D2_DEFINED_FN_fpRequiredUserAction
#define D2_DEFINED_FN_fpRequiredUserAction
typedef BOOL (*fpRequiredUserAction)();
#endif

#ifndef D2_DEFINED_BetaScreenEntry
#define D2_DEFINED_BetaScreenEntry
D2_PACKED_BEGIN struct __attribute__((packed)) BetaScreenEntry {
    uint32_t lastLoadTick; // last GetTickCount when slide was loaded
    struct DC6 * cachedImage; // cached DC6 image
    uint8_t paletteIndex; // palette override ID
    char * fileName; // path token for wsprintf
}; D2_PACKED_END
#endif // D2_DEFINED_BetaScreenEntry
#ifndef D2_DEFINED_ButtonImplementation
#define D2_DEFINED_ButtonImplementation
D2_PACKED_BEGIN struct __attribute__((packed)) ButtonImplementation {
    struct ButtonImplementationVtable * pVtable; // virtual function table
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int nPosX;
    int nPosY;
    uint32_t nUnused10;
    uint32_t nUnused14;
    int nHeight;
    int nWidth;
    int bPressed;
    int bAcceptEnterKey;
    int (*pfnOnActivate)();
    int nActivationState;
    uint16_t nFrameBase;
    int nButtonKind;
}; D2_PACKED_END
#endif // D2_DEFINED_ButtonImplementation
#ifndef D2_DEFINED_ButtonImplementationVtable
#define D2_DEFINED_ButtonImplementationVtable
struct ButtonImplementationVtable {
    ::ButtonImplementation * (__thiscall *ScalarDeletingDestructor)(::ButtonImplementation *, uint32_t);
    void (__thiscall *Draw)(::ButtonImplementation *);
    int (__thiscall *OnMouseWheel)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ButtonImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ButtonImplementation *);
    void (__thiscall *SetAccelerator)(::ButtonImplementation *, BOOL);
};
#endif // D2_DEFINED_ButtonImplementationVtable
#ifndef D2_DEFINED_ButtonWrapper
#define D2_DEFINED_ButtonWrapper
struct ButtonWrapper {
    struct ButtonWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct ButtonImplementation * pImplementation;
};
#endif // D2_DEFINED_ButtonWrapper
#ifndef D2_DEFINED_ButtonWrapperVtable
#define D2_DEFINED_ButtonWrapperVtable
struct ButtonWrapperVtable {
    ::ButtonWrapper * (__thiscall *ScalarDeletingDestructor)(::ButtonWrapper *, uint32_t);
    void (__thiscall *Draw)(::ButtonWrapper *);
    int (__thiscall *OnMouseWheel)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ButtonWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ButtonWrapper *);
    void (__thiscall *SetAccelerator)(::ButtonWrapper *, BOOL);
};
#endif // D2_DEFINED_ButtonWrapperVtable
#ifndef D2_DEFINED_CMDPARAMS
#define D2_DEFINED_CMDPARAMS
D2_PACKED_BEGIN struct __attribute__((packed)) CMDPARAMS {
    uint32_t dwFlags; // argument flags; & 0x30000 = bool (0) / number (0x10000) / string (0x20000)
    uint32_t dwId; // argument id, 0xffffffff = none
    char * szName; // switch name without the dash; points at the node's name buffer
    void * pVariable; // caller's variable the value is stored to
    uint32_t dwSetValue; // value set for a boolean switch
    uint32_t dwSetMask; // mask applied for a boolean switch
    CMDPARAMSVALUE uValue; // parsed value
}; D2_PACKED_END
#endif // D2_DEFINED_CMDPARAMS
#ifndef D2_DEFINED_D2AiParamStrc
#define D2_DEFINED_D2AiParamStrc
struct D2AiParamStrc {
    struct D2AiGeneralStrc * pMonsterAiGeneral;
    void (__fastcall *fpAiFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    struct D2UnitStrc * pTarget;
    int field_0xC;
    int nVelocity;
    int nDistanceToTarget;
    int bEngagedInCombat; // path/combat mode flag
    struct D2MonStatsTxt * pMonStats;
    struct D2MonStats2Txt * pMonStats2;
};
#endif // D2_DEFINED_D2AiParamStrc
#ifndef D2_DEFINED_D2ArenaControlStrc
#define D2_DEFINED_D2ArenaControlStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArenaControlStrc {
    eD2LevelId eLevelId; // Arena town level ID, read by GAME_GetTownLevelFromArenaCtrl
    int nArenaTxtRecord; // Index into ArenaTxt table - selects score values for kills/deaths
    eD2ArenaFlags eArenaFlags; // Masked with 0x3179C7 from game creation. Bit 0x400 = scores dirty.
    int nTemplateLevel; // Arena map template - only low byte used
}; D2_PACKED_END
#endif // D2_DEFINED_D2ArenaControlStrc
#ifndef D2_DEFINED_D2ArmTypeTxt
#define D2_DEFINED_D2ArmTypeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ArmTypeTxt {
    char name[32];
    char token[4];
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ArmTypeTxt
#ifndef D2_DEFINED_D2AttackSpeedStringStrc
#define D2_DEFINED_D2AttackSpeedStringStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AttackSpeedStringStrc {
    int nKey; // item type or speed class
    uint16_t wStringId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2AttackSpeedStringStrc
#ifndef D2_DEFINED_D2AutomapCellStrc
#define D2_DEFINED_D2AutomapCellStrc
struct D2AutomapCellStrc {
    bool fSaved; // 1 = loaded from save file, 0 = revealed at runtime
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    short nCellNo;
    short xPixel;
    short yPixel;
    short wWeight;
    struct D2AutomapCellStrc * pLess;
    struct D2AutomapCellStrc * pMore;
};
#endif // D2_DEFINED_D2AutomapCellStrc
#ifndef D2_DEFINED_D2AutomapLayerStrc
#define D2_DEFINED_D2AutomapLayerStrc
struct D2AutomapLayerStrc {
    int nLayer;
    int fSaved;
    struct D2AutomapCellStrc * pFloors;
    struct D2AutomapCellStrc * pWalls;
    struct D2AutomapCellStrc * pObjects;
    struct D2AutomapCellStrc * pExtras;
    struct D2AutomapLayerStrc * pNext;
};
#endif // D2_DEFINED_D2AutomapLayerStrc
#ifndef D2_DEFINED_D2AutomapRelatedTxt
#define D2_DEFINED_D2AutomapRelatedTxt
struct D2AutomapRelatedTxt {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nIndex;
    int nCount;
};
#endif // D2_DEFINED_D2AutomapRelatedTxt
#ifndef D2_DEFINED_D2AutomapStrc
#define D2_DEFINED_D2AutomapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AutomapStrc {
    D2AutomapCellStrc pAutomapCellList[512];
    struct D2AutomapStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2AutomapStrc
#ifndef D2_DEFINED_D2BattleNetEventCallbackTable
#define D2_DEFINED_D2BattleNetEventCallbackTable
struct D2BattleNetEventCallbackTable {
    void (__fastcall *fpCloseGame)(uint32_t, uint32_t, uint32_t, uint32_t);
    void (*fpLeaveGame)(int, int, int, int, int, void *, void *, int, int, int, void *, int, int, int, int, int, int, void *);
    void (__fastcall *fpGetDatabaseCharacter)(struct D2ClientStrc *, LPCSTR, DWORD, LPCSTR);
    void (__fastcall *fpSaveDatabaseCharacter)(uint32_t *, char *, char *, void *, int, uint32_t); // saves character data to BNet database with account ID, save buffer, size, token
    uint8_t * fpServerLogMessage;
    void (__fastcall *fpEnterGame)(uint32_t, char *, uint16_t, uint32_t, uint32_t);
    int (*fpFindPlayerToken)(int, void *, void *, void *, void *, void *, void *);
    uint8_t * fpSaveDatabaseGuild;
    void (__fastcall *fpUnlockDatabaseCharacter)(uint32_t *, char *, char *);
    uint8_t * fpReserved1;
    void (__fastcall *fpUpdateCharacterLadder)(char *, uint16_t, uint32_t, uint64_t, uint16_t, void *);
    void (__fastcall *fpUpdateGameInformation)(int, char *, int32_t, int32_t);
    void (__fastcall *fpReserved2_systemMsg)(struct D2BNetSystemInfoStrc *);
    int (*fpSetGameData)();
    void (__fastcall *fpRelockDatabaseCharacter)(uint32_t *, char *, char *);
    uint8_t * (*fpLoadComplete)();
    uint8_t * fpReserved3; // slot 16, unused
    uint8_t * fpReserved4; // slot 17, unused
    uint8_t * fpReserved5; // slot 18, unused
    uint8_t * fpReserved6; // slot 19, unused
    uint8_t * fpReserved7; // slot 20, unused
    void (__fastcall *fpGetDatabaseFileTime)(FILETIME *); // called in CalculateGetFlags when IsBattleNetServer, retrieves FILETIME for character timestamp comparison
    uint8_t * fpReserved8; // slot 22, unused
    uint8_t * fpReserved9; // slot 23, unused
    uint8_t * fpReserved10; // slot 24, unused
    uint8_t * fpReserved11; // slot 25, unused
};
#endif // D2_DEFINED_D2BattleNetEventCallbackTable
#ifndef D2_DEFINED_D2BeltsEntryStrc
#define D2_DEFINED_D2BeltsEntryStrc
struct D2BeltsEntryStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
};
#endif // D2_DEFINED_D2BeltsEntryStrc
#ifndef D2_DEFINED_D2BeltsTxt
#define D2_DEFINED_D2BeltsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2BeltsTxt {
    uint8_t nIndex;
    uint8_t pad0x01[3];
    uint8_t nBoxes;
    uint8_t pad0x05[3];
    D2BeltsEntryStrc beltBoxes[16];
}; D2_PACKED_END
#endif // D2_DEFINED_D2BeltsTxt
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
#ifndef D2_DEFINED_D2BNetGatewayAccessStr
#define D2_DEFINED_D2BNetGatewayAccessStr
struct D2BNetGatewayAccessStr {
    int nCurrentGateway; // Selected gateway index (1-based); stored as char-sized int
    int bDirty; // 1 = selection was modified and needs to be saved
    int nGatewayCount; // Number of gateways in the loaded list
    int nCurGatewayIdx; // Current gateway index; returned by CurGateway(), set by SetCurGateway()
    char * pGatewayData; // Allocated buffer containing raw registry gateway list data
    uint32_t nGatewayDataSize; // Size in bytes of pGatewayData buffer
    uint32_t nFormatVersion; // Parsed version number from list header; must be >= 1000 or list is auto-deleted
    int bIsOverride; // 1 = loaded from Override Battle.net gateways key; 0 = default Diablo II key
    void * pRealmsData; // Realms.bin loaded into memory; iterated as double-null-terminated string list
};
#endif // D2_DEFINED_D2BNetGatewayAccessStr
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
#ifndef D2_DEFINED_D2ChatCommandStrc
#define D2_DEFINED_D2ChatCommandStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ChatCommandStrc {
    char * pszCommand; // command text, e.g. "/players"
    short nCommandType; // 3 = whole-line match, otherwise prefix match; low byte is the value returned through pbCommandType
    int bTakesParameter; // non-zero: tokenize a parameter after the command
    int bAllowedInSinglePlayer; // zero: skipped unless the game type is not GAMETYPE_SINGLEPLAYER
}; D2_PACKED_END
#endif // D2_DEFINED_D2ChatCommandStrc
#ifndef D2_DEFINED_D2ChatPacketBuildStrc
#define D2_DEFINED_D2ChatPacketBuildStrc
struct D2ChatPacketBuildStrc {
    uint8_t nCmd; // 0x15 chat, 0x14 overhead
    uint8_t nMsgType; // 1 normal (ParseCommand out), 2 whisper
    uint8_t nIMEMode;
    char szMsg[256]; // the last character is forced NUL
    char szTarget[17]; // whisper target; Send_Chat copies up to 16
};
#endif // D2_DEFINED_D2ChatPacketBuildStrc
#ifndef D2_DEFINED_D2ChatPlayerNameNodeStrc
#define D2_DEFINED_D2ChatPlayerNameNodeStrc
struct D2ChatPlayerNameNodeStrc {
    char szName[512];
    int32_t nPlayerId;
    struct D2ChatPlayerNameNodeStrc * pNext;
};
#endif // D2_DEFINED_D2ChatPlayerNameNodeStrc
#ifndef D2_DEFINED_D2ClassIconWithNameStrc
#define D2_DEFINED_D2ClassIconWithNameStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClassIconWithNameStrc {
    struct DC6 * pD2Archive;
    char szSpelliconPath[30];
}; D2_PACKED_END
#endif // D2_DEFINED_D2ClassIconWithNameStrc
#ifndef D2_DEFINED_D2ClientGameDataStrc
#define D2_DEFINED_D2ClientGameDataStrc
struct D2ClientGameDataStrc {
    int32_t nZeroHead;
    void (__fastcall *CurrentDrawFunction)(int32_t);
    struct D2PoolManagerStrc * gpClientPoolManager;
    uint32_t uGlobalTickCountA;
    uint32_t uGlobalElapsed;
    int32_t gnFramesDrawnCounter;
    uint32_t gnRecordEntryIndex;
    uint32_t TickToSendPingToServer;
    uint32_t dwGlobalTickCountD;
    uint32_t ping;
    uint32_t fps_drawn;
    int32_t framesDrawn;
    uint32_t fps_skip;
    uint32_t framesSkipped;
    int32_t gdwLastFrameSyncTick;
    int32_t gdwCatchupTimeoutTick;
    uint32_t field_0x40;
    uint32_t gdwSyncTickCountPrev;
    uint32_t gdwSyncTickCount;
    uint32_t gnPingSampleCount;
    uint32_t gnAveragePing;
    uint32_t gdwWardenResponseTickPart4;
    uint32_t gdwWardenResponseTickPart3;
    uint32_t gdwWardenResponseTickPart2;
    uint32_t gdwWardenResponseTickPart1;
    uint32_t gdwWardenResponseTick;
    uint32_t gnWardenChecksumModuleName;
    uint32_t gnWardenChecksumAddr2;
    uint32_t gnWardenChecksumModuleOffset;
    BOOL CLIENT_bExpansion;
    uint32_t CLIENT_bLadder;
    uint32_t gnGameDataValue04fc;
};
#endif // D2_DEFINED_D2ClientGameDataStrc
#ifndef D2_DEFINED_D2ClientHotKeyStrc
#define D2_DEFINED_D2ClientHotKeyStrc
struct D2ClientHotKeyStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    short wSkillId; // Skill id bound to this hotkey slot (read into nSkillId by GetHotKey, stored by SetGotkeyInfo @+0)
    uint8_t byHand; // Skill hand/type: which weapon hand the skill is cast with (read into pSkillType by GetHotKey, stored @+2)
    uint8_t field_0x3;
    int nItemGUID;
};
#endif // D2_DEFINED_D2ClientHotKeyStrc
#ifndef D2_DEFINED_D2ClientMonAnimModeEntryStrc
#define D2_DEFINED_D2ClientMonAnimModeEntryStrc
struct D2ClientMonAnimModeEntryStrc {
    int32_t nPathStepMode;
    int32_t nFrameAdvanceMode;
    int32_t nCompletionMode;
};
#endif // D2_DEFINED_D2ClientMonAnimModeEntryStrc
#ifndef D2_DEFINED_D2SoundPositionStrc
#define D2_DEFINED_D2SoundPositionStrc
struct D2SoundPositionStrc {
    float fX;
    float fY;
    float fZ;
};
#endif // D2_DEFINED_D2SoundPositionStrc
#ifndef D2_DEFINED_D2ClientSoundChannelStrc
#define D2_DEFINED_D2ClientSoundChannelStrc
struct D2ClientSoundChannelStrc {
    struct D2SoundSmpStrc * pSoundSmp; // sample instance
    int32_t nChannelType; // 0/1/2/6 speaker-config channel type
    struct D2SoundChannelStrc * pActiveSound; // active sound request: sound id, state, priority, stream progress
    struct D2SoundPositionStrc sLastPosition; // position the mix was last computed for
    int32_t nLastVolume;
    float dwLastEaxObstruction;
};
#endif // D2_DEFINED_D2ClientSoundChannelStrc
#ifndef D2_DEFINED_D2ClientVisibilityEntryStrc
#define D2_DEFINED_D2ClientVisibilityEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClientVisibilityEntryStrc {
    uint8_t nUnitType;
    uint32_t nUnitGUID;
    uint16_t nX;
    uint16_t nY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ClientVisibilityEntryStrc
#ifndef D2_DEFINED_D2ClientVisibilityBufferStrc
#define D2_DEFINED_D2ClientVisibilityBufferStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClientVisibilityBufferStrc {
    uint8_t abHeader[4];
    D2ClientVisibilityEntryStrc aEntries[55];
    uint8_t field_0x1f3;
    uint32_t nCount;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ClientVisibilityBufferStrc
#ifndef D2_DEFINED_D2QServerClientStrcExt
#define D2_DEFINED_D2QServerClientStrcExt
D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerClientStrcExt {
    uint32_t dwPingSamples[16]; // Ring buffer of recent ping RTT ticks (up to 16 samples)
    uint32_t dwReserved0x40; // Not referenced yet
    uint64_t qwAveragePingTicks; // 64-bit rolling/averaged ping RTT value
    uint32_t nHeartbeatSampleCount; // Number of heartbeat samples received (used by ping window logic)
    int nForceTimeoutDisconnect; // Set by CCmd case 0x70 when client should be force-disconnected by timeout loop
}; D2_PACKED_END
#endif // D2_DEFINED_D2QServerClientStrcExt
#ifndef D2_DEFINED_D2PlayerBasicsData
#define D2_DEFINED_D2PlayerBasicsData
struct D2PlayerBasicsData {
    int SkipTick;
    uint16_t health;
    uint16_t mana;
    uint16_t stamina;
    uint8_t hpRegen;
    uint8_t mpRegen;
    uint16_t x;
    uint16_t y;
    uint16_t vX;
    uint16_t vY;
    uint32_t gold;
    uint32_t experience;
};
#endif // D2_DEFINED_D2PlayerBasicsData
#ifndef D2_DEFINED_D2ClientStrc
#define D2_DEFINED_D2ClientStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClientStrc {
    int nClientNo; // Unique client identifier
    int ConnectionState; // 0=init,3=loading,4=inGame,5=actChange
    uint8_t nClass; // Player class ID
    uint8_t nPad09;
    uint16_t nCharacterStatus; // Hardcore/expansion/ladder flags
    uint8_t nCharTemplate; // Arena template class
    char szCharName[16];
    char szAccName[64];
    uint8_t nPad5D[3];
    uint32_t dwPlayerData; // Realm PLAYERDATA token (DWORD)
    int unk0x64;
    uint32_t pRealm;
    int nStartSkill; // First field of save appearance buffer
    int unk0x70;
    int unk0x74;
    int dwMapSeed;
    uint8_t nSaveAppearanceBuffer[240]; // Rest of save appearance buffer used by LeaveGame/CleanUp
    int nPlayerType; // Unit type of player (always UNIT_PLAYER)
    int dwPlayerGUID;
    struct D2UnitStrc * pPlayer;
    int dwSave; // Save type flags
    struct D2SaveFileHeaderStrc * pSaveGame;
    int nSaveOpenSize; // Bytes received so far
    int nSaveCurrentSize;
    int nFileSize;
    int32_t nSaveChecksum;
    FILETIME ftFileTime;
    int nAttachedUnitType;
    int dwAttachedUnitGUID;
    int unk0x1A0;
    int unk0x1A4;
    struct SGAMEDATA * pGame;
    uint8_t nAct; // every access is a byte (GetAct, SetAct, WarpToAct, SrvJoinGame)
    uint8_t unk0x1AD; // read/written only by GetByte0x1AD/SetByte0x1AD
    uint8_t nPad1AE[2];
    int dwRoomTicker; // Incremented each game loop
    struct D2RoomStrc * pRoom; // Current room of player
    struct D2PacketListStrc * pDispatchList;
    struct D2PacketListStrc * pPacketList;
    struct D2PacketListStrc * pEmpty; // Free packet list pool
    int dwPacketsInList;
    D2ClientVisibilityBufferStrc nPacketBuffer; // Packet dispatch buffer area
    int dwLastWarpFrame[5]; // Game frames of last 5 warps
    int fClientFlags; // Bit0=loading,Bit3=saveReady,Bit5=unknown
    int dwTimeOut; // GetTickCount()+180000 at creation
    D2ClientHotKeyStrc pHotKeys[16];
    BYTE bWeaponSwap; // Secondary weapon set active
    bool bUnused;
    uint16_t wGuildFlags;
    char szGuildTag[4];
    char szGuildName[28];
    uint8_t nGuildInfo[3];
    uint8_t nGuildInfoPad;
    int dwGolemGUID; // Iron Golem item GUID
    int dwCreateTime; // Character creation timestamp
    D2PlayerBasicsData tPlayerBasics; // held in place: GetPlayerBasicsData returns pClient + 0x48C; 0x1C bytes, pNext follows
    struct D2ClientStrc * pNext; // Next in game client list
    struct D2ClientStrc * pServerNext; // Next in server bucket by ID
    struct D2ClientStrc * pNextInListByName; // Next in server bucket by name hash
    D2QServerClientStrcExt tQServerExt; // QSERVER-only runtime heartbeat/ping extension block
    int nExpLoss;
    int dwLangId;
    int unk0x510;
    int unk0x514;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ClientStrc
#ifndef D2_DEFINED_D2ClientTimerStrc
#define D2_DEFINED_D2ClientTimerStrc
struct D2ClientTimerStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    DWORD dwStartTick; // GetTickCount at arm time; cleared on expiry
    DWORD dwDurationMs; // 0 = timer idle
};
#endif // D2_DEFINED_D2ClientTimerStrc
#ifndef D2_DEFINED_D2CofCacheStrc
#define D2_DEFINED_D2CofCacheStrc
struct D2CofCacheStrc {
    int32_t nFrameCount;
    void * pCacheMemory;
    int32_t nCacheEntryCount;
    struct D2CofTextureCacheEntryStrc * apBuckets[512]; // hash buckets walked 0x200 deep by sFreeUnusedCofEntries
};
#endif // D2_DEFINED_D2CofCacheStrc
#ifndef D2_DEFINED_D2CofTextureCacheEntryStrc
#define D2_DEFINED_D2CofTextureCacheEntryStrc
struct D2CofTextureCacheEntryStrc {
    struct D2CofTextureCacheEntryStrc * pNext;
    uint32_t dwFlags;
    uint32_t nFileSize;
    char szName[8];
    uint8_t * pFileData;
    uint8_t nNumLayers;
    uint8_t field_0x19;
    uint8_t nNumDirections;
    uint8_t field_0x1b;
};
#endif // D2_DEFINED_D2CofTextureCacheEntryStrc
#ifndef D2_DEFINED_D2ConfigControlDescStrc
#define D2_DEFINED_D2ConfigControlDescStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ConfigControlDescStrc {
    int nCmdIndex; // Command index (0x39 = separator/header row)
    uint16_t wStrId; // Locale string ID for this control's label
    uint8_t _pad[4]; // Padding to 10 bytes
}; D2_PACKED_END
#endif // D2_DEFINED_D2ConfigControlDescStrc
#ifndef D2_DEFINED_D2ControlStrc
#define D2_DEFINED_D2ControlStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ControlStrc {
    eD2FormType neD2FormType;
    struct DC6 * pDC6;
    int dwState;
    int dwPosX;
    int dwPosY;
    int dwSizeX;
    int dwSizeY;
    BOOL (__fastcall *fpDraw)(struct D2ControlStrc *);
    BOOL (__fastcall *fpDrawEx)(struct D2ControlStrc *);
    BOOL (__stdcall *fpPush)(struct D2ControlMsg *);
    BOOL (__stdcall *fpMouse)(struct D2ControlMsg *);
    BOOL (__stdcall *fpListCheck)(struct D2ControlMsg *);
    BOOL (__stdcall *fpKey)(struct D2ControlMsg *);
    BOOL (__stdcall *fpOnPress)(struct D2ControlMsg *);
    BOOL (__fastcall *fpHitTest)(struct D2ControlStrc *);
    struct D2ControlStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ControlStrc
#ifndef D2_DEFINED_D2CUnitEventStrc
#define D2_DEFINED_D2CUnitEventStrc
struct D2CUnitEventStrc {
    int nClientEvent;
    int nEventType;
    int nEventState;
    uint32_t dwEventData1;
    uint32_t dwEventData2;
    int32_t (__fastcall *pfnCallback)(int, struct D2UnitStrc *, struct D2UnitStrc *, uint32_t, uint32_t, uint32_t);
    struct D2CUnitEventStrc * pNext;
    struct D2CUnitEventStrc * pPrev;
};
#endif // D2_DEFINED_D2CUnitEventStrc
#ifndef D2_DEFINED_D2CursorDataStrc
#define D2_DEFINED_D2CursorDataStrc
struct D2CursorDataStrc {
    int bAnimated;
    int nFrameOffset;
    int nMaxFrames;
    int nAnimStep;
    int bKeyPressSwitch;
    void (__stdcall *pFunction)();
    char * szCursorname;
};
#endif // D2_DEFINED_D2CursorDataStrc
#ifndef D2_DEFINED_D2DialogStringData
#define D2_DEFINED_D2DialogStringData
D2_PACKED_BEGIN struct __attribute__((packed)) D2DialogStringData {
    uint16_t szString[120];
    int32_t nYPos; // Y draw position (set by RecalculateLayout)
    int32_t nXOffset; // X center offset from dialog left (0 when text wider than background)
    int32_t nTextWidth; // Pixel width of rendered string
    int32_t nColor; // Draw color index passed to SetAndReturnLastFont (nColor from AddStringData)
    int32_t nFont; // Font index (nFont from AddStringData); used with SetAndReturnLastFont
    int32_t nLineType; // Line type/style flag (nLineType from AddStringData); 3=highlighted
    int (__stdcall *fpOnClick)(); // Click callback fn pointer (pfnOnClick); called on mouse confirm
    int32_t nCallbackParam; // Parameter passed to click handler; nonzero increments nClickableCount
}; D2_PACKED_END
#endif // D2_DEFINED_D2DialogStringData
#ifndef D2_DEFINED_D2DialogStrc
#define D2_DEFINED_D2DialogStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DialogStrc {
    int32_t nTickcount;
    int32_t field_0x04_padding; // Padding/unused after nTickcount
    struct DC6 * pBackgroundDC6;
    BOOL bHasBackground;
    int32_t nDrawMode; // Draw/render mode flag
    int32_t nLayoutMode; // Layout behavior: controls AddStringData recalc
    int32_t bBlockKeys; // Set: a key message the dialog did not use is still marked handled
    int32_t bIgnoreEscape; // Set: Escape is consumed without calling fpDialogFunc1
    int32_t bEscapeOverChat; // Clear: Escape is left alone while the chat box is open
    POINT pCoords;
    POINT pCoords2;
    int32_t nBackgroundWidth;
    int32_t nBackgroundHeight;
    uint8_t field_0x3c;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    uint8_t field_0x40;
    uint8_t field_0x41;
    uint8_t field_0x42;
    uint8_t field_0x43;
    int32_t nSelectedLine; // Currently selected string line index; -1 = none
    int32_t nHighlightFrame; // Animated highlight frame; -1 = none
    int32_t nClickableCount; // Count of clickable (callback) string lines
    int32_t nSubCounter; // Already named - number of string data entries
    int32_t nDrawFrameCount; // Incremented each draw call
    int32_t nAutoLayout; // 0 = center strings, nonzero = auto recalculate layout
    int32_t nHighlightStyle; // 1 = text highlight color, 2 = animated cursor icons
    int (__stdcall *fpDialogFunc1)();
    int (__stdcall *fpDialogFunc2)();
    D2DialogStringData aStringData[10];
    struct D2DialogSubStrc * pDialogSub;
    struct D2DialogStrc * pPrev;
}; D2_PACKED_END
#endif // D2_DEFINED_D2DialogStrc
#ifndef D2_DEFINED_D2DialogSubStrc
#define D2_DEFINED_D2DialogSubStrc
struct D2DialogSubStrc {
    struct UIWidget * pWidget;
    struct D2DialogSubStrc * pNext;
};
#endif // D2_DEFINED_D2DialogSubStrc
#ifndef D2_DEFINED_D2DrawFloorStrc
#define D2_DEFINED_D2DrawFloorStrc
struct D2DrawFloorStrc {
    bool bLowQuality;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint32_t bIsPerspective;
    BOOL bWeatherSplashEnabled;
    int nRecordingRelated;
    int uWeatherRelated;
    uint32_t nLastSplashFrame;
    uint32_t nRecordingFrameRelated;
    struct D2SeedStrc * nRollSeed;
    uint32_t nWindowBorderType;
    struct D2GameViewStrc * pGameView;
    int bPerspectiveHasEffectOnSprite;
    int nMinTileX;
    int nMaxTileX;
    int nMinTileY;
    int nMaxTileY;
    int nX;
    int nY;
};
#endif // D2_DEFINED_D2DrawFloorStrc
#ifndef D2_DEFINED_D2ElemDmgStatTripleStrc
#define D2_DEFINED_D2ElemDmgStatTripleStrc
struct D2ElemDmgStatTripleStrc {
    int nMinDamageStat;
    int nMaxDamageStat;
    int nMasteryStat;
};
#endif // D2_DEFINED_D2ElemDmgStatTripleStrc
#ifndef D2_DEFINED_D2EscMenuHeaderStrc
#define D2_DEFINED_D2EscMenuHeaderStrc
struct D2EscMenuHeaderStrc {
    int nItemCount; // Number of menu items in this menu
    int nVerticalSpacing; // Vertical spacing between menu items in pixels
    int nRowHeight; // Height of each menu row
    int nStarOffset; // Horizontal offset for rotating star decoration
    int nBarYOffset;
};
#endif // D2_DEFINED_D2EscMenuHeaderStrc
#ifndef D2_DEFINED_D2EscMenuItemStrc
#define D2_DEFINED_D2EscMenuItemStrc
struct D2EscMenuItemStrc {
    int nMenuItemType; // 0=centered, 1=split_dual, 2=progress_bar, -1=disabled
    int nExpansionOnly; // 0=always visible, 1=expansion only
    int nYPosition; // Calculated Y position on screen
    char szLocalizedImagePath[260]; // Path to main localized DC6 image
    BOOL (__stdcall *fpVisibilityCheck)(); // Returns whether the row is available on this system; called with no arguments
    void (__fastcall *fpClickCallback)(struct D2EscMenuItemStrc *, struct D2UIMouseMsgStrc *);
    void (__fastcall *fpInitCallback)(struct D2EscMenuItemStrc *, struct D2UIMouseMsgStrc *); // Invoked once from LoadLocalizedImages to seed nImageIndex from the live setting
    void (__fastcall *fpDrawCallback)(struct D2EscMenuItemStrc *, struct D2UIMouseMsgStrc *); // Invoked every frame from DrawEscMenu to refresh nImageIndex before the row is drawn
    uint32_t nSubImageCount; // Number of sub-images (max 4)
    uint32_t nImageIndex; // Current image index or state
    int bSelected; // Boolean: is this item selected
    char szSubImagePath[4][260]; // Paths of the sub-images (nSubImageCount of them, max 4)
    struct DC6 * pDC6Main; // Loaded main DC6 image
    struct DC6 * pDC6SubImages[4]; // Array of loaded sub-image DC6 pointers
};
#endif // D2_DEFINED_D2EscMenuItemStrc
#ifndef D2_DEFINED_D2EscMenuUIFlagStrc
#define D2_DEFINED_D2EscMenuUIFlagStrc
struct D2EscMenuUIFlagStrc {
    int nEnabled;
    int nHideable;
    int nSavedState;
};
#endif // D2_DEFINED_D2EscMenuUIFlagStrc
#ifndef D2_DEFINED_D2GameNpcArrayStrc
#define D2_DEFINED_D2GameNpcArrayStrc
struct D2GameNpcArrayStrc {
    D2GameNpcStrc pNpc[64];
};
#endif // D2_DEFINED_D2GameNpcArrayStrc
#ifndef D2_DEFINED_D2GameNpcControlStrc
#define D2_DEFINED_D2GameNpcControlStrc
#pragma pack(push, 1)
struct D2GameNpcControlStrc {
    int nNpcCount;
    struct D2GameNpcArrayStrc * pNpc;
    D2SeedStrc sSeed;
    int nNpcCount2;
};
#pragma pack(pop)
#endif // D2_DEFINED_D2GameNpcControlStrc
#ifndef D2_DEFINED_D2GamePalShiftGreenBloodStrc
#define D2_DEFINED_D2GamePalShiftGreenBloodStrc
struct D2GamePalShiftGreenBloodStrc {
    uint8_t abyRemap[256]; // palette index remap read whole from GreenBlood.dat; AllocPalShiftGreenBlood allocs/memsets/reads 0x100 bytes
};
#endif // D2_DEFINED_D2GamePalShiftGreenBloodStrc
#ifndef D2_DEFINED_D2GameRecordEntryStrc
#define D2_DEFINED_D2GameRecordEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameRecordEntryStrc {
    int nGameIndex;
    uint32_t uMsg;
    WPARAM wParam;
    LPARAM lParam;
}; D2_PACKED_END
#endif // D2_DEFINED_D2GameRecordEntryStrc
#ifndef D2_DEFINED_D2GameRecordFileHeaderStrc
#define D2_DEFINED_D2GameRecordFileHeaderStrc
struct D2GameRecordFileHeaderStrc {
    int nVersion; // must be 1
    int nBlockCount; // signed
    int nLastBlockEntries;
    int nStepCount;
    uint32_t dwSeed; // SetupRecording pushes it after loading
};
#endif // D2_DEFINED_D2GameRecordFileHeaderStrc
#ifndef D2_DEFINED_D2GameRecordStrc
#define D2_DEFINED_D2GameRecordStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameRecordStrc {
    D2GameRecordEntryStrc pEntry[500];
    int nEntrySize;
    int nPlaybackIndex;
    struct D2GameRecordStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2GameRecordStrc
#ifndef D2_DEFINED_D2Wall2DrawEntryStrc
#define D2_DEFINED_D2Wall2DrawEntryStrc
struct D2Wall2DrawEntryStrc {
    uint32_t dwType; // 0 unit, 1 tile, 2 unit shadow (dShadowPass tests bits 0/1); 1 for sAddLowerWallTile
    int nX; // screen x (tile/unit position * 8)
    int nY; // screen y
    void * pData; // struct D2UnitStrc* for units, struct D2DrlgTileDataStrc* for tiles
    struct D2Wall2DrawEntryStrc * pNext; // next entry in the cell list
};
#endif // D2_DEFINED_D2Wall2DrawEntryStrc
#ifndef D2_DEFINED_D2Wall2DrawListStrc
#define D2_DEFINED_D2Wall2DrawListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2Wall2DrawListStrc {
    uint32_t dwWall2PassMask; // pass mask: bit0 under-floor (AddLowerWallTile), bit1 roof (AddRoofTile), bit3 shadow pass (AddShadowPassTile/InsertUnitDraw)
    D2Wall2DrawEntryStrc aWall2Entries[3000]; // draw-entry pool; every WALL2_Add*/Insert* takes aWall2Entries[nWall2EntryCount++] while it is < 3000
    uint32_t nWall2EntryCount; // entries used; BuildSceneDrawList zeroes it
    int nWall2GridOriginX; // iso X of cell 0 (sIsInDrawGrid subtracts it)
    int nWall2GridOriginY; // iso Y of cell 0
    struct D2Wall2CellStrc * pWall2; // nWall2GridDim*nWall2GridDim cells, (re)allocated by sAllocDrawList
    int nWall2CellCount; // cell count of the current pWall2 allocation; sAllocDrawList reallocates when it changes
    int32_t nWall2GridDim; // grid side: view width/0xa0 + 0xb + view height/0x50
    int nWall2GridWidth; // view width/0xa0 + 0xb
    int nWall2GridHeight; // view height/0x50 + 0xc
}; D2_PACKED_END
#endif // D2_DEFINED_D2Wall2DrawListStrc
#ifndef D2_DEFINED_D2GameViewStrc
#define D2_DEFINED_D2GameViewStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GameViewStrc {
    uint32_t nFlags;
    tagRECT pView;
    tagRECT rcExtendedView;
    int nCenterX;
    int nCenterY;
    uint8_t * * pPalPointerTable32x8;
    uint8_t * pPalByteTable32x16;
    uint8_t * pPalByteTable16x32;
    D2Wall2DrawListStrc sWall2; // wall2 draw list: pass mask, 3000-entry pool, count and the cell grid. sIsInDrawGrid and the Add*/Insert* helpers take &sWall2 and reach the grid fields through it
}; D2_PACKED_END
#endif // D2_DEFINED_D2GameViewStrc
#ifndef D2_DEFINED_D2GemsTxt
#define D2_DEFINED_D2GemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2GemsTxt {
    char name[32]; // binfields FIELDTYPE_ASCII
    char letter[6]; // binfields FIELDTYPE_ASCII
    uint8_t field_0x26;
    uint8_t field_0x27;
    int code; // binfields FIELDTYPE_CODE_INT
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    char nummods; // binfields FIELDTYPE_CHAR
    char transform; // binfields FIELDTYPE_CHAR
    D2MagixAffixModStrc aWeaponMods[3]; // binfields FIELDTYPE_NAME_INT
    D2MagixAffixModStrc aHelmMods[3]; // binfields FIELDTYPE_NAME_INT
    D2MagixAffixModStrc aShieldMods[3]; // binfields FIELDTYPE_NAME_INT
}; D2_PACKED_END
#endif // D2_DEFINED_D2GemsTxt
#ifndef D2_DEFINED_D2GfxDataStrc
#define D2_DEFINED_D2GfxDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxDataStrc {
    int nFrameNumber; // Current animation frame index
    uint8_t dwFlags; // Flags: bit1=overlay, bit3=local player unit
    uint8_t nComponentType; // COF component/body location index (0-15)
    uint8_t pad_0x6[2]; // Padding
    eD2UnitType eUnitType; // Unit type (player/monster/object/missile/item)
    int nClassId; // Unit class ID
    int nMode; // Animation mode index
    int nOverlayId; // Overlay texture ID (used for UNIT_WARP/overlays)
    union {
        uint32_t nUnitToken;
        char szUnitToken[4]; // the same token read byte by byte: sLoadDC6 builds the path from it
    };
    union {
        uint32_t nCompositToken; // Composit token (from gTxtCompositTokens indexed by component type)
        char szCompositToken[4]; // byte view: read by sLoadDC6
    };
    uint32_t nArmorToken; // Weapon/armor token string (4-char, e.g. lit, xxx)
    uint32_t nModeToken; // Mode token (from gPlrModeTokens/gMonModeTokens/gObjModeTokens)
    uint32_t nWeaponClass; // Weapon class / COF weapon configuration index
    char * szFilename; // DC6/COF filename pointer (used for overlays: pTxtOverlay.Filename)
    uint32_t nFrameCount; // frames in the loaded sprite: SPRITECACHE_FindByHash copies it from the cache entry; sCalcSpriteBounds halts when the requested frame exceeds it
    struct DC6 * pDC6; // DC6 sprite file pointer
    int bLoaded; // Sprite loaded/valid flag
    struct DC6Block * pDC6Block; // DC6 frame block (specific frame data, loaded by sprite cache)
    int nDirection; // direction in 1/64 turns (0..0x3f): scaled nDirection*nDirections>>6 to a sprite direction (GetOrLoadSprite/PrecacheSpriteSync), bounded < 0x40 in GetDC6BlockFromGfxData; used directly as the frame for UNIT_ITEM in LoadCelFileAndCache
    uint32_t dwRenderFlags; // Rendering flags: bit1=apply palette color transform
}; D2_PACKED_END
#endif // D2_DEFINED_D2GfxDataStrc
#ifndef D2_DEFINED_D2GfxHelperStrc
#define D2_DEFINED_D2GfxHelperStrc
struct D2GfxHelperStrc {
    void (__fastcall *nfpFillYBufferTable)(void *, int, int, int);
    void (__fastcall *nfpDrawVisTile)(uint8_t *, int32_t, int32_t);
    void (__fastcall *nfpDrawVisTileLit)(int, int, int, int);
    void (__fastcall *nfpDrawGroundTile)(struct D2TileLibraryEntryStrc *, int, int, struct D2GfxLightExStrc *);
    void (__fastcall *nfpDrawWallTile)(uint8_t *, int, int, int32_t *);
    void (__fastcall *nfpDrawBlendedVisTile)(uint8_t *, int, int, uint8_t);
    void (__fastcall *nfpDrawRoofTile)(uint8_t *, int, int, int *, uint8_t);
};
#endif // D2_DEFINED_D2GfxHelperStrc
#ifndef D2_DEFINED_D2GfxInfoUnkStrc
#define D2_DEFINED_D2GfxInfoUnkStrc
struct D2GfxInfoUnkStrc {
    int nAnimMode; // animation mode key; FindGfxInfoByModeAndWeapon compares it with the requested mode
    int nWeaponParam; // Weapon/COF param used as cache key alongside pAnimMode
    struct D2CofTextureCacheEntryStrc * pCofDataArray; // COF data array pointer, read by GetGfxInfoCofData
    int nCofDataCount; // COF data count or flags
    struct D2GfxInfoUnkStrc * pNext; // Next entry in linked list
};
#endif // D2_DEFINED_D2GfxInfoUnkStrc
#ifndef D2_DEFINED_D2GfxLightStrc
#define D2_DEFINED_D2GfxLightStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxLightStrc {
    D2GfxLightStrc() = default;
    D2GfxLightStrc(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2GfxLightStrc(BYTE nIntensity, BYTE nRed, BYTE nGreen, BYTE nBlue) : nIntensity(nIntensity), nRed(nRed), nGreen(nGreen), nBlue(nBlue) {}

    BYTE nIntensity;
    BYTE nRed;
    BYTE nGreen;
    BYTE nBlue;
}; D2_PACKED_END
#endif // D2_DEFINED_D2GfxLightStrc
#ifndef D2_DEFINED_D2GfxLightExStrc
#define D2_DEFINED_D2GfxLightExStrc
#pragma pack(push, 1)
struct D2GfxLightExStrc {
    D2GfxLightStrc sLight;
    int nX;
    int nY;
};
#pragma pack(pop)
#endif // D2_DEFINED_D2GfxLightExStrc
#ifndef D2_DEFINED_D2GfxMemoryStrc
#define D2_DEFINED_D2GfxMemoryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxMemoryStrc {
    struct D2PoolManagerStrc * pMemory;
    uint32_t pMaxMemory; // Upper memory bound; AllocEntry2 checks: usedMemory+request <= pMaxMemory
    uint32_t nUsedMemory; // Current used memory in bytes; FreeMemory adjusts this under critical section
    int nCounter; // Number of allocated entries (max 0x1400); incremented by Query, decremented by EvictEntry
    struct D2SpriteCache * pSpriteCache;
    struct D2SpriteCacheEntryStrc * pLruHead; // Head of normal LRU eviction queue (least recently used first)
    struct D2SpriteCacheEntryStrc * pLruTail; // Tail of normal LRU eviction queue
    struct D2SpriteCacheEntryStrc * pPriorityLruHead; // Head of priority LRU queue for high-priority cache entries
    struct D2SpriteCacheEntryStrc * pPriorityLruTail; // Tail of priority LRU queue
    struct D2SpriteCacheEntryStrc * pFreeHead; // Head of free entry list; initialized to &pSpriteCache->aEntries[0]
    struct D2SpriteCacheEntryStrc * pFreeTail; // Tail of free entry list; initialized to &pSpriteCache->aEntries[5119]
    void (__fastcall *pfnReleaseEntry)(void *); // Validation/eviction callback function pointer; non-null = initialized
    CRITICAL_SECTION lpCriticalSection; // Win32 CRITICAL_SECTION (24 bytes); protects nUsedMemory and eviction
    uint32_t nTotalAllocs; // Total allocation count since initialization
    uint32_t nAllocations; // Current active allocation count; incremented each AllocEntry2 call
}; D2_PACKED_END
#endif // D2_DEFINED_D2GfxMemoryStrc
#ifndef D2_DEFINED_D2GfxSettingsStrc
#define D2_DEFINED_D2GfxSettingsStrc
struct D2GfxSettingsStrc {
    BOOL bPerspectiveEnabled;
    BOOL bPerspectiveCapable;
    BOOL bLowQuality;
    int nGamma;
    BOOL bVSync;
    BOOL bBlendedShadows;
};
#endif // D2_DEFINED_D2GfxSettingsStrc
#ifndef D2_DEFINED_D2GfxUnknown_0xa8
#define D2_DEFINED_D2GfxUnknown_0xa8
D2_PACKED_BEGIN struct __attribute__((packed)) D2GfxUnknown_0xa8 {
    int32_t nOverlayType; // From nOverlayType param of AddOverlayToUnit; later tested == 8 and == 2 / == 6.
    eOverlayId neOverlayId; // From eOverlay param; indexes sgptDataTable->pTxtOverlay.
    uint32_t nTypeValue; // 0x8. = nTypeValue param in the general case; forced to 1 when nOverlayType == 2.
    int32_t nSecondNextOverlayId; // 0xc. = nSecondNextOverlayId param (general case only).
    int32_t nChainStateId; // 0x10. = nChainStateId param (general case only).
    int32_t nAnimRate; // 0x14. = pOverlayTxt->AnimRate << 4, then += RANDOM(nRandomMod << 4) when nRandomMod != 0.
    uint32_t nRandomOffset; // 0x18. = RandomRandomNumberSelector(...) - set when nOverlayType == 6, and again from nColorScale << 8 when nColorScale != 0.
    uint32_t nFrameDelay; // 0x1c. = GetOverlayFrameDelay(pUnit, pOverlay).
    int32_t nOffsetX; // 0x20. = pOverlayTxt->Xoffset.
    int32_t nOffsetY; // 0x24. = pOverlayTxt->Yoffset, then += Height1..Height4 (or 0x4b) per GetOverlayHeight.
    int32_t nLoopWaitTime; // 0x28. = pOverlayTxt->LoopWaitTime.
    uint8_t dwLastUpdateTick;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t dwLoopWaitStartTick;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
    uint32_t nPreDraw; // 0x34. = (uint)(byte)pOverlayTxt->PreDraw.
    uint32_t nStatePriorityValue; // 0x38. = nTypeValue, written only when nOverlayType == 8, just before sSyncStateOverlayPriority.
    uint8_t bStateOverlayActive;
    uint8_t field_0x3d;
    uint8_t field_0x3e;
    uint8_t field_0x3f;
    struct D2LightMapStrc * pLightMap; // 0x40. = Draw::LightMap::AllocLightMap(...) when pOverlayTxt->Radius != 0.
    uint8_t field_0x44;
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    uint8_t field_0x48;
    uint8_t field_0x49;
    uint8_t field_0x4a;
    uint8_t field_0x4b;
    uint8_t field_0x4c;
    uint8_t field_0x4d;
    uint8_t field_0x4e;
    uint8_t field_0x4f;
    uint8_t field_0x50;
    uint8_t field_0x51;
    uint8_t field_0x52;
    uint8_t field_0x53;
    uint8_t field_0x54;
    uint8_t field_0x55;
    uint8_t field_0x56;
    uint8_t field_0x57;
    uint8_t field_0x58;
    uint8_t field_0x59;
    uint8_t field_0x5a;
    uint8_t field_0x5b;
    uint8_t field_0x5c;
    uint8_t field_0x5d;
    uint8_t field_0x5e;
    uint8_t field_0x5f;
    uint8_t field_0x60;
    uint8_t field_0x61;
    uint8_t field_0x62;
    uint8_t field_0x63;
    uint8_t field_0x64;
    uint8_t field_0x65;
    uint8_t field_0x66;
    uint8_t field_0x67;
    uint8_t field_0x68;
    uint8_t field_0x69;
    uint8_t field_0x6a;
    uint8_t field_0x6b;
    uint8_t field_0x6c;
    uint8_t field_0x6d;
    uint8_t field_0x6e;
    uint8_t field_0x6f;
    uint8_t field_0x70;
    uint8_t field_0x71;
    uint8_t field_0x72;
    uint8_t field_0x73;
    uint8_t field_0x74;
    uint8_t field_0x75;
    uint8_t field_0x76;
    uint8_t field_0x77;
    uint8_t field_0x78;
    uint8_t field_0x79;
    uint8_t field_0x7a;
    uint8_t field_0x7b;
    uint8_t field_0x7c;
    uint8_t field_0x7d;
    uint8_t field_0x7e;
    uint8_t field_0x7f;
    uint8_t field_0x80;
    uint8_t field_0x81;
    uint8_t field_0x82;
    uint8_t field_0x83;
    uint8_t field_0x84;
    uint8_t field_0x85;
    uint8_t field_0x86;
    uint8_t field_0x87;
    uint8_t field_0x88;
    uint8_t field_0x89;
    uint8_t field_0x8a;
    uint8_t field_0x8b;
    uint8_t field_0x8c;
    uint8_t field_0x8d;
    uint8_t field_0x8e;
    uint8_t field_0x8f;
    uint8_t field_0x90;
    uint8_t field_0x91;
    uint8_t field_0x92;
    uint8_t field_0x93;
    uint8_t field_0x94;
    uint8_t field_0x95;
    uint8_t field_0x96;
    uint8_t field_0x97;
    uint8_t field_0x98;
    uint8_t field_0x99;
    uint8_t field_0x9a;
    uint8_t field_0x9b;
    uint8_t field_0x9c;
    uint8_t field_0x9d;
    uint8_t field_0x9e;
    uint8_t field_0x9f;
    uint8_t field_0xa0;
    uint8_t field_0xa1;
    uint8_t field_0xa2;
    uint8_t field_0xa3;
    struct D2GfxUnknown_0xa8 * pNext; // 0xa4. Intrusive singly-linked list: pOverlay->pNext = pGfxInfo->pOverlayList; pGfxInfo->pOverlayList = pOverlay.
}; D2_PACKED_END
#endif // D2_DEFINED_D2GfxUnknown_0xa8
#ifndef D2_DEFINED_D2GroundItemLabelStrc
#define D2_DEFINED_D2GroundItemLabelStrc
struct D2GroundItemLabelStrc {
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    struct D2UnitStrc * pItem;
    uint16_t wszName[128]; // filled by FormatItemNameWithQuality with cap 0x100 bytes
    int nColorKey;
    int nDrawPosition;
    int nTextColor;
};
#endif // D2_DEFINED_D2GroundItemLabelStrc
#ifndef D2_DEFINED_D2SCmdPlayerCommonStatChangeBigDecodedStrc
#define D2_DEFINED_D2SCmdPlayerCommonStatChangeBigDecodedStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerCommonStatChangeBigDecodedStrc {
    uint8_t nPacketId;
    uint16_t nHP;
    uint16_t nMP;
    uint16_t nStamina;
    uint8_t nHPRegen;
    uint8_t nMPRegen;
    uint16_t nX;
    uint16_t nY;
    uint8_t dX;
    uint8_t dY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlayerCommonStatChangeBigDecodedStrc
#ifndef D2_DEFINED_D2SCmdPlayerCommonStatChangeMediumDecodedStrc
#define D2_DEFINED_D2SCmdPlayerCommonStatChangeMediumDecodedStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerCommonStatChangeMediumDecodedStrc {
    uint8_t nPacketId;
    uint16_t nHP;
    uint16_t nMP;
    uint16_t nStamina;
    uint16_t nX;
    uint16_t nY;
    uint8_t dX;
    uint8_t dY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlayerCommonStatChangeMediumDecodedStrc
#ifndef D2_DEFINED_D2SCmdPlayerCommonStatChangeSmallDecodedStrc
#define D2_DEFINED_D2SCmdPlayerCommonStatChangeSmallDecodedStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerCommonStatChangeSmallDecodedStrc {
    uint8_t nPacketId;
    uint16_t nStamina;
    uint16_t nX;
    uint16_t nY;
    uint8_t dX;
    uint8_t dY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlayerCommonStatChangeSmallDecodedStrc
#ifndef D2_DEFINED_D2CCmdPartyParamSendStrc
#define D2_DEFINED_D2CCmdPartyParamSendStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPartyParamSendStrc {
    uint8_t nId;
    uint8_t nActionType;
    uint8_t bToggle;
    int nPlayerGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2CCmdPartyParamSendStrc
#ifndef D2_DEFINED_D2SCmdNewGameStrc
#define D2_DEFINED_D2SCmdNewGameStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewGameStrc {
    D2SCmdNewGameStrc() = default;
    D2SCmdNewGameStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdNewGameStrc(uint8_t nPacketId, uint8_t nDifficulty, uint32_t dwArenaFlags, uint8_t nExpansion, uint8_t nLadder) : nPacketId(nPacketId), nDifficulty(nDifficulty), dwArenaFlags(dwArenaFlags), nExpansion(nExpansion), nLadder(nLadder) {}

    uint8_t nPacketId;
    uint8_t nDifficulty;
    uint32_t dwArenaFlags;
    uint8_t nExpansion;
    uint8_t nLadder;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdNewGameStrc
#ifndef D2_DEFINED_D2SCmdNewActStrc
#define D2_DEFINED_D2SCmdNewActStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewActStrc {
    uint8_t nPacketId;
    uint8_t nAct;
    int nMapSeed;
    short nArea;
    int nAutomap;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdNewActStrc
#ifndef D2_DEFINED_D2SCmdNewUnitStrc
#define D2_DEFINED_D2SCmdNewUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewUnitStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nClassId;
    uint16_t wX;
    uint16_t wY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdNewUnitStrc
#ifndef D2_DEFINED_D2SCmdRemoveUnitStrc
#define D2_DEFINED_D2SCmdRemoveUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdRemoveUnitStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdRemoveUnitStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeStrc
#define D2_DEFINED_D2SCmdUnitChangeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint8_t nHitClass;
    uint8_t nHpPercent;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeXYStrc
#define D2_DEFINED_D2SCmdUnitChangeXYStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeXYStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint16_t wX;
    uint16_t wY;
    uint8_t nHitClass;
    uint8_t nHpPercent;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeXYStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeIDStrc
#define D2_DEFINED_D2SCmdUnitChangeIDStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeIDStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint8_t bIsTargetable;
    uint32_t dwAnimMode;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeIDStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeXYPosStrc
#define D2_DEFINED_D2SCmdUnitChangeXYPosStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeXYPosStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint16_t wX;
    uint16_t wY;
    uint8_t nHitClass;
    uint16_t wX2;
    uint16_t wY2;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeXYPosStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeIDPosStrc
#define D2_DEFINED_D2SCmdUnitChangeIDPosStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeIDPosStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nMessageType;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint16_t wX;
    uint16_t wY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeIDPosStrc
#ifndef D2_DEFINED_D2SCmdUnitDoOverlayStrc
#define D2_DEFINED_D2SCmdUnitDoOverlayStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitDoOverlayStrc {
    D2SCmdUnitDoOverlayStrc() = default;
    D2SCmdUnitDoOverlayStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdUnitDoOverlayStrc(uint8_t nPacketId, uint8_t nUnitType, uint32_t dwUnitGUID, uint16_t wOverlayId) : nPacketId(nPacketId), nUnitType(nUnitType), dwUnitGUID(dwUnitGUID), wParam(wOverlayId) {}

    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wParam;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitDoOverlayStrc
#ifndef D2_DEFINED_D2SCmdWarpXYStrc
#define D2_DEFINED_D2SCmdWarpXYStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdWarpXYStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wX;
    uint16_t wY;
    uint8_t bWarpFade;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdWarpXYStrc
#ifndef D2_DEFINED_D2SCmdStatChangePlayerStrc
#define D2_DEFINED_D2SCmdStatChangePlayerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdStatChangePlayerStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint8_t nAttributeId;
    uint32_t dwValue;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdStatChangePlayerStrc
#ifndef D2_DEFINED_D2SCmdSetSkillStrc
#define D2_DEFINED_D2SCmdSetSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSkillStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nSkillSlot;
    uint16_t wSkillId;
    uint32_t dwSkillOwnerGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSetSkillStrc
#ifndef D2_DEFINED_D2SCmdPresetTalkEntryStrc
#define D2_DEFINED_D2SCmdPresetTalkEntryStrc
struct D2SCmdPresetTalkEntryStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint8_t bShow;
    uint8_t nColor; // Color/type byte for NPC chat message
    short nMessage;
};
#endif // D2_DEFINED_D2SCmdPresetTalkEntryStrc
#ifndef D2_DEFINED_D2SCmdPresetTalkStrc
#define D2_DEFINED_D2SCmdPresetTalkStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPresetTalkStrc {
    uint8_t nId;
    uint8_t eUnitType;
    int nUnitGUID;
    uint8_t nMessageCount;
    uint8_t field_0x7;
    D2SCmdPresetTalkEntryStrc aMessages[8];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPresetTalkStrc
#ifndef D2_DEFINED_D2SCmdInteractionEnableStrc
#define D2_DEFINED_D2SCmdInteractionEnableStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdInteractionEnableStrc {
    uint8_t nPacketId;
    uint8_t nUpdateType;
    int nUnitGUID;
    uint8_t nActionType;
    uint8_t szQuestBits[96];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdInteractionEnableStrc
#ifndef D2_DEFINED_D2SCmdGameQuestRecordStrc
#define D2_DEFINED_D2SCmdGameQuestRecordStrc
struct D2SCmdGameQuestRecordStrc {
    uint8_t nPacketId;
    uint8_t szQuestBits[96]; // game quest record, raw copy of pQuestControl->pQuestFlags
};
#endif // D2_DEFINED_D2SCmdGameQuestRecordStrc
#ifndef D2_DEFINED_D2SCmdTransactionResultsStrc
#define D2_DEFINED_D2SCmdTransactionResultsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdTransactionResultsStrc {
    uint8_t nPacketId;
    uint8_t nTradeType;
    uint8_t nResult;
    uint8_t field_0x3;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    int nUnitGUID;
    int nGold;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdTransactionResultsStrc
#ifndef D2_DEFINED_D2SCmdSetSpellIconStrc
#define D2_DEFINED_D2SCmdSetSpellIconStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSpellIconStrc {
    D2SCmdSetSpellIconStrc() = default;
    D2SCmdSetSpellIconStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdSetSpellIconStrc(uint8_t nPacketId, uint8_t nItemSlot, uint32_t nUnitGUID, uint16_t nSkillId) : nPacketId(nPacketId), nItemSlot(nItemSlot), nUnitGUID(nUnitGUID), nSkillId(nSkillId) {}

    uint8_t nPacketId;
    uint8_t nItemSlot; // 0xff when the unit GUID is used
    uint32_t nUnitGUID;
    uint16_t nSkillId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSetSpellIconStrc
#ifndef D2_DEFINED_D2SCmdItemSetFlagStrc
#define D2_DEFINED_D2SCmdItemSetFlagStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemSetFlagStrc {
    uint8_t nPacketId;
    uint32_t dwItemGUID;
    eD2ItemFlag eItemFlag;
    BOOL bSet;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdItemSetFlagStrc
#ifndef D2_DEFINED_D2SCmdDestroyHandItemStrc
#define D2_DEFINED_D2SCmdDestroyHandItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdDestroyHandItemStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdDestroyHandItemStrc
#ifndef D2_DEFINED_D2SCmdItemUpdateModifiersStrc
#define D2_DEFINED_D2SCmdItemUpdateModifiersStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemUpdateModifiersStrc {
    uint8_t nPacketId; // Packet identifier (0x47)
    uint8_t eUnitType; // Client-side unit type
    uint8_t nActionByte; // Incoming flag/opcode
    uint32_t nUnitGUID; // GUID of inventory owner
    uint8_t nReserved7; // Reserved/padding byte
    uint16_t wPad1; // Observed flags from packet stream
    uint8_t byPad2; // Trailing payload byte
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdItemUpdateModifiersStrc
#ifndef D2_DEFINED_D2SCmdItemUpdateRequirementsMetStrc
#define D2_DEFINED_D2SCmdItemUpdateRequirementsMetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdItemUpdateRequirementsMetStrc {
    uint8_t nPacketId;
    uint8_t eUnitType;
    uint8_t byActionByte; // Action byte set by sender (byActionByte param in Send_0x48)
    uint32_t nUnitGUID;
    uint8_t byPad0; // Zeroed padding byte
    uint16_t wPad1; // Zeroed padding word
    uint8_t byPad2; // Zeroed padding byte
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdItemUpdateRequirementsMetStrc
#ifndef D2_DEFINED_D2SCmdAddToMercenaryListStrc
#define D2_DEFINED_D2SCmdAddToMercenaryListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdAddToMercenaryListStrc {
    uint8_t nPacketId;
    short nNameStringID;
    int nSeed;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdAddToMercenaryListStrc
#ifndef D2_DEFINED_D2SCmdQuestDataStrc
#define D2_DEFINED_D2SCmdQuestDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdQuestDataStrc {
    uint8_t nPacketId; // 0x50
    uint16_t nMessageType; // 1/2/4/0xd/0x17 or quest id (Q36)
    uint16_t aPayload[6]; // word stores at +3,+5,+7; stone-order word loop from +3
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdQuestDataStrc
#ifndef D2_DEFINED_D2SCmdNewObjectStrc
#define D2_DEFINED_D2SCmdNewObjectStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewObjectStrc {
    uint8_t nPacketId;
    uint8_t nObjectType;
    uint32_t dwObjectGUID;
    uint16_t wClassId;
    uint16_t wX;
    uint16_t wY;
    uint8_t nState;
    uint8_t nInteraction;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdNewObjectStrc
#ifndef D2_DEFINED_D2SCmdChangeMonsterUnitStrc
#define D2_DEFINED_D2SCmdChangeMonsterUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdChangeMonsterUnitStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint8_t nUnitType;
    uint16_t wNameSeed;
    uint16_t wUMods01;
    uint16_t wUMod2;
    uint16_t wIsChampion;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdChangeMonsterUnitStrc
#ifndef D2_DEFINED_D2SCmdNewClientStrc
#define D2_DEFINED_D2SCmdNewClientStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdNewClientStrc {
    uint8_t nPacketId;
    short nPacketLength;
    int nPlayerGUID;
    uint8_t nCharType;
    char szPlayerName[16];
    short nPlayerLevel;
    uint16_t nPartyId;
    short nUnused;
    short bInParty;
    short nGuildFlags;
    char szGuildTag[256];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdNewClientStrc
#ifndef D2_DEFINED_D2SCmdRemoveClientStrc
#define D2_DEFINED_D2SCmdRemoveClientStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdRemoveClientStrc {
    uint8_t nPacketId;
    uint32_t dwPlayerGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdRemoveClientStrc
#ifndef D2_DEFINED_D2SCmdPortalFlagsStrc
#define D2_DEFINED_D2SCmdPortalFlagsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPortalFlagsStrc {
    uint8_t nPacketId;
    uint32_t dwFlags;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPortalFlagsStrc
#ifndef D2_DEFINED_D2SCmdInteractionStopStrc
#define D2_DEFINED_D2SCmdInteractionStopStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdInteractionStopStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nUnused;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdInteractionStopStrc
#ifndef D2_DEFINED_D2SCmdScoreUpdateStrc
#define D2_DEFINED_D2SCmdScoreUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdScoreUpdateStrc {
    uint8_t nPacketId;
    uint32_t dwUnitGUID;
    uint16_t wKillCount;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdScoreUpdateStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterXYNoPathStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterXYNoPathStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterXYNoPathStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nState;
    uint16_t wX;
    uint16_t wY;
    uint8_t nModeParam;
    uint8_t nHitClass;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeMonsterXYNoPathStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterXYPositionStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterXYPositionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterXYPositionStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nAction;
    uint16_t wX;
    uint16_t wY;
    uint8_t nModeParam;
    uint8_t nHitClass;
    uint16_t wX2;
    uint16_t wY2;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeMonsterXYPositionStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterIDPositionStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterIDPositionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterIDPositionStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint8_t nAttackType;
    uint8_t nTargetUnitType;
    uint32_t dwTargetGUID;
    uint8_t nModeParam;
    uint16_t wX;
    uint16_t wY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeMonsterIDPositionStrc
#ifndef D2_DEFINED_D2SCmdUnitChangeMonsterNeutralStrc
#define D2_DEFINED_D2SCmdUnitChangeMonsterNeutralStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitChangeMonsterNeutralStrc {
    uint8_t nPacketId;
    uint32_t dwMonsterGUID;
    uint16_t wX;
    uint16_t wY;
    uint8_t nHpPercent128;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitChangeMonsterNeutralStrc
#ifndef D2_DEFINED_D2SCmdCreateMissileStrc
#define D2_DEFINED_D2SCmdCreateMissileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdCreateMissileStrc {
    uint8_t nPacketId;
    int nUnused;
    short nMissileClassId;
    int nMissileX;
    int nMissileY;
    int nTargetX;
    int nTargetY;
    short nCurrentFrame;
    uint8_t nOwnerType;
    int nOwnerGUID;
    uint8_t nSkillLevel;
    uint8_t nPierceIdxValue;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdCreateMissileStrc
#ifndef D2_DEFINED_D2SCmdSynchDeadBodyStrc
#define D2_DEFINED_D2SCmdSynchDeadBodyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSynchDeadBodyStrc {
    uint8_t nPacketId;
    uint8_t bAssign;
    uint32_t dwPlayerGUID;
    uint32_t dwCorpseGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSynchDeadBodyStrc
#ifndef D2_DEFINED_D2SCmdChatEndStrc
#define D2_DEFINED_D2SCmdChatEndStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdChatEndStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t nUnitGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdChatEndStrc
#ifndef D2_DEFINED_D2SCmdTradeGoldStrc
#define D2_DEFINED_D2SCmdTradeGoldStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdTradeGoldStrc {
    uint8_t nPacketId;
    uint8_t nTradeId;
    uint32_t dwGold;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdTradeGoldStrc
#ifndef D2_DEFINED_D2SCmdUpdatePetStrc
#define D2_DEFINED_D2SCmdUpdatePetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUpdatePetStrc {
    uint8_t nPacketId;
    uint8_t nAction;
    uint8_t nPetType;
    short wClassId;
    int nPlayerGUID;
    int nSummonGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUpdatePetStrc
#ifndef D2_DEFINED_D2SCmdSyncHotkeysStrc
#define D2_DEFINED_D2SCmdSyncHotkeysStrc
struct D2SCmdSyncHotkeysStrc {
    D2SCmdSyncHotkeysStrc() = default;
    D2SCmdSyncHotkeysStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdSyncHotkeysStrc(uint8_t nPacketId, uint8_t nHotkeySlot, uint16_t wSkillId, uint32_t dwHotkeyArg) : nPacketId(nPacketId), nHotkeySlot(nHotkeySlot), wSkillId(wSkillId), dwHotkeyArg(dwHotkeyArg) {}

    uint8_t nPacketId; // 0x7B
    uint8_t nHotkeySlot;
    uint16_t wSkillId; // skill id in the low 12 bits, 0x8000 = left-hand skill
    uint32_t dwHotkeyArg;
};
#endif // D2_DEFINED_D2SCmdSyncHotkeysStrc
#ifndef D2_DEFINED_D2SCmdSetItemBrokenStrc
#define D2_DEFINED_D2SCmdSetItemBrokenStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetItemBrokenStrc {
    uint8_t nPacketId;
    uint8_t nOwnerUnitType;
    uint32_t dwOwnerGUID;
    uint32_t dwItemGUID;
    uint32_t dwItemState; // 0x100 broke, 0x200 repaired
    uint32_t dwBrokenFlag;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSetItemBrokenStrc
#ifndef D2_DEFINED_D2SCmdLoadMonsterCofsStrc
#define D2_DEFINED_D2SCmdLoadMonsterCofsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdLoadMonsterCofsStrc {
    uint8_t nPacketId;
    uint32_t dwUnused;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdLoadMonsterCofsStrc
#ifndef D2_DEFINED_D2SCmdUpdatePetParamsStrc
#define D2_DEFINED_D2SCmdUpdatePetParamsStrc
struct D2SCmdUpdatePetParamsStrc {
    uint8_t nPacketId;
    uint8_t nSkillId;
    short nRosterType;
    int nOwnerGUID;
    int nMercGUID;
    int nSeed2;
    int nInitSeed;
};
#endif // D2_DEFINED_D2SCmdUpdatePetParamsStrc
#ifndef D2_DEFINED_D2SCmdLinkTownPortalStrc
#define D2_DEFINED_D2SCmdLinkTownPortalStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdLinkTownPortalStrc {
    uint8_t nPacketId; // Packet opcode (always 0x82)
    uint32_t nOwnerGUID; // GUID of the roster entry/player
    char szOwnerName[16]; // Null-terminated owner display name
    uint32_t nSourceObjectGUID; // GUID of the portal or object being updated
    uint32_t nPortalDestinationGUID; // GUID of the portal destination/level object
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdLinkTownPortalStrc
#ifndef D2_DEFINED_D2SCmdPlayerButtonStrc
#define D2_DEFINED_D2SCmdPlayerButtonStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdPlayerButtonStrc {
    uint8_t nPacketId; // Packet opcode (0x8B)
    uint32_t nUnitGUID; // GUID of the roster unit whose party flag changed
    uint8_t bInParty; // Nonzero when unit is in player's party
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdPlayerButtonStrc
#ifndef D2_DEFINED_D2SCmdLinkDeadBodyStrc
#define D2_DEFINED_D2SCmdLinkDeadBodyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdLinkDeadBodyStrc {
    uint8_t nPacketId;
    bool nAssign;
    int nOwnerGUID;
    int nCorpseGUID;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdLinkDeadBodyStrc
#ifndef D2_DEFINED_D2SCmdWelcomeBackStrc
#define D2_DEFINED_D2SCmdWelcomeBackStrc
struct D2SCmdWelcomeBackStrc {
    uint8_t nPacketId;
    uint8_t nAct;
    uint16_t nNpcID[12];
};
#endif // D2_DEFINED_D2SCmdWelcomeBackStrc
#ifndef D2_DEFINED_D2SCmdSetSpawnerMonsterStrc
#define D2_DEFINED_D2SCmdSetSpawnerMonsterStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSpawnerMonsterStrc {
    uint8_t nPacketId;
    uint32_t nUnitGUID;
    uint16_t wValue;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdSetSpawnerMonsterStrc
#ifndef D2_DEFINED_D2SCmdDeadHirelingStrc
#define D2_DEFINED_D2SCmdDeadHirelingStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdDeadHirelingStrc {
    uint8_t nPacketId;
    uint16_t wMercNameId;
    uint32_t dwReviveCost;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdDeadHirelingStrc
#ifndef D2_DEFINED_D2SCmdProgressiveSkillStrc
#define D2_DEFINED_D2SCmdProgressiveSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdProgressiveSkillStrc {
    uint8_t nPacketId;
    uint8_t nProgressParam;
    uint16_t wSkillId;
    uint16_t wSkillLevel;
    uint8_t nCasterType;
    uint32_t dwCasterGUID;
    uint8_t nTargetType;
    uint32_t dwTargetGUID;
    uint32_t dwTargetX;
    uint32_t dwTargetY;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdProgressiveSkillStrc
#ifndef D2_DEFINED_D2SCmdForceStopSkillStrc
#define D2_DEFINED_D2SCmdForceStopSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdForceStopSkillStrc {
    D2SCmdForceStopSkillStrc() = default;
    D2SCmdForceStopSkillStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SCmdForceStopSkillStrc(uint8_t nPacketId, uint8_t nUnitType, uint32_t dwUnitGUID, uint16_t wSkillId) : nPacketId(nPacketId), nUnitType(nUnitType), dwUnitGUID(dwUnitGUID), wSkillId(wSkillId) {}

    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint16_t wSkillId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdForceStopSkillStrc
#ifndef D2_DEFINED_D2SCmdUnitStateOnExStrc
#define D2_DEFINED_D2SCmdUnitStateOnExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateOnExStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nStateId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitStateOnExStrc
#ifndef D2_DEFINED_D2SCmdUnitStateOnValExStrc
#define D2_DEFINED_D2SCmdUnitStateOnValExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateOnValExStrc {
    uint8_t nPacketId; // 0xA8
    uint8_t nUnitType;
    int32_t nUnitGUID;
    uint8_t nPacketSize;
    uint8_t nStateId;
    uint8_t aBitStream[244];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitStateOnValExStrc
#ifndef D2_DEFINED_D2SCmdUnitStateOffExStrc
#define D2_DEFINED_D2SCmdUnitStateOffExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateOffExStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nStateId;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitStateOffExStrc
#ifndef D2_DEFINED_D2SCmdUnitStateAllExStrc
#define D2_DEFINED_D2SCmdUnitStateAllExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdUnitStateAllExStrc {
    uint8_t nPacketId; // 0xAA
    uint8_t nUnitType;
    int32_t nUnitGUID;
    uint8_t nPacketSize;
    uint8_t aBitStream[244];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdUnitStateAllExStrc
#ifndef D2_DEFINED_D2SCmdHealthUpdateStrc
#define D2_DEFINED_D2SCmdHealthUpdateStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdHealthUpdateStrc {
    uint8_t nPacketId;
    uint8_t nUnitType;
    uint32_t dwUnitGUID;
    uint8_t nHpPercent128;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdHealthUpdateStrc
#ifndef D2_DEFINED_D2SCmdWardenDataStrc
#define D2_DEFINED_D2SCmdWardenDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdWardenDataStrc {
    uint8_t nPacketId; // 0xAE
    uint16_t nDataSize; // word SI
    uint8_t aData[509];
}; D2_PACKED_END
#endif // D2_DEFINED_D2SCmdWardenDataStrc
#ifndef D2_DEFINED_D2HireablesListStrc
#define D2_DEFINED_D2HireablesListStrc
struct D2HireablesListStrc {
    struct DC6 * pIcon;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
};
#endif // D2_DEFINED_D2HireablesListStrc
#ifndef D2_DEFINED_D2HirelingHireData
#define D2_DEFINED_D2HirelingHireData
D2_PACKED_BEGIN struct __attribute__((packed)) D2HirelingHireData {
    int32_t nId;
    int32_t nLevel;
    int32_t nHp;
    int32_t nStrength;
    int32_t nDexterity;
    int32_t nCost;
    int32_t nExperience;
    int32_t nDefense;
    int32_t nMinDamage;
    int32_t nMaxDamage;
    int32_t nShare;
    int32_t nResists;
    int32_t nHireDescription;
    int32_t field13_0x34;
    int16_t field14_0x38;
}; D2_PACKED_END
#endif // D2_DEFINED_D2HirelingHireData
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
#ifndef D2_DEFINED_D2InventoryScreenCoordinates
#define D2_DEFINED_D2InventoryScreenCoordinates
struct D2InventoryScreenCoordinates {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
};
#endif // D2_DEFINED_D2InventoryScreenCoordinates
#ifndef D2_DEFINED_D2ItemRatioTxt
#define D2_DEFINED_D2ItemRatioTxt
struct D2ItemRatioTxt {
    int Unique; // binfields FIELDTYPE_INT
    int UniqueDivisor; // binfields FIELDTYPE_INT
    int UniqueMin; // binfields FIELDTYPE_INT
    int Rare; // binfields FIELDTYPE_INT
    int RareDivisor; // binfields FIELDTYPE_INT
    int RareMin; // binfields FIELDTYPE_INT
    int Set; // binfields FIELDTYPE_INT
    int SetDivisor; // binfields FIELDTYPE_INT
    int SetMin; // binfields FIELDTYPE_INT
    int Magic; // binfields FIELDTYPE_INT
    int MagicDivisor; // binfields FIELDTYPE_INT
    int MagicMin; // binfields FIELDTYPE_INT
    int HiQuality; // binfields FIELDTYPE_INT
    int HiQualityDivisor; // binfields FIELDTYPE_INT
    int Normal; // binfields FIELDTYPE_INT
    int NormalDivisor; // binfields FIELDTYPE_INT
    short Version; // binfields FIELDTYPE_SHORT
    char Uber; // binfields FIELDTYPE_CHAR
    char Class_Specific; // binfields FIELDTYPE_CHAR
};
#endif // D2_DEFINED_D2ItemRatioTxt
#ifndef D2_DEFINED_D2ItemsEventMethodStrc
#define D2_DEFINED_D2ItemsEventMethodStrc
struct D2ItemsEventMethodStrc {
    int (__fastcall *pfnMethod)(int32_t, int32_t, uint32_t, void *);
    int nArgCount; // Number of stack args to pop before call (0=none, 1=one, 2=two, 3=three+return)
};
#endif // D2_DEFINED_D2ItemsEventMethodStrc
#ifndef D2_DEFINED_D2ItemSpellStrc
#define D2_DEFINED_D2ItemSpellStrc
struct D2ItemSpellStrc {
    BOOL (__fastcall *pSpellInit)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2UnitStrc *, int, int, eD2Skills);
    BOOL (__fastcall *pSpellDestroy)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2UnitStrc *, int, int, eD2Skills);
};
#endif // D2_DEFINED_D2ItemSpellStrc
#ifndef D2_DEFINED_D2ItemsTableStrc
#define D2_DEFINED_D2ItemsTableStrc
struct D2ItemsTableStrc {
    int nSize;
    struct D2ItemsTxt * pItems;
    struct D2ItemsTxt * pWeapons;
    int nWeaponsSize;
    struct D2ItemsTxt * pArmor;
    int nArmorSize;
    struct D2ItemsTxt * pMisc;
    int nMiscSize;
};
#endif // D2_DEFINED_D2ItemsTableStrc
#ifndef D2_DEFINED_D2ItemTypeDefaultSlotStrc
#define D2_DEFINED_D2ItemTypeDefaultSlotStrc
struct D2ItemTypeDefaultSlotStrc {
    int nItemTypeEquiv;
    char szItemCode[4];
};
#endif // D2_DEFINED_D2ItemTypeDefaultSlotStrc
#ifndef D2_DEFINED_D2ItemWeaponClassCodeStrc
#define D2_DEFINED_D2ItemWeaponClassCodeStrc
struct D2ItemWeaponClassCodeStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t dwCode; // ItemsTxt wclass code, e.g. 'bow ', '1hs '
    uint32_t nWeaponClass; // value GetWeaponAnimClass returns for that code
};
#endif // D2_DEFINED_D2ItemWeaponClassCodeStrc
#ifndef D2_DEFINED_D2KeyBindStrc
#define D2_DEFINED_D2KeyBindStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2KeyBindStrc {
    int32_t nCmdIndex;
    uint16_t wKeyCode; // VK code of bound key; 0xFFFF = unbound
    int32_t nSlot;
}; D2_PACKED_END
#endif // D2_DEFINED_D2KeyBindStrc
#ifndef D2_DEFINED_D2LightMapCellStrc
#define D2_DEFINED_D2LightMapCellStrc
struct D2LightMapCellStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int nCollisionGrid; // Collision flags: 1 = blocks player/missile
    uint8_t nCellIntensity; // Light intensity 0-255
    uint8_t nRed; // Red channel 0-255
    uint8_t nGreen; // Green channel 0-255
    uint8_t nBlue; // Blue channel 0-255
};
#endif // D2_DEFINED_D2LightMapCellStrc
#ifndef D2_DEFINED_D2LightMapStrc
#define D2_DEFINED_D2LightMapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2LightMapStrc {
    eD2UnitType eUnitType;
    DWORD nUnitGUID;
    uint8_t bServerSideUnit;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    int nLightType;
    int nGridX; // Unit X position in light cell coords: (GetPrecisionX >> 0xD) + 4
    int nGridY; // Unit Y position in light cell coords: (GetPrecisionY >> 0xD) + 4
    int nRadiusX;
    int nRadiusY;
    int bFading; // Set to 1 by ValidateAndReset; light fades out and is freed when radius reaches 0
    uint8_t nGamma;
    uint8_t nRed;
    uint8_t nGreen;
    uint8_t nBlue;
    struct D2LightMapStrc * pPrev;
    int bPixelMapReady; // 0=pixel map needs rebuild (collision occlusion); 1=pixel map cached and ready
    int * pPixelMap;
}; D2_PACKED_END
#endif // D2_DEFINED_D2LightMapStrc
#ifndef D2_DEFINED_D2ListBoxItemStrc
#define D2_DEFINED_D2ListBoxItemStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ListBoxItemStrc {
    uint16_t wszText[6][1024]; // 6 columns of 0x400 WCHAR. strncpy(row, src, 0x3ff) then a NUL word at index 0x3ff (LISTBOX_AddItem).
    uint16_t field_0x3000; // not observed in any access
    uint32_t dwItemData;
    uint32_t dwValue;
    uint32_t dwAuxData;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ListBoxItemStrc
#ifndef D2_DEFINED_D2MercBaseStrc
#define D2_DEFINED_D2MercBaseStrc
struct D2MercBaseStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint32_t nBaseAttackRating;
    uint32_t nBaseDefense;
};
#endif // D2_DEFINED_D2MercBaseStrc
#ifndef D2_DEFINED_D2MercDifficultyStrc
#define D2_DEFINED_D2MercDifficultyStrc
struct D2MercDifficultyStrc {
    int nExpModifier;
    int nArmorModifier;
    int nDamageModifier;
    int nResistMult;
    int nHealthMult;
    int nLifeModifier;
    int nDamageFinalMult;
};
#endif // D2_DEFINED_D2MercDifficultyStrc
#ifndef D2_DEFINED_D2MercQuaternaryStrc
#define D2_DEFINED_D2MercQuaternaryStrc
struct D2MercQuaternaryStrc {
    uint32_t nState;
    int nDefenseFlag;
    uint32_t nDamageBonus;
    uint32_t nArmorBonus;
    int nHealthBonus;
    int nDefenseBonus;
};
#endif // D2_DEFINED_D2MercQuaternaryStrc
#ifndef D2_DEFINED_D2MercQuinaryStrc
#define D2_DEFINED_D2MercQuinaryStrc
struct D2MercQuinaryStrc {
    uint32_t nAbility;
    int nHealthBonus;
    int nArmorBonus;
    uint32_t nSecondary;
    int field_10;
};
#endif // D2_DEFINED_D2MercQuinaryStrc
#ifndef D2_DEFINED_D2MercSecondaryStrc
#define D2_DEFINED_D2MercSecondaryStrc
struct D2MercSecondaryStrc {
    uint32_t nDamage;
    uint32_t nArmor;
    int nDefenseBonus;
    int nArmorBonus;
};
#endif // D2_DEFINED_D2MercSecondaryStrc
#ifndef D2_DEFINED_D2MercTertiaryStrc
#define D2_DEFINED_D2MercTertiaryStrc
struct D2MercTertiaryStrc {
    uint32_t nArmor;
    uint32_t nDefense;
    int nDefenseBonus;
    int nArmorBonus;
};
#endif // D2_DEFINED_D2MercTertiaryStrc
#ifndef D2_DEFINED_D2MercWeaponAnimMapStrc
#define D2_DEFINED_D2MercWeaponAnimMapStrc
struct D2MercWeaponAnimMapStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    int32_t nAnimIndex;
    int32_t nWeaponClass;
};
#endif // D2_DEFINED_D2MercWeaponAnimMapStrc
#ifndef D2_DEFINED_D2Missile031SpreadStrc
#define D2_DEFINED_D2Missile031SpreadStrc
struct D2Missile031SpreadStrc {
    int nOffsetX;
    int nOffsetY;
    int nDirection; // read as a byte
};
#endif // D2_DEFINED_D2Missile031SpreadStrc
#ifndef D2_DEFINED_D2Missile032SpreadStrc
#define D2_DEFINED_D2Missile032SpreadStrc
struct D2Missile032SpreadStrc {
    int nFrameThreshold;
    int nModulus; // idiv divisor
    int nTargetX;
};
#endif // D2_DEFINED_D2Missile032SpreadStrc
#ifndef D2_DEFINED_D2Missile036SpreadStrc
#define D2_DEFINED_D2Missile036SpreadStrc
struct D2Missile036SpreadStrc {
    int nFrameThreshold;
    int nSparkInterval; // spawn an Explodingarrowexp spark when frame % nSparkInterval == 0
    int nRockInterval; // spawn a Durieldeathrock when frame % nRockInterval == 0
};
#endif // D2_DEFINED_D2Missile036SpreadStrc
#ifndef D2_DEFINED_D2MissileSrvDoFuncData
#define D2_DEFINED_D2MissileSrvDoFuncData
struct D2MissileSrvDoFuncData {
    int (__fastcall *pFunction)(struct D2UnitStrc *, void *);
    int nFlags;
};
#endif // D2_DEFINED_D2MissileSrvDoFuncData
#ifndef D2_DEFINED_D2MonModeTxt
#define D2_DEFINED_D2MonModeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonModeTxt {
    char name[32];
    char token[4];
    uint8_t DT_Dir;
    uint8_t NU_Dir;
    uint8_t WL_Dir;
    uint8_t GH_Dir;
    uint8_t A1_Dir;
    uint8_t A2_Dir;
    uint8_t BL_Dir;
    uint8_t SC_Dir;
    uint8_t S1_Dir;
    uint8_t S2_Dir;
    uint8_t S3_Dir;
    uint8_t S4_Dir;
    uint8_t DD_Dir;
    uint8_t KB_Dir;
    uint8_t SQ_Dir;
    uint8_t RN_Dir;
}; D2_PACKED_END
#endif // D2_DEFINED_D2MonModeTxt
#ifndef D2_DEFINED_D2MonMsgAnimModeStrc
#define D2_DEFINED_D2MonMsgAnimModeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonMsgAnimModeStrc {
    eD2MonsterAnimMode eMode; // Mode MonsterMessage sets for this message id; 0x10 = none (sIsModeMoveFlagSet rejects >= 0x10)
    int bCheckMoveFlag; // Nonzero: test the MonStats2 per-mode move flag
}; D2_PACKED_END
#endif // D2_DEFINED_D2MonMsgAnimModeStrc
#ifndef D2_DEFINED_D2MonStats2Txt
#define D2_DEFINED_D2MonStats2Txt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonStats2Txt {
    short Id;
    uint8_t field_0x2;
    uint8_t field_0x3;
    union {
        struct {
            uint8_t noGfxHitTest : 1;
            uint8_t noMap : 1;
            uint8_t noOvly : 1;
            uint8_t isSel : 1;
            uint8_t alSel : 1;
            uint8_t noSel : 1;
            uint8_t shiftSel : 1;
            uint8_t corpseSel : 1;
            uint8_t revive : 1;
            uint8_t isAtt : 1;
            uint8_t isSmall : 1; // Do not name small, this wont compile
            uint8_t large : 1;
            uint8_t soft : 1;
            uint8_t critter : 1;
            uint8_t shadow : 1;
            uint8_t noUniqueShift : 1;
            uint8_t compositeDeath : 1;
            uint8_t inert : 1;
            uint8_t objCol : 1;
            uint8_t deadCol : 1;
            uint8_t unflatDead : 1;
            uint8_t : 3;  // unused
        };
        uint8_t aFlagBytes[3]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x7;
    char SizeX;
    char SizeY;
    char spawnCol;
    char Height;
    uint8_t overlayHeight;
    uint8_t pixHeight;
    uint8_t MeleeRng;
    uint8_t field_0xf;
    int BaseW;
    char HitClass;
    uint8_t aComponents[16]; // HDv,TRv,LGv,Rav,Lav,RHv,LHv,SHv,S1v,S2v,S3v,S4v,S5v,S6v,S7v,S8v
    uint8_t byTotalFrames; // total frame count across component groups (written by MONSTERTBLS_ParseMonSeqField on final seq slot, clamped <=0xfe)
    uint8_t aCompCodes[192]; // component code table: 16 seq slots x 12 bytes (3 dwords each); resolved class ids from comp code names, MONSTERTBLS_ParseMonSeqField
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t HD[2]; // flag bit: byte 0xe8 mask 0x1
    uint8_t field_0xea;
    uint8_t field_0xeb;
    uint8_t TotalPieces;
    uint8_t field_0xed;
    uint8_t field_0xee;
    uint8_t field_0xef;
    uint8_t mDT[2]; // flag bit: byte 0xf0 mask 0x1
    uint8_t field_0xf2;
    uint8_t field_0xf3;
    uint8_t byDirDT[16]; // dDT - NumDirections for Dead mode
    uint8_t A1mv[2]; // flag bit: byte 0x104 mask 0x10
    uint8_t field_0x106;
    uint8_t field_0x107;
    uint8_t byInfernoLen; // InfernoLen - number of inferno (channeled) sub-anims
    uint8_t byInfernoAnim; // InfernoAnim - inferno animation rate
    uint8_t byInfernoRollback; // InfernoRollback - inferno rollback frame
    char byResurrectMode; // ResurrectMode - mode code resurrected monster plays in (FIELDTYPE_CODE_CHAR via pTxtMonModeLink)
    uint16_t wResurrectSkill; // ResurrectSkill — skill used when resurrecting
    short nHtTop; // htTop — hit-test box top
    short nHtLeft; // htLeft — hit-test box left
    short nHtWidth; // htWidth — hit-test box width
    short nHtHeight; // htHeight — hit-test box height
    uint8_t field_0x116;
    uint8_t field_0x117;
    int nAutomapCel; // automapCel — cel to display on automap for this monster
    uint8_t byLocalBlood; // localBlood — local blood type (0=none, 1=small, 2=large)
    uint8_t byBleed; // bleed — blood count multiplier
    uint8_t byLight; // light — light radius
    uint8_t byLgtR; // light red component (AllocLightMap R param)
    uint8_t byLgtG; // light green component (AllocLightMap G param)
    uint8_t byLgtB; // light blue component (AllocLightMap B param)
    uint8_t byUtrans[3]; // Utrans — unique colour transform (normal difficulty)
    uint8_t field_0x125;
    uint8_t field_0x126;
    uint8_t field_0x127;
    int nHeart; // Heart — body part item code (4-char raw)
    int nBodyPart; // BodyPart — body part item code (4-char raw)
    uint8_t byRestore; // restore - whether monster respawns
    uint8_t field_0x131;
    uint8_t field_0x132;
    uint8_t field_0x133;
}; D2_PACKED_END
#endif // D2_DEFINED_D2MonStats2Txt
#ifndef D2_DEFINED_D2MonStatsInitStrc
#define D2_DEFINED_D2MonStatsInitStrc
struct D2MonStatsInitStrc {
    int nMinHP;
    int nMaxHP;
    int nAC;
    int nTH; // to-hit, rewritten by each attack group (flags 0x8/0x10/0x20)
    int nExp;
    int nA1MinD;
    int nA1MaxD;
    int nA2MinD;
    int nA2MaxD;
    int nS1MinD;
    int nS1MaxD;
    int nElMinD;
    int nElMaxD;
    int nElDur;
};
#endif // D2_DEFINED_D2MonStatsInitStrc
#ifndef D2_DEFINED_D2MonsterAnimModeFlagsStrc
#define D2_DEFINED_D2MonsterAnimModeFlagsStrc
struct D2MonsterAnimModeFlagsStrc {
    int nSequenceFlags;
    int nAltFlags;
    int bHasMonStats;
};
#endif // D2_DEFINED_D2MonsterAnimModeFlagsStrc
#ifndef D2_DEFINED_D2MonsterCofStatusEntryStrc
#define D2_DEFINED_D2MonsterCofStatusEntryStrc
struct D2MonsterCofStatusEntryStrc {
    int nModeLoadStatus[20]; // Load status per mode: 0=not loaded, 1=loaded
    int nModePrecacheStatus[20]; // Precache status per mode: 0=not started, 1=in progress
};
#endif // D2_DEFINED_D2MonsterCofStatusEntryStrc
#ifndef D2_DEFINED_D2MonsterEquipEntryStrc
#define D2_DEFINED_D2MonsterEquipEntryStrc
struct D2MonsterEquipEntryStrc {
    char szItemCode[4]; // space-padded item code
    int dwBodyLocAndFlag; // 0x101..0x10a, read with the code by EquipFromClassTable
};
#endif // D2_DEFINED_D2MonsterEquipEntryStrc
#ifndef D2_DEFINED_D2MonsterForEachStruct
#define D2_DEFINED_D2MonsterForEachStruct
struct D2MonsterForEachStruct {
    int value;
    struct D2UnitStrc * (__fastcall *pCallBack)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2MonsterAiParameterStruct *);
};
#endif // D2_DEFINED_D2MonsterForEachStruct
#ifndef D2_DEFINED_D2MonsterNameStrc
#define D2_DEFINED_D2MonsterNameStrc
struct D2MonsterNameStrc {
    uint16_t wszMonsterName[18];
};
#endif // D2_DEFINED_D2MonsterNameStrc
#ifndef D2_DEFINED_D2MonsterPalShiftSlotStrc
#define D2_DEFINED_D2MonsterPalShiftSlotStrc
struct D2MonsterPalShiftSlotStrc {
    int32_t nMonsterId;
    struct D2PalShiftEntryStrc * pPalShift;
};
#endif // D2_DEFINED_D2MonsterPalShiftSlotStrc
#ifndef D2_DEFINED_D2MonsterRegionStrc
#define D2_DEFINED_D2MonsterRegionStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonsterRegionStrc {
    uint8_t nAct; // Act number from LevelsTxt
    uint8_t pad_0x1[3];
    int nRoomsCount; // Number of rooms processed
    int nRoomsWithMonsters; // Rooms that had monsters spawned
    int nLevelRoomsCount; // Total populated rooms in level, -1 = unset
    uint8_t nCounter; // Number of valid entries in pMonData
    uint8_t nTotalRarity; // Sum of all monster rarities
    uint8_t nSpawnCount; // Number of spawnable monster types
    uint8_t pad_0x13;
    D2MonsterRegionFieldStrc pMonData[13]; // Monster type data for this level
    int nMonsterDensity; // Monster density from Levels.txt (capped at 10000)
    uint8_t nBossMin; // MonUMin from Levels.txt
    uint8_t nBossMax; // MonUMax from Levels.txt
    uint8_t nMonWander; // MonWndr from Levels.txt
    uint8_t pad_0x2BF;
    eD2LevelId eLevelId; // Level ID this region belongs to
    int nMonsterCounter; // Wandering monster counter (max 3)
    int dwUniqueCount; // Number of unique monsters spawned
    int dwMonSpawnCount; // Total monsters spawned in level
    int dwMonKillCount; // Monsters killed in level
    int nBehaviorType; // AI behavior variant, 0-3 random for lvl>=40, -1=unset
    uint8_t bQuest; // Quest flag from Levels.txt
    uint8_t field_0x2d9;
    uint8_t field_0x2da;
    uint8_t field_0x2db;
    int dwDungeonLevel; // MonLvl or MonLvlEx from Levels.txt
    int dwDungeonLevelEx; // Same as dwDungeonLevel (set twice)
}; D2_PACKED_END
#endif // D2_DEFINED_D2MonsterRegionStrc
#ifndef D2_DEFINED_D2MonsterUModHandlerRowStrc
#define D2_DEFINED_D2MonsterUModHandlerRowStrc
struct D2MonsterUModHandlerRowStrc {
    void (__fastcall *pfnModeStart)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // Mode start: run before a monster mode change other than GetHit (DispatchUModModeStart, index 0)
    void (__fastcall *pfnModeChange)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // Mode change: run after the mode's start handler (DispatchUModModeChange, index 1)
    void (__fastcall *pfnEvent)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // Scheduled monster timer event 7 (DispatchUModEvent, index 2)
    void (__fastcall *pfnAttackHit)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // The monster's own attack landed (DispatchUModOnAttack from DamageApplyDamageToUnit, index 3)
    void (__fastcall *pfnDamaged)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // The monster was hit (DispatchUModDamaged from GetHitCalculation, index 4)
    void (__fastcall *pfnMissile)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // The monster created a missile
};
#endif // D2_DEFINED_D2MonsterUModHandlerRowStrc
#ifndef D2_DEFINED_D2NET_CLIENT_D2GS_ServerToClient
#define D2_DEFINED_D2NET_CLIENT_D2GS_ServerToClient
struct D2NET_CLIENT_D2GS_ServerToClient {
    void (__fastcall *fpIncomingHandler)(char *);
    int32_t nExpectedSize;
    void (__fastcall *fpIncomingHandlerUnit)(struct D2UnitStrc *, char *);
};
#endif // D2_DEFINED_D2NET_CLIENT_D2GS_ServerToClient
#ifndef D2_DEFINED_D2NpcCashTabStrc
#define D2_DEFINED_D2NpcCashTabStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NpcCashTabStrc {
    uint16_t nTooltipStringId;
    int nTooltipX;
    int nTooltipY;
    int nDrawX;
    int nDrawY;
    int nHitBoxX1;
    int nHitBoxX2;
    int nHitBoxY1;
    int nHitBoxY2;
    int nBaseCelFrame;
    uint8_t nHitTestState;
    uint8_t bVisible;
}; D2_PACKED_END
#endif // D2_DEFINED_D2NpcCashTabStrc
#ifndef D2_DEFINED_D2NpcGreetingSoundsStrc
#define D2_DEFINED_D2NpcGreetingSoundsStrc
struct D2NpcGreetingSoundsStrc {
    int nGreetingSoundId; // <npc>_greeting_1 (Sounds.txt), the default pick.
    int nInactiveSoundId; // <npc>_greeting_inactive_1, picked 1 in 2 when nMode is 0.
    int nTimeOfDaySoundId; // <npc>_greeting_time_1; +0/+1/+2 by DrlgEnvGetCycleIndexFromAct.
    int nReturnSoundId; // <npc>_greeting_return, returned directly for nMode 2.
    int nLastSoundId;
    int nLastRecordingIdx;
};
#endif // D2_DEFINED_D2NpcGreetingSoundsStrc
#ifndef D2_DEFINED_D2NpcMenuOptions
#define D2_DEFINED_D2NpcMenuOptions
D2_PACKED_BEGIN struct __attribute__((packed)) D2NpcMenuOptions {
    int nNpcId;
    int nOptionsCount;
    short nOptionStringId[5];
    D2NpcMenuOptionFunc nOptionCallback[5];
    uint8_t bEnabled;
}; D2_PACKED_END
#endif // D2_DEFINED_D2NpcMenuOptions
#ifndef D2_DEFINED_D2NpcQuestCallbackEntry
#define D2_DEFINED_D2NpcQuestCallbackEntry
struct D2NpcQuestCallbackEntry {
    int32_t nNpcClassId; // compared with the selected NPC's class id
    int32_t nQuestId;
    int32_t nQuestFlag;
    int32_t bCheckState; // non-zero: test the quest state, else the flag path
    int (__stdcall *pfnCallback)();
};
#endif // D2_DEFINED_D2NpcQuestCallbackEntry
#ifndef D2_DEFINED_D2NpcShopButtonStrc
#define D2_DEFINED_D2NpcShopButtonStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NpcShopButtonStrc {
    int32_t nSelectedState; // 1=selected, 0=unselected
    int32_t nDrawCallback; // draw callback flag (1=active)
    uint16_t wStringId; // locale string ID for tooltip
    int32_t nActionType; // 1=clear,2=buy,3=sell,9=close
    uint16_t wCurrentSelection; // current selection state
    int32_t nIconId; // cursor icon ID for this action
}; D2_PACKED_END
#endif // D2_DEFINED_D2NpcShopButtonStrc
#ifndef D2_DEFINED_D2NPCSpeechStrc
#define D2_DEFINED_D2NPCSpeechStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2NPCSpeechStrc {
    int nNpcID;
    uint8_t nAct;
    struct D2SpeechBankStrc * pBank;
    int nCount;
    int nGossip;
    bool bSpoken;
    uint8_t bUpdated;
    bool bActPortal; // npc is a 'act portal'
    bool bNoIntro; // npc doesnt have an introduction
    uint8_t bGreeting;
}; D2_PACKED_END
#endif // D2_DEFINED_D2NPCSpeechStrc
#ifndef D2_DEFINED_D2ObjectRngShrines
#define D2_DEFINED_D2ObjectRngShrines
struct D2ObjectRngShrines {
    int32_t nShrinesCount[8];
    void * aShrinesRng[8];
};
#endif // D2_DEFINED_D2ObjectRngShrines
#ifndef D2_DEFINED_D2ObjectControlStrc
#define D2_DEFINED_D2ObjectControlStrc
#pragma pack(push, 1)
struct D2ObjectControlStrc {
    D2SeedStrc sSeed; // Object control seed
    D2ObjectRngShrines sShrinesRng; // Shrine RNG buckets by effect class
    struct D2ObjectRngStrc * aLevelsRng[1024]; // Per-level object RNG pointers indexed by level id (index 0 reserved)
    short aObjectTypeCount[100]; // Count of spawned objects per object class bucket
    struct D2ObjectControlSub0x1110 * pSub0x1110; // Waypoint activation history list head
};
#pragma pack(pop)
#endif // D2_DEFINED_D2ObjectControlStrc
#ifndef D2_DEFINED_D2ObjectPopulateEntryStrc
#define D2_DEFINED_D2ObjectPopulateEntryStrc
struct D2ObjectPopulateEntryStrc {
    int32_t nEnabled; // Non-zero = this populate type is available; sRollAndDispatchPopulateFunc tests it before calling pfnPopulate
    int32_t (__fastcall *pfnPopulate)(::SGAMEDATA *, struct D2RoomStrc *, struct D2DrlgRoomCoordsStrc *); // Room-populate handler, called with &sRoomCoords
};
#endif // D2_DEFINED_D2ObjectPopulateEntryStrc
#ifndef D2_DEFINED_D2PalShiftEntryStrc
#define D2_DEFINED_D2PalShiftEntryStrc
struct D2PalShiftEntryStrc {
    int32_t nMonsterId;
    uint8_t aPalShifts[4096];
    struct D2PalShiftEntryStrc * pNext;
};
#endif // D2_DEFINED_D2PalShiftEntryStrc
#ifndef D2_DEFINED_D2ParticleOffset3DVectorStrc
#define D2_DEFINED_D2ParticleOffset3DVectorStrc
struct D2ParticleOffset3DVectorStrc {
    int nOffsetX;
    int nOffsetY;
    int nOffsetZ;
};
#endif // D2_DEFINED_D2ParticleOffset3DVectorStrc
#ifndef D2_DEFINED_D2ParticleStrc
#define D2_DEFINED_D2ParticleStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ParticleStrc {
    int nFlags;
    int nPosX;
    int nPosY;
    int nPosZ;
    D2ParticleOffset3DVectorStrc pOffsets[3];
    int32_t nX;
    int32_t nY;
    int nScreenOffsetZ; // Screen Z offset; negated nPosZ>>0xb, also used as sprite Y offset
    int nDurationFrames; // Frame countdown; decremented each tick, set via PARTICLE_SetBounce
    int nZAnimScale; // Z animation divisor; scales arc height (multiplied by delta Z)
    int nBounceCount; // Bounce counter; minimum 1, decremented per bounce
}; D2_PACKED_END
#endif // D2_DEFINED_D2ParticleStrc
#ifndef D2_DEFINED_D2PlayerListStrc
#define D2_DEFINED_D2PlayerListStrc
struct D2PlayerListStrc {
    struct D2PlayerListSubStrc * pEntry;
};
#endif // D2_DEFINED_D2PlayerListStrc
#ifndef D2_DEFINED_D2PlayerListSubStrc
#define D2_DEFINED_D2PlayerListSubStrc
struct D2PlayerListSubStrc {
    int32_t nRosterGUID;
    int32_t nFlags;
    struct D2PlayerListSubStrc * pNext;
};
#endif // D2_DEFINED_D2PlayerListSubStrc
#ifndef D2_DEFINED_D2PlayerModeAttribsStrc
#define D2_DEFINED_D2PlayerModeAttribsStrc
struct D2PlayerModeAttribsStrc {
    int nStepMode; // 0 = no movement; 1 = step the path + play footstep sound (Walk/Run/TownWalk/KnockBack); 2 = skill/action mode: step the path only while GetFlags bit0 is set, then re-issue the current skill
    int nFrameAdvanceMode; // 0 = advance every frame (loop); 1 = advance only while not at end of frame cycle; 2 = at end of cycle set nGfxCurrentFrame = nFrameCount - 0x100 and halt (nAnimSpeed = 0); 3 = clamp nGfxCurrentFrame to 0x100 and halt
    int nCompleteMode; // When the mode is considered finished: 0 = never (Death/Neutral/Dead); 1 = when the path step reports done; 2 or 3 = when IsAtEndOfFrameCycle reports done
};
#endif // D2_DEFINED_D2PlayerModeAttribsStrc
#ifndef D2_DEFINED_D2PlayerModeFnPairStrc
#define D2_DEFINED_D2PlayerModeFnPairStrc
struct D2PlayerModeFnPairStrc {
    void (__fastcall *pfnMoveToLocation)(::SGAMEDATA *, struct D2UnitStrc *, DWORD, int32_t, int32_t); // Called by PlrModesMoveToLocation as gaPlayerModeMoveFuncs[n*2]: RET 0xc, three stack arguments
    void (__fastcall *pfnStartMode)(::SGAMEDATA *, struct D2UnitStrc *, DWORD, struct D2UnitStrc *); // Called by StartModeID as gaPlayerModeMoveFuncs[n*2+1]: RET 8, two stack arguments
};
#endif // D2_DEFINED_D2PlayerModeFnPairStrc
#ifndef D2_DEFINED_D2PlayerModeNetMsgStrc
#define D2_DEFINED_D2PlayerModeNetMsgStrc
struct D2PlayerModeNetMsgStrc {
    void (__fastcall *pfnSend)(::SGAMEDATA *, struct D2UnitStrc *, struct D2ClientStrc *, int32_t); // Handler that sends the net message for this player animation mode
    int32_t nMoveModeByte; // Mode byte sent in packet 0x0F PlayerMove (read as a byte by SendPlayerMoveOrObject / SendPlayerMove / SendPlayerStop)
    int32_t nObjModeByte; // Mode byte sent in packet 0x10 CharToObj; equals nMoveModeByte except for the move/stop modes, where it is one higher
};
#endif // D2_DEFINED_D2PlayerModeNetMsgStrc
#ifndef D2_DEFINED_D2QuestAreaIntroStrc
#define D2_DEFINED_D2QuestAreaIntroStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestAreaIntroStrc {
    int nLevelId;
    int nQuestId;
    char szDC6Name[5];
}; D2_PACKED_END
#endif // D2_DEFINED_D2QuestAreaIntroStrc
#ifndef D2_DEFINED_D2QuestControlStrc
#define D2_DEFINED_D2QuestControlStrc
struct D2QuestControlStrc {
    struct D2QuestDataStrc * pQuestData;
    BOOL bExecuting;
    BOOL bPickedSet;
    struct D2BitBufferStrc * pQuestFlags;
    struct D2QuestTimerStrc * pTimer;
    int nTickcount;
    D2SeedStrc sSeed;
    uint8_t nEventId;
};
#endif // D2_DEFINED_D2QuestControlStrc
#ifndef D2_DEFINED_D2QuestLogEntryStrc
#define D2_DEFINED_D2QuestLogEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestLogEntryStrc {
    uint8_t bVisible;
    int32_t eQuestId;
    uint16_t wTitleStringId;
    uint16_t wszDescription[300];
    uint16_t wDescStringId;
    uint8_t nQuestTableIndex; // row in the 16-byte quest-info table; sShowQuestDescription scans this field
    uint8_t nQuestIconIndex; // 0x262 - from gnCurrentActQuestIconCount column
    uint8_t bStepAdvanced;
    uint8_t bHasDescription;
    uint8_t bQuestActive;
    uint32_t nDisplayState;
}; D2_PACKED_END
#endif // D2_DEFINED_D2QuestLogEntryStrc
#ifndef D2_DEFINED_D2QuestLogInfoStrc
#define D2_DEFINED_D2QuestLogInfoStrc
struct D2QuestLogInfoStrc {
    uint8_t bValid; // 1 if this quest slot exists
    uint8_t nIconIndex; // index into gpQuestLogActImages, < 0x1b
    uint8_t nQuestIndexInAct;
    uint8_t nAct;
    uint16_t * pQuestDescData;
    uint32_t nStringIndex;
    uint32_t nQuestId;
};
#endif // D2_DEFINED_D2QuestLogInfoStrc
#ifndef D2_DEFINED_D2QuestLogPanelRectStrc
#define D2_DEFINED_D2QuestLogPanelRectStrc
struct D2QuestLogPanelRectStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
    int nTextY;
};
#endif // D2_DEFINED_D2QuestLogPanelRectStrc
#ifndef D2_DEFINED_D2QuestLogStrc
#define D2_DEFINED_D2QuestLogStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2QuestLogStrc {
    uint32_t bQuestLogOpen;
    uint32_t dwUnused04; // no references
    int nQuestLogQuestCount;
    int MonstersleftInDenOfEvil;
    int32_t nQuestLogSpecialState;
    uint32_t pQuestLogData;
    uint8_t bQuestLogWindowOpen;
    uint8_t bQuestLogIconPressed;
    uint8_t bQuestLogOpenBtnPressed;
    uint8_t bQuestLogButtonDown;
    uint8_t bQuestLogCloseBtnPressed;
    uint32_t nQuestLogSelectedIcon;
    uint32_t nQuestLogActiveAct;
    int aQuestLogSelectedQuestByAct[5];
    struct DC6 * questsockets;
    struct DC6 * questbackground;
    struct DC6 * questtabs;
    struct DC6 * questdone;
    struct DC6 * pQuestLogActImages[27];
    struct DC6 * questlast;
    struct DC6 * invps;
    uint8_t aQuestLogStateBuffer; // 0x52 QUESTSTATUS copies the whole 42-byte packet here: this opcode byte plus anQuestStepArray1
    uint8_t anQuestStepArray1[41]; // per-quest step index (0..13) from packet 0x52, not a flag; sPopulateQuestEntry compares it against 0xd
    uint8_t byUnused0E7; // no references
    uint8_t anQuestStepArray2[41]; // per-quest last-shown step index; sPopulateQuestEntry stores 5/6/10/13 here and compares to detect a step change
    D2QuestLogEntryStrc aQuestLogEntries[6];
    int aQuestLogIconFrame[6];
    int aQuestLogIconLastTick[6];
    int32_t nQuestLogActiveAct_b;
    uint32_t bQuestLogScreenOpen; // read and written as a dword tick count (ToggleQuestScreen compares it against 250 ms)
    uint8_t bQuestLogLevelUpCinematicPlayed;
    uint8_t bQuestLogBossCinematicPlayed;
    uint8_t bZooSpawnArmed;
    uint8_t bZooMonsterSpawned;
    uint32_t nZooMonsterGUID;
    uint32_t nZooSpawnCounter;
}; D2_PACKED_END
#endif // D2_DEFINED_D2QuestLogStrc
#ifndef D2_DEFINED_D2RosterLinkListStrc
#define D2_DEFINED_D2RosterLinkListStrc
struct D2RosterLinkListStrc {
    int nRosterGUID;
    struct D2RosterLinkListStrc * pNext;
};
#endif // D2_DEFINED_D2RosterLinkListStrc
#ifndef D2_DEFINED_D2RosterMercArg
#define D2_DEFINED_D2RosterMercArg
struct D2RosterMercArg {
    int nSeed;
    int nInitSeed;
    int nZero;
};
#endif // D2_DEFINED_D2RosterMercArg
#ifndef D2_DEFINED_D2RosterPartyListStrc
#define D2_DEFINED_D2RosterPartyListStrc
struct D2RosterPartyListStrc {
    uint16_t nPartyId;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2RosterStrc * pOwner;
    struct D2RosterPartyListStrc * pNext;
};
#endif // D2_DEFINED_D2RosterPartyListStrc
#ifndef D2_DEFINED_D2RosterPetSeedStrc
#define D2_DEFINED_D2RosterPetSeedStrc
#pragma pack(push, 1)
struct D2RosterPetSeedStrc {
    D2SeedStrc sSeed;
    int32_t nState; // pet state 1/2 and timestamp, was D2RosterPetStrc.nZero
};
#pragma pack(pop)
#endif // D2_DEFINED_D2RosterPetSeedStrc
#ifndef D2_DEFINED_D2RosterPetStrc
#define D2_DEFINED_D2RosterPetStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RosterPetStrc {
    int nRosterClass;
    int nSkillID;
    int nRosterGUID;
    int nOwnerGUID;
    eD2LevelId eLevelId;
    int field5_0x14;
    int field6_0x18;
    int nHpPercent;
    int bRemoved; // merc inactive/dead flag: 0=active, 1=removed-but-kept
    D2RosterPetSeedStrc sSeed;
    struct D2RosterPetStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2RosterPetStrc
#ifndef D2_DEFINED_D2RosterStrc
#define D2_DEFINED_D2RosterStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RosterStrc {
    char szRosterName[16];
    int nRosterGUID;
    int nHpPercent;
    int nArenaScore; // Arena PvP score, set via packet 0x65, displayed by DrawArenaKillCount at (600,25)
    int nCharType;
    uint16_t nUnitLevel;
    uint16_t nPartyId;
    eD2LevelId eLevelId;
    int nX;
    int nY;
    uint32_t nPartyState;
    struct D2PlayerListStrc * pPlayerList;
    struct D2RosterLinkListStrc * pRosterLinkList;
    int nPortalGUID1;
    eD2LevelId nPortalGUID2;
    short nGuildFlags;
    char szGuildTag[4]; // Guild tag (4 chars max)
    char szGuildName[28]; // Guild name (28 chars max)
    char pRosterName[26]; // Formatted display name with guild tag
    struct D2RosterStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2RosterStrc
#ifndef D2_DEFINED_D2ScreenMessageListStrc
#define D2_DEFINED_D2ScreenMessageListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ScreenMessageListStrc {
    struct ScreenMessage_t * pHead; // singly linked
    uint16_t nCount; // word; FreeAllScreenMessages asserts it equals the freed count
}; D2_PACKED_END
#endif // D2_DEFINED_D2ScreenMessageListStrc
#ifndef D2_DEFINED_D2ServerMessageHandleStrc
#define D2_DEFINED_D2ServerMessageHandleStrc
struct D2ServerMessageHandleStrc {
    uint32_t nSkillId;
    uint32_t nItemId;
    uint32_t nTargetUnitType;
    uint32_t nTargetUnitId;
    uint32_t nSkillLvl;
    uint32_t nMaxDistance;
    int32_t nTargetX; // Target X coordinate (zeroed before HandleMessage dispatch)
};
#endif // D2_DEFINED_D2ServerMessageHandleStrc
#ifndef D2_DEFINED_D2ShrinesTxt
#define D2_DEFINED_D2ShrinesTxt
struct D2ShrinesTxt {
    uint8_t nCode;
    uint8_t pad0x01[3];
    uint32_t dwArg0;
    uint32_t dwArg1;
    uint32_t dwDurationInFrames;
    uint8_t nResetTimeInMins;
    uint8_t nRarity;
    char szViewname[32];
    char szNiftyphrase[128];
    uint8_t nEffectClass;
    uint8_t pad0xB3;
    uint32_t dwLevelMin;
};
#endif // D2_DEFINED_D2ShrinesTxt
#ifndef D2_DEFINED_D2SkillChargeDescStrc
#define D2_DEFINED_D2SkillChargeDescStrc
struct D2SkillChargeDescStrc {
    int32_t nFileIndex; // matched against the item file index and tested as a stat id (6..11 are >>8 shifted)
    int32_t nDescFunc;
    uint16_t wDescStrPos; // string id when the value is positive
    uint16_t wDescStrNeg; // string id when the value is negative
    int32_t nDescVal;
};
#endif // D2_DEFINED_D2SkillChargeDescStrc
#ifndef D2_DEFINED_D2SoundChannelNodeStrc
#define D2_DEFINED_D2SoundChannelNodeStrc
struct D2SoundChannelNodeStrc {
    struct D2SoundChannelStrc * pChannel; // the channel record this node holds
    struct D2SoundChannelNodeStrc * pNext; // next node in the active-channel list
};
#endif // D2_DEFINED_D2SoundChannelNodeStrc
#ifndef D2_DEFINED_D2SoundChannelStrc
#define D2_DEFINED_D2SoundChannelStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SoundChannelStrc {
    int * pListNode; // linked-list node ptr (dereferenced as *pChannel = channel data)
    int nSoundId; // eD2Sounds id
    int nChannelHandle; // sound system channel handle
    struct D2SoundPositionStrc sPosition; // 3D position
    float fPanResult; // calculated pan/hypotenuse
    int nPriority; // channel priority (set by SetChannelPriority)
    float fUnitDistance; // unit distance (pChannel[8])
    int nStreamStartPos; // stream start offset (pChannel[9])
    struct D2SoundListNodeStrc * pUnitList; // ptr to global3 timing struct (checked non-null + [4]!=0)
    struct D2ClientSoundChannelStrc * pClientChannel; // unknown
    int nPlayMode; // 1=streaming
    uint32_t nScheduledTime; // global3+delay scheduled start time (pChannel[0xd])
    int nVolume; // volume (pChannel[0xe])
    uint8_t nPriorityByte; // priority byte from sounds.txt (pChannel[0xf] byte)
    int bStopFlag; // set to 1 to request stop/fade-out
    uint8_t undefined_0x41[4]; // unknown
    int bFadeActive; // fade-out in progress
    int nFadeInitialVolume; // volume snapshot at fade start (copy of nPriority)
    int nFadeDir; // fade direction
    int nFadeStartTime; // global3 time when fade started
    uint32_t nFadeEndTime; // global3+fadeOutMs target end time
}; D2_PACKED_END
#endif // D2_DEFINED_D2SoundChannelStrc
#ifndef D2_DEFINED_D2SoundEaxEnvironStrc
#define D2_DEFINED_D2SoundEaxEnvironStrc
struct D2SoundEaxEnvironStrc {
    int32_t nEnvironment;
    float fEnvSize;
    float fEnvDiffusion;
    int32_t nRoom;
    int32_t nRoomHF;
    float fDecayTime;
    float fDecayHFRatio;
    int32_t nReflections;
    float fReflectionsDelay;
    int32_t nReverb;
    float fReverbDelay;
    float fRoomRolloff;
    float fAirAbsorptionHF;
};
#endif // D2_DEFINED_D2SoundEaxEnvironStrc
#ifndef D2_DEFINED_D2SoundEnvironTxt
#define D2_DEFINED_D2SoundEnvironTxt
struct D2SoundEnvironTxt {
    int Song;
    int Day_Ambience;
    int Night_Ambience;
    int Day_Event;
    int Night_Event;
    int Event_Delay;
    int Indoors;
    int Material_1;
    int Material_2;
    int EAX_Environ;
    int EAX_Env_Size;
    int EAX_Env_Diff;
    int EAX_Room_Vol;
    int EAX_Room_HF;
    int EAX_Decay_Time;
    int EAX_Decay_HF;
    int EAX_Reflect;
    int EAX_Reflect_Delay;
    int EAX_Reverb;
    int EAX_Rev_Delay;
    int EAX_Room_Roll;
    int EAX_Air_Absorb;
};
#endif // D2_DEFINED_D2SoundEnvironTxt
#ifndef D2_DEFINED_D2SoundListNodeStrc
#define D2_DEFINED_D2SoundListNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SoundListNodeStrc {
    intptr_t nItemKey;
    struct D2SoundListNodeStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2SoundListNodeStrc
#ifndef D2_DEFINED_D2SoundSmpStrc
#define D2_DEFINED_D2SoundSmpStrc
struct D2SoundSmpStrc {
    struct IDirectSoundBuffer * pDSBuffer; // IDirectSoundBuffer
    uint32_t nBufSize; // total DirectSound buffer size in bytes
    uint32_t nHalfBufSize; // half buffer size
    struct IDirectSound3DBuffer * pDS3DBuffer; // IDirectSound3DBuffer (stereo only)
    struct IKsPropertySet * pEaxInterface;
    uint8_t * pPcmData; // pointer to PCM source data
    uint32_t nPcmSize; // PCM data size in bytes
    int32_t bIsPlaying; // non-zero if buffer is currently playing
    uint32_t field_08; // unknown
    uint32_t nWritePos; // current write position
    int32_t bLoaded; // non-zero if wav data loaded into buffer
    int32_t bAtEnd; // non-zero if playback reached end
    uint32_t nLoopEnd; // loop end offset (0xFFFFFFFF = no loop)
    int32_t dwFlags;
    int32_t nVolume; // current volume level
    float fEaxObstruction;
    int bLooping; // was pDS3DBufferAlt
    uint32_t nMinBufSize; // minimum buffer size threshold
    struct D2MPQFileStrc * pStreamFile; // SFile async-stream handle; SFILE_CancelAsyncRequestsForHandle/CloseFileWrapper/GetStreamInfo
    uint32_t bFadeActive; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeStartVolume; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeTargetVolume; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeStartTick; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
    int32_t nFadeEndTick; // size 0x60 established by memset(this,0,0x60) in sReleaseInterfaces
};
#endif // D2_DEFINED_D2SoundSmpStrc
#ifndef D2_DEFINED_D2SoundStringKeyStrc
#define D2_DEFINED_D2SoundStringKeyStrc
struct D2SoundStringKeyStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t nSoundId;
    uint16_t nStringKey;
};
#endif // D2_DEFINED_D2SoundStringKeyStrc
#ifndef D2_DEFINED_D2SoundsTxt
#define D2_DEFINED_D2SoundsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2SoundsTxt {
    char Filename[60];
    uint8_t Volume;
    uint8_t Group_Size;
    uint8_t Loop;
    uint8_t Fade_In;
    uint8_t Fade_Out;
    uint8_t Defer_Inst;
    uint8_t Stop_Inst;
    short Duration;
    short Compound;
    int Falloff;
    uint8_t Reverb;
    uint8_t Cache;
    uint8_t Async_Only;
    uint8_t Priority;
    uint8_t Stream;
    uint8_t Stereo;
    uint8_t Tracking;
    uint8_t Solo;
    uint8_t Music_Vol;
    int Block[3];
    int32_t nGroupStartIndex; // Index of first sound in group
    int32_t aRecentSoundHistory[2]; // Recent sound indices for group randomization dedup
    void * pSoundDataBuffer; // Loaded WAV data pointer (FreeClientMemory)
    int32_t nSoundDataBytes; // Loaded buffer size in bytes
    int * pWavData; // Unknown
    int32_t nWavDataSize;
    uint32_t nLRUTimestamp; // LRU eviction tick (gnCurrentGameAudioVolume)
    uint8_t nBlockCount; // Unknown
    uint8_t bFileNotFound; // Set to 1 when file open fails
    void * pAsyncData; // struct D2AsyncData_Line0x128* while async load in flight
    int32_t nLoadState; // 0=unloaded 1=async-loading 2=loaded
    int32_t nRefCount; // Active channel reference count
}; D2_PACKED_END
#endif // D2_DEFINED_D2SoundsTxt
#ifndef D2_DEFINED_D2SoundWavCacheEntryStrc
#define D2_DEFINED_D2SoundWavCacheEntryStrc
struct D2SoundWavCacheEntryStrc {
    char szFileName[80];
    int * pWavData;
    uint32_t nDataSize;
    uint32_t bStereo;
    struct D2SoundWavCacheEntryStrc * pNext;
};
#endif // D2_DEFINED_D2SoundWavCacheEntryStrc
#ifndef D2_DEFINED_D2SpeechBankStrc
#define D2_DEFINED_D2SpeechBankStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SpeechBankStrc {
    uint16_t wStringId; // string id shown by ShowNpcDialog (sSendCainIdentifyItems)
    uint8_t bQuestCondition; // 0: always eligible; else eligible when GetQuestState(eQuest, Completed) == nQuestCompleted
    int32_t nQuestCompleted; // required QUESTSTATE_Completed result (0/1), unaligned
    eD2Quests eQuest; // quest passed to GetQuestState by SelectRandomDialogOption
    int32_t nPlayerClass; // player class this line is for, 7 = any class
}; D2_PACKED_END
#endif // D2_DEFINED_D2SpeechBankStrc
#ifndef D2_DEFINED_D2SpellSelGridRegionStrc
#define D2_DEFINED_D2SpellSelGridRegionStrc
struct D2SpellSelGridRegionStrc {
    int aSkillGrid[60];
    int aSkillGridRow2[60];
    int aLeftHandSlots[60];
    int aRightHandSlots[60];
    uint8_t sGridIndex[5];
    uint8_t pad_3c0[3]; // Padding: the object runs 968 bytes to gSpellSelectionSkillIDs
};
#endif // D2_DEFINED_D2SpellSelGridRegionStrc
#ifndef D2_DEFINED_D2SpriteCache
#define D2_DEFINED_D2SpriteCache
struct D2SpriteCache {
    D2SpriteCacheEntryStrc aEntries[5120]; // 5120 entries of 0x1C bytes = 0x23000, the exact AllocServerMemory size in GfxAllocSpriteCache
};
#endif // D2_DEFINED_D2SpriteCache
#ifndef D2_DEFINED_D2TextBoxStrc
#define D2_DEFINED_D2TextBoxStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TextBoxStrc {
    struct D2TextLineStrc * pLineList; // head of the 8-byte line nodes {WCHAR *pwszLine; next} from ParseMultilineString / WordWrapString; freed by sFreeTextLineList
    int nLineCount; // line count written by ParseMultilineString / WordWrapString
    int nScrollPos; // zeroed by sRecalcTextBoxDimensions
    int nScrollRateCopy; // sRecalcTextBoxDimensions copies nScrollRate here (+8 is zeroed beside it)
    uint16_t nWidth; // widest line + 0x14 (sRecalcTextBoxDimensions), 0x145 before the recalc
    uint16_t nHeight; // nLineCount*0xf + 6 (sRecalcTextBoxDimensions), 0x70 before the recalc
    uint16_t nScrollRate; // first text line parsed as a number by ParseMultilineString (8 when it is not numeric)
    int nState; // 0 scrolling (ShowScrollingText/ShowNpcDialog), 1 static popup (ShowStaticTextPopup), 2 closing (sUpdateScrollingText)
    uint32_t dwUnused1A; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint32_t dwUnused1E; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint32_t dwUnused22; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint32_t dwUnused26; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
    uint16_t wUnused2A; // zeroed by AllocTextBox (non-wrap path); no reader found in the Text module
}; D2_PACKED_END
#endif // D2_DEFINED_D2TextBoxStrc
#ifndef D2_DEFINED_D2TextLineStrc
#define D2_DEFINED_D2TextLineStrc
struct D2TextLineStrc {
    uint16_t * wszLine; // line text; sFreeTextLineList frees it before the node
    struct D2TextLineStrc * pNext; // next line
};
#endif // D2_DEFINED_D2TextLineStrc
#ifndef D2_DEFINED_D2TimerQueueStrc
#define D2_DEFINED_D2TimerQueueStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TimerQueueStrc {
    int nIndex;
    struct D2TimerStrc * pActiveTimersByType[5][64]; // 5 rows (unit type) of 64 frame buckets
    struct D2TimerStrc * pDispatchedTimersByType[5][64]; // 5 rows (unit type) of 64 frame buckets
    struct D2TimerStrc * pTimerListByType[5]; // Array of Events for each unit Type
    struct D2TimerStrc * pTimerTemp; // next timer saved across the callback by the EVENT_Dispatch*Timers loops; compared against a timer in sRemoveAndRecycleTimer
    struct D2TimerListStrc * pTimerList;
}; D2_PACKED_END
#endif // D2_DEFINED_D2TimerQueueStrc
#ifndef D2_DEFINED_D2UberBossImmunityStrc
#define D2_DEFINED_D2UberBossImmunityStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UberBossImmunityStrc {
    int nStat;
    uint16_t nStringId;
    uint32_t nColor;
}; D2_PACKED_END
#endif // D2_DEFINED_D2UberBossImmunityStrc
#ifndef D2_DEFINED_D2UIFlagInitStrc
#define D2_DEFINED_D2UIFlagInitStrc
struct D2UIFlagInitStrc {
    int32_t eEventType; // 0=Message, 1=Command, 2=KeyUp, 3=KeyDown
    int32_t nMessageOrKeyCode; // Windows message ID or virtual key code
    void (__stdcall *pfHandler)(struct D2UIMouseMsgStrc *); // Event handler callback function
};
#endif // D2_DEFINED_D2UIFlagInitStrc
#ifndef D2_DEFINED_D2UIKeyBindingSetStrc
#define D2_DEFINED_D2UIKeyBindingSetStrc
struct D2UIKeyBindingSetStrc {
    int32_t nHandlerIdx_Cmd26_Exp; // Index into pHandlers patched with the key bound to command 0x26 (expansion); -1 = absent. Default 0x1b (VK_ESCAPE)
    int32_t nHandlerIdx_Cmd16_Exp; // Index into pHandlers patched with the key bound to command 0x16 (expansion); -1 = absent. Default 0xc0
    int32_t nHandlerIdx_Cmd26_Classic; // Index into pHandlers patched with the key bound to command 0x26 (classic); -1 = absent. Default 0x1b
    int32_t nHandlerIdx_Cmd16_Classic; // Index into pHandlers patched with the key bound to command 0x16 (classic); -1 = absent. Default 0xc0
    int32_t nHandlerIdx_Cmd29_Exp; // Index into pHandlers patched with the key bound to command 0x29 (expansion); -1 = absent. Default 0x4e
    int32_t nHandlerIdx_Cmd29_Classic; // Index into pHandlers patched with the key bound to command 0x29 (classic); -1 = absent. Default 0x4e
    int32_t nHandlerIdx_Cmd2C_Exp; // Index into pHandlers patched with the key bound to command 0x2c (expansion only); -1 = absent. Default 0x57
    int32_t nHandlerIdx_Cmd2C_Classic; // Index into pHandlers patched with the key bound to command 0x2c (classic); -1 = absent. Default 0x57
    struct D2UIFlagInitStrc * pHandlers; // The D2UIFlagInitStrc array whose nMessageOrKeyCode fields are rewritten
};
#endif // D2_DEFINED_D2UIKeyBindingSetStrc
#ifndef D2_DEFINED_D2UiPartyBoxStrc
#define D2_DEFINED_D2UiPartyBoxStrc
struct D2UiPartyBoxStrc {
    int bIsPartyButton; // 1=party join button (wide, 0x35px), 0=checkbox button (0x14px)
    int nX;
    int nY;
    struct DC6 * pDC6;
    int nIndexDC6;
    int nButtonType; // 0=party, 1=hostile, 2=loot, 3=listen, 4=mute
    int bIsActive; // Current toggle state (party joined / flag active)
    int bIsPressed; // Set to 1 on click, cleared after processing
};
#endif // D2_DEFINED_D2UiPartyBoxStrc
#ifndef D2_DEFINED_D2UiPartyStrc
#define D2_DEFINED_D2UiPartyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UiPartyStrc {
    D2UiPartyBoxStrc pPartyButtons[5];
    char szPlayerName[25]; // UTF-8 player name from GetRosterName, max 15 chars + null + padding to 0xB9
    int nCharType; // Character class index (0=Amazon...6=Druid)
    int nCharLevel;
    eD2LevelId eLevelId;
    int nRosterGUID; // From GetRosterGUID(pRoster), written by SetupPartyButtons
    int nScreenY; // Panel Y position = nPositionY + 0xd, written by SetupPartyButtons
    struct D2UiPartyStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2UiPartyStrc
#ifndef D2_DEFINED_D2UnderMouseStrc
#define D2_DEFINED_D2UnderMouseStrc
struct D2UnderMouseStrc {
    uint32_t flags;
    struct D2UnitStrc * pPlayer;
    struct D2UnitStrc * pTarget;
    uint32_t nX;
    uint32_t nY;
    int32_t nMoveActionType; // Action type for movement: 1=left skill, 3=right skill. Passed as nActionType to ExecuteSkillAction via sMovePlayerToPosition
    int32_t nAttackActionType; // Action type for unit attacks: 0/1=move, 2=left skill, 4=right skill. Passed directly as nActionType to ExecuteSkillAction
    struct D2SkillStrc * pSkill;
};
#endif // D2_DEFINED_D2UnderMouseStrc
#ifndef D2_DEFINED_D2UnitDataItemDetailsStrc
#define D2_DEFINED_D2UnitDataItemDetailsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataItemDetailsStrc {
    uint32_t classId;
    uint16_t x;
    uint16_t y;
    uint8_t nAnimMode;
    uint8_t reserved_09;
    uint8_t reserved_0A;
    uint8_t reserved_0B;
    eD2ItemFlag flags;
    uint8_t nInvPage;
    uint8_t nBodyLoc;
    uint16_t reserved_12_13;
    uint32_t usedSockets;
}; D2_PACKED_END
#endif // D2_DEFINED_D2UnitDataItemDetailsStrc
#ifndef D2_DEFINED_D2UnitPartyControl
#define D2_DEFINED_D2UnitPartyControl
struct D2UnitPartyControl {
    int16_t nPartyId;
    struct D2UnitPartyControlSub * pSub;
};
#endif // D2_DEFINED_D2UnitPartyControl
#ifndef D2_DEFINED_D2UnitPartyControlSub
#define D2_DEFINED_D2UnitPartyControlSub
struct D2UnitPartyControlSub {
    uint16_t nPartyId;
    struct D2UnitPartyControlSubSub * pSub;
    struct D2UnitPartyControlSub * pPrev;
};
#endif // D2_DEFINED_D2UnitPartyControlSub
#ifndef D2_DEFINED_D2Wall2CellStrc
#define D2_DEFINED_D2Wall2CellStrc
struct D2Wall2CellStrc {
    uint32_t dwFlags; // cleared by CollectRoomTilesAndUnits; sAddWallTile/AddLowerWallTile set bit 2
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    int32_t nGridIsoX;
    int32_t nGridIsoY;
    struct D2Wall2DrawEntryStrc * pShadowPassList; // units, shadow-pass tiles and unit shadows; sInsertUnitDraw/InsertUnitShadowDraw/AddShadowPassTile append, dShadowPass walks
    struct D2Wall2DrawEntryStrc * pWallList; // sAddWallTile appends; dWallPass and Wall2DrawWallTilesWithAlpha walk
    struct D2Wall2DrawEntryStrc * pUnitBelowList; // sInsertUnitDrawBelow appends
    struct D2Wall2DrawEntryStrc * pRoofPassList; // sAddRoofTile (tile type 0xf) inserts sorted; dRoofDraw walks
    struct D2Wall2DrawEntryStrc * pUnderFloorList; // sAddLowerWallTile (tile types 0x10..0x13) inserts sorted; sWall2DrawUnderFloorTiles walks
};
#endif // D2_DEFINED_D2Wall2CellStrc
#ifndef D2_DEFINED_D2WaypointListEntryStrc
#define D2_DEFINED_D2WaypointListEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2WaypointListEntryStrc {
    eD2LevelId eLevelId;
    uint8_t bActivated;
}; D2_PACKED_END
#endif // D2_DEFINED_D2WaypointListEntryStrc
#ifndef D2_DEFINED_D2WeatherLineOffsetStrc
#define D2_DEFINED_D2WeatherLineOffsetStrc
struct D2WeatherLineOffsetStrc {
    int nStartX;
    int nStartY;
    int nEndX;
    int nEndY;
};
#endif // D2_DEFINED_D2WeatherLineOffsetStrc
#ifndef D2_DEFINED_EditBoxImplementation
#define D2_DEFINED_EditBoxImplementation
D2_PACKED_BEGIN struct __attribute__((packed)) EditBoxImplementation {
    struct EditBoxImplementationVtable * pVtable; // virtual function table
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int nPosX;
    int nPosY;
    int nTextX;
    int nTextY;
    int nWidth;
    int nMaxLines;
    int bNumericOnly;
    int bAllowKeyRepeat;
    uint16_t * wszString;
    uint16_t * wszScratch;
    int nMaxValue;
    uint16_t nMaxLength;
    int nCursorPos;
    int nTextLength;
    uint32_t bHasFocus;
    int (*pfnOnEnter)();
    uint32_t nBlinkTick;
    uint32_t bCursorVisible;
    int nFont;
    int * pDC6;
    int bDrawFrame;
}; D2_PACKED_END
#endif // D2_DEFINED_EditBoxImplementation
#ifndef D2_DEFINED_EditBoxImplementationVtable
#define D2_DEFINED_EditBoxImplementationVtable
struct EditBoxImplementationVtable {
    ::EditBoxImplementation * (__thiscall *ScalarDeletingDestructor)(::EditBoxImplementation *, uint32_t);
    void (__thiscall *Draw)(::EditBoxImplementation *);
    int (__thiscall *OnMouseWheel)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::EditBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::EditBoxImplementation *);
    void (__thiscall *GetText)(::EditBoxImplementation *, char *);
    int (__thiscall *GetRepeatDelta)(::EditBoxImplementation *);
    void (__thiscall *SetText)(::EditBoxImplementation *, char *);
    void (__thiscall *SetNumber)(::EditBoxImplementation *, int);
    void (__thiscall *SetWidth)(::EditBoxImplementation *, int);
    void (__thiscall *SetKeyRepeat)(::EditBoxImplementation *, BOOL);
    void (__thiscall *SetNumericOnly)(::EditBoxImplementation *, BOOL);
};
#endif // D2_DEFINED_EditBoxImplementationVtable
#ifndef D2_DEFINED_EditBoxWrapper
#define D2_DEFINED_EditBoxWrapper
struct EditBoxWrapper {
    struct EditBoxWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct EditBoxImplementation * pImplementation;
};
#endif // D2_DEFINED_EditBoxWrapper
#ifndef D2_DEFINED_EditBoxWrapperVtable
#define D2_DEFINED_EditBoxWrapperVtable
struct EditBoxWrapperVtable {
    ::EditBoxWrapper * (__thiscall *ScalarDeletingDestructor)(::EditBoxWrapper *, uint32_t);
    void (__thiscall *Draw)(::EditBoxWrapper *);
    int (__thiscall *OnMouseWheel)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::EditBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::EditBoxWrapper *);
    int (__thiscall *GetRepeatDelta)(::EditBoxWrapper *, int);
    void (__thiscall *SetText)(::EditBoxWrapper *, char *);
    void (__thiscall *SetNumber)(::EditBoxWrapper *, int);
    void (__thiscall *GetText)(::EditBoxWrapper *, char *);
    void (__thiscall *SetWidth)(::EditBoxWrapper *, int);
    void (__thiscall *SetKeyRepeat)(::EditBoxWrapper *, BOOL);
    void (__thiscall *SetNumericOnly)(::EditBoxWrapper *, BOOL);
};
#endif // D2_DEFINED_EditBoxWrapperVtable
#ifndef D2_DEFINED_IDirectSound3DBuffer
#define D2_DEFINED_IDirectSound3DBuffer
struct IDirectSound3DBuffer {
    struct IDirectSound3DBufferVtbl * lpVtbl;
};
#endif // D2_DEFINED_IDirectSound3DBuffer
#ifndef D2_DEFINED_IDirectSound3DBufferVtbl
#define D2_DEFINED_IDirectSound3DBufferVtbl
struct IDirectSound3DBufferVtbl {
    HRESULT (__stdcall *QueryInterface)(void *, GUID *, void * *);
    ULONG (__stdcall *AddRef)(void *);
    ULONG (__stdcall *Release)(void *);
    void * GetAllParameters;
    void * GetConeAngles;
    void * GetConeOrientation;
    void * GetConeOutsideVolume;
    void * GetMaxDistance;
    void * GetMinDistance;
    void * GetMode;
    void * GetPosition;
    void * GetVelocity;
    void * SetAllParameters;
    void * SetConeAngles;
    void * SetConeOrientation;
    void * SetConeOutsideVolume;
    HRESULT (__stdcall *SetMaxDistance)(void *, float, DWORD);
    HRESULT (__stdcall *SetMinDistance)(void *, float, DWORD);
    void * SetMode;
    HRESULT (__stdcall *SetPosition)(void *, float, float, float, DWORD);
    void * SetVelocity;
};
#endif // D2_DEFINED_IDirectSound3DBufferVtbl
#ifndef D2_DEFINED_IKsPropertySet
#define D2_DEFINED_IKsPropertySet
struct IKsPropertySet {
    struct IKsPropertySetVtbl * lpVtbl;
};
#endif // D2_DEFINED_IKsPropertySet
#ifndef D2_DEFINED_IKsPropertySetVtbl
#define D2_DEFINED_IKsPropertySetVtbl
struct IKsPropertySetVtbl {
    HRESULT (__stdcall *QueryInterface)(void *, GUID *, void * *);
    ULONG (__stdcall *AddRef)(void *);
    ULONG (__stdcall *Release)(void *);
    void * Get;
    HRESULT (__stdcall *Set)(void *, void *, ULONG, void *, ULONG, void *, ULONG);
    HRESULT (__stdcall *QuerySupport)(void *, void *, ULONG, ULONG *);
};
#endif // D2_DEFINED_IKsPropertySetVtbl
#ifndef D2_DEFINED_Item
#define D2_DEFINED_Item
struct Item {
};
#endif // D2_DEFINED_Item
#ifndef D2_DEFINED_ListBoxImplementation
#define D2_DEFINED_ListBoxImplementation
D2_PACKED_BEGIN struct __attribute__((packed)) ListBoxImplementation {
    struct ListBoxImplementationVtable * pVtable;
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    D2ListBoxItemStrc aItems[128];
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
    int32_t nScrollTrackSegments; // LISTBOX_DrawScrollbar
    uint32_t bMouseDown; // LISTBOX_OnMouseDown
    uint32_t bScrollUpPressed; // LISTBOX_Draw
    uint32_t bScrollDownPressed; // LISTBOX_Draw / OnMouseDown - scroll-down pending flag
    uint32_t bScrollTrackPressed; // LISTBOX_OnMouseDown - scroll-track pending flag
    uint32_t nTrackPressMouseY; // LISTBOX_OnMouseDown
    int32_t nFirstVisibleIndex; // LISTBOX_DrawScrollbar
    int nPressedItemIndex; // OnMouseDown stores the hit-tested index; OnMouseUp compares it and resets it to -1
    int nSelectedIndex; // LISTBOX_GetSelectedIndex returns it; compared against -1 in AddItem/OnMouseClick
    uint32_t nTotalLineCount; // LISTBOX_AddItem increments it once per non-null column
    uint32_t nDefaultTextColor; // LISTBOX_AddItem - default value used when bUseDefaultValue
    uint32_t nDefaultFont; // LISTBOX_Draw
    uint16_t nItemCount;
    void (*pfnOnItemActivated)();
    int nVisibleRows;
    int32_t nThumbStartSegment; // LISTBOX_DrawScrollbar
    int32_t nThumbEndSegment; // LISTBOX_DrawScrollbar
    int nScrollBarX; // DrawScrollbar; hit-test left/x origin in IsMouseOnScrollUp/Down/Track, HitTestItem, Draw
    int nScrollBarY; // DrawScrollbar; hit-test top/y origin in IsMouseOnScrollUp/Down/Track, Draw
    uint32_t nScrollBarTileCount; // IsMouseOnScrollDown / Draw
    int nLineHeight;
    int nItemSpacing;
    uint32_t nScrollRepeatCount; // LISTBOX_Draw
    uint32_t nDrawCount;
}; D2_PACKED_END
#endif // D2_DEFINED_ListBoxImplementation
#ifndef D2_DEFINED_ListBoxImplementationVtable
#define D2_DEFINED_ListBoxImplementationVtable
struct ListBoxImplementationVtable {
    ::ListBoxImplementation * (__thiscall *ScalarDeletingDestructor)(::ListBoxImplementation *, uint32_t);
    void (__thiscall *Draw)(::ListBoxImplementation *);
    int (__thiscall *OnMouseWheel)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ListBoxImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ListBoxImplementation *);
    void (__thiscall *DrawScrollbar)(::ListBoxImplementation *);
    int (__thiscall *GetItemCount)(::ListBoxImplementation *);
    void (__thiscall *Clear)(::ListBoxImplementation *);
    void (__thiscall *AddItem)(::ListBoxImplementation *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint32_t, int, BOOL, int);
};
#endif // D2_DEFINED_ListBoxImplementationVtable
#ifndef D2_DEFINED_ListBoxWrapper
#define D2_DEFINED_ListBoxWrapper
struct ListBoxWrapper {
    struct ListBoxWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct ListBoxImplementation * pImplementation;
};
#endif // D2_DEFINED_ListBoxWrapper
#ifndef D2_DEFINED_ListBoxWrapperVtable
#define D2_DEFINED_ListBoxWrapperVtable
struct ListBoxWrapperVtable {
    ::ListBoxWrapper * (__thiscall *ScalarDeletingDestructor)(::ListBoxWrapper *, uint32_t);
    void (__thiscall *Draw)(::ListBoxWrapper *);
    int (__thiscall *OnMouseWheel)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::ListBoxWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::ListBoxWrapper *);
    void (__thiscall *AddItem)(::ListBoxWrapper *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint16_t *, uint32_t, int, BOOL, int);
    uint32_t (__thiscall *GetItemUserData)(::ListBoxWrapper *, int);
    int (__thiscall *GetItemCount)(::ListBoxWrapper *);
    void (__thiscall *Clear)(::ListBoxWrapper *);
};
#endif // D2_DEFINED_ListBoxWrapperVtable
#ifndef D2_DEFINED_mcp0x03data
#define D2_DEFINED_mcp0x03data
D2_PACKED_BEGIN struct __attribute__((packed)) mcp0x03data {
    char szGameName[16];
    char szGamePassword[16];
    char szGameDescription[32];
    int nGameFlags;
    uint8_t nAlways1;
    char nDifference;
    char nMaxPlayers;
}; D2_PACKED_END
#endif // D2_DEFINED_mcp0x03data
#ifndef D2_DEFINED_MCPPacketSrv0x04
#define D2_DEFINED_MCPPacketSrv0x04
D2_PACKED_BEGIN struct __attribute__((packed)) MCPPacketSrv0x04 {
    uint8_t nPacketId;
    short nRequestId;
    int nGameToken;
    int nGameIp;
    int nGameHash;
    int nResult;
}; D2_PACKED_END
#endif // D2_DEFINED_MCPPacketSrv0x04
#ifndef D2_DEFINED_ScreenMessage_t
#define D2_DEFINED_ScreenMessage_t
D2_PACKED_BEGIN struct __attribute__((packed)) ScreenMessage_t {
    uint16_t * apwszLines[6]; // Array of up to 6 wide string pointers (one per display line)
    uint16_t nLineCount; // Number of active lines in apwszLines
    int color; // text colour passed to D2WinFontDrawText
    uint32_t dwMessageExpiration; // tick when the message expires; set to GetTickCount()+10000
    struct ScreenMessage_t * pNext; // next message
}; D2_PACKED_END
#endif // D2_DEFINED_ScreenMessage_t
#ifndef D2_DEFINED_SMemHeapDetailsStrc
#define D2_DEFINED_SMemHeapDetailsStrc
struct SMemHeapDetailsStrc {
    uint32_t dwSize; // set to sizeof by the caller (0x128)
    uint32_t hHeap;
    char szFilename[260];
    int32_t nLineNumber;
    uint32_t nRegions;
    uint32_t dwCommittedBytes;
    uint32_t dwReservedBytes;
    uint32_t dwMaximumSize;
    uint32_t nAllocatedBlocks;
    uint32_t dwAllocatedBytes; // summed per region like the fields before it
};
#endif // D2_DEFINED_SMemHeapDetailsStrc
#ifndef D2_DEFINED_SpinnerImplementation
#define D2_DEFINED_SpinnerImplementation
struct SpinnerImplementation {
    struct SpinnerImplementationVtable * pVtable; // virtual function table
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
    uint32_t nX;
    uint32_t nY;
    int nUpButtonX; // SPINNER_IsMouseOnUpButton compares mouseX against this and this+nButtonWidth; SPINNER_Draw draws the up image at (this, nUpButtonY)
    int nUpButtonY; // bottom edge of the up button; SPINNER_IsMouseOnUpButton tests nUpButtonY-nButtonHeight < mouseY <= nUpButtonY
    int nDownButtonX; // SPINNER_IsMouseOnDownButton / SPINNER_OnMouseDown second hit-test
    int nDownButtonY;
    int bSingleStep;
    int nButtonHeight; // subtracted from nUpButtonY/nDownButtonY in both hit tests
    int nButtonWidth; // added to nUpButtonX/nDownButtonX in both hit tests
    uint32_t bHorizontal;
    int bMouseCaptured; // set by SPINNER_OnMouseDown, required and cleared by SPINNER_OnMouseUp
    int bUpPressed; // SPINNER_GetActiveButton returns 1 when set; SPINNER_Draw uses it as the up-image frame index (frame = this*2)
    int bDownPressed; // SPINNER_GetActiveButton returns 2 when set; SPINNER_Draw frame = this*2+1
    void (*pfnRepeatAction)();
    int nRepeatStep; // incremented by SPINNER_Draw before each pfnRepeatAction call; SPINNER_GetRepeatDelta scales it by the hold duration; cleared by SPINNER_OnMouseUp
    uint32_t dwPressStartTick; // GetTickCount at SPINNER_OnMouseDown; SPINNER_GetRepeatDelta measures the hold against it
    uint32_t dwLastRepeatTick; // GetTickCount of the last repeat; SPINNER_GetRepeatDelta rate-limits to 0x46 ms
    int bInRepeatAction; // reentrancy guard set around the pfnRepeatAction call in SPINNER_OnMouseDown
    struct DC6 * pDC6; // image handed to DrawImage as sGfxData.pDC6 by SPINNER_Draw
};
#endif // D2_DEFINED_SpinnerImplementation
#ifndef D2_DEFINED_SpinnerImplementationVtable
#define D2_DEFINED_SpinnerImplementationVtable
struct SpinnerImplementationVtable {
    ::SpinnerImplementation * (__thiscall *ScalarDeletingDestructor)(::SpinnerImplementation *, uint32_t);
    void (__thiscall *Draw)(::SpinnerImplementation *);
    int (__thiscall *OnMouseWheel)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::SpinnerImplementation *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::SpinnerImplementation *);
    int (__thiscall *GetRepeatDelta)(::SpinnerImplementation *);
};
#endif // D2_DEFINED_SpinnerImplementationVtable
#ifndef D2_DEFINED_SpinnerWrapper
#define D2_DEFINED_SpinnerWrapper
struct SpinnerWrapper {
    struct SpinnerWrapperVtable * pVtable; // virtual function table
    uint32_t nUnused04;
    struct SpinnerImplementation * pImplementation;
};
#endif // D2_DEFINED_SpinnerWrapper
#ifndef D2_DEFINED_SpinnerWrapperVtable
#define D2_DEFINED_SpinnerWrapperVtable
struct SpinnerWrapperVtable {
    ::SpinnerWrapper * (__thiscall *ScalarDeletingDestructor)(::SpinnerWrapper *, uint32_t);
    void (__thiscall *Draw)(::SpinnerWrapper *);
    int (__thiscall *OnMouseWheel)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::SpinnerWrapper *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::SpinnerWrapper *);
    int (__thiscall *GetRepeatDelta)(::SpinnerWrapper *, int);
};
#endif // D2_DEFINED_SpinnerWrapperVtable
#ifndef D2_DEFINED_uD2UnitMode
#define D2_DEFINED_uD2UnitMode
union uD2UnitMode {
    eD2PlayerAnimMode ePlayerMode; // match with plrmode..txt
    eD2MonsterAnimMode eMonsterMode; // match with monmode.txt
    eD2ObjectAnimMode eObjectMode; // match with objmode.txt
    eD2ItemAnimMode eItemMode; // holds up information about container
    eCollisionFlags eMissileCollision; // hold up information about missile collision
    uint32_t field_1c;
    uint32_t field_3;
};
#endif // D2_DEFINED_uD2UnitMode
#ifndef D2_DEFINED_UIWidget
#define D2_DEFINED_UIWidget
struct UIWidget {
    struct UIWidgetVtable * pVtable;
    int (__fastcall *pfnCharFilter)(::UIWidget *, struct D2UIMouseMsgStrc *);
};
#endif // D2_DEFINED_UIWidget
#ifndef D2_DEFINED_UIWidgetVtable
#define D2_DEFINED_UIWidgetVtable
struct UIWidgetVtable {
    ::UIWidget * (__thiscall *ScalarDeletingDestructor)(::UIWidget *, uint32_t);
    void (__thiscall *Draw)(::UIWidget *);
    int (__thiscall *OnMouseWheel)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseDown)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseUp)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnMouseMove)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnChar)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnUpArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnDownArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnRightArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *OnLeftArrow)(::UIWidget *, struct D2UIMouseMsgStrc *);
    int (__thiscall *GetValue)(::UIWidget *);
};
#endif // D2_DEFINED_UIWidgetVtable

// Functions
namespace D2Client::_Message {
LRESULT __stdcall WndProcB(HWND hWnd, uint32_t uMsg, WPARAM wParam, LPARAM lParam);
} // namespace D2Client::_Message
namespace D2Client::Archive {
__attribute__((noinline)) inline void __fastcall ClearList(struct StormLinkedListStrc * nList);
} // namespace D2Client::Archive
namespace D2Client::ClientModeInGame {
fnAppModeRun * (__fastcall AppModeClientInit)(HMODULE hModule);
// Client app mode shutdown: close server/profiler logging.
void __stdcall AppModeClientShutdown();
} // namespace D2Client::ClientModeInGame
namespace D2Client::Draw::LightMap {
void __fastcall ActCallbackFunc(struct D2RoomStrc * pRoom);
} // namespace D2Client::Draw::LightMap
namespace D2Client::Engine {
uint32_t __stdcall GameLoopFunc(uint32_t dwUnused);
BOOL RequiredUserAction();
} // namespace D2Client::Engine
namespace D2Client::GAME::Game {
::SGAMEDATA * __thiscall ScalarDeletingDestructor(::SGAMEDATA * pThis, uint32_t dwFlags);
} // namespace D2Client::GAME::Game
namespace D2Client::GAME::Rendering {
void __stdcall ResetStats();
} // namespace D2Client::GAME::Rendering
namespace D2Client::Source::ClientEngine {
void __fastcall DenOfEvilLight(struct D2RoomStrc * pRoom);
} // namespace D2Client::Source::ClientEngine
namespace D2Client::UI::Button::ButtonImplementation {
int __thiscall GetValue(::ButtonImplementation * pThis);
void __thiscall SetAccelerator(::ButtonImplementation * pThis, BOOL bEnable);
int __thiscall OnMouseDown(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseWheel(::ButtonImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
::ButtonImplementation * __thiscall ScalarDeletingDestructor(::ButtonImplementation * pThis, uint32_t nFlags);
void __thiscall Draw(::ButtonImplementation * pThis);
} // namespace D2Client::UI::Button::ButtonImplementation
namespace D2Client::UI::Button::ButtonWrapper {
::ButtonWrapper * __thiscall ScalarDeletingDestructor(::ButtonWrapper * pThis, uint32_t nFlags);
int __thiscall OnMouseWheel(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Draw(::ButtonWrapper * pThis);
int __thiscall OnChar(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ButtonWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::ButtonWrapper * pThis);
void __thiscall SetAccelerator(::ButtonWrapper * pThis, BOOL bEnable);
} // namespace D2Client::UI::Button::ButtonWrapper
namespace D2Client::UI::Editbox::EditBoxImplementation {
void __thiscall SetNumericOnly(::EditBoxImplementation * pThis, BOOL bNumericOnly);
void __thiscall Draw(::EditBoxImplementation * pThis);
void __thiscall SetNumber(::EditBoxImplementation * pThis, int nNumber);
void __thiscall SetText(::EditBoxImplementation * pThis, char * szText);
int __thiscall GetValue(::EditBoxImplementation * pThis);
void __thiscall GetText(::EditBoxImplementation * pThis, char * szBuffer);
int __thiscall GetRepeatDelta(::EditBoxImplementation * pThis);
int __thiscall OnMouseDown(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseWheel(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall SetWidth(::EditBoxImplementation * pThis, int nWidth);
void __thiscall SetKeyRepeat(::EditBoxImplementation * pThis, BOOL bAllow);
int __thiscall OnRightArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::EditBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
::EditBoxImplementation * __thiscall ScalarDeletingDestructor(::EditBoxImplementation * pThis, uint32_t nFlags);
} // namespace D2Client::UI::Editbox::EditBoxImplementation
namespace D2Client::UI::Editbox::EditBoxWrapper {
::EditBoxWrapper * __thiscall ScalarDeletingDestructor(::EditBoxWrapper * pThis, uint32_t nFlags);
int __thiscall OnMouseWheel(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Draw(::EditBoxWrapper * pThis);
int __thiscall OnChar(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::EditBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::EditBoxWrapper * pThis);
int __thiscall GetRepeatDelta(::EditBoxWrapper * pThis, int nUnused);
// Forwards SetNumber to the wrapped EditBoxImplementation.
void __thiscall SetNumber(::EditBoxWrapper * pThis, int nNumber);
// Forwards SetText to the wrapped EditBoxImplementation.
void __thiscall SetText(::EditBoxWrapper * pThis, char * szText);
void __thiscall GetText(::EditBoxWrapper * pThis, char * szBuffer);
void __thiscall SetWidth(::EditBoxWrapper * pThis, int nWidth);
void __thiscall SetKeyRepeat(::EditBoxWrapper * pThis, BOOL bAllow);
void __thiscall SetNumericOnly(::EditBoxWrapper * pThis, BOOL bNumericOnly);
} // namespace D2Client::UI::Editbox::EditBoxWrapper
namespace D2Client::UI::ListBox::ListBoxImplementation {
int __thiscall GetItemCount(::ListBoxImplementation * pThis);
void __thiscall Clear(::ListBoxImplementation * pThis);
void __thiscall DrawScrollbar(::ListBoxImplementation * pThis);
void __thiscall AddItem(::ListBoxImplementation * pThis, uint16_t * wszLine0, uint16_t * wszLine1, uint16_t * wszLine2, uint16_t * wszLine3, uint16_t * wszLine4, uint16_t * wszLine5, uint32_t dwItemData, int nColor, BOOL bUseDefaultColor, int nFont);
int __thiscall OnMouseWheel(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::ListBoxImplementation * pThis);
uint32_t __thiscall GetItemUserData(::ListBoxImplementation * pThis, int nIndex);
void __thiscall Draw(::ListBoxImplementation * pThis);
int __thiscall OnMouseDown(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ListBoxImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
::ListBoxImplementation * __thiscall ScalarDeletingDestructor(::ListBoxImplementation * pThis, uint32_t nFlags);
} // namespace D2Client::UI::ListBox::ListBoxImplementation
namespace D2Client::UI::ListBox::ListBoxWrapper {
::ListBoxWrapper * __thiscall ScalarDeletingDestructor(::ListBoxWrapper * pThis, uint32_t nFlags);
int __thiscall OnDownArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::ListBoxWrapper * pThis);
void __thiscall Draw(::ListBoxWrapper * pThis);
void __thiscall AddItem(::ListBoxWrapper * pThis, uint16_t * wszLine0, uint16_t * wszLine1, uint16_t * wszLine2, uint16_t * wszLine3, uint16_t * wszLine4, uint16_t * wszLine5, uint32_t dwItemData, int nColor, BOOL bUseDefaultColor, int nFont);
uint32_t __thiscall GetItemUserData(::ListBoxWrapper * pThis, int nIndex);
int __thiscall GetItemCount(::ListBoxWrapper * pThis);
void __thiscall Clear(::ListBoxWrapper * pThis);
int __thiscall OnMouseWheel(::ListBoxWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
} // namespace D2Client::UI::ListBox::ListBoxWrapper
namespace D2Client::UI::Spinner::SpinnerImplementation {
void __thiscall Draw(::SpinnerImplementation * pThis);
int __thiscall GetValue(::SpinnerImplementation * pThis);
int __thiscall GetRepeatDelta(::SpinnerImplementation * pThis);
int __thiscall OnMouseWheel(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnChar(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::SpinnerImplementation * pThis, struct D2UIMouseMsgStrc * pMsg);
::SpinnerImplementation * __thiscall ScalarDeletingDestructor(::SpinnerImplementation * pThis, uint32_t nFlags);
} // namespace D2Client::UI::Spinner::SpinnerImplementation
namespace D2Client::UI::Spinner::SpinnerWrapper {
::SpinnerWrapper * __thiscall ScalarDeletingDestructor(::SpinnerWrapper * pThis, uint32_t nFlags);
int __thiscall OnMouseWheel(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseDown(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseUp(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnMouseMove(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
void __thiscall Draw(::SpinnerWrapper * pThis);
int __thiscall OnChar(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnDownArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnUpArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnRightArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall OnLeftArrow(::SpinnerWrapper * pThis, struct D2UIMouseMsgStrc * pMsg);
int __thiscall GetValue(::SpinnerWrapper * pThis);
int __thiscall GetRepeatDelta(::SpinnerWrapper * pThis, int nUnused);
} // namespace D2Client::UI::Spinner::SpinnerWrapper
namespace D2Client::UI::ui {
void __stdcall ControlConfigCalcColumnBounds();
void __stdcall DrawConfigControlsMenu();
} // namespace D2Client::UI::ui

extern int gnScaleFactor;
extern RGBQUAD nColor;
extern D2SoundsTxt * pTxtSounds;
namespace D2Client::GAME::Game {
extern char gszTypeNameSGameData[16];
} // namespace D2Client::GAME::Game
namespace D2Client::NPC {
extern struct D2NpcMenuOptions D2NpcMenuOptions[48];
} // namespace D2Client::NPC
namespace D2Client::UI::Chat {
extern int gnLanguageCode;
} // namespace D2Client::UI::Chat
namespace D2Client::UI::Inv {
extern uint32_t nScreenMode;
} // namespace D2Client::UI::Inv
namespace D2Client::UI::npcmenu {
extern uint16_t nMercNameId;
} // namespace D2Client::UI::npcmenu
namespace D2Client::UNIT::CUnit {
extern D2UnitStrc * pPlayerUnit;
} // namespace D2Client::UNIT::CUnit
namespace D2Client::Waypoint {
extern D2WaypointStrc * pWaypoint;
} // namespace D2Client::Waypoint

namespace D2Client::Archive {
#ifndef D2_DEFINED_INLINE_ClearList
#define D2_DEFINED_INLINE_ClearList
__attribute__((noinline)) inline void __fastcall ClearList(StormLinkedListStrc * nList) {
    StormLinkStrc** pPrevLink;
    StormLinkStrc* pNode;
    while (true) {
      StormLinkStrc* pNext;
      pNode = (intptr_t)(StormLinkStrc*)nList->head.pNext > 0 ? (StormLinkStrc*)nList->head.pNext : 0;
      if (!pNode) {
        break;
      }

      pNext = pNode->pPrevLink;
      if (pNext) {
        pPrevLink = (StormLinkStrc**)D2_StormNextLink(pNode, -1);
        *pPrevLink = pNext;
        pNode->pPrevLink->pNext = pNode->pNext;
        pNode->pPrevLink = 0;
        pNode->pNext = 0;
      }
    }
}
#endif
} // namespace D2Client::Archive
