#include "Source/Storm/Storm.h"
#include "Source/Storm/H/stpl.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"

typedef TSHashObject< ::SGAMEDATA, HASHKEY_NONE> SGameHashObject;

template<> void TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::SyncLeaveLock(int32_t nLockedHandle) {
    if (!nLockedHandle) {
      return;
    }

    LeaveCriticalSection(&this->tSync.m_critsect);
}

// Unlinks a SGAMEDATA from up to two intrusive hash-table chains (pHashLink1/pHashLink2 with their
// corresponding nHashLinkOffset fields). For each non-null link, computes the back-pointer using the stored
// offset, patches the predecessor's next pointer to skip this node, then zeroes the game's own link field and
// offset. Called during game teardown to remove the game from name/token lookup tables before freeing memory.
template<> __attribute__((noinline)) inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::Unlink(::SGAMEDATA * pNode) {
    if (pNode->m_linktoslot.m_next) {
      TSLink<::SGAMEDATA>* pLink = &pNode->m_linktoslot;
      TSLink<::SGAMEDATA>* pPrevLink = pLink->m_prevlink;
      if (pPrevLink) {
        TSLink<::SGAMEDATA>** ppNextBack = (TSLink<::SGAMEDATA>**)D2_StormNextLink(pLink, -1);
        *ppNextBack = pPrevLink;
        pLink->m_prevlink->m_next = pLink->m_next;
        pLink->m_prevlink = 0;
        pLink->m_next = 0;
      }

      pLink = &pNode->m_linktofull;
      pPrevLink = pLink->m_prevlink;
      if (pPrevLink) {
        TSLink<::SGAMEDATA>** ppNextBack = (TSLink<::SGAMEDATA>**)D2_StormNextLink(pLink, -1);
        *ppNextBack = pPrevLink;
        pLink->m_prevlink->m_next = pLink->m_next;
        pLink->m_prevlink = 0;
        pLink->m_next = 0;
      }
    }
}

template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::RawNext(::SGAMEDATA * pNode) {
    TSLink<::SGAMEDATA>* pLink = pNode ? (TSLink<::SGAMEDATA>*)((intptr_t)pNode + this->m_linkoffset) : &this->m_terminator;
    return (::SGAMEDATA*)pLink->m_next;
}

template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::Next(::SGAMEDATA * pNode) {
    TSLink<::SGAMEDATA>* pLink = pNode ? (TSLink<::SGAMEDATA>*)((intptr_t)pNode + this->m_linkoffset) : &this->m_terminator;
    intptr_t dwNext = pLink->m_next;
    return (::SGAMEDATA*)(dwNext <= 0 ? 0 : dwNext);
}

template<> void TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::Unlock(int32_t nLockedHandle) {
    if (!nLockedHandle) {
      return;
    }

    LeaveCriticalSection(&this->tSync.m_critsect);
}

template<> void TSHashTable<SGAMEDATA, HASHKEY_NONE>::Delete(::SGAMEDATA * pNode) {
    this->Unlink(pNode);
    this->InternalDelete(pNode);
}

template<> void TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::Delete(::SGAMEDATA * pNode) {
    this->Unlink(pNode);
    this->InternalDelete(pNode);
}

template<> void TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::DeleteUnlock(::SGAMEDATA * pNode, int32_t nLockedHandle) {
    this->Unlink(pNode);
    this->InternalDelete(pNode);
    if (!nLockedHandle) {
      return;
    }

    LeaveCriticalSection(&this->tSync.m_critsect);
}

template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::DeleteNode(::SGAMEDATA * pNode) {
    TSLink<::SGAMEDATA>* pSlotPtr = pNode ? (TSLink<::SGAMEDATA>*)((char*)pNode + this->m_linkoffset) : &this->m_terminator;
    ::SGAMEDATA* pNext = (::SGAMEDATA*)(pSlotPtr->m_next <= 0 ? 0 : pSlotPtr->m_next);
    pNode->Destructor();
    Storm::Source::SMem::SMemFree(pNode, D2Client::GAME::Game::gszTypeNameSGameData, -2, 0);
    return pNext;
}

