#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

// Forward declarations
class IgnoreList;

#include "Source/D2Common/Chat/Ignorelist/ChatIgnoreList.h"

// Data types IgnoreList: the game's chat ignore list, the one implementation of the ChatIgnoreList interface.

D2_PACKED_BEGIN class __attribute__((packed)) IgnoreList : public ChatIgnoreList {
public:
    TSHashTable<StringEntryNode, HASHKEY_STRI> tIgnoredPatterns;
    TSHashTable<StringEntryNode, HASHKEY_STRI> tIgnoredAccounts;
    TSHashTable<MappingEntryNode, HASHKEY_STRI> tAccountMappings;
    FILE * pAppendFile;
    char szIgnoreFilePath[260]; // MAX_PATH ignore-list file path; ctor memsets 0x104 then STRING_CopyStringWithSetLength(exe dir + filename, 0x104)
    int32_t nPersistentIgnore; // "Persistent Ignore" registry value; returned by GetPersistentSetting and written by SavePersistentSetting

    IgnoreList();
    virtual int32_t AddByPattern(char * szPattern);
    virtual int32_t RemoveByPattern(char * szPattern);
    virtual int32_t CheckIgnored(char * szPlayerName);
    virtual int32_t AddByAccountName(char * szAccountName);
    virtual int32_t RemoveByAccountName(char * szAccountName);
    virtual int32_t CheckAccountNameIgnored(char * szAccountName);
    virtual BOOL AddAccountMapping(char * szRaw, int32_t nRawLen);
    virtual int32_t GetMappedValue(char * szKey, char * szOut, int32_t nOutSize);
    virtual int32_t GetPersistentSetting();
    virtual void SavePersistentSetting(int32_t nPersistent);
    virtual void ClearAccountMappings();
    virtual ~IgnoreList();
}; D2_PACKED_END

namespace D2Common::Chat::Ignorelist::IgnoreList {

int32_t __thiscall AppendLineToFile(::IgnoreList * pThis, char * szLine);
// Writes the ignore list to its file: one ignored name pattern per line, then each ignored account prefixed with '!'.
int32_t __thiscall SaveToFile(::IgnoreList * pThis);
int32_t __thiscall CheckCharNameIgnored(::IgnoreList * pThis, char * szCharName);
void __thiscall LoadFromFile(::IgnoreList * pThis);

} // namespace D2Common::Chat::Ignorelist::IgnoreList