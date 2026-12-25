#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Automap.h"
#include "Source/Storm/H/stpl.h"

// Forward declarations
struct D2BattleNetEventCallbackTable;
struct D2ClientStrc;
struct D2GSMsg67GameLogonSPStrc;
struct D2GSMsg6CUploadSaveStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2ArenaFlags;
typedef uint32_t eD2UnitStat;
typedef uint32_t eD2UnitType;
typedef uint8_t eD2PlayerClassID;
#ifndef D2_DEFINED_FN_fpForEachClientFn
#define D2_DEFINED_FN_fpForEachClientFn
typedef void (__fastcall *fpForEachClientFn)(struct D2ClientStrc * pClient, void * pContext);
#endif

#ifndef D2_DEFINED_D2BNetSystemInfoStrc
#define D2_DEFINED_D2BNetSystemInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BNetSystemInfoStrc {
    uint32_t adwHeader[10]; // copied to packet FF01
    char szCompilationData[128]; // at most 0x80 characters
    uint32_t dw0xA8;
    uint32_t dw0xAC;
    uint32_t dw0xB0;
    uint32_t dw0xB4;
    uint32_t dw0xB8;
    uint32_t dw0xBC;
    uint32_t dw0xC0;
    uint32_t dw0xC4;
    uint32_t dw0xC8;
    uint32_t dw0xCC;
    uint32_t dw0xD0;
    uint16_t w0xD4;
    uint32_t adw0xD6[5]; // unaligned
    uint16_t w0xEA; // not read here
    uint32_t dw0xEC;
    int32_t aSomeInts[8];
    uint32_t dw0x110;
}; D2_PACKED_END

#endif // D2_DEFINED_D2BNetSystemInfoStrc
struct D2Game_Line0x13af {
    int32_t nValue;
    int32_t nWins;
    int32_t nLosses;
    uint8_t pad[128];
    struct D2Game_Line0x13af * pNext;
};

#ifndef D2_DEFINED_D2SCmdSystemMsgStrc
#define D2_DEFINED_D2SCmdSystemMsgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSystemMsgStrc {
    uint8_t nPacketId;
    uint8_t nMessageType;
    uint8_t nColor;
    uint32_t nMessageValue;
    uint8_t nArgTypes;
    char szName1[16];
    char szName2[16];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdSystemMsgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PacketD2GS_SC_0xFFFD {
    uint8_t nPacketSubType;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint8_t field4_0x4;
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
    uint8_t field_0x14;
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint8_t field_0x18;
    uint8_t field_0x19;
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    uint8_t field_0x1c;
    uint8_t field_0x1d;
    uint8_t field_0x1e;
    uint8_t field_0x1f;
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    char szCompilationData[128];
    uint8_t field_0xa9;
    uint8_t field_0xaa;
    uint8_t field_0xab;
    uint8_t field_0xac;
    int field46_0xad;
    uint8_t field_0xb1;
    uint8_t field_0xb2;
    uint8_t field_0xb3;
    uint8_t field_0xb4;
    int field51_0xb5;
    uint8_t field_0xb9;
    uint8_t field_0xba;
    uint8_t field_0xbb;
    uint8_t field_0xbc;
}; D2_PACKED_END

