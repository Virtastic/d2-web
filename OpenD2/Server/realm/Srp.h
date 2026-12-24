/*
 * The server's half of the client's SRP logon (Source/Bnclient/SRP/SRP.cpp). The realm stores
 * an account's salt and verifier as the client made them; the password never reaches it.
 */
#ifndef D2REALM_SRP_H
#define D2REALM_SRP_H

#include <stddef.h>
#include <stdint.h>

#include <string>

namespace Realm {

void Sha1(const void* pData, size_t nSize, uint8_t aOut[20]);

/* One logon in flight: made from the client's public key A, answered by its proof M1. */
struct SrpSession {
    bool bActive = false;
    uint8_t aServerPublic[32]; /* B, sent to the client */
    uint8_t aExpectedProof[20];
    uint8_t aServerProof[20]; /* M2, sent once M1 matched */
};

/* The verifier the client would make for this password: what the realm keeps for one it chose
   itself. */
void SrpVerifier(const std::string& sName, const std::string& sPassword, const uint8_t aSalt[32],
    uint8_t aVerifier[32]);

/* sName is the account name upper-cased, as the client hashes it. False when A is unusable. */
bool SrpBegin(SrpSession& tSession, const std::string& sName, const uint8_t aSalt[32],
    const uint8_t aVerifier[32], const uint8_t aClientPublic[32]);

}  // namespace Realm

#endif
