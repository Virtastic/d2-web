// uniSprite.cpp - the sprite and wall-tile slots: visibility tests, palette-table choice, then
// D2CMP's cel blitters or D2gfx's tile renderers into the 8-bit back buffer.

#include "Source/D2Uni/Src/uniInternal.h"
#include "Source/Win32Posix/WideScreen.h"

using namespace D2CMP::SRC;

// The horizontal clip every sprite blit uses, set by UniSpriteSetResolution.
static int gnUniSpriteClipRight;
static int gnUniSpriteClipLeft;

// Which kind of table UniGetPaletteTable returns for draw modes 0-6: 2 = a 256x256 blend table, 1 = a
// 256-entry remap, 0 = none.
static const int gaUniPaletteTableKinds[7] = {2, 2, 2, 1, 1, 0, 1};

static inline DC6Block * UniGetCel(D2GfxDataStrc * pData) {
    return pData->pDC6Block;
}

static inline BYTE * UniPaletteTableForMode(int nDrawMode) {
    switch (nDrawMode) {
        case 0:
            return gapUniPaletteTables[2];
        case 1:
            return gapUniPaletteTables[1];
        case 2:
            return gapUniPaletteTables[0];
        case 3:
            return gapUniPaletteTables[0x41];
        case 4:
            return gapUniPaletteTables[0x42];
        case 6:
            return gapUniPaletteTables[0x43];
    }
    return nullptr;
}

BOOL __fastcall UniDrawShadowTile(D2TileLibraryEntryStrc * pTile, int nPosX, int nPosY, int nUnused, int nScreenPanels) {
    BOOL bDrawn = 0;
    if (!SpriteCache::AllocEntry(pTile, 1, 0)) {
        return 0;
    }

    int nClipBottom = gnUniBackBufferHeight;
    int nClipLeft = -0x20;
    int nClipRight = gnUniBackBufferWidth;
    if (nScreenPanels == 1) {
        nClipRight -= 0x140;
    } else if (nScreenPanels == 2) {
        nClipLeft = 0x120;
    }

    for (int i = 0; i < pTile->nSubTiles; i++) {
        D2GroundSubTileStrc * pSubTile = &pTile->pSubTiles[i];
        int nX = nPosX + pSubTile->nOffsetX;
        int nY = nPosY + pSubTile->nOffsetY;
        if (nX >= nClipLeft && nX < nClipRight && nY > -0x21 && nY < nClipBottom + 0x20) {
            bDrawn = 1;
            if (!UniAreBlendedShadowsEnabled()) {
                gpUniHelpers->nfpDrawVisTile(pSubTile->pPixelData, nX, nY);
            } else {
                gpUniHelpers->nfpDrawBlendedVisTile(pSubTile->pPixelData, nX, nY, 0xC0);
            }
        }
    }
    return bDrawn;
}

BOOL __fastcall UniDrawTransWallTile(D2TileLibraryEntryStrc * pTile, int nPosX, int nPosY, D2GfxLightStrc * pLight,
                                     int nScreenPanels, BYTE nAlpha) {
    BOOL bDrawn = 0;
    int32_t aCornerLight[4];
    if (!SpriteCache::AllocEntry(pTile, 1, 0)) {
        return 0;
    }

    int nClipBottom = gnUniBackBufferHeight;
    int nClipLeft = -0x20;
    int nClipRight = gnUniBackBufferWidth;
    if (nScreenPanels == 1) {
        nClipRight -= 0x140;
    } else if (nScreenPanels == 2) {
        nClipLeft = 0x120;
    }

    const DWORD * pColumnLight = (const DWORD *)pLight;
    for (int i = 0; i < pTile->nSubTiles; i++) {
        D2GroundSubTileStrc * pSubTile = &pTile->pSubTiles[i];
        int nX = nPosX + pSubTile->nOffsetX;
        int nY = nPosY + pSubTile->nOffsetY;
        if (nX >= nClipLeft && nX < nClipRight && nY > -0x21 && nY < nClipBottom + 0x20) {
            const DWORD * pEntry = &pColumnLight[pSubTile->nOffsetX >> 5];
            bDrawn = 1;
            aCornerLight[0] = pEntry[0] & 0xFF;
            aCornerLight[1] = pEntry[1] & 0xFF;
            aCornerLight[2] = aCornerLight[1];
            aCornerLight[3] = aCornerLight[0];
            gpUniHelpers->nfpDrawRoofTile(pSubTile->pPixelData, nX, nY, aCornerLight, nAlpha);
        }
    }
    return bDrawn;
}

