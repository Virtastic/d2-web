#include "Source/Bnclient/Debug.h"
#include "Source/Bnclient/BnSend.h"
#include "Source/Bnclient/BnSend.data.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"

namespace Bnclient::Debug {

void __fastcall SetLoggingFlag(D2IniConfigStrc * nLoggingFlag) {

}

void BnclientDebugTrace3(char * str, ...) {

}

} // namespace Bnclient::Debug

namespace Bnclient::BnSend {

void __fastcall SetServerToken(uint32_t nServerToken) {
    g_nBNetServerToken = nServerToken;
}

// Returns cached Battle.net server token (g_nBNetServerToken) received from SID_AUTH_INFO. Used during CD key authentication.
uint32_t __stdcall GetServerToken() {
    return g_nBNetServerToken;
}

void __fastcall SetClientToken(DWORD nClientToken) {
    g_nBNetClientToken = nClientToken;
}

DWORD __stdcall GetBNetClientToken() {
    return g_nBNetClientToken;
}

} // namespace Bnclient::BnSend
