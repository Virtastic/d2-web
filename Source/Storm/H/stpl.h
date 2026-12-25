#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#include "Source/Storm/H/CCritSect.h"

// The hash table's operator delete frees through Storm (declared as Storm.h does).
namespace Storm::Source::SMem {
extern "C" BOOL __stdcall SMemFree(void * pObject, char * szFile, int32_t nLine, DWORD dwFlags);
} // namespace Storm::Source::SMem

// Class templates
template<class T> class TSLink;
template<class T> class TSGetLink;
template<class T, class TGetLink> class TSList;
// The link offset of TSHashObjectChunk<T, TKey> (nArrayAlloc, nArrayCount, pArray, nArrayChunk, then m_link
// at pointer alignment): 0x10 in the original game, 0x18 with 8-byte pointers. The chunk lists are instantiated with it;
// stpl_CELLIST.cpp checks it against offsetof.
#define STPL_CHUNK_LINK_OFFSET 0x18

template<class T, int OFFSET> class TSExplicitList;
template<class T> class TSGrowableArray;
template<class T, class TKey> class TSHashObject;
template<class T, class TKey> class TSHashObjectChunk;
template<class T, class TKey> class TSHashTable;
template<class T, class TKey, int N> class TSHashTableReuse;
template<class T, class THandle, int N> class TSExportTableSimple;
template<class T, class THandle, class TLockedHandle, class TSync, int N> class TSExportTableSync;

struct ARCHIVEREC;
struct BREAKCMD;
struct CELLIST;
struct CMDDEF;
struct EVENTREC;
struct FILEREC;
struct HANDLER;
struct HCELLIST__;
struct HLOCKEDCELLIST__;
struct HSGAMEDATALOCK__;
struct HSGAMEDATA__;
struct MappingEntryNode;
struct SGAMEDATA;
struct StormLinkStrc;
struct StormLinkedListStrc;
struct StringEntryNode;
struct TCELENTRY;
struct WNDREC;

class HASHKEY_NONE {
public:
    uint8_t field_0x0;
};

class HASHKEY_STRI {
public:
    char * szString;

    void Destructor();
    HASHKEY_STRI(char * szKey);
    ~HASHKEY_STRI();
    ::HASHKEY_STRI * Constructor(char * szKey);
    ::HASHKEY_STRI * Constructor();
    int32_t Equals(::HASHKEY_STRI * pOther);
    ::HASHKEY_STRI * Assign(::HASHKEY_STRI * pSource);
};

template<class T>
class TSLink {
public:
    TSLink<T>* m_prevlink; // previous node's link, or the list head's own terminator link
    intptr_t m_next; // address of the next element (not its link), or ~address of the list terminator at the end

    void Constructor();
    void Unlink();
    TSLink<T>* NextLink(intptr_t nLinkOffset);
    static void __fastcall LinkedListUnlinkSelf(StormLinkStrc* pNode);
    static void __fastcall LinkedListUnlinkSelf2(StormLinkStrc* pNode);
};

template<class T, class TGetLink>
class TSList {
public:
    int m_linkoffset;
    TSLink<T> m_terminator; // the head's own link: m_prevlink = last link (self when empty), m_next = first element or ~&m_terminator when empty

    void UnlinkAll();
    TSLink<T>* Link(T* ptr);
    void LinkNode(T* ptr, uint32_t nLinkType, T* pExisting);
    T* Next(T* ptr);
    void UnlinkNode(T* ptr);
    T* RawNext(T* ptr);
    void Destructor();
    TSList<T, TGetLink>* CopyConstructor(TSList<T, TGetLink>* pSource);
    void SetLinkOffset(int32_t nLinkOffset);
    TSList<T, TGetLink>* Constructor();
    T* NewNode(uint32_t nLinkType, uint32_t nExtraBytes, uint32_t dwFlags);
    void Clear();
    T* DeleteNode(T* ptr);
};

template<class T, int OFFSET>
class TSExplicitList {
public:
    int m_linkoffset;
    TSLink<T> m_terminator; // the head's own link: m_prevlink = last link (self when empty), m_next = first element or ~&m_terminator when empty

    void Assign(TSExplicitList<T, OFFSET>* pSource);
    TSLink<T>* Link(T* pNode);
    static uint32_t* __fastcall TSLinkConstructor(uint32_t* pLink);
    static void __fastcall LinkedListUnlinkSelf(StormLinkStrc* pNode);
    static uint32_t* __fastcall TSLinkConstructor2(uint32_t* pData);
    void UnlinkNode(T* pNode);
    void SetLinkOffset(int32_t nLinkOffset);
    TSExplicitList<T, OFFSET>* CopyConstructor(TSExplicitList<T, OFFSET>* pSource);
    void UnlinkAll();
    void ChangeLinkOffset(int32_t nLinkOffset);
    static StormLinkedListStrc* __fastcall TSListConstructor(StormLinkedListStrc* pList);
    void HashObjectDestructorThunk();
    ~TSExplicitList();
    void Destructor();
    TSExplicitList<T, OFFSET>* Constructor();
    void PlacementConstructor();
    void Clear();
    TSExplicitList<T, OFFSET>* ScalarDeletingDestructor(uint32_t dwFlags);
    void HashObjectDestructorThunk2();
    void LinkNode(T* pNode, uint32_t nLinkType, T* pExisting);
    static uint32_t* __fastcall ClearFourWordsAfterFirst(uint32_t* pData);
    static uint32_t* __fastcall ClearFourWordsAfterFirst2(uint32_t* pData);
    T* NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);
    T* RawNext(T* pNode);
    T* Next(T* pNode);
    T* DeleteNode(T* pNode);
    static void __fastcall LinkedListUnlinkSelf2(StormLinkStrc* pNode);
    static StormLinkedListStrc* __fastcall InitList(StormLinkedListStrc* pList);
    static uint32_t* __fastcall InitLink(uint32_t* pData);
    static void __fastcall LinkedListUnlinkSelf3(StormLinkStrc* pNode);
    void ConstructInPlace();
    static void* __fastcall ClearFourWordsAfterFirst3(void* pData, int nUnused, int nUnused2);
    void Constructor2();
    void Constructor3();
};

template<class T>
class TSGrowableArray {
public:
    uint32_t m_alloc; // allocated element count
    uint32_t m_count; // used element count
    T* m_data; // element buffer
    uint32_t m_chunk; // growth granularity; 0 = CalcChunkSize picks one

