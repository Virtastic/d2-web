#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BinFieldInputStrc;
struct D2MissilesTxt;
struct D2PoolManagerStrc;

namespace D2Common::DATATBLS::MissileTbls {

__attribute__((noinline)) inline struct D2MissilesTxt * __fastcall GetMissleById(int32_t nMissileId);
int32_t __stdcall CalcVelocity(int32_t nMissileId, int32_t nLevel);
int32_t __fastcall MapMissilesTxtKeywordToNumber(char * szKey);
int __fastcall CheckCalcCode(char * szText, int * pOutHasResolvedToConstant, int nAST, int nKeywordNumber);
void __fastcall MissileCalcLinker(char * pSrc, void * pRecord, int32_t nOffset, int32_t nSize, int32_t nTxtRow, int32_t nTxtColumn);
void __fastcall AllocTxtMissiles(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxt();
// 2 internal functions (defined in .cpp)

} // namespace D2Common::DATATBLS::MissileTbls