BOOL __fastcall UniDrawWallTile(D2TileLibraryEntryStrc * pTile, int nPosX, int nPosY, D2GfxLightStrc * pLight,
                                int nScreenPanels) {
    BOOL bDrawn = 0;
    int32_t aCornerLight[4];
    if (!SpriteCache::AllocEntry(pTile, 1, 0)) {
        return 0;
    }

    int nClipLeft = -0x20;
    int nClipRight = gnUniBackBufferWidth;
    int nClipBottom = gnUniBackBufferHeight;
    if (nScreenPanels == 2) {
        nClipLeft = nClipRight / 2 - 0x20;
    } else if (nScreenPanels == 1) {
        nClipRight -= nClipRight / 2;
    }

    const DWORD * pColumnLight = (const DWORD *)pLight;
    for (int i = 0; i < pTile->nSubTiles; i++) {
        D2GroundSubTileStrc * pSubTile = &pTile->pSubTiles[i];
        int nX = nPosX + pSubTile->nOffsetX;
        int nY = nPosY + pSubTile->nOffsetY;
        if (nX >= nClipLeft && nX < nClipRight && nY > -0x21 && nY < nClipBottom + 0x20) {
            const DWORD * pEntry = &pColumnLight[pSubTile->nOffsetX >> 5];
            bDrawn = 1;
            aCornerLight[0] = pEntry[0] & 0xFF;
            aCornerLight[1] = pEntry[1] & 0xFF;
            aCornerLight[2] = aCornerLight[1];
            aCornerLight[3] = aCornerLight[0];
            gpUniHelpers->nfpDrawWallTile(pSubTile->pPixelData, nX, nY, aCornerLight);
        }
    }
    return bDrawn;
}

BYTE * UniGetPaletteTable(int nDrawMode, int * pnTableKind) {
    *pnTableKind = gaUniPaletteTableKinds[nDrawMode];
    switch (nDrawMode) {
        case 0:
            return gapUniPaletteTables[2];
        case 1:
            return gapUniPaletteTables[1];
        case 2:
            return gapUniPaletteTables[0];
        case 3:
            return gapUniPaletteTables[0x41];
        case 4:
            return gapUniPaletteTables[0x42];
        case 6:
            return gapUniPaletteTables[0x43];
    }
    return nullptr;
}

void UniSpriteSetResolution(BOOL bLarge) {
    if (!bLarge) {
        gnUniSpriteClipLeft = 0;
        gnUniSpriteClipRight = 0x280;
        return;
    }
    gnUniSpriteClipLeft = 0;
    gnUniSpriteClipRight = bLarge == 2 ? WideScreen_Width() : 800;
}

// The part of the image inside the crop: left, right, and the rows cut below and above. 1: nothing of it.
static BOOL sUniClipImage(DC6Block * pCel, int nPosX, int nPosY, const int * pCrop, int * pClip) {
    int nWidth = CelCmp::GetDC6Width(pCel);
    int nHeight = CelCmp::GetDC6Height(pCel);
    int nLeft = pCrop[0] < 0 ? 0 : pCrop[0];
    int nRight = pCrop[1] < gnUniBackBufferWidth ? pCrop[1] : gnUniBackBufferWidth;
    if (nRight < nLeft) {
        return 1;
    }

    int nX = nPosX + CelCmp::GetDC6OffsetX(pCel);
    if (!(nX < nRight && nLeft <= nX + nWidth)) {
        return 1;
    }

    int nTop = pCrop[2] < 0 ? 0 : pCrop[2];
    int nBottom = pCrop[3] < gnUniBackBufferHeight ? pCrop[3] : gnUniBackBufferHeight;
    if (nBottom < nTop) {
        return 1;
    }

    int nY = nPosY + CelCmp::GetDC6OffsetY(pCel);
    if (nY < nTop || nBottom < nY - nHeight) {
        return 1;
    }

    pClip[0] = nLeft;
    pClip[1] = nRight;
    pClip[2] = nY > nBottom ? nY - nBottom - 1 : 0;
    if (nY - nHeight < nTop) {
        pClip[3] = nY - nTop - pClip[2] + 1;
    } else {
        pClip[3] = nHeight - pClip[2];
    }
    return 0;
}

