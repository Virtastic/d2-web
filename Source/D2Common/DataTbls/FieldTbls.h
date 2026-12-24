#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2RoomStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) D2ExpFieldFileStrc {
    uint16_t wHeader; // never read
    uint32_t nHeight;
    uint32_t nWidth;
}; D2_PACKED_END

namespace D2Common::DATATBLS::FieldTbls {

// Loads expansion field data (expfield.d2) into global field tables.
// Allocates server memory, copies field bytes, and computes directional
// offset lookup tables used for automap/collision field stepping.
// Source: .\\DATATBLS\\FieldTbls.cpp
int __stdcall InitFieldData(uint8_t * pExpField, uint32_t nFileSize);
int __stdcall FreeFieldData();
POINT * __stdcall AllocPoint();
void __stdcall FreePoint(POINT * pPoint);
void __stdcall SetXY(POINT * pPoint, LONG nX, LONG nY);
uint32_t __stdcall StepFieldTowardsPoint(POINT * pPoint, int * pX, int * pY);
BOOL __stdcall TracePathCheckCollision(POINT * pPoint, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t eCollisionFlag);
void __fastcall LoadExpFieldFile(struct D2PoolManagerStrc * pMemory);

} // namespace D2Common::DATATBLS::FieldTbls