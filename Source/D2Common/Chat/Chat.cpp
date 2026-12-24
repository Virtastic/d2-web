#include "Source/D2Common/Chat/Chat.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_ALLOC_POOL_AT
#define D2_ALLOC_POOL_AT(pPool, size, szFile, nLine) Fog::Memory::AllocServerMemory((pPool), (size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_POOL_AT
#define D2_NEW_POOL_AT(pPool, T, szFile, nLine) ((T*)D2_ALLOC_POOL_AT((pPool), sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_POOL_AT
#define D2_FREE_POOL_AT(pPool, p, szFile, nLine) Fog::Memory::FreeServerMemory((pPool), (p), (szFile), (nLine), 0)
#endif

namespace D2Common::Chat {

D2HoverTextStrc * __stdcall Alloc(D2PoolManagerStrc * pMemory, char * szMessage, int32_t nDuration) {
    int nMsgLen = (int)strlen(szMessage);
    if (!nMsgLen) {
      return nullptr;
    }

    int nClampedLen = L'\xfe';
    if (nMsgLen < 0xff) {
      nClampedLen = nMsgLen;
    }

    D2HoverTextStrc* pHover = D2_NEW_POOL_AT(pMemory, D2HoverTextStrc, ".\\Chat\\Chat.cpp", 0x32);
    nMsgLen = nClampedLen * 8 + 0x7d;
    pHover->nStartFrame = nMsgLen;
    pHover->nExpireFrame = nMsgLen + nDuration;
    pHover->pTextLineList = 0;
    strncpy(pHover->szMessage, szMessage, nClampedLen + 1);
    pHover->szMessage[nClampedLen + 1] = '\0';
    uint32_t nLanguageCode = D2Lang::StrTable::strtable::GetLanguageCode();
    pHover->nLanguageCode = (uint8_t)nLanguageCode;
    return pHover;
}

void __stdcall Free(D2PoolManagerStrc * pMemory, D2HoverTextStrc * pHoverText) {
    if (!pHoverText) {
      return;
    }

    D2_FREE_POOL_AT(pMemory, pHoverText, ".\\Chat\\Chat.cpp", 0x44);
}

int32_t __stdcall GetExpireFrame(D2HoverTextStrc * pHover) {
    return pHover->nExpireFrame;
}

void __stdcall TextCopyHoverMessageString(D2HoverTextStrc * pHover, char * szMessageOut) {
    char* pcSrc = pHover->szMessage;
    strcpy(szMessageOut, pcSrc);
}

void * __stdcall HoverTextGetTextLineList(D2HoverTextStrc * pHover) {
    return pHover->pTextLineList;
}

void __stdcall HoverTextSetTextLineList(D2HoverTextStrc * pHoverText, void * pTextLineList) {
    pHoverText->pTextLineList = pTextLineList;
}

uint8_t __stdcall GetLanguageCode(D2HoverTextStrc * pHoverText) {
    return pHoverText->nLanguageCode;
}

void __stdcall SetLanguageCode(D2HoverTextStrc * pHover, uint8_t nLanguageCode) {
    pHover->nLanguageCode = nLanguageCode;
}

} // namespace D2Common::Chat