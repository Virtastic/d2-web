#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SkillsTxt;
namespace Fog::_3rdparty::crashy { class Report; }

struct _EXCEPTION_POINTERS;

// 64-bit dbghelp has only the 64-bit stack walk: ADDRESS is ADDRESS64 there.
struct ADDRESS {
    DWORD64 Offset;
    WORD Segment;
    ADDRESS_MODE Mode;
};

struct D2CrashDumpRecordStrc {
    uint32_t dwHeader0;
    uint32_t dwHeader1;
    uint32_t dwRecordType;
    int32_t nDwordCount;
    uint32_t aData[8]; // nDwordCount dwords copied in
};

#ifndef D2_DEFINED_D2FogDebugModuleEntryStrc
#define D2_DEFINED_D2FogDebugModuleEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2FogDebugModuleEntryStrc {
    void * pImageBase; // %p in DBG-MODULE line
    uint32_t nImageSize; // %08x
    char szModuleName[256]; // "%s"
    char szImagePath[256];
    uint32_t dwPdbSignature; // %u
    GUID guidPdb;
    uint32_t dwPdbAge; // %u
    uint32_t dwImageTimeDateStamp; // %u
    uint32_t dwTimestamp; // printed as ' %8x' when nonzero
}; D2_PACKED_END

#endif // D2_DEFINED_D2FogDebugModuleEntryStrc
struct D2FogModuleNodeStrc {
    char szModulePath[260]; // GetModuleFileNameExA / MODULEENTRY32.szExePath copy
    char szModuleName[256]; // GetModuleBaseNameA / szModule copy
    BYTE * dwBaseAddress; // module base; list is kept sorted ascending by it
    uint32_t dwSize; // module image size
    struct D2FogModuleNodeStrc * pNext; // next module
};

struct D2ImagehlpSymbol64BufStrc {
    DWORD SizeOfStruct;
    DWORD dwPad;
    uint64_t Address;
    DWORD Size;
    DWORD Flags;
    DWORD MaxNameLength;
    char Name[1028]; // IMAGEHLP_SYMBOL64 with its name buffer; MaxNameLength is 0x400
};

// IMAGEHLP_SYMBOL64 with its name buffer (64-bit dbghelp has only SymGetSymFromAddr64).
struct D2ImagehlpSymbolBufStrc {
    DWORD SizeOfStruct;
    DWORD64 Address;
    DWORD Size;
    DWORD Flags;
    DWORD MaxNameLength;
    char Name[260];
};

#ifndef D2_DEFINED_EHExceptionRecord
#define D2_DEFINED_EHExceptionRecord
struct EHExceptionRecord {
    DWORD ExceptionCode;
    DWORD ExceptionFlags;
    struct _EXCEPTION_RECORD * ExceptionRecord;
    void * ExceptionAddress;
    DWORD NumberParameters;
    DWORD magicNumber; // params.magicNumber
    void * pExceptionObject; // params.pExceptionObject
    void * pThrowInfo; // params.pThrowInfo (ThrowInfo not in the program)
};

#endif // D2_DEFINED_EHExceptionRecord
#ifndef D2_DEFINED_EHRegistrationNode
#define D2_DEFINED_EHRegistrationNode
struct EHRegistrationNode {
};

#endif // D2_DEFINED_EHRegistrationNode
D2_PACKED_BEGIN struct __attribute__((packed)) FPO_DATA_WORD {
    DWORD ulOffStart;
    DWORD cbProcSize;
    DWORD cdwLocals;
    WORD cdwParams;
    WORD cbProlog : 8;
    WORD cbRegs : 3;
    WORD fHasSEH : 1;
    WORD fUseBP : 1;
    WORD reserved : 1;
    WORD cbFrame : 2; // FRAME_FPO, FRAME_TRAP, FRAME_TSS, FRAME_NONFPO
}; D2_PACKED_END

// dbghelp.h layout: natural alignment, 0x28 bytes on 64-bit.
struct IMAGEHLP_LINE64 {
    DWORD SizeOfStruct;
    void * Key;
    DWORD LineNumber;
    char * FileName;
    ULONGLONG Address;
};

