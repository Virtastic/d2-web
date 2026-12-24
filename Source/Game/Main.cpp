#include "Source/Game/Main.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2MCPClient/D2MCPClient.h"
#include "Source/D2Sound/D2Sound.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/Fog/Fog.h"
#include "Source/globals/globals.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Launch/D2LaunchRoot.h"
#include "Source/Game/Main.data.h"
#if D2_TARGET_CLIENT
#elif D2_TARGET_SERVER
#include "OpenD2/Server/ServerHost.h"
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_fpRequiredUserAction
#define D2_DEFINED_FN_fpRequiredUserAction
typedef BOOL (*fpRequiredUserAction)();
#endif

namespace Game::Main {
D2IniConfigValuesStrc D2IniConfigValues[53] = {
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "CRASHAPP",
        /* .szCmdLineArg = */ "crash",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bCRASHAPP),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "WINDOW",
        /* .szCmdLineArg = */ "w",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bWINDOW),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "WINDOW",
        /* .szCmdLineArg = */ "window",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bWINDOW),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "WINDOW",
        /* .szCmdLineArg = */ "windowed",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bWINDOW),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "ASPECT",
        /* .szCmdLineArg = */ "nofixaspect",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bASPECT),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "QUALITY",
        /* .szCmdLineArg = */ "lq",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bQUALITY),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "GAMMA",
        /* .szCmdLineArg = */ "gamma",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nGAMMA),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "VSYNC",
        /* .szCmdLineArg = */ "vsync",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bVSYNC),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "VIDEO",
        /* .szKeyName = */ "FRAMERATE",
        /* .szCmdLineArg = */ "fr",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nFRAMERATE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "SERVERIP",
        /* .szCmdLineArg = */ "s",
        /* .nType = */ 0x2,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, szSERVERIP),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "GAMETYPE",
        /* .szCmdLineArg = */ "gametype",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nGAMETYPE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "ARENA",
        /* .szCmdLineArg = */ "arena",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, wArenaReserved),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "JOINID",
        /* .szCmdLineArg = */ "joinid",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nJOINID),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "GAMENAME",
        /* .szCmdLineArg = */ "gamename",
        /* .nType = */ 0x2,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, szGAMENAME),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "BATTLENETIP",
        /* .szCmdLineArg = */ "bn",
        /* .nType = */ 0x2,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, szBATTLENETIP),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "MCPIP",
        /* .szCmdLineArg = */ "mcpip",
        /* .nType = */ 0x2,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, szMCPIP),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "AMAZON",
        /* .szCmdLineArg = */ "ama",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bAMAZON),
        /* .nDefaultValue = */ 0x1
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "PALADIN",
        /* .szCmdLineArg = */ "pal",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bPALADIN),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "SORCERESS",
        /* .szCmdLineArg = */ "sor",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bSORCERESS),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "NECROMANCER",
        /* .szCmdLineArg = */ "nec",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNECROMANCER),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "BARBARIAN",
        /* .szCmdLineArg = */ "bar",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bBARBARIAN),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "INVINCIBLE",
        /* .szCmdLineArg = */ "i",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bINVINCIBLE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "NAME",
        /* .szCmdLineArg = */ "name",
        /* .nType = */ 0x2,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, szNAME),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "REALM",
        /* .szCmdLineArg = */ "realm",
        /* .nType = */ 0x2,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, szREALM),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "CHARACTER",
        /* .szKeyName = */ "CTEMP",
        /* .szCmdLineArg = */ "ctemp",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nCTEMP_MaybePlayerClass),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "MONSTER",
        /* .szKeyName = */ "NOMONSTERS",
        /* .szCmdLineArg = */ "nm",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOMONSTERS),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "MONSTER",
        /* .szKeyName = */ "MONSTERCLASS",
        /* .szCmdLineArg = */ "m",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nMONSTERCLASS),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "MONSTER",
        /* .szKeyName = */ "MONSTERINFO",
        /* .szCmdLineArg = */ "minfo",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bMONSTERINFO),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "MONSTER",
        /* .szKeyName = */ "MONSTERDEBUG",
        /* .szCmdLineArg = */ "md",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nMONSTERDEBUG),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "ITEM",
        /* .szKeyName = */ "RARE",
        /* .szCmdLineArg = */ "rare",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bRARE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "ITEM",
        /* .szKeyName = */ "UNIQUE",
        /* .szCmdLineArg = */ "unique",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bUNIQUE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "INTERFACE",
        /* .szKeyName = */ "ACT",
        /* .szCmdLineArg = */ "act",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nACT),
        /* .nDefaultValue = */ 0x1
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "LOG",
        /* .szCmdLineArg = */ "log",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bLOG),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "MSGLOG",
        /* .szCmdLineArg = */ "msglog",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bMSGLOG),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "SAFEMODE",
        /* .szCmdLineArg = */ "safe",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bSAFEMODE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "NOSAVE",
        /* .szCmdLineArg = */ "nosave",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOSAVE),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "SEED",
        /* .szCmdLineArg = */ "seed",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, nSEED),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "NOPK",
        /* .szCmdLineArg = */ "nopk",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOPK),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "CHEATS",
        /* .szCmdLineArg = */ "cheats",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bCHEATS),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "TEEN",
        /* .szCmdLineArg = */ "teen",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bTEEN),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "NOSOUND",
        /* .szCmdLineArg = */ "ns",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOSOUND),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "FILEIO",
        /* .szKeyName = */ "NOPREDLOAD",
        /* .szCmdLineArg = */ "npl",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOPREDLOAD),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "FILEIO",
        /* .szKeyName = */ "DIRECT",
        /* .szCmdLineArg = */ "direct",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bDIRECT),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "FILEIO",
        /* .szKeyName = */ "LOWEND",
        /* .szCmdLineArg = */ "lem",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bLOWEND),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "QuEsTs",
        /* .szCmdLineArg = */ "questall",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bQuEsTs),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "COMINT",
        /* .szCmdLineArg = */ "comint",
        /* .nType = */ 0x1,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, pBNetClientCallbacks),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "SKIPTOBNET",
        /* .szCmdLineArg = */ "skiptobnet",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bSKIPTOBNET),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "NETWORK",
        /* .szKeyName = */ "OPENC",
        /* .szCmdLineArg = */ "openc",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bOPENC),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "FILEIO",
        /* .szKeyName = */ "NOCOMPRESS",
        /* .szCmdLineArg = */ "nocompress",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOCOMPRESS),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "TXT",
        /* .szKeyName = */ "TXT",
        /* .szCmdLineArg = */ "txt",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bTXT),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "BUILD",
        /* .szKeyName = */ "BUILD",
        /* .szCmdLineArg = */ "build",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bBUILD),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "NOSOUND",
        /* .szCmdLineArg = */ "nosound",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bNOSOUND),
        /* .nDefaultValue = */ 0x0
    },
    {
        /* .szAppName = */ "DEBUG",
        /* .szKeyName = */ "SOUNDBKG",
        /* .szCmdLineArg = */ "sndbkg",
        /* .nType = */ 0x0,
        /* .field4_0x52 = */ 0x0,
        /* .field5_0x53 = */ 0x0,
        /* .nOffset = */ offsetof(D2IniConfigStrc, bSOUNDBKG),
        /* .nDefaultValue = */ 0x0
    }
};
fnAppModeRun * CurrentApplication = (fnAppModeRun *)0x00000000;
eD2ApplicationMode geModState = APPMODE_mode0;
HINSTANCE WinMain_hInstance = (HINSTANCE)0x00000000;
uint32_t gnServiceRunning = 0x0;

