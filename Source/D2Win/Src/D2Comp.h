#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BinFieldInputStrc;
struct D2CharSelCompStrc;
struct D2CharSelStrc;
struct D2GfxDataStrc;
struct D2PoolManagerStrc;
struct DC6;

#ifndef D2_DEFINED_D2CompCharacterCompositeItemStrc
#define D2_DEFINED_D2CompCharacterCompositeItemStrc
struct D2CompCharacterCompositeItemStrc {
    int nItemCode;
    int nWeaponClass; // Items.txt wclass mapped through gaCompWeaponClassByCodeIndex (stored).
    int nItemTypeIndex;
};

#endif // D2_DEFINED_D2CompCharacterCompositeItemStrc
#ifndef D2_DEFINED_D2CompCofCacheEntryStrc
#define D2_DEFINED_D2CompCofCacheEntryStrc
struct D2CompCofCacheEntryStrc {
    int nRefCount;
    int32_t nAnimMode;
    int32_t nPlayerClassId;
    uint32_t dwWeaponClassToken;
    uint32_t nCofFileSize;
    uint8_t * pCofData;
    struct D2CompCofCacheEntryStrc * pNext;
    struct D2CompCofCacheEntryStrc * pPrev;
};

#endif // D2_DEFINED_D2CompCofCacheEntryStrc
#ifndef D2_DEFINED_D2CompCofListNodeStrc
#define D2_DEFINED_D2CompCofListNodeStrc
struct D2CompCofListNodeStrc {
    struct D2CompCofCacheEntryStrc * pCacheEntry;
    struct D2CompCofListNodeStrc * pNext;
};

#endif // D2_DEFINED_D2CompCofListNodeStrc
namespace D2Win::Src::D2Comp {

void __stdcall DestroyCompositeUnit(struct D2CharSelCompStrc * pCharSel, int32_t bUnlink);
void __stdcall SetUnitDisplayStrings(struct D2CharSelCompStrc * pCompUnit, uint16_t * wszText1, uint16_t * wszText2, uint16_t * wszText3, uint16_t * wszText4, int32_t nDisplayFlags, int32_t nExtraData);
BOOL __fastcall SetAnimationMode(struct D2CharSelCompStrc * pCompUnit, int32_t nAnimMode);
void __stdcall SetSelectionAndAuraImages(struct DC6 * pDC6, struct DC6 * pDC62);
void __stdcall CreateCompositeUnit(struct D2CharSelCompStrc * pCompUnit, uint32_t nPlayerClassId, uint32_t nAnimMode, uint8_t * pbyEquipSlots, char * szText);
void __stdcall FreeAllCompositeUnits();
void __stdcall SetAnimationSpeed(struct D2CharSelCompStrc * pCompUnit, uint8_t bySpeed);
int __stdcall GetNumFrames(struct D2CharSelCompStrc * pCompUnit);
void __stdcall SetCurrentFrame(struct D2CharSelCompStrc * pCompUnit, uint32_t nTargetFrame);
void __stdcall SetScreenX(struct D2CharSelCompStrc * pCompUnit, int32_t nScreenX);
void __stdcall SetScreenY(struct D2CharSelCompStrc * pCompUnit, int32_t nScreenY);
uint32_t __stdcall GetFlags(struct D2CharSelCompStrc * pCompUnit);
void __stdcall SetFlags(struct D2CharSelCompStrc * pCharSel, uint32_t dwFlags);
char * __stdcall GetTitlePrefix(uint32_t nCharClass, uint32_t nTitleRank, int32_t bExpansion);
struct D2CharSelCompStrc * __stdcall AllocCharSelectComponent(uint32_t nPlayerClassId, int32_t nAnimMode, uint8_t * pbyEquipSlots, char * szText);
void __fastcall PopulateComponentFromCOF(struct D2CharSelCompStrc * pCOFData, struct D2GfxDataStrc * pGfxData);
uint8_t * __fastcall GetPaletteTransformTable(uint32_t nPaletteShift);
void __fastcall DrawUnitShadow(struct D2CharSelCompStrc * pCompUnit);
BOOL __fastcall DrawCompositeUnit(struct D2CharSelCompStrc * pCompUnit, int32_t nDrawColor);
int32_t __stdcall TruncateStringToFitWidth(uint16_t * wszText, int32_t nMaxWidth);
// One line of the channel-player tooltip DrawOOGChannelPlayers lays out (0x208 bytes,
// constructed by ZeroBuffer512, which clears the text).
struct D2CompTextLineStrc {
    uint16_t wszText[256];
    int nWidth;
    int nHeight;
};
void __stdcall AddTextLineToLayout(uint16_t * wszText, D2CompTextLineStrc * pLines, int * pnLineCount, int * pnMaxWidth, int * pnTotalHeight);
void * __fastcall ZeroBuffer512(void * pBuffer);
void __fastcall UnlinkCompositeUnit(struct D2CharSelCompStrc * pCompUnit);
void __stdcall FreeServerMemory(void * pMemory);
void * __stdcall LoadExcelTxtFile(struct D2PoolManagerStrc * pMemory, char * szFileBaseName, char * szFileExt, uint32_t * pnSize);
void * __stdcall LoadTxt(struct D2PoolManagerStrc * pMemory, char * szTxtName, struct D2BinFieldInputStrc * pBinFields, uint32_t * pSize, int32_t nLineLength);
void __fastcall AllocTxtItems(struct D2PoolManagerStrc * pMemory);
int32_t __stdcall IsItemTypeDescendant(int32_t nItemType, int32_t nAncestorType);
struct D2CharSelCompStrc * __stdcall GetCompositeUnitListHead();
struct D2CharSelCompStrc * __stdcall GetNextCompositeUnit(struct D2CharSelCompStrc * pCompUnit);
void __stdcall LoadAllItemPalettes();
void __stdcall InitEmblemColorTables();
int __fastcall DrawUnitNameAndTitle(struct D2CharSelCompStrc * pCompUnit);
BOOL __fastcall DrawOOGChannelPlayers(struct D2CharSelCompStrc * pA3Q6Data);
void __stdcall AllocTxtEverythingItems();
// 16 internal functions (defined in .cpp)

} // namespace D2Win::Src::D2Comp