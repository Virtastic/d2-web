#include "Source/D2Common/Units/MissileStream.h"
#include "Source/D2Common/Collision.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/Drlg/Path.h"
#include "Source/D2Common/Path/DynamicPath.h"
#include "Source/D2Common/Path/Path.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/Units/Missile.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_REALLOC_POOL_AT
#define D2_REALLOC_POOL_AT(pPool, p, size, szFile, nLine) Fog::Memory::ReAllocServerMemory((pPool), (p), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_fpMissileSrvDoFuncData
#define D2_DEFINED_FN_fpMissileSrvDoFuncData
typedef int (__fastcall *fpMissileSrvDoFuncData)(D2UnitStrc * pUnit, void * pContext);
#endif
#ifndef D2_DEFINED_FN_fpCreate
#define D2_DEFINED_FN_fpCreate
typedef int (__fastcall *fpCreate)(D2UnitStrc *, int, int, int, int, int, uint8_t nDirection);
#endif
#ifndef D2_DEFINED_FN_fpUnknownMissileStream
#define D2_DEFINED_FN_fpUnknownMissileStream
typedef void (__fastcall *fpUnknownMissileStream)(int);
#endif

namespace D2Common::Units::MissileStream {

void __stdcall FreeMissileStream(D2UnitStrc * pUnit) {
    D2PoolManagerStrc* pMemoryPool;
    D2MissileStreamStrc* pMemoryToFree = Missile::GetStream(pUnit);
    if (!pMemoryToFree) {
      return;
    }
    if (pMemoryToFree->pStream) {
      if (!pUnit) {
        pMemoryPool = 0;
      } else {
        pMemoryPool = pUnit->pMemory;
      }

      D2_FREE_POOL_AT(pMemoryPool, pMemoryToFree->pStream, ".\\UNITS\\MisStream.cpp", 0x3b);
    }
    if (!pUnit) {
      pMemoryPool = 0;
    } else {
      pMemoryPool = pUnit->pMemory;
    }

    D2_FREE_POOL_AT(pMemoryPool, pMemoryToFree, ".\\UNITS\\MisStream.cpp", 0x3c);
}

int32_t __fastcall CanHitUnit(D2UnitStrc * pUnit, D2UnitStrc * pUnit2) {
    return 1;
}

// Server-side per-frame update for a missile "stream" (e.g. lightning/firewall-like spread). Computes the
// dynamic path for pMissile, then walks path segments creating child missiles via the fpCreate callback into
// the unit's persistent D2MissileStreamStrc array (allocated/grown from the game-pool). Distributes
// nTotalDamage damage across segments in steps of nDamageStep and spreads extra missiles using a spacing
// remainder so the stream covers the gap evenly. Recycles unused stream slots via fpUnknown. Halts with Fog
// error 0x8a if the stream struct is missing, 0xa9 if fpCreate is a bad code ptr.
void __stdcall Update(D2UnitStrc * pUnit, D2UnitStrc * pMissile, int32_t nTotalDamage, int32_t nDamageStep, fpCreate nfpCreate, fpUnknownMissileStream nfpUnknown) {
    D2PathPointStrc* pPathPoints;
    D2DynamicPathStrc* pDynamicPath = pMissile->pPath.pDynamicPath;
    PATH::DynamicPath::SetPathType(pDynamicPath, 0x10);
    PATH::DynamicPath::CalcPath(pDynamicPath, pMissile, 0);
    int32_t nPathPoints = PATH::DynamicPath::GetPathPoint(pDynamicPath, &pPathPoints);
    if (nPathPoints == 0 || nPathPoints == 1) {
      return;
    }

    D2MissileStreamStrc* pStream = Missile::GetStream(pMissile);
    if (!pStream) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x8a);
      exit(-1);
    }

    int nDivisions = nTotalDamage / nDamageStep;
    BOOL bExtended = FALSE;
    int nSegments = nPathPoints - 1;
    int nStreamSize = nSegments;
    if (nSegments < nDivisions) {
      nStreamSize = nDivisions;
      bExtended = TRUE;
    }

    if (!pStream->nStreamSize) {
      uint32_t nSize = nStreamSize * sizeof(int);
      pStream->nStreamSize = nStreamSize;
      D2PoolManagerStrc* pMemory = pMissile->pMemory;
      pStream->pStream = (int*)D2_ALLOC_POOL_AT(pMemory, nSize, ".\\UNITS\\MisStream.cpp", 0x97);
      memset(pStream->pStream, 0, nSize);
    } else if (pStream->nStreamSize < nStreamSize) {
      D2PoolManagerStrc* pMemory = pMissile->pMemory;
      pStream->pStream = (int*)D2_REALLOC_POOL_AT(pMemory, pStream->pStream, nStreamSize * sizeof(int), ".\\UNITS\\MisStream.cpp", 0x9a);
    }

    int nSpacing = nSegments / nDivisions;
    int nExtraSpacing = 0;
    if (bExtended) {
      nExtraSpacing = 4 * (nDivisions - nSegments) / nSegments;
    }

    int nCurDamage = nTotalDamage;
    int nExtraCycle = 4;
    if (IsBadCodePtr((FARPROC)nfpCreate)) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xa9);
      exit(-1);
    }

    int nSubSegment = 0;
    int nPathIdx = 0;
    while (nPathIdx < nSegments) {
      int nX = pPathPoints[nPathIdx].nX;
      int nY = pPathPoints[nPathIdx].nY;
      uint8_t nDirection = (uint8_t)PATH::Path::DrlgPathGetDirectionFromCoords(pPathPoints[nPathIdx + 1].nX, pPathPoints[nPathIdx + 1].nY, nX, nY);
      if (nSubSegment >= nSpacing && nTotalDamage) {
        nSubSegment = 1;
        pStream->pStream[nPathIdx] = nfpCreate(pMissile, pStream->pStream[nPathIdx], nX, nY, nCurDamage, 1, nDirection);
        nCurDamage -= nDamageStep;
        if (bExtended) {
          int nExtraMissiles = nExtraSpacing / 4;
          if (nExtraCycle < nExtraSpacing % 4) {
            ++nExtraMissiles;
          }

          --nExtraCycle;
          if (nExtraCycle <= 0) {
            nExtraCycle = 4;
          }

          for (int nExtra = 0; nExtra < nExtraMissiles; ++nExtra) {
            pStream->pStream[nPathIdx] = nfpCreate(pUnit, pStream->pStream[nPathIdx], nX, nY, nCurDamage, 2, nDirection);
            nCurDamage -= nDamageStep;
          }
        }
      } else {
        ++nSubSegment;
        pStream->pStream[nPathIdx] = nfpCreate(pUnit, pStream->pStream[nPathIdx], nX, nY, nCurDamage, 0, nDirection);
      }

      ++nPathIdx;
    }

    while (nPathIdx < pStream->nStreamSize) {
      nfpUnknown(pStream->pStream[nPathIdx]);
      pStream->pStream[nPathIdx] = 0;
      ++nPathIdx;
    }
}

} // namespace D2Common::Units::MissileStream