// The on-screen test the image slots share. The vertical one adds half of the cel's y offset, where sUniClipImage adds it whole.
static inline BOOL UniIsCelOffScreen(DC6Block * pCel, int nPosX, int nPosY) {
    int nWidth = CelCmp::GetDC6Width(pCel);
    int nHeight = CelCmp::GetDC6Height(pCel);
    int nX = nPosX + CelCmp::GetDC6OffsetX(pCel);
    if (!(nX < gnUniBackBufferWidth && nX + nWidth >= 0)) {
        return 1;
    }
    int nY = nPosY + (CelCmp::GetDC6OffsetY(pCel) >> 1);
    return nY < 0 || nY - nHeight >= gnUniBackBufferHeight;
}

void __fastcall UniDrawPerspectiveImage(D2GfxDataStrc * pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode,
                                        int nScreenMode, BYTE * pPalette) {
    if (!SpriteCache::GetOrLoadSprite(pData, 0, 1)) {
        return;
    }
    if (UniIsCelOffScreen(UniGetCel(pData), nPosX, nPosY)) {
        return;
    }

    BYTE * pTable = (unsigned)nDrawMode <= 6 ? UniPaletteTableForMode(nDrawMode) : nullptr;
    BYTE * pBlend = nullptr;
    if ((dwGamma & 0xFF) != 0xFF) {
        pBlend = gapUniPaletteTables[((int)(dwGamma & 0xFF) >> 3) + 3];
    }
    if (nDrawMode == 7) {
        pBlend = gapUniPaletteTables[0x46];
    }
    CelCmp::DrawCelFrame(pData, nPosX, nPosY, gnUniSpriteClipLeft, gnUniSpriteClipRight, gpUniBackBuffer,
                                gnUniBackBufferHeight, gnUniBackBufferWidth, pBlend, pTable, pPalette);
}

BOOL __fastcall UniDrawImage(D2GfxDataStrc * pData, int nPosX, int nPosY, DWORD dwGamma, int nDrawMode, BYTE * pPalette) {
    if (!SpriteCache::GetOrLoadSprite(pData, 0, 1)) {
        return 0;
    }
    if (UniIsCelOffScreen(UniGetCel(pData), nPosX, nPosY)) {
        return 0;
    }

    BYTE * pTable = (unsigned)nDrawMode <= 6 ? UniPaletteTableForMode(nDrawMode) : nullptr;
    BYTE * pBlend = nullptr;
    if ((dwGamma & 0xFF) != 0xFF) {
        pBlend = gapUniPaletteTables[((int)(dwGamma & 0xFF) >> 3) + 3];
    }
    if (nDrawMode == 7) {
        pBlend = gapUniPaletteTables[0x46];
    }
    CelCmp::DrawCelFrame(pData, nPosX, nPosY, gnUniSpriteClipLeft, gnUniSpriteClipRight, gpUniBackBuffer,
                                gnUniBackBufferHeight, gnUniBackBufferWidth, pBlend, pTable, pPalette);
    return 1;
}