// Builds the path of D2.ini beside the executable.
static inline void GetD2IniPath(char * szIniPath) {
    Fog::Source::SFile::GetExecutableDirectory(szIniPath, MAX_PATH);
    Storm::Source::SSTR::SStrPack(szIniPath, "D2.ini", MAX_PATH);
}

void __stdcall GetValueFromD2Ini(D2IniConfigStrc * pD2IniData) {
    UINT dwIniValue;
    char* pDestField;
    char szIniPath[260];
    uint8_t nArgType;
    GetD2IniPath(szIniPath);
    uint32_t nEntryOffset = 0;
    do {
      nArgType = (char)D2IniConfigValues[nEntryOffset].nType;
      // The record at its offset from the start of the config, as the original adds it to the base:
      // indexing the 4-byte first field past its end is out of bounds (a fortified strcpy aborts).
      pDestField = (char*)pD2IniData + D2IniConfigValues[nEntryOffset].nOffset;
      switch (nArgType) {
        case '\0':
          {
            dwIniValue = GetPrivateProfileIntA(D2IniConfigValues[nEntryOffset].szAppName, D2IniConfigValues[nEntryOffset].szKeyName, D2IniConfigValues[nEntryOffset].nDefaultValue, szIniPath);
            *pDestField = dwIniValue != 0;
            break;
          }
        case '\x01':
          {
            dwIniValue = GetPrivateProfileIntA(D2IniConfigValues[nEntryOffset].szAppName, D2IniConfigValues[nEntryOffset].szKeyName, D2IniConfigValues[nEntryOffset].nDefaultValue, szIniPath);
            *(UINT*)pDestField = dwIniValue;
            break;
          }
        case '\x02':
          {
            GetPrivateProfileStringA(D2IniConfigValues[nEntryOffset].szAppName, D2IniConfigValues[nEntryOffset].szKeyName, "", pDestField, 0x1b, szIniPath);
            break;
          }
      }

      nEntryOffset++;
    } while (nEntryOffset < _countof(D2IniConfigValues));
}

