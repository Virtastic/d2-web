// The command ring, the picture atlas and the table rows (D2WebGpu.h).
#if defined(__EMSCRIPTEN__)

#include <emscripten/emscripten.h>
#include <emscripten/threading.h>
#include <string.h>

#include <algorithm>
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
    std::atomic<uint32_t> nWishes;       // the page's: kWishColour, kWishFine
    std::atomic<uint32_t> nMouse;        // x | y << 16, signed (SendMouse)
    uint32_t aReserved[7];
    uint8_t aRing[kRingBytes];
};
static_assert(offsetof(Shared, aRing) == 64, "web/renderer.mjs reads the ring at 64");

Shared s_tShared;

enum Op : uint32_t {
    kOpWrap, kOpScene, kOpPicture, kOpTable, kOpDraws, kOpSync, kOpPalette, kOpFrame, kOpCheck, kOpSubmit, kOpRead,
    kOpBare, kOpWorld, kOpHeld, kOpMode, kOpKeep, kOpKept, kOpLights,
};
constexpr uint32_t kWishColour = 1, kWishFine = 2;

constexpr int kLayerSize = 2048;
constexpr int kLayers = 8;
constexpr int kTableRows = 8192;
constexpr int kCell = 16;
constexpr int kCellsX = 128, kCellsY = 64;
constexpr size_t kMaxBatch = 16384;
constexpr int kMaxLevels = 250;

uint32_t s_nEpoch;
uint32_t s_nFrame = 1;
uint32_t s_nFramesSent;
uint32_t s_nReadsSent;
uint32_t s_nShownAtSend;  // nFramesShown when the last frame was sent
int s_nWidth, s_nHeight;
uint32_t s_aPalette[256];
bool s_bPalette;

uint32_t s_nMode;  // the wishes in use, as the page was told
bool s_bPlacesOnly;

// The camera's place for the frame being drawn (WebGpu_Place): x, y, kind (0: none), shift, and by
// how much another it was at the tick before.
int32_t s_aPlace[6];

// Cells of the scene, x1 and y1 not included.
struct Area {
    int x0 = kCellsX, y0 = kCellsY, x1 = 0, y1 = 0;
    void Add(const Area& t) {
        x0 = std::min(x0, t.x0);
        y0 = std::min(y0, t.y0);
        x1 = std::max(x1, t.x1);
        y1 = std::max(y1, t.y1);
    }
};

// The draws not yet sent. A blend reads the backdrop, so what lies under it must have been copied
// there first; each copy ends the page's render pass. It has to wait for the draws under it and for
// no others, so every draw has a level: a blend's is one above the last draw in its cells, any other's
// is that draw's own. Level by level, and in their order within one, the draws make the same picture
// with one copy a level.
std::vector<Instance> s_aBatch;
std::vector<uint8_t> s_aBatchLevels;
struct Level {
    uint32_t nDraws = 0;
    Area tReads, tWrites;
};
Level s_aLevels[kMaxLevels];
int s_nLevels;
uint8_t s_aCells[kCellsY][kCellsX];  // the level of the last draw in the cell, and one; 0 for none
Area s_tStale;                       // written since it was copied to the backdrop

// Full colour: where in the batch each stretch of one Put ends, the Put in the top two bits.
std::vector<uint32_t> s_aRuns;
constexpr int kPutShift = 30;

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

void EmitDraws(const Instance* pInstances, uint32_t nCount, const uint32_t* pRuns, uint32_t nRuns) {
    uint8_t* p = Reserve(kOpDraws, 8 + 8 + nRuns * 4 + nCount * (uint32_t)sizeof(Instance));
    if (p) {
        uint32_t aWords[2] = {nCount, nRuns};
        memcpy(p, aWords, sizeof(aWords));
        memcpy(p + 8, pRuns, nRuns * 4);
        memcpy(p + 8 + nRuns * 4, pInstances, nCount * sizeof(Instance));
        Commit();
    }
}

