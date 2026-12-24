// Bink: the ten entry points the game calls, decoding through FFmpeg's bink/binkaudio
// (d2_media.h).
//
// The game's loop: BinkOpen on the MPQ file handle Storm positioned, then until FrameNum == Frames: BinkWait
// says whether the frame is due; BinkDoFrame decodes it; BinkCopyToBuffer writes it into the locked surface
// in the surface's pixel format at the centring offset; BinkNextFrame advances. The shim keeps those
// semantics: FrameNum is 1-based and counts the frame DoFrame will decode next, Wait follows the audio clock
// while the track plays, and the 2X open flags double the reported Width/Height and the copy scales to it, as
// the 640x240 "BlizNorth640x240.bik" relies on to fill 640x480.
#include "d2_x64deps.h"
#include "d2_media.h"

#include <stdio.h>
#include <new>
#if defined(__EMSCRIPTEN__)
#include <unistd.h>
#include "Source/Win32Posix/WebAudio.h"
#include "Source/Win32Posix/WebHost.h"
#endif
#include <stdlib.h>
#include <string.h>

namespace {

struct BinkFile {
    BINK pub;  // the public head: Width, Height, Frames, FrameNum
    D2Media media;
    bool bFrameReady = false;     // pFrame holds the frame numbered FrameNum
    uint32_t nScaleX = 1;
    uint32_t nScaleY = 1;
    SwsContext* pSws = nullptr;
    AVPixelFormat swsFormat = AV_PIX_FMT_NONE;
    uint32_t nDecoded = 0;  // frames decoded, for the close line on stderr
    ULONGLONG nFirst = 0;   // when frame 1 was decoded
    double fLateMs = 0.0;   // the most a frame was decoded behind the clock it is paced by
    double fShownMs = 0.0;  // wall time of the last frame decoded, from the first
    uint32_t nDropped = 0;  // decoded too late to be shown
};

bool g_bSoundSystem = false;

// For comparing builds: with D2_BINK_FRAMES ("1,120,360") and D2_BINK_DUMP (a folder) set, those
// frames of every video are saved as they are copied, bink-<width>x<height>-<frames>-<frame>.bmp.
void DumpFrame(const BinkFile* pBink, const uint8_t* pPixels, int32_t nPitch, uint32_t nRows) {
    const char* pszList = getenv("D2_BINK_FRAMES");
    const char* pszDir = getenv("D2_BINK_DUMP");
    if (!pszList || !pszDir) return;
    bool bAsked = false;
    for (const char* p = pszList; *p && !bAsked; ++p) {
        char* pEnd;
        bAsked = strtoul(p, &pEnd, 10) == pBink->pub.FrameNum;
        p = pEnd;
        if (!*p) break;
    }
    if (!bAsked) return;
    char szPath[1024];
    snprintf(szPath, sizeof szPath, "%s/bink-%ux%u-%u-%05u.bmp", pszDir, pBink->pub.Width, pBink->pub.Height,
             pBink->pub.Frames, pBink->pub.FrameNum);
    FILE* pFile = fopen(szPath, "wb");
    if (!pFile) return;
    uint32_t nW = pBink->pub.Width, nImage = nW * nRows * 4;
    uint8_t aHead[54] = {'B', 'M'};
    auto put = [&](int i, uint32_t v) { for (int k = 0; k < 4; ++k) aHead[i + k] = (uint8_t)(v >> (8 * k)); };
    put(2, 54 + nImage);
    put(10, 54);
    put(14, 40);
    put(18, nW);
    put(22, 0u - nRows);  // top-down
    aHead[26] = 1;
    aHead[28] = 32;
    put(34, nImage);
    fwrite(aHead, 1, sizeof aHead, pFile);
    for (uint32_t y = 0; y < nRows; ++y) fwrite(pPixels + (int64_t)y * nPitch, 4, nW, pFile);
    fclose(pFile);
}

// The destination format of a BINKSURFACE constant, and its bytes per pixel.
// 8P is Bink's dithered palette output, which no surface of the game is; the
// nearest single-plane stand-in is grey, kept so a copy into such a surface at
// least shows the picture.
bool SurfaceFormat(uint32_t nType, AVPixelFormat* pFmt, int* pBpp) {
    switch (nType & BINKSURFACEMASK) {
        case BINKSURFACE8P:   *pFmt = AV_PIX_FMT_GRAY8;    *pBpp = 1; return true;
        case BINKSURFACE24:   *pFmt = AV_PIX_FMT_BGR24;    *pBpp = 3; return true;
        case BINKSURFACE24R:  *pFmt = AV_PIX_FMT_RGB24;    *pBpp = 3; return true;
        case BINKSURFACE32:
        case BINKSURFACE32A:  *pFmt = AV_PIX_FMT_BGRA;     *pBpp = 4; return true;
        case BINKSURFACE32R:
        case BINKSURFACE32RA: *pFmt = AV_PIX_FMT_RGBA;     *pBpp = 4; return true;
        case BINKSURFACE555:
        case BINKSURFACE5551: *pFmt = AV_PIX_FMT_RGB555LE; *pBpp = 2; return true;
        case BINKSURFACE565:  *pFmt = AV_PIX_FMT_RGB565LE; *pBpp = 2; return true;
        case BINKSURFACEYUY2: *pFmt = AV_PIX_FMT_YUYV422;  *pBpp = 2; return true;
        case BINKSURFACEUYVY: *pFmt = AV_PIX_FMT_UYVY422;  *pBpp = 2; return true;
        default: return false;  // 4444, 655, 664, planar YV12: nothing asks for them
    }
}

}  // namespace

