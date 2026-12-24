#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BinFieldExcelStrc;
struct D2TxtLinkNodeStrc;
struct D2TxtLinkStrc;

struct D2BinFieldInputStrc;

struct D2BinFieldHashNodeStrc {
    struct D2BinFieldHashNodeStrc * pNext; // next node in the same hash bucket
    uint32_t nHash; // SStrHash of the field name; zeroed once a column has matched it
    struct D2BinFieldInputStrc * pField; // the field table entry
};

#ifndef D2_DEFINED_D2BinFieldInputStrc
#define D2_DEFINED_D2BinFieldInputStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BinFieldInputStrc {
    char * szName;
    eD2BinFieldInputType eType;
    uint32_t nSize;
    int nOffset;
    void * fpLinker; // by eType: struct D2TxtLinkStrc** (CODE*/NAME*), PFN_TxtKeyToWord* (KEY_WORD), PFN_TxtFieldLinker* (LINKER_*)
}; D2_PACKED_END

#endif // D2_DEFINED_D2BinFieldInputStrc
union D2TxtCodeBufUnion {
    uint32_t dwCode;
    char szCode[32];
};

namespace Fog::Src::Excel {

void __stdcall FreeBinFieldExcel(struct D2BinFieldExcelStrc * pBinFieldExcel);
uint32_t __stdcall GetLinesCountFromBinFieldExcel(struct D2BinFieldExcelStrc * pBinFieldExcel);
struct D2TxtLinkStrc * __stdcall CreateTxtLinkStrc(char * szFile, int nLine);
void __stdcall FreeTxtLink(struct D2TxtLinkStrc * pTxtLink);
int32_t __stdcall GetClassIdFromName(struct D2TxtLinkStrc * pTxtLink, uint32_t pItemsTxt, uint32_t dwUnused);
BOOL __stdcall GetTxtLinkRecord(struct D2TxtLinkStrc * pTxtLink, int nRecordId, char * pResult);
uint32_t __stdcall AddTxtLinkRecord(struct D2TxtLinkStrc * pTxtLink, uint32_t nItemCode);
int32_t __stdcall GetLinkNodeIndex(struct D2TxtLinkStrc * pLink, char * szItemCode, uint32_t dwUnused);
int __stdcall ParseStringField(struct D2TxtLinkStrc * pTxtLink, char * szText);
struct D2BinFieldExcelStrc * __stdcall CreateBinFieldExcelAndFillData(char * pD2Archive, size_t nSize);
void __stdcall ParseDataAndPutIntoStructure(struct D2BinFieldExcelStrc * pBinFieldExcel, struct D2BinFieldInputStrc * pBinFieldInput, char * pRecord, uint32_t nLinesCount, int nEndOffset);
void __fastcall FreeTxtLinkNode(struct D2TxtLinkNodeStrc * pTxtLinkNode);
char * __fastcall GetRecordField(struct D2TxtLinkNodeStrc * pClientSideData, int nLinkIndex);
char * __stdcall ParseIntField(struct D2TxtLinkStrc * pTxtLink, int nLinkIndex, int bReturnNotFoundString);
int __fastcall ParseTxtLink(struct D2TxtLinkStrc * pTxtLink, char * szText);
// 1 internal function (defined in .cpp)

} // namespace Fog::Src::Excel