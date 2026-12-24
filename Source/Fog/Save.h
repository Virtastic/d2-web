#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2MercSaveDataStrc
#define D2_DEFINED_D2MercSaveDataStrc
struct D2MercSaveDataStrc {
    uint32_t dwFlags;
    uint32_t dwSeed;
    uint16_t wNameIndex;
    uint16_t wHirelingId;
    uint32_t dwExperience;
    uint32_t adwUnknown10[4];
};

#endif // D2_DEFINED_D2MercSaveDataStrc
#ifndef D2_DEFINED_D2SaveHandSkillStrc
#define D2_DEFINED_D2SaveHandSkillStrc
struct D2SaveHandSkillStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    short nSkillId;
    short nItemIndex;
};

#endif // D2_DEFINED_D2SaveHandSkillStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveHeaderStrc {
    uint32_t dwMagic;
    uint32_t dwVersion;
    char szCharName[15];
    uint8_t byPad17;
    uint32_t dwCharFlags;
    uint16_t wTxtSkillsCount;
    uint16_t wSkillTabCount;
    uint16_t wHeaderSize;
    uint16_t wClassId;
    uint8_t aReserved24[34];
    uint8_t aHotkeyData[16];
    uint8_t byLeftSkillHotkey;
    uint8_t byRightSkillHotkey;
    uint8_t byDifficulty; // Difficulty nibble pair; the loader reads the high nibble with >>4.
    uint16_t wGuildFlags;
    uint16_t wGuildTagHi;
    uint16_t wGuildTagLo;
    uint32_t aGuildNameRaw[7]; // 28 bytes at an unaligned offset that the loader clears as SEVEN DWORDS.
    uint8_t byGuildInfoB;
    uint8_t byGuildInfoD;
    uint8_t byGuildInfoA;
    uint16_t wGuildInfoLo;
    uint8_t byGuildInfoC;
    uint8_t byInitSeedByte;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SaveHotKeyStrc
#define D2_DEFINED_D2SaveHotKeyStrc
struct D2SaveHotKeyStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t nSkillIdAndHand;
    short nItemIndex;
};

#endif // D2_DEFINED_D2SaveHotKeyStrc
#ifndef D2_DEFINED_D2SaveFileHeaderStrc
#define D2_DEFINED_D2SaveFileHeaderStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveFileHeaderStrc {
    uint32_t dwHeader;
    uint32_t dwFileVersion;
    uint32_t nFileSize; // total .d2s file size; file-bound (save header), 4 bytes on disk
    uint32_t dwChecksum;
    uint32_t dwWeaponSwapFlags; // flags dword: bit 0 = weapon set swapped
    char szCharacterName[16];
    uint32_t dwCharacterStatus;
    uint8_t nPlayerClassId;
    uint8_t nConst16;
    uint8_t nMaxSkillsCount;
    uint8_t bCharacterLevel;
    __time32_t nCreateTime;
    int nTime32;
    int nTimeEx;
    D2SaveHotKeyStrc pHotKeys[16];
    D2SaveHandSkillStrc pLeftHand;
    D2SaveHandSkillStrc pRightHand;
    D2SaveHandSkillStrc pLeftSwapHand;
    D2SaveHandSkillStrc pRightSwapHand;
    char pAppearance1[16];
    char pAppearance2[16];
    uint8_t pDifficulty[3];
    int nInitSeed;
    D2MercSaveDataStrc sMerc; // Reserved merc block padding (copied by LoadMerc but never written by SaveMercData)
    uint8_t nGuildInfo[3];
    uint8_t nReserved[125]; // Unused header padding bytes (zeroed on save, never read)
}; D2_PACKED_END
static_assert(sizeof(D2SaveFileHeaderStrc) == 0x14F, "the .d2s header is 0x14F bytes on every ABI");

#endif // D2_DEFINED_D2SaveFileHeaderStrc
namespace Fog::Save {

DWORD __stdcall CalcChecksum(uint8_t * pSaveFile, int32_t nSize);
int32_t __stdcall CalcChecksum2(uint8_t * pbData, int32_t nSize);
int __stdcall ReadEncodedInt14Bit(uint8_t * pBuffer);
void __stdcall WriteEncodedInt14Bit(uint8_t * pBuffer, uint32_t nValue);
int __stdcall ReadEncodedInt32Bit(uint8_t * pBuffer);
uint32_t __stdcall ParseStringValue(char * szText, uint32_t nNumber);

} // namespace Fog::Save