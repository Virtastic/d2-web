#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
typedef uint32_t eD2ArenaFlags;
typedef uint8_t eD2HostGameType;
typedef uint8_t eD2PlayerClassID;

#ifndef D2_DEFINED_D2GSMsg67GameLogonSPStrc
#define D2_DEFINED_D2GSMsg67GameLogonSPStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GSMsg67GameLogonSPStrc {
    uint8_t nOpcode; // 0x67
    char szGameName[16];
    eD2HostGameType eHostGameType;
    eD2PlayerClassID ePlayerClass;
    uint8_t nTemplate;
    uint8_t nDifficulty;
    char szCharName[16];
    uint16_t nArena;
    eD2ArenaFlags eArenaFlags;
    uint8_t nArenaReserved1;
    uint8_t nArenaReserved2;
    uint8_t nLanguageCode; // SetupGameChecks requires < 0xF
}; D2_PACKED_END

#endif // D2_DEFINED_D2GSMsg67GameLogonSPStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GSMsg68GameLogonMultiStrc {
    uint8_t nOpcode; // 0x68
    uint32_t dwGameHash;
    uint16_t nGameToken;
    uint8_t nCharClass;
    uint32_t dwClientVersion; // IsTokenFirstGame rejects anything but 0xE
    uint8_t field_0xc;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint8_t field_0x10;
    uint8_t field_0x11;
    uint8_t field_0x12;
    uint8_t field_0x13;
    uint8_t nLanguage;
    char szCharName[16];
}; D2_PACKED_END

#ifndef D2_DEFINED_D2GSMsg6CUploadSaveStrc
#define D2_DEFINED_D2GSMsg6CUploadSaveStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GSMsg6CUploadSaveStrc {
    uint8_t nOpcode; // 0x6C
    uint8_t nChunkSize;
    uint32_t nTotalSize; // halts if >= 0x2000
    uint8_t aData[0]; // nChunkSize bytes
}; D2_PACKED_END

#endif // D2_DEFINED_D2GSMsg6CUploadSaveStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2GSMsg6DPingStrc {
    uint8_t nOpcode; // 0x6D
    int32_t nPingTime;
    int32_t nSeqNum;
}; D2_PACKED_END

union D2GSGameSetupMsgUnion {
    uint8_t nOpcode;
    D2GSMsg67GameLogonSPStrc sGameLogonSP;
    D2GSMsg68GameLogonMultiStrc sGameLogonMulti;
    D2GSMsg6CUploadSaveStrc sUploadSave;
    D2GSMsg6DPingStrc sPing;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSClientMsgEnvelopeStrc {
    uint32_t nClientId;
    D2GSGameSetupMsgUnion uMsg; // packed client message, opcode first
}; D2_PACKED_END

namespace D2Game::GAME::CCmd {

// D2GS server-side dispatcher for the
// game-setup / session control packet family (opcodes 0x67..0x70, indexed by pPacket[1]-0x67). Reads the
// client id from pPacket[0] and routes: 0=GAMELOGON_SP (single-player create via CreateSingleplayerGame),
// 1=GAMELOGON_MULTI (token-first-game anti-cheat check, IsValidChecks then SrvJoinGame), 2=LEAVEGAME,
// 3=REQUESTHOSTEDGAMES, 4=JOINGAME (SrvJoinAct), 5=UPLOADSAVE (halts unrecoverably if save size >0x1fff),
// 6=PING (SendPong), 7=FINDME_6E, 9=force-disconnect (sets QServer nForceTimeoutDisconnect). Most branches
// gate the action behind a per-command validity/allowed check. Returns via Fog::Debug::GuardStack. pCritSec
// is the clients-list critical section (released on the force-disconnect path).
void __fastcall ProcessClientMessageGameSetup(struct D2GSClientMsgEnvelopeStrc * pPacket, int32_t nPacketSize);
void __fastcall ProcessClientMessage(char * pBytes, uint32_t nSize);
// 1 internal function (defined in .cpp)

} // namespace D2Game::GAME::CCmd