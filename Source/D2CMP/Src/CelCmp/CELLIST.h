#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/H/stpl.h"

// Forward declarations
struct StormLinkedListStrc;

D2_PACKED_BEGIN struct __attribute__((packed)) CELLIST : public TSHashObject<CELLIST, HASHKEY_NONE> {
    uint32_t dwFlags;
    uint32_t nFormat;
    void * pRawData;
    uint32_t nFrameCount;
    uint32_t nDirections;
    TSList<TCELENTRY, TSGetLink<TCELENTRY>> m_frames;

    ::CELLIST * Constructor();
    ::CELLIST * CopyConstructor(::CELLIST * pSource);
    void Destructor();
}; D2_PACKED_END

// CELLIST's implicit default constructor: the hash-object links start unlinked and the frame
// list starts empty.
inline ::CELLIST * CELLIST::Constructor() {
    this->m_linktoslot.Constructor();
    this->m_linktofull.Constructor();
    this->m_frames.Constructor();
    return this;
}

// CELLIST's implicit copy constructor: the hash-object links start unlinked, the fields are copied, and the
// frame list starts empty with pSource's link offset.
inline ::CELLIST * CELLIST::CopyConstructor(::CELLIST * pSource) {
    this->m_linktoslot.Constructor();
    this->m_linktofull.Constructor();
    this->dwFlags = pSource->dwFlags;
    this->nFormat = pSource->nFormat;
    this->pRawData = pSource->pRawData;
    this->nFrameCount = pSource->nFrameCount;
    this->nDirections = pSource->nDirections;
    this->m_frames.CopyConstructor(&pSource->m_frames);
    return this;
}

inline void CELLIST::Destructor() {
    this->m_frames.Destructor();
    this->TSHashObject<::CELLIST, HASHKEY_NONE>::Destructor();
}

namespace D2CMP::SRC::CelCmp::CELLIST {

::CELLIST * __thiscall ScalarDeletingDestructor(::CELLIST * pThis, uint32_t dwFlags);

} // namespace D2CMP::SRC::CelCmp::CELLIST