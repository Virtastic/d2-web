// Smacker, for a build without FFmpeg's headers: SmackOpen finds no movie, so the game skips every Smacker
// video, and the other entry points are never reached.
// RAD Game Tools' Smacker is proprietary and nothing of it is here. The signatures are d2_platform.h's.

#include "Source/D2Headers/d2_platform.h"

extern "C" {

void* __stdcall SmackOpen(const char* szName, uint32_t dwFlags, uint32_t dwExtraBuf) {
    (void)szName;
    (void)dwFlags;
    (void)dwExtraBuf;
    return nullptr;
}

void __stdcall SmackClose(void* pSmack) {
    (void)pSmack;
}

int32_t __stdcall SmackDoFrame(void* pSmack) {
    (void)pSmack;
    return 0;
}

void __stdcall SmackNextFrame(void* pSmack) {
    (void)pSmack;
}

// Nonzero: not yet time for a frame. Never reached without a handle.
int32_t __stdcall SmackWait(void* pSmack) {
    (void)pSmack;
    return 1;
}

void __stdcall SmackToBuffer(void* pSmack, uint32_t nLeft, uint32_t nTop, uint32_t nPitch, uint32_t nDestHeight,
                             void* pBuffer, uint32_t dwFlags) {
    (void)pSmack;
    (void)nLeft;
    (void)nTop;
    (void)nPitch;
    (void)nDestHeight;
    (void)pBuffer;
    (void)dwFlags;
}

}  // extern "C"