// Lower-cases an ASCII string in place.
static inline void INI_ToLowerInline(char * szString) {
    for (int i = 0; szString[i]; i++) {
      if (szString[i] >= 'A' && szString[i] <= 'Z') {
        szString[i] += 'a' - 'A';
      }
    }
}

int32_t __stdcall IniFindConfigValueIndex(uint8_t * pbArgName) {
    for (int nIndex = 0; nIndex < _countof(D2IniConfigValues); nIndex++) {
      if (!strcmp(D2IniConfigValues[nIndex].szCmdLineArg, (char*)pbArgName)) {
        return nIndex;
      }
    }

    return -1;
}

static void sIniStripDelimiters(char * szText) {
    int nWriteIdx;
    int nDelimIdx;
    char szDelims[4];
    char szCopy[256];
    strcpy(szCopy, szText);
    int nLen = (int)strlen(szText);
    int nReadIdx = 0;
    if (nLen > 0) {
      szDelims[0] = ' ';
      szDelims[1] = '\t';
      szDelims[2] = '\n';
      szDelims[3] = ':';
      do {
        nWriteIdx = 0;
        do {
          if (szDelims[nWriteIdx] == szText[nReadIdx]) {
            goto skip_delimiter;
          }

          nWriteIdx++;
        } while (nWriteIdx < 4);
        goto copy_token;

        skip_delimiter:
        nReadIdx++;
      } while (nReadIdx < nLen);
    }

    copy_token:
    nWriteIdx = 0;
    if (nReadIdx < nLen) {
      szDelims[0] = ' ';
      szDelims[1] = '\t';
      szDelims[2] = '\n';
      szDelims[3] = ':';
      do {
        nDelimIdx = 0;
        do {
          if (szDelims[nDelimIdx] == szCopy[nReadIdx]) {
            szText[nWriteIdx] = '\0';
            return;
          }

          nDelimIdx++;
        } while (nDelimIdx < 4);

        szText[nWriteIdx] = szCopy[nReadIdx];
        nReadIdx++;
        nWriteIdx++;
      } while (nReadIdx < nLen);
    }

    szText[nWriteIdx] = '\0';
}

