// Data of module Storm that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside Storm.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct StormLinkedListStrc;

extern char gszTypeNameCMDDEF[16];
namespace Storm::_3rdparty::zlib::deflate {
extern char * z_errmsg[10];
} // namespace Storm::_3rdparty::zlib::deflate
namespace Storm::Source {
extern char * gaSCMD_FallbackMessages[3];
} // namespace Storm::Source
namespace Storm::Source::SErr {
extern StormLinkedListStrc gnStormErrorCallbackCount;
extern char gszSSystemListAllocTag[14];
} // namespace Storm::Source::SErr
namespace Storm::Source::SFile {
extern uint32_t gnSFileDataChunkSize;
extern uint32_t gnSFileReadErrorMode;
extern uint32_t gbSFileSeekOptimization;
extern StormLinkedListStrc gMpqArchiveList;
extern StormLinkedListStrc gSFileAsyncReqQueue;
extern StormLinkedListStrc gSFileOpenFileList;
extern StormLinkedListStrc gSFileAudioStreamList;
extern StormLinkedListStrc gSFileStreamRecordList;
extern char sRTTI_ARCHIVEREC_AllocTag[32];
extern char sRTTI_EVENTREC_AllocTag[16];
extern char sRTTI_REQUEST_AllocTag[16];
extern char sRTTI_AUDIOSTREAM_AllocTag[20];
} // namespace Storm::Source::SFile