static inline void SGAMEDATA_HashBarrier() { __asm__ __volatile__("" ::: "memory"); }
#define SGAMEDATA_HASH_BARRIER() SGAMEDATA_HashBarrier()

static D2_FORCEINLINE ::SGAMEDATA * SGAMEDATA_ListHead(TSExplicitList<SGAMEDATA, -572662307> * pList) {
    TSLink<::SGAMEDATA>* pTerminator = &pList->m_terminator;
    return (intptr_t)pTerminator->m_next <= 0 ? nullptr : (::SGAMEDATA*)pTerminator->m_next;
}

static D2_FORCEINLINE ::SGAMEDATA * SGAMEDATA_ListRawNext(TSExplicitList<SGAMEDATA, -572662307> * pList, ::SGAMEDATA * pNode) {
    TSLink<::SGAMEDATA>* pLink = pNode ? (TSLink<::SGAMEDATA>*)((char*)pNode + pList->m_linkoffset) : &pList->m_terminator;
    return (::SGAMEDATA*)pLink->m_next;
}

template<> __attribute__((noinline)) inline ::SGAMEDATA * TSHashTable<SGAMEDATA, HASHKEY_NONE>::Ptr(uint32_t dwHashVal, HASHKEY_NONE * pKey) {
    for (::SGAMEDATA* pGame = SGAMEDATA_ListHead(&this->tSlotListArray.m_data[dwHashVal & this->nSlotMask]); SGAMEDATA_HASH_BARRIER(), (intptr_t)pGame > 0;
         pGame = SGAMEDATA_ListRawNext(&this->tSlotListArray.m_data[dwHashVal & this->nSlotMask], pGame)) {
      if (pGame->m_hashval == dwHashVal) {
        return pGame;
      }
    }

    return nullptr;
}

// Looks up a game by 32-bit token in the hash-map without acquiring locks. Calls QSERVER_HashMapLookup with
// token as both key and unused parameter. Returns SGAMEDATA pointer if found, otherwise NULL. Caller must
// hold appropriate critical section.
template<> ::SGAMEDATA * TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::Ptr(uint32_t nHandle) {
    ::SGAMEDATA* pGame = this->TSHashTable<::SGAMEDATA, HASHKEY_NONE>::Ptr(nHandle, &this->tKey);
    return pGame;
}

// Generates a unique 32-bit game token by incrementing nNextGameToken monotonic counter. If counter wraps to
// zero, sets nTokenCounterWrapped flag and validates uniqueness via hash-map lookup. Returns token only when
// confirmed not to collide with any existing game in the hash map.
template<> __attribute__((noinline)) inline uint32_t TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::GenerateUniqueHandle() {
    while (true) {
      uint32_t& nSequence = this->nSequence;
      const uint32_t nHandle = ++nSequence;
      if (!nHandle) {
        this->bWrapped = 1;
        continue;
      }
      if (!this->bWrapped) {
        return nHandle;
      }
      if (!this->TSHashTable<::SGAMEDATA, HASHKEY_NONE>::Ptr(nHandle, &this->tKey)) {
        return this->nSequence;
      }
    }
}

template<> ::SGAMEDATA * TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::Lock(uint32_t nHandle, int32_t * pLockedHandle, int32_t bForWriting) {
    EnterCriticalSection(&this->tSync.m_critsect);
    *pLockedHandle = bForWriting ? 1 : -1;
    ::SGAMEDATA* pGame = this->TSHashTable<::SGAMEDATA, HASHKEY_NONE>::Ptr(nHandle, &this->tKey);
    if (!pGame) {
      if (*pLockedHandle) {
        LeaveCriticalSection(&this->tSync.m_critsect);
      }

      *pLockedHandle = 0;
    }

    return pGame;
}