int __fastcall IniParseCommandLineArg(uint8_t * pbArgName, char * szCmdLine, char * pOutValue) {
    char szArgName[256];
    const int nCmdLen = strlen(szCmdLine);
    int nConfigIdx = -1;
    int i = 0;
    if (nCmdLen >= 0x100) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", (void*)Fog::Src::ErrorManager::GetInstructionPointer(), 0x103);
      exit(-1);
    }
    while (i < nCmdLen && szCmdLine[i] != '-' && szCmdLine[i] != '\0') {
      szArgName[i] = szCmdLine[i];
      i++;
    }
    szArgName[i] = '\0';
    szArgName[i + 1] = '\0';
    strcpy((char*)pbArgName, szArgName);
    int nNameLen = strlen((char*)pbArgName);
    BOOL bSearching = TRUE;
    INI_ToLowerInline((char*)pbArgName);
    for (; nNameLen != 0 && bSearching; nNameLen--) {
      pbArgName[nNameLen] = '\0';
      nConfigIdx = IniFindConfigValueIndex(pbArgName);
      if (nConfigIdx != -1) {
        bSearching = FALSE;
      }
    }
    const int nValueOffset = strlen((char*)pbArgName);
    int nValueIdx = 0;
    for (; szArgName[nValueIdx]; nValueIdx++) {
      pOutValue[nValueIdx] = szArgName[nValueOffset + nValueIdx];
    }
    pOutValue[nValueIdx] = '\0';
    sIniStripDelimiters(pOutValue);
    return nConfigIdx;
}

void __thiscall ParseCommandLineAndPutIntoD2IniData(char * szText, D2IniConfigStrc * pD2IniData) {
    long int nConfigIdx;
    int nDstOffset;
    int nPos;
    uint8_t szArgName[256];
    char szArgValue[256];
    uint8_t nArgType;
    char* pCmdEnd;
    int nCmdLineLen = (int)strlen(szText);
    for (nPos = 0; nPos < nCmdLineLen; nPos++) {
      if (szText[nPos] == '-') {
        nPos++;
        if (nPos < nCmdLineLen) {
          nDstOffset = IniParseCommandLineArg(szArgName, szText + nPos, szArgValue);
          if (nDstOffset != -1) {
            nArgType = D2IniConfigValues[nDstOffset].nType;
            pCmdEnd = (char*)pD2IniData + D2IniConfigValues[nDstOffset].nOffset; // the base plus the offset, as GetValueFromD2Ini
            switch (nArgType) {
              case 0:
                {
                  *pCmdEnd = '\x01';
                  break;
                }
              case 1:
                {
                  nConfigIdx = atoi(szArgValue);
                  *(int32_t*)pCmdEnd = nConfigIdx;
                  break;
                }
              case 2:
                {
                  strcpy(pCmdEnd, szArgValue);
                  break;
                }
            }
          }
        }
      }
    }
}

void __fastcall InitD2IniAndIgnorelist(D2IniConfigStrc * D2IniData, char * szCommandLine) {
    memset(D2IniData, 0, sizeof(*D2IniData));
    GetValueFromD2Ini(D2IniData);
    D2Common::Chat::Ignorelist::InitIgnorelist();
    ParseCommandLineAndPutIntoD2IniData(szCommandLine, D2IniData);
}

