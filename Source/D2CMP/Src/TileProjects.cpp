#include "Source/D2CMP/Src/TileProjects.h"
#include "Source/D2CMP/Pallete.h"
#include "Source/D2Common/D2TileLibraryEntryStrc.h"
#include "Source/D2CMP/Src/FindTiles.h"
#include "Source/D2CMP/Src/SpriteCache.h"
#include "Source/D2CMP/Src/Tilecmp.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

namespace D2CMP::SRC::TileProjects {

static D2TileProjectStrc * gpTileProjectListHead = 0;

void __stdcall Free() {
    D2TileProjectStrc* pMemoryToFree = gpTileProjectListHead;
    while (pMemoryToFree) {
      D2TileProjectStrc* pNextToFree;
      pNextToFree = pMemoryToFree->pNext;
      Tilecmp::FreeTileCache(pMemoryToFree->pTileLibrary, 0);
      pMemoryToFree->pTileLibrary = 0;
      FindTiles::FreeHashTable(pMemoryToFree->pHash);
      pMemoryToFree->pHash = 0;
      D2_FREE_AT(pMemoryToFree, ".\\SRC\\TileProjects.cpp", 0x2a);
      pMemoryToFree = pNextToFree;
    }

    gpTileProjectListHead = 0;
}

static D2TileProjectStrc * sFindByFilename(char * szFilename) {
    for (D2TileProjectStrc* pProject = gpTileProjectListHead; pProject; pProject = pProject->pNext) {
      if (!strcmp(pProject->szFilename, szFilename)) {
        return pProject;
      }
    }

    return nullptr;
}

D2TileLibraryHashStrc * __stdcall GetProjectId(char * szText) {
    D2TileProjectStrc* pTileProjectNode = sFindByFilename(szText);
    if (pTileProjectNode) {
      return pTileProjectNode->pHash;
    }

    return 0;
}

D2TileLibraryHeaderStrc * __stdcall Alloc(D2TileLibraryHashStrc * * ppHash, char * szFilename) {
    D2TileLibraryHeaderStrc* pTileData = 0;
    D2MPQFileStrc* pFile = 0;
    D2TileProjectStrc* pExistingNode = sFindByFilename(szFilename);
    if (pExistingNode) {
      *ppHash = pExistingNode->pHash;
      return pExistingNode->pTileLibrary;
    }

    uint32_t nFileSize = SpriteCache::LoadFromFile(szFilename);
    D2TileLibraryHeaderStrc* pTileBuffer = (D2TileLibraryHeaderStrc*)D2_ALLOC_AT(nFileSize, ".\\SRC\\TileProjects.cpp", 0x6b);
    if (!pTileBuffer) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x6c);
      exit(-1);
    }

    memset(pTileBuffer, 0, nFileSize);
    D2Hell::CheckIfFileExists(nullptr, szFilename, &pFile, 0);
    D2Hell::D2FileReadFile(nullptr, pFile, pTileBuffer, nFileSize);
    D2Hell::D2FileCloseFile(nullptr, pFile);
    Tilecmp::FixupMinimalPointers(pTileBuffer, &pTileData, szFilename);
    D2TileLibraryHashStrc* pNewHash = Tilecmp::RegisterTilesForLookup(pTileData);
    D2TileProjectStrc* pNewNode = D2_NEW_AT(D2TileProjectStrc, ".\\SRC\\TileProjects.cpp", 0x7b);
    if (!pNewNode) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x7c);
      exit(-1);
    }

    memset(pNewNode, 0, sizeof(*pNewNode));
    pNewNode->pNext = gpTileProjectListHead;
    pNewNode->pTileLibrary = pTileData;
    pNewNode->pHash = pNewHash;
    gpTileProjectListHead = pNewNode;
    strcpy((char*)pNewNode, szFilename);
    *ppHash = pNewNode->pHash;
    return pTileData;
}

} // namespace D2CMP::SRC::TileProjects

namespace D2CMP::Pallete {

// Calls pfnCallback(pTileEntry, pContext) for every tile entry of every loaded tile project (gpTileProjectListHead); returns the call count.
int32_t __stdcall TileProjectForEachTileEntry(pfnTileEntryEnum pfnCallback, void * pContext) {
    D2TileProjectStrc* pProject = SRC::TileProjects::gpTileProjectListHead;
    int nInvokeCount = 0;
    if (!pfnCallback) {
      return 0;
    }

    for (; pProject; pProject = pProject->pNext) {
      D2TileLibraryHeaderStrc* pLibrary = pProject->pTileLibrary;
      for (int iTileEntry = 0; iTileEntry < pLibrary->nTiles; ++iTileEntry) {
        (*pfnCallback)(&pLibrary->pTiles[iTileEntry], pContext);
        ++nInvokeCount;
      }
    }

    return nInvokeCount;
}

// Returns the tile library whose pTiles array holds pTargetEntry, or NULL.
D2TileLibraryHeaderStrc * __stdcall TileProjectFindLibraryOfTile(D2TileLibraryEntryStrc * pTargetEntry) {
    D2TileLibraryEntryStrc* pTileEntry;
    D2TileLibraryHeaderStrc* pTileBuffer;
    D2TileProjectStrc* pCacheIter = SRC::TileProjects::gpTileProjectListHead;
    do {
      int iTileEntry;
      if (!pCacheIter) {
        return nullptr;
      }

      pTileBuffer = pCacheIter->pTileLibrary;
      iTileEntry = 0;
      if (pTileBuffer->nTiles > 0) {
        pTileEntry = pTileBuffer->pTiles;
        do {
          if (pTargetEntry == pTileEntry) {
            return pTileBuffer;
          }

          iTileEntry++;
          pTileEntry++;
        } while (iTileEntry < pTileBuffer->nTiles);
      }

      pCacheIter = pCacheIter->pNext;
    } while (true);
}

} // namespace D2CMP::Pallete
