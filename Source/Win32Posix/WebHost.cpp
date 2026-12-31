// Win32Posix in the browser: see WebHost.h.
//
// The page (web/) passes its settings through the environment before main() runs:
//   D2_WEB_DATA_URL   the absolute URL the archives are served under
//   D2_WEB_FILES      their names, separated by '|'
//   D2_MPQ_DIR        /mpq
//   XDG_DATA_HOME     a folder under /save: "Diablo II" in it holds the saves and Registry.ini
//
// The frame hand-off is a triple buffer in shared memory: the game always has a slot to write,
// the page always has a whole frame to draw, and neither waits for the other. The mailbox word
// holds the slot between them, with kFresh set when the page has not seen it. web/present.mjs
// reads the same layout.
#if defined(__EMSCRIPTEN__)

#include <emscripten.h>
#include <emscripten/threading.h>
#include <emscripten/wasmfs.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include <atomic>
#include <string>

#include "Source/Win32Posix/ScriptGame.h"
#include "Source/Win32Posix/WebHost.h"
#include "Source/Win32Posix/WideScreen.h"

extern "C" void WebGpu_BackgroundDrawn(uint32_t nBackground);  // D2WebGpu/Src/wgStream.cpp

namespace {

constexpr uint32_t kFresh = 4;
constexpr int kMaxPixels = kWideScreenMaxTall * kTallScreenMax;  // more than kWideScreenMax * 600
static_assert(kMaxPixels >= kWideScreenMax * 600);
constexpr int kBarePixels = 800 * 600;
constexpr uint32_t kFetchChunk = 1024 * 1024;

struct Slot {
    int32_t nWidth, nHeight, nDepth, nScaleMode;
    int32_t nViewX, nViewY, nViewWidth, nViewHeight;
    uint32_t nSerial;
    uint32_t nBackground;  // the menu background up, 1 + its place in kBackgrounds; 0 in the game
    uint32_t nWorld;       // bytes of aWorld that belong to this frame, or 0
    uint32_t aReserved[5];
    uint32_t aPalette[256];
    uint32_t aPixels[kMaxPixels];
    uint8_t aWorld[kMaxPixels];  // the frame before panels and text were drawn over it
    uint8_t aBare[kBarePixels];  // that background before anything was drawn over it
};

struct Shared {
    std::atomic<uint32_t> nMailbox;
    std::atomic<uint32_t> nTaken;      // frames the page has taken
    std::atomic<uint32_t> nPresented;  // frames the game has presented
    uint32_t nSlotBytes;
    std::atomic<uint32_t> nWantWorld;  // set by the page when an enhancement needs it
    std::atomic<uint32_t> nWantWidth;  // set by the page as its window changes shape; 0: none yet
    std::atomic<uint32_t> nWidth;      // the in-game width in use (WideScreen.h)
    std::atomic<uint32_t> nHidden;     // set by the page while its tab is hidden (web/main.mjs)
    std::atomic<uint32_t> nLoot;       // set by the page (web/loot.mjs): WebHost_Loot
    std::atomic<uint32_t> nHeight;     // the in-game height in use (WideScreen.h)
    std::atomic<uint32_t> nTone;       // the video options' gamma and contrast: WebHost_SetTone
    uint32_t aReserved[5];
    Slot aSlots[3];
};

alignas(64) Shared s_tShared;
uint32_t s_nBack = 1;  // the game's slot; the page starts with 2, the mailbox with 0

// The page (web/present.mjs) has the same list.
const char* const kBackgrounds[] = {"trademarkscreenEXP", "gameselectscreenEXP", "characterselectscreenEXP",
                                    "charactercreationscreenEXP", "creditsbckgexpand"};
constexpr size_t kBackgroundCount = sizeof(kBackgrounds) / sizeof(kBackgrounds[0]);
const void* s_apBackground[kBackgroundCount];
uint32_t s_nBackground = 0;  // drawn since the last frame
uint32_t s_nPictureMs = 0, s_nLengthMs = 0;  // WebHost_VideoStamp; the time is kept plus one
uint32_t s_nVideoSent = 0;                   // pictures of this video given to a renderer
uint8_t s_aBare[kBarePixels];  // the back buffer just after it
uint8_t s_aWorld[kMaxPixels];
uint32_t s_nWorld = 0;  // drawn since the last frame

void MountArchives() {
    const char* szUrl = getenv("D2_WEB_DATA_URL");
    const char* szFiles = getenv("D2_WEB_FILES");
    if (!szUrl || !szFiles) {
        fprintf(stderr, "WebHost: the page gave no archives\n");
        return;
    }
    backend_t pFetch = wasmfs_create_fetch_backend(szUrl, kFetchChunk);
    if (wasmfs_create_directory("/mpq", 0777, pFetch) != 0) {
        fprintf(stderr, "WebHost: cannot mount /mpq\n");
        return;
    }
    std::string sFiles = szFiles;
    size_t nAt = 0;
    while (nAt < sFiles.size()) {
        size_t nEnd = sFiles.find('|', nAt);
        if (nEnd == std::string::npos) {
            nEnd = sFiles.size();
        }
        std::string sPath = "/mpq/" + sFiles.substr(nAt, nEnd - nAt);
        int fd = wasmfs_create_file(sPath.c_str(), 0777, pFetch);
        if (fd < 0) {
            fprintf(stderr, "WebHost: cannot add %s\n", sPath.c_str());
        } else {
            close(fd);
        }
        nAt = nEnd + 1;
    }
}

void MountSaves() {
    backend_t pOpfs = wasmfs_create_opfs_backend();
    // The static constructors run on the page's thread, which cannot open the storage, and one of
    // them makes the player's folder: that empty one gives way to the stored one.
    rename("/save", "/save.early");
    int nError = wasmfs_create_directory("/save", 0777, pOpfs);
    if (nError != 0) {
        fprintf(stderr, "WebHost: no private storage (%d); saves last until the page closes\n", nError);
        rename("/save.early", "/save");
    }
    const char* szData = getenv("XDG_DATA_HOME");
    if (szData) {
        mkdir(szData, 0777);
        mkdir((std::string(szData) + "/Diablo II").c_str(), 0777);
    }
}

}  // namespace

