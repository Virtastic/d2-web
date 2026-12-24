#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

#ifndef D2_DEFINED_D2GamePalShiftGreenBloodStrc
#define D2_DEFINED_D2GamePalShiftGreenBloodStrc
struct D2GamePalShiftGreenBloodStrc {
    uint8_t abyRemap[256]; // palette index remap read whole from GreenBlood.dat; AllocPalShiftGreenBlood allocs/memsets/reads 0x100 bytes
};

#endif // D2_DEFINED_D2GamePalShiftGreenBloodStrc
struct D2GamePalShiftRandTransformStrc {
    uint8_t field_0x0;
    uint8_t _pad_0x0001[7678];
};

#ifndef D2_DEFINED_D2PalShiftEntryStrc
#define D2_DEFINED_D2PalShiftEntryStrc
struct D2PalShiftEntryStrc {
    int32_t nMonsterId;
    uint8_t aPalShifts[4096];
    struct D2PalShiftEntryStrc * pNext;
};

#endif // D2_DEFINED_D2PalShiftEntryStrc
namespace D2Client::GAME::PalShift {

void __stdcall InitPal();
void __stdcall FreeGamePalShift();
struct D2PalShiftEntryStrc * __fastcall FindPalShiftByToken(int32_t nToken);
// Loads a monster's palshift.dat color-remapping table on demand. Looks up MonStats for nMonsterId, returns
// early if missing or if a palshift entry already exists. Builds the path Data\\Global\\Monsters\\<2-char
// monster code>\\Cof\\palshift.dat, opens it if present, allocates a 0x1008-byte client-memory entry, reads
// the file into it, applies the green-blood palette transform, links it into the global palshift list, and
// registers it in gpMonsterPalShiftList by monster index. Side effects: client-memory alloc, MPQ file read,
// mutates global palshift list/array.
void __fastcall LoadMonsterPalShift(int32_t nMonsterId);
struct D2GamePalShiftRandTransformStrc * * __fastcall GetMonsterTransform(struct D2UnitStrc * pUnit);
int32_t __fastcall GenerateShiftDuration(struct D2UnitStrc * pUnitSeedBase, uint16_t nSeedInput);
struct D2GamePalShiftGreenBloodStrc * __stdcall GetGreenBloodTable();
// 1 internal function (defined in .cpp)

} // namespace D2Client::GAME::PalShift