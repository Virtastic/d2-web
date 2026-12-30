#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Record.h"
#include "Source/D2Client/Game/SCmd.h"
#include "Source/D2Client/Message.h"
#include "Source/D2Client/UI/Automap.h"
#include "Source/D2Client/UI/Draw.h"
#include "Source/D2Client/UI/Path.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Net/D2Net.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/Storm/H/stpl.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/ClientModeInGame.data.h"
#include "Source/D2Client/D2ClientRoot.h"
#include "Source/D2Client/Game/Game.data.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2MCPClient/D2MCPClient.h"
#include "Source/D2Headers/D2MaxPlayers.h"
#include "Source/Win32Posix/WideScreen.h"
#if defined(__EMSCRIPTEN__)
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/Game/SmoothFrames.h"
#include "Source/D2Client/UI/Text.h"
#include "Source/D2Client/UI/npcmenu.h"
#include "Source/Win32Posix/WebHost.h"
#endif

#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(D2IniConfigStrc * pD2IniConfig);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdUnknownArgCallback
#define D2_DEFINED_FN_pfnSCmdUnknownArgCallback
typedef int (__stdcall *pfnSCmdUnknownArgCallback)(char * szArg);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdErrorCallback
#define D2_DEFINED_FN_pfnSCmdErrorCallback
typedef int32_t (__stdcall *pfnSCmdErrorCallback)(uint32_t * pErrorInfo);
#endif
#ifndef D2_DEFINED_FN_WndProcB
#define D2_DEFINED_FN_WndProcB
typedef LRESULT (__stdcall *WndProcB)(HWND hWnd, uint32_t uMsg, WPARAM wParam, LPARAM lParam);
#endif
#ifndef D2_DEFINED_FN_fpGameLoopFunction
#define D2_DEFINED_FN_fpGameLoopFunction
typedef uint32_t (__stdcall *fpGameLoopFunction)(uint32_t nTickIndex);
#endif

namespace D2Client::ClientModeInGame {
eD2ClientAppMode gdwAppMode = APPMODE_SAVE;
} // namespace D2Client::ClientModeInGame
char * gpszDiabloIICaption = (char*)"Diablo II";
namespace D2Client::ClientModeInGame {
D2IniConfigStrc * D2IniData_client = 0;
} // namespace D2Client::ClientModeInGame
static uint32_t gbQServerRunning = 0;
static unsigned int gdwLastPacketActivityTick = {};
static uint32_t gnClientModeInitValue = 0;
static unsigned int gdwQServerStartTime = {};
static TSExportTableSync<::SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0> gQServerGameState;

