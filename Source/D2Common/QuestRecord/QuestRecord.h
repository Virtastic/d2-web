#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BitBufferStrc;
struct D2PoolManagerStrc;
struct D2PropertiesTxt;
typedef uint32_t eD2QuestState;
typedef uint32_t eD2Quests;

namespace D2Common::QuestRecord {

BOOL __stdcall GetQuestState(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId, eD2QuestState eQuestState);
void __stdcall SetQuestState(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId, eD2QuestState eQuestState);
void __stdcall UnsetQuestState(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId, eD2QuestState eQuestState);
void __stdcall UnsetQuestStepStates(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId);
struct D2BitBufferStrc * __stdcall CreateBitBuffer(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeQuestRecordPool(struct D2PoolManagerStrc * pMemory, struct D2BitBufferStrc * pBitBuffer);
void __stdcall ReadQuestRecordFromBuffer(struct D2BitBufferStrc * pBitBuffer, char * szText, int16_t nSize, int32_t bResetQuestFlags);
void __stdcall CopyQuestBitBuffer(struct D2BitBufferStrc * pBitBuffer, uint8_t * pOutputBuffer, int16_t nLength, uint32_t dwUnused);

} // namespace D2Common::QuestRecord