    TSGrowableArray<T>* Constructor();
    ~TSGrowableArray();
    T* OperatorIndex(uint32_t nIndex);
    static int ReturnFour();
    uint32_t CalcChunkSize(uint32_t nCount);
    static uint32_t __stdcall RoundToMultiple(uint32_t nValue, uint32_t nMultiple);
    void Destructor();
    void ReallocData(uint32_t nAlloc);
    void GrowableArrayDestructorThunk();
    static void __fastcall UnlinkAndDestroy(TSGrowableArray<::SGAMEDATA>* pArray);
    static TSGrowableArray<T>* __fastcall Constructor2(TSGrowableArray<T>* pArray);
    void Reserve(uint32_t nCount, int32_t bRound);
    void SetCount(uint32_t nCount);
    TSGrowableArray<T>* ScalarDeletingDestructor(uint32_t dwFlags);
    void Clear();
    T* New();
    void ReserveNoRound(uint32_t nCount);
    void DestructorUnwindThunk2();
    void DestructorUnwindThunk3();
    TSGrowableArray<T>* ReturnThis();
    void DestructorUnwindThunk4();
    void DestructorUnwindThunk5();
    void DestructorUnwindThunk6();
    static void __fastcall ConstructElement(T* pElement);
    static void __fastcall CopyConstructElement(T* pElement, T* pSource);
};

template<class T, class TKey>
class TSHashObject {
public:
    uint32_t m_hashval; // Hash table key / game token from QServer
    TSLink<T> m_linktoslot;
    TSLink<T> m_linktofull;
    TKey m_key;

    TSHashObject<T, TKey>* Constructor();
    void Destructor();
};

template<class T, class TKey>
class TSHashObjectChunk {
public:
    uint32_t nArrayAlloc;
    uint32_t nArrayCount;
    T* pArray;
    uint32_t nArrayChunk;
    TSLink<TSHashObjectChunk<T, TKey>> m_link;

    TSHashObjectChunk<T, TKey>* ScalarDeletingDestructor(uint32_t dwFlags);
};

template<class T, class TKey>
class TSHashTable {
public:
    // 0x00 holds the vptr: the table is polymorphic.
    TSExplicitList<T, -572662307> tFullList;
    uint32_t nFullnessIndicator;
    TSGrowableArray<TSExplicitList<T, -572662307>> tSlotListArray;
    uint32_t nSlotMask;

    void InternalClear(int32_t bUnlinkOnly);
    TSHashTable();
    // The vtable's order: InternalDelete, InternalNew, the scalar deleting destructor, Destroy.
    virtual void InternalDelete(T* pNode);
    virtual T* InternalNew(TSExplicitList<T, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
    virtual ~TSHashTable();
    virtual void Destroy();
    // Frees through Storm.
    static void operator delete(void * pMem) {
      if (pMem) {
        Storm::Source::SMem::SMemFree(pMem, "delete", -1, 0);
      }
    }
    void Clear();
    void Unlink(T* pNode);
    void Delete(T* pNode);
    T* Ptr(uint32_t dwHashVal, TKey* pKey);
    void GrowListArray();
    int32_t MonitorFullness(uint32_t nSlot);
    T* New(uint32_t dwHashVal, TKey* pKey, uint32_t nExtraBytes, uint32_t dwFlags);
    uint32_t CalcSlot(uint32_t dwHashVal);
    void Clear2();
    T* Next(T* pNode);
    T* DeleteNode(T* pNode);
    T* Ptr2(char* szKey);
    T* New2(char* szKey, uint32_t nExtraBytes, uint32_t dwFlags);
};

template<class T, class TKey, int N>
class TSHashTableReuse : public TSHashTable<T, TKey> {
public:
    TSExplicitList<T, -572662307> tReuseList;
    uint32_t nChunkSize;
    TSExplicitList<TSHashObjectChunk<T, TKey>, STPL_CHUNK_LINK_OFFSET> tChunkList;

    void InternalDestroy();
    TSHashTableReuse();
    virtual void InternalDelete(T* pNode);
    virtual T* InternalNew(TSExplicitList<T, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
    virtual ~TSHashTableReuse();
    virtual void Destroy();
    void DestructorThunk();
    uint8_t SubtractFirstTwoWordsLowByte();
};

template<class T, class THandle, int N>
class TSExportTableSimple : public TSHashTableReuse<T, HASHKEY_NONE, N> {
public:
    HASHKEY_NONE tKey;
    uint32_t nSequence;
    int32_t bWrapped;

    TSExportTableSimple();
    void Delete(T* pNode);
    T* Ptr(uint32_t nHandle);
    uint32_t GenerateUniqueHandle();
    T* New(uint32_t* pHandle);
};

template<class T, class THandle, class TLockedHandle, class TSync, int N>
class TSExportTableSync : public TSExportTableSimple<T, THandle, N> {
public:
    // The lock deletes its critical section as a member, after the body of the table's implicit
    // destructor: that destructor leaves the vptr alone and runs straight into the base's.
    struct SyncMember : TSync {
      ~SyncMember() {
        DeleteCriticalSection(&this->m_critsect);
      }
    };

    SyncMember tSync;

