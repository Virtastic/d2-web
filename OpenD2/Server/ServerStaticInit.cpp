// The dedicated server's static initialisers: those of OpenD2/d2_static_init.cpp that belong to a module
// the server links, in the same order. That file says why every one must run.

#include "Source/globals/globals.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Storm/Source/SSystem.h"
#include "3rdparty/crashy/src/Utils.h"
#include "Source/D2Hell/D2HellRoot.h"
#include "Source/D2CMP/Src/CelCmp.h"
#include "Source/D2Common/Drlg/Preset.h"
#include "Source/D2Game/Game/Server.h"
#include "Source/D2Game/Game/Task.h"
#include "Source/D2Game/Objects/Objects.h"
#include "Source/D2Game/Unit/SUnit.h"
#include "Source/Storm/Source/SCMD.h"
#include "Source/Storm/Source/SComp.h"
#include "Source/Storm/Source/SEVT.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SFile.h"
#include "Source/Storm/WindowHandle.h"

extern "C" __attribute__((constructor(200))) void D2RunServerStaticInitializers() {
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
    D2Hell::StaticInitGFaultHandlerList();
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