namespace D2Client::ClientModeInGame {

fnAppModeRun * (__fastcall AppModeClientInit)(HMODULE hModule) {
    static fnAppModeRun gpfnClientAppModeRun = &D2Client::ClientModeInGame::AppModeClientReturnAppModeCaller;

    D2Common::Chat::Ignorelist::Init7();
    D2Game::GAME::Server::InitServer();
    *(HMODULE*)((char*)&gMCPGameListBuffer + 28672) = hModule;
    return &gpfnClientAppModeRun;
}

// Client app mode shutdown: close server/profiler logging.
void __stdcall AppModeClientShutdown() {
    D2Game::GAME::Server::ShutdownServer();
    D2Common::Logging::ProfCore::CloseProfCore();
}

int32_t __fastcall AppModeClientReturnAppModeCaller(D2IniConfigStrc * pD2IniConfig) {
    int32_t eAppMode = AppModeClientReturnAppMode(*(HMODULE*)((char*)&gMCPGameListBuffer + 28672), pD2IniConfig);
    return eAppMode;
}

void __fastcall SetScreenResolution(DWORD RequestedScreenModeMaybe) {

    DWORD dwScreenSize = D2gfx::D2GFX::GetResolutionMode();
    if (RequestedScreenModeMaybe == dwScreenSize) {
      return;
    }

    switch (RequestedScreenModeMaybe) {
      case 0:
        {
          UI::ui::ScreenSizeX = 0x280;
          UI::Inv::ScreenSizeY = 0x1e0;
          UI::Inv::nScreenMode = 0;
          break;
        }
      case 2:
        {
#if defined(__EMSCRIPTEN__)
          WebHost_TakeShape(WideScreen_Width(), TallScreen_Wanted());
#endif
          UI::ui::ScreenSizeX = WideScreen_Width();
          UI::Inv::ScreenSizeY = WideScreen_Height();
          UI::Inv::nScreenMode = 1;
          break;
        }
    }

    UI::SpellSel::WindowSizeX = UI::ui::ScreenSizeX;
    UI::ui::WindowSizeY = UI::Inv::ScreenSizeY - 0x28;
    D2Win::D2GFX::SetVideoMode(RequestedScreenModeMaybe);
    uint32_t nBorderType = UI::Path::DrawGetTypeOfBorder();
    UI::Path::TypeOfUiOverlayOverWorld(nBorderType);
    UI::Automap::CenterOnPlayer(1);
    UI::Draw::NoOpScreenMode(RequestedScreenModeMaybe);
    UI::ui::DrawRefreshNpcDialog(RequestedScreenModeMaybe);
}

#if defined(__EMSCRIPTEN__)
// What the original rebuilds when the video options change the resolution
// (SetScreenResolution), for another width or height of the same mode; and what was placed for the
// old size and stays is moved with the middle of the screen. Nothing is sent: the size is the
// client's.
void ApplyWidth() {
    const int nHeight = TallScreen_Wanted();
    const int nWidth = WideScreen_Clamp(WebHost_WantedWidth(), nHeight);
    if (nWidth == WideScreen_Width() && nHeight == WideScreen_Height()) {
      return;
    }
    if (D2gfx::D2GFX::GetResolutionMode() != 2) {
      WebHost_TakeShape(nWidth, nHeight);
      return;
    }
    // The list of mercenaries cannot be moved, and opening it again would tell the server: the
    // size is taken once it is closed.
    if (UI::npcmenu::IsMercListOpen()) {
      return;
    }
    const int nShift = (nWidth - WideScreen_Width()) / 2;
    const int nShiftY = (nHeight - WideScreen_Height()) / 2;
    GAME::SmoothFrames::Reset();  // it holds what was drawn where it no longer is
    WebHost_TakeShape(nWidth, nHeight);
    UI::ui::ScreenSizeX = nWidth;
    UI::SpellSel::WindowSizeX = nWidth;
    UI::Inv::ScreenSizeY = nHeight;
    UI::ui::WindowSizeY = nHeight - 0x28;
    D2gfx::D2GFX::ResizeWindow(2, TRUE);  // the window, and the renderer's surface
    UI::Path::TypeOfUiOverlayOverWorld(UI::Path::DrawGetTypeOfBorder());
    UI::Automap::CenterOnPlayer(1);
    UI::Text::CloseMessageUI();  // the message log, opened again at the new size
    UI::Text::Recentre(nShift);
    UI::npcmenu::Recentre(nShift, nShiftY);
    const int nMouseX = D2Client::Cursor::GetMouseX();
    const int nMouseY = D2Client::Cursor::GetMouseY();
    if (nMouseX >= nWidth || nMouseY >= nHeight) {
      D2Client::Cursor::SetMouseXY(nMouseX >= nWidth ? nWidth - 1 : nMouseX, nMouseY >= nHeight ? nHeight - 1 : nMouseY);
    }
}
#endif

uint32_t __stdcall WaitForQServerConnection(uint32_t dwUnused) {
    int32_t nState;
    uint8_t packetBuffer[512];
    if (geGameType == GAMETYPE_SINGLEPLAYER || geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      nState = D2gfx::D2GFX::EndCutSceneReturnSceneState();
      if (nState) {
        goto process_server_packets;
      }
    }

    DWORD dwNowTick;
    dwNowTick = GetTickCount();
    if (dwNowTick - gdwQServerStartTime > 0x2710) {
      GAME::Game::ConnectionRefused(6);
      gnClientModeInitValue = 1;
      D2GS_Connected = 0;
    } else {
      uint32_t nSize;
      nState = D2Net::SRC::Client::IsConnected();
      if (nState) {
        process_server_packets:
        nSize = D2Net::SRC::Client::ExtractPacketSizeFrom0xAE((char*)packetBuffer, 0x200);
        GAME::SCmd::SCmdConnectionState(packetBuffer, nSize);
        return (uint32_t)(D2GS_Connected != 0);
      }
    }

    return 1;
}

int __stdcall FreeQServer() {
    if (!gbQServerRunning) {
      return 0;
    }

    gbQServerRunning = 0;
    int uResult = D2Game::GAME::Server::FreeServer();
    return uResult;
}

int __stdcall InitCallback() {
    return gnClientModeInitValue;
}

BOOL __stdcall GameLoopFuncInitGame(uint32_t dwUnused) {
    if ((geGameType != GAMETYPE_SINGLEPLAYER && geGameType != GAMETYPE_SINGLEPLAYER_UNCAPPED) || !D2gfx::D2GFX::EndCutSceneReturnSceneState()) {
      int nInitResult = D2Net::Game::Server::CreateThreadClientSocketOrSingleplayer();
      if (!nInitResult) {
        GAME::Game::ConnectionRefused(6);
        gnClientModeInitValue = 1;
        D2GS_Connected = 0;
        return TRUE;
      }

      return nInitResult == 2;
    }

    return FALSE;
}

// pfModes_StartServer: create/init QServer, connect to server, run MessageGameLoop for required user action; sets player count and globals.
eD2ClientAppMode __stdcall QServerStartServer() {
    static int gInterfaceConfig1;

    D2GS_Connected = 0;
    if (geGameType == GAMETYPE_SINGLEPLAYER) {
      D2Net::Game::Server::QServerCreateAndInit(CONNECTIONTYPE_SINGLEPLAYER, GAMETYPE_SINGLEPLAYER_UNCAPPED);
      D2Net::SRC::Client::ConnectToServer(CONNECTIONTYPE_SINGLEPLAYER, nullptr);
      _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFuncInitGame);
      D2Net::Game::Server::SetUseQServerHack(0);
      D2Game::GAME::Server::QServerSetGlobalInstance(&gQServerGameState, &gInterfaceConfig1);
      gbQServerRunning = 1;
      D2Game::GAME::Server::QServerInitServerState();
    } else if (geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      D2Net::Game::Server::QServerCreateAndInit(CONNECTIONTYPE_SINGLEPLAYERUNCAPPED, GAMETYPE_SINGLEPLAYER_UNCAPPED);
      D2Net::SRC::Client::ConnectToServer(CONNECTIONTYPE_SINGLEPLAYERUNCAPPED, nullptr);
      _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFuncInitGame);
      D2Net::Game::Server::SetUseQServerHack(0);
      D2Game::GAME::Server::QServerSetGlobalInstance(&gQServerGameState, &gInterfaceConfig1);
      gbQServerRunning = 1;
      D2Game::GAME::Server::QServerInitServerState();
    } else if (geGameType == GAMETYPE_BNET_INTERNAL) {
      D2Net::SRC::Client::ConnectToServer(CONNECTIONTYPE_SERVER, string_IpaddressGameserverBattlenet);
      _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFuncInitGame);
    } else if (geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_LAN_HOST) {
      D2Net::Game::Server::QServerCreateAndInit(CONNECTIONTYPE_SERVER, GAMETYPE_SINGLEPLAYER_UNCAPPED);
      D2Net::Game::Server::SetPlayersCount(D2_MAX_PLAYERS);
      D2Net::Game::Server::SetUseQServerHack(0);
      D2Net::SRC::Client::ConnectToServer(CONNECTIONTYPE_SERVER, string_IpAddressTcpIp);
      _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFuncInitGame);
      D2Game::GAME::Server::QServerSetGlobalInstance(&gQServerGameState, &gInterfaceConfig1);
      gbQServerRunning = 1;
      D2Game::GAME::Server::QServerInitServerState();
    } else {
      D2Net::SRC::Client::ConnectToServer(CONNECTIONTYPE_SERVER, string_IpAddressTcpIp);
      _Message::MessageGameLoop((::fpGameLoopFunction)GameLoopFuncInitGame);
    }

    gdwQServerStartTime = GetTickCount();
    gnClientModeInitValue = 0;
    _Message::MessageGameLoop((::fpGameLoopFunction)WaitForQServerConnection);
    eD2ClientAppMode eAppMode = GetCurrentAppMode();
    return eAppMode;
}

