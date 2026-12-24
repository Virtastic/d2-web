#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
class ChatIgnoreList;

#include "Source/Storm/Source/SMem.h"

#ifndef D2_DEFINED_ChatIgnoreList
#define D2_DEFINED_ChatIgnoreList
// ChatIgnoreList: the chat ignore-list interface. IgnoreList implements it. Its implicit constructor and its
// destructor are Ignorelist.cpp's; the destructor is also what the IgnoreList constructor's and destructor's
// unwind funclets call.
class ChatIgnoreList {
public:
    virtual int32_t AddByPattern(char * szPattern) = 0;
    virtual int32_t RemoveByPattern(char * szPattern) = 0;
    virtual int32_t CheckIgnored(char * szPlayerName) = 0;
    virtual int32_t AddByAccountName(char * szAccountName) = 0;
    virtual int32_t RemoveByAccountName(char * szAccountName) = 0;
    virtual int32_t CheckAccountNameIgnored(char * szAccountName) = 0;
    virtual BOOL AddAccountMapping(char * szRaw, int32_t nRawLen) = 0;
    virtual int32_t GetMappedValue(char * szKey, char * szOut, int32_t nOutSize) = 0;
    virtual int32_t GetPersistentSetting() = 0;
    virtual void SavePersistentSetting(int32_t nPersistent) = 0;
    virtual void ClearAccountMappings() = 0;
    virtual ~ChatIgnoreList();

    // Storm's inline operator delete (SMemFree with the "delete" tag), which the scalar deleting
    // destructors expand. A list is built with placement new on a Storm block (`::new (SMemAlloc(...))`),
    // whose unwind funclet frees through the global placement delete.
    static void operator delete(void * pMem) {
      if (pMem) {
        Storm::Source::SMem::SMemFree(pMem, "delete", -1, 0);
      }
    }
};
#endif // D2_DEFINED_ChatIgnoreList