void Win32Posix_ReloadRegistry(void);  // KernelRegistry.cpp

// Every exit() and _exit() of the program, main()'s return included, comes here (-Wl,--wrap).
// The runtime stays up, so that no destructor runs on the page's thread: the page is told, and
// stops the threads. The player's files are written through as the game writes them.
static void TellPageClosed(int nCode) {
    fflush(NULL);
    MAIN_THREAD_ASYNC_EM_ASM({ Module['onExit']?.($0); }, nCode);
}

extern "C" void __real_exit(int nCode);
extern "C" void __real__exit(int nCode);

extern "C" _Noreturn void __wrap_exit(int nCode) {
    TellPageClosed(nCode);
    __real_exit(nCode);
    __builtin_unreachable();
}

extern "C" _Noreturn void __wrap__exit(int nCode) {
    TellPageClosed(nCode);
    __real__exit(nCode);
    __builtin_unreachable();
}

void WebHost_VideoStamp(double dPictureMs, double dLengthMs) {
    s_nPictureMs = dPictureMs < 0.0 ? 0 : (uint32_t)dPictureMs + 1;
    s_nLengthMs = (uint32_t)dLengthMs;
    if (!s_nPictureMs) s_nVideoSent = 0;
}

void WebHost_VideoSend(uint32_t aOut[4]) {
    aOut[0] = s_nPictureMs;
    aOut[1] = s_nLengthMs;
    aOut[2] = s_nPictureMs ? ++s_nVideoSent : 0;
    aOut[3] = s_nPictureMs ? (uint32_t)(uint64_t)(emscripten_get_now() * 10.0) : 0;
}

int WebHost_WantedWidth(void) {
    int nWidth = (int)s_tShared.nWantWidth.load();
    // The widest any height takes: ApplyWidth holds it to the height's own.
    return nWidth ? WideScreen_Clamp(nWidth, 600) : WideScreen_Width();
}

void WebHost_TakeShape(int nWidth, int nHeight) {
    TallScreen_InUse() = TallScreen_Clamp(nHeight);
    WideScreen_InUse() = WideScreen_Clamp(nWidth, WideScreen_Height());
    s_tShared.nHeight.store((uint32_t)WideScreen_Height());
    s_tShared.nWidth.store((uint32_t)WideScreen_Width());
}

void WebHost_Start(void) {
    s_tShared.nSlotBytes = (uint32_t)sizeof(Slot);
    s_tShared.nHeight.store((uint32_t)WideScreen_Height());
    s_tShared.nWidth.store((uint32_t)WideScreen_Width());
    MountArchives();
    MountSaves();
    Win32Posix_ReloadRegistry();
}

void WebHost_RunQueued(void) {
    emscripten_current_thread_process_queued_calls();
    // Where the player is, told to the thread that reads the archives (WebArchive.js), which fetches
    // what the areas around it need. Through the page's thread: a channel of this one, which never
    // goes back to its event loop, would send nothing.
    static int s_nArea = 0;
    const int nArea = Win32PosixScript::PlayerArea();
    if (nArea && nArea != s_nArea) {
        s_nArea = nArea;
        MAIN_THREAD_ASYNC_EM_ASM({ (globalThis.d2Area ??= new BroadcastChannel('d2-area')).postMessage($0); }, nArea);
    }
}