    TSExportTableSync();
    void SyncLeaveLock(int32_t nLockedHandle);
    void Unlock(int32_t nLockedHandle);
    void DeleteUnlock(T* pNode, int32_t nLockedHandle);
    T* Lock(uint32_t nHandle, int32_t* pLockedHandle, int32_t bForWriting);
    T* NewLock(uint32_t* pHandle, int32_t* pLockedHandle);
    void SyncEnterLock(int32_t* pLockedHandle, int32_t bForWriting);
    int32_t IsForWriting(int32_t nLockedHandle);
};

// An unlinked link.
template<class T>
inline void TSLink<T>::Constructor() {
    this->m_prevlink = 0;
    this->m_next = 0;
}

// Takes a linked link out of its list: the next link's back pointer skips it, the previous
// link's next takes its next, and it is left unlinked.
template<class T>
inline void TSLink<T>::Unlink() {
    TSLink<T>* pPrev = this->m_prevlink;
    if (pPrev) {
      *(TSLink<T>**)D2_StormNextLink(this, -1) = pPrev;
      this->m_prevlink->m_next = this->m_next;
      this->m_prevlink = 0;
      this->m_next = 0;
    }
}

// Sets the link offset and resets the terminator to empty: it links to itself and its next
// is the complement of its address.
template<class T, int OFFSET>
inline void TSExplicitList<T, OFFSET>::SetLinkOffset(int32_t nLinkOffset) {
    this->m_linkoffset = nLinkOffset;
    this->m_terminator.m_prevlink = &this->m_terminator;
    this->m_terminator.m_next = ~(uintptr_t)&this->m_terminator;
}

// An empty list that links its nodes at OFFSET.
template<class T, int OFFSET>
inline TSExplicitList<T, OFFSET>* TSExplicitList<T, OFFSET>::Constructor() {
    this->m_terminator.Constructor();
    this->SetLinkOffset(OFFSET);
    return this;
}

// Copy constructor: takes pSource's link offset and starts empty; returns this.
template<class T, int OFFSET>
inline TSExplicitList<T, OFFSET>* TSExplicitList<T, OFFSET>::CopyConstructor(TSExplicitList<T, OFFSET>* pSource) {
    this->m_terminator.Constructor();
    this->SetLinkOffset(pSource->m_linkoffset);
    return this;
}

// Unlinks every node, head first, until the list is empty.
template<class T, int OFFSET>
inline void TSExplicitList<T, OFFSET>::UnlinkAll() {
    while (true) {
      intptr_t nNode = this->m_terminator.m_next > 0 ? this->m_terminator.m_next : 0;
      if (!nNode) {
        break;
      }

      ((TSLink<T>*)(this->m_linkoffset + nNode))->Unlink();
    }
}

// Changes the link offset; when it differs, unlinks every node first and resets the terminator.
template<class T, int OFFSET>
inline void TSExplicitList<T, OFFSET>::ChangeLinkOffset(int32_t nLinkOffset) {
    if (nLinkOffset != this->m_linkoffset) {
      this->UnlinkAll();
      this->SetLinkOffset(nLinkOffset);
    }
}

// Unlinks every node, then the terminator unlinks itself (TSLink's destructor).
template<class T, int OFFSET>
inline TSExplicitList<T, OFFSET>::~TSExplicitList() {
    this->UnlinkAll();
    this->m_terminator.Unlink();
}

// Destructor: unlinks every node, then the terminator unlinks itself (TSLink's destructor).
template<class T, int OFFSET>
inline void TSExplicitList<T, OFFSET>::Destructor() {
    this->UnlinkAll();
    this->m_terminator.Unlink();
}

// Sets the link offset and resets the terminator to empty.
template<class T, class TGetLink>
inline void TSList<T, TGetLink>::SetLinkOffset(int32_t nLinkOffset) {
    this->m_linkoffset = nLinkOffset;
    this->m_terminator.m_prevlink = &this->m_terminator;
    this->m_terminator.m_next = ~(uintptr_t)&this->m_terminator;
}

// An empty list that links its nodes at offset 0.
template<class T, class TGetLink>
inline TSList<T, TGetLink>* TSList<T, TGetLink>::Constructor() {
    this->m_terminator.Constructor();
    this->SetLinkOffset(0);
    return this;
}

// Copy constructor: takes pSource's link offset and starts empty; returns this.
template<class T, class TGetLink>
inline TSList<T, TGetLink>* TSList<T, TGetLink>::CopyConstructor(TSList<T, TGetLink>* pSource) {
    this->m_terminator.Constructor();
    this->SetLinkOffset(pSource->m_linkoffset);
    return this;
}

// Destructor: unlinks every node, then the terminator unlinks itself (TSLink's destructor).
template<class T, class TGetLink>
inline void TSList<T, TGetLink>::Destructor() {
    this->UnlinkAll();
    this->m_terminator.Unlink();
}

// Destroys every element and frees the block.
template<class T>
inline TSGrowableArray<T>::~TSGrowableArray() {
    this->Destructor();
}

// An empty array.
template<class T>
inline TSGrowableArray<T>* TSGrowableArray<T>::Constructor() {
    this->m_alloc = 0;
    this->m_count = 0;
    this->m_data = 0;
    this->m_chunk = 0;
    return this;
}

// The growth step for nCount elements: below a block's worth (256 bytes of elements, at least 8)
// the largest power of two not above nCount, else the block size, which it also keeps as the step.
template<class T>
inline uint32_t TSGrowableArray<T>::CalcChunkSize(uint32_t nCount) {
    if (nCount < (256 / sizeof(T) > 8 ? 256 / sizeof(T) : 8)) {
      while (nCount & nCount - 1) {
        nCount &= nCount - 1;
      }

      if (nCount < 1) {
        return 1;
      }
    } else {
      this->m_chunk = 256 / sizeof(T) > 8 ? 256 / sizeof(T) : 8;
      nCount = this->m_chunk;
    }

    return nCount;
}

// The elements SetCount and ReallocData build in place (`new (pElement) T`, `new (pElement) T(*pSource)`):
// the placement operator new does not throw, so a null element is skipped.
template<class T>
inline void __fastcall TSGrowableArray<T>::ConstructElement(T* pElement) {
    if (pElement) {
      pElement->Constructor();
    }
}

template<class T>
inline void __fastcall TSGrowableArray<T>::CopyConstructElement(T* pElement, T* pSource) {
    if (pElement) {
      pElement->CopyConstructor(pSource);
    }
}

// The string key's default constructor: no string.
inline ::HASHKEY_STRI * HASHKEY_STRI::Constructor() {
    this->szString = 0;
    return this;
}

// A hash object starts unlinked from its slot and full lists, with a default key.
template<class T, class TKey>
inline TSHashObject<T, TKey>* TSHashObject<T, TKey>::Constructor() {
    this->m_linktoslot.Constructor();
    this->m_linktofull.Constructor();
    this->m_key.Constructor();
    return this;
}

// An export table numbers its handles from its own address; the table's members are built by
// the base constructors first.
template<class T, class THandle, int N>
inline TSExportTableSimple<T, THandle, N>::TSExportTableSimple() {
    this->nSequence = ~(uint32_t)(uintptr_t)this & 0xfffffff;
    this->bWrapped = 0;
}

template<class T, class THandle, class TLockedHandle, class TSync, int N>
inline TSExportTableSync<T, THandle, TLockedHandle, TSync, N>::TSExportTableSync() {
    InitializeCriticalSection(&this->tSync.m_critsect);
}

// Members, one explicit specialization per address

// TSExplicitList<CELLIST, -572662307> Copies pSource's link offset and resets this list's terminator to
// empty.
template<> void TSExplicitList<CELLIST, -572662307>::Assign(TSExplicitList<::CELLIST, -572662307>* pSource);
template<> TSLink<::CELLIST>* TSExplicitList<CELLIST, -572662307>::Link(::CELLIST * pNode);
template<> void __fastcall TSExplicitList<CELLIST, -572662307>::LinkedListUnlinkSelf2(StormLinkStrc * pNode);
template<> ::CELLIST * TSExplicitList<CELLIST, -572662307>::RawNext(::CELLIST * pNode);
template<> void TSExplicitList<CELLIST, -572662307>::UnlinkNode(::CELLIST * pNode);
template<> ::CELLIST * TSExplicitList<CELLIST, -572662307>::Next(::CELLIST * pNode);
template<> void TSExplicitList<CELLIST, -572662307>::LinkNode(::CELLIST * pNode, uint32_t nLinkType, ::CELLIST * pExisting);
template<> __attribute__((noinline)) inline void TSExplicitList<CELLIST, -572662307>::UnlinkAll();
template<> StormLinkedListStrc * __fastcall TSExplicitList<CELLIST, -572662307>::InitList(StormLinkedListStrc * pList);
template<> uint32_t * __fastcall TSExplicitList<CELLIST, -572662307>::InitLink(uint32_t * pData);
template<> void __fastcall TSExplicitList<CELLIST, -572662307>::LinkedListUnlinkSelf3(StormLinkStrc * pNode);
template<> void TSExplicitList<CELLIST, -572662307>::ConstructInPlace();
template<> TSExplicitList<::CELLIST, -572662307>* TSExplicitList<CELLIST, -572662307>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> __attribute__((noinline)) inline void TSExplicitList<CELLIST, -572662307>::Clear();
template<> ::CELLIST * TSExplicitList<CELLIST, -572662307>::DeleteNode(::CELLIST * pNode);
template<> ::CELLIST * TSExplicitList<CELLIST, -572662307>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);

// TSExplicitList<MappingEntryNode, -572662307>
template<> void TSExplicitList<MappingEntryNode, -572662307>::Assign(TSExplicitList<::MappingEntryNode, -572662307>* pSource);
template<> TSLink<::MappingEntryNode>* TSExplicitList<MappingEntryNode, -572662307>::Link(::MappingEntryNode * pNode);
template<> ::MappingEntryNode * TSExplicitList<MappingEntryNode, -572662307>::Next(::MappingEntryNode * pNode);
template<> void TSExplicitList<MappingEntryNode, -572662307>::LinkNode(::MappingEntryNode * pNode, uint32_t nLinkType, ::MappingEntryNode * pExisting);
template<> ::MappingEntryNode * TSExplicitList<MappingEntryNode, -572662307>::RawNext(::MappingEntryNode * pNode);
template<> void TSExplicitList<MappingEntryNode, -572662307>::UnlinkNode(::MappingEntryNode * pNode);
template<> ::MappingEntryNode * TSExplicitList<MappingEntryNode, -572662307>::DeleteNode(::MappingEntryNode * pNode);
template<> TSExplicitList<::MappingEntryNode, -572662307>* TSExplicitList<MappingEntryNode, -572662307>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSExplicitList<MappingEntryNode, -572662307>::Constructor3();
template<> ::MappingEntryNode * TSExplicitList<MappingEntryNode, -572662307>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);