// What a level's blends read of what is not in the backdrop yet.
void Sync(const Area& tReads) {
    Area t = {std::max(tReads.x0, s_tStale.x0), std::max(tReads.y0, s_tStale.y0), std::min(tReads.x1, s_tStale.x1),
              std::min(tReads.y1, s_tStale.y1)};
    if (t.x0 >= t.x1 || t.y0 >= t.y1) {
        return;
    }
    uint32_t aWords[4] = {(uint32_t)(t.x0 * kCell), (uint32_t)(t.y0 * kCell), (uint32_t)std::min(t.x1 * kCell, s_nWidth),
                          (uint32_t)std::min(t.y1 * kCell, s_nHeight)};
    Emit(kOpSync, aWords, 4);
    if (!memcmp(&t, &s_tStale, sizeof(t))) {
        s_tStale = Area();
    }
}

void Flush() {
    if (s_aBatch.empty()) {
        return;
    }
    const uint32_t nCount = (uint32_t)s_aBatch.size();
    if (s_nMode & kWishColour) {
        EmitDraws(s_aBatch.data(), nCount, s_aRuns.data(), (uint32_t)s_aRuns.size());
        s_aRuns.clear();
    } else {
        static std::vector<Instance> s_aSorted;
        const Instance* pSorted = s_aBatch.data();
        if (s_nLevels > 1) {
            uint32_t aNext[kMaxLevels], nNext = 0;
            for (int i = 0; i < s_nLevels; i++) {
                aNext[i] = nNext;
                nNext += s_aLevels[i].nDraws;
            }
            s_aSorted.resize(nCount);
            for (uint32_t i = 0; i < nCount; i++) {
                s_aSorted[aNext[s_aBatchLevels[i]]++] = s_aBatch[i];
            }
            pSorted = s_aSorted.data();
        }
        for (int i = 0; i < s_nLevels; i++) {
            Level& tLevel = s_aLevels[i];
            if (tLevel.nDraws) {
                Sync(tLevel.tReads);
                EmitDraws(pSorted, tLevel.nDraws, &tLevel.nDraws, 1);
                s_tStale.Add(tLevel.tWrites);
                pSorted += tLevel.nDraws;
            }
            tLevel = Level();
        }
        s_nLevels = 0;
        s_aBatchLevels.clear();
        memset(s_aCells, 0, sizeof(s_aCells));
    }
    s_aBatch.clear();
}

// Before something the draws already recorded may use is written over. bThisFrame: those of the frame
// being recorded as well, so that it cannot be drawn again.
void Submit(bool bThisFrame) {
    Flush();
    uint32_t nThisFrame = bThisFrame;
    Emit(kOpSubmit, &nThisFrame, 1);
}

// The next atlas layer, in turn, emptied of what it held.
void NextLayer(bool bThisFrame) {
    s_nLayer = (s_nLayer + 1) % kLayers;
    s_nShelfX = s_nShelfY = s_nShelfHeight = 0;
    if (!s_aLayerKeys[s_nLayer].empty()) {
        for (uint64_t nKey : s_aLayerKeys[s_nLayer]) {
            s_aPictures.erase(nKey);
        }
        s_aLayerKeys[s_nLayer].clear();
        Submit(bThisFrame);
    }
}

