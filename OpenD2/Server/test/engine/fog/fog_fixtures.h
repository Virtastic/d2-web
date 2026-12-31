// A pool system of a case's own (Memory.cpp InitPoolSystem: one of its slots, given back with
// FreeMemoryPool), so the engine's pools are not touched. Shared by the fog_memory cases.
#pragma once

#include "Source/Fog/Memory.h"
#include "Source/Fog/Memory.data.h"
#include "Source/Fog/D2MemoryManagerStrc.h"
#include "Source/Fog/D2PoolManagerStrc.h"

#include <stdint.h>

// A OPEND2_CHECKED=asan build takes every Fog block from malloc
// (Memory.cpp, OPEND2_SANITIZE_MALLOC): the cases on the pools' slot layout skip there.
#if OPEND2_SANITIZE_MALLOC
#define FOG_POOL_LAYOUT_CASE * doctest::skip()
#else
#define FOG_POOL_LAYOUT_CASE
#endif

namespace {

// The global pool system is made by the first allocation; a case's own needs it first.
inline void FogEnsureGlobalPoolSystem() {
    if (!Fog::Memory::pGlobalPoolSystem.bInit) {
        const uint32_t kAnyBytes = 16;
        void * p = Fog::Memory::AllocClientMemory(kAnyBytes, (char *)"fog_fixtures.h", __LINE__, 0);
        Fog::Memory::FreeClientMemory(p, (char *)"fog_fixtures.h", __LINE__, 0);
    }
}

// A pool system whose largest pooled block is nMaxBlockSize, or null when all are taken.
inline D2PoolManagerStrc * FogNewPoolSystem(const char * szName, int32_t nMaxBlockSize) {
    FogEnsureGlobalPoolSystem();
    if (Fog::Memory::pGlobalPoolSystem.nManagers >= OD2_ENGINE_MAX_GAMES + 1 &&
        !Fog::Memory::pGlobalPoolSystem.nFreeManagerIndex) {
        return nullptr;
    }
    D2PoolManagerStrc * pManager = nullptr;
    Fog::Memory::InitPoolSystem(&pManager, (char *)szName, nMaxBlockSize, 0);
    return pManager;
}

}  // namespace
