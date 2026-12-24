#include "Source/D2CMP/Src/CelCmp/CELLIST.h"
#include "Source/D2Common/Chat/Ignorelist/MappingEntryNode.h"
#include "Source/D2Headers/d2_platform.h"

template<> void TSHashTable<MappingEntryNode, HASHKEY_STRI>::Clear2() {
    ((TSHashTable<::CELLIST, HASHKEY_NONE>*)this)->InternalClear(0);
}

// Static data members