extern "C" {

void* __stdcall BinkOpen(void* hFile, uint32_t dwFlags) {
    if (!D2FFmpeg_Get()) return nullptr;
    BinkFile* pBink = new (std::nothrow) BinkFile;
    if (!pBink) return nullptr;
    memset(&pBink->pub, 0, sizeof pBink->pub);

    bool bOpened;
    if (dwFlags & BINKFILEHANDLE) {
        // The stream's length is in its own header: bytes 4..7 hold the file size
        // less eight. Storm's handle may be the whole MPQ archive, so this bound
        // is what stops the demuxer reading past the video.
        HANDLE h = (HANDLE)hFile;
        LARGE_INTEGER liZero, liPos;
        liZero.QuadPart = 0;
        int64_t nSize = 0;
        if (SetFilePointerEx(h, liZero, &liPos, FILE_CURRENT)) {
            uint8_t aHeader[8];
            DWORD nRead = 0;
            if (ReadFile(h, aHeader, 8, &nRead, nullptr) && nRead == 8 && aHeader[0] == 'B' &&
                aHeader[1] == 'I' && aHeader[2] == 'K') {
                nSize = (int64_t)(aHeader[4] | aHeader[5] << 8 | aHeader[6] << 16 | (uint32_t)aHeader[7] << 24) + 8;
            }
            SetFilePointerEx(h, liPos, nullptr, FILE_BEGIN);
        }
        bOpened = pBink->media.OpenHandle(h, nSize, g_bSoundSystem);
    } else {
        bOpened = pBink->media.OpenPath((const char*)hFile, g_bSoundSystem);
    }
    if (!bOpened || pBink->media.nWidth == 0 || pBink->media.nHeight == 0) {
        delete pBink;
        return nullptr;
    }

    switch (dwFlags & 0x70000000u) {
        case BINKCOPY2XH:
        case BINKCOPY2XHI:  pBink->nScaleY = 2; break;
        case BINKCOPY2XW:   pBink->nScaleX = 2; break;
        case BINKCOPY2XWH:
        case BINKCOPY2XWHI: pBink->nScaleX = pBink->nScaleY = 2; break;
        default: break;
    }
    pBink->pub.Width = pBink->media.nWidth * pBink->nScaleX;
    pBink->pub.Height = pBink->media.nHeight * pBink->nScaleY;
    pBink->pub.Frames = pBink->media.nFrames;
    pBink->pub.FrameNum = 1;
    if (pBink->pub.Frames == 0) {
        // No count in the container: the loop's end test needs one. Count by
        // duration; a short count only ends the video a frame early.
        AVStream* pVs = pBink->media.pFormat->streams[pBink->media.nVideoStream];
        if (pVs->duration > 0 && pVs->time_base.num > 0) {
            pBink->pub.Frames = (uint32_t)(pVs->duration * pVs->time_base.num * pBink->media.frameRate.num /
                                           ((int64_t)pVs->time_base.den * pBink->media.frameRate.den));
        }
        if (pBink->pub.Frames == 0) pBink->pub.Frames = 1;
    }
    return pBink;
}

void __stdcall BinkClose(void* pHandle) {
    BinkFile* pBink = (BinkFile*)pHandle;
    if (!pBink) return;
#if defined(__EMSCRIPTEN__)
    // The pictures lead the sound by what the page takes to draw them: a video that ran to its
    // end still has that much to be heard.
    if (pBink->nDecoded >= pBink->pub.Frames) {
        pBink->media.FinishSound();
        for (int i = 0; i < 300 && pBink->media.SoundQueued(); i++) usleep(10000);
    }
    if (pBink->nDecoded) {
        fprintf(stderr, "Bink: %u of %u frames, %.0f ms on the clock for %.0f in the file, %u sound underruns\n",
                pBink->nDecoded, pBink->pub.Frames, (double)(GetTickCount64() - pBink->nFirst),
                pBink->pub.Frames * 1000.0 * pBink->media.frameRate.den / pBink->media.frameRate.num,
                WebAudio_MovieUnderruns());
    }
#endif
    fprintf(stderr, "Bink: %ux%u, %u of %u frames decoded, %u not shown, closed at frame %u; "
            "last frame at %.0f ms of %.0f, at most %.1f ms late, sound %s\n",
            pBink->pub.Width, pBink->pub.Height, pBink->nDecoded, pBink->pub.Frames, pBink->nDropped,
            pBink->pub.FrameNum, pBink->fShownMs,
            (pBink->nDecoded ? pBink->nDecoded - 1 : 0) * 1000.0 * pBink->media.frameRate.den /
                (pBink->media.frameRate.num ? pBink->media.frameRate.num : 1),
            pBink->fLateMs, pBink->media.nAudioStream >= 0 ? "on" : "off");
#if defined(__EMSCRIPTEN__)
    WebHost_VideoStamp(-1.0, 0.0);
#endif
    if (pBink->pSws) pBink->media.ff->sws_freeContext(pBink->pSws);
    delete pBink;
}

// 1 while frame FrameNum is not yet due. The first frame is always due: that
// is what starts the clock.
int32_t __stdcall BinkWait(void* pHandle) {
    BinkFile* pBink = (BinkFile*)pHandle;
    if (!pBink || !pBink->media.Started()) return 0;
    double fDueMs = (double)(pBink->pub.FrameNum - 1) * 1000.0 * pBink->media.frameRate.den / pBink->media.frameRate.num;
    bool bEarly = pBink->media.ClockMs() < fDueMs;
#if defined(__EMSCRIPTEN__)
    pBink->media.FillAudio();
    if (bEarly) usleep(1000);  // the game polls: without this it takes a whole core from the sound
#endif
    return bEarly ? 1 : 0;
}

// Decodes frame FrameNum. Returns 0; Bink's non-zero means it skipped the frame
// to catch up, which this shim never does (the game does not look).
int32_t __stdcall BinkDoFrame(void* pHandle) {
    BinkFile* pBink = (BinkFile*)pHandle;
    if (!pBink) return 0;
    if (!pBink->bFrameReady) {
        int rc = pBink->media.NextVideoFrame();
        if (rc > 0) pBink->bFrameReady = true;
        if (rc > 0) {
            ULONGLONG nNow = GetTickCount64();
            if (!pBink->nDecoded) pBink->nFirst = nNow;
            pBink->nDecoded++;
            pBink->fShownMs = (double)(nNow - pBink->nFirst);
            if (pBink->media.Started()) {
                double fLate = pBink->media.ClockMs() - (double)(pBink->pub.FrameNum - 1) * 1000.0 *
                               pBink->media.frameRate.den / pBink->media.frameRate.num;
                if (fLate > pBink->fLateMs) pBink->fLateMs = fLate;
            }
        }
        // At end of stream the last decoded frame stays; FrameNum reaching Frames ends the loop.
        if (!pBink->media.Started()) pBink->media.Start();
#if defined(__EMSCRIPTEN__)
        // The sound leads. A picture already past its time is not shown: each frame is decoded on
        // the one before, so it is decoded and passed over. Never more than a few in a row, so that
        // a machine too slow for the video still shows some of it and sees a key.
        double fFrameMs = 1000.0 * pBink->media.frameRate.den / pBink->media.frameRate.num;
        for (int i = 0; i < 8 && pBink->pub.FrameNum < pBink->pub.Frames &&
                        pBink->media.ClockMs() >= pBink->pub.FrameNum * fFrameMs; ++i) {
            if (pBink->media.NextVideoFrame() <= 0) break;
            pBink->pub.FrameNum++;
            pBink->nDecoded++;
            pBink->nDropped++;
        }
        WebHost_VideoStamp((pBink->pub.FrameNum - 1) * fFrameMs, pBink->pub.Frames * fFrameMs);
#endif
    }
    return 0;
}

void __stdcall BinkNextFrame(void* pHandle) {
    BinkFile* pBink = (BinkFile*)pHandle;
    if (!pBink) return;
    pBink->bFrameReady = false;
    if (pBink->pub.FrameNum < pBink->pub.Frames) {
        pBink->pub.FrameNum++;
    } else {
        // Bink loops to frame 1 here; the game has closed by then. Hold.
        pBink->pub.FrameNum = pBink->pub.Frames;
    }
}

int32_t __stdcall BinkCopyToBuffer(void* pHandle, void* pDest, int32_t nDestPitch, uint32_t nDestHeight,
                                   uint32_t nDestX, uint32_t nDestY, uint32_t dwFlags) {
    BinkFile* pBink = (BinkFile*)pHandle;
    if (!pBink || !pDest || !pBink->media.pFrame || !pBink->media.pFrame->data[0]) return 0;
    AVPixelFormat fmt;
    int nBpp;
    if (!SurfaceFormat(dwFlags, &fmt, &nBpp)) return 0;
    const D2FFmpeg* ff = pBink->media.ff;
    AVFrame* pSrc = pBink->media.pFrame;
    if (pBink->pSws && pBink->swsFormat != fmt) {
        ff->sws_freeContext(pBink->pSws);
        pBink->pSws = nullptr;
    }
    if (!pBink->pSws) {
        // Pixel doubling for the 2X modes, as Bink does; no filtering at 1:1 either.
        pBink->pSws = ff->sws_getContext(pSrc->width, pSrc->height, (AVPixelFormat)pSrc->format,
                                         (int)pBink->pub.Width, (int)pBink->pub.Height, fmt,
                                         SWS_POINT, nullptr, nullptr, nullptr);
        pBink->swsFormat = fmt;
        if (!pBink->pSws) return 0;
    }
    uint32_t nRows = pBink->pub.Height;
    if (nDestHeight && nDestHeight < nRows) nRows = nDestHeight;
    uint8_t* pOut = (uint8_t*)pDest + (int64_t)nDestY * nDestPitch + (int64_t)nDestX * nBpp;
    uint8_t* apDst[4] = {pOut, nullptr, nullptr, nullptr};
    int aDstStride[4] = {nDestPitch, 0, 0, 0};
    // sws_scale writes output rows [0, sliceH) scaled from the source slice; a
    // shorter destination is cut by handing it fewer source rows.
    int nSrcRows = pSrc->height;
    if (nRows < pBink->pub.Height) nSrcRows = (int)((int64_t)nRows * pSrc->height / pBink->pub.Height);
    ff->sws_scale(pBink->pSws, pSrc->data, pSrc->linesize, 0, nSrcRows, apDst, aDstStride);
    if (nBpp == 4) DumpFrame(pBink, pOut, nDestPitch, nRows);
    return 0;
}

// BinkSetSoundSystem(BinkOpenDirectSound, 0): turn the audio track on. The
// device route is the shim's (d2_pcmout.h), so the opener is only a token.
int32_t __stdcall BinkSetSoundSystem(void* (__stdcall* pfnOpen)(uint32_t), uint32_t dwParam) {
    if (!pfnOpen) {
        g_bSoundSystem = false;
        return 0;
    }
    g_bSoundSystem = pfnOpen(dwParam) != nullptr;
    return g_bSoundSystem ? 1 : 0;
}

void* __stdcall BinkOpenDirectSound(uint32_t dwParam) {
    (void)dwParam;
    static int s_nToken;
    return &s_nToken;
}

}  // extern "C"
