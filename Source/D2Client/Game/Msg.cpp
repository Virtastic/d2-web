#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/SCmd.h"
#include "Source/D2Client/UI/Chat.h"
#include "Source/D2Client/UI/Draw.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Net/D2Net.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Game/Game.data.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

static uint32_t gnLoadingProgressRatio = 0;

namespace D2Client::GAME::Msg {

void __stdcall SendPacket0x3f0x1a() {
    D2GSSendShort('?', 0x1a);
}

// Client-side sender for opcode 0x67 (game join/create handshake). Fills D2CltSysNewGameStrc with game name,
// game type (SP/open-bnet/LAN/open), char class (or arena default), language code, arena flags (initialising
// to ClientUpdate|Expansion if zero), difficulty, and saved character name, then dispatches via
// SendPacketAfterChecks.
void __fastcall SendCreateGame(char * szGameName, uint32_t nArenaFlags) {
    D2CltSysNewGameStrc packet;
    packet.nId = 0x67;
    Storm::Source::SSTR::SStrCopy(packet.szGameName, szGameName, 0x7fffffff);
    switch (geGameType) {
      case GAMETYPE_SINGLEPLAYER:
        {
          packet.nGameType = 3;
          break;
        }
      case GAMETYPE_OBNET_HOST:
        {
          packet.nGameType = 1;
          break;
        }
      case GAMETYPE_LAN_HOST:
        {
          packet.nGameType = 2;
          break;
        }
      default:
        {
          packet.nGameType = 0;
        }
    }

    uint32_t bIsArena = IsArenaMode();
    if (bIsArena) {
      eD2PlayerClassIDDWORD eCharClass;
      eCharClass = GetDefaultCharClass();
      packet.nCharClass = (uint8_t)eCharClass;
    } else {
      packet.nCharClass = nD2PlayerClassID;
    }

    bIsArena = D2Lang::StrTable::strtable::GetLanguageCode();
    packet.nLanguageCode = (uint8_t)bIsArena;
    if (!ClientModeInGame::D2IniData_client->eArenaFlags) {
      ClientModeInGame::D2IniData_client->eArenaFlags = ARENAFLAG_ClientUpdate;
      ClientModeInGame::D2IniData_client->eArenaFlags |= ARENAFLAG_Expansion;
    }

    packet.wUnused = ClientModeInGame::D2IniData_client->wArenaReserved;
    packet.ArenaFlags = ClientModeInGame::D2IniData_client->eArenaFlags;
    packet.nTemplate = ClientModeInGame::D2IniData_client->nArenaTemplate;
    packet.nUnused2B = ClientModeInGame::D2IniData_client->nArenaReserved1;
    packet.nUnused2C = ClientModeInGame::D2IniData_client->nArenaReserved2;
    packet.nDifficulty = ClientModeInGame::D2IniData_client->nDifficulty;
    Storm::Source::SSTR::SStrCopy(packet.szCharName, D2Game::Save::szSaveCharacterName, 0x7fffffff);
    D2Net::SRC::Client::SendPacketAfterChecks(0x2e, 0, (char*)&packet);
}

void __stdcall SendEnterGameEnvironment() {
    char nOpcode = 0x6b;
    D2Net::SRC::Client::SendPacketAfterChecks(sizeof(nOpcode), 0, &nOpcode);
}

// Client-side keep-alive ping sender. Throttled to once per 5 seconds (gdwLastPingSentTick). Computes an
// anti-cheat/Warden checksum by reading 2 bytes each from two offsets in a named module via
// ReadProcessMemory; sends packet 0x6D containing the current tick, the computed checksum (obfuscated), and
// half the game data delay. Updates gnPacketSendCount_0x69 and _gbNetworkPacketSyncFlag after send.
void __stdcall SendPing() {
    static unsigned int gdwLastPingSentTick;

    uint32_t nWardenChecksum;
    D2CltSysHeartbeatStrc packet;
    char szModuleName[9];
    *(uint32_t*)(char*)&szModuleName = Game::gClientGameData.gnWardenChecksumModuleName * 0x470e31c1;
    *(uint32_t*)&szModuleName[4] = Game::gClientGameData.gnWardenChecksumAddr2 * 0x470e31c1;
    szModuleName[8] = '\0';
    nWardenChecksum = (char)*(uint32_t*)(char*)&szModuleName != '\0';

    DWORD dwTick = GetTickCount();
    if (dwTick - gdwLastPingSentTick < 5000) {
      return;
    }

    gdwLastPingSentTick = dwTick;
    packet.nId = 0x6d;
    packet.nTickCount = GetTickCount();
    packet.nDelay = Game::GetAveragePing() >> 1;
    packet.nWardenOrZero = nWardenChecksum ? 0xd498e7cc : 0;
    D2Net::SRC::Client::SendPacketAfterChecks(0xd, 0, (char*)&packet);
}

// Takes no parameter.
void __stdcall SendLeaveGame() {
    D2BNetClientCallbacksStrc* pCallbacks;
    char nOpcode = 0x69;
    D2Net::SRC::Client::SendPacketAfterChecks(sizeof(nOpcode), 0, &nOpcode);
    if (geGameType != GAMETYPE_SINGLEPLAYER && geGameType != GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      if (geGameType == GAMETYPE_OBNET_HOST) {
        goto send_keepalive;
      }
      if (geGameType != GAMETYPE_OBNET_JOIN && geGameType != GAMETYPE_LAN_HOST && geGameType != GAMETYPE_LAN_JOIN) {
        D2CLIENT_ExitVar3 = 1;
        Game::ServerLoadingComplete = 0;
        D2GS_Connected = 0;
      }
    }
    if (geGameType != GAMETYPE_OBNET_HOST && geGameType != GAMETYPE_OBNET_JOIN) {
      return;
    }

    send_keepalive:
    pCallbacks = ClientModeInGame::GetBNetClientCallbacks();
    if (!pCallbacks) {
      return;
    }

    pCallbacks->pfnSendKeepAlive();
}

void __fastcall SendGameLogon(int16_t nGameToken, int32_t nGameHash) {
    D2CltSysJoinGameStrc packet;
    packet.nId = 0x68;
    packet.nGameHash = nGameHash;
    packet.nGameToken = nGameToken;
    D2BNetClientCallbacksStrc* pVersionInfo = Game::GetBNetClientCallbacks();
    packet.nVerByte = pVersionInfo->pfnGetGameVersion();
    BOOL bIsExpansion = Fog::D2CheckExpansionGame();
    packet.nVersionConstant = bIsExpansion ? 0xed5dcc50 : 0x2185edd6;
    packet.nConstant = -0x6e5ae64a;
    uint32_t nLangOrArena = D2Lang::StrTable::strtable::GetLanguageCode();
    packet.nLanguageCode = (uint8_t)nLangOrArena;
    nLangOrArena = IsArenaMode();
    if (nLangOrArena) {
      eD2PlayerClassIDDWORD eCharClass;
      eCharClass = GetDefaultCharClass();
      packet.nCharClass = (uint8_t)eCharClass;
    } else {
      packet.nCharClass = nD2PlayerClassID;
    }

    Storm::Source::SSTR::SStrCopy(packet.szCharName, D2Game::Save::szSaveCharacterName, 0x7fffffff);
    D2Net::SRC::Client::SendPacketAfterChecks(0x25, 0, (char*)&packet);
}

void __stdcall SendPacket0x6A() {
    char nOpcode = 0x6a;
    D2Net::SRC::Client::SendPacketAfterChecks(sizeof(nOpcode), 0, &nOpcode);
}

// Reads a character save file (.d2s) from disk into a memory buffer. Constructs the full file path from the
// save directory and character name, opens the file in binary read mode, seeks to end to get file size,
// allocates a client memory buffer of that size, rewinds to start, reads the entire file contents into the
// buffer, and returns the buffer pointer with size written to the output parameter.
static uint8_t * sReadSaveFileToBuffer(uint32_t * pnFileSize) {
    uint32_t nFileSize;
    uint8_t* pBuffer;
    char szFilePath[1024];
    char szFullPath[500];
    if (D2Game::Save::szSaveCharacterName[0] == '\0') {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1eb);
      exit(-1);
    }