// Dispatch current app mode via ApplicationBootstrapArray: init -> run -> shutdown for selected mode.
int32_t __stdcall ApplicationRunCurrentMode(D2IniConfigStrc * pD2IniData) {
    // One row per app mode. Each mode has its
    // table (QueryInterface); the mode names are the command-line words above. 0 "modstate0"
    // (none.dll; also the loop's quit value), 1 "client" (D2Client.dll), 2 "server"
    // (D2Server.dll), 3 "multiplayer" (D2Multi.dll), 4 "launcher" (D2Launch.dll), 5 "expand"
    // (D2EClient.dll, already in 1.00, part of D2Client in the original game); 1.00 also had 6 "multilan"
    // (D2MultiLAN.dll). The server target puts its host in D2Server.dll's row.
#if D2_TARGET_CLIENT
    static D2AppModeBootstrapStrc sModStateFunc[6] = {
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    },
    {
        /* .init = */ &D2Client::ClientModeInGame::AppModeClientInit,
        /* .destroy = */ &D2Client::ClientModeInGame::AppModeClientShutdown
    },
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    },
    {
        /* .init = */ &D2Multi::ChatDlg::AppModeMultiplayerInit,
        /* .destroy = */ &D2Multi::ChatDlg::AppModeMultiplayerShutdown
    },
    {
        /* .init = */ &D2Launch::AppModeLauncherInit,
        /* .destroy = */ &D2Launch::AppModeLauncherShutdown
    },
    {
        /* .init = */ &D2Client::ClientModeInGame::AppModeClientInit,
        /* .destroy = */ &D2Client::ClientModeInGame::AppModeClientShutdown
    }
};
#elif D2_TARGET_SERVER
    static D2AppModeBootstrapStrc sModStateFunc[6] = {
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    },
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    },
    {
        /* .init = */ &OpenD2::Server::ServerHost_Init,
        /* .destroy = */ &OpenD2::Server::ServerHost_Shutdown
    },
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    },
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    },
    {
        /* .init = */ nullptr,
        /* .destroy = */ nullptr
    }
};
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif

    int32_t modeResult;
    if ((uint32_t)(geModState - APPMODE_client) <= 4) {
      if (!sModStateFunc[geModState].init) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x133);
        exit(-1);
      } else {
        if (!sModStateFunc[geModState].destroy) {
          Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x134);
          exit(-1);
        }

        CurrentApplication = sModStateFunc[geModState].init(WinMain_hInstance);
        modeResult = (**CurrentApplication)(pD2IniData);
        sModStateFunc[geModState].destroy();
        return modeResult;
      }
    }

    return 0;
}

void __stdcall SystemSurveyWriteProductLanugageToLocaleFile() {
    uint32_t langInfo;
    char szExePathBuf[1024];
    char szLocaleFilePath[260];
    char* szBufferOutput;
    FILE* pLocaleFile;
    BOOL bIsExpansion;
    D2Lang::StrTable::strtable::TablesGetLangAbbreviation((char*)&langInfo, 3);
    int bAppDataPathOk = Fog::Source::SFile::GetBlizzardAppDataPath(szLocaleFilePath, 0x104);
    if (bAppDataPathOk) {
      Storm::Source::SSTR::SStrPack(szLocaleFilePath, "System Survey\\ProductData\\", sizeof(szLocaleFilePath));
      szBufferOutput = szLocaleFilePath + Storm::Source::SSTR::SStrLen(szLocaleFilePath);
      const int32_t nRemaining = (int32_t)(szLocaleFilePath + sizeof(szLocaleFilePath) - szBufferOutput);
      Storm::Source::SSTR::SStrCopy(szBufferOutput, "D2DV\\locale", nRemaining);
      Fog::Source::SFile::SafeCreateDirectoryTree(szLocaleFilePath);
      pLocaleFile = fopen(szLocaleFilePath, "w");
      if (pLocaleFile) {
        fputc(langInfo >> 0x18, pLocaleFile);
        fputc(langInfo >> 0x10 & 0xff, pLocaleFile);
        fputc(langInfo >> 8 & 0xff, pLocaleFile);
        fputc(langInfo & 0xff, pLocaleFile);
        fclose(pLocaleFile);
      }

      bIsExpansion = Fog::D2CheckExpansionGame();
      if (bIsExpansion) {
        Storm::Source::SSTR::SStrCopy(szBufferOutput, "D2XP\\locale", nRemaining);
        Fog::Source::SFile::SafeCreateDirectoryTree(szLocaleFilePath);
        pLocaleFile = fopen(szLocaleFilePath, "w");
        if (pLocaleFile) {
          fputc(langInfo >> 0x18, pLocaleFile);
          fputc(langInfo >> 0x10 & 0xff, pLocaleFile);
          fputc(langInfo >> 8 & 0xff, pLocaleFile);
          fputc(langInfo & 0xff, pLocaleFile);
          fclose(pLocaleFile);
        }
      }
    }

    Fog::Source::SFile::GetExecutableDirectory(szExePathBuf, 0x400);
    Storm::Source::SSTR::SStrPack(szExePathBuf, "SystemSurvey.exe", sizeof(szExePathBuf));
    char bSignatureValid = D2Hell::D2FileVerifyFileSignature(szExePathBuf);
    if (bSignatureValid != '\0') {
      D2Hell::D2FileCreateProcess(szExePathBuf);
    }
}