// QServer game-token hash-table resize/rehash. Grows the game-token bucket array (pGameTokenHashBuckets) to
// 2*(old mask+1) entries via TSExplicitListArray_EnsureCount, detaching all existing intrusive list nodes
// into a temporary pending list, re-initializing every new bucket as an empty self-linked intrusive list,
// updating nGameTokenHashMask, then re-inserting each pending node into its new bucket by (token & newMask).
// Operates on the QServer (game-gateway) token->game lookup map using the engine's TSIntrusiveList helpers;
// the heavy negated-pointer arithmetic is the intrusive-list back-link idiom. Internal hash-map maintenance;
// no network I/O. The link's next element, or 0 at the end.
static D2_FORCEINLINE intptr_t SlotLinkNext(TSLink<::SGAMEDATA>* pLink) {
    const intptr_t nNext = pLink->m_next <= 0 ? 0 : pLink->m_next;
    return nNext;
}

typedef TSExplicitList<::SGAMEDATA, -572662307> SGameSlotList;

// Links pNode at the tail of pList: takes it out of whatever list holds it, then puts it before the
// terminator.
static D2_FORCEINLINE void SlotListLinkToTail(SGameSlotList* pList, intptr_t nNode) {
    TSLink<::SGAMEDATA>* pLink = (TSLink<::SGAMEDATA>*)(nNode + pList->m_linkoffset);
    pLink->Unlink();
    TSLink<::SGAMEDATA>* pPrevLink = pList->m_terminator.m_prevlink;
    pLink->m_prevlink = pPrevLink;
    pLink->m_next = pPrevLink->m_next;
    pPrevLink->m_next = nNode;
    pList->m_terminator.m_prevlink = pLink;
}

// The list's first node, or 0 when it is empty.
static D2_FORCEINLINE intptr_t SlotListHead(SGameSlotList* pList) {
    return SlotLinkNext(&pList->m_terminator);
}

// The list's storage without its destructor: the temporary list is torn down by hand, so no unwind state is kept.
struct SGameSlotListStorage {
    int m_linkoffset;
    TSLink<::SGAMEDATA> m_terminator;
};

template<> __attribute__((noinline)) inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::GrowListArray() {
    uint32_t nOldCount = this->nSlotMask + 1;
    uint32_t nNewCount = 2 * nOldCount;
    SGameSlotListStorage tTempStorage;
    SGameSlotList* pTempList = (SGameSlotList*)&tTempStorage;
    pTempList->m_terminator.m_prevlink = &pTempList->m_terminator;
    pTempList->m_linkoffset = -572662307;
    pTempList->m_terminator.m_next = ~(uintptr_t)&pTempList->m_terminator;
    pTempList->ChangeLinkOffset((int)offsetof(SGameHashObject, m_linktoslot));

    for (uint32_t i = 0; i < nOldCount; i++) {
      intptr_t nNode;
      for (;;) {
        SGameSlotList* pSlot = &this->tSlotListArray.m_data[i];
        nNode = SlotListHead(pSlot);
        if (!nNode) {
          break;
        }
        SlotListLinkToTail(pTempList, nNode);
      }
    }

    this->tSlotListArray.SetCount(nNewCount);
    for (uint32_t i = 0; i < nNewCount; i++) {
      this->tSlotListArray.m_data[i].ChangeLinkOffset((int)offsetof(SGameHashObject, m_linktoslot));
    }
    this->nSlotMask = nNewCount - 1;

    intptr_t nNode;
    while ((nNode = SlotListHead(pTempList)) != 0) {
      SlotListLinkToTail(&this->tSlotListArray.m_data[*(uint32_t*)nNode & this->nSlotMask], nNode);
    }

    pTempList->Destructor();
}

