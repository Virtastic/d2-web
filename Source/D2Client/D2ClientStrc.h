#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PacketListStrc;
struct D2RoomStrc;
struct D2SaveFileHeaderStrc;
struct D2UnitStrc;
struct SGAMEDATA;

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
#ifndef D2_DEFINED_D2ClientVisibilityEntryStrc
#define D2_DEFINED_D2ClientVisibilityEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClientVisibilityEntryStrc {
    uint8_t nUnitType;
    uint32_t nUnitGUID;
    uint16_t nX;
    uint16_t nY;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ClientVisibilityEntryStrc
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
#ifndef D2_DEFINED_D2ClientVisibilityBufferStrc
#define D2_DEFINED_D2ClientVisibilityBufferStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ClientVisibilityBufferStrc {
    uint8_t abHeader[4];
    D2ClientVisibilityEntryStrc aEntries[55];
    uint8_t field_0x1f3;
    uint32_t nCount;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ClientVisibilityBufferStrc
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