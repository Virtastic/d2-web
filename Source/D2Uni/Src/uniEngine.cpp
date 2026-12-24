// uniEngine.cpp - the Bink cutscene player and the drawing primitives.

#include "Source/D2Uni/Src/uniInternal.h"

// The Bink player's state.
static int gnUniBinkDestY;
static int gnUniBinkDestX;
static HBINK ghUniBink;

void __fastcall UniDrawGroundTile(D2TileLibraryEntryStrc * pTile, D2GfxLightExStrc * pLight, int nPosX, int nPosY,
                                  int nWorldX, int nWorldY, BYTE nAlpha, int nScreenPanels, void * pTileData) {
    if (!D2CMP::SRC::SpriteCache::AllocEntry(pTile, 1, 0)) {
        return;
    }

    nPosX -= 0x50;
    switch (nScreenPanels) {
        case 1:
            nPosX -= gnUniBackBufferWidth / 4;
            break;
        case 2:
            nPosX += gnUniBackBufferWidth / 4;
            break;
    }

    gpUniHelpers->nfpDrawGroundTile(pTile, nPosX, nPosY, pLight);
}

BOOL __stdcall UniAreBlendedShadowsEnabled() {
    return gpUniSettings->bBlendedShadows;
}

// The edges are clamped to [0, size], with no inverted-rectangle check (the original game halts on one).
void __fastcall UniDrawSolidRectEx(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE nColor, DRAWMODE eDrawMode) {
    int nTableKind;
    BYTE * pTable = UniGetPaletteTable(eDrawMode, &nTableKind);

    int nLeft = nXStart < 0 ? 0 : nXStart;
    if (nLeft >= gnUniBackBufferWidth) {
        nLeft = gnUniBackBufferWidth;
    }
    int nRight = nXEnd < 0 ? 0 : nXEnd;
    if (nRight >= gnUniBackBufferWidth) {
        nRight = gnUniBackBufferWidth;
    }
    int nTop = nYStart < 0 ? 0 : nYStart;
    if (nTop >= gnUniBackBufferHeight) {
        nTop = gnUniBackBufferHeight;
    }
    int nBottom = nYEnd < 0 ? 0 : nYEnd;
    if (nBottom >= gnUniBackBufferHeight) {
        nBottom = gnUniBackBufferHeight;
    }

    int nRows = nBottom - nTop;
    BYTE * pRow = gpUniBackBuffer + nTop * gnUniBackBufferWidth + nLeft;
    int nWidth = nRight - nLeft;
    switch (nTableKind) {
        case 2: {
            // A 256x256 blend table: row = the pixel already there, column = the colour.
            BYTE * pBlend = pTable + nColor;
            while (nRows--) {
                for (int i = 0; i < nWidth; i++) {
                    pRow[i] = pBlend[pRow[i] * 0x100];
                }
                pRow += gnUniBackBufferWidth;
            }
            break;
        }
        case 1:
            // A 256-entry remap of the pixel already there.
            while (nRows--) {
                for (int i = 0; i < nWidth; i++) {
                    pRow[i] = pTable[pRow[i]];
                }
                pRow += gnUniBackBufferWidth;
            }
            break;
        default:
            while (nRows--) {
                FillMemory(pRow, nWidth, nColor);
                pRow += gnUniBackBufferWidth;
            }
            break;
    }
}

void __fastcall UniDrawSolidRectAlpha(int nXStart, int nYStart, int nXEnd, int nYEnd, DWORD dwColor, BYTE nAlpha) {
    DRAWMODE eDrawMode;
    if (nAlpha >= 0xC0) {
        eDrawMode = 5;
    } else if (nAlpha >= 0x80) {
        eDrawMode = 2;
    } else if (nAlpha >= 0x40) {
        eDrawMode = 1;
    } else if (nAlpha != 0) {
        eDrawMode = 0;
    } else {
        return;
    }

    UniDrawSolidRectEx(nXStart, nYStart, nXEnd, nYEnd, (BYTE)dwColor, eDrawMode);
}

