#include "Source/D2Client/Game/Record.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Game/Record.data.h"
#include "Source/D2Headers/D2Arch.h"

// Record.dr1 holds 16-byte entries {nGameIndex, uMsg, wParam, lParam}, the 32-bit
// D2GameRecordEntryStrc. A 64-bit build keeps that file layout and converts at the file boundary:
// the recorded messages (keys, chars, mouse, WM_COMMAND, WM_CLOSE) carry 32-bit wParam/lParam
// values, and a control HWND in WM_COMMAND's lParam is a 32-bit handle sign-extended, as on WOW64.
struct D2GameRecordFileEntryStrc {
    int32_t nGameIndex;
    uint32_t uMsg;
    uint32_t wParam;
    int32_t lParam;
};
static_assert(sizeof(D2GameRecordFileEntryStrc) == 0x10, "D2GameRecordFileEntryStrc: the 16-byte Record.dr1 entry");

static void RECORD_WriteBlock(HANDLE hFile, D2GameRecordStrc * pBlock, DWORD * pdwBytesWritten) {
    D2GameRecordFileEntryStrc aFileEntries[500];
    for (int i = 0; i < pBlock->nEntrySize; i++) {
      aFileEntries[i].nGameIndex = pBlock->pEntry[i].nGameIndex;
      aFileEntries[i].uMsg = pBlock->pEntry[i].uMsg;
      aFileEntries[i].wParam = (uint32_t)pBlock->pEntry[i].wParam;
      aFileEntries[i].lParam = (int32_t)pBlock->pEntry[i].lParam;
    }

    WriteFile(hFile, aFileEntries, (DWORD)(pBlock->nEntrySize * sizeof(D2GameRecordFileEntryStrc)), pdwBytesWritten, nullptr);
}

static void RECORD_ReadBlock(HANDLE hFile, D2GameRecordStrc * pBlock, int nEntries, DWORD * pdwBytesRead) {
    D2GameRecordFileEntryStrc aFileEntries[500];
    ReadFile(hFile, aFileEntries, (DWORD)(nEntries * sizeof(D2GameRecordFileEntryStrc)), pdwBytesRead, nullptr);
    for (int i = 0; i < nEntries; i++) {
      pBlock->pEntry[i].nGameIndex = aFileEntries[i].nGameIndex;
      pBlock->pEntry[i].uMsg = aFileEntries[i].uMsg;
      pBlock->pEntry[i].wParam = (WPARAM)aFileEntries[i].wParam;
      pBlock->pEntry[i].lParam = (LPARAM)aFileEntries[i].lParam;
    }
}

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