// Main app init. Client path loads MPQ data/media, sets renderer/window, optional keyhook, sound/gamma/vsync,
// then loops ApplicationRunCurrentMode until exit. On exit unloads MPQs and cleans up.
int __fastcall ApplicationMain(HINSTANCE hInstance, D2IniConfigStrc * pD2IniData, eD2RendererMode eD2ApplicationModeAndRenderer) {

    BOOL bMpqLoaded;
    if (pD2IniData->bCRASHAPP == 1) {
      Fog::Src::ErrorManager::CrashGame();
    }

    /* Here it assign global D2Application mode then param is used as variable to
                         determine renderer */ geModState = eD2ApplicationModeAndRenderer;
    BOOL bSoundInit = 0;
    BOOL bWindowCreated = 0;
    Fog::Source::SFile::InitFileSystem((uint32_t)pD2IniData->bDIRECT, 0);
    Fog::Src::AsyncData::AllocAsyncData(1, 0);
    Fog::Unknown7();
    Fog::Src::D2Net::SentPacketLogClear();
    if (geModState != APPMODE_server) {
#if D2_TARGET_CLIENT
      bMpqLoaded = D2Win::Src::D2WinArchive::MPQLoadAllDataMpqFiles();
      if (!bMpqLoaded || (bMpqLoaded = D2Win::Src::D2WinArchive::MPQLoadAllMediaMpqFiles((::fpRequiredUserAction)D2Win::Src::D2WinArchive::MessageBoxAInsertPlayDisc, (::fpRequiredUserAction)D2Win::Src::D2WinArchive::MessageBoxAInsertExpansionDisc, 0, pD2IniData) , !bMpqLoaded)) {
        D2Win::Src::D2WinArchive::MPQUnloadAllDataMpqFiles();
        return 0;
      }

      bMpqLoaded = Fog::D2CheckExpansionGame();
      *(BOOL*)pD2IniData->bD2ExpMpqExistsOrLanugageCode = bMpqLoaded;
      SystemSurveyWriteProductLanugageToLocaleFile();
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif
    }

    D2Lang::StrTable::strtable::GetLanguageCode();
    // The one video mode: the calls D2WebGpu draws, and the software renderer beside it.
    eD2ApplicationModeAndRenderer = RENDERER_Software;

    BOOL bWindowed = pD2IniData->bWINDOW != 0;
    int nResolution = *(int*)pD2IniData->bD2ExpMpqExistsOrLanugageCode ? 2 : 0;
    if (geModState != APPMODE_server) {
#if D2_TARGET_CLIENT
      bMpqLoaded = D2Win::Src::D2WinMain::PreSetupBeforeCreatingWindow(hInstance, eD2ApplicationModeAndRenderer, bWindowed, (uint32_t)!pD2IniData->bNOCOMPRESS);
      if (!bMpqLoaded) {
        return 0;
      }

      bMpqLoaded = D2Win::D2GFX::CreateWindowWithChecks(bWindowed, nResolution);
      if (!bMpqLoaded) {
        D2gfx::D2GFX::Release();
        return 0;
      }
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif

      bWindowCreated = 1;
    }
#if D2_TARGET_CLIENT
    if (pD2IniData->bQUALITY) {
      D2gfx::D2GFX::ToggleLowQuality();
    }
    if (pD2IniData->nGAMMA) {
      D2gfx::D2GFX::SetGamma(pD2IniData->nGAMMA);
    }
    if (pD2IniData->bVSYNC) {
      D2gfx::D2GFX::EnableVSync();
    }
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif

    int32_t nFixedAspectRatio = 1;
    Storm::Source::SReg::SRegLoadValue("Diablo II", "Fixed Aspect Ratio", 0, &nFixedAspectRatio);
#if D2_TARGET_CLIENT
    if (pD2IniData->bASPECT || nFixedAspectRatio != 1) {
      D2gfx::D2GFX::DisableFixAspect();
    }
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif
    if (!*(int*)pD2IniData->bD2ExpMpqExistsOrLanugageCode) {
      Storm::Source::SReg::SRegSaveValue("Diablo II", "Resolution", 0, 0);
    }
#if D2_TARGET_CLIENT
    if (!pD2IniData->bNOSOUND && geModState != APPMODE_server) {
      D2Sound::Sound::Init(*(uint32_t*)pD2IniData->bD2ExpMpqExistsOrLanugageCode, (uint32_t)pD2IniData->bSOUNDBKG);
      bSoundInit = 1;
    }
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif

    while (geModState != APPMODE_mode0) {
      if (geModState == APPMODE_server) {
#if D2_TARGET_CLIENT
        if (bSoundInit) {
          D2Sound::Sound::ShutdownDirectSound();
          bSoundInit = 0;
        }
        if (bWindowCreated) {
          D2Win::D2GFX::ShutdownSpriteCacheAndWindow();
          D2gfx::D2GFX::Release();
          bWindowCreated = 0;
        }
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif
      }

      geModState = ApplicationRunCurrentMode(pD2IniData);
    }

#if D2_TARGET_CLIENT
    if (bSoundInit) {
      D2Sound::Sound::ShutdownDirectSound();
    }
    if (bWindowCreated) {
      D2Win::D2GFX::ShutdownSpriteCacheAndWindow();
      D2gfx::D2GFX::Release();
    }

    D2Win::Src::D2WinArchive::MPQUnloadAllDataMpqFiles();
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif
#if D2_TARGET_SERVER
#elif D2_TARGET_CLIENT
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif

    Fog::Src::AsyncData::FreeAsyncData();
#if D2_TARGET_CLIENT
    D2MCPClient::McpConnect::FreeMCP();
#elif D2_TARGET_SERVER
#else
#error "Main.cpp: define exactly one of D2_TARGET_CLIENT or D2_TARGET_SERVER"
#endif
    if (pD2IniData->pBNetClientCallbacks) {
      pD2IniData->pBNetClientCallbacks->pfnDisconnect();
    }

    D2Common::Chat::Ignorelist::Shutdown();
    Fog::Memory::FreeMemoryPool(nullptr);
    return 0;
}

