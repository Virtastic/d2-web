// Debug only (cmake -DD2_SPRITECACHE_CHECK=ON; off by default): verifies the sprite cache's LRU,
// priority and free lists after each change to them, and aborts at the first bad one, naming the
// threads that made the last changes (natively with their stacks).
// Included by SpriteCache.cpp only; without the definition every macro here is empty.
#pragma once

#ifndef D2_SPRITECACHE_CHECK

#define SPRITECACHE_CHECK_BEGIN(pGfxMemory, szWhat) ((void)0)
#define SPRITECACHE_CHECK_END(pGfxMemory) ((void)0)

#else

#include <atomic>
#include <cstdlib>
#if !defined(__EMSCRIPTEN__) && __has_include(<execinfo.h>)
#include <execinfo.h>
#define SPRITECACHE_CHECK_STACKS 1
#endif

namespace D2SpriteCacheCheck {

struct Change {
    const char* szWhat;
    const void* pThread;
    int nFrames;
    void* apFrames[24];
};

inline Change gaChanges[8];
inline std::atomic<uint32_t> gnChanges{0};
inline std::atomic<const void*> gpOwner{nullptr};
inline std::atomic<const char*> gszOwnerWhat{nullptr};
inline thread_local char tSelf;
inline thread_local int tnDepth;

inline void PrintStack(void* const* apFrames, int nFrames) {
#ifdef SPRITECACHE_CHECK_STACKS
    backtrace_symbols_fd(apFrames, nFrames, 2);
#else
    (void)apFrames;
    (void)nFrames;
#endif
}

[[noreturn]] inline void Fail(const char* szWhat, const char* szProblem, int nList, int nIndex) {
    static const char* const aszList[] = {"lru", "priority", "free"};
    fprintf(stderr, "SPRITECACHE_CHECK: %s (%s list, position %d) at '%s', thread %p\n", szProblem, nList < 0 ? "-" : aszList[nList], nIndex, szWhat, (void*)&tSelf);
#ifdef SPRITECACHE_CHECK_STACKS
    void* apFrames[24];
    PrintStack(apFrames, backtrace(apFrames, 24));
#endif
    const uint32_t nLast = gnChanges.load();
    for (uint32_t i = 1; i <= 8 && i <= nLast; i++) {
      const Change& tChange = gaChanges[(nLast - i) % 8];
      fprintf(stderr, "SPRITECACHE_CHECK: change -%u '%s', thread %p\n", i, tChange.szWhat, tChange.pThread);
      PrintStack(tChange.apFrames, tChange.nFrames);
    }
    fflush(stderr);
    abort();
}

template <class TMemory>
inline void Verify(TMemory* pGfxMemory, const char* szWhat) {
    EnterCriticalSection(&pGfxMemory->lpCriticalSection);
    if (pGfxMemory->pSpriteCache) {
      auto* pEntries = pGfxMemory->pSpriteCache->aEntries;
      const int nMax = (int)_countof(pGfxMemory->pSpriteCache->aEntries);
      uint8_t abSeen[0x1400] = {};
      decltype(pEntries) apHead[3] = {pGfxMemory->pLruHead, pGfxMemory->pPriorityLruHead, pGfxMemory->pFreeHead};
      decltype(pEntries) apTail[3] = {pGfxMemory->pLruTail, pGfxMemory->pPriorityLruTail, pGfxMemory->pFreeTail};
      for (int nList = 0; nList < 3; nList++) {
        decltype(pEntries) pPrev = nullptr;
        int i = 0;
        for (auto* pEntry = apHead[nList]; pEntry; pPrev = pEntry, pEntry = pEntry->pNext, i++) {
          const ptrdiff_t nEntry = pEntry - pEntries;
          if (nEntry < 0 || nEntry >= nMax) {
            Fail(szWhat, "link out of the entry table", nList, i);
          }
          if (abSeen[nEntry]) {
            Fail(szWhat, abSeen[nEntry] == nList + 1 ? "loop" : "entry on two lists", nList, i);
          }
          abSeen[nEntry] = (uint8_t)(nList + 1);
          // The free list's head keeps the pPrev it had; only the two LRU lists promise a clean one.
          if (pEntry->pPrev != pPrev && !(nList == 2 && !pPrev)) {
            Fail(szWhat, "pPrev disagrees with pNext", nList, i);
          }
          if (nList < 2 && pEntry->pData && (pEntry->dwFlags & 1) != (uint32_t)nList) {
            Fail(szWhat, "priority flag disagrees with the list", nList, i);
          }
        }
        if (pPrev != apTail[nList]) {
          Fail(szWhat, "tail is not the last entry", nList, i);
        }
      }
    }
    LeaveCriticalSection(&pGfxMemory->lpCriticalSection);
}

inline void Begin(const char* szWhat) {
    if (tnDepth++) {
      return;
    }
    const void* pNobody = nullptr;
    if (!gpOwner.compare_exchange_strong(pNobody, &tSelf)) {
      const char* szOther = gszOwnerWhat.load();
      fprintf(stderr, "SPRITECACHE_CHECK: thread %p is inside '%s'\n", pNobody, szOther ? szOther : "?");
      Fail(szWhat, "two threads change the lists at once", -1, 0);
    }
    gszOwnerWhat = szWhat;
    Change& tChange = gaChanges[gnChanges.load() % 8];
    tChange.szWhat = szWhat;
    tChange.pThread = &tSelf;
#ifdef SPRITECACHE_CHECK_STACKS
    tChange.nFrames = backtrace(tChange.apFrames, 24);
#endif
    gnChanges++;
}

template <class TMemory>
inline void End(TMemory* pGfxMemory) {
    if (--tnDepth) {
      return;
    }
    Verify(pGfxMemory, gszOwnerWhat.load());
    gpOwner = nullptr;
}

} // namespace D2SpriteCacheCheck

#define SPRITECACHE_CHECK_BEGIN(pGfxMemory, szWhat) D2SpriteCacheCheck::Begin(szWhat)
#define SPRITECACHE_CHECK_END(pGfxMemory) D2SpriteCacheCheck::End(pGfxMemory)

#endif // D2_SPRITECACHE_CHECK
