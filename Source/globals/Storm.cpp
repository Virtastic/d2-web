/**
 * Auto-generated global data definitions
 */

#include "Source/globals/globals.h"
#include "Source/Storm/Storm.h"
#include "Source/Storm/Storm.globals.h"
#include "Source/D2Headers/d2_platform.h"

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

char gszTypeNameCMDDEF[16] = {
    '.',
    '?',
    'A',
    'U',
    'C',
    'M',
    'D',
    'D',
    'E',
    'F',
    '@',
    '@',
    '\x00',
    '\x00',
    '\x00',
    '\x00'
};

// =============================================================================
// Initialized scalars
// =============================================================================

namespace Storm::Source::SLog {

// =============================================================================
// Initialized scalars
// =============================================================================

} // namespace Storm::Source::SLog

namespace Storm::_3rdparty::zlib::deflate {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

char * z_errmsg[10] = {
    gszZlibNeedDictionary,
    gszZlibStreamEnd,
    (char*)"",
    gszZlibFileError,
    gszZlibStreamError,
    gszZlibDataError,
    gszZlibInsufficientMemory,
    gszZlibBufferError,
    gszZlibIncompatibleVersion,
    (char*)""
};

} // namespace Storm::_3rdparty::zlib::deflate

namespace Storm::Source {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

char * gaSCMD_FallbackMessages[3] = { (char*)"Invalid argument: %s", (char*)"The syntax of the command is incorrect.", (char*)"Unable to open response file: %s" };

} // namespace Storm::Source

namespace Storm::Source::SFile {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

StormLinkedListStrc gMpqArchiveList = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&Storm::Source::SFile::gMpqArchiveList.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};

StormLinkedListStrc gSFileAsyncReqQueue = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&Storm::Source::SFile::gSFileAsyncReqQueue.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};

StormLinkedListStrc gSFileOpenFileList = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&Storm::Source::SFile::gSFileOpenFileList.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};

StormLinkedListStrc gSFileAudioStreamList = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&Storm::Source::SFile::gSFileAudioStreamList.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};

StormLinkedListStrc gSFileStreamRecordList = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&Storm::Source::SFile::gSFileStreamRecordList.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};

char sRTTI_ARCHIVEREC_AllocTag[32] = {
    '.',
    '?',
    'A',
    'U',
    'A',
    'R',
    'C',
    'H',
    'I',
    'V',
    'E',
    'R',
    'E',
    'C',
    '@',
    'S',
    'F',
    'i',
    'l',
    'e',
    '@',
    'S',
    't',
    'o',
    'r',
    'm',
    '@',
    '@',
    '\x00',
    '\x00',
    '\x00',
    '\x00'
};

char sRTTI_EVENTREC_AllocTag[16] = {
    '.',
    '?',
    'A',
    'U',
    'E',
    'V',
    'E',
    'N',
    'T',
    'R',
    'E',
    'C',
    '@',
    '@',
    '\x00',
    '\x00'
};

char sRTTI_REQUEST_AllocTag[16] = {
    '.',
    '?',
    'A',
    'U',
    'R',
    'E',
    'Q',
    'U',
    'E',
    'S',
    'T',
    '@',
    '@',
    '\x00',
    '\x00',
    '\x00'
};

char sRTTI_AUDIOSTREAM_AllocTag[20] = {
    '.',
    '?',
    'A',
    'U',
    'A',
    'U',
    'D',
    'I',
    'O',
    'S',
    'T',
    'R',
    'E',
    'A',
    'M',
    '@',
    '@',
    '\x00',
    '\x00',
    '\x00'
};

// =============================================================================
// Initialized scalars
// =============================================================================

uint32_t gnSFileDataChunkSize = 0x20000;
uint32_t gnSFileReadErrorMode = 0x2;
uint32_t gbSFileSeekOptimization = 0x1;

// =============================================================================
// Uninitialized data (BSS)
// =============================================================================

} // namespace Storm::Source::SFile

namespace Storm::Source::SErr {

// =============================================================================
// Initialized data (arrays, structs, tables)
// =============================================================================

StormLinkedListStrc gnStormErrorCallbackCount = {
    /* .nLinkOffset = */ 0x0,
    /* .head = */ {
        /* .pPrevLink = */ (StormLinkStrc*)&Storm::Source::SErr::gnStormErrorCallbackCount.head.pPrevLink,
        /* .pNext = */ 0x0
    }
};

char gszSSystemListAllocTag[14] = {
    '.',
    '?',
    'A',
    'U',
    'H',
    'A',
    'N',
    'D',
    'L',
    'E',
    'R',
    '@',
    '@',
    '\x00'
};

} // namespace Storm::Source::SErr

