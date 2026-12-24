#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DataArrayStrc;

namespace Fog::Src::DataArrays {

struct D2DataArrayStrc * __fastcall CreateDataArray(char * pszName, int numObjects, int nObjectSize);
void __fastcall FreeWeatherPointer(void * pDataArray);
void __fastcall InitDataArray(struct D2DataArrayStrc * pDataArray);
uint32_t __fastcall GetMissileField(struct D2DataArrayStrc * pMissilesTxt);
void __fastcall CloseDataArray(struct D2DataArrayStrc * pDataArray);
void __fastcall ArrayFreeAtIndex(struct D2DataArrayStrc * pDataArray, int nHandle);
void __fastcall FillArrayWithRandomInts(int nArrayOffset, uint32_t * pArrayData, double fLinearPercent, int nElementSize, int nCount, int nMaxValue);
// Returns the entry of pDataArray addressed by nHandle (high
// word = slot index, low word = the entry's 16-bit id; low word 0 matches any), or NULL for handle -1, an
// empty slot or an id mismatch. Halts on an index outside numObjects or an uninitialised array.
short * __fastcall GetDataArrayEntry(struct D2DataArrayStrc * pDataArray, int nHandle);
// Returns GetDataArrayEntry(pDataArray, nHandle); halts when that returns NULL.
short * __fastcall GetDataArrayEntryOrHalt(struct D2DataArrayStrc * pDataArray, int nHandle);

} // namespace Fog::Src::DataArrays