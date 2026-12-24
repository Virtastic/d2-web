// The command ring, the picture atlas and the table rows (D2WebGpu.h).
#if defined(__EMSCRIPTEN__)

#include <emscripten/emscripten.h>
#include <emscripten/threading.h>
#include <string.h>

#include <atomic>
#include <unordered_map>
#include <vector>

#include "Source/D2WebGpu/Src/wgStream.h"

namespace D2WebGpu {
namespace {

constexpr uint32_t kRingBytes = 1u << 25;

struct Shared {
    std::atomic<uint32_t> nHead;
    std::atomic<uint32_t> nTail;
    std::atomic<uint32_t> nFramesDone;
    std::atomic<uint32_t> nReadsDone;
    std::atomic<uint32_t> nEpoch;
    uint32_t nRingBytes;
    std::atomic<uint32_t> nFramesShown;  // the page adds one for each frame it puts on the canvas
    uint32_t aReserved[9];
    uint8_t aRing[kRingBytes];
};
static_assert(offsetof(Shared, aRing) == 64, "web/renderer.mjs reads the ring at 64");

Shared s_tShared;

enum Op : uint32_t {
    kOpWrap, kOpScene, kOpPicture, kOpTable, kOpDraws, kOpSync, kOpPalette, kOpFrame, kOpCheck, kOpSubmit, kOpRead,
    kOpBare, kOpWorld, kOpHeld,
};

constexpr int kLayerSize = 2048;
constexpr int kLayers = 8;
constexpr int kTableRows = 8192;
constexpr int kCell = 16;
constexpr int kCellsX = 128, kCellsY = 64;
constexpr size_t kMaxBatch = 4096;

uint32_t s_nEpoch;
uint32_t s_nFrame = 1;
uint32_t s_nFramesSent;
uint32_t s_nReadsSent;
uint32_t s_nShownAtSend;  // nFramesShown when the last frame was sent
int s_nWidth, s_nHeight;
uint32_t s_aPalette[256];
bool s_bPalette;

std::vector<Instance> s_aBatch;

// The atlas.
std::unordered_map<uint64_t, Picture> s_aPictures;
std::vector<uint64_t> s_aLayerKeys[kLayers];
int s_nLayer, s_nShelfX, s_nShelfY, s_nShelfHeight;

// The table rows.
struct Table {
    uint16_t nRow;
    int nRows;
    uint64_t nHash;
    uint32_t nFrame;  // when last checked
};
std::unordered_map<uint64_t, uint16_t> s_aRows;     // one-row tables by content
std::unordered_map<const uint8_t*, Table> s_aBlocks;  // larger ones by address
int s_nNextRow;

// The cells of the scene written since the backdrop was last brought up to date.
uint8_t s_aDirty[kCellsY][kCellsX];
int s_nDirtyX0 = kCellsX, s_nDirtyY0 = kCellsY, s_nDirtyX1, s_nDirtyY1;

uint8_t* Reserve(uint32_t nOp, uint32_t nBytes) {
    nBytes = (nBytes + 3u) & ~3u;
    if (nBytes > kRingBytes / 2) {
        return nullptr;
    }
    uint32_t nHead = s_tShared.nHead.load();
    uint32_t nAt = nHead & (kRingBytes - 1);
    uint32_t nPad = nAt + nBytes > kRingBytes ? kRingBytes - nAt : 0;
    while (true) {
        uint32_t nTail = s_tShared.nTail.load();
        if (kRingBytes - (nHead - nTail) >= nBytes + nPad) {
            break;
        }
        emscripten_futex_wait(&s_tShared.nTail, nTail, 100.0);
    }
    if (nPad) {
        uint32_t aWrap[2] = {kOpWrap, nPad};
        memcpy(s_tShared.aRing + nAt, aWrap, nPad >= 8 ? 8 : 4);
        nHead += nPad;
        s_tShared.nHead.store(nHead);
        nAt = 0;
    }
    uint32_t aHead[2] = {nOp, nBytes};
    memcpy(s_tShared.aRing + nAt, aHead, sizeof(aHead));
    return s_tShared.aRing + nAt + sizeof(aHead);
}

void Commit() {
    uint32_t nHead = s_tShared.nHead.load();
    uint32_t nBytes;
    memcpy(&nBytes, s_tShared.aRing + (nHead & (kRingBytes - 1)) + 4, 4);
    s_tShared.nHead.store(nHead + nBytes);
    emscripten_futex_wake(&s_tShared.nHead, 1);
}

void Emit(uint32_t nOp, const uint32_t* pWords, uint32_t nWords, const void* pData = nullptr, uint32_t nDataBytes = 0) {
    uint8_t* p = Reserve(nOp, 8 + nWords * 4 + nDataBytes);
    if (!p) {
        return;
    }
    if (nWords) {
        memcpy(p, pWords, nWords * 4);
    }
    if (nDataBytes) {
        memcpy(p + nWords * 4, pData, nDataBytes);
    }
    Commit();
}

void Flush() {
    if (s_aBatch.empty()) {
        return;
    }
    uint32_t nCount = (uint32_t)s_aBatch.size();
    Emit(kOpDraws, &nCount, 1, s_aBatch.data(), nCount * (uint32_t)sizeof(Instance));
    s_aBatch.clear();
}

// Before something the draws already recorded may use is written over.
void Submit() {
    Flush();
    Emit(kOpSubmit, nullptr, 0);
}

uint64_t Hash(const void* pData, uint32_t nBytes, uint64_t nSeed) {
    const uint8_t* p = (const uint8_t*)pData;
    uint64_t nHash = nSeed * 0x9E3779B97F4A7C15ull + nBytes;
    while (nBytes >= 8) {
        uint64_t nWord;
        memcpy(&nWord, p, 8);
        nHash = (nHash ^ nWord) * 0xFF51AFD7ED558CCDull;
        nHash ^= nHash >> 32;
        p += 8;
        nBytes -= 8;
    }
    if (nBytes) {
        uint64_t nWord = 0;
        memcpy(&nWord, p, nBytes);
        nHash = (nHash ^ nWord) * 0xFF51AFD7ED558CCDull;
        nHash ^= nHash >> 32;
    }
    return nHash;
}

bool Place(int w, int h, Picture* pOut) {
    if (w > kLayerSize || h > kLayerSize) {
        return false;
    }
    if (s_nShelfX + w > kLayerSize) {
        s_nShelfX = 0;
        s_nShelfY += s_nShelfHeight;
        s_nShelfHeight = 0;
    }
    if (s_nShelfY + h > kLayerSize) {
        s_nLayer = (s_nLayer + 1) % kLayers;
        s_nShelfX = s_nShelfY = s_nShelfHeight = 0;
        if (!s_aLayerKeys[s_nLayer].empty()) {
            for (uint64_t nKey : s_aLayerKeys[s_nLayer]) {
                s_aPictures.erase(nKey);
            }
            s_aLayerKeys[s_nLayer].clear();
            Submit();
        }
    }
    *pOut = {(uint16_t)s_nShelfX, (uint16_t)s_nShelfY, (uint16_t)w, (uint16_t)h, (uint8_t)s_nLayer};
    s_nShelfX += w;
    s_nShelfHeight = h > s_nShelfHeight ? h : s_nShelfHeight;
    return true;
}

void ForgetTables() {
    s_aRows.clear();
    s_aBlocks.clear();
    s_nNextRow = 0;
}

void SendRows(uint16_t nRow, const uint8_t* pBytes, int nRows) {
    uint32_t aWords[2] = {nRow, (uint32_t)nRows};
    Emit(kOpTable, aWords, 2, pBytes, (uint32_t)nRows * 256);
}

uint16_t NewRows(int nRows) {
    if (s_nNextRow + nRows > kTableRows) {
        Submit();
        ForgetTables();
    }
    uint16_t nRow = (uint16_t)s_nNextRow;
    s_nNextRow += nRows;
    return nRow;
}

void ClearDirty() {
    memset(s_aDirty, 0, sizeof(s_aDirty));
    s_nDirtyX0 = kCellsX;
    s_nDirtyY0 = kCellsY;
    s_nDirtyX1 = s_nDirtyY1 = 0;
}

}  // namespace

bool GetPicture(uint32_t nKind, const void* pSource, uint32_t nBytes, int w, int h, DecodeFn pfnDecode, Picture* pOut) {
    if (w <= 0 || h <= 0) {
        return false;
    }
    return GetPictureKeyed(Hash(pSource, nBytes, ((uint64_t)nKind << 40) | ((uint64_t)w << 20) | (uint64_t)h), pSource,
                           w, h, pfnDecode, pOut);
}

uint64_t HashBytes(const void* pData, uint32_t nBytes, uint64_t nSeed) {
    return Hash(pData, nBytes, nSeed);
}

bool GetPictureKeyed(uint64_t nKey, const void* pSource, int w, int h, DecodeFn pfnDecode, Picture* pOut) {
    auto it = s_aPictures.find(nKey);
    if (it != s_aPictures.end()) {
        *pOut = it->second;
        return true;
    }
    Picture tPicture;
    if (!Place(w, h, &tPicture)) {
        return false;
    }
    uint32_t nTexels = (uint32_t)w * (uint32_t)h * 2;
    uint8_t* p = Reserve(kOpPicture, 8 + 20 + nTexels);
    if (!p) {
        return false;
    }
    uint32_t aWords[5] = {tPicture.layer, tPicture.u, tPicture.v, (uint32_t)w, (uint32_t)h};
    memcpy(p, aWords, sizeof(aWords));
    memset(p + sizeof(aWords), 0, nTexels);
    pfnDecode(pSource, p + sizeof(aWords), w, h);
    Commit();
    s_aPictures.emplace(nKey, tPicture);
    s_aLayerKeys[tPicture.layer].push_back(nKey);
    *pOut = tPicture;
    return true;
}

uint16_t GetTable(const uint8_t* pTable, int nRows) {
    if (!pTable) {
        return kNoRow;
    }
    if (nRows == 1) {
        uint64_t nHash = Hash(pTable, 256, 1);
        auto it = s_aRows.find(nHash);
        if (it != s_aRows.end()) {
            return it->second;
        }
        uint16_t nRow = NewRows(1);
        SendRows(nRow, pTable, 1);
        s_aRows.emplace(nHash, nRow);
        return nRow;
    }
    auto it = s_aBlocks.find(pTable);
    if (it != s_aBlocks.end() && it->second.nRows >= nRows) {
        Table& tTable = it->second;
        if (tTable.nFrame != s_nFrame) {
            tTable.nFrame = s_nFrame;
            uint64_t nHash = Hash(pTable, (uint32_t)tTable.nRows * 256, 2);
            if (nHash != tTable.nHash) {
                tTable.nHash = nHash;
                Submit();
                SendRows(tTable.nRow, pTable, tTable.nRows);
            }
        }
        return tTable.nRow;
    }
    uint16_t nRow = NewRows(nRows);
    SendRows(nRow, pTable, nRows);
    s_aBlocks[pTable] = {nRow, nRows, Hash(pTable, (uint32_t)nRows * 256, 2), s_nFrame};
    return nRow;
}

void Draw(const Instance& tInstance, int x0, int y0, int x1, int y1, bool bReadsDst) {
    if (x0 >= x1 || y0 >= y1 || x0 < 0 || y0 < 0 || x1 > kCellsX * kCell || y1 > kCellsY * kCell) {
        return;
    }
    int cx0 = x0 / kCell, cy0 = y0 / kCell, cx1 = (x1 - 1) / kCell + 1, cy1 = (y1 - 1) / kCell + 1;
    if (bReadsDst) {
        bool bStale = false;
        for (int y = cy0; y < cy1 && !bStale; y++) {
            bStale = memchr(&s_aDirty[y][cx0], 1, cx1 - cx0) != nullptr;
        }
        if (bStale) {
            Flush();
            int nRight = s_nDirtyX1 * kCell, nBottom = s_nDirtyY1 * kCell;
            uint32_t aWords[4] = {(uint32_t)(s_nDirtyX0 * kCell), (uint32_t)(s_nDirtyY0 * kCell),
                                  (uint32_t)(nRight < s_nWidth ? nRight : s_nWidth),
                                  (uint32_t)(nBottom < s_nHeight ? nBottom : s_nHeight)};
            Emit(kOpSync, aWords, 4);
            ClearDirty();
        }
    }
    s_aBatch.push_back(tInstance);
    for (int y = cy0; y < cy1; y++) {
        memset(&s_aDirty[y][cx0], 1, cx1 - cx0);
    }
    s_nDirtyX0 = cx0 < s_nDirtyX0 ? cx0 : s_nDirtyX0;
    s_nDirtyY0 = cy0 < s_nDirtyY0 ? cy0 : s_nDirtyY0;
    s_nDirtyX1 = cx1 > s_nDirtyX1 ? cx1 : s_nDirtyX1;
    s_nDirtyY1 = cy1 > s_nDirtyY1 ? cy1 : s_nDirtyY1;
    if (s_aBatch.size() >= kMaxBatch) {
        Flush();
    }
}

void SetScene(int nWidth, int nHeight) {
    if (nWidth == s_nWidth && nHeight == s_nHeight) {
        return;
    }
    Flush();
    s_nWidth = nWidth;
    s_nHeight = nHeight;
    uint32_t aWords[2] = {(uint32_t)nWidth, (uint32_t)nHeight};
    Emit(kOpScene, aWords, 2);
    ClearDirty();
}

void SendPalette(const uint32_t* pArgb) {
    Flush();
    memcpy(s_aPalette, pArgb, sizeof(s_aPalette));
    s_bPalette = true;
    Emit(kOpPalette, s_aPalette, 256);
}

void SendCheck(const uint8_t* pPixels, int nWidth, int nHeight) {
    Flush();
    uint32_t aWords[2] = {(uint32_t)nWidth, (uint32_t)nHeight};
    Emit(kOpCheck, aWords, 2, pPixels, (uint32_t)nWidth * (uint32_t)nHeight);
}

void SendWorld() {
    Flush();
    Emit(kOpWorld, nullptr, 0);
}

void SendFrame(int nViewX, int nViewY, int nViewWidth, int nViewHeight, int nScaleMode, uint32_t nRecordUs) {
    Flush();
    // At most two frames unfinished on the GPU. A page that stops answering (its tab is being
    // closed) holds the game a second a frame at most.
    double fBegan = emscripten_get_now();
    while (true) {
        uint32_t nDone = s_tShared.nFramesDone.load();
        if ((int32_t)(s_nFramesSent - nDone) < 2 || emscripten_get_now() - fBegan > 1000.0) {
            break;
        }
        emscripten_futex_wait(&s_tShared.nFramesDone, nDone, 50.0);
    }
    uint32_t aWords[6] = {(uint32_t)nViewX, (uint32_t)nViewY, (uint32_t)nViewWidth, (uint32_t)nViewHeight,
                          (uint32_t)nScaleMode, nRecordUs};
    s_nShownAtSend = s_tShared.nFramesShown.load();
    Emit(kOpFrame, aWords, 6);
    s_nFramesSent++;
    s_nFrame++;
}

// The end of a picture that is not shown (a tick's own, with frames drawn between ticks).
void HoldFrame() {
    Flush();
    Emit(kOpHeld, nullptr, 0);
    s_nFrame++;
}

bool ReadScene(uint8_t* pOut) {
    Flush();
    uint64_t nAddress = (uint64_t)(uintptr_t)pOut;
    uint32_t aWords[2] = {(uint32_t)nAddress, (uint32_t)(nAddress >> 32)};
    Emit(kOpRead, aWords, 2);
    s_nReadsSent++;
    double fBegan = emscripten_get_now();
    while (true) {
        uint32_t nDone = s_tShared.nReadsDone.load();
        if ((int32_t)(nDone - s_nReadsSent) >= 0) {
            return true;
        }
        if (emscripten_get_now() - fBegan > 5000.0) {
            return false;
        }
        emscripten_futex_wait(&s_tShared.nReadsDone, nDone, 50.0);
    }
}

void CheckEpoch() {
    uint32_t nEpoch = s_tShared.nEpoch.load();
    if (nEpoch == s_nEpoch) {
        return;
    }
    s_nEpoch = nEpoch;
    s_aBatch.clear();
    s_aPictures.clear();
    for (auto& aKeys : s_aLayerKeys) {
        aKeys.clear();
    }
    s_nLayer = s_nShelfX = s_nShelfY = s_nShelfHeight = 0;
    ForgetTables();
    s_nFramesSent = s_tShared.nFramesDone.load();
    int nWidth = s_nWidth, nHeight = s_nHeight;
    s_nWidth = s_nHeight = 0;
    SetScene(nWidth, nHeight);
    if (s_bPalette) {
        Emit(kOpPalette, s_aPalette, 256);
    }
}

}  // namespace D2WebGpu

// A menu's full-screen background has just been drawn (WebHost.cpp): the page keeps the scene as it
// is here, and in the wide view shows its painting wherever that is unchanged. Nothing before this
// renderer has drawn a scene.
extern "C" void WebGpu_BackgroundDrawn(uint32_t nBackground) {
    using namespace D2WebGpu;
    if (s_nWidth) {
        Flush();
        Emit(kOpBare, &nBackground, 1);
    }
}

// The page has put a frame on the canvas since the last one was sent (SmoothFrames.cpp draws the
// next only then).
extern "C" bool WebGpu_FrameShown(void) {
    return !D2WebGpu::s_nFramesSent || D2WebGpu::s_tShared.nFramesShown.load() != D2WebGpu::s_nShownAtSend;
}

extern "C" EMSCRIPTEN_KEEPALIVE void* WebGpu_Shared(void) {
    D2WebGpu::s_tShared.nRingBytes = D2WebGpu::kRingBytes;
    return &D2WebGpu::s_tShared;
}

#endif  // defined(__EMSCRIPTEN__)
