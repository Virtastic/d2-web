// Run-time loading of FFmpeg's shared libraries. See d2_ffmpeg.h.
#include "d2_ffmpeg.h"

#if defined(D2_FFMPEG_STATIC)
// Nothing to load.
#else
#include <dlfcn.h>
#include <limits.h>
#include <mach-o/dyld.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#define D2_STR2(x) #x
#define D2_STR(x) D2_STR2(x)

#if defined(D2_FFMPEG_STATIC)
// FFmpeg linked into the program (cmake/ffmpeg-build.sh: the browser build, which can load no
// shared object, and the Linux build): the table holds the functions themselves.
static const char* const g_aszDlls[] = {"avutil", "swresample", "swscale", "avcodec", "avformat"};
enum { DLL_COUNT = 5 };

static const D2FFmpeg* Load() {
    static D2FFmpeg s_table;
#define D2_FFMPEG_RESOLVE(dll, name) s_table.name = &::name;
    D2_FFMPEG_FUNCS(D2_FFMPEG_RESOLVE)
#undef D2_FFMPEG_RESOLVE
    s_table.av_log_set_level(AV_LOG_ERROR);
    return &s_table;
}
#else
// Each name carries the library's major version, which the headers know, so a dylib with another ABI is never
// picked up. The directories, first hit wins: D2_FFMPEG_DIR alone when it is set (an empty or wrong one hides
// FFmpeg); otherwise the bundle's Contents/Frameworks (the executable's ../Frameworks), then Homebrew's
// /opt/homebrew/lib and /usr/local/lib. A dylib's own FFmpeg dependencies resolve through its install names.
static const char* const g_aszDlls[] = {
    "libavutil." D2_STR(LIBAVUTIL_VERSION_MAJOR) ".dylib",
    "libswresample." D2_STR(LIBSWRESAMPLE_VERSION_MAJOR) ".dylib",
    "libswscale." D2_STR(LIBSWSCALE_VERSION_MAJOR) ".dylib",
    "libavcodec." D2_STR(LIBAVCODEC_VERSION_MAJOR) ".dylib",
    "libavformat." D2_STR(LIBAVFORMAT_VERSION_MAJOR) ".dylib",
};
enum { DLL_avutil, DLL_swresample, DLL_swscale, DLL_avcodec, DLL_avformat, DLL_COUNT };

static void Note(const char* pszFmt, const char* pszArg) {
    fprintf(stderr, pszFmt, pszArg);
}

// The bundle's Frameworks directory, from the executable's own path.
static bool FrameworksDir(char* pszOut, size_t nOut) {
    char szExe[PATH_MAX];
    uint32_t nSize = sizeof szExe;
    if (_NSGetExecutablePath(szExe, &nSize) != 0) return false;
    char szReal[PATH_MAX];
    if (!realpath(szExe, szReal)) return false;
    char* pSlash = strrchr(szReal, '/');
    if (!pSlash) return false;
    *pSlash = '\0';
    return snprintf(pszOut, nOut, "%s/../Frameworks", szReal) < (int)nOut;
}

// Opens every dylib from one directory, or none of them.
static bool LoadFrom(const char* pszDir, void** ahMod) {
    for (int i = 0; i < DLL_COUNT; ++i) {
        char szPath[PATH_MAX];
        snprintf(szPath, sizeof szPath, "%s/%s", pszDir, g_aszDlls[i]);
        ahMod[i] = dlopen(szPath, RTLD_NOW | RTLD_LOCAL);
        if (!ahMod[i]) {
            for (int j = 0; j < i; ++j) dlclose(ahMod[j]);
            return false;
        }
    }
    return true;
}

static const D2FFmpeg* Load() {
    static D2FFmpeg s_table;
    void* ahMod[DLL_COUNT];
    char szFrameworks[PATH_MAX];
    const char* apszDirs[3];
    int nDirs = 0;
    const char* pszOverride = getenv("D2_FFMPEG_DIR");
    if (pszOverride) {
        apszDirs[nDirs++] = pszOverride;
    } else {
        if (FrameworksDir(szFrameworks, sizeof szFrameworks)) apszDirs[nDirs++] = szFrameworks;
        apszDirs[nDirs++] = "/opt/homebrew/lib";
        apszDirs[nDirs++] = "/usr/local/lib";
    }
    const char* pszFound = nullptr;
    for (int i = 0; i < nDirs && !pszFound; ++i) {
        if (LoadFrom(apszDirs[i], ahMod)) pszFound = apszDirs[i];
    }
    if (!pszFound) {
        Note("Bink: FFmpeg (%s and the rest) not found (D2_FFMPEG_DIR, else the app's Frameworks, "
             "/opt/homebrew/lib, /usr/local/lib); Bink and Smacker videos are skipped\n", g_aszDlls[DLL_avformat]);
        return nullptr;
    }
    bool bOk = true;
#define D2_FFMPEG_RESOLVE(dll, name)                                                      \
    s_table.name = reinterpret_cast<decltype(s_table.name)>(dlsym(ahMod[DLL_##dll], #name)); \
    if (!s_table.name) {                                                                \
        Note("Bink: FFmpeg entry point %s missing; the dylibs do not match the build\n", #name); \
        bOk = false;                                                                    \
    }
    D2_FFMPEG_FUNCS(D2_FFMPEG_RESOLVE)
#undef D2_FFMPEG_RESOLVE
    if (!bOk) return nullptr;
    s_table.av_log_set_level(AV_LOG_ERROR);
    Note("Bink: FFmpeg loaded from %s\n", pszFound);
    return &s_table;
}
#endif

const D2FFmpeg* D2FFmpeg_Get() {
    static bool s_bTried = false;
    static const D2FFmpeg* s_pTable = nullptr;
    if (!s_bTried) {
        s_bTried = true;
        s_pTable = Load();
    }
    return s_pTable;
}

