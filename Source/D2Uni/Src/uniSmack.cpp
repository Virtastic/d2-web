// uniSmack.cpp - Smacker movies and the 468x60 PCX banners (D2Multi's ad slot) for every D2Uni
// back end: decode into a private 8-bit buffer, remap the movie palette onto the game palette,
// copy into the back buffer.

#include "Source/D2Uni/Src/uniInternal.h"
#include "Source/D2Multi/D2Multi.h"

BOOL gbUniSmackPaletteReady;
BYTE gabUniSmackRemap[256];

static BYTE * gpUniSmackBuffer;  // the decoded frame or banner

// The banner the 'p' mode expects: 468x60, 8 bits.
enum {
    UNISMACK_BANNER_WIDTH = 468,
    UNISMACK_BANNER_HEIGHT = 60,
};

// Nearest game-palette index for one RGB colour, by the luminance-weighted distance 77*dR^2 + 151*dG^2 +
// 28*dB^2 against the 8-bit top halves of the colour table.
static BYTE UniSmackNearestColor(const BYTE * pRGB) {
    const ColorSpec * pTable = (*ghUniColorTable)->ctTable;
    int nBest = 0x7FFFFFFF;
    BYTE nBestIndex = 0;
    for (int i = 0; i < 256; i++) {
        int nDR = (pTable[i].rgb.red >> 8) - pRGB[0];
        int nDG = (pTable[i].rgb.green >> 8) - pRGB[1];
        int nDB = (pTable[i].rgb.blue >> 8) - pRGB[2];
        int nDistance = nDR * nDR * 77 + nDG * nDG * 151 + nDB * nDB * 28;
        if (nDistance < nBest) {
            nBest = nDistance;
            nBestIndex = (BYTE)i;
        }
    }
    return nBestIndex;
}

// On any failure the context is closed again.
void __fastcall UniDecodeSmacker(char * szFile, D2SmackerContextStrc * pContext, int nMode) {
    BYTE abPalette[1024];
    void * pFileData;
    DWORD dwFileSize;
    uint32_t nWidth;
    uint32_t nHeight;
    uint32_t nBpp;

    pContext->eMode = (char)nMode;
    if (nMode == 's') {
        if (pContext->hSmack) {
            return;
        }
        {
            // SmackOpen takes the path, as on Windows.
            pContext->hSmack = SmackOpen(szFile, SMACKTRACKS, 0xFFFFFFFF);
            Smack * pSmack = (Smack *)pContext->hSmack;
            if (pSmack) {
                gpUniSmackBuffer = (BYTE *)Fog::Memory::AllocClientMemory(pSmack->Width * pSmack->Height,
                                                                          (char *)"uniSmack.cpp", 95, 0);
                ZeroMemory(gpUniSmackBuffer, pSmack->Width * pSmack->Height);
                SmackToBuffer(pContext->hSmack, 0, 0, pSmack->Width, pSmack->Height, gpUniSmackBuffer, 0);
                gbUniSmackPaletteReady = 0;
                return;
            }
        }
    } else if (nMode == 'p') {
        gpUniSmackBuffer = (BYTE *)Fog::Memory::AllocClientMemory(UNISMACK_BANNER_WIDTH * UNISMACK_BANNER_HEIGHT,
                                                                  (char *)"uniSmack.cpp", 112, 0);
        ZeroMemory(gpUniSmackBuffer, UNISMACK_BANNER_WIDTH * UNISMACK_BANNER_HEIGHT);
        pFileData = nullptr;
        dwFileSize = 0;
        if (Storm::Source::SFile::SFileLoadFileEx(nullptr, szFile, &pFileData, &dwFileSize, 0, 3, nullptr) &&
            pFileData) {
            int bDecoded = Storm::Source::SBMP::SBmpDecodeImage(2, pFileData, dwFileSize, abPalette, gpUniSmackBuffer,
                                                                UNISMACK_BANNER_WIDTH * UNISMACK_BANNER_HEIGHT,
                                                                &nWidth, &nHeight, &nBpp);
            Storm::Source::SMem::SMemFree(pFileData, (char *)"uniSmack.cpp", 147, 0);
            if (bDecoded && nWidth == UNISMACK_BANNER_WIDTH && nHeight == UNISMACK_BANNER_HEIGHT && nBpp == 8) {
                // PCX palette entries are 4 bytes (R, G, B, unused).
                for (int i = 0; i < 256; i++) {
                    gabUniSmackRemap[i] = UniSmackNearestColor(&abPalette[i * 4]);
                }
                return;
            }
        }
    } else {
        return;
    }

    if (gpUniSmackBuffer) {
        Fog::Memory::FreeClientMemory(gpUniSmackBuffer, (char *)"uniSmack.cpp", 256, 0);
        gpUniSmackBuffer = nullptr;
    }
    if (pContext->eMode == 's' && pContext->hSmack) {
        SmackClose(pContext->hSmack);
        pContext->hSmack = nullptr;
    }
    pContext->eMode = 0;
}