BOOL __stdcall AllowExpansionCallback() {
    return 1;
}

void __fastcall D2InitCheckCommandLineOrLoadItFromRegistry(char * * ppszText) {
    static char REGISTRY_CmdLine[260] = {
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00',
    '\x00'
};

    int32_t bUseCmdLine;
    char szCmdLineBuf[2048];
    char* pszOrigCmdLine = *ppszText;
    bUseCmdLine = 0;
    if (pszOrigCmdLine && strlen(pszOrigCmdLine)) {
      sprintf(szCmdLineBuf, "%s -skiptobnet", pszOrigCmdLine);
      Storm::Source::SReg::SRegSaveString("Diablo II", "CmdLine", 0, szCmdLineBuf);
    } else {
      Storm::Source::SReg::SRegLoadValue("Diablo II", "UseCmdLine", 0, &bUseCmdLine);
      if (bUseCmdLine) {
        Storm::Source::SReg::SRegLoadString("Diablo II", "CmdLine", 0, REGISTRY_CmdLine, 0x400);
        *ppszText = REGISTRY_CmdLine;
      } else {
        memcpy(szCmdLineBuf, "-skiptobnet", sizeof("-skiptobnet"));
        Storm::Source::SReg::SRegSaveString("Diablo II", "CmdLine", 0, szCmdLineBuf);
      }
    }

    bUseCmdLine = 0;
    Storm::Source::SReg::SRegSaveValue("Diablo II", "UseCmdLine", 0, bUseCmdLine);
    if (gnServiceRunning) {
      Storm::Source::SReg::SRegLoadString("Diablo II", "SvcCmdLine", 0, REGISTRY_CmdLine, 0x400);
      *ppszText = REGISTRY_CmdLine;
    }
}

