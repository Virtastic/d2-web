#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct CELLIST;
struct D2BNetClientCallbacksStrc;
struct D2IniConfigStrc;
struct D2PoolManagerStrc;
struct D2UIMouseMsgStrc;
struct DC6;
struct EHExceptionRecord;
struct EHRegistrationNode;
struct SGAMEDATA;
struct StormLinkedListStrc;
typedef int _EXCEPTION_DISPOSITION;
typedef uint32_t eD2ClientAppMode;
typedef uint32_t eD2GSGameType;
typedef uint32_t eD2LevelId;
struct _CONTEXT;
#ifndef D2_DEFINED_FN_fnClientDrawProc
#define D2_DEFINED_FN_fnClientDrawProc
typedef void (__fastcall *fnClientDrawProc)(int32_t nUnused);
#endif

#ifndef D2_DEFINED_BetaScreenEntry
#define D2_DEFINED_BetaScreenEntry
D2_PACKED_BEGIN struct __attribute__((packed)) BetaScreenEntry {
    uint32_t lastLoadTick; // last GetTickCount when slide was loaded
    struct DC6 * cachedImage; // cached DC6 image
    uint8_t paletteIndex; // palette override ID
    char * fileName; // path token for wsprintf
}; D2_PACKED_END

#endif // D2_DEFINED_BetaScreenEntry
struct D2CharPortraitTextStrc {
    char szName[100];
    char szTitle[100]; // strcat(szTitle, szName) cursor starts at szTitle-1
};

#ifndef D2_DEFINED_D2ClientGameDataStrc
#define D2_DEFINED_D2ClientGameDataStrc
struct D2ClientGameDataStrc {
    int32_t nZeroHead;
    void (__fastcall *CurrentDrawFunction)(int32_t);
    struct D2PoolManagerStrc * gpClientPoolManager;
    uint32_t uGlobalTickCountA;
    uint32_t uGlobalElapsed;
    int32_t gnFramesDrawnCounter;
    uint32_t gnRecordEntryIndex;
    uint32_t TickToSendPingToServer;
    uint32_t dwGlobalTickCountD;
    uint32_t ping;
    uint32_t fps_drawn;
    int32_t framesDrawn;
    uint32_t fps_skip;
    uint32_t framesSkipped;
    int32_t gdwLastFrameSyncTick;
    int32_t gdwCatchupTimeoutTick;
    uint32_t field_0x40;
    uint32_t gdwSyncTickCountPrev;
    uint32_t gdwSyncTickCount;
    uint32_t gnPingSampleCount;
    uint32_t gnAveragePing;
    uint32_t gdwWardenResponseTickPart4;
    uint32_t gdwWardenResponseTickPart3;
    uint32_t gdwWardenResponseTickPart2;
    uint32_t gdwWardenResponseTickPart1;
    uint32_t gdwWardenResponseTick;
    uint32_t gnWardenChecksumModuleName;
    uint32_t gnWardenChecksumAddr2;
    uint32_t gnWardenChecksumModuleOffset;
    BOOL CLIENT_bExpansion;
    uint32_t CLIENT_bLadder;
    uint32_t gnGameDataValue04fc;
};

#endif // D2_DEFINED_D2ClientGameDataStrc
#ifndef D2_DEFINED_D2ClientTimerStrc
#define D2_DEFINED_D2ClientTimerStrc
struct D2ClientTimerStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    DWORD dwStartTick; // GetTickCount at arm time; cleared on expiry
    DWORD dwDurationMs; // 0 = timer idle
};

#endif // D2_DEFINED_D2ClientTimerStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StormListHead {
    int32_t nLinkOffset; // byte offset of the link node within each element; signed
    StormLinkStrc terminator; // TSList m_terminator, a TSLink: m_prevlink is the terminator's own address when empty, m_next is ~&terminator (negative) at the end of the list
}; D2_PACKED_END

// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Client::GAME::Game {

extern D2ClientGameDataStrc gClientGameData;

} // namespace D2Client::GAME::Game

