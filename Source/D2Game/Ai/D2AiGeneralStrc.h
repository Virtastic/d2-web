#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AiParamStrc;
struct D2MapAIStrc;
struct D2MonsterAiCmdStrc;
struct D2MonsterDataMinionList;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_AI_Main
#define D2_DEFINED_FN_AI_Main
typedef void (__fastcall *AI_Main)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
#endif

#ifndef D2_DEFINED_D2AiGeneralStrc
#define D2_DEFINED_D2AiGeneralStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AiGeneralStrc {
    int nFunctionId;
    void (__fastcall *fpFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    int nAiFlags;
    int nOwnerGUID;
    eD2UnitType eOwnerType;
    int nArgs[3];
    struct D2MonsterAiCmdStrc * pCmdCurrent;
    struct D2MonsterAiCmdStrc * pCmdLast;
    struct SGAMEDATA * pGame;
    int nOwnerGUIDEx;
    eD2UnitType eOwnerTypeEx;
    struct D2MonsterDataMinionList * pMinionList;
    struct D2MapAIStrc * pMapAi;
    int nMinionSpawnClassId;
}; D2_PACKED_END

#endif // D2_DEFINED_D2AiGeneralStrc