// TSExplicitList<SGAMEDATA, -572662307> Copies pSource's link offset and resets this list's terminator to
// empty.
template<> void TSExplicitList<SGAMEDATA, -572662307>::Assign(TSExplicitList<::SGAMEDATA, -572662307>* pSource);
// Address of pNode's link in this list, or the terminator for a null node.
template<> TSLink<::SGAMEDATA>* TSExplicitList<SGAMEDATA, -572662307>::Link(::SGAMEDATA * pNode);
template<> uint32_t * __fastcall TSExplicitList<SGAMEDATA, -572662307>::TSLinkConstructor(uint32_t * pLink);
template<> void __fastcall TSExplicitList<SGAMEDATA, -572662307>::LinkedListUnlinkSelf(StormLinkStrc * pNode);
template<> uint32_t * __fastcall TSExplicitList<SGAMEDATA, -572662307>::TSLinkConstructor2(uint32_t * pData);
// Unlinks pNode from this list and clears its link.
template<> void TSExplicitList<SGAMEDATA, -572662307>::UnlinkNode(::SGAMEDATA * pNode);
template<> __attribute__((noinline)) inline void TSExplicitList<SGAMEDATA, -572662307>::UnlinkAll();
template<> StormLinkedListStrc * __fastcall TSExplicitList<SGAMEDATA, -572662307>::TSListConstructor(StormLinkedListStrc * pList);
template<> void TSExplicitList<SGAMEDATA, -572662307>::HashObjectDestructorThunk();
template<> void TSExplicitList<SGAMEDATA, -572662307>::PlacementConstructor();
template<> __attribute__((noinline)) inline void TSExplicitList<SGAMEDATA, -572662307>::Clear();
// Scalar deleting destructor: destructs, then SMemFree when dwFlags & 1; returns this.
template<> TSExplicitList<::SGAMEDATA, -572662307>* TSExplicitList<SGAMEDATA, -572662307>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSExplicitList<SGAMEDATA, -572662307>::HashObjectDestructorThunk2();
template<> __attribute__((noinline)) inline void TSExplicitList<SGAMEDATA, -572662307>::LinkNode(::SGAMEDATA * pNode, uint32_t nLinkType, ::SGAMEDATA * pExisting);
template<> uint32_t * __fastcall TSExplicitList<SGAMEDATA, -572662307>::ClearFourWordsAfterFirst(uint32_t * pData);
template<> uint32_t * __fastcall TSExplicitList<SGAMEDATA, -572662307>::ClearFourWordsAfterFirst2(uint32_t * pData);
template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);
template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::RawNext(::SGAMEDATA * pNode);
template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::Next(::SGAMEDATA * pNode);
template<> ::SGAMEDATA * TSExplicitList<SGAMEDATA, -572662307>::DeleteNode(::SGAMEDATA * pNode);

// TSExplicitList<StringEntryNode, -572662307>
template<> void TSExplicitList<StringEntryNode, -572662307>::Assign(TSExplicitList<::StringEntryNode, -572662307>* pSource);
template<> TSLink<::StringEntryNode>* TSExplicitList<StringEntryNode, -572662307>::Link(::StringEntryNode * pNode);
template<> void TSExplicitList<StringEntryNode, -572662307>::LinkNode(::StringEntryNode * pNode, uint32_t nLinkType, ::StringEntryNode * pExisting);
template<> ::StringEntryNode * TSExplicitList<StringEntryNode, -572662307>::RawNext(::StringEntryNode * pNode);
template<> void TSExplicitList<StringEntryNode, -572662307>::UnlinkNode(::StringEntryNode * pNode);
template<> ::StringEntryNode * TSExplicitList<StringEntryNode, -572662307>::Next(::StringEntryNode * pNode);
template<> TSExplicitList<::StringEntryNode, -572662307>* TSExplicitList<StringEntryNode, -572662307>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSExplicitList<StringEntryNode, -572662307>::Constructor2();
template<> ::StringEntryNode * TSExplicitList<StringEntryNode, -572662307>::DeleteNode(::StringEntryNode * pNode);
template<> ::StringEntryNode * TSExplicitList<StringEntryNode, -572662307>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);

// TSHashObjectChunk<CELLIST, HASHKEY_NONE>
template<> TSHashObjectChunk<::CELLIST, HASHKEY_NONE>* TSHashObjectChunk<CELLIST, HASHKEY_NONE>::ScalarDeletingDestructor(uint32_t dwFlags);

// TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>
template<> __attribute__((noinline)) inline void TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::UnlinkAll();
// Walk the chunk list and free all CelList object chunks
template<> __attribute__((noinline)) inline void TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::Clear();
// Copies pSource's link offset and resets this list's terminator to empty.
template<> void TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::Assign(TSExplicitList<TSHashObjectChunk<::CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>* pSource);
template<> void* __fastcall TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::ClearFourWordsAfterFirst3(void* pData, int nUnused, int nUnused2);
template<> void TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::LinkNode(TSHashObjectChunk<::CELLIST, HASHKEY_NONE>* pNode, uint32_t nLinkType, TSHashObjectChunk<::CELLIST, HASHKEY_NONE>* pExisting);
template<> TSHashObjectChunk<::CELLIST, HASHKEY_NONE>* TSExplicitList<TSHashObjectChunk<CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);

// TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>
template<> TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>::ScalarDeletingDestructor(uint32_t dwFlags);

// TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>
template<> __attribute__((noinline)) inline void TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::UnlinkAll();
template<> __attribute__((noinline)) inline void TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::Clear();
template<> void TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::LinkNode(TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* pNode, uint32_t nLinkType, TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* pExisting);
template<> TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>* TSExplicitList<TSHashObjectChunk<SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>::NewNode(uint32_t nLocation, uint32_t nExtraBytes, uint32_t dwFlags);

