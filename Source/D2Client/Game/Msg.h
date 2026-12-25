#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ChatPacketBuildStrc;

struct D2ChatPacketSendStrc {
    uint8_t nCmd;
    uint8_t nMsgType;
    uint8_t nIMEMode;
    char abData[513]; // message NUL, target NUL, trailing NUL
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdPartyActionSendStrc {
    uint8_t nId;
    uint8_t nActionType;
    int nPlayerGUID;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CCmdWardenResponseSendStrc {
    uint8_t nId;
    short nDataLength;
    uint8_t Data[0];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CltSysNewGameStrc {
    uint8_t nId;
    char szGameName[16];
    uint8_t nGameType;
    uint8_t nCharClass;
    uint8_t nTemplate;
    uint8_t nDifficulty;
    char szCharName[16];
    short wUnused;
    int ArenaFlags;
    uint8_t nUnused2B;
    uint8_t nUnused2C;
    uint8_t nLanguageCode;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CltSysJoinGameStrc {
    uint8_t nId;
    int nGameHash;
    short nGameToken;
    uint8_t nCharClass;
    int nVerByte;
    int nVersionConstant;
    int nConstant;
    uint8_t nLanguageCode;
    char szCharName[16];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CltSysOpenCharStrc {
    uint8_t nId; // 0x6C
    uint8_t nChunkSize; // 0xFF for full chunks, remainder for the last
    uint32_t nTotalSize; // total save size; server side D2GSMsg6CUploadSaveStrc.nTotalSize
    uint8_t aData[258]; // up to 255 bytes used; region runs to the next local
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2CltSysHeartbeatStrc {
    uint8_t nId;
    int nTickCount;
    int nDelay;
    int nWardenOrZero;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_INT {
    uint8_t nId;
    int nValue;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_INT_INT {
    uint8_t nId;
    int nFirst;
    int nSecond;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_INT_INT_INT {
    uint8_t nId;
    int nFirst;
    int nSecond;
    int nThird;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_INT_INT_INT_INT {
    uint8_t nId;
    int nUnitType;
    int nUnitGUID;
    int nTargetX;
    int nTargetY;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_SHORT {
    uint8_t nId;
    short wValue;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_SHORT_SHORT {
    uint8_t nId;
    short nTargetX;
    short nTargetY;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_SHORT_SHORT_SHORT {
    uint8_t nId;
    short nButtonId;
    short nGoldHi;
    short nGoldLow;
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2GSPacketClt_CMD_SHORT_SHORT_SHORT_SHORT {
    uint8_t nId;
    short nFirst;
    short nSecond;
    short nThird;
    short nFourth;
}; D2_PACKED_END

namespace D2Client::GAME::Msg {

void __stdcall SendPacket0x3f0x1a();
void __fastcall SendCreateGame(char * szGameName, uint32_t nArenaFlags);
void __stdcall SendEnterGameEnvironment();
void __stdcall SendPing();
// Takes no parameter.
void __stdcall SendLeaveGame();
void __fastcall SendGameLogon(int16_t nGameToken, int32_t nGameHash);
void __stdcall SendPacket0x6A();
void __fastcall LoadingSetProgressRatio(int32_t nProgress, int32_t nTotal);
int __stdcall LoadingGetProgressRatio();
void __fastcall LoadingAnimateProgressBar(int32_t nCurrentChunk, int32_t nTotalChunks);
void __fastcall SendSaveFile(int32_t bAnimate);
void __fastcall D2GSSendCmd(uint8_t nOpcode);
void __fastcall D2GSSendShort(uint8_t nPacketId, uint16_t wValue);
void __fastcall D2GSSendShortShort(uint8_t nPacketId, int16_t nTargetX, int16_t nTargetY);
void __fastcall D2GSSendShortShortShort(uint8_t nPacketId, int16_t nButtonId, int16_t nGoldHi, int16_t nGoldLow);
void __fastcall D2GSSendInt(uint8_t nId, int32_t nValue);
void __fastcall D2GSSendIntInt(uint8_t nPacketId, int32_t nFirst, int32_t nSecond);
void __fastcall D2GSSendIntIntInt(uint8_t nPacketId, int32_t nFirst, int32_t nSecond, int32_t nThird);
void __fastcall D2GSSendIntIntIntInt(uint8_t nPacketId, int32_t nUnitType, int32_t nUnitGUID, int32_t nTargetX, int32_t nTargetY);
void __fastcall SendPlayerRelation(int nActionType, uint32_t nPlayerGUID, int32_t bToggle);
void __fastcall SendPartyAction(int nActionType, int32_t nPlayerGUID);
void __fastcall D2GSSendChat(struct D2ChatPacketBuildStrc * pChatPacket);
// 2 internal functions (defined in .cpp)

} // namespace D2Client::GAME::Msg