    Fog::Source::SFile::GetAndCreateSavePath(szFilePath, 0x400);
    sprintf(szFullPath, "%s%s.d2s", szFilePath, D2Game::Save::szSaveCharacterName);
    FILE* pFile = fopen(szFullPath, "rb");
    if (!pFile) {
      return nullptr;
    }

    int nSeekResult = fseek(pFile, 0, 2);
    if (nSeekResult) {
      fclose(pFile);
      return nullptr;
    }

    nFileSize = ftell(pFile);
    *pnFileSize = nFileSize;
    fseek(pFile, 0, 0);
    pBuffer = (uint8_t*)D2_ALLOC_AT(*pnFileSize, ".\\GAME\\Msg.cpp", 0x1ff);
    fread(pBuffer, *pnFileSize, 1, pFile);
    fclose(pFile);
    return pBuffer;
}

void __fastcall LoadingSetProgressRatio(int32_t nProgress, int32_t nTotal) {
    if (!nTotal) {
      gnLoadingProgressRatio = nTotal;
      return;
    }

    gnLoadingProgressRatio = (nProgress << 8) / nTotal;
}

int __stdcall LoadingGetProgressRatio() {
    return gnLoadingProgressRatio;
}

void __fastcall LoadingAnimateProgressBar(int32_t nCurrentChunk, int32_t nTotalChunks) {
    int nStep;
    nTotalChunks = nTotalChunks * 8;
    nCurrentChunk = nCurrentChunk * 8;
    for (nStep = 0; nStep < 8; nStep++) {
      if (!nTotalChunks) {
        gnLoadingProgressRatio = 0;
      } else {
        gnLoadingProgressRatio = ((nCurrentChunk + nStep) << 8) / nTotalChunks;
      }

      UI::Draw::LoadGame(0);
      Sleep(0xfa);
    }
}

