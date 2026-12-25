// Runs the game's static initialisers, in order, before main. Every one of them has to run: a lock or a list head it sets up is used by the first call that needs it
// (EnqueueFormattedLogMessage reads address 4 when the message queue's list was never set).
// They are called here from one prioritised constructor.

#include "Source/globals/globals.h"
#include "Source/Bnclient/SRP/SRP.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Storm/Source/SSystem.h"
#include "3rdparty/crashy/src/Utils.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Hell/D2HellRoot.h"
#include "Source/Bnclient/BnDownload.h"
#include "Source/Bnclient/BnSend.h"
#include "Source/Bnclient/Bnet.h"
#include "Source/Bnclient/Cache.h"
#include "Source/D2CMP/Src/CelCmp.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/UI/Chat.h"
#include "Source/D2Client/UI/CmdTbl.h"
#include "Source/D2Client/UI/Inv.h"
#include "Source/D2Client/UI/QuestLog.h"
#include "Source/D2Client/UI/Text.h"
#include "Source/D2Client/UI/Trade.h"
#include "Source/D2Client/UI/npcmenu.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/UI/ShowItems.h"
#include "Source/D2Client/Unit/Monster.h"
#include "Source/D2Common/Drlg/Preset.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Game/Game/Task.h"
#include "Source/D2Game/Objects/Objects.h"
#include "Source/D2Game/Unit/SUnit.h"
#include "Source/D2Launch/Src/CharSel.h"
#include "Source/D2Win/Src/D2WinFont.h"
#include "Source/D2gfx/Src/D2GFX.h"
#include "Source/Storm/Source/SCMD.h"
#include "Source/Storm/Source/SComp.h"
#include "Source/Storm/Source/SEVT.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SFile.h"
#include "Source/Storm/WindowHandle.h"

extern "C" __attribute__((constructor(200))) void D2RunCppStaticInitializers() {
    Fog::Src::LogManager::StaticInitGLogMessageQueueCS();
    Fog::Src::LogManager::StaticInitGLogFileCS();
    Storm::Source::SFile::StaticInitGMpqArchiveList();
    Storm::Source::SFile::StaticInitGSFileAsyncReqQueue();
    Storm::Source::SFile::StaticInitSFileCriticalSection();
    Storm::Source::SFile::StaticInitGSFileOpenFileList();
    Storm::Source::SFile::StaticInitGSFileAudioStreamList();
    Storm::Source::SFile::StaticInitGSFileStreamRecordList();
    Storm::Source::SFile::StaticInitLzwCriticalSection();
    Storm::Source::SSystem::StaticInitSSystem();
    Storm::Source::SErr::StaticInitGStormErrorCallbackList();
    Storm::Source::SComp::StaticInitSCompCriticalSection();
    Storm::WindowHandle::StaticInitGWndTrackingList();
    Storm::Source::SEVT::StaticInitGSevtBreakCmdList();
    Storm::Source::SEVT::StaticInitSEvtCriticalSection();
    D2Launch::CharSel::StaticInitBetaRealmNames();
    D2Multi::ChatDlg::StaticInitChatMultiplayerUIActive();
    D2Multi::ChatDlg::StaticInitGbChatLobbyInitialize();
    D2Client::ClientModeInGame::StaticInitGpszCmdLineCaptionStr();
    D2Client::ClientModeInGame::StaticInitGpszDiabloIICaptionCopy();
    D2Client::UI::ui::StaticInitStoredTooltipText();
    D2Client::UI::ui::StaticInitGU16ImmunityStringBuffer1();
    D2Client::UI::ui::StaticInitGU16ImmunityStringBuffer2();
    D2Client::UI::ui::StaticInitGnMonsterHealthBarValue();
    D2Client::UI::ui::StaticInitWindowSizeX();
    D2Client::UI::ui::StaticInitWindowSizeY();
    D2Client::UI::CmdTbl::StaticInitEmpty();
    D2Client::UI::CmdTbl::StaticInitGwKeyNameBuffer();
    D2Client::UI::Chat::StaticInitGwszChatInputText();
    D2Client::UI::Chat::StaticInitGaChatHistoryBuffer();
    D2Client::UI::Chat::StaticInitGwcIMECompositionString();
    D2Client::UI::Chat::StaticInitGwcImeCompositionBuffer();
    D2Client::UI::Inv::StaticInitGpInvRecipeScrollImage();
    D2Client::UI::Text::StaticInitGnTextBoxExclusionX();
    D2Client::UI::QuestLog::StaticInitGaQuestLogPanelRects();
    D2Client::UI::QuestLog::StaticInitGQuestLog();
    D2Client::UI::ui::StaticInitGnUICtrlConfigScrollPosition();
    D2Client::UNIT::Monster::StaticInitGnMonsterUniqueNameBuffer();
    D2Client::UI::npcmenu::StaticInitGNpcMenuConfirmDialogStrings();
    D2Client::UI::Trade::StaticInitGwszTradePartnerName();
    D2Client::UI::ShowItems::StaticInitGaGroundItemLabels();
    D2Client::UI::ShowItems::StaticInitRegisterEmptyFini();
    D2gfx::D2GFX::StaticInitGpszWindowClassName();
    D2gfx::D2GFX::StaticInitWindowClassName();
    D2gfx::D2GFX::StaticInitGpszWindowTitle();
    D2Win::Src::D2WinFont::StaticInitDisplayedTooltip();
    D2Win::Src::D2WinFont::StaticInitGwFontHeightDefault();
    D2Win::Src::D2WinFont::StaticInitGnFontTableCharWidthCache();
    //
    D2Hell::StaticInitGFaultHandlerList();
    Bnclient::Bnet::StaticInitBnetLogCriticalSection();
    Bnclient::Cache::StaticInitCacheCriticalSection();
    Bnclient::BnSend::StaticInitGpBNetNewsCache();
    Bnclient::BnDownload::StaticInitBnDownloadCriticalSection();
    Bnclient::SRP::GlobalInit();
    D2Game::GAME::Server::StaticInitFramesTimeBetweenFrames();
    D2Game::Objects::StaticInitGaObjectSpawnOffsetTables();
    D2Game::UNIT::SUnit::StaticInitGnSeedCounter();
    D2Game::GAME::Task::StaticInitGameTaskCriticalSection();
    D2Game::GAME::Task::StaticInitTaskQueueCriticalSections();
    D2Common::Drlg::Preset::StaticInitDrlgFileCriticalSection();
    Storm::Source::StaticInitGStormCmdListBackslash();
    Storm::Source::StaticInitGStormCmdListSlash();
    Fog::_3rdparty::crashy::StaticInitS_mainThread();
}
