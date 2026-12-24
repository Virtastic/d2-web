#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2UnitStrc;

namespace D2Common::DATATBLS::OverlayTbls {

int32_t __stdcall Get1ofN(int32_t nOverlayId);
uint32_t __stdcall GetComponentsData(struct D2UnitStrc * pUnit, uint32_t nIndex);
uint32_t __stdcall MonsterGetComponentOverlay(struct D2UnitStrc * pUnit, uint32_t nComponentIdx, uint32_t nVariantIdx);
uint32_t __stdcall GetMonsterComponentOverlay(int32_t nMonStatId, uint32_t nComponentIdx, uint32_t nVariantIdx);
// Compiles Overlay.txt into the in-memory overlay table
// during data-table init. Declares the column schema (overlay name, filename, version, Frames, PreDraw, 1ofN,
// Dir, animrate, Beta, X/Yoffset, height/range/light fields, Trans, RGB color, NumDirections, LocalBlood)
// with field types and struct offsets, creates the overlay TxtLink lookup (CreateTxtLinkStrc) into
// sgtDataTable.pTxtOverlayLink, then calls DataTbls::CompileTxt (record size 0x84) storing the result in
// sgtDataTable.pTxtOverlay / nTxtOverlaySize. Allocates from pMemory.
void __fastcall AllocTxtOverlay(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeOverlayTables();
int32_t __stdcall GetFrames(int32_t nOverlayId);
uint32_t __stdcall GetPreDraw(int32_t nOverlayId);
int32_t __stdcall GetXOffset(int32_t nOverlayId);
int32_t __stdcall GetYOffset(int32_t nOverlayId);
uint32_t __stdcall GetTrans(int32_t nOverlayId);
uint32_t __stdcall GetLightRadiusAndRGB(int32_t nOverlayId, int * pnInitRadius, int * pnRadius, char * pbyRed, char * pbyGreen, char * pbyBlue);
uint32_t __stdcall GetDir(int32_t nOverlayId);
int __fastcall GetMonStats2Component(int nMonStatsId, int nIndex);

} // namespace D2Common::DATATBLS::OverlayTbls