// Sends the player's save file to the game server as a stream of 0x6C (ASCII 'l') packets. Reads the entire
// save buffer via sReadSaveFileToBuffer, then sends it in 255-byte chunks followed by a final tail packet.
// Optionally animates a loading progress bar (bAnimate != 0). Updates gnPacketSendCount_0x69 and the network
// sync flag after each chunk.
void __fastcall SendSaveFile(int32_t bAnimate) {
    D2CltSysOpenCharStrc sPacket;
    uint32_t nFileSize = 0;
    uint8_t* pReadPtr = sReadSaveFileToBuffer(&nFileSize);
    if (!pReadPtr) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x232);
      exit(-1);
    }
    if (bAnimate) {
      LoadingAnimateProgressBar(0, 0);
    }

    uint8_t* pSrcByte = pReadPtr;
    const int nTotalChunks = (int)nFileSize / 0xff;
    for (int nChunkIndex = 0; nChunkIndex < nTotalChunks; nChunkIndex++) {
      sPacket.nId = 'l';
      sPacket.nTotalSize = nFileSize;
      sPacket.nChunkSize = 0xff;
      for (int i = 0; i < 0xff; i++) {
        sPacket.aData[i] = *pSrcByte++;
      }

      D2Net::SRC::Client::SendPacketAfterChecks(0x106, 0, (char*)&sPacket);
      if (bAnimate) {
        LoadingAnimateProgressBar(nChunkIndex, nTotalChunks);
      }
    }

    const int nTailBytes = (int)nFileSize - nTotalChunks * 0xff;
    sPacket.nId = 'l';
    sPacket.nTotalSize = nFileSize;
    sPacket.nChunkSize = (uint8_t)nTailBytes;
    for (int i = 0; i < nTailBytes; i++) {
      sPacket.aData[i] = *pSrcByte++;
    }

    const int nPacketSize = nTailBytes + 7;
    D2Net::SRC::Client::SendPacketAfterChecks(nPacketSize, 0, (char*)&sPacket);
    D2_FREE_AT(pReadPtr, ".\\GAME\\Msg.cpp", 0x262);
    if (!nTotalChunks) {
      gnLoadingProgressRatio = nTotalChunks;
    } else {
      gnLoadingProgressRatio = (nTotalChunks << 8) / nTotalChunks;
    }
}

// Client-side outbound D2GS packet sender. Asserts size < 0x200, copies up to 512 bytes to a stack buffer and
// forwards via SendPacketAfterChecks. Performs a duplicate-suppression throttle keyed on the packet opcode
// (*pBytes): movement-ish opcodes 5-0x11 are dropped if identical to the last sent packet within 0x32ms;
// other opcodes within 0xC8ms; opcode 0x3a always sends. On send, caches the packet in gpLastSentPacketBuffer
// + gdwLastPacketSendTick and bumps gnPacketSendCount_0x69 / network sync flag. Inputs: pBytes (raw packet),
// nSize (length).
static void __stdcall sD2GSSend(uint8_t * pBytes, int32_t nSize) {
    static char gaLastSentPacketBuffer[512] = {};
    static unsigned int gdwLastPacketSendTick;

    if (nSize >= 0x200) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x272);
      exit(-1);
    }

    const DWORD dwTick = GetTickCount();
    switch (*pBytes) {
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
      case 10:
      case 0xc:
      case 0xd:
      case 0xe:
      case 0xf:
      case 0x10:
      case 0x11:
        if (dwTick - gdwLastPacketSendTick < 50 && !::memcmp(gaLastSentPacketBuffer, pBytes, nSize)) {
          return;
        }
        break;

      case 0x3a:
        break;

      default:
        if (dwTick - gdwLastPacketSendTick < 200 && !::memcmp(gaLastSentPacketBuffer, pBytes, nSize)) {
          return;
        }
        break;
    }

    memcpy(gaLastSentPacketBuffer, pBytes, nSize);
    gdwLastPacketSendTick = dwTick;
    char aSendBuffer[512];
    memcpy(aSendBuffer, pBytes, nSize);
    if (D2Net::SRC::Client::SendPacketAfterChecks(nSize, 1, aSendBuffer)) {
    }
}

void __fastcall D2GSSendCmd(uint8_t nOpcode) {
    uint8_t nPacketId = nOpcode;
    sD2GSSend(&nPacketId, 1);
}

