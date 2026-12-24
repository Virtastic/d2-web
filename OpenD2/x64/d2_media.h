// One demuxed, decoded media file - what the Bink and Smacker shims share.
//
// A file opens from a path or from a Win32 HANDLE positioned at the video's first byte. Video packets decode
// into `pFrame`; audio packets are converted to 16-bit PCM and queued to the sound device as they are met,
// which keeps them in step with the frames because both formats interleave each frame's audio with its video.
//
// ClockMs() is the playback clock the pacing follows: the sound device's
// position while audio plays, continued on the wall clock when it has drained
// or the file has no audio.
#pragma once

#include "d2_ffmpeg.h"
#include "d2_pcmout.h"

#include <stdint.h>
#if defined(__EMSCRIPTEN__)
#include "Source/Win32Posix/WebReadAhead.h"
#endif
#include <time.h>
// glibc and Emscripten spell u_long and fd_set their own way: the prelude for a unit that reads both.
#include "Source/Win32Posix/Win32PosixHost.h"

#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
#endif
#define GENERIC_READ 0x80000000u
#define FILE_SHARE_READ 1
#define OPEN_EXISTING 3
#define FILE_BEGIN 0
#define FILE_CURRENT 1

static inline BOOL SetFilePointerEx(HANDLE hFile, LARGE_INTEGER liMove, LARGE_INTEGER* pliNew, DWORD dwMethod) {
    LONG nHigh = (LONG)(liMove.QuadPart >> 32);
    SetLastError(0);
    DWORD dwLow = SetFilePointer(hFile, (LONG)(uint32_t)liMove.QuadPart, &nHigh, dwMethod);
    if (dwLow == 0xffffffffu && GetLastError() != 0) return FALSE;
    if (pliNew) pliNew->QuadPart = (long long)((uint64_t)(uint32_t)nHigh << 32 | dwLow);
    return TRUE;
}

static inline BOOL GetFileSizeEx(HANDLE hFile, LARGE_INTEGER* pliSize) {
    DWORD dwHigh = 0;
    SetLastError(0);
    DWORD dwLow = GetFileSize(hFile, &dwHigh);
    if (dwLow == 0xffffffffu && GetLastError() != 0) return FALSE;
    pliSize->QuadPart = (long long)((uint64_t)dwHigh << 32 | dwLow);
    return TRUE;
}

static inline ULONGLONG GetTickCount64() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (ULONGLONG)ts.tv_sec * 1000u + (ULONGLONG)(ts.tv_nsec / 1000000);
}

class D2Media {
public:
    D2Media() = default;
    ~D2Media() { Close(); }
    D2Media(const D2Media&) = delete;
    D2Media& operator=(const D2Media&) = delete;

    // bAudio: decode and play the audio track(s); the first track is played.
    bool OpenPath(const char* pszPath, bool bAudio);
    // nSize bounds the stream; 0 reads to the end of the file.
    bool OpenHandle(HANDLE hFile, int64_t nSize, bool bAudio);
    void Close();

    // Decodes the next video frame into pFrame. 1: a frame is ready; 0: end of
    // stream (pFrame keeps the last one); -1: decode error.
    int NextVideoFrame();

    // Reads ahead until the sound is kAheadMs past what has been heard; the pictures met on the
    // way wait, still compressed. So a picture that is slow to decode does not hold up the sound.
    void FillAudio();
    // Reads the rest of the file's sound; then, whether any is still to be taken by the output.
    void FinishSound() {
        while (m_pAudio && !m_bDemuxEof && m_nQueueCount < kQueue) ReadPacket();
    }
    bool SoundQueued() const { return m_pcm.IsPlaying(); }

    // Starts the clock at the first decoded frame.
    void Start();
    bool Started() const { return m_bStarted; }
    double ClockMs();

    const D2FFmpeg* ff = nullptr;
    AVFormatContext* pFormat = nullptr;
    AVCodecContext* pVideo = nullptr;
    AVFrame* pFrame = nullptr;      // the current video frame
    int nVideoStream = -1;
    int nAudioStream = -1;
    uint32_t nWidth = 0;
    uint32_t nHeight = 0;
    uint32_t nFrames = 0;           // the container's count, 0 when it has none
    AVRational frameRate = {0, 1};
    bool bEof = false;

private:
    bool InitStreams(bool bAudio);
    void PumpAudio(AVPacket* pPacket);
    void ReadPacket();

    static constexpr double kAheadMs = 1500.0;
    static constexpr int kQueue = 64;  // pictures read and not yet decoded, at most
    AVPacket* m_aQueue[kQueue] = {};
    int m_nQueueHead = 0;
    int m_nQueueCount = 0;
    bool m_bDemuxEof = false;
    bool m_bDrained = false;
    uint64_t m_nPcmWritten = 0;  // frames
    static int IoRead(void* pOpaque, uint8_t* pBuf, int nSize);
    static int64_t IoSeek(void* pOpaque, int64_t nOffset, int nWhence);

#if defined(__EMSCRIPTEN__)
    WebReadAhead* m_pAhead = nullptr;
#endif
    AVIOContext* m_pIo = nullptr;
    HANDLE m_hFile = nullptr;
    bool m_bOwnFile = false;  // OpenPath opened m_hFile, and Close closes it
    int64_t m_nBase = 0;
    int64_t m_nSize = 0;
    int64_t m_nPos = 0;
    AVCodecContext* m_pAudio = nullptr;
    AVFrame* m_pAudioFrame = nullptr;
    AVPacket* m_pPacket = nullptr;
    SwrContext* m_pSwr = nullptr;
    D2PcmOut m_pcm;
    int m_nPcmRate = 0;
    int m_nPcmChannels = 0;
    int16_t* m_pPcmBuf = nullptr;
    int m_nPcmBufFrames = 0;
    bool m_bStarted = false;
    ULONGLONG m_nWallStart = 0;
    double m_fLastAudioMs = -1.0;
    ULONGLONG m_nWallAtLastAudio = 0;
};
