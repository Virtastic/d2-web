#include "Source/D2Common/D2CommonRoot.h"
#include "Source/D2Common/D2RoomExStrc.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/Seed.h"
#include "Source/D2Common/Units/Missile.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Common/D2Common.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/Seed.inline.h"

namespace D2Common {

int __fastcall ItemTblsCalcExprParseTokenType(char * szKey) {
    int32_t nCmpResult = Storm::Source::SSTR::SStrCmpI(szKey, "min", 0x20);
    if (!nCmpResult) {
      return 0;
    }

    nCmpResult = Storm::Source::SSTR::SStrCmpI(szKey, "max", 0x20);
    if (!nCmpResult) {
      return 1;
    }

    nCmpResult = Storm::Source::SSTR::SStrCmpI(szKey, "rand", 0x20);
    if (!nCmpResult) {
      return 2;
    }

    nCmpResult = Storm::Source::SSTR::SStrCmpI(szKey, "stat", 0x20);
    return nCmpResult ? -1 : 3;
}

int __fastcall ItemTblsCalcExprGetConstTwo(int nFunctionIndex) {
    return 2;
}

// Callback used by missile calc VM evaluator; maps calc opcode/context to GetSpecialParamValue.
int32_t __fastcall MissileCalcVMCallbackGetSpecialParam(uint32_t nCalcOp, D2MissileCalcContextStrc * pCalcCtx) {
    if (!pCalcCtx) {
      return 0;
    }

    int32_t nSpecialParamValue = Units::Missile::GetSpecialParamValue(pCalcCtx->pMissile, pCalcCtx->pOwner, (uint8_t)nCalcOp, pCalcCtx->nMissileId, pCalcCtx->nMissileLevel);
    return nSpecialParamValue;
}

} // namespace D2Common