struct D2PlayerMessageThreadArgsStrc {
    int32_t nGameToken;
    int32_t nClientId;
    char szMessage[256];
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerGameStatsStrc {
    uint32_t nServerToken;
    int32_t nSeedLow; // pGame->pInitSeed.nSeedLow
    int32_t nClientCount;
    int32_t nPlayerCount; // unit-list bucket 0
    int32_t nMonsterCount; // unit-list bucket 1
    int32_t nObjectCount; // unit-list bucket 2
    int32_t nMissileCount; // unit-list bucket 3
    int32_t nItemCount; // unit-list bucket 4
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    int32_t dwSpawnedPlayers;
    int32_t dwSpawnedMonsters;
    int32_t dwSpawnedObjects;
    int32_t dwSpawnedMissiles;
    int32_t dwSpawnedItems;
    int32_t dwSpawnedTiles;
    uint32_t aPathPct[5]; // nPathCount[2,5,6,1,15]*100/nPathCountCount
    int32_t nPathSampleCount;
    int32_t nGameFrameDiv100; // dwGameFrame/100
    uint32_t nUptimeMinutes; // (GetTickCount()-dwStatsTick)/60000
    int32_t dwCycleLastSecond;
    char szGameName[16];
    char szPassword[16];
    char szDescription[32];
    uint8_t nTemplateLevel;
    uint8_t nReserved;
    uint8_t nLadder;
    uint8_t field_0xa7;
    eD2ArenaFlags eArenaFlags;
    struct D2PoolManagerStrc * pMemoryPool;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2QServerUnitRecordStrc {
    eD2UnitType eUnitType; // unit type
    int32_t nClassId;
    uint32_t nUnitGUID;
    uD2UnitMode eAnimMode;
    int32_t nPosX; // static path X, or DynamicPath::GetXPos
    int32_t nPosY;
    eD2UnitType eOwnerType;
    uint32_t nOwnerGUID;
    uint32_t field_0x20; // never written
    char szCharName[16]; // player units only; zeroed at [0] otherwise
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2PacketD2GS_SC_0xFF01 {
    D2PacketD2GS_SC_0xFFFD sHead;
    uint8_t field_0xbd;
    uint8_t field_0xbe;
    uint8_t field_0xbf;
    uint8_t field_0xc0;
    int aSomeInts[8];
    uint8_t field_0xe1;
    uint8_t field_0xe2;
    uint8_t field_0xe3;
    uint8_t field_0xe4;
    uint8_t field_0xe5;
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t field_0xe8;
    int field14_0xe9;
    int field15_0xed;
    int field16_0xf1;
    short field17_0xf5;
    int field18_0xf7;
    int field19_0xfb;
    int field20_0xff;
    int field21_0x103;
    int field22_0x107;
    uint8_t field_0x10b;
    uint8_t field_0x10c;
    uint8_t field_0x10d;
    uint8_t field_0x10e;
    uint8_t field_0x10f;
    uint8_t field_0x110;
    uint8_t field_0x111;
    uint8_t field_0x112;
    int field31_0x113;
    uint8_t field_0x117;
    uint8_t field_0x118;
    uint8_t field_0x119;
    uint8_t field_0x11a;
    char nZeroed[74];
}; D2_PACKED_END

namespace D2Game::GAME::Server {

void __stdcall InitServer();
void __stdcall GetUnitList(uint16_t nServerId, struct D2Game_Line0x13af * pStatRoot, uint32_t nUnitId);
void __stdcall ShutdownServer();
int __stdcall FreeServer();
void __stdcall QServerSetGlobalInstance(TSExportTableSync<::SGAMEDATA, struct HSGAMEDATA__*, struct HSGAMEDATALOCK__*, CCritSect, 0>* pQServerState, void * pInitState);
void __stdcall SetForcedGameSeed(uint32_t dwForcedSeed);
#if D2_TARGET_SERVER
// For the dedicated server's host (OpenD2/Server): what the original game has as constants.
// The interval of the mid-game save (sUpdateClients: SaveAllPlayers every 8192 game frames, about
// five and a half minutes); 0 restores 8192.
void __stdcall SetServerSaveIntervalFrames(uint32_t nFrames);
// How long an empty game is kept before QServerDispatchAndCleanup destroys it, in milliseconds
// (300000); 0 restores 300000.
void __stdcall SetServerEmptyGameIdleMs(uint32_t nMilliseconds);
// Whether QServerDispatchAndCleanup keeps its other rule, which destroys at once an empty game 1500
// to 7500 frames old (one to five minutes): on, as the original game, until a host turns it off; off, the idle
// time alone closes an empty game.
void __stdcall SetServerYoungGameRule(BOOL bOn);
// Why the engine refused a join, as the host's hook hears it: below 0x100 the reason of the 0xB4
// the client was sent (ServerCmd::SendConnectionRefused); from 0x100 the game logon's check that
// failed (IsValidChecks), after which the client is sent nothing.
enum eServerJoinRefusal {
    SERVER_JOIN_REFUSED_NAME_LENGTH = 0x101,       // the name is empty, or 16 characters or more
    SERVER_JOIN_REFUSED_LANGUAGE = 0x102,          // a language code of 14 or more
    SERVER_JOIN_REFUSED_CONNECTION_IN_USE = 0x103, // the connection already plays a character
    SERVER_JOIN_REFUSED_NAME_IN_USE = 0x104,       // a character of that name is on the server
    SERVER_JOIN_REFUSED_NO_GAME = 0x105,           // no game has the token
    SERVER_JOIN_REFUSED_CLASS = 0x106,             // a class of 7 or more
    SERVER_JOIN_REFUSED_NAME_CHARACTERS = 0x107,   // a character a name may not have
    SERVER_JOIN_REFUSED_REALM = 0x108,             // the realm's fpFindPlayerToken said no
};
// The hook: the client, the game token it asked for (0 where the engine does not have it at hand),
// the name it sent (null likewise) and the reason. Called on the thread that refused the join.
typedef void (__fastcall * ServerJoinRefusedHook)(int32_t nClientId, uint16_t nGameToken, const char * szCharName, int32_t nReason);
extern ServerJoinRefusedHook gpfnServerJoinRefusedHook;
// A game logon asks for a name a client still holds. In the original game it is refused (NAME_IN_USE), and a
// character that just left (its connection closed) cannot come back until the engine's timeout
// ends the seat it left behind, a second or two later. The host's hook says whether the join is
// one it vouches for (the realm issued it); then a seat whose connection is gone is ended as that
// timeout ends it (ReleaseStaleSeat) and the logon goes on. A seat whose connection is still open
// is never ended: that is a second login of a character being played. Null: refused, as in the original game.
typedef int32_t (__fastcall * ServerStaleSeatHook)(const char * szCharName);
extern ServerStaleSeatHook gpfnServerStaleSeatHook;
// Ends the seat szCharName holds when its client's connection is gone: DisconnectClient under the
// game's lock, which saves the character and tells the others it left. Returns 1 when a seat was
// ended, 0 when nobody holds the name, its connection is open, or its game is gone.
BOOL __fastcall ReleaseStaleSeat(const char * szCharName);
// A player's chat line, as ReceiveChatMessage has checked it and before anyone hears it: the
// game, the speaker's unit, the line and the whisper's target ("" for a line to the game).
// Nonzero: the host took the line and nobody hears it. Null: every line goes on, as in the original game.
typedef int32_t (__fastcall * ServerChatHook)(::SGAMEDATA * pGame, D2UnitStrc * pUnit, const char * szText,
                                              const char * szWhisperTo);
extern ServerChatHook gpfnServerChatHook;
// A character from the realm loaded (LoadPlayerFromNetworkSave), before anyone in the game is told
// of the player: the host may set the client's guild tag and flags. The save sets them only in the
// format older than 1.10's (OldSaveGameLoadingPart); a 1.10+ save leaves them empty. Null: as in the original game.
typedef void (__fastcall * ServerGuildHook)(D2ClientStrc * pClient);
extern ServerGuildHook gpfnServerGuildHook;
// Milliseconds until SrvProcessAllGames runs its next frame (0: due now), -1 before its first
// call: the dedicated server's loop sleeps that long instead of a fixed time.
int32_t __stdcall ServerMsToNextFrame();
// ServerMsToNextFrame's answer for the clock nNow and the frame clock nLastUpdateTick, both in
// SrvProcessAllGames' 31-bit milliseconds, and the frame period nPeriod: -1 while the clock or
// the period is still 0, and never more than one period.
int32_t ServerMsToFrame(uint32_t nNow, uint32_t nLastUpdateTick, uint32_t nPeriod);
#endif
// The buffer HandleAnyIncomingPacket takes a queued packet into: [client id u32][packet].
// The longest packet the framing accepts is 0x204. The original game has 512 here, which cuts one of 509 to
// 516 bytes and leaves a chat message without its NULs, read on past the buffer.
constexpr int32_t kClientPacketBufferSize = 4 + 0x204;
void HandleAnyIncomingPacket();
void __fastcall Unlock(::SGAMEDATA * pGame);
void __stdcall InitStartingAct(int nAct);
void __stdcall QServerShutdownAllGames();
int32_t __stdcall GetUnitCountByServerId(uint16_t nServerId);
int32_t __stdcall SrvProcessAllGames(int32_t bLimitFrameSkip);
int32_t __stdcall QServerDispatchAndCleanup(uint32_t * pTokenCursor, int32_t bForceDispatch);
int __stdcall QServerInitServerState();
void __stdcall NoOp1();
void __stdcall NoOp2();
bool __stdcall ReturnTrue(int nUnused);
int __fastcall GetBits12To14(int nValue);
int __fastcall Add0xD0(int nValue);
void SrvLog(int32_t nLogCategory, char * szText, ...);
void __stdcall NoOpTwoArgs1(uint32_t dwUnused, uint32_t dwUnused2);
void __stdcall NoOpTwoArgs2(uint32_t dwUnused, uint32_t dwUnused2);
void __stdcall NoOpFourArgs1(uint32_t dwUnused, uint32_t dwUnused2, uint32_t dwUnused3, uint32_t dwUnused4);
uint32_t __stdcall ReturnZero1();
uint32_t __stdcall ReturnZero2();
uint32_t __stdcall ReturnZero3();
uint8_t * __stdcall GetZeroByte1();
uint8_t * __stdcall GetZeroByte2();
void __stdcall NoOpFourArgs2(uint32_t dwUnused, uint32_t dwUnused2, uint32_t dwUnused3, uint32_t dwUnused4);
int GetActiveGameCount();
uint32_t __fastcall IsTokenValid(uint16_t nToken);
void __stdcall InitAsBnetServer(struct D2BattleNetEventCallbackTable * pBnetCallbacks);
void __stdcall QServerPutNewGameOnTokenList(uint32_t dwGameToken, uint16_t nToken);
uint16_t __stdcall QServerGenerateToken();
void __fastcall LoadActAndSetState2(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
BOOL __fastcall InitGameChecks(int32_t nClientID2, struct D2GSMsg67GameLogonSPStrc * pMsg);
void __fastcall SendPong(uint32_t nClientID, int32_t nPingTime, int32_t nSeqNum, uint32_t dwPingData);
void __fastcall BroadcastPlayerJoin(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
void __fastcall BroadcastPlayerLeave(::SGAMEDATA * pGame, struct D2ClientStrc * pClient);
uint32_t __fastcall IsClientAllowedToJoin(uint32_t nClientID);
BOOL __fastcall IsValidChecks(int32_t nClientID, uint16_t nGameToken, uint8_t charClass, char * pPlayerName, uint32_t gameHash, char * byRef1, uint32_t * byRef2, uint8_t language, uint32_t * byRef3, uint32_t * byRef4, uint32_t * byRef5, uint32_t * byRef6, uint32_t dwUnused);
void __fastcall DestroyGame(uint32_t nGameToken, ::SGAMEDATA * pGame);
uint32_t __fastcall IsClientAllowedToLeave(uint32_t nClientId);
void __fastcall SavePlayerOnCleanUp(struct D2ClientStrc * pClient, ::SGAMEDATA * pGame);
void __fastcall SaveAllPlayers(::SGAMEDATA * pGame);
void __fastcall DisconnectClient(::SGAMEDATA * pGame, struct D2ClientStrc * pClient, uint8_t nDisconnectReason);
BOOL __fastcall FindMe6EHandler(int32_t nClientId);
void __fastcall ProcessClientMessageSystem(uint8_t * pBytes, int32_t iSize);
void __fastcall SetSomeRoomFlags(::SGAMEDATA * pGame, struct D2RoomStrc * pRoom);
void __stdcall FreeIdleRooms(::SGAMEDATA * pGame);
void __stdcall CheckClientTimeouts(::SGAMEDATA * pGame, int * pbAnyDisconnected);
void __fastcall UpdateActEnvironments(::SGAMEDATA * pGame);
void __fastcall ServerGameLoop(::SGAMEDATA * pGame);
BOOL __fastcall IsHostedGamesRequestAllowed(uint32_t nClientId);
BOOL __fastcall IsUploadedSaveAllowed(uint32_t nClientId);
BOOL __fastcall ReceiveUploadedSave(uint32_t nClientId, struct D2GSMsg6CUploadSaveStrc * pMsg);
uint32_t __stdcall ReturnArgument(uint32_t dwValue);
void __fastcall GetPlayerClassName(char * szText, int32_t nId);
void __fastcall MonsterIdToName(char * szText, int32_t nId);
void __fastcall ObjectIdToName(char * szText, int32_t nId);
void __fastcall ItemIdToName(char * szText, int32_t nId);
void __fastcall MissileIdToname(char * szText, int32_t nId);
void __fastcall ForEachClient(::SGAMEDATA * pGame, fpForEachClientFn fpFunction, void * pUnit);
void __stdcall LeaveCriticalSectionLastGameServer();
void __stdcall SetFrameRate(int32_t nFrameRate);
void __fastcall RemoveObject(struct D2ClientStrc * pClient, struct D2UnitStrc * pUnit);
void __fastcall RemoveObjects(struct D2UnitStrc * pUnit, ::SGAMEDATA * pGame);
uint32_t __stdcall ReturnZero4();
uint32_t __stdcall ReturnZero5();
uint32_t __stdcall ParamIsOne(int32_t nCompareValue);
BOOL __fastcall QServerHasActiveTaskQueue(uint8_t * pObject);
void __fastcall SendSaveFileToClient(::SGAMEDATA * pGame);
void __fastcall FlushAllClientPackets(::SGAMEDATA * pGame, int32_t nUnused);
void __fastcall QServerDestroyGameByToken(uint32_t nToken);
::SGAMEDATA * __fastcall QServerFindAndLockGame(uint32_t nToken);
void __stdcall RequestHostedGames(void * pClientId);
void __fastcall RequestHostedGames2(int32_t nClientId);
int32_t __stdcall QServerCountExpansionGames();
void __stdcall QServerGetGameListByPlayerCount(short * pHistogramOut, int32_t nMaxPlayers);
void __stdcall QServerGetGameListByAge(short * pHistogramOut, int32_t nMaxMinutes);
uint32_t __stdcall QServerGetClientCountByServerId(uint16_t nServerId);
BOOL __stdcall QServerExportGameStats(uint16_t nServerId, struct D2QServerGameStatsStrc * pStats);
int32_t __stdcall QServerFillServerTokenArray(uint16_t * pOutArray, int32_t nMaxCount);
int32_t __stdcall QServerExportUnitListByServerId(uint32_t nServerId, struct D2QServerUnitRecordStrc * pOutBuffer, int32_t nMaxCount);
int32_t __stdcall QServerFindUnitsAndExportByServerId(uint16_t nServerId, int32_t nCount, struct D2QServerUnitRecordStrc * pUnitTypes, uint32_t * pClassIds, void * pOutBuffer);
void __stdcall QServerCountObjectsAndPlayersAllGames(int32_t * pBucketCountdown);
void __stdcall QServerBroadcastPlayerMessage(int32_t nMsgType, uint32_t dwEventPayload, char * pszMessage);
void __stdcall QServerBroadcastChatByServerId(uint16_t nServerId, char * pMessageBuffer);
::SGAMEDATA * __stdcall QServerGetFirstActiveGame();
// lpStartAddress parameter of CreateThread
DWORD __stdcall QServerPlayerMessageThread(struct D2PlayerMessageThreadArgsStrc * lpThreadParam);
uint32_t __fastcall QServerFindGameTokenByName(char * szGameName);
uint32_t __stdcall QServerGetFirstActiveGameSeed();
BOOL __fastcall CheckIfGameNameExistsSafely(char * szGameName);
void __fastcall SetGameName(::SGAMEDATA * pGame, char * szGameName, uint32_t dwFlags);
void __fastcall SrvJoinGame(int32_t nClientId, uint16_t nGameToken, uint8_t byCharClass, char * szPlayerName, uint32_t dwCharFlags, char * pAccountName, uint32_t dwRealmData, uint8_t byLanguage, uint32_t dwCharData1, uint32_t dwCharData2, uint32_t dwCharData3, uint32_t dwCharData4, uint32_t dwCharData5);
::SGAMEDATA * __fastcall FindGameByClientId(int32_t nClientId);
void __stdcall QServerClientDisconnectCallback(int32_t nClientId, char * szFile, int32_t nLine);
void __fastcall SrvJoinAct(int32_t nClientId);
void __fastcall QServerAlternativeDisconnect(uint32_t nClientId, uint32_t nDisconnectReason);
BOOL __stdcall QServerDisconnectClientByName(char * szClientName, uint32_t nReason);
void __fastcall LeaveServer2(uint32_t nClientId, int32_t bBroadcastLeave);
// Removes a client from the server by token, cleaning up their connection state.
void __fastcall LeaveServer(::SGAMEDATA * pQServer, struct D2ClientStrc * nClientToken);
uint32_t __stdcall OnDatabaseCharacterReceived(uint32_t nClientId, void * pSaveData, uint16_t nChunkSize, uint16_t nTotalSize, int32_t nCsResult, uint32_t dwCharFlags, int * pFileTimeData, uint32_t dwPlayerData);
uint32_t __stdcall CreateBattleNetGame(char * szGameName, char * szGamePassword, char * szGameDescription, eD2ArenaFlags flags, uint8_t bTemplate, uint8_t bReserved, uint8_t bLadder, uint16_t * pServerTokenOut);
void __fastcall CreateSingleplayerGame(int32_t nClientId, char * szGameName, eD2HostGameType neD2HostGameType, eD2PlayerClassID ePlayerClass, char * szCharName, int32_t nArena, eD2ArenaFlags eArenaFlags, uint8_t nTemplate, uint8_t nArenaReserved1, uint8_t nArenaReserved2, uint8_t nDifficulty, uint8_t nLanguageCode, uint32_t dwUnused, uint32_t dwUnused2);
void __fastcall SetStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nValue);
BOOL __fastcall QServerHasActiveTaskQueue2(uint8_t * pObject);
BOOL __fastcall QServerHasActiveTaskQueue3(uint8_t * pObject);
uint32_t __fastcall RawNext(void * pLink);
void StaticInitFramesTimeBetweenFrames();
// 16 internal functions (defined in .cpp)

} // namespace D2Game::GAME::Server