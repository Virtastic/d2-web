// See WideArt.h. The positions were measured in the mod's own screens at 1280, 1920 and 2560 wide:
// the panels' frame sits around the 800x600 layout's centre, and everything else runs outward from
// it to the screen's edges.
#include "Source/D2Client/UI/WideArt.h"

#include <initializer_list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/UI/Inv.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/Win32Posix/WideScreen.h"

namespace D2Client::UI::WideArt {

namespace {

enum Piece {
    STONE,
    VERTICAL,
    HORIZONTAL,
    BAR_LEFT,
    BAR_RIGHT,
    BAR_MIDDLE,
    SIDE_LEFT,
    SIDE_RIGHT,
    TOP_LEFT,
    TOP_RIGHT,
    BOTTOM_LEFT,
    BOTTOM_RIGHT,
    CORNER_TOP_LEFT,
    CORNER_TOP_RIGHT,
    CORNER_BOTTOM_LEFT,
    CORNER_BOTTOM_RIGHT,
    PIECES
};

const char * const kNames[PIECES] = {
    "D2MRStoneBack",
    "D2MRFancyVerticalBar",
    "D2MRFancyHorizontalBar",
    "D2MRFancyPanelInvertLeft",
    "D2MRFancyPanelInvertRight",
    "D2MRFancyPanelInvertHorizontalBar",
    "NeoD2MRFancyBorderInterfaceLeft",
    "NeoD2MRFancyBorderInterfaceRight",
    "NeoD2MRFancyBorderTopLeft",
    "NeoD2MRFancyBorderTopRight",
    "NeoD2MRFancyBorderBottomLeft",
    "NeoD2MRFancyBorderBottomRight",
    "NeoD2MRFancyBorderCornerTopLeft",
    "NeoD2MRFancyBorderCornerTopRight",
    "NeoD2MRFancyBorderCornerBottomLeft",
    "NeoD2MRFancyBorderCornerBottomRight",
};

DC6 * s_apArt[PIECES];

DC6 * LoadPiece(const char * szFolder, const char * szName) {
    char szPath[512];
    snprintf(szPath, sizeof(szPath), "%s/%s.dc6", szFolder, szName);
    FILE * pFile = fopen(szPath, "rb");
    if (!pFile) {
        fprintf(stderr, "wide view: no %s\n", szPath);
        return nullptr;
    }
    fseek(pFile, 0, SEEK_END);
    long nSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    // The loader takes this buffer over, and frees it with the client's allocator.
    DC6 * pData = (DC6 *)Fog::Memory::AllocClientMemory(nSize, (char *)__FILE__, __LINE__, 0);
    bool bRead = fread(pData, 1, nSize, pFile) == (size_t)nSize;
    fclose(pFile);
    if (!bRead) {
        Fog::Memory::FreeClientMemory(pData, (char *)__FILE__, __LINE__, 0);
        return nullptr;
    }
    DC6 * pArt = nullptr;
    D2CMP::SRC::CelCmp::FixupPointersAndPrepare(pData, &pArt, (char *)__FILE__, __LINE__, -1, szPath);
    return pArt;
}

// All the pictures or none: a frame with holes is worse than the game's own.
bool Ready() {
    if ((WideScreen_Width() <= 800 && WideScreen_Height() <= 600) || D2gfx::D2GFX::GetResolutionMode() != 2) {
        return false;
    }
    static const bool s_bLoaded = [] {
        const char * szFolder = getenv("D2_WIDE_ART");
        if (!szFolder || !*szFolder) {
            return false;
        }
        for (int i = 0; i < PIECES; i++) {
            s_apArt[i] = LoadPiece(szFolder, kNames[i]);
            if (!s_apArt[i]) {
                return false;
            }
        }
        return true;
    }();
    return s_bLoaded;
}

// One frame with its top left corner at (x, y); DrawImage takes the bottom left.
void Put(Piece ePiece, int nFrame, int x, int y, int nHeight) {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = s_apArt[ePiece];
    sGfxData.nFrameNumber = nFrame;
    D2gfx::D2GFX::DrawImage(&sGfxData, x, y + nHeight, -1, DRAW_SOLID, nullptr);
}

const int kVerticalHeight[3] = { 256, 256, 35 };
const int kHorizontalWidth[3] = { 256, 256, 35 };

} // namespace

void DrawStone(bool bLeft, bool bRight) {
    if (!(bLeft || bRight) || !Ready()) {
        return;
    }
    const int nCentre = ui::ScreenSizeX / 2;
    for (int nColumn = bLeft ? -((nCentre + 255) / 256) : 0; nCentre + 256 * nColumn < (bRight ? ui::ScreenSizeX : nCentre); nColumn++) {
        for (int nRow = 0; 256 * nRow < Inv::ScreenSizeY; nRow++) {
            Put(STONE, (nColumn & 1) + 2 * (nRow & 1), nCentre + 256 * nColumn, 256 * nRow, 256);
        }
    }
}

bool DrawFrame(bool bRight) {
    if (!Ready()) {
        return false;
    }
    const int nCentre = ui::ScreenSizeX / 2;
    const int nTop = Inv::ScreenSizeY / 2 - 301;
    const int nBottom = nTop + 492;

    for (int x : { bRight ? nCentre : nCentre - 400, bRight ? nCentre + 340 : nCentre - 60 }) {
        int nFrame = 2;
        for (int y = nTop - 35; y + kVerticalHeight[nFrame] > 0; y -= 256) {
            Put(VERTICAL, nFrame, x, y, kVerticalHeight[nFrame]);
            nFrame = nFrame == 2 ? 1 : 1 - nFrame;
        }
        for (int y = nBottom + 62, i = 0; y < Inv::ScreenSizeY; y += 256, i++) {
            Put(VERTICAL, i % 2, x, y, 256);
        }
    }

    for (int y : { nTop, nTop + 494 }) {
        if (bRight) {
            for (int x = nCentre + 400, i = 0; x < ui::ScreenSizeX; x += kHorizontalWidth[i], i = (i + 1) % 3) {
                Put(HORIZONTAL, i, x, y, 60);
            }
        } else {
            for (int x = nCentre - 400, i = 2; x > 0; i = (i + 2) % 3) {
                x -= kHorizontalWidth[i];
                Put(HORIZONTAL, i, x, y, 60);
            }
        }
    }

    if (bRight) {
        Put(CORNER_TOP_RIGHT, 0, nCentre, nTop, 60);
        Put(TOP_RIGHT, 0, nCentre + 59, nTop, 60);
        Put(TOP_RIGHT, 1, nCentre + 314, nTop, 60);
        Put(CORNER_BOTTOM_RIGHT, 0, nCentre, nBottom, 62);
        Put(BOTTOM_RIGHT, 0, nCentre + 59, nBottom, 62);
        Put(BOTTOM_RIGHT, 1, nCentre + 314, nBottom, 62);
    } else {
        Put(CORNER_TOP_LEFT, 0, nCentre - 58, nTop, 60);
        Put(TOP_LEFT, 0, nCentre - 342, nTop, 60);
        Put(TOP_LEFT, 1, nCentre - 86, nTop, 60);
        Put(CORNER_BOTTOM_LEFT, 0, nCentre - 59, nBottom, 62);
        Put(BOTTOM_LEFT, 0, nCentre - 343, nBottom, 62);
        Put(BOTTOM_LEFT, 1, nCentre - 87, nBottom, 62);
    }
    for (int i = 0; i < 3; i++) {
        Put(bRight ? SIDE_RIGHT : SIDE_LEFT, i, bRight ? nCentre + 320 : nCentre - 400, nTop + 256 * i, i == 2 ? 42 : 256);
    }
    return true;
}

void DrawBar() {
    if (!Ready()) {
        return;
    }
    // From each orb inward; the console, drawn next, covers what runs under it.
    const int nCentre = ui::ScreenSizeX / 2;
    const int y = Inv::ScreenSizeY - 48;
    Put(BAR_LEFT, 0, 165, y, 47);
    for (int x = 403; x < nCentre - 235; x += 254) {
        Put(BAR_MIDDLE, 0, x, y, 47);
    }
    const int nRight = ui::ScreenSizeX - 403;
    Put(BAR_RIGHT, 0, nRight, y, 47);
    for (int x = nRight; x > nCentre + 235;) {
        x -= 254;
        Put(BAR_MIDDLE, 0, x, y, 47);
    }
}

} // namespace D2Client::UI::WideArt
