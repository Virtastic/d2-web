#include "Source/D2Client/Utils.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Headers/d2_platform.h"

namespace D2Client::_Utils {

void __fastcall OnUnitModeChange(D2UnitStrc * pUnit) {

}

void __fastcall AnimOnSkillCast(D2UnitStrc * pUnit, D2UnitStrc * pTargetUnit) {

}

int32_t __fastcall RollRandomNumerUpToArgument(int32_t nNumber) {
    return D2_SeedRollLimited(&UNIT::Player::GetPlayerUnitUI()->sSeed, nNumber);
}

int32_t __fastcall RollRandomNumber(int32_t nMin, int32_t nMax) {
    int32_t nRoll = RollRandomNumerUpToArgument(nMax - nMin + 1);
    return nRoll + nMin;
}

int32_t __fastcall RollRandomNumberTimesTwo(int32_t nRange) {
    int32_t nRoll = RollRandomNumerUpToArgument(nRange * 2 + 1);
    return nRoll - nRange;
}

float __stdcall CalcHypotenuse(float a, float b) {
    a = b * b + a * a;
    long double fSqrt = sqrt((double)a);
    return (float)fSqrt;
}

float __stdcall CalcHypotenusePowered(float fX, float fY) {
    return fY * fY + fX * fX;
}

} // namespace D2Client::_Utils