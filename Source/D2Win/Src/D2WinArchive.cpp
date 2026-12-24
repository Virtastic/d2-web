#include "Source/D2Win/Src/D2WinArchive.h"
#include "Source/D2CMP/D2CMP.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Win/DC6.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Win/D2Win.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Launch/Src/MainMenus.data.h"
#include "Source/Win32Posix/WideScreen.h"

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

namespace D2Win::Src::D2WinArchive {

DC6 * __fastcall ImageLoadDC6(char * szFilename, BOOL bUseDccExtension) {
    char szFullPath[260];
    strcpy(szFullPath, szFilename);
    strcat(szFullPath, D2CMP::SRC::SpriteCache::ImageReturnImageExtension(bUseDccExtension));
    DC6* pOutDC6;
    DC6* pRawArchiveData = (DC6*)D2Hell::D2FileAllocAndLoadD2File(nullptr, szFullPath, nullptr, ".\\Src\\D2WinArchive.cpp", 0x41);
    D2CMP::SRC::CelCmp::FixupPointersAndPrepare(pRawArchiveData, &pOutDC6, ".\\Src\\D2WinArchive.cpp", 0x42, -1, nullptr);
    WideScreen_PictureLoaded(szFilename, pOutDC6);
    return pOutDC6;
}

void __fastcall ImageFreeImage(DC6 * pDC6) {
    D2CMP::SRC::CelCmp::DeleteCellFile(pDC6);
    if (!pDC6) {
      return;
    }

    D2_FREE_AT(pDC6, ".\\Src\\D2WinArchive.cpp", 0x5c);
}

BOOL MessageBoxAInsertExpansionDisc() {
    UINT uType = 0x31;
    char* lpCaption = "Diablo II";
    char* lpText = "Insert Expansion Disc";
    int nMsgBoxResult = MessageBoxA(D2gfx::D2GFX::GetHwnd(), lpText, lpCaption, uType);
    return (uint32_t)(nMsgBoxResult == 1);
}

BOOL __stdcall MessageBoxAInsertPlayDisc() {
    UINT uType = 0x31;
    char* lpCaption = "Diablo II";
    char* lpText = "Insert Play Disc";
    int nMsgBoxResult = MessageBoxA(D2gfx::D2GFX::GetHwnd(), lpText, lpCaption, uType);
    return (uint32_t)(nMsgBoxResult == 1);
}

BOOL __stdcall MPQLoadAllDataMpqFiles() {
    D2WinArchive::MPQ_d2data = D2Hell::ArchiveLoadMPQ("d2data.mpq", 0, nullptr, 1000);
    MPQ_d2sfx = D2Hell::ArchiveLoadMPQ("d2sfx.mpq", 0, nullptr, 1000);
    MPQ_d2speech = D2Hell::ArchiveLoadMPQ("d2speech.mpq", 0, nullptr, 1000);
    MPQ_d2delta = D2Hell::ArchiveLoadMPQ("d2delta.mpq", 0, nullptr, 1000);
    MPQ_d2kfixup = D2Hell::ArchiveLoadMPQ("d2kfixup.mpq", 0, nullptr, 1000);
    D2WinArchive::MPQ_patch_d2 = D2Hell::ArchiveLoadMPQ("patch_d2.mpq", 0, nullptr, 5000);
    D2WinArchive::MPQ_d2exp = D2Hell::ArchiveLoadMPQ("d2exp.mpq", 0, nullptr, 3000);
    BOOL bDirectMode = Fog::Source::SFile::GetUseDirectCommand();
    if (!bDirectMode) {
      if (D2WinArchive::MPQ_d2data && MPQ_d2sfx && MPQ_d2speech) {
        bDirectMode = Fog::D2CheckExpansionGame();
        if (!bDirectMode) {
          return 1;
        }
        if (D2WinArchive::MPQ_d2exp) {
          return 1;
        }
      }

      return 0;
    } else {
      return 1;
    }
}

D2PoolManagerStrc * __stdcall GetMemoryPool() {
    return nullptr;
}

uint32_t __stdcall GetArchiveHandle() {
    char szInstallPath[260];
    Fog::Source::SFile::GetInstallPath(szInstallPath, 0x104);
    Storm::Source::SSTR::SStrPack(szInstallPath, "d2char.mpq", sizeof(szInstallPath));
    DWORD dwAttribs = GetFileAttributesA(szInstallPath);
    if (dwAttribs != -1) {
      return 0;
    }

    Storm::Source::SSTR::SStrCopy(szInstallPath, "d2char.mpq", sizeof(szInstallPath));
    dwAttribs = GetFileAttributesA(szInstallPath);
    if (dwAttribs != -1) {
      return 0;
    }

    BOOL bFileNotFound = Fog::Source::SFile::GetUseDirectCommand();
    return (uint32_t)!bFileNotFound;
}

BOOL __fastcall MPQLoadVideoMpqFiles(::fpRequiredUserAction nfpRequiredUserAction, int32_t nZero, BOOL bExpansion) {
    BOOL bDirectMode = Fog::Source::SFile::GetUseDirectCommand();
    if (bDirectMode) {
      nfpRequiredUserAction = 0;
    }
    if (bExpansion) {
      MPQ_d2Xvideo = D2Hell::ArchiveLoadMPQ("d2Xvideo.mpq", nZero, nfpRequiredUserAction, 1000);
      if (!MPQ_d2Xvideo) {
        return 0;
      }
    } else {
      MPQ_d2video = D2Hell::ArchiveLoadMPQ("d2video.mpq", nZero, nfpRequiredUserAction, 1000);
      if (!MPQ_d2video) {
        return 0;
      }
    }

    return 1;
}

void __stdcall MPQUnloadAllMediaMpqFiles() {
    if (MPQ_d2music) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2music);
      MPQ_d2music = 0;
    }
    if (MPQ_d2char) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2char);
      MPQ_d2char = 0;
    }
    if (MPQ_d2video) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2video);
      MPQ_d2video = 0;
    }
    if (MPQ_d2Xmusic) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2Xmusic);
      MPQ_d2Xmusic = 0;
    }
    if (MPQ_d2Xtalk) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2Xtalk);
      MPQ_d2Xtalk = 0;
    }
    if (!MPQ_d2Xvideo) {
      return;
    }

    D2Hell::ArchiveFreeMpqFile(MPQ_d2Xvideo);
    MPQ_d2Xvideo = 0;
}

