#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgCoordStrc;
struct D2DrlgOrthStrc;
struct D2DrlgVertexStrc;
struct D2PoolManagerStrc;

namespace D2Common::Drlg::DrlgVer {

// Allocates 0x14-byte vertex node.
struct D2DrlgVertexStrc * __fastcall AllocVertex(struct D2PoolManagerStrc * pMemory, uint8_t nDirection);
void __stdcall CreateVerticesFromEdges(struct D2PoolManagerStrc * pMemory, struct D2DrlgVertexStrc * pFirstVertex, struct D2DrlgCoordStrc * pDrlgCoord, uint8_t nDirection, struct D2DrlgOrthStrc * pDrlgRoomData);
void __fastcall CreateRoomVertices(struct D2PoolManagerStrc * pMemory, struct D2DrlgVertexStrc * * ppVertices, struct D2DrlgCoordStrc * pDrlgCoord, uint8_t nDirection, struct D2DrlgOrthStrc * pDrlgRoomData);
void __fastcall FreeVertices(struct D2PoolManagerStrc * pMemory, struct D2DrlgVertexStrc * * ppVertices);
void __fastcall GetCoordDiff(struct D2DrlgVertexStrc * pDrlgVertex, int * pDiffX, int * pDiffY);
// 1 internal function (defined in .cpp)

} // namespace D2Common::Drlg::DrlgVer