// TSExportTableSimple<CELLIST, HCELLIST__*, 0>
template<> void TSExportTableSimple<CELLIST, HCELLIST__*, 0>::Delete(::CELLIST * pNode);
template<> ::CELLIST * TSExportTableSimple<CELLIST, HCELLIST__*, 0>::Ptr(uint32_t nHandle);
template<> __attribute__((noinline)) inline uint32_t TSExportTableSimple<CELLIST, HCELLIST__*, 0>::GenerateUniqueHandle();
// Allocate the next available hash key from the CEL hash table and insert the new CEL list entry
template<> ::CELLIST * TSExportTableSimple<CELLIST, HCELLIST__*, 0>::New(uint32_t * pHandle);

// TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>
template<> void TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::Delete(::SGAMEDATA * pNode);
template<> ::SGAMEDATA * TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::Ptr(uint32_t nHandle);
template<> __attribute__((noinline)) inline uint32_t TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::GenerateUniqueHandle();
template<> ::SGAMEDATA * TSExportTableSimple<SGAMEDATA, HSGAMEDATA__*, 0>::New(uint32_t * pHandle);

// TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>
template<> void TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::SyncEnterLock(int32_t * pLockedHandle, int32_t bForWriting);
template<> int32_t TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::IsForWriting(int32_t nLockedHandle);
template<> void TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::Unlock(int32_t nLockedHandle);
template<> void TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::SyncLeaveLock(int32_t nLockedHandle);
template<> void TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::DeleteUnlock(::CELLIST * pNode, int32_t nLockedHandle);
template<> ::CELLIST * TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::Lock(uint32_t nHandle, int32_t * pLockedHandle, int32_t bForWriting);
template<> ::CELLIST * TSExportTableSync<CELLIST, HCELLIST__*, HLOCKEDCELLIST__*, CCritSect, 0>::NewLock(uint32_t * pHandle, int32_t * pLockedHandle);

// TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>
template<> void TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::SyncLeaveLock(int32_t nLockedHandle);
template<> void TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::Unlock(int32_t nLockedHandle);
template<> void TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::DeleteUnlock(::SGAMEDATA * pNode, int32_t nLockedHandle);
template<> ::SGAMEDATA * TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::Lock(uint32_t nHandle, int32_t * pLockedHandle, int32_t bForWriting);
template<> ::SGAMEDATA * TSExportTableSync<SGAMEDATA, HSGAMEDATA__*, HSGAMEDATALOCK__*, CCritSect, 0>::NewLock(uint32_t * pHandle, int32_t * pLockedHandle);

// TSGrowableArray<CELLIST>
template<> __attribute__((noinline)) inline void TSGrowableArray<CELLIST>::Destructor();
template<> uint32_t TSGrowableArray<CELLIST>::CalcChunkSize(uint32_t nCount);
// Resize the pool block array to nNewCapacity slots; realloc or alloc+copy; re-init moved nodes
template<> __attribute__((noinline)) inline void TSGrowableArray<CELLIST>::ReallocData(uint32_t nAlloc);
template<> void TSGrowableArray<CELLIST>::Reserve(uint32_t nCount, int32_t bRound);
template<> __attribute__((noinline)) inline ::CELLIST * TSGrowableArray<CELLIST>::New();
template<> void TSGrowableArray<CELLIST>::ReserveNoRound(uint32_t nCount);

// TSGrowableArray<SGAMEDATA>
template<> __attribute__((noinline)) inline void TSGrowableArray<SGAMEDATA>::Destructor();
template<> uint32_t TSGrowableArray<SGAMEDATA>::CalcChunkSize(uint32_t nCount);
// Static: rounds nValue up to a multiple of nMultiple.
template<> uint32_t __stdcall TSGrowableArray<SGAMEDATA>::RoundToMultiple(uint32_t nValue, uint32_t nMultiple);
template<> __attribute__((noinline)) inline void TSGrowableArray<SGAMEDATA>::ReallocData(uint32_t nAlloc);
template<> void TSGrowableArray<SGAMEDATA>::Reserve(uint32_t nCount, int32_t bRound);
template<> __attribute__((noinline)) inline ::SGAMEDATA * TSGrowableArray<SGAMEDATA>::New();
// Grows the capacity to m_count + nCount without rounding.
template<> void TSGrowableArray<SGAMEDATA>::ReserveNoRound(uint32_t nCount);

// TSGrowableArray<TSExplicitList<CELLIST, -572662307>>
template<> TSExplicitList<::CELLIST, -572662307>* TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::OperatorIndex(uint32_t nIndex);
template<> TSGrowableArray<TSExplicitList<CELLIST, -572662307>> * TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::ReturnThis();
template<> uint32_t TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::CalcChunkSize(uint32_t nCount);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::ReallocData(uint32_t nAlloc);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::Destructor();
template<> void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::Reserve(uint32_t nCount, int32_t bRound);
template<> void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::DestructorUnwindThunk4();
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::SetCount(uint32_t nCount);
template<> TSGrowableArray<TSExplicitList<CELLIST, -572662307>> * TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::Clear();
template<> void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::DestructorUnwindThunk5();
template<> void TSGrowableArray<TSExplicitList<CELLIST, -572662307>>::DestructorUnwindThunk6();

// TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>> operator[]: address of element nIndex (stride
// 0xc).
template<> TSExplicitList<::MappingEntryNode, -572662307>* TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::OperatorIndex(uint32_t nIndex);
template<> uint32_t __stdcall TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::RoundToMultiple(uint32_t nValue, uint32_t nMultiple);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::ReallocData(uint32_t nAlloc);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::Destructor();
template<> void TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::Reserve(uint32_t nCount, int32_t bRound);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::SetCount(uint32_t nCount);
template<> TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>> * TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>>::Clear();

// TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>> operator[]: address of element nIndex.
template<> TSExplicitList<::SGAMEDATA, -572662307>* TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::OperatorIndex(uint32_t nIndex);
template<> int TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::ReturnFour();
template<> inline uint32_t TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::CalcChunkSize(uint32_t nCount);
// Static: rounds nValue up to a multiple of nMultiple.
template<> uint32_t __stdcall TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::RoundToMultiple(uint32_t nValue, uint32_t nMultiple);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::ReallocData(uint32_t nAlloc);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::Destructor();
template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::GrowableArrayDestructorThunk();
template<> void __fastcall TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::UnlinkAndDestroy(TSGrowableArray<::SGAMEDATA>* pArray);
template<> TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>> * __fastcall TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::Constructor2(TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>> * pArray);
template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::Reserve(uint32_t nCount, int32_t bRound);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::SetCount(uint32_t nCount);
template<> TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>> * TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::Clear();
template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::DestructorUnwindThunk2();
template<> void TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>>::DestructorUnwindThunk3();

// TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>> operator[]: address of element nIndex (stride
// 0xc).
template<> TSExplicitList<::StringEntryNode, -572662307>* TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::OperatorIndex(uint32_t nIndex);
template<> uint32_t __stdcall TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::RoundToMultiple(uint32_t nValue, uint32_t nMultiple);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::ReallocData(uint32_t nAlloc);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::Destructor();
template<> void TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::Reserve(uint32_t nCount, int32_t bRound);
template<> __attribute__((noinline)) inline void TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::SetCount(uint32_t nCount);
template<> TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>> * TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::ScalarDeletingDestructor(uint32_t dwFlags);
template<> void TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>>::Clear();

// TSHashObject<CELLIST, HASHKEY_NONE>
template<> void TSHashObject<CELLIST, HASHKEY_NONE>::Destructor();

// TSHashObject<MappingEntryNode, HASHKEY_STRI>
template<> void TSHashObject<MappingEntryNode, HASHKEY_STRI>::Destructor();

// TSHashObject<SGAMEDATA, HASHKEY_NONE>
template<> __attribute__((noinline)) inline void TSHashObject<SGAMEDATA, HASHKEY_NONE>::Destructor();

// TSHashObject<StringEntryNode, HASHKEY_STRI>
template<> void TSHashObject<StringEntryNode, HASHKEY_STRI>::Destructor();