void __fastcall UniDrawLine(int nXStart, int nYStart, int nXEnd, int nYEnd, BYTE dwColor, BYTE nAlpha) {
    int nDX = nXEnd - nXStart;
    int nDY = nYEnd - nYStart;
    int nStepX = 1;
    if (nDX < 0) {
        nDX = -nDX;
        nStepX = -1;
    }
    int nStepY = 1;
    if (nDY < 0) {
        nDY = -nDY;
        nStepY = -1;
    }

    int nX = nXStart;
    int nY = nYStart;
    if (nX >= 0 && nX < gnUniBackBufferWidth && nY >= 0 && nY < gnUniBackBufferHeight) {
        gpUniBackBuffer[nY * gnUniBackBufferWidth + nX] = (BYTE)dwColor;
    }

    int nError = 0;
    if (nDX < nDY) {
        for (int i = nDY; i > 0; i--) {
            nError += nDX;
            nY += nStepY;
            if (nError > nDY) {
                nX += nStepX;
                nError -= nDY;
            }
            if (nX >= 0 && nX < gnUniBackBufferWidth && nY >= 0 && nY < gnUniBackBufferHeight) {
                gpUniBackBuffer[nY * gnUniBackBufferWidth + nX] = (BYTE)dwColor;
            }
        }
    } else {
        for (int i = nDX; i > 0; i--) {
            nError += nDY;
            nX += nStepX;
            if (nError > nDX) {
                nY += nStepY;
                nError -= nDX;
            }
            if (nX >= 0 && nX < gnUniBackBufferWidth && nY >= 0 && nY < gnUniBackBufferHeight) {
                gpUniBackBuffer[nY * gnUniBackBufferWidth + nX] = (BYTE)dwColor;
            }
        }
    }
}

// Advances a 16.16 fixed-point accumulator; returns the whole steps taken and keeps the fraction.
static inline int UniStepFixed(int & nAccumulator, int nDelta) {
    nAccumulator += nDelta;
    if (nAccumulator > 0xFFFF || nAccumulator < -0xFFFF) {
        int nWhole = nAccumulator / 0x10000; // rounds toward zero, as the srawi/addze pair does
        nAccumulator -= nWhole * 0x10000;
        return nWhole;
    }
    return 0;
}

// Points outside the buffer are skipped until the line enters it; once inside, it stops at the first point
// that leaves.
static void sUniDrawRectLine(const POINT * pFrom, const POINT * pTo, BYTE nColor) {
    int nX = pFrom->x;
    int nY = pFrom->y;
    int nDX = pTo->x - nX;
    int nDY = pTo->y - nY;
    if (nDX == 0 && nDY == 0) {
        return;
    }

    int nLength = 0;
    while (nLength * nLength < nDX * nDX + nDY * nDY) {
        nLength++;
    }

    int nStepX = (nDX << 16) / nLength;
    int nStepY = (nDY << 16) / nLength;
    int nFracX = 0;
    int nFracY = 0;
    int nStep = 0;
    for (;;) {
        if (nY >= 0 && nY < gnUniBackBufferHeight && nX >= 0 && nX < gnUniBackBufferWidth) {
            BYTE * pPixel = gpUniBackBuffer + nY * gnUniBackBufferWidth + nX;
            *pPixel = nColor;
            for (;;) {
                if (++nStep >= nLength) {
                    return;
                }
                int nMoveX = UniStepFixed(nFracX, nStepX);
                nX += nMoveX;
                pPixel += nMoveX;
                if (nX < 0 || nX >= gnUniBackBufferWidth) {
                    return;
                }
                int nMoveY = UniStepFixed(nFracY, nStepY);
                nY += nMoveY;
                pPixel += nMoveY * gnUniBackBufferWidth;
                if (nY < 0 || nY >= gnUniBackBufferHeight) {
                    return;
                }
                *pPixel = nColor;
            }
        }

        nX += UniStepFixed(nFracX, nStepX);
        nY += UniStepFixed(nFracY, nStepY);
        if (nStep >= nLength) {
            return;
        }
        nStep++;
    }
}