uint64_t Hash(const void* pData, uint32_t nBytes, uint64_t nSeed) {
    const uint8_t* p = (const uint8_t*)pData;
    uint64_t nHash = nSeed * 0x9E3779B97F4A7C15ull + nBytes;
    if (nBytes >= 64) {
        // Four at a time: every picture is hashed at every draw, and one chain of products waits
        // for itself.
        uint64_t aLane[4] = {nHash, nHash ^ 0xC2B2AE3D27D4EB4Full, nHash ^ 0x165667B19E3779F9ull,
                             nHash ^ 0x27D4EB2F165667C5ull};
        while (nBytes >= 32) {
            uint64_t aWord[4];
            memcpy(aWord, p, 32);
            for (int i = 0; i < 4; i++) {
                aLane[i] = (aLane[i] ^ aWord[i]) * 0xFF51AFD7ED558CCDull;
                aLane[i] ^= aLane[i] >> 32;
            }
            p += 32;
            nBytes -= 32;
        }
        for (uint64_t nLane : aLane) {
            nHash = (nHash ^ nLane) * 0xFF51AFD7ED558CCDull;
            nHash ^= nHash >> 32;
        }
    }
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
        NextLayer(true);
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
        Submit(true);
        ForgetTables();
    }
    uint16_t nRow = (uint16_t)s_nNextRow;
    s_nNextRow += nRows;
    return nRow;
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
    if (!pTable || s_bPlacesOnly) {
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
                Submit(false);  // its first use in this frame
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

void PlacesOnly(bool bOn) { s_bPlacesOnly = bOn; }

// At most two frames that the page is not done with. A page that stops answering (its tab is being
// closed) holds the game a second a frame at most.
static void WaitForPage() {
    double fBegan = emscripten_get_now();
    while (true) {
        uint32_t nDone = s_tShared.nFramesDone.load();
        if ((int32_t)(s_nFramesSent - nDone) < 2 || emscripten_get_now() - fBegan > 1000.0) {
            return;
        }
        emscripten_futex_wait(&s_tShared.nFramesDone, nDone, 50.0);
    }
}

void KeepBegin() {
    Flush();
    // Room for what the frame may bring, made before it: nothing it draws may be written over. A
    // frame that brings more than this cannot be kept (Submit).
    if (s_nShelfY > kLayerSize / 4 * 3) {
        NextLayer(false);
    }
    if (s_nNextRow > kTableRows / 4 * 3) {
        Submit(false);
        ForgetTables();
    }
    // The page draws the frame many times over, so its copies of what blends read must not count on
    // what the frame before left in the backdrop.
    s_tStale = {0, 0, kCellsX, kCellsY};
    Emit(kOpKeep, nullptr, 0);
}

void KeepEnd(const Kept& t) {
    Flush();
    uint32_t aWords[20] = {(uint32_t)t.nViewX, (uint32_t)t.nViewY, (uint32_t)t.nViewWidth, (uint32_t)t.nViewHeight,
                           (uint32_t)t.nScaleMode, t.nRecordUs, (uint32_t)t.bMoves | (uint32_t)t.bFine << 1 | (uint32_t)t.bWater << 2,
                           (uint32_t)t.nMouseX, (uint32_t)t.nMouseY, (uint32_t)t.aClip[0], (uint32_t)t.aClip[1],
                           (uint32_t)t.aClip[2]};
    memcpy(&aWords[12], &t.fTick, sizeof(t.fTick));
    memcpy(&aWords[14], s_aPlace, sizeof(s_aPlace));
    s_aPlace[2] = 0;  // the next frame has none unless it is told again
    WaitForPage();
    SendMouse(t.nMouseX, t.nMouseY);
    Emit(kOpKept, aWords, 20);
    s_nFramesSent++;
    s_tStale = {0, 0, kCellsX, kCellsY};
    s_nFrame++;
}

void SendMouse(int nX, int nY) {
    s_tShared.nMouse.store((uint32_t)(uint16_t)nX | (uint32_t)(uint16_t)nY << 16);
}

bool FullColour() { return s_nMode & kWishColour; }
bool Fine() { return s_nMode & kWishFine; }

void TakeWishes(bool bPlain) {
    uint32_t nMode = bPlain ? 0 : s_tShared.nWishes.load() & (kWishColour | kWishFine);
    if (nMode == s_nMode) {
        return;
    }
    Flush();
    s_nMode = nMode;
    Emit(kOpMode, &nMode, 1);
    s_tStale = Area();
}

void Draw(const Instance& tInstance, int x0, int y0, int x1, int y1, bool bReadsDst, Put ePut) {
    if (x0 >= x1 || y0 >= y1 || x0 < 0 || y0 < 0 || x1 > kCellsX * kCell || y1 > kCellsY * kCell) {
        return;
    }
    if (s_aBatch.size() >= kMaxBatch) {
        Flush();
    }
    if (FullColour()) {
        // The graphics hardware blends: nothing is read back, and the order is the game's.
        s_aBatch.push_back(tInstance);
        uint32_t nEnd = (uint32_t)s_aBatch.size() | (uint32_t)ePut << kPutShift;
        if (!s_aRuns.empty() && s_aRuns.back() >> kPutShift == (uint32_t)ePut) {
            s_aRuns.back() = nEnd;
        } else {
            s_aRuns.push_back(nEnd);
        }
        return;
    }
    const Area t = {x0 / kCell, y0 / kCell, (x1 - 1) / kCell + 1, (y1 - 1) / kCell + 1};
    int nLevel = 0;
    for (int y = t.y0; y < t.y1; y++) {
        for (int x = t.x0; x < t.x1; x++) {
            nLevel = std::max(nLevel, (int)s_aCells[y][x]);
        }
    }
    nLevel -= !bReadsDst && nLevel;
    if (nLevel >= kMaxLevels) {
        Flush();
        nLevel = 0;
    }
    for (int y = t.y0; y < t.y1; y++) {
        memset(&s_aCells[y][t.x0], nLevel + 1, t.x1 - t.x0);
    }
    Level& tLevel = s_aLevels[nLevel];
    tLevel.nDraws++;
    tLevel.tWrites.Add(t);
    if (bReadsDst) {
        tLevel.tReads.Add(t);
    }
    s_nLevels = std::max(s_nLevels, nLevel + 1);
    s_aBatch.push_back(tInstance);
    s_aBatchLevels.push_back((uint8_t)nLevel);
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
    s_tStale = Area();
}

void SendPalette(const uint32_t* pArgb) {
    // A frame between ticks sets the tick's palette again: the page has it.
    if (s_bPalette && !memcmp(s_aPalette, pArgb, sizeof(s_aPalette))) {
        return;
    }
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
    WaitForPage();
    uint32_t aWords[12] = {(uint32_t)nViewX, (uint32_t)nViewY, (uint32_t)nViewWidth, (uint32_t)nViewHeight,
                           (uint32_t)nScaleMode, nRecordUs};
    memcpy(&aWords[6], s_aPlace, sizeof(s_aPlace));
    s_aPlace[2] = 0;
    s_nShownAtSend = s_tShared.nFramesShown.load();
    Emit(kOpFrame, aWords, 12);
    s_nFramesSent++;
    s_nFrame++;
}

void SendLights(const uint32_t* pWords, uint32_t nWords) {
    Emit(kOpLights, pWords, nWords);
}

// The end of a picture that is not shown (a tick's own, with frames drawn between ticks).
void HoldFrame(bool bSent) {
    if (bSent) {
        Flush();
        Emit(kOpHeld, nullptr, 0);
    }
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
    s_aBatchLevels.clear();
    s_aRuns.clear();
    std::fill_n(s_aLevels, s_nLevels, Level());
    s_nLevels = 0;
    memset(s_aCells, 0, sizeof(s_aCells));
    s_aPictures.clear();
    for (auto& aKeys : s_aLayerKeys) {
        aKeys.clear();
    }
    s_nLayer = s_nShelfX = s_nShelfY = s_nShelfHeight = 0;
    ForgetTables();
    s_nFramesSent = s_tShared.nFramesDone.load();
    Emit(kOpMode, &s_nMode, 1);
    int nWidth = s_nWidth, nHeight = s_nHeight;
    s_nWidth = s_nHeight = 0;
    SetScene(nWidth, nHeight);
    if (s_bPalette) {
        Emit(kOpPalette, s_aPalette, 256);
    }
}

}  // namespace D2WebGpu

extern "C" void WebGpu_Place(int32_t nX, int32_t nY, int32_t nKind, int32_t nShift, int32_t nBeforeX,
                             int32_t nBeforeY) {
    const int32_t aPlace[6] = {nX, nY, nKind, nShift, nBeforeX, nBeforeY};
    memcpy(D2WebGpu::s_aPlace, aPlace, sizeof(aPlace));
}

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