// TSHashTable<CELLIST, HASHKEY_NONE>
template<> uint32_t TSHashTable<CELLIST, HASHKEY_NONE>::CalcSlot(uint32_t dwHashVal);
template<> __attribute__((noinline)) inline void TSHashTable<CELLIST, HASHKEY_NONE>::Unlink(::CELLIST * pNode);
template<> void TSHashTable<CELLIST, HASHKEY_NONE>::Delete(::CELLIST * pNode);
template<> void TSHashTable<CELLIST, HASHKEY_NONE>::InternalClear(int32_t bUnlinkOnly);
template<> __attribute__((noinline)) inline ::CELLIST * TSHashTable<CELLIST, HASHKEY_NONE>::Ptr(uint32_t dwHashVal, HASHKEY_NONE * pKey);
template<> TSHashTable<CELLIST, HASHKEY_NONE>::~TSHashTable();
template<> ::CELLIST * TSHashTable<CELLIST, HASHKEY_NONE>::InternalNew(TSExplicitList<::CELLIST, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
template<> void TSHashTable<CELLIST, HASHKEY_NONE>::InternalDelete(::CELLIST * pNode);
template<> void TSHashTable<CELLIST, HASHKEY_NONE>::Destroy();
template<> __attribute__((noinline)) inline TSHashTable<CELLIST, HASHKEY_NONE>::TSHashTable();
// Rehash all CelList entries into a doubled bucket array
template<> void TSHashTable<CELLIST, HASHKEY_NONE>::GrowListArray();
// Check load factor; if chain too long trigger a rehash of the CelList hash table
template<> __attribute__((noinline)) inline int32_t TSHashTable<CELLIST, HASHKEY_NONE>::MonitorFullness(uint32_t nSlot);
template<> __attribute__((noinline)) inline ::CELLIST * TSHashTable<CELLIST, HASHKEY_NONE>::New(uint32_t dwHashVal, HASHKEY_NONE * pKey, uint32_t nExtraBytes, uint32_t dwFlags);

// TSHashTable<MappingEntryNode, HASHKEY_STRI>
template<> void TSHashTable<MappingEntryNode, HASHKEY_STRI>::Clear2();
// Test a flag bit in nBucketMask field of the hash table (variant 2)
template<> uint32_t TSHashTable<MappingEntryNode, HASHKEY_STRI>::CalcSlot(uint32_t dwHashVal);
template<> ::MappingEntryNode * TSHashTable<MappingEntryNode, HASHKEY_STRI>::Next(::MappingEntryNode * pNode);
template<> __attribute__((noinline)) inline void TSHashTable<MappingEntryNode, HASHKEY_STRI>::InternalClear(int32_t bUnlinkOnly);
template<> void TSHashTable<MappingEntryNode, HASHKEY_STRI>::Clear();
template<> ::MappingEntryNode * TSHashTable<MappingEntryNode, HASHKEY_STRI>::Ptr(uint32_t dwHashVal, ::HASHKEY_STRI * pKey);
template<> ::MappingEntryNode * TSHashTable<MappingEntryNode, HASHKEY_STRI>::Ptr2(char * szKey);
template<> __attribute__((noinline)) inline TSHashTable<MappingEntryNode, HASHKEY_STRI>::~TSHashTable();
template<> void TSHashTable<MappingEntryNode, HASHKEY_STRI>::InternalDelete(::MappingEntryNode * pNode);
template<> ::MappingEntryNode * TSHashTable<MappingEntryNode, HASHKEY_STRI>::InternalNew(TSExplicitList<::MappingEntryNode, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
template<> void TSHashTable<MappingEntryNode, HASHKEY_STRI>::Destroy();
template<> __attribute__((noinline)) inline void TSHashTable<MappingEntryNode, HASHKEY_STRI>::GrowListArray();
template<> TSHashTable<MappingEntryNode, HASHKEY_STRI>::TSHashTable();
// Check load factor and rehash the mapping entry hash table if chain length exceeds threshold
template<> __attribute__((noinline)) inline int32_t TSHashTable<MappingEntryNode, HASHKEY_STRI>::MonitorFullness(uint32_t nSlot);
template<> ::MappingEntryNode * TSHashTable<MappingEntryNode, HASHKEY_STRI>::New(uint32_t dwHashVal, ::HASHKEY_STRI * pKey, uint32_t nExtraBytes, uint32_t dwFlags);
template<> ::MappingEntryNode * TSHashTable<MappingEntryNode, HASHKEY_STRI>::New2(char * szKey, uint32_t nExtraBytes, uint32_t dwFlags);

// TSHashTable<SGAMEDATA, HASHKEY_NONE>
template<> __attribute__((noinline)) inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::InternalClear(int32_t bUnlinkOnly);
template<> __attribute__((noinline)) inline TSHashTable<SGAMEDATA, HASHKEY_NONE>::~TSHashTable();
template<> inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::InternalDelete(::SGAMEDATA * pNode);
template<> inline ::SGAMEDATA * TSHashTable<SGAMEDATA, HASHKEY_NONE>::InternalNew(TSExplicitList<::SGAMEDATA, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
template<> inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::Destroy();
template<> inline TSHashTable<SGAMEDATA, HASHKEY_NONE>::TSHashTable();
template<> void TSHashTable<SGAMEDATA, HASHKEY_NONE>::Clear();
template<> __attribute__((noinline)) inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::Unlink(::SGAMEDATA * pNode);
template<> void TSHashTable<SGAMEDATA, HASHKEY_NONE>::Delete(::SGAMEDATA * pNode);
template<> __attribute__((noinline)) inline ::SGAMEDATA * TSHashTable<SGAMEDATA, HASHKEY_NONE>::Ptr(uint32_t dwHashVal, HASHKEY_NONE * pKey);
// QServer game-token hash-table resize/rehash. Grows the game-token bucket array (pGameTokenHashBuckets) to
// 2*(old mask+1) entries via TSExplicitListArray_EnsureCount, detaching all existing intrusive list nodes
// into a temporary pending list, re-initializing every new bucket as an empty self-linked intrusive list,
// updating nGameTokenHashMask, then re-inserting each pending node into its new bucket by (token & newMask).
// Operates on the QServer (game-gateway) token->game lookup map using the engine's TSIntrusiveList helpers;
// the heavy negated-pointer arithmetic is the intrusive-list back-link idiom. Internal hash-map maintenance;
// no network I/O.
template<> __attribute__((noinline)) inline void TSHashTable<SGAMEDATA, HASHKEY_NONE>::GrowListArray();
template<> __attribute__((noinline)) inline int32_t TSHashTable<SGAMEDATA, HASHKEY_NONE>::MonitorFullness(uint32_t nSlot);
template<> __attribute__((noinline)) inline ::SGAMEDATA * TSHashTable<SGAMEDATA, HASHKEY_NONE>::New(uint32_t dwHashVal, HASHKEY_NONE * pKey, uint32_t nExtraBytes, uint32_t dwFlags);

// TSHashTable<StringEntryNode, HASHKEY_STRI>
// Test a flag bit in nBucketMask field of the hash table
template<> uint32_t TSHashTable<StringEntryNode, HASHKEY_STRI>::CalcSlot(uint32_t dwHashVal);
template<> __attribute__((noinline)) inline void TSHashTable<StringEntryNode, HASHKEY_STRI>::Unlink(::StringEntryNode * pNode);
template<> void TSHashTable<StringEntryNode, HASHKEY_STRI>::Delete(::StringEntryNode * pNode);
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::Next(::StringEntryNode * pNode);
template<> void TSHashTable<StringEntryNode, HASHKEY_STRI>::InternalClear(int32_t bUnlinkOnly);
template<> void TSHashTable<StringEntryNode, HASHKEY_STRI>::Clear();
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::DeleteNode(::StringEntryNode * pNode);
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::Ptr(uint32_t dwHashVal, ::HASHKEY_STRI * pKey);
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::Ptr2(char * szKey);
template<> __attribute__((noinline)) inline TSHashTable<StringEntryNode, HASHKEY_STRI>::~TSHashTable();
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::InternalNew(TSExplicitList<::StringEntryNode, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
template<> void TSHashTable<StringEntryNode, HASHKEY_STRI>::InternalDelete(::StringEntryNode * pNode);
template<> void TSHashTable<StringEntryNode, HASHKEY_STRI>::Destroy();
template<> __attribute__((noinline)) inline void TSHashTable<StringEntryNode, HASHKEY_STRI>::GrowListArray();
template<> TSHashTable<StringEntryNode, HASHKEY_STRI>::TSHashTable();
// Check load factor and rehash the string entry hash table if chain length exceeds threshold
template<> __attribute__((noinline)) inline int32_t TSHashTable<StringEntryNode, HASHKEY_STRI>::MonitorFullness(uint32_t nSlot);
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::New(uint32_t dwHashVal, ::HASHKEY_STRI * pKey, uint32_t nExtraBytes, uint32_t dwFlags);
template<> ::StringEntryNode * TSHashTable<StringEntryNode, HASHKEY_STRI>::New2(char * szKey, uint32_t nExtraBytes, uint32_t dwFlags);

// TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>
template<> void TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::InternalDestroy();
template<> TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::TSHashTableReuse();
template<> uint8_t TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::SubtractFirstTwoWordsLowByte();
// Free a pool node: flush its active CelList, unlink from free list, unlink both entries, then SMemFree
template<> void TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::InternalDelete(::CELLIST * pNode);
template<> ::CELLIST * TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::InternalNew(TSExplicitList<::CELLIST, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
// Destructor: free all chunk lists and pool nodes, unlink free lists, call base hash table dtor
template<> TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::~TSHashTableReuse();
// Clear all bucket chains and free all CelList chunk pools
template<> void TSHashTableReuse<CELLIST, HASHKEY_NONE, 0>::Destroy();

// TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>
template<> void TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::InternalDestroy();
template<> inline TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::~TSHashTableReuse();
template<> inline void TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::InternalDelete(::SGAMEDATA * pNode);
template<> inline ::SGAMEDATA * TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::InternalNew(TSExplicitList<::SGAMEDATA, -572662307>* pList, uint32_t nExtraBytes, uint32_t dwFlags);
template<> inline void TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::Destroy();
template<> __attribute__((noinline)) inline TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::TSHashTableReuse();
template<> void TSHashTableReuse<SGAMEDATA, HASHKEY_NONE, 0>::DestructorThunk();

// TSLink<CELLIST>
template<> TSLink<::CELLIST>* TSLink<CELLIST>::NextLink(intptr_t nLinkOffset);
template<> void __fastcall TSLink<CELLIST>::LinkedListUnlinkSelf2(StormLinkStrc * pNode);

// TSLink<CMDDEF>
template<> TSLink<CMDDEF> * TSLink<CMDDEF>::NextLink(intptr_t nLinkOffset);

// TSLink<MappingEntryNode>
template<> TSLink<::MappingEntryNode>* TSLink<MappingEntryNode>::NextLink(intptr_t nLinkOffset);

// TSLink<SGAMEDATA> Returns the link after this one; a negative link offset is derived from the neighbour.
template<> TSLink<::SGAMEDATA>* TSLink<SGAMEDATA>::NextLink(intptr_t nLinkOffset);
template<> void __fastcall TSLink<SGAMEDATA>::LinkedListUnlinkSelf(StormLinkStrc * pNode);

// TSLink<StringEntryNode>
template<> TSLink<::StringEntryNode>* TSLink<StringEntryNode>::NextLink(intptr_t nLinkOffset);

// TSList<ARCHIVEREC, TSGetLink<ARCHIVEREC>>
template<> __attribute__((noinline)) inline void TSList<ARCHIVEREC, TSGetLink<ARCHIVEREC>>::UnlinkAll();

// TSList<BREAKCMD, TSGetLink<BREAKCMD>>
template<> __attribute__((noinline)) inline void TSList<BREAKCMD, TSGetLink<BREAKCMD>>::UnlinkAll();

// TSList<CMDDEF, TSGetLink<CMDDEF>>
template<> TSLink<CMDDEF> * TSList<CMDDEF, TSGetLink<CMDDEF>>::Link(CMDDEF * ptr);
template<> __attribute__((noinline)) inline void TSList<CMDDEF, TSGetLink<CMDDEF>>::LinkNode(CMDDEF * ptr, uint32_t nLinkType, CMDDEF * pExisting);
template<> CMDDEF * TSList<CMDDEF, TSGetLink<CMDDEF>>::Next(CMDDEF * ptr);
template<> void TSList<CMDDEF, TSGetLink<CMDDEF>>::UnlinkNode(CMDDEF * ptr);
template<> CMDDEF * TSList<CMDDEF, TSGetLink<CMDDEF>>::RawNext(CMDDEF * ptr);
template<> __attribute__((noinline)) inline void TSList<CMDDEF, TSGetLink<CMDDEF>>::UnlinkAll();
template<> CMDDEF * TSList<CMDDEF, TSGetLink<CMDDEF>>::NewNode(uint32_t nLinkType, uint32_t nExtraBytes, uint32_t dwFlags);
template<> void TSList<CMDDEF, TSGetLink<CMDDEF>>::Clear();
template<> CMDDEF * TSList<CMDDEF, TSGetLink<CMDDEF>>::DeleteNode(CMDDEF * ptr);

// TSList<EVENTREC, TSGetLink<EVENTREC>>
template<> __attribute__((noinline)) inline void TSList<EVENTREC, TSGetLink<EVENTREC>>::UnlinkAll();

// TSList<FILEREC, TSGetLink<FILEREC>>
template<> __attribute__((noinline)) inline void TSList<FILEREC, TSGetLink<FILEREC>>::UnlinkAll();

// TSList<HANDLER, TSGetLink<HANDLER>> TSList<HANDLER>::UnlinkAll on SErr's handler list: unlinks every node
// without freeing it. The T of its name is from the list's delete tag .?AUHANDLER@@.
template<> __attribute__((noinline)) inline void TSList<HANDLER, TSGetLink<HANDLER>>::UnlinkAll();

// TSList<TCELENTRY, TSGetLink<TCELENTRY>>
template<> TSLink<::TCELENTRY>* TSList<TCELENTRY, TSGetLink<TCELENTRY>>::Link(::TCELENTRY * ptr);
template<> __attribute__((noinline)) inline void TSList<TCELENTRY, TSGetLink<TCELENTRY>>::LinkNode(::TCELENTRY * ptr, uint32_t nLinkType, ::TCELENTRY * pExisting);
template<> ::TCELENTRY * TSList<TCELENTRY, TSGetLink<TCELENTRY>>::Next(::TCELENTRY * ptr);
template<> void TSList<TCELENTRY, TSGetLink<TCELENTRY>>::UnlinkNode(::TCELENTRY * ptr);
template<> ::TCELENTRY * TSList<TCELENTRY, TSGetLink<TCELENTRY>>::RawNext(::TCELENTRY * ptr);
template<> __attribute__((noinline)) inline void TSList<TCELENTRY, TSGetLink<TCELENTRY>>::UnlinkAll();
template<> ::TCELENTRY * TSList<TCELENTRY, TSGetLink<TCELENTRY>>::NewNode(uint32_t nLinkType, uint32_t nExtraBytes, uint32_t dwFlags);
template<> void TSList<TCELENTRY, TSGetLink<TCELENTRY>>::Clear();
template<> ::TCELENTRY * TSList<TCELENTRY, TSGetLink<TCELENTRY>>::DeleteNode(::TCELENTRY * ptr);

// TSList<WNDREC, TSGetLink<WNDREC>>
template<> __attribute__((noinline)) inline void TSList<WNDREC, TSGetLink<WNDREC>>::UnlinkAll();

TSLink<::SGAMEDATA>* __thiscall NextLink2(TSLink<::SGAMEDATA>* pThis, intptr_t nLinkOffset);
TSLink<::SGAMEDATA>* __thiscall Link2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, ::SGAMEDATA * pNode);
void __thiscall SetLinkOffset2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, int32_t nLinkOffset);
void __thiscall UnlinkNode2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, ::SGAMEDATA * pNode);
void __thiscall Destructor2(TSExplicitList<::SGAMEDATA, -572662307>* pThis);
TSExplicitList<::SGAMEDATA, -572662307>* __thiscall CopyConstructor2(TSExplicitList<::SGAMEDATA, -572662307>* pThis, TSExplicitList<::SGAMEDATA, -572662307>* pSource);
void __thiscall Destructor2(TSExplicitList<TSHashObjectChunk<::SGAMEDATA, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>* pThis);
void __thiscall Destructor3(TSExplicitList<::SGAMEDATA, -572662307>* pThis);
void __thiscall DestructorUnwindThunk(TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>> * pThis);
void __thiscall SetCount2(TSGrowableArray<TSExplicitList<SGAMEDATA, -572662307>> * pThis, uint32_t nCount);
TSLink<::CELLIST>* __thiscall NextLink2(TSLink<::CELLIST>* pThis, intptr_t nLinkOffset);
TSLink<::CELLIST>* __thiscall NextLink3(TSLink<::CELLIST>* pThis, intptr_t nLinkOffset);
TSLink<::CELLIST>* __thiscall Link2(TSExplicitList<::CELLIST, -572662307>* pThis, ::CELLIST * ptr);
void __thiscall SetLinkOffset2(TSExplicitList<::CELLIST, -572662307>* pThis, int32_t nLinkOffset);
void __thiscall UnlinkNode2(TSExplicitList<::CELLIST, -572662307>* pThis, ::CELLIST * ptr);
void __thiscall Destructor2(TSExplicitList<::CELLIST, -572662307>* pThis);
void __thiscall Destructor2(TSExplicitList<TSHashObjectChunk<::CELLIST, HASHKEY_NONE>, STPL_CHUNK_LINK_OFFSET>* pThis);
void __thiscall Destructor3(TSExplicitList<::CELLIST, -572662307>* pThis);
void __thiscall Destructor2(::CELLIST * pThis);
void __thiscall DestructorUnwindThunk(TSGrowableArray<TSExplicitList<CELLIST, -572662307>> * pThis);
void __thiscall SetCount2(TSGrowableArray<TSExplicitList<CELLIST, -572662307>> * pThis, uint32_t nCount);
::HASHKEY_STRI * __thiscall Constructor2(::HASHKEY_STRI * pThis, char * szKey);
::HASHKEY_STRI * __thiscall Assign2(::HASHKEY_STRI * pThis, ::HASHKEY_STRI * pSource);
TSExplicitList<::StringEntryNode, -572662307>* __thiscall CopyConstructor2(TSExplicitList<::StringEntryNode, -572662307>* pThis, TSExplicitList<::StringEntryNode, -572662307>* pSource);
void __thiscall Destructor2(TSExplicitList<::StringEntryNode, -572662307>* pThis);
void __thiscall Destructor2(TSExplicitList<::MappingEntryNode, -572662307>* pThis);
TSExplicitList<::MappingEntryNode, -572662307>* __thiscall CopyConstructor2(TSExplicitList<::MappingEntryNode, -572662307>* pThis, TSExplicitList<::MappingEntryNode, -572662307>* pSource);
void __thiscall Destructor4(TSExplicitList<::StringEntryNode, -572662307>* pThis);
void __thiscall Destructor4(TSExplicitList<::MappingEntryNode, -572662307>* pThis);
void __thiscall DestructorThunk(TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>> * pThis);
void __thiscall DestructorThunk(TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>> * pThis);
void __thiscall SetCount2(TSGrowableArray<TSExplicitList<StringEntryNode, -572662307>> * pThis, uint32_t nCount);
void __thiscall SetCount2(TSGrowableArray<TSExplicitList<MappingEntryNode, -572662307>> * pThis, uint32_t nCount);