void WebHost_ShowMessage(const char* szCaption, const char* szText) {
    MAIN_THREAD_EM_ASM({ Module['onMessageBox']?.(UTF8ToString($0), UTF8ToString($1)); }, szCaption, szText);
}

void WideScreen_PictureLoaded(const char* szFile, const void* pPicture) {
    const char* szName = strrchr(szFile, '\\');
    szName = szName ? szName + 1 : szFile;
    for (size_t i = 0; i < kBackgroundCount; i++) {
        if (strcasecmp(szName, kBackgrounds[i]) == 0) {
            s_apBackground[i] = pPicture;
        } else if (s_apBackground[i] == pPicture) {
            s_apBackground[i] = nullptr;  // freed, and its memory given to this one
        }
    }
}

void WideScreen_PictureDrawn(const void* pPicture) {
    if (WideScreen_Width() <= 800) {
        return;
    }
    for (size_t i = 0; i < kBackgroundCount; i++) {
        if (s_apBackground[i] != pPicture) {
            continue;
        }
        if (WebHost_CopyBackBuffer(s_aBare, 800, 600)) {
            s_nBackground = (uint32_t)i + 1;
        }
        WebGpu_BackgroundDrawn((uint32_t)i + 1);
    }
}

void WebHost_SetTone(uint32_t nTone) {
    s_tShared.nTone.store(nTone);
}

void WebHost_KeepWorld(const uint8_t* pPixels, int nWidth, int nHeight) {
    size_t nPixels = (size_t)nWidth * (size_t)nHeight;
    if (s_tShared.nWantWorld.load() && nPixels <= (size_t)kMaxPixels) {
        memcpy(s_aWorld, pPixels, nPixels);
        s_nWorld = (uint32_t)nPixels;
    }
}

void WebHost_Present(const WebFrame& tFrame) {
    size_t nPixels = (size_t)tFrame.nWidth * (size_t)tFrame.nHeight;
    if (nPixels == 0 || nPixels > (size_t)kMaxPixels) {
        return;
    }
    // A 32-bit frame is a video's: it is paced by its own sound, and a page slow to take it must
    // not hold up the decoding.
    // A hidden tab takes none, so there is nothing to wait for.
    if (tFrame.bWait && tFrame.nDepth == 8 && !WebHost_PageHidden() && (s_tShared.nMailbox.load() & kFresh)) {
        uint32_t nTaken = s_tShared.nTaken.load();
        if (s_tShared.nMailbox.load() & kFresh) {
            emscripten_futex_wait(&s_tShared.nTaken, nTaken, 50.0);
        }
    }
    Slot& tSlot = s_tShared.aSlots[s_nBack];
    tSlot.nWidth = tFrame.nWidth;
    tSlot.nHeight = tFrame.nHeight;
    tSlot.nDepth = tFrame.nDepth;
    tSlot.nScaleMode = tFrame.nScaleMode;
    tSlot.nViewX = tFrame.nViewX;
    tSlot.nViewY = tFrame.nViewY;
    tSlot.nViewWidth = tFrame.nViewWidth;
    tSlot.nViewHeight = tFrame.nViewHeight;
    tSlot.nSerial = s_tShared.nPresented.load() + 1;
    tSlot.nBackground = s_nBackground;
    memset(tSlot.aReserved, 0, sizeof(tSlot.aReserved));
    if (tFrame.nDepth == 32) WebHost_VideoSend(tSlot.aReserved);
    if (s_nBackground) {
        memcpy(tSlot.aBare, s_aBare, sizeof(tSlot.aBare));
        s_nBackground = 0;
    }
    tSlot.nWorld = tFrame.nDepth == 8 && s_nWorld == (uint32_t)nPixels ? s_nWorld : 0;
    if (tSlot.nWorld) {
        memcpy(tSlot.aWorld, s_aWorld, nPixels);
    }
    s_nWorld = 0;
    memcpy(tSlot.aPalette, tFrame.pPalette, sizeof(tSlot.aPalette));
    memcpy(tSlot.aPixels, tFrame.pPixels, nPixels * (size_t)(tFrame.nDepth / 8));
    s_nBack = s_tShared.nMailbox.exchange(s_nBack | kFresh) & 3;
    s_tShared.nPresented.fetch_add(1);
}

bool WebHost_FrameTaken(void) {
    return !(s_tShared.nMailbox.load() & kFresh);
}

bool WebHost_PageHidden(void) {
    return s_tShared.nHidden.load(std::memory_order_relaxed) != 0;
}

uint32_t WebHost_Loot(void) {
    return s_tShared.nLoot.load();
}

extern "C" EMSCRIPTEN_KEEPALIVE void* WebHost_Shared(void) {
    return &s_tShared;
}

#endif  // __EMSCRIPTEN__
