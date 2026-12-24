// Bink, for a build without FFmpeg's headers: BinkOpen finds no video, so the game skips every cutscene.
// RAD Game Tools' Bink is proprietary and nothing of it is here. The signatures are d2_platform.h's.

#include "Source/D2Headers/d2_platform.h"

extern "C" {

void* __stdcall BinkOpen(void* hFile, uint32_t dwFlags) {
    (void)hFile;
    (void)dwFlags;
    return nullptr;
}

void __stdcall BinkClose(void* pBink) {
    (void)pBink;
}

int32_t __stdcall BinkDoFrame(void* pBink) {
    (void)pBink;
    return 0;
}

void __stdcall BinkNextFrame(void* pBink) {
    (void)pBink;
}

int32_t __stdcall BinkWait(void* pBink) {
    (void)pBink;
    return 0;
}

int32_t __stdcall BinkCopyToBuffer(void* pBink, void* pDest, int32_t nDestPitch, uint32_t nDestHeight, uint32_t nDestX,
                                   uint32_t nDestY, uint32_t dwFlags) {
    (void)pBink;
    (void)pDest;
    (void)nDestPitch;
    (void)nDestHeight;
    (void)nDestX;
    (void)nDestY;
    (void)dwFlags;
    return 0;
}

// No sound system to open: BinkSetSoundSystem reports failure, and Bink plays silently.
int32_t __stdcall BinkSetSoundSystem(void*(__stdcall* pfnOpen)(uint32_t), uint32_t dwParam) {
    (void)pfnOpen;
    (void)dwParam;
    return 0;
}

void* __stdcall BinkOpenDirectSound(uint32_t dwParam) {
    (void)dwParam;
    return nullptr;
}

}  // extern "C"

