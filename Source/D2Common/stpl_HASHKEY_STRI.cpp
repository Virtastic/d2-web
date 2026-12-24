#include "Source/Storm/Storm.h"
#include "Source/Storm/H/stpl.h"
#include "Source/D2Headers/d2_platform.h"

::HASHKEY_STRI * __thiscall Constructor2(::HASHKEY_STRI * pThis, char * szKey) {
    char* pszDup = Storm::Source::SSTR::SStrDup(szKey);
    pThis->szString = pszDup;
    return pThis;
}

void HASHKEY_STRI::Destructor() {
    if (!this->szString) {
      return;
    }

    Storm::Source::SMem::SMemFree(this->szString, "d:\\diablo2\\Diablo2\\3rdparty\\storm\\h\\stpl.h", 0x5e4, 0);
}

::HASHKEY_STRI * __thiscall Assign2(::HASHKEY_STRI * pThis, ::HASHKEY_STRI * pSource) {
    if (pThis->szString) {
      Storm::Source::SMem::SMemFree(pThis->szString, "d:\\diablo2\\Diablo2\\3rdparty\\storm\\h\\stpl.h", 0x5e9, 0);
    }

    char* pszDup = Storm::Source::SSTR::SStrDup(pSource->szString);
    pThis->szString = pszDup;
    return pThis;
}

::HASHKEY_STRI * HASHKEY_STRI::Constructor(char * szKey) {
    char* pszDup = Storm::Source::SSTR::SStrDup(szKey);
    this->szString = pszDup;
    return this;
}

int32_t HASHKEY_STRI::Equals(::HASHKEY_STRI * pOther) {
    int32_t nCmpResult = Storm::Source::SSTR::SStrCmpI(this->szString, pOther->szString, 0x7fffffff);
    return (uint32_t)!nCmpResult;
}