static D2GameRecordStrc * gpCurrentGameRecord = (D2GameRecordStrc *)&gsGameRecordContext;
D2GameRecordStrc gsGameRecordContext = {};
namespace D2Client::GAME::Record {
pfnFaultError CleanUpFn = (pfnFaultError)0;
} // namespace D2Client::GAME::Record
static D2GameRecordFileHeaderStrc gGameRecordHeader = {};
namespace D2Client::GAME::Record {
uint32_t NotRecording = 0;
BOOL SettedUp = 0;
BOOL gbIsRecording = 0;
BOOL gbIsPlaybackActive = 0;

void __stdcall AllocGameRecord() {
    D2GameRecordStrc* pRecord = D2_NEW_AT(D2GameRecordStrc, ".\\GAME\\Record.cpp", 0x35);
    pRecord->nEntrySize = 0;
    pRecord->nPlaybackIndex = 0;
    gpCurrentGameRecord->pNext = pRecord;
    pRecord->pNext = 0;
    gpCurrentGameRecord = pRecord;
}

void __stdcall AddGameEntry(uint32_t uMsg, WPARAM wParam, LPARAM lParam) {
    if (gpCurrentGameRecord->nEntrySize >= 500) {
      AllocGameRecord();
    }

    D2GameRecordEntryStrc* pEntry = gpCurrentGameRecord->pEntry + gpCurrentGameRecord->nEntrySize;
    gpCurrentGameRecord->nEntrySize++;
    int32_t nGameIndex = Game::GetEntryIndex();
    pEntry->nGameIndex = nGameIndex;
    pEntry->uMsg = uMsg;
    pEntry->wParam = wParam;
    pEntry->lParam = lParam;
}

// Game-record WndProc filter: if recording is active (SettedUp != 0), accepts WM_CLOSE (0x10), WM_KEYDOWN
// (0x100), WM_KEYUP (0x101), WM_CHAR (0x102), WM_COMMAND (0x111), and mouse button/move messages
// (0x200–0x205), forwarding them to AddGameEntry for playback recording. All other messages are silently
// dropped.
void __fastcall HandleWinProcMsg(uint32_t uMsg, WPARAM wParam, LPARAM lParam) {
    if (SettedUp) {
      switch (uMsg) {
        case 0x100:
        case 0x200:
          AddGameEntry(uMsg, wParam, lParam);
          return;
        case 0x10:
        case 0x101:
        case 0x102:
        case 0x111:
        case 0x201:
        case 0x202:
        case 0x204:
        case 0x205:
          AddGameEntry(uMsg, wParam, lParam);
          break;
      }
    }
}

void __stdcall SaveGameRecordToFile() {
    D2GameRecordFileHeaderStrc sHeader;
    DWORD dwBytesWritten;
    HANDLE hFile = CreateFileA("Record.dr1", 0x40000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 2, 0x80, nullptr);
    D2GameRecordStrc* pBlock = &gsGameRecordContext;
    sHeader.nVersion = 1;
    sHeader.nBlockCount = 1;
    while (pBlock->pNext) {
      ++sHeader.nBlockCount;
      pBlock = pBlock->pNext;
    }

    sHeader.nLastBlockEntries = pBlock->nEntrySize - 500 + sHeader.nBlockCount * 500;
    sHeader.nStepCount = Game::GetEntryIndex();
    sHeader.dwSeed = D2Common::DUNGEON::Dungeon::GetInitSeedFromAct(Game::sgpDrlgAct);
    uint32_t dwHeaderSize = 0x14;
    WriteFile(hFile, (LPCVOID)&dwHeaderSize, 4, &dwBytesWritten, (LPOVERLAPPED)0x0);
    WriteFile(hFile, (LPCVOID)&sHeader, 0x14, &dwBytesWritten, (LPOVERLAPPED)0x0);
    pBlock = &gsGameRecordContext;
    do {
      RECORD_WriteBlock(hFile, pBlock, &dwBytesWritten);
      pBlock = pBlock->pNext;
    } while (pBlock);

    CloseHandle(hFile);
}

// Loads a game recording from "Record.dr1": opens the file, reads the header (size + 0x14-byte context
// block), validates the magic word (must equal 0x00000001), then reads gnGameRecordCount blocks of up to 500
// entries each into a linked list of D2GameRecordStrc buffers allocated from Fog heap. On magic mismatch,
// clears IsRecording/IsPlaybackActive and closes the file.
void __stdcall LoadGameRecordFromFile() {
    D2GameRecordStrc* pBlock;
    int nBlockIndex;
    uint32_t dwHeaderSize;
    DWORD dwBytesRead;
    HANDLE hFile = CreateFileA("Record.dr1", 0x80000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 3, 0x80, nullptr);
    ReadFile(hFile, &dwHeaderSize, 4, &dwBytesRead, (LPOVERLAPPED)0x0);
    ReadFile(hFile, &gGameRecordHeader, 0x14, &dwBytesRead, (LPOVERLAPPED)0x0);
    if (gGameRecordHeader.nVersion != 1) {
      gbIsRecording = 0;
      gbIsPlaybackActive = 0;
    } else {
      for (nBlockIndex = 0; nBlockIndex < gGameRecordHeader.nBlockCount; nBlockIndex++) {
        if (nBlockIndex) {
          pBlock = D2_NEW_AT(D2GameRecordStrc, ".\\GAME\\Record.cpp", 0x35);
          pBlock->nEntrySize = 0;
          pBlock->nPlaybackIndex = 0;
          gpCurrentGameRecord->pNext = pBlock;
          pBlock->pNext = 0;
          gpCurrentGameRecord = pBlock;
        }
        if (gGameRecordHeader.nLastBlockEntries <= 0x1f4) {
          gsGameRecordContext.nEntrySize = gGameRecordHeader.nLastBlockEntries;
          if (nBlockIndex + 1 != gGameRecordHeader.nBlockCount) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x100);
            exit(-1);
          }
        } else {
          gsGameRecordContext.nEntrySize = 500;
        }

        RECORD_ReadBlock(hFile, gpCurrentGameRecord, gsGameRecordContext.nEntrySize, &dwBytesRead);
      }

      gpCurrentGameRecord = &gsGameRecordContext;
    }

    CloseHandle(hFile);
}