namespace D2Client::GAME::Game {

int __fastcall SumPair(int * pPair);
// Setter for gRunKeyDown (run modifier).
void __fastcall SetRunKeyDown(BOOL bRunKeyDown);
void __fastcall SetGlobalAlwaysRun(int32_t nValue);
BOOL __stdcall GetGlobalAlwaysRun();
void __fastcall SetClickModifier(int32_t bModifierDown);
// Compute mouse click modifier flags (run/always-run, modifier key).
uint16_t __stdcall GetMouseClickFlags();
void __stdcall SetMouseButtonEventPending();
uint32_t __stdcall GetPrimaryClickState();
int __stdcall GetMouseButtonEventState();
int __stdcall GetQueuedPrimaryClick();
// Handle under-mouse primary click: set queued click, build flags, call ClickMap(0,...).
void __stdcall UnderMousePrimaryClick(struct D2UIMouseMsgStrc * pMsg);
uint32_t __stdcall HasQueuedPrimaryClick2();
// Process queued primary click: build flags and call ClickMap(1,x,y,flags).
void __stdcall ProcessQueuedPrimaryClick();
// Immediate primary click handling: reset click state and call ClickMap(2,...).
void __stdcall ProcessPrimaryClickImmediate();
// WM_LBUTTONUP handler: forwards to ProcessPrimaryClickImmediate.
void __stdcall InputHandlePrimaryClickUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleRightClick(struct D2UIMouseMsgStrc * pMsg);
// Process queued secondary click: build flags (run/modifier) and call ClickMap(4,x,y,flags).
void __stdcall ProcessQueuedSecondaryClick();
void __stdcall InputHandleSecondaryClick(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleMouseWheel(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleScrollDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleScrollUp(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandlePageUpDown(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleScrollToEnd(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandleSysCommand(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputHandlePassthrough(struct D2UIMouseMsgStrc * pMsg);
// Handle mouse button event: clear selection/UI, update run key, and normalize queued click state.
void __stdcall HandleMouseButtonEvent(struct D2UIMouseMsgStrc * pMouseEvent);
void __fastcall NoOpIniConfig1(struct D2IniConfigStrc * pIni);
void __stdcall CheckAutomapCenterOnLoad();
void __stdcall D2GSHandleAllNonVariableSizePackets();
// Client-side world tick: init room, missiles, and DenOfEvil lighting for current act.
void __stdcall GameLoop();
void __stdcall ClientSideGameLoop();
void __stdcall InitEclipseEnvironment();
void __stdcall ExitFunc(uint32_t dwUnused, uint32_t dwUnused2, uint32_t dwUnused3);
void __fastcall SetExitVar2(BOOL bResult);
BOOL __stdcall GetExitFlag2();
void __stdcall WeatherFreeDC6GraphicsThunk();
// FreeClientSideStructures - Client-side cleanup: frees game structures, UI elements, memory pools.
void __stdcall FreeClientSideStructures();
void __fastcall SetDrawFunc(int32_t nDrawMode);
void __fastcall InGameDraw(int32_t bSkipCursor);
// Draw localized loading message (single or multi-line) centered on screen.
void __stdcall DrawLoadingMessage();
// Compute frame-skip level based on elapsed ticks and fps_drawn.
uint32_t __thiscall CalcFrameSkipLevel(int32_t nElapsedTicks, int32_t nFpsDrawn);
void __stdcall UpdateFrameStats();
void __stdcall SendPeriodicPing();
void __fastcall SCmdHeartbeatPing(char * pBytes);
void __fastcall SetSkillDelayEndFrame(int32_t nValue);
uint32_t __stdcall GetSkillDelayEndFrame();
uint32_t __stdcall GetPing();
uint32_t __stdcall GetAveragePing();
// Update mouse modifier key state by reading keybind for command id 0x24; sets gClickModifierDown while pressed.
void __stdcall UpdateMouseModifierKeyState();
// PfModesSave: if hosting, queue EnterGame; otherwise return current client app mode.
eD2ClientAppMode __stdcall PfModesSave();
// Advance beta screen slideshow to next page.
void __stdcall BetaScreenNextPage(struct D2UIMouseMsgStrc * pMsg);
// Advance beta screen slideshow if not blocked by input flag.
void __stdcall BetaScreenNextPageIfVisible(struct D2UIMouseMsgStrc * pMsg);
// Draw beta screens; caches result in `gBetaScreenEntries[]` and uses `gD2QServer` congrats image/palette handles when the slideshow is active.
uint32_t __stdcall DrawBetaScreen(uint32_t dwUnused);
// Set gCongratzOkClicked when congratz screen is clicked.
void __stdcall CongratzSetOkClicked(struct D2UIMouseMsgStrc * pMsg);
int32_t __fastcall GetCenteredTextX(uint16_t nStringId, int32_t nCenterX);
void __stdcall DrawLoadingScreenText();
// Set gExitCutscenePlayed flag.
void __stdcall SetExitCutscenePlayed();
void __stdcall SetExitVar3ToTrue();
// Set pending exit cutscene id (quest/cutscene).
void __fastcall SetPendingExitCutsceneId(int32_t nCutsceneId);
struct D2BNetClientCallbacksStrc * __stdcall GetBNetClientCallbacks();
// PfModesExitGame: cleanup view/UI/record/rosters, then return APPMODE_CONTINUE.
eD2ClientAppMode __stdcall PfModesExitGame();
// Apply no-save option (disables saving).
void __fastcall NoSaveFlag(struct D2IniConfigStrc * pIniConfig);
// Set starting act from config; validates and halts on invalid values.
void __fastcall StartingAct(struct D2IniConfigStrc * pIniConfig);
// Apply TCP/IP game server address from config.
void __fastcall JoinTcpIpServer(struct D2IniConfigStrc * pIniConfig);
// Apply Battle.net server address from config.
void __fastcall JoinBNetServer(struct D2IniConfigStrc * pIniConfig);
// Apply MCP server address from config.
void __fastcall JoinMcpServer(struct D2IniConfigStrc * pIniConfig);
// Apply player class selection from config (string).
void __fastcall PlayerClass(struct D2IniConfigStrc * pIniConfig);
// Set fullscreen rendering mode.
void __fastcall InitFullscreen(struct D2IniConfigStrc * pIni);
// Adjust fixed aspect ratio setting based on config.
void __fastcall AspectRatio(struct D2IniConfigStrc * pIniConfig);
// Apply gamma setting from config.
void __fastcall InitGamma(struct D2IniConfigStrc * pIniConfig);
// Apply vsync setting from config.
void __fastcall InitVsync(struct D2IniConfigStrc * pIniConfig);
// Enable/init logging from config.
void __fastcall InitLog(struct D2IniConfigStrc * pIniConfig);
// Apply forced game seed from config.
void __fastcall CustomSeed(struct D2IniConfigStrc * pIniConfig);
// Apply character name from config.
void __fastcall CharName(struct D2IniConfigStrc * pIniConfig);
// Apply realm selection from config.
void __fastcall GameRealm(struct D2IniConfigStrc * pIniConfig);
// Set arena flags from config.
void __fastcall ArenaFlags(struct D2IniConfigStrc * pIni);
// Apply player class selection by id.
void __fastcall PlayerClassId(struct D2IniConfigStrc * pIniConfig);
void __fastcall GlobalSetGameVersionInfo(struct D2IniConfigStrc * pIniConfig);
// Disable data compression and persist setting to registry.
void __fastcall NoCompression(struct D2IniConfigStrc * pIniConfig);
// Enable use of TXT data tables (modding/dev override).
void __fastcall UseTxt(struct D2IniConfigStrc * pIniConfig);
// Iterates ClientInitFunctions table (52 entries) and calls each non-null init callback.
BOOL __fastcall LoadDataForGame(struct D2IniConfigStrc * pIni);
BOOL __stdcall GetExitFlag3();
void __stdcall UIResetInputState();
void __stdcall ClearQueuedClicks();
int32_t __stdcall GetEntryIndex();
uint32_t __stdcall GetGlobalTickCount();
uint32_t __stdcall GetSyncTickCount();
void __fastcall SetSyncTickCount(uint32_t dwTickCount);
uint32_t __stdcall GetFpsDrawn();
uint32_t __stdcall GetFPSSkip();
int32_t __stdcall GnRecordingIndex();
uint32_t __stdcall GetStepsOfMissileMovement();
eD2GSGameType __stdcall GetD2GSGameType();
void __fastcall ExtendTimeout(int32_t nDelayMs);
void __stdcall LoadActTiles(uint8_t nAct);
void CheckColorTxtOverride();
BOOL __stdcall GetBloodFlag();
void __fastcall SetDifficulty(char nDifficulty);
void __fastcall SetExpansion(uint8_t bExpansion);
void __fastcall SetLadder(BOOL bLadder);
uint32_t __stdcall GetLadderOrGameType();
BOOL __stdcall CheckExpansion();
uint8_t __stdcall GetDificulity();
// Clear in-game UI flags for several UI elements.
void __stdcall ClearInGameUIFlags();
void __stdcall RegisterEventHandlers();
void __fastcall ExitGame(int32_t nUnused);
uint32_t __fastcall CheckTimerExpired(struct D2ClientTimerStrc * pTimer);
// Timer helper: checks [start,duration] pair, clears when expired, returns active status.
uint32_t __fastcall TimerIsActiveAndUpdate(struct D2ClientTimerStrc * pTimer);
// Send exit-game request (0x69) if not already exiting; updates exit flags.
void __stdcall SendExitGameRequest(struct D2UIMouseMsgStrc * pMsg);
void __fastcall AllocAct(uint8_t nActNo, int32_t nMapSeed, int32_t nAutomap, eD2LevelId eLevel);
void __stdcall InitClientSide();
void __fastcall ConnectionRefused(int32_t nReason);
// While load timer active, draw loading message; otherwise cleanup after loading act.
uint32_t __stdcall LoadingScreenUpdateOrCleanup(uint32_t dwUnused);
void __stdcall InputHandleMinimapClick(struct D2UIMouseMsgStrc * pMsg);
// Handle congratz OK button hit-test; sets gCongratzOkClicked or clears click queues.
void __stdcall CongratzHandleOkButton(struct D2UIMouseMsgStrc * pMsg);
void __stdcall DrawCharacterPortrait();
uint32_t __stdcall DrawCongratz(uint32_t dwUnused);
void __stdcall ShowEndGameCutscene();
// Client network timeout checks; triggers ConnectionRefused on long waits or failed connects.
void __stdcall CheckConnectionTimeouts();
uint32_t __stdcall GameLoopFrame(uint32_t dwUnused);
eD2ClientAppMode __stdcall PfModesEnterGame();
// Register -lng command-line option handler (language file) via SCMD::SCmdRegisterArgument.
BOOL __stdcall RegisterCmdLineLngOption();
void __stdcall FreeLanguage();
void __fastcall NoOpIniConfig2(struct D2IniConfigStrc * pIni);
void __stdcall CheckAutomapCenterOnLoadThunk();
::CELLIST * __fastcall ConstructCelList(::CELLIST * pCellList);
// 1 internal function (defined in .cpp)

} // namespace D2Client::GAME::Game