void __fastcall UniDrawShiftedImage(D2GfxDataStrc * pData, int nPosX, int nPosY, DWORD dwGamma, DRAWMODE eDrawMode,
                                    GLOBALPALLETE nGlobalPaletteShift) {
    int nDrawMode = (int)eDrawMode;
    if (!SpriteCache::GetOrLoadSprite(pData, 0, 1)) {
        return;
    }
    if (UniIsCelOffScreen(UniGetCel(pData), nPosX, nPosY)) {
        return;
    }

    BYTE * pTable = (unsigned)nDrawMode <= 6 ? UniPaletteTableForMode(nDrawMode) : nullptr;
    BYTE * pBlend = nullptr;
    BYTE * pShift = nullptr;
    if ((dwGamma & 0xFF) != 0xFF) {
        pBlend = gapUniPaletteTables[((int)(dwGamma & 0xFF) >> 3) + 3];
    }
    if (nDrawMode == 7) {
        pBlend = gapUniPaletteTables[0x46];
    }
    if (nGlobalPaletteShift) {
        pShift = gapUniPaletteTables[nGlobalPaletteShift + 0x34];
    }
    CelCmp::DrawCelFrame(pData, nPosX, nPosY, gnUniSpriteClipLeft, gnUniSpriteClipRight, gpUniBackBuffer,
                                gnUniBackBufferHeight, gnUniBackBufferWidth, pBlend, pTable, pShift);
}

void __fastcall UniDrawVerticalCropImage(D2GfxDataStrc * pData, int nPosX, int nPosY, int nSkipLines, int nDrawLines,
                                         int nDrawMode) {
    if (!SpriteCache::GetOrLoadSprite(pData, 0, 1)) {
        return;
    }
    if (UniIsCelOffScreen(UniGetCel(pData), nPosX, nPosY)) {
        return;
    }

    BYTE * pTable = (unsigned)nDrawMode <= 6 ? UniPaletteTableForMode(nDrawMode) : nullptr;
    CelCmp::DrawCelFrameFromGfxData(pData, nPosX, nPosY, gnUniSpriteClipLeft, gnUniSpriteClipRight,
                                           gpUniBackBuffer, gnUniBackBufferHeight, gnUniBackBufferWidth, 0, pTable,
                                           nSkipLines, nDrawLines, 0);
}

void __fastcall UniDrawClippedImage(D2GfxDataStrc * pData, int nPosX, int nPosY, void * pCropRect, int nDrawMode) {
    int aClip[4];
    if (!SpriteCache::GetOrLoadSprite(pData, 0, 1)) {
        return;
    }
    if (sUniClipImage(UniGetCel(pData), nPosX, nPosY, (const int *)pCropRect, aClip)) {
        return;
    }

    BYTE * pTable = (unsigned)nDrawMode <= 6 ? UniPaletteTableForMode(nDrawMode) : nullptr;
    CelCmp::DrawCelFrameFromGfxData(pData, nPosX, nPosY, aClip[0], aClip[1], gpUniBackBuffer,
                                           gnUniBackBufferHeight, gnUniBackBufferWidth, 0, pTable, aClip[2], aClip[3],
                                           0);
}

void __fastcall UniDrawShadow(D2GfxDataStrc * pData, int nPosX, int nPosY) {
    if (!SpriteCache::GetOrLoadSprite(pData, 0, 1)) {
        return;
    }

    DC6Block * pCel = UniGetCel(pData);
    int nWidth = CelCmp::GetDC6Width(pCel);
    int nHeight = CelCmp::GetDC6Height(pCel);
    int nX = nPosX - nHeight + CelCmp::GetDC6OffsetX(pCel);
    if (!(nX < gnUniBackBufferWidth && nX + nWidth + nHeight >= 0)) {
        return;
    }
    int nY = nPosY + (CelCmp::GetDC6OffsetY(pCel) >> 1);
    if (nY < 0 || nY - (nHeight >> 1) >= gnUniBackBufferHeight) {
        return;
    }

    BYTE * pBlend = nullptr;
    if (UniAreBlendedShadowsEnabled()) {
        pBlend = gapUniPaletteTables[0];
    }
    CelCmp::DrawCelFrameCentered(pData, nPosX, nPosY, gnUniSpriteClipLeft, gnUniSpriteClipRight, gpUniBackBuffer,
                                        gnUniBackBufferHeight, gnUniBackBufferWidth, pBlend, 0);
}

void __fastcall UniDrawImageFast(D2GfxDataStrc * pData, int nPosX, int nPosY, BYTE nPaletteIndex) {
}

void __fastcall UniDebugFillBackBuffer(int nPosX, int nPosY) {
    UniFatal("UniLens");
}

