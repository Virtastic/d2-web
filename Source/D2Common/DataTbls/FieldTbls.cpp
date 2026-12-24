#include "Source/D2Common/DataTbls/FieldTbls.h"
#include "Source/D2Common/Collision.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/DataTbls/FieldTbls.data.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

static int gaFieldStepDeltaX[9] = {
    0x0,
    0x1,
    0x1,
    0x1,
    0x0,
    -0x1,
    -0x1,
    -0x1,
    0x0
};
static int gaFieldStepDeltaY[9] = {
    -0x1,
    -0x1,
    0x0,
    0x1,
    0x1,
    0x1,
    0x0,
    -0x1,
    0x0
};
static uint8_t * gpFieldDataTable = 0;
unsigned int gnFieldDataTableWidth = {};
unsigned int gnFieldDataTableHeight = {};
static unsigned int gnFieldTableHalfWidth = {};
static unsigned int gnFieldTableHalfHeight = {};
// The field offset of each of the nine steps in gaFieldStepDeltaX/Y, for the loaded width.
static int gaFieldStepOffsets[9] = {};

namespace D2Common::DATATBLS::FieldTbls {

// Loads expansion field data (expfield.d2) into global field tables.
// Allocates server memory, copies field bytes, and computes directional
// offset lookup tables used for automap/collision field stepping.
// Source: .\\DATATBLS\\FieldTbls.cpp
int __stdcall InitFieldData(uint8_t * pExpField, uint32_t nFileSize) {
    // expfield.d2 is a D2ExpFieldFileStrc header followed by width * height field bytes.
    uint8_t* pFile = pExpField;
    pExpField += sizeof(uint16_t);
    int nHeight = *(int*)pExpField;
    pExpField += sizeof(int);
    int nWidth = *(int*)pExpField;
    pExpField += sizeof(int);
    int nSize = nWidth * nHeight;
    uint8_t* pFieldData = (uint8_t*)D2_ALLOC_POOL_AT(nullptr, nSize, ".\\DATATBLS\\FieldTbls.cpp", 0x3e);
    if (!pFieldData) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x40);
      exit(-1);
    }

    memcpy(pFieldData, pExpField, nSize);
    gpFieldDataTable = pFieldData;
    gnFieldDataTableWidth = nWidth;
    gnFieldDataTableHeight = nHeight;
    gnFieldTableHalfWidth = nWidth >> 1;
    gnFieldTableHalfHeight = nHeight >> 1;
    for (int i = 0; i < (int)_countof(gaFieldStepOffsets); i++) {
      gaFieldStepOffsets[i] = gaFieldStepDeltaX[i] + nWidth * gaFieldStepDeltaY[i];
    }

    D2_FREE_AT(pFile, ".\\DATATBLS\\FieldTbls.cpp", 0x50);
    return 1;
}

// Frees the global field table data and zeroes all field dimensions/offsets.
// Source: .\\DATATBLS\\FieldTbls.cpp
int __stdcall FreeFieldData() {
    if (gpFieldDataTable) {
      D2_FREE_POOL_AT(nullptr, gpFieldDataTable, ".\\DATATBLS\\FieldTbls.cpp", 0x5b);
    }

    gpFieldDataTable = 0;
    gnFieldDataTableHeight = 0;
    gnFieldDataTableWidth = 0;
    gnFieldTableHalfWidth = 0;
    gnFieldTableHalfHeight = 0;
    return 1;
}

// Allocates and zeroes an 8-byte POINT (x=0, y=0) from the server pool, used as the field-path source object
// for TracePathCheckCollision. Paired with FreePoint. It is NOT a constructor: it takes no `this`, it
// allocates its own storage and returns it.
POINT * __stdcall AllocPoint() {
    POINT* pPoint = D2_NEW_POOL_AT(nullptr, POINT, ".\\DATATBLS\\FieldTbls.cpp", 0x87);
    if (!pPoint) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x88);
      exit(-1);
    }

    memset(pPoint, 0, sizeof(*pPoint));
    return pPoint;
}

// Frees a POINT allocated by AllocPoint back to the server pool. It is NOT a destructor: a destructor does
// not free its own storage, and this takes the pointer as an ordinary stack parameter.
void __stdcall FreePoint(POINT * pPoint) {
    if (!pPoint) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x93);
      exit(-1);
    }

    D2_FREE_POOL_AT(nullptr, pPoint, ".\\DATATBLS\\FieldTbls.cpp", 0x94);
}

void __stdcall SetXY(POINT * pPoint, LONG nX, LONG nY) {
    if (!pPoint) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xa1);
      exit(-1);
    }

    pPoint->x = nX;
    pPoint->y = nY;
}

// Steps one cell through the field towards a target point, adjusting pX/pY
// using a directional offset table. Returns nonzero if the destination has
// not been reached (field value != 8). Used by collision path tracing.
// Called by: TracePathCheckCollision, TestUnit
uint32_t __stdcall StepFieldTowardsPoint(POINT * pPoint, int * pX, int * pY) {
    if (!pPoint) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xbf);
      exit(-1);
    }

    int bFieldValue = gpFieldDataTable[gnFieldTableHalfWidth + ((*pY - pPoint->y + gnFieldTableHalfHeight) * 0x100 - pPoint->x) + *pX];
    *pX = gaFieldStepDeltaX[bFieldValue] + *pX;
    *pY += gaFieldStepDeltaY[bFieldValue];
    return (uint32_t)(gpFieldDataTable[gnFieldTableHalfWidth + ((*pY - pPoint->y + gnFieldTableHalfHeight) * 0x100 - pPoint->x) + *pX] != '\b');
}

// Traces a path from (nX,nY) toward pPoint, checking collision flags
// at each step. Returns 1 if any step hits a collision, 0 if the
// path is clear. Called by GetFreeCoordinates (3 times).
BOOL __stdcall TracePathCheckCollision(POINT * pPoint, D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t eCollisionFlag) {
    if (!pRoom) {
      return 0;
    }

    eCollisionFlags eFlags = (eCollisionFlags)eCollisionFlag;
    eCollisionFlags eCollisionResult = Collision::CheckCollisionBlockPlayerMissile(pRoom, nX, nY, eFlags);
    if (eCollisionResult != COLLIDE_NONE) {
      return 1;
    }

    uint32_t bMoreSteps = StepFieldTowardsPoint(pPoint, &nX, &nY);
    while (true) {
      if (!bMoreSteps) {
        return 0;
      }

      eCollisionResult = Collision::CheckCollisionBlockPlayerMissile(pRoom, nX, nY, eFlags);
      if (eCollisionResult != COLLIDE_NONE) {
        break;
      }

      bMoreSteps = StepFieldTowardsPoint(pPoint, &nX, &nY);
    }

    return 1;
}

// Loads DATA\GLOBAL\expfield.d2 from MPQ archive and calls
// InitFieldData to parse it into global field tables.
// Source: .\\DATATBLS\\FieldTbls.cpp
void __fastcall LoadExpFieldFile(D2PoolManagerStrc * pMemory) {
    uint32_t nFileSize;
    char szFilePath[260];
    wsprintfA(szFilePath, "%s\\expfield.d2", "DATA\\GLOBAL");
    uint8_t* pExpField = (uint8_t*)D2Hell::D2FileAllocAndLoadD2File(pMemory, szFilePath, &nFileSize, ".\\DATATBLS\\FieldTbls.cpp", 0x28);
    InitFieldData(pExpField, nFileSize);
}

} // namespace D2Common::DATATBLS::FieldTbls