void __stdcall FreeGameRecord() {
    D2GameRecordStrc* pRecord = gsGameRecordContext.pNext;
    while (pRecord) {
      D2GameRecordStrc* pMemoryToFree = pRecord;
      pRecord = pRecord->pNext;
      D2_FREE_AT(pMemoryToFree, ".\\GAME\\Record.cpp", 0x120);
    }
}

void __fastcall ReplayRecordedWindowMessage(D2GameRecordEntryStrc * pIndex) {
    // Frame slots -12..-4 are ONE object: &nOutResult1 is passed out and the callee reaches the rest by byte
    // offset.
    struct __frame0_t {
      BOOL nOutResult1;
      LRESULT nOutResult2;
    };
    __frame0_t __frame0;
    __frame0.nOutResult1 = 0;
    __frame0.nOutResult2 = 0;
    int32_t nEntryIndex = Game::GetEntryIndex();
    if (pIndex->nGameIndex != nEntryIndex) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x12a);
      exit(-1);
    }

    LRESULT* pOutResult2 = &__frame0.nOutResult2;
    BOOL* pOutResult1 = &__frame0.nOutResult1;
    Storm::WindowHandle::SMsgDispatchMessage(D2gfx::D2GFX::GetHwnd(), pIndex->uMsg, pIndex->wParam, pIndex->lParam, pOutResult1, pOutResult2);
}

void __stdcall InitRecording() {
    if (NotRecording) {
      NotRecording = 0;
      return;
    }

    gbIsRecording = 1;
    LoadGameRecordFromFile();
    D2Game::GAME::Server::SetForcedGameSeed(gGameRecordHeader.dwSeed);
}

BOOL __stdcall IsNotRecording() {
    return NotRecording;
}

void __stdcall CallCloseRecordingFunc(LPCSTR szFile, int nLine, LPCSTR szExpression) {
    SaveGameRecordToFile();
    if (!CleanUpFn) {
      return;
    }

    (*CleanUpFn)(szFile, nLine, szExpression);
}

void __stdcall SetCleanupFunc() {
    SettedUp = 1;
    CleanUpFn = D2Hell::RegisterExitFunc(CallCloseRecordingFunc);
}

void __stdcall SetPlaybackActive() {
    gbIsPlaybackActive = 1;
}

BOOL __stdcall IsRecording() {
    return gbIsRecording;
}

BOOL __stdcall IsPlaybackActive() {
    return gbIsPlaybackActive;
}

void __stdcall StopRecordingSetFlags() {
    if (gbIsRecording) {
      gbIsRecording = 0;
      return;
    }

    NotRecording = 1;
}

// Playback driver called each game step. While IsPlaybackActive and the record list is valid, it reads the
// current entry index (GetEntryIndex), replays all pending D2GameRecordEntryStrc entries whose nGameIndex <=
// current index via ReplayRecordedWindowMessage, advances the read cursor, and chains to the next block in
// the linked list when a block is exhausted. Stops playback when all recorded entries have been consumed.
void __stdcall RecordCurrentStep() {
    D2GameRecordStrc* pBlock;
    if (!(gbIsPlaybackActive && gpCurrentGameRecord)) {
      return;
    }

    int32_t nEntryIndex = Game::GetEntryIndex();
    if (nEntryIndex >= gGameRecordHeader.nStepCount) {
      gbIsPlaybackActive = 0;
      return;
    }

    int nPlaybackPos = gpCurrentGameRecord->nPlaybackIndex;
    if (nPlaybackPos >= 500) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x189);
      exit(-1);
    }
    if (!(gpCurrentGameRecord->pNext || gpCurrentGameRecord->nEntrySize != nPlaybackPos)) {
      return;
    }

    D2GameRecordEntryStrc* pEntry = gpCurrentGameRecord->pEntry + nPlaybackPos;
    if (pEntry->nGameIndex > nEntryIndex) {
      return;
    }

    while (true) {
      ReplayRecordedWindowMessage(pEntry);
      pBlock = gpCurrentGameRecord;
      gpCurrentGameRecord->nPlaybackIndex++;
      if (!pBlock->pNext && pBlock->nEntrySize == pBlock->nPlaybackIndex) {
        break;
      }
      if (pBlock->nPlaybackIndex >= 500) {
        pBlock = pBlock->pNext;
        gpCurrentGameRecord = pBlock;
      }
      if (!pBlock) {
        return;
      }

      pEntry = pBlock->pEntry + pBlock->nPlaybackIndex;
      if (pEntry->nGameIndex > nEntryIndex) {
        return;
      }
    }
}

} // namespace D2Client::GAME::Record

