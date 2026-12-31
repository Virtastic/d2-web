// The game's lights for the page's "fires" (web/lights.mjs): read from the light map's list, never
// changed. Apart from wgTable.cpp, whose D2Uni headers and the game's cannot be had together.
#if defined(__EMSCRIPTEN__)

#include <math.h>
#include <stdlib.h>

#include <vector>

#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/D2LightMapStrc.h"
#include "Source/D2Client/Draw/dLightMap.h"
#include "Source/D2Client/Game/View.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Common/Units/Units.twin.inline.h"
#include "Source/D2WebGpu/Src/wgPerspective.h"
#include "Source/D2WebGpu/Src/wgStream.h"

namespace D2WebGpu {

// Each light where it stands on this picture and how far it reaches there. The player's own light
// radius is left out: it is the game's sight.
void SendGameLights(bool bPerspective, int nWidth, int nHeight) {
    namespace GameView = D2Client::GAME::View;
    D2GameViewStrc* pView = D2Client::GAME::Game::D2GameView;
    D2UnitStrc* pPlayer = D2Client::UNIT::Player::UnitGetControlUnit();
    if (!FullColour() || !pView || !pPlayer) {
        return;
    }
    const uint32_t nPlayer = D2Common::Units::GetGUIDInline(pPlayer);
    int nLeft, nTop, nRight, nBottom, nCenterX, nCenterY;
    GameView::GetViewRect(pView, &nLeft, &nTop, &nRight, &nBottom);
    GameView::GetCenterXY(pView, &nCenterX, &nCenterY);

    // The light there is where no light stands: the room's own, by day the sky's.
    uint32_t nAmbient = 0;
    char nRed, nGreen, nBlue;
    if (D2RoomStrc* pRoom = D2Common::Units::UnitGetRoom(pPlayer)) {
        D2Client::Draw::LightMap::RoomGetAmbientLightColor(pRoom, &nAmbient, &nRed, &nGreen, &nBlue, 1);
    }

    std::vector<uint32_t> aWords = {0, nAmbient};
    for (const D2LightMapStrc* p = D2Client::Draw::LightMap::FirstLight(); p && aWords[0] < 256; p = p->pPrev) {
        if (p->nRadiusX <= 0 || (p->eUnitType == UNIT_PLAYER && p->nUnitGUID == nPlayer &&
                                 p->nRed == p->nGreen && p->nGreen == p->nBlue)) {
            continue;
        }
        // The list has a place in eighths of a square; a position is in 65536ths.
        const int nX = (p->nGridX - 4) << 13, nY = (p->nGridY - 4) << 13;
        const double fRadius = p->nRadiusX / 8.0 * 65536.0;
        double fX, fY, fAcross, fDown;
        if (bPerspective) {
            // A circle on the ground: how far its sides are from its middle on the tilted ground.
            const int nSide = (int)(fRadius * 0.70710678);
            int x, y, x1, y1, x2, y2;
            Persp::SetView(nWidth, nHeight);
            Persp::Project(nX, nY, 0, &x, &y);
            Persp::Project(nX + nSide, nY - nSide, 0, &x1, &y1);
            Persp::Project(nX + nSide, nY + nSide, 0, &x2, &y2);
            fX = x;
            fY = y;
            fAcross = abs(x1 - x);
            fDown = abs(y2 - y);
        } else {
            // A square is 32 pixels wide and 16 high.
            fX = nLeft - nCenterX + (nX - nY) * (16.0 / 65536.0);
            fY = nTop - nCenterY + (nX + nY) * (8.0 / 65536.0);
            fAcross = fRadius * (16.0 * 1.41421356 / 65536.0);
            fDown = fAcross / 2;
        }
        // Nothing of it on the picture.
        if (fX + fAcross < 0 || fX - fAcross > nWidth || fY + fDown < 0 || fY - fDown > nHeight ||
            fAcross < 1 || fDown < 1) {
            continue;
        }
        const uint32_t aLight[7] = {(uint32_t)(int32_t)(fX * 8), (uint32_t)(int32_t)(fY * 8),
                                    (uint32_t)(fAcross * 8), (uint32_t)(fDown * 8),
                                    p->nRed | (uint32_t)p->nGreen << 8 | (uint32_t)p->nBlue << 16 |
                                        (uint32_t)p->eUnitType << 24,
                                    // What it is, to tell it in the next picture.
                                    p->eUnitType == UNIT_COUNT ? (uint32_t)(p->nGridX * 4096 + p->nGridY)
                                                               : (uint32_t)p->nUnitGUID,
                                    p->nGamma};
        aWords.insert(aWords.end(), aLight, aLight + 7);
        aWords[0]++;
    }
    SendLights(aWords.data(), (uint32_t)aWords.size());
}

}  // namespace D2WebGpu

#endif