template<> __attribute__((noinline)) inline int32_t TSHashTable<SGAMEDATA, HASHKEY_NONE>::MonitorFullness(uint32_t nSlot) {
    TSLink<::SGAMEDATA>* ppBucket;
    /* At most 1024 games run at once
                          */ if (this->nSlotMask >= 0x3ff) {
      return 0;
    }
    if (this->nFullnessIndicator > 3) {
      this->nFullnessIndicator -= 3;
    } else {
      this->nFullnessIndicator = 0;
    }

    TSExplicitList<::SGAMEDATA, -572662307>* const& pSlotLists = this->tSlotListArray.m_data;
    for (intptr_t nSize = SlotLinkNext(&pSlotLists[nSlot].m_terminator); nSize > 0; ) {
      this->nFullnessIndicator++;
      if (this->nFullnessIndicator > 0xd) {
        this->nFullnessIndicator = 0;
        this->GrowListArray();
        return 1;
      }

      TSExplicitList<::SGAMEDATA, -572662307>* pValue = &pSlotLists[nSlot];
      ppBucket = nSize ? (TSLink<::SGAMEDATA>*)(pValue->m_linkoffset + nSize) : &pValue->m_terminator;
      nSize = ppBucket->m_next;
    }

    return 0;
}

// Allocates a new SGAMEDATA in the QServer hash map using nHashVal as key. Rehashes the bucket array if
// overloaded, then calls the vtable CreateGame factory, splices the new game into the active-game
// doubly-linked list, and sets pGame->nToken. Returns the new game or NULL on allocation failure.
template<> __attribute__((noinline)) inline ::SGAMEDATA * TSHashTable<SGAMEDATA, HASHKEY_NONE>::New(uint32_t dwHashVal, HASHKEY_NONE * pKey, uint32_t nExtraBytes, uint32_t dwFlags) {
    TSLink<::SGAMEDATA>* ppActiveListLink;
    uint32_t nIdInBucket = dwHashVal & this->nSlotMask;
    int32_t bRehashed = this->MonitorFullness(nIdInBucket);
    if (bRehashed) {
      nIdInBucket = dwHashVal & this->nSlotMask;
    }

    TSExplicitList<::SGAMEDATA, -572662307>* pSlotList = this->tSlotListArray.m_data + nIdInBucket;
    ::SGAMEDATA* pGame = this->InternalNew(pSlotList, nExtraBytes, dwFlags);
    if (pGame) {
      ppActiveListLink = (TSLink<::SGAMEDATA>*)((char*)pGame + this->tFullList.m_linkoffset);
    } else {
      ppActiveListLink = &this->tFullList.m_terminator;
    }

    TSLink<::SGAMEDATA>* pExistingHead = ppActiveListLink->m_prevlink;
    if (pExistingHead) {
      char* pBackLink;
      pBackLink = (char*)D2_StormNextLink(ppActiveListLink, -1);
      *(TSLink<::SGAMEDATA>**)pBackLink = pExistingHead;
      ppActiveListLink->m_prevlink->m_next = ppActiveListLink->m_next;
      ppActiveListLink->m_prevlink = 0;
      ppActiveListLink->m_next = 0;
    }

    TSLink<::SGAMEDATA>* pLink = this->tFullList.m_terminator.m_prevlink;
    ppActiveListLink->m_prevlink = pLink;
    ppActiveListLink->m_next = pLink->m_next;
    pLink->m_next = (intptr_t)pGame;
    this->tFullList.m_terminator.m_prevlink = ppActiveListLink;
    pGame->m_hashval = dwHashVal;
    return pGame;
}

template<> ::SGAMEDATA * TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::New(uint32_t * pHandle) {
    uint32_t nNewToken = this->GenerateUniqueHandle();
    *pHandle = nNewToken;
    ::SGAMEDATA* pGame = this->TSHashTable<::SGAMEDATA, HASHKEY_NONE>::New(nNewToken, &this->tKey, 0, 0);
    return pGame;
}

template<> ::SGAMEDATA * TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::NewLock(uint32_t * pHandle, int32_t * pLockedHandle) {
    EnterCriticalSection(&this->tSync.m_critsect);
    *pLockedHandle = 1;
    uint32_t nNewToken = this->GenerateUniqueHandle();
    *pHandle = nNewToken;
    ::SGAMEDATA* pGame = this->TSHashTable<::SGAMEDATA, HASHKEY_NONE>::New(nNewToken, &this->tKey, 0, 0);
    return pGame;
}

