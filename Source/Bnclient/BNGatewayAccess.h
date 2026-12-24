#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2BNetGatewayAccessStr;

union UpdateGatewaysFromIni_Slotm1c {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    int nFieldLen;
    char * pszField;
};

namespace Bnclient::BNGatewayAccess {

void __stdcall SaveAndUnload(struct D2BNetGatewayAccessStr * pGatewayAccess);
char * __stdcall Name(struct D2BNetGatewayAccessStr * pGatewayAccess, int nIndex);
char * __stdcall Realm(struct D2BNetGatewayAccessStr * pGatewayAccess, int32_t nIndex);
void __stdcall SetCurGateway(struct D2BNetGatewayAccessStr * pGatewayAccess, int32_t nGatewayIdx);
void __stdcall Load(struct D2BNetGatewayAccessStr * pGatewayAccess);
int32_t __thiscall GetSystemTimeZone(struct D2BNetGatewayAccessStr * pGatewayAccess);
char * __thiscall Nth(struct D2BNetGatewayAccessStr * pThis, int nIndex);
char * __stdcall DNS(struct D2BNetGatewayAccessStr * pGatewayAccess, int nIndex);
int32_t __stdcall GMT(struct D2BNetGatewayAccessStr * pGatewayAccess, int nIndex);
void __thiscall GetGatewayList(struct D2BNetGatewayAccessStr * pThis, char * szText);
void __fastcall GetBattlenetRealmsList(struct D2BNetGatewayAccessStr * nGatewayAccess);
char * __thiscall SkipToEOL(struct D2BNetGatewayAccessStr * pGatewayAccess, char * szText1, char * szText2);
char * __thiscall SkipEOL(struct D2BNetGatewayAccessStr * pGatewayAccess, char * szText1, char * szText2);
char * __thiscall FindSection(struct D2BNetGatewayAccessStr * pThis, char * szText1, char * szText2);
char * __thiscall FindKey(struct D2BNetGatewayAccessStr * pGatewayAccess, char * szText1, char * szText2);
void __thiscall PickClosestZone(struct D2BNetGatewayAccessStr * pThis, int32_t nGmtMinutes);
void __stdcall UpdateGatewaysFromIni(struct D2BNetGatewayAccessStr * pClientSideData, char * szText);
// 1 internal function (defined in .cpp)

} // namespace Bnclient::BNGatewayAccess