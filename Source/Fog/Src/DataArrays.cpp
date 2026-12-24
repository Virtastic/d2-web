#include "Source/Fog/Src/DataArrays.h"
#include "Source/Fog/D2DataArrayStrc.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Src/ErrorManager.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

namespace Fog::Src::DataArrays {

D2DataArrayStrc * __fastcall CreateDataArray(char * pszName, int numObjects, int nObjectSize) {
    D2DataArrayStrc* pDataArray = (D2DataArrayStrc*)D2_ALLOC_AT(numObjects * nObjectSize + sizeof(D2DataArrayStrc), ".\\Src\\DataArrays.cpp", 0x34);
    if (pDataArray) {
      memset(pDataArray, 0, sizeof(D2DataArrayStrc));
      strncpy(pDataArray->szName, pszName, sizeof(pDataArray->szName));
      pDataArray->nObjectSize = nObjectSize;
      pDataArray->numObjects = numObjects;
      pDataArray->pData = (uint8_t*)(pDataArray + 1);
      pDataArray->bInitialized = 0;
    }

    return pDataArray;
}

void __fastcall FreeWeatherPointer(void * pDataArray) {
    memset(pDataArray, 0, sizeof(D2DataArrayStrc));
    D2_FREE_AT(pDataArray, ".\\Src\\DataArrays.cpp", 0x4c);
}

void __fastcall InitDataArray(D2DataArrayStrc * pDataArray) {
    if (!pDataArray->bInitialized) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x68);
      exit(-1);
    }

    pDataArray->nHighestUsedIndex = -1;
    pDataArray->nUsedCount = 0;
    pDataArray->nNextFreeIndex = 0;
    pDataArray->nMagic = -0x8000;
    for (int nObjectIndex = 0; nObjectIndex < pDataArray->numObjects; nObjectIndex++) {
      *(uint16_t*)(pDataArray->pData + pDataArray->nObjectSize * nObjectIndex) = 0;
    }
}

uint32_t __fastcall GetMissileField(D2DataArrayStrc * pMissilesTxt) {
    uint32_t nMissileSlot = -1;
    if (!pMissilesTxt->bInitialized) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x87);
      exit(-1);
    }

    uint16_t* pSlotEntry = (uint16_t*)(pMissilesTxt->pData + pMissilesTxt->nObjectSize * pMissilesTxt->nNextFreeIndex);
    for (int nSlotIndex = pMissilesTxt->nNextFreeIndex; nSlotIndex < pMissilesTxt->numObjects; ++nSlotIndex) {
      if (!*pSlotEntry) {
        memset(pSlotEntry, 0, pMissilesTxt->nObjectSize);
        *pSlotEntry = pMissilesTxt->nMagic;
        pMissilesTxt->nMagic++;
        if (!pMissilesTxt->nMagic) {
          pMissilesTxt->nMagic = -0x8000;
        }

        pMissilesTxt->nUsedCount++;
        pMissilesTxt->nNextFreeIndex = nSlotIndex + 1;
        if (pMissilesTxt->nHighestUsedIndex < nSlotIndex) {
          pMissilesTxt->nHighestUsedIndex = nSlotIndex;
          nMissileSlot = *pSlotEntry;
        } else {
          nMissileSlot = *pSlotEntry;
        }

        nMissileSlot |= nSlotIndex << 16;
        break;
      }

      pSlotEntry = (uint16_t*)((char*)pSlotEntry + pMissilesTxt->nObjectSize);
    }

    return nMissileSlot;
}

