#pragma once

#include "Source/D2Common/DataTbls/MissileTbls.h"
#include "Source/D2Common/D2MissilesTxt.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Common::DATATBLS::MissileTbls {

#ifndef D2_DEFINED_INLINE_GetMissleById
#define D2_DEFINED_INLINE_GetMissleById
__attribute__((noinline)) inline D2MissilesTxt * __fastcall GetMissleById(int32_t nMissileId) {
    if (nMissileId < 0 || nMissileId >= ITEMS::Items::sgptDataTable->nTxtMissilesSize) {
      return nullptr;
    }

    return ITEMS::Items::sgptDataTable->pTxtMissiles + nMissileId;
}
#endif

static inline D2MissilesTxt * GetMissleByIdInline(int32_t nMissileId) {
    if (nMissileId < 0 || nMissileId >= ITEMS::Items::sgptDataTable->nTxtMissilesSize) {
      return nullptr;
    }

    return ITEMS::Items::sgptDataTable->pTxtMissiles + nMissileId;
}

} // namespace D2Common::DATATBLS::MissileTbls