void __fastcall D2GSSendShort(uint8_t nPacketId, uint16_t wValue) {
    D2GSPacketClt_CMD_SHORT packet;
    packet.nId = nPacketId;
    packet.wValue = wValue;
    sD2GSSend(&packet.nId, 3);
}

void __fastcall D2GSSendShortShort(uint8_t nPacketId, int16_t nTargetX, int16_t nTargetY) {
    D2GSPacketClt_CMD_SHORT_SHORT packet;
    packet.nId = nPacketId;
    packet.nTargetX = nTargetX;
    packet.nTargetY = nTargetY;
    sD2GSSend(&packet.nId, 5);
}

void __fastcall D2GSSendShortShortShort(uint8_t nPacketId, int16_t nButtonId, int16_t nGoldHi, int16_t nGoldLow) {
    D2GSPacketClt_CMD_SHORT_SHORT_SHORT packet;
    packet.nButtonId = nButtonId;
    packet.nId = nPacketId;
    packet.nGoldHi = nGoldHi;
    packet.nGoldLow = nGoldLow;
    sD2GSSend(&packet.nId, 7);
}

void __fastcall D2GSSendInt(uint8_t nId, int32_t nValue) {
    D2GSPacketClt_CMD_INT sPacket;
    sPacket.nId = nId;
    sPacket.nValue = nValue;
    sD2GSSend(&sPacket.nId, 5);
}

void __fastcall D2GSSendIntInt(uint8_t nPacketId, int32_t nFirst, int32_t nSecond) {
    D2GSPacketClt_CMD_INT_INT sPacket;
    sPacket.nId = nPacketId;
    sPacket.nFirst = nFirst;
    sPacket.nSecond = nSecond;
    sD2GSSend(&sPacket.nId, 9);
}

void __fastcall D2GSSendIntIntInt(uint8_t nPacketId, int32_t nFirst, int32_t nSecond, int32_t nThird) {
    D2GSPacketClt_CMD_INT_INT_INT sPacket;
    sPacket.nFirst = nFirst;
    sPacket.nId = nPacketId;
    sPacket.nSecond = nSecond;
    sPacket.nThird = nThird;
    sD2GSSend(&sPacket.nId, 0xd);
}

void __fastcall D2GSSendIntIntIntInt(uint8_t nPacketId, int32_t nUnitType, int32_t nUnitGUID, int32_t nTargetX, int32_t nTargetY) {
    D2GSPacketClt_CMD_INT_INT_INT_INT packet;
    packet.nUnitGUID = nUnitGUID;
    packet.nId = nPacketId;
    packet.nUnitType = nUnitType;
    packet.nTargetX = nTargetX;
    packet.nTargetY = nTargetY;
    sD2GSSend(&packet.nId, 0x11);
}

void __fastcall SendPlayerRelation(int nActionType, uint32_t nPlayerGUID, int32_t bToggle) {
    D2CCmdPartyParamSendStrc sPacket;
    memset(&sPacket, 0, sizeof(sPacket));
    sPacket.nId = 0x5d;
    sPacket.nActionType = static_cast<uint8_t>(nActionType);
    sPacket.nPlayerGUID = nPlayerGUID;
    if (bToggle != 0) {
      sPacket.bToggle = true;
    }
    sD2GSSend(&sPacket.nId, 7);
}

void __fastcall SendPartyAction(int nActionType, int32_t nPlayerGUID) {
    D2CCmdPartyActionSendStrc sPacket;
    memset(&sPacket, 0, sizeof(sPacket));
    sPacket.nId = 0x5e;
    sPacket.nActionType = (uint8_t)nActionType;
    sPacket.nPlayerGUID = nPlayerGUID;
    sD2GSSend(&sPacket.nId, 6);
}

void __fastcall D2GSSendChat(D2ChatPacketBuildStrc * pChatPacket) {
    D2ChatPacketSendStrc sPacket;
    sPacket.nCmd = pChatPacket->nCmd;
    sPacket.nMsgType = pChatPacket->nMsgType;
    sPacket.nIMEMode = pChatPacket->nIMEMode;
    const uint32_t nMsgLen = Storm::Source::SSTR::SStrCopy(sPacket.abData, pChatPacket->szMsg, 0x100);
    char* pTerminator = sPacket.abData + nMsgLen + 1;
    char* szTarget = pChatPacket->szTarget;
    if (szTarget) {
      pTerminator += Storm::Source::SSTR::SStrCopy(pTerminator, szTarget, 0x10) + 1;
    } else {
      *pTerminator++ = '\0';
    }

    *pTerminator = '\0';
    sD2GSSend(&sPacket.nCmd, (int32_t)(pTerminator - reinterpret_cast<char*>(&sPacket) + 1));
}

} // namespace D2Client::GAME::Msg