void __fastcall UniDrawRect(RECT * pRect, BYTE nColor) {
    int nWidth = pRect->right - pRect->left;
    int nHeight = pRect->bottom - pRect->top;
    if (nWidth == 0 || nHeight == 0) {
        return;
    }

    int nMidX = pRect->left + (int)((unsigned)nWidth >> 1);
    int nMidY = pRect->top + (int)((unsigned)nHeight >> 1);
    POINT tTop = {nMidX, pRect->top};
    POINT tRight = {pRect->right, nMidY};
    POINT tBottom = {nMidX, pRect->bottom};
    POINT tLeft = {pRect->left, nMidY};
    sUniDrawRectLine(&tTop, &tRight, nColor);
    sUniDrawRectLine(&tRight, &tBottom, nColor);
    sUniDrawRectLine(&tBottom, &tLeft, nColor);
    sUniDrawRectLine(&tLeft, &tTop, nColor);
}

void __fastcall UniDrawRectEx(RECT * pRect, BYTE nColor) {
    if (pRect->right == pRect->left || pRect->bottom == pRect->top) {
        return;
    }

    POINT tTopLeft = {pRect->left, pRect->top};
    POINT tTopRight = {pRect->right, pRect->top};
    POINT tBottomRight = {pRect->right, pRect->bottom};
    POINT tBottomLeft = {pRect->left, pRect->bottom};
    sUniDrawRectLine(&tTopLeft, &tTopRight, nColor);
    sUniDrawRectLine(&tTopRight, &tBottomRight, nColor);
    sUniDrawRectLine(&tBottomRight, &tBottomLeft, nColor);
    sUniDrawRectLine(&tBottomLeft, &tTopLeft, nColor);
}

void __fastcall UniDrawSolidRect(RECT * pRect, BYTE nColor) {
    if (pRect->right < 0 || pRect->left > gnUniBackBufferWidth || pRect->bottom < 0 ||
        pRect->top > gnUniBackBufferHeight) {
        return;
    }

    if (pRect->left < 0) {
        pRect->left = 0;
    }
    if (pRect->right > gnUniBackBufferWidth) {
        pRect->right = gnUniBackBufferWidth;
    }
    if (pRect->top < 0) {
        pRect->top = 0;
    }
    if (pRect->bottom > gnUniBackBufferHeight) {
        pRect->bottom = gnUniBackBufferHeight;
    }

    int nWidth = pRect->right - pRect->left;
    int nRows = pRect->bottom - pRect->top;
    if (nWidth == 0 || nRows == 0) {
        return;
    }

    BYTE * pRow = gpUniBackBuffer + pRect->top * gnUniBackBufferWidth + pRect->left;
    while (nRows--) {
        for (int i = 0; i < nWidth; i++) {
            pRow[i] = nColor;
        }
        pRow += gnUniBackBufferWidth;
    }
}

void __fastcall UniDrawSolidSquare(POINT * pCenter, BYTE nSize, BYTE nColor) {
    if (nSize == 0) {
        return;
    }

    int nHalf = (BYTE)(nSize - 1);
    RECT tRect;
    SetRect(&tRect, pCenter->x - nHalf, pCenter->y - nHalf, pCenter->x + nHalf + 1, pCenter->y + nHalf + 1);
    UniDrawSolidRect(&tRect, nColor);
}

// Clears the back buffer, or all of it but the control panel.
void __fastcall UniClearScreen(BOOL bPartial) {
    if (!bPartial) {
        ZeroMemory(gpUniBackBuffer, gnUniBackBufferWidth * gnUniBackBufferHeight);
    } else {
        ZeroMemory(gpUniBackBuffer, gnUniBackBufferWidth * (gnUniBackBufferHeight - 0x2F));
    }
}

// Called with UniSpriteSetResolution when a back end activates its surface.
void UniEngineSetResolution() {
}

// Called after every back end clears its surface state .
void UniEngineReset() {
}

void __fastcall UniDrawString(int nPosX, int nPosY, char * szFormat, va_list va) {
    char szBuffer[512];
    Unicode wszBuffer[512];
    vsprintf(szBuffer, szFormat, va);
    Unicode::toUnicode(wszBuffer, szBuffer, 512);
    int nOldFont = D2Win_SetTextFont(13);
    D2Win_DrawText(wszBuffer, nPosX, nPosY + 12, 0, 0);
    D2Win_SetTextFont(nOldFont);
}