static int __stdcall sCheckIfApplicationModeIsInCommandLineAndSetItToArgument(eD2ApplicationMode * eAppMode, char * szText) {
    static char * gApplicationModeCommandLineArgumentArray[6] = { (char*)"modstate0", (char*)"client", (char*)"server", (char*)"multiplayer", (char*)"launcher", (char*)"expand" };

    int nStrCmp;
    char* pszModeStr;
    char* pszCmdToken;
    int nStrLen;
    nStrLen = (int)strlen(szText);
    char* szCmdLineCopy = (char*)D2_ALLOC_AT((size_t)(nStrLen + 1), ".\\Main.cpp", 0x1ba);
    Storm::Source::SSTR::SStrCopy(szCmdLineCopy, szText, (int32_t)(nStrLen + 1));
    pszCmdToken = strtok(szCmdLineCopy, "-");
    while (pszCmdToken) {
      eD2ApplicationMode eMode;
      eMode = APPMODE_mode0;
      do {
        pszModeStr = gApplicationModeCommandLineArgumentArray[eMode];
        int nLen = (int)strlen(pszModeStr);
        nStrCmp = strncmp(pszCmdToken, pszModeStr, nLen);
        if (!nStrCmp && eMode != APPMODE_client) {
          *eAppMode = eMode;
        }

        eMode += APPMODE_client;
      } while ((int)eMode < 6);

      pszCmdToken = strtok(nullptr, "-");
    }

    D2_FREE_AT(szCmdLineCopy, ".\\Main.cpp", 0x1e0);
    return 1;
}

// Early app bootstrap: set log path, parse cmdline/registry for app mode, init INI, then ApplicationMain.
void __fastcall PreInitApplication(int32_t argc, char * * argv) {
    D2IniConfigStrc pD2IniData;
    char szVersionString[260];
    char* szRawCommandLine = "";
    if (argc > 1) {
      szRawCommandLine = argv[argc - 1];
    }

    Storm::Source::SSTR::SStrPrintf(szVersionString, sizeof(szVersionString), "v%d.%02d", 1, 0xe);
    Fog::Source::SFile::FileToolsSetLogFilePathWithoutDateAndExtension2("D2");
    Fog::Src::ErrorManager::InitErrorManager("Diablo II", szVersionString, 1);

    char* szCommandLine = szRawCommandLine;
    eD2ApplicationMode eAppMode = APPMODE_launcher;
    sCheckIfApplicationModeIsInCommandLineAndSetItToArgument(&eAppMode, szRawCommandLine);
    InitD2IniAndIgnorelist(&pD2IniData, szCommandLine);
    pD2IniData.pTrueFunction = AllowExpansionCallback;

    ApplicationMain(WinMain_hInstance, &pD2IniData, eAppMode);
}

} // namespace Game::Main

#if D2_TARGET_CLIENT
#include "Source/Win32Posix/WebHost.h"
// The POSIX process entry: WinMain's client path (the server's is OpenD2/Server/ServerMain.cpp). Windows hands WinMain the command line as one
// string, and PreInitApplication reads it as its last argument, so the arguments are joined.
int main(int argc, char** argv) {
    static char szCommandLine[0x400];
    size_t nUsed = 0;
    for (int nArgIndex = 1; nArgIndex < argc; nArgIndex++) {
      size_t nLen = strlen(argv[nArgIndex]);
      if (nUsed + nLen + 2 > sizeof(szCommandLine)) {
        break;
      }
      if (nUsed) {
        szCommandLine[nUsed++] = ' ';
      }
      memcpy(szCommandLine + nUsed, argv[nArgIndex], nLen);
      nUsed += nLen;
    }
    szCommandLine[nUsed] = '\0';
#if defined(__EMSCRIPTEN__)
    WebHost_Start();
#endif
    if (!POSIX_LocateGameData()) {
      return 0;
    }
    char* aszArgv[2] = {argv[0], szCommandLine};
    Game::Main::PreInitApplication(2, aszArgv);
    return 0;
}
#endif
