#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

typedef int64_t __time64_t;

// crashy's crash report: the Report class.
namespace Fog::_3rdparty::crashy {

#ifndef D2_DEFINED_Report
#define D2_DEFINED_Report
// crashy's crash report: the Crash.txt it writes, the folder it lives in and the files attached to it.
class Report {
public:
    FILE * pFile;
    char szFilePath[1024];
    char szReportDir[1024];
    int32_t nAttachmentCount;
    char aszAttachmentPaths[16][1024];

    Report();
    virtual ~Report();
    static bool __stdcall set_errors_directory(char * pSrc);
    bool open(char * szFileName);
    int8_t close();
    bool is_open();
    int8_t add_attachment(char * szPath, int8_t bCopyToReportDir);
    int32_t printf(char * szFormat, ...);
};
#endif // D2_DEFINED_Report

} // namespace Fog::_3rdparty::crashy
