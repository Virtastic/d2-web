#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BNetSystemInfoStrc;
struct D2ClientStrc;
#ifndef D2_DEFINED_FN_fnUpdateCharacterLadder
#define D2_DEFINED_FN_fnUpdateCharacterLadder
typedef void (__fastcall *fnUpdateCharacterLadder)(char * lpCharName, uint16_t wCharClass, uint32_t dwCharLevel, uint64_t dwCharExp, uint16_t wCharStatus, void * pPlayerMark);
#endif

#ifndef D2_DEFINED_D2BattleNetEventCallbackTable
#define D2_DEFINED_D2BattleNetEventCallbackTable
struct D2BattleNetEventCallbackTable {
    void (__fastcall *fpCloseGame)(uint32_t, uint32_t, uint32_t, uint32_t);
    void (__fastcall *fpLeaveGame)(uint32_t *, int, int, int, int, int, int, void *, void *, int, int, int, void *, int, int, int, int, int, int, void *);
    void (__fastcall *fpGetDatabaseCharacter)(struct D2ClientStrc *, LPCSTR, DWORD, LPCSTR);
    void (__fastcall *fpSaveDatabaseCharacter)(uint32_t *, char *, char *, void *, int, uint32_t); // saves character data to BNet database with account ID, save buffer, size, token
    uint8_t * fpServerLogMessage;
    void (__fastcall *fpEnterGame)(uint32_t, char *, uint16_t, uint32_t, uint32_t);
    int (__fastcall *fpFindPlayerToken)(char *, uint32_t, int, void *, void *, void *, void *, void *, void *);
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