void __fastcall UniDrawLight(DWORD * pLight, DWORD * pPlayerLight, int nPosX, int nPosY) {
}

// The last frame ends the movie.
void UniBinkRenderFrame(BYTE * pDest, int nDestPitch, uint32_t dwSurfaceType) {
    BinkDoFrame(ghUniBink);
    BinkCopyToBuffer(ghUniBink, pDest, nDestPitch, ghUniBink->Height, gnUniBinkDestX, gnUniBinkDestY, dwSurfaceType);

    int16_t nTop = (int16_t)((gnUniScreenHeight - (int)ghUniBink->Height) >> 1);
    int16_t nLeft = (int16_t)((gnUniScreenWidth - (int)ghUniBink->Width) >> 1);
    // The 64-bit Bink keeps no dirty rectangles (uniPosix.h): the whole frame is presented.
    Rect tDirty;
    tDirty.top = nTop;
    tDirty.left = nLeft;
    tDirty.bottom = (int16_t)(nTop + (int)ghUniBink->Height);
    tDirty.right = (int16_t)(nLeft + (int)ghUniBink->Width);

    if (tDirty.left < tDirty.right && tDirty.top < tDirty.bottom) {
        UniBinkBlit(&tDirty);
    }

    if (ghUniBink->FrameNum == ghUniBink->Frames) {
        gbUniCutsceneQuit = 1;
    } else {
        BinkNextFrame(ghUniBink);
    }
}

// As on Windows, a quit request lets 500 ms of frames play out first.
void UniPlayBinkFile(char * szFile, int nResolution, BYTE * pDest, int nDestPitch, uint32_t dwSurfaceType,
                     fnBinkFrameCallback pfnFrame) {
    HANDLE hFile;

    gbUniCutsceneQuit = 0;
    if (ghUniBink) {
        return;
    }

    // Win32Posix's DirectSound.
    BinkSetSoundSystem(BinkOpenDirectSound, 0);
    uint32_t dwOpenMode = Fog::GetUseDirectCommand() ? 5 : 4;
    Storm::Source::SFile::SFileOpenFileEx(nullptr, szFile, dwOpenMode, (void**)&hFile);  // a direct open: a Win32 file HANDLE
    if (!hFile) {
        LogPrintf("UniPlayBinkFile: *** Couldn't load Bink movie \"%s\".", szFile);
    } else {
        uint32_t dwOpenFlags = BINKFILEHANDLE;
        switch (nResolution) {
            case 1:
                dwOpenFlags = 0x30800000;
                break;
            case 2:
                dwOpenFlags = 0x10800000;
                break;
            case 3:
                dwOpenFlags = 0x40800000;
                break;
        }

        // BinkOpen takes the Storm file HANDLE, as on Windows.
        ghUniBink = (HBINK)BinkOpen(hFile, dwOpenFlags);
        if (!ghUniBink) {
            LogPrintf("UniPlayBinkFile: *** Bink can't load \"%s\".", szFile);
        } else {
            LogPrintf("UniPlayBinkFile: Playing Bink movie \"%s\".", szFile);
            gnUniBinkDestX = (gnUniScreenWidth - (int)ghUniBink->Width) >> 1;
            if (gnUniBinkDestX & 3) {
                gnUniBinkDestX = (gnUniBinkDestX | 3) + 1;
            }
            gnUniBinkDestY = (gnUniScreenHeight - (int)ghUniBink->Height) >> 1;

            DWORD dwStart = GetTickCount();
            while (!gbUniCutsceneQuit || GetTickCount() < dwStart + 500) {
                if (pfnFrame) {
                    pfnFrame();
                }
                if (Win32Posix_QuitPending()) {
                    break;
                }
                if (SdlInputPending()) {
                    gbUniCutsceneQuit = 1;
                } else if (!BinkWait(ghUniBink)) {
                    UniBinkRenderFrame(pDest, nDestPitch, dwSurfaceType);
                }
            }
        }
    }

    if (ghUniBink) {
        BinkClose(ghUniBink);
        ghUniBink = nullptr;
    }
    if (hFile) {
        CloseHandle(hFile);
    }
}