static void sUniSmackBlit(D2SmackerContextStrc * pContext, uint32_t nWidth, int nHeight);

void __fastcall UniPlayerSmacker(D2SmackerContextStrc * pContext) {
    if (pContext->eMode == 's') {
        Smack * pSmack = (Smack *)pContext->hSmack;
        if (!pSmack) {
            return;
        }

        if (!SmackWait(pSmack)) {
            if (pSmack->NewPalette) {
                // Smacker palette entries are 3 bytes.
                for (int i = 0; i < 256; i++) {
                    gabUniSmackRemap[i] = UniSmackNearestColor(&pSmack->Palette[i * 3]);
                }
                gbUniSmackPaletteReady = 1;
            }

            SmackDoFrame(pSmack);
            if (pSmack->FrameNum == pSmack->Frames) {
                if (gpUniSmackBuffer) {
                    Fog::Memory::FreeClientMemory(gpUniSmackBuffer, (char *)"uniSmack.cpp", 256, 0);
                    gpUniSmackBuffer = nullptr;
                }
                if (pContext->eMode == 's' && pContext->hSmack) {
                    SmackClose(pContext->hSmack);
                    pContext->hSmack = nullptr;
                }
                pContext->eMode = 0;
            } else {
                SmackNextFrame(pSmack);
            }
        }

        if (!gbUniSurfaceReleased && gbUniSmackPaletteReady) {
            sUniSmackBlit(pContext, pSmack->Width, pSmack->Height);
        }
    } else if (pContext->eMode == 'p' && !gbUniSurfaceReleased) {
        sUniSmackBlit(pContext, UNISMACK_BANNER_WIDTH, UNISMACK_BANNER_HEIGHT);
    }
}

void __fastcall UniCloseSmacker(D2SmackerContextStrc * pContext) {
    if (gpUniSmackBuffer) {
        Fog::Memory::FreeClientMemory(gpUniSmackBuffer, (char *)"uniSmack.cpp", 256, 0);
        gpUniSmackBuffer = nullptr;
    }
    if (pContext->eMode == 's' && pContext->hSmack) {
        SmackClose(pContext->hSmack);
        pContext->hSmack = nullptr;
    }
    pContext->eMode = 0;
}

static void sUniSmackBlit(D2SmackerContextStrc * pContext, uint32_t nWidth, int nHeight) {
    if (!gpUniSmackBuffer) {
        return;
    }

    BYTE * pDest = gpUniBackBuffer + gnUniBackBufferWidth * (pContext->nY - nHeight) + pContext->nX;
    const BYTE * pSrc = gpUniSmackBuffer;
    while (nHeight--) {
        for (uint32_t i = 0; i < nWidth; i++) {
            pDest[i] = gabUniSmackRemap[pSrc[i]];
        }
        pSrc += nWidth;
        pDest += gnUniBackBufferWidth;
    }
}