void __stdcall MPQUnloadAllDataMpqFiles() {
    if (D2WinArchive::MPQ_d2data) {
      D2Hell::ArchiveFreeMpqFile(D2WinArchive::MPQ_d2data);
      D2WinArchive::MPQ_d2data = 0;
    }
    if (MPQ_d2speech) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2speech);
      MPQ_d2speech = 0;
    }
    if (MPQ_d2sfx) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2sfx);
      MPQ_d2sfx = 0;
    }
    if (MPQ_d2delta) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2delta);
      MPQ_d2delta = 0;
    }
    if (MPQ_d2kfixup) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2kfixup);
      MPQ_d2kfixup = 0;
    }
    if (D2WinArchive::MPQ_d2exp) {
      D2Hell::ArchiveFreeMpqFile(D2WinArchive::MPQ_d2exp);
      D2WinArchive::MPQ_d2exp = 0;
    }
    if (MPQ_d2Xmusic) {
      D2Hell::ArchiveFreeMpqFile(MPQ_d2Xmusic);
      MPQ_d2Xmusic = 0;
    }
    if (D2WinArchive::MPQ_patch_d2) {
      D2Hell::ArchiveFreeMpqFile(D2WinArchive::MPQ_patch_d2);
      D2WinArchive::MPQ_patch_d2 = 0;
    }

    MPQUnloadAllMediaMpqFiles();
}

BOOL __fastcall MPQLoadAllMediaMpqFiles(::fpRequiredUserAction fpInsertPlayCd, ::fpRequiredUserAction fpInsertExpansionCd, int32_t nZero, D2IniConfigStrc * D2IniData) {
    if (Fog::Source::SFile::GetUseDirectCommand()) {
      fpInsertPlayCd = 0;
      fpInsertExpansionCd = 0;
    }

    MPQ_d2Xvideo = 0;
    BOOL bLoaded;
    if (!Fog::D2CheckExpansionGame() || D2IniData && !D2IniData->pTrueFunction()) {
      MPQ_d2char = D2Hell::ArchiveLoadMPQ("d2char.mpq", nZero, fpInsertPlayCd, 1000);
      MPQ_d2music = D2Hell::ArchiveLoadMPQ("d2music.mpq", nZero, fpInsertPlayCd, 1000);
      MPQ_d2Xmusic = 0;
      MPQ_d2Xtalk = 0;
      bLoaded = MPQ_d2char && MPQ_d2music;
    } else {
      MPQ_d2char = D2Hell::ArchiveLoadMPQ("d2char.mpq", 0, fpInsertPlayCd, 1000);
      MPQ_d2music = D2Hell::ArchiveLoadMPQ("d2music.mpq", 0, fpInsertPlayCd, 1000);
      MPQ_d2Xmusic = D2Hell::ArchiveLoadMPQ("d2Xmusic.mpq", nZero, fpInsertExpansionCd, 3000);
      MPQ_d2Xtalk = D2Hell::ArchiveLoadMPQ("d2Xtalk.mpq", nZero, fpInsertExpansionCd, 3000);
      MPQ_d2Xvideo = D2Hell::ArchiveLoadMPQ("d2Xvideo.mpq", nZero, fpInsertExpansionCd, 3000);
      bLoaded = MPQ_d2char && MPQ_d2music && MPQ_d2Xmusic && MPQ_d2Xtalk && MPQ_d2Xvideo;
    }

    if (!bLoaded) {
      MPQUnloadAllMediaMpqFiles();
      return 0;
    }

    return 1;
}

} // namespace D2Win::Src::D2WinArchive