#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations
struct EHExceptionRecord;
struct EHRegistrationNode;
struct StormLinkedListStrc;
typedef int _EXCEPTION_DISPOSITION;
struct _CONTEXT;

#ifndef D2_DEFINED_D2HighResTimestampStrc
#define D2_DEFINED_D2HighResTimestampStrc
struct D2HighResTimestampStrc {
    D2HighResTimestampStrc() = default;
    D2HighResTimestampStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2HighResTimestampStrc(uint32_t dwSeconds, DWORD dwTickCount) : nSeconds(dwSeconds), dwTick(dwTickCount) {}

    uint32_t nSeconds; // _time32(NULL) at the refresh
    DWORD dwTick; // GetTickCount() at the same refresh
};

#endif // D2_DEFINED_D2HighResTimestampStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2LogRecordStrc {
    StormLinkStrc tLink;
    uint32_t nSize;
    int32_t nType;
    BOOL bTimestamp;
    SYSTEMTIME tTime;
    char szFileName[0];
}; D2_PACKED_END

namespace Fog::Src::LogManager {

BOOL __stdcall GetLoggerState();
void * __fastcall InitCriticalSection(void * pElement);
extern "C" void LogFileWriteStringToFile(char * Format, ...);
extern "C" void TraceToModuleLog(char * szModule, char * szFormatString, ...);
uint32_t GetHighResolutionTime();
int __stdcall DetectCpuVendor();
int64_t __stdcall GetTimestamp();
uint32_t __stdcall GetCpuVersionInfo();
uint32_t __stdcall GetCpuBrandId();
uint32_t __fastcall DispatchCpuidCall(int32_t nLeaf);
uint32_t ReturnSecondArgument(uint32_t dwUnused, uint32_t dwValue);
void __stdcall UnwindDestructor();
int __fastcall AddEight(int nBase);
void __fastcall InitLogFilePathPointers(uint8_t * * pPathPtrArray, uint32_t nCount);
FILE * __fastcall OpenLogFileWithTimestamp(char * szFilePrefix, LPSYSTEMTIME pSystemTime, char * szOpenMode, int * pbIsNewFile, char * szOutPath, int32_t nOutPathLen);
// Writes the header of a newly opened log file: a rule, the computer name and the date from pTime, and a closing rule.
void __fastcall WriteLogFileHeader(FILE * pFile, SYSTEMTIME * pTime);
// Writes the realm-startup banner to a log file: a rule, the computer name and the local time, and a closing rule.
void __fastcall WriteRealmStartupHeader(FILE * pFile);
// Returns the open log file for a name, opening it in a free slot and writing its header when it is new.
FILE * __fastcall FindOrOpenLogFileSlot(uint8_t * szFileName, uint32_t * pnSlotIndex);
void __fastcall FileToolsGetUserMyDocumentsDiabloIIGameLogsFolder(char * szGameLogsPath, int32_t nGameLogsPathLength);
// Writes a log record whose body is a hex dump to its log file, one formatted line at a time.
void __fastcall WriteHexDumpLogEntry(struct D2LogRecordStrc * pLogRecord);
void __stdcall CloseStaleLogFileHandles();
void __fastcall DeleteOldLogFile(FILETIME * pRefFileTime, char * szFileName);
void __fastcall CloseLogFileByName(uint8_t * szFileName);
struct StormLinkStrc * __thiscall CalcAbsoluteFromRelative(struct StormLinkStrc * pNode, intptr_t pBase);
void * __fastcall TSLinkNext(struct StormLinkStrc * pLink);
void __fastcall LinkedListUnlinkSelf(struct StormLinkStrc * pNode);
intptr_t __fastcall TSListInitTerminator(struct StormLinkedListStrc * pList);
void __fastcall FileToolsSetLogFilePathWithoutDateAndExtension2(char * szSuffix);
long __fastcall GetLogFileSize(uint8_t * szFileName);
char * __fastcall ReadLogFileRange(uint8_t * szFileName, int32_t nStartOffset, int32_t nEndOffset);
// Writes one log record to its log file, prefixed with the record's time of day.
void __fastcall LogToFile(struct D2LogRecordStrc * pLogRecord);
uint32_t * __fastcall TSLinkConstruct(uint32_t * pData);
int32_t __thiscall NormalizeListNodePointer(int32_t pThis, int32_t pNodePtr);
void __stdcall ExitOrCrashCleanup();
void __stdcall ExitOrCrashCleanUpJmp();
void __stdcall DeleteOldLogFiles();
void __thiscall InsertListNode(intptr_t * * ppListHead, intptr_t * * pNode, int32_t bInsertAtHead, intptr_t * * ppTarget);
void __thiscall RemoveListNode(struct StormLinkedListStrc * pListHead, struct StormLinkStrc * pNode);
void __stdcall StopLogWriterThread();
void EnqueueLogMessage(char * szText1, char * szText2, void * pData, uint32_t nDataLen, void * pCategory, BOOL bSkipData, int32_t nVerbose);
// lpStartAddress parameter of CreateThread
DWORD __stdcall LogWriterThreadProc(void * lpThreadParam);
void __fastcall EnqueueFormattedLogMessage(char * szText, int32_t nPriority, int32_t bAppendNewline, char * szFormat, va_list vaArgs);
void __stdcall StartLogWriterThread();
void LogWithCategory(char * szText1, char * szText2, ...);
void LogWithCategoryVarArgs(char * szText1, char * szText2, ...);
void DeleteHighResTimerLock();
void __fastcall Atomic64Store(int64_t * pllTarget, int64_t * pllValue);
void __fastcall Atomic64Load(int64_t * pllResult, int64_t * pllSource);
int __stdcall IsWindowsNT();
void InitHighResTimer();
void __stdcall UnwindDestructor2();
void __stdcall UnwindDestructor3();
void __stdcall UnwindDestructor4();
void StaticInitGLogMessageQueueCS();
void StaticInitGLogFileCS();
void StaticFiniGLogMessageQueueCS();
void StaticFiniGLogFileCS();
// 2 internal functions (defined in .cpp)

} // namespace Fog::Src::LogManager