uint32_t __stdcall WaitForServerShutdown(uint32_t dwUnused) {
    uint8_t packetBuffer[512];
    D2gfx::D2GFX::EndCutSceneReturnSceneState();
    if (geGameType == GAMETYPE_SINGLEPLAYER || geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED) {
      D2Game::GAME::Server::HandleAnyIncomingPacket();
    }

    uint32_t nSize = D2Net::SRC::Client::ExtractPacketSizeFrom0xAE((char*)packetBuffer, 0x200);
    GAME::SCmd::SCmdConnectionState(packetBuffer, nSize);
    DWORD dwNowTick = GetTickCount();
    if (dwNowTick - gdwLastPacketActivityTick > 10000) {
      return 1;
    }

    return (uint32_t)!D2GS_Connected;
}

// pfModes_ShutdownServer: run MessageGameLoop while shutting down, free QServer, send 0xB0 to clients.
eD2ClientAppMode __stdcall QServerShutdownServer() {
    gdwLastPacketActivityTick = GetTickCount();
    _Message::MessageGameLoop((::fpGameLoopFunction)WaitForServerShutdown);
    D2Net::SRC::Client::ShutdownConnection();
    if (geGameType == GAMETYPE_SINGLEPLAYER || geGameType == GAMETYPE_SINGLEPLAYER_UNCAPPED || geGameType == GAMETYPE_OBNET_HOST || geGameType == GAMETYPE_LAN_HOST) {
      D2Net::Game::Server::QServerFreeAndSend0xB0ToEveryone();
    }

    eD2ClientAppMode eAppMode = GetCurrentAppMode();
    return eAppMode;
}

void StaticInitGpszDiabloIICaptionCopy() {

}

} // namespace D2Client::ClientModeInGame