// Returns the entry of pDataArray addressed by nHandle (high word = slot index, low word = the entry's 16-bit
// id; low word 0 matches any), or NULL for handle -1, an empty slot or an id mismatch. Halts on an index
// outside numObjects or an uninitialised array.
short * __fastcall GetDataArrayEntry(D2DataArrayStrc * pDataArray, int nHandle) {
    short* pEntry = nullptr;
    if (nHandle != -1) {
    short nSlotIndex = (short)(nHandle >> 0x10);
    if (nSlotIndex < 0 || nSlotIndex >= pDataArray->numObjects) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xdb);
      exit(-1);
    }
    if (!pDataArray->bInitialized) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xde);
      exit(-1);
    }

    short* pSlot = (short*)(pDataArray->pData + pDataArray->nObjectSize * nSlotIndex);
    if (*pSlot && (!(short)nHandle || *pSlot == (short)nHandle)) {
      pEntry = pSlot;
    }
    }

    return pEntry;
}

// Returns GetDataArrayEntry(pDataArray, nHandle); halts when that returns NULL.
short * __fastcall GetDataArrayEntryOrHalt(D2DataArrayStrc * pDataArray, int nHandle) {
    short int* pEntry = GetDataArrayEntry(pDataArray, nHandle);
    if (!pEntry) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xfd);
      exit(-1);
    }

    return pEntry;
}

void __fastcall CloseDataArray(D2DataArrayStrc * pDataArray) {
    pDataArray->bInitialized = 1;
    InitDataArray(pDataArray);
}

void __fastcall ArrayFreeAtIndex(D2DataArrayStrc * pDataArray, int nHandle) {
    short int* pArrayEntry = GetDataArrayEntry(pDataArray, nHandle);
    if (!pArrayEntry) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xfd);
      exit(-1);
    }

    short int nSlotIndex = (short int)(nHandle >> 16);
    short int* pScan = pArrayEntry;
    *pScan = 0;
    if (nSlotIndex < pDataArray->nNextFreeIndex) {
      pDataArray->nNextFreeIndex = nSlotIndex;
    }
    if (nSlotIndex == pDataArray->nHighestUsedIndex) {
      do {
        pScan = (short int*)((char*)pScan - pDataArray->nObjectSize);
        pDataArray->nHighestUsedIndex--;
      } while (pDataArray->nHighestUsedIndex >= 0 && !*pScan);
    }

    pDataArray->nUsedCount--;
}

void __fastcall FillArrayWithRandomInts(int nArrayOffset, uint32_t * pArrayData, double fLinearPercent, int nElementSize, int nCount, int nMaxValue) {
    if (nElementSize != 1 && nElementSize != 2 && nElementSize != 4) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xe);
      exit(-1);
    }

    if (nArrayOffset < 0) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0xf);
      exit(-1);
    }

    if (!(fLinearPercent >= 0.0 && fLinearPercent <= 100.0)) {
      ErrorManager::UnrecoverableInternalErrorHalt("", ErrorManager::GetInstructionPointer(), 0x10);
      exit(-1);
    }

    uint8_t* pByteOut = (uint8_t*)pArrayData;
    uint16_t* pWordOut = (uint16_t*)pArrayData;
    uint32_t* pDwordOut = pArrayData;
    double fCurveWeight = 100.0 - fLinearPercent;
    double fLinearScale = (double)nArrayOffset / 100.0;
    double fCurveExponent = 100.0 / (double)nArrayOffset;
    double fLast = (double)nCount - 1.0;
    double fMax = (double)nMaxValue;
    for (double fIndex = 0.0; fIndex <= fLast; fIndex += 1.0) {
      double fLinear = fIndex * fLinearScale * fMax / fLast;
      double fClamped = fLinear < fMax ? fLinear : fMax;
      double fCurve = pow(fIndex / fLast, fCurveExponent);
      int nOutValue = (int)((fClamped * fLinearPercent + fCurve * fMax * fCurveWeight) / 100.0);
      switch (nElementSize) {
        case 1:
          *pByteOut = (uint8_t)nOutValue;
          pByteOut++;
          break;
        case 2:
          *pWordOut = (uint16_t)nOutValue;
          pWordOut++;
          break;
        case 4:
          *pDwordOut = (uint32_t)nOutValue;
          pDwordOut++;
          break;
      }
    }
}

} // namespace Fog::Src::DataArrays