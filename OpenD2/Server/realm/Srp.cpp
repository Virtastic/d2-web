/*
 * SRP as the 1.14d client computes it (Source/Bnclient/SRP/SRP.cpp): SHA-1, a 256 bit group,
 * every number little endian on the wire and in the hashes, B = v + g^b (no multiplier), u the
 * first four bytes of H(B) big endian, the session key SRP.cpp's interleaved hash
 * (SHA.cpp HashWideString).
 */
#include "Srp.h"

#include <string.h>

#include "Realm.h"

namespace Realm {

void Sha1(const void* pData, size_t nSize, uint8_t aOut[20]) {
    uint32_t h[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    const uint8_t* p = (const uint8_t*)pData;
    size_t nBlocks = (nSize + 8) / 64 + 1;
    for (size_t nBlock = 0; nBlock < nBlocks; nBlock++) {
        uint8_t a[64] = {0};
        size_t nAt = nBlock * 64;
        if (nAt < nSize) {
            memcpy(a, p + nAt, nSize - nAt < 64 ? nSize - nAt : 64);
        }
        if (nSize >= nAt && nSize < nAt + 64) {
            a[nSize - nAt] = 0x80;
        }
        if (nBlock == nBlocks - 1) {
            for (int i = 0; i < 8; i++) {
                a[63 - i] = (uint8_t)(((uint64_t)nSize * 8) >> (8 * i));
            }
        }
        uint32_t w[80];
        for (int i = 0; i < 16; i++) {
            w[i] = (uint32_t)a[4 * i] << 24 | (uint32_t)a[4 * i + 1] << 16 | (uint32_t)a[4 * i + 2] << 8 |
                a[4 * i + 3];
        }
        for (int i = 16; i < 80; i++) {
            uint32_t n = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
            w[i] = n << 1 | n >> 31;
        }
        uint32_t A = h[0], B = h[1], C = h[2], D = h[3], E = h[4];
        for (int i = 0; i < 80; i++) {
            uint32_t f, k;
            if (i < 20) {
                f = (B & C) | (~B & D);
                k = 0x5a827999;
            } else if (i < 40) {
                f = B ^ C ^ D;
                k = 0x6ed9eba1;
            } else if (i < 60) {
                f = (B & C) | (B & D) | (C & D);
                k = 0x8f1bbcdc;
            } else {
                f = B ^ C ^ D;
                k = 0xca62c1d6;
            }
            uint32_t n = (A << 5 | A >> 27) + f + E + k + w[i];
            E = D;
            D = C;
            C = B << 30 | B >> 2;
            B = A;
            A = n;
        }
        h[0] += A;
        h[1] += B;
        h[2] += C;
        h[3] += D;
        h[4] += E;
    }
    for (int i = 0; i < 20; i++) {
        aOut[i] = (uint8_t)(h[i / 4] >> (8 * (3 - i % 4)));
    }
}

namespace {

/* net_sid.cpp InitSRP: the modulus as it lies there, and the generator. */
const uint8_t kModulus[32] = {0x87, 0xc7, 0x23, 0x85, 0x65, 0xf6, 0x16, 0x12, 0xd9, 0x12, 0x32,
    0xc7, 0x78, 0x6c, 0x97, 0x7e, 0x55, 0xb5, 0x92, 0xa0, 0x8c, 0xb6, 0x86, 0x21, 0x03, 0x18, 0x99,
    0x61, 0x8b, 0x1a, 0xff, 0xf8};
const uint8_t kGenerator = 0x2f;

/* 256 bits, least significant word first. */
struct Num {
    uint32_t w[8];
};

Num FromBytes(const uint8_t* p) {
    Num n;
    for (int i = 0; i < 8; i++) {
        n.w[i] = (uint32_t)p[4 * i] | (uint32_t)p[4 * i + 1] << 8 | (uint32_t)p[4 * i + 2] << 16 |
            (uint32_t)p[4 * i + 3] << 24;
    }
    return n;
}

/* The 32 bytes, and how many of them the number needs: what the client hashes. */
size_t ToBytes(const Num& n, uint8_t aOut[32]) {
    for (int i = 0; i < 32; i++) {
        aOut[i] = (uint8_t)(n.w[i / 4] >> (8 * (i % 4)));
    }
    size_t nSize = 32;
    while (nSize && !aOut[nSize - 1]) {
        nSize--;
    }
    return nSize;
}

int Compare(const Num& a, const Num& b) {
    for (int i = 7; i >= 0; i--) {
        if (a.w[i] != b.w[i]) {
            return a.w[i] < b.w[i] ? -1 : 1;
        }
    }
    return 0;
}

void Subtract(Num& a, const Num& b) {
    uint64_t nBorrow = 0;
    for (int i = 0; i < 8; i++) {
        uint64_t n = (uint64_t)a.w[i] - b.w[i] - nBorrow;
        a.w[i] = (uint32_t)n;
        nBorrow = n >> 63;
    }
}

/* a and b below m. */
Num AddMod(const Num& a, const Num& b, const Num& m) {
    Num r;
    uint64_t nCarry = 0;
    for (int i = 0; i < 8; i++) {
        uint64_t n = (uint64_t)a.w[i] + b.w[i] + nCarry;
        r.w[i] = (uint32_t)n;
        nCarry = n >> 32;
    }
    if (nCarry || Compare(r, m) >= 0) {
        Subtract(r, m);
    }
    return r;
}

Num MulMod(const Num& a, const Num& b, const Num& m) {
    Num r = {};
    for (int i = 255; i >= 0; i--) {
        r = AddMod(r, r, m);
        if (b.w[i / 32] >> (i % 32) & 1) {
            r = AddMod(r, a, m);
        }
    }
    return r;
}

Num PowMod(const Num& nBase, const Num& nExponent, const Num& m) {
    Num r = {{1}};
    for (int i = 255; i >= 0; i--) {
        r = MulMod(r, r, m);
        if (nExponent.w[i / 32] >> (i % 32) & 1) {
            r = MulMod(r, nBase, m);
        }
    }
    return r;
}

/* The modulus is above 2^255, so one subtraction brings any 256 bit number below it. */
Num Reduce(Num n, const Num& m) {
    if (Compare(n, m) >= 0) {
        Subtract(n, m);
    }
    return n;
}

/* SHA.cpp HashWideString: low zero bytes skipped, one more if the rest is odd, then the even
   and the odd bytes hashed apart and the two digests interleaved. */
bool SessionKey(const uint8_t* p, size_t nSize, uint8_t aOut[40]) {
    while (nSize && !*p) {
        p++;
        nSize--;
    }
    if (nSize & 1) {
        p++;
        nSize--;
    }
    if (!nSize) {
        return false;
    }
    for (int nHalf = 0; nHalf < 2; nHalf++) {
        uint8_t aBytes[16], aHash[20];
        for (size_t i = 0; i < nSize / 2; i++) {
            aBytes[i] = p[2 * i + nHalf];
        }
        Sha1(aBytes, nSize / 2, aHash);
        for (int i = 0; i < 20; i++) {
            aOut[2 * i + nHalf] = aHash[i];
        }
    }
    return true;
}

}  // namespace

void SrpVerifier(const std::string& sName, const std::string& sPassword, const uint8_t aSalt[32],
    uint8_t aVerifier[32]) {
    std::string s = sName + ":" + sPassword;
    for (char& c : s) {
        c = (char)toupper((uint8_t)c);
    }
    uint8_t aHashed[52];
    memcpy(aHashed, aSalt, 32);
    Sha1(s.data(), s.size(), aHashed + 32);
    uint8_t aX[32] = {0};
    Sha1(aHashed, sizeof(aHashed), aX);
    const Num g = {{kGenerator}};
    ToBytes(PowMod(g, FromBytes(aX), FromBytes(kModulus)), aVerifier);
}

bool SrpBegin(SrpSession& tSession, const std::string& sName, const uint8_t aSalt[32],
    const uint8_t aVerifier[32], const uint8_t aClientPublic[32]) {
    tSession.bActive = false;
    const Num N = FromBytes(kModulus);
    const Num v = Reduce(FromBytes(aVerifier), N);
    const Num A = Reduce(FromBytes(aClientPublic), N);
    const Num tZero = {};
    /* A of 0 mod N would make the secret 0 whatever the password is. */
    if (!Compare(A, tZero)) {
        return false;
    }

    uint8_t aRandom[32];
    RandomBytes(aRandom, sizeof(aRandom));
    const Num b = FromBytes(aRandom);
    const Num g = {{kGenerator}};
    const Num B = AddMod(v, PowMod(g, b, N), N);
    size_t nPublicSize = ToBytes(B, tSession.aServerPublic);

    uint8_t aHash[20];
    Sha1(tSession.aServerPublic, nPublicSize, aHash);
    const Num u = {{(uint32_t)aHash[0] << 24 | (uint32_t)aHash[1] << 16 | (uint32_t)aHash[2] << 8 | aHash[3]}};
    if (!u.w[0] || !Compare(B, tZero)) {
        return false;
    }
    const Num S = PowMod(MulMod(A, PowMod(v, u, N), N), b, N);
    /* 1 and N-1 are secrets anyone can name (SRP.cpp ServerCalcSharedSecret). */
    const Num tOne = {{1}};
    Num tLast = N;
    Subtract(tLast, tOne);
    if (Compare(S, tOne) <= 0 || !Compare(S, tLast)) {
        return false;
    }

    uint8_t aSecret[32], aKey[40];
    if (!SessionKey(aSecret, ToBytes(S, aSecret), aKey)) {
        return false;
    }

    /* M1 = H(H(N) xor H(g), H(I), s, A, B, K) (SRP.cpp CalcClientProof). */
    uint8_t aProof[20 + 20 + 32 + 32 + 32 + 40];
    uint8_t aGenerator[20];
    Sha1(kModulus, sizeof(kModulus), aProof);
    Sha1(&kGenerator, 1, aGenerator);
    for (int i = 0; i < 20; i++) {
        aProof[i] ^= aGenerator[i];
    }
    Sha1(sName.data(), sName.size(), aProof + 20);
    memcpy(aProof + 40, aSalt, 32);
    memcpy(aProof + 72, aClientPublic, 32);
    memcpy(aProof + 104, tSession.aServerPublic, 32);
    memcpy(aProof + 136, aKey, 40);
    Sha1(aProof, sizeof(aProof), tSession.aExpectedProof);

    /* M2 = H(A, M1, K) (SRP.cpp CalcServerProof). */
    uint8_t aServer[32 + 20 + 40];
    memcpy(aServer, aClientPublic, 32);
    memcpy(aServer + 32, tSession.aExpectedProof, 20);
    memcpy(aServer + 52, aKey, 40);
    Sha1(aServer, sizeof(aServer), tSession.aServerProof);
    tSession.bActive = true;
    return true;
}

}  // namespace Realm
