#include "Source/D2Game/Unit/SUnitEvent.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_DEFINED_FN_D2ItemStatCostItemEventFunc
#define D2_DEFINED_FN_D2ItemStatCostItemEventFunc
typedef BOOL (__fastcall *D2ItemStatCostItemEventFunc)(::SGAMEDATA * pGame, uint32_t nUnitEvent, D2UnitStrc * pAttacker, D2UnitStrc * pTarget, D2DamageStrc * pDamage, eD2Skills eSkill, int nSkillLvl);
#endif

namespace D2Game::UNIT::SUnitEvent {

void __fastcall FreeAllEvents(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    if (!pUnit) {
      return;
    }

    D2SUnitEventStrc* pMemoryToFree = pUnit->uSideData.pServerSide.pSrvUnitEventList;
    while (pMemoryToFree) {
      D2SUnitEventStrc* pNextEvent;
      pNextEvent = pMemoryToFree->pNext;
      D2_FREE_POOL_AT(pGame->pMemoryPool, pMemoryToFree, ".\\UNIT\\SUnitEvent.cpp", 0x3d);
      pMemoryToFree = pNextEvent;
    }

    pUnit->uSideData.pServerSide.pSrvUnitEventList = 0;
}

D2SUnitEventStrc * __fastcall Alloc(::SGAMEDATA * pGame, D2UnitStrc * pUnit, uint8_t nUnitEvent, eD2Skills eSkill, int32_t nSkillLevel, D2ItemStatCostItemEventFunc fpItemEventFunc, int32_t nQueueNo, int32_t nOwnerKey) {
    if (!pUnit) {
      return nullptr;
    }

    D2SUnitEventStrc* pNewEvent = D2_NEW_POOL_AT(pGame->pMemoryPool, D2SUnitEventStrc, ".\\UNIT\\SUnitEvent.cpp", 0x57);
    memset(pNewEvent, 0, sizeof(*pNewEvent));
    pNewEvent->nUnitEvent = nUnitEvent;
    pNewEvent->eSkill = eSkill;
    pNewEvent->nSkillLevel = nSkillLevel;
    pNewEvent->fpItemEventFunc = fpItemEventFunc;
    pNewEvent->pNext = pUnit->uSideData.pServerSide.pSrvUnitEventList;
    pNewEvent->nQueueNo = nQueueNo;
    pNewEvent->nOwnerKey = nOwnerKey;
    D2SUnitEventStrc* pOldHead = pUnit->uSideData.pServerSide.pSrvUnitEventList;
    if (pOldHead) {
      pOldHead->pPrev = pNewEvent;
    }

    pUnit->uSideData.pServerSide.pSrvUnitEventList = pNewEvent;
    return pNewEvent;
}

// Removes every server-side unit event in pUnit's pSrvUnitEventList whose nQueueNo
// and nOwnerKey both match; an event that is executing (nFlags bit 0) is marked for deferred
// removal (bit 1) instead of being unlinked and freed. Callers cancel aura, curse and buff events
// (DefaultExpireFunction, OnCurseExpire, ...). It sets nothing; the loop only removes matches.
void __fastcall RemoveEventsByQueueAndOwner(::SGAMEDATA * pGame, D2UnitStrc * pUnit, int32_t nQueueNo, int32_t nOwnerKey) {
    if (!pUnit) {
      return;
    }

    D2SUnitEventStrc* pEvent = pUnit->uSideData.pServerSide.pSrvUnitEventList;
    while (pEvent) {
      D2SUnitEventStrc* pNextEvent = pEvent->pNext;
      if (pEvent->nQueueNo == nQueueNo && pEvent->nOwnerKey == nOwnerKey) {
        if (pEvent->nFlags & 1) {
          pEvent->nFlags |= 2;
        } else {
          if (pEvent->pPrev) {
            pEvent->pPrev->pNext = pEvent->pNext;
          } else {
            pUnit->uSideData.pServerSide.pSrvUnitEventList = pEvent->pNext;
          }
          if (pEvent->pNext) {
            pEvent->pNext->pPrev = pEvent->pPrev;
          }

          D2_FREE_POOL_AT(pGame->pMemoryPool, pEvent, ".\\UNIT\\SUnitEvent.cpp", 0x95);
        }
      }

      pEvent = pNextEvent;
    }
}

D2SUnitEventStrc * __fastcall FindByCallbackParams(::SGAMEDATA * pGameStrc, D2UnitStrc * pUnit, int32_t nQueueNo, int32_t nOwnerKey, eD2Skills eSkill) {
    if (!pUnit) {
      return nullptr;
    }

    D2SUnitEventStrc* pNext;
    for (D2SUnitEventStrc* pEvent = pUnit->uSideData.pServerSide.pSrvUnitEventList; pEvent; pEvent = pNext) {
      pNext = pEvent->pNext;
      if (pEvent->nQueueNo == nQueueNo && pEvent->nOwnerKey == nOwnerKey && pEvent->eSkill == eSkill) {
        return pEvent;
      }
    }

    return nullptr;
}

// Iterates pUnit's pSrvUnitEventList and invokes fpItemEventFunc of every entry whose nUnitEvent matches
// eEventType, passing pGame, eEventType, pUnit, pOtherUnit, pDamage, eSkill and nSkillLevel. Sets the
// executing flag during the call; after, frees the entry if it was marked for removal or has nQueueNo==0
// (one-shot). Returns the last callback's return value, or 0 if pUnit is null.
int32_t __fastcall DispatchEventsByType(::SGAMEDATA * pGame, uint32_t eEventType, D2UnitStrc * pUnit, D2UnitStrc * pOtherUnit, D2DamageStrc * pDamage) {
    D2SUnitEventStrc* pMemoryToFree;
    if (!pUnit) {
      return 0;
    }

    BOOL nCallbackResult = 0;
    D2SUnitEventStrc* pNextEvent = pUnit->uSideData.pServerSide.pSrvUnitEventList;
    while (pMemoryToFree = pNextEvent) {
      pNextEvent = pMemoryToFree->pNext;
      if (pMemoryToFree->nUnitEvent == eEventType) {
        pMemoryToFree->nFlags |= 1;
        nCallbackResult = pMemoryToFree->fpItemEventFunc(pGame, eEventType, pUnit, pOtherUnit, pDamage, pMemoryToFree->eSkill, pMemoryToFree->nSkillLevel);
        pMemoryToFree->nFlags &= 0xfffe;
        pNextEvent = pMemoryToFree->pNext;
        if (pMemoryToFree->nFlags & 2 || !pMemoryToFree->nQueueNo) {
          if (pMemoryToFree->pPrev) {
            pMemoryToFree->pPrev->pNext = pNextEvent;
          } else {
            pUnit->uSideData.pServerSide.pSrvUnitEventList = pNextEvent;
          }
          if (pMemoryToFree->pNext) {
            pMemoryToFree->pNext->pPrev = pMemoryToFree->pPrev;
          }

          D2_FREE_POOL_AT(pGame->pMemoryPool, pMemoryToFree, ".\\UNIT\\SUnitEvent.cpp", 0xeb);
        }
      }
    }

    return nCallbackResult;
}

} // namespace D2Game::UNIT::SUnitEvent