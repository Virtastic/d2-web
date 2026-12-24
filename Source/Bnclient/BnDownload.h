#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ArchiveStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) D2BnetDownloadStateStrc {
    uint16_t nSendSize; // size of packet to send (*pDownloadCtx)
    uint8_t byProtocolVersionLo;
    uint8_t byProtocolVersionHi;
    uint32_t dwPlatformId;
    uint32_t dwProductId;
    uint32_t dwAdBannerId;
    uint32_t dwAdBannerExt;
    uint32_t dwStartPosition; // BNFTP start position: the cached file size to resume from (byte 0x14)
    FILETIME ftFileTime;
    char szFileName[260];
    char szOutputPath[260]; // output file path buffer (byte 0x124)
    int dwRequestId; // request id 0x80000001-3 or the SID_GETFILETIME id -0x7ffffffe
    int dwDownloadFlags; // download flags (2=direct recv)
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2BnFtpFileHeaderStrc {
    uint8_t field_0x0;
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint32_t dwFileSize;
    uint32_t dwAdBannerId;
    uint32_t dwAdBannerExt;
    FILETIME ftFileTime;
    char szFileName[0];
}; D2_PACKED_END

struct SID_C2S_ExtraWork {
    uint16_t wGameType;
    uint16_t wLength; // set to 4, then the ExtraWork callback may grow it
    uint8_t abWorkData[4096];
};

// The ad record queued to the message queue as event 3.
struct D2BnAdInfoStrc {
    uint32_t nAdId;
    uint32_t nExtension;
    char * szFileName;
    char * szUrl;
    void * pData;
    int32_t nDataSize;
};

namespace Bnclient::BnDownload {

void __stdcall SetCancelFlag();
uint32_t __stdcall HasActiveDownloads();
void __fastcall ResetState(uint32_t nResetValue);
int __stdcall GetProgress();
int __fastcall SetPatchFilename(char * szText);
// Processes BNet prepatch.lst from downloaded MPQ archive - executes patches, extracts files, launches updates
int __fastcall ProcessPrepatchList(int * pResultOut);
int __fastcall ApplyPrepatch(BOOL * pbPatcherLaunched);
uint32_t __stdcall BnetDownloadFileII(void * lpThreadParam);
void __fastcall InitiateFileDownload(int32_t pDownloadCtx, uint32_t dwDownloadFlags, uint32_t eFileType, uint32_t nOpcode, FILETIME * pFileTime, char * szText1, char * szText2);
void __fastcall ProcessFile(int32_t nOpcode, uint32_t nDownloadFlags, uint32_t eFileType, uint32_t pModTime, LPCSTR szSourcePath, char * szDestPath, char * pPoolMgr, void * nSize, int32_t bDeleteSource, int32_t bIsExtraWork);
uintptr_t __fastcall InitiatePatchDownload(BYTE * pPatchList, uint32_t nSize);
void StaticInitBnDownloadCriticalSection();
void StaticFiniBnDownloadCriticalSection();
// 7 internal functions (defined in .cpp)

} // namespace Bnclient::BnDownload