// 64-bit dbghelp has only SymGetModuleInfo64: the first (v1) IMAGEHLP_MODULE64 layout.
struct IMAGEHLP_MODULE {
    DWORD SizeOfStruct;
    DWORD64 BaseOfImage;
    DWORD ImageSize;
    DWORD TimeDateStamp;
    DWORD CheckSum;
    DWORD NumSyms;
    DWORD SymType; // SYM_TYPE
    char ModuleName[32];
    char ImageName[256];
    char LoadedImageName[256];
};

D2_PACKED_BEGIN struct __attribute__((packed)) IMAGEHLP_MODULE64 {
    DWORD SizeOfStruct;
    uint8_t field_0x4;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint64_t BaseOfImage;
    DWORD ImageSize;
    DWORD TimeDateStamp;
    DWORD CheckSum;
    DWORD NumSyms;
    DWORD SymType;
    char ModuleName[32];
    char ImageName[256];
    char LoadedImageName[256];
    char LoadedPdbName[256];
    DWORD CVSig;
    char CVData[780];
    DWORD PdbSig;
    GUID PdbSig70;
    DWORD PdbAge;
    BOOL PdbUnmatched;
    BOOL DbgUnmatched;
    BOOL LineNumbers;
    BOOL GlobalSymbols;
    BOOL TypeInfo;
}; D2_PACKED_END

// KDHELP64.
struct KDHELP {
    DWORD64 Thread;
    DWORD ThCallbackStack;
    DWORD ThCallbackBStore;
    DWORD NextCallback;
    DWORD FramePointer;
    DWORD64 KiCallUserMode;
    DWORD64 KeUserCallbackDispatcher;
    DWORD64 SystemRangeStart;
    DWORD64 KiUserExceptionDispatcher;
    DWORD64 StackBase;
    DWORD64 StackLimit;
    DWORD BuildVersion;
    DWORD RetpolineStubFunctionTableSize;
    DWORD64 RetpolineStubFunctionTable;
    DWORD RetpolineStubOffset;
    DWORD RetpolineStubSize;
    DWORD64 Reserved0[2];
};

#pragma pack(push, 4) // dbghelp.h packs MINIDUMP_EXCEPTION_INFORMATION to 4 on every target
struct MINIDUMP_EXCEPTION_INFORMATION {
    DWORD ThreadId;
    struct _EXCEPTION_POINTERS * ExceptionPointers;
    BOOL ClientPointers;
};
#pragma pack(pop)

struct THREADNAME_INFO {
    DWORD dwType; // must be 0x1000
    char * szName;
    DWORD dwThreadID; // -1 = calling thread
    DWORD dwFlags;
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2FogDebugModuleTableStrc {
    uint32_t nCount;
    D2FogDebugModuleEntryStrc aEntries[256];
}; D2_PACKED_END

// STACKFRAME64: the only stack frame 64-bit StackWalk64 takes.
struct STACKFRAME {
    ADDRESS AddrPC;
    ADDRESS AddrReturn;
    ADDRESS AddrFrame;
    ADDRESS AddrStack;
    ADDRESS AddrBStore;
    struct FPO_DATA_WORD * FuncTableEntry; // a RUNTIME_FUNCTION on AMD64: read as FPO data on x86 only
    DWORD64 Params[4];
    BOOL Far;
    BOOL Virtual;
    DWORD64 Reserved[3];
    KDHELP KdHelp;
};

namespace Fog::Debug {

int __stdcall UnloadStackCrawlDbgHelp();
// Frees a D2FogModuleNodeStrc list; both callers pass the module list from LoadSymbolsForAllModules/EnumerateModulesPsapi.
void __fastcall FreeModuleList(struct D2FogModuleNodeStrc * pModuleList);
BOOL __fastcall FileToolsGetExecutableFolderPath(LPSTR lpFilename, DWORD nSize);
// 9 internal functions (defined in .cpp)

} // namespace Fog::Debug