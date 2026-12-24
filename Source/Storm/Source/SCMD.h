#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct CMDPARAMS;
struct StormLinkStrc;
struct StormLinkedListStrc;
#ifndef D2_DEFINED_FN_SCMDCALLBACK
#define D2_DEFINED_FN_SCMDCALLBACK
typedef BOOL (__stdcall *SCMDCALLBACK)(struct CMDPARAMS * pParams, char * szCmdLine);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdErrorCallback
#define D2_DEFINED_FN_pfnSCmdErrorCallback
typedef int32_t (__stdcall *pfnSCmdErrorCallback)(uint32_t * pErrorInfo);
#endif
#ifndef D2_DEFINED_FN_pfnSCmdUnknownArgCallback
#define D2_DEFINED_FN_pfnSCmdUnknownArgCallback
typedef int (__stdcall *pfnSCmdUnknownArgCallback)(char * szArg);
#endif

struct CMDDEF;

#ifndef D2_DEFINED_ARGLIST
#define D2_DEFINED_ARGLIST
struct ARGLIST {
    uint32_t dwFlags;
    uint32_t dwId; // 0xffffffff = no id
    char * szName; // switch name without the leading dash
    BOOL (__stdcall *pfnCallback)(struct CMDPARAMS *, char *);
};

#endif // D2_DEFINED_ARGLIST
struct CMDERROR {
    uint32_t dwErrorCode;
    char * pszItem;
    char * pszErrorText;
};

#ifndef D2_DEFINED_CMDPARAMSVALUE
#define D2_DEFINED_CMDPARAMSVALUE
union CMDPARAMSVALUE {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    BOOL bValue; // boolean argument
    int32_t nSignedValue; // numeric argument, signed
    uint32_t dwUnsignedValue; // numeric argument, unsigned
    char * szStringValue; // string argument
};

#endif // D2_DEFINED_CMDPARAMSVALUE
struct StormCmdProcessingStrc {
    struct CMDDEF * pCmdDef;
    char szName[16];
    int nNameLen;
};

#ifndef D2_DEFINED_CMDDEF
#define D2_DEFINED_CMDDEF
D2_PACKED_BEGIN struct __attribute__((packed)) CMDDEF {
    struct CMDDEF * pPrev; // list link; SCmdRegisterArgument writes *pNewNode and pNewNode[1] as the two link words
    struct CMDDEF * pNext; // walked by SCMD_ParseArgument off gpStormCmdListHeadSlash / gpStormCmdListHeadBackslash
    uint32_t nArgTypeFlags; // &0x30000 selects bool (0) / int (0x10000) / string (0x20000)
    int nCmdGroupId; // command/group id used to match sibling records
    char szName[16]; // switch name, at most 15 chars. SCmdRegisterArgument: SStrCopy of 0x10; PerformConversion passes its address as CMDPARAMS.szName
    uint32_t nTextLen; // SCmdRegisterArgument: nTextLen = SStrLen(szText); stored as pPrevLink[8] on the fresh 64-byte node
    uint32_t dwSetValue; // value a boolean switch sets. SCmdRegisterArgument stores dwSetValue here (pPrevLink[9])
    uint32_t dwSetMask; // mask a boolean switch applies. SCmdRegisterArgument stores dwSetMask here (pPrevLink[10])
    void * pVariable; // caller's variable the parsed value is written to. SCmdRegisterArgument stores pVariable here (pPrevLink[0xb])
    uint32_t dwVariableBytes; // size of pVariable in bytes; a boolean switch requires 4. SCmdRegisterArgument stores dwVariableBytes here (pPrevLink[0xc])
    BOOL (__stdcall *pfnCallback)(struct CMDPARAMS *, char *); // SCMDCALLBACK called with a CMDPARAMS view; returning 0 aborts parsing. SCmdRegisterArgument stores pfnCallback here; called
    int bSupplied; // set to 1 once the argument has been supplied
    CMDPARAMSVALUE uValue; // current value: dwSetValue default for a boolean, the number, or an SMemAlloc'd string (SCMD.CPP line 0x121)
}; D2_PACKED_END

#endif // D2_DEFINED_CMDDEF
namespace Storm::Source {

// Registers one command-line argument definition into Storm's command list.
BOOL __stdcall SCmdRegisterArgument(uint32_t dwFlags, uint32_t dwId, char * szText, void * pVariable, uint32_t dwVariableBytes, uint32_t dwSetValue, uint32_t dwSetMask, SCMDCALLBACK pfnCallback);
BOOL __stdcall SCmdRegisterArgList(struct ARGLIST * pArgList, uint32_t nCount);
int __stdcall SCmdProcess(char * szCommandLine, int bSkipFirstToken, pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback);
intptr_t __fastcall SourceNext(struct StormLinkStrc * pLink);
intptr_t __fastcall InitTerminator(struct StormLinkedListStrc * pList);
intptr_t __fastcall SourceNext2(struct StormLinkStrc * pLink);
struct StormLinkedListStrc * __fastcall Constructor(struct StormLinkedListStrc * pList);
struct StormLinkStrc * __fastcall Constructor2(struct StormLinkStrc * pLink);
CMDDEF * __thiscall SCmdFreeNode(CMDDEF * pThis, uint8_t bFreeMemory);
uint32_t __stdcall SCmdCheckId(int nCmdId);
uint32_t __stdcall SCmdDestroy();
// Internal helper. Walks both registered-command lists for the node whose id equals dwCmdId and returns that node's value, or 0.
int __stdcall SCmdGetNum(int nCmdId);
uint32_t __stdcall SCmdGetString(int dwCmdId, char * szText, int dwBufferSize);
BOOL __fastcall ProcessString(char * * ppszCursor, struct StormCmdProcessingStrc * pProcessing, struct CMDDEF * * pCmdList, pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback);
// Returns TRUE when the registered command with this id has a non-zero value.
BOOL __stdcall SCmdGetBool(int nCmdId);
// Processes the process's own command line: GetCommandLineA() then SCmdProcess(cmdline, 1, pfnUnknownCallback, pfnErrorCallback).
void __stdcall SCmdProcessCommandLine(pfnSCmdUnknownArgCallback pfnUnknownCallback, pfnSCmdErrorCallback pfnErrorCallback);
void StaticInitGStormCmdListBackslash();
void StaticInitGStormCmdListSlash();
// Runs at exit: removes every element from the Storm command-argument list gStormCmdListHeadBackslash, then unlinks the list head itself.
void StaticFiniGStormCmdListBackslash();
// Runs at exit: removes every element from the Storm command-argument list gStormCmdListHeadSlash, then unlinks the list head itself.
void StaticFiniGStormCmdListSlash();
// 9 internal functions (defined in .cpp)

} // namespace Storm::Source