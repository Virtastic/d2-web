// What every unit includes first: the C and C++ headers, the Win32 types and calls (Win32Posix), and
// the small helpers the game's code is written with.
#pragma once

// What the build is for: the browser, or Linux for the servers and tests.
#include "D2Arch.h"

// A record as the archives, the save files and the network have it.
#define D2_PACKED_BEGIN _Pragma("pack(push, 1)")
#define D2_PACKED_END _Pragma("pack(pop)")

// glibc's <sys/types.h> and <sys/select.h>, which <cstdlib> reaches under _GNU_SOURCE, define u_long (64 bits) and fd_set (a bit set), two names the Win32
// surface defines as Winsock has them (Win32Posix.h, Win32PosixSockets.h). They are read here
// first under other names, with the host's fd_set macros put away, so the surface's are the only
// u_long and fd_set a game unit sees. A unit that reads the host's own first (Win32PosixHost.h)
// has both headers already, and this changes nothing for it.
#pragma push_macro("u_long")
#pragma push_macro("fd_set")
#undef u_long
#undef fd_set
#define u_long D2Host_u_long
#define fd_set D2Host_fd_set
#include <sys/types.h>
#include <sys/select.h>
#undef u_long
#undef fd_set
#pragma pop_macro("fd_set")
#pragma pop_macro("u_long")
#undef FD_SETSIZE
#undef FD_ZERO
#undef FD_ISSET
#undef FD_SET
#undef FD_CLR
#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <cwchar>
#include <cctype>

// A 32-bit time: a 4-byte record field (the .d2s header's nCreateTime, the SRP seed).
typedef int32_t __time32_t;
// A function called through a pointer, whatever its parameters.
typedef int code(...);

// CPUID's four registers, in the order eax, ebx, edx, ecx (not __cpuid's). Zeros where there is none.
static inline uint32_t* D2_Cpuid(uint32_t nLeaf) {
  static uint32_t aRegs[4];
#if defined(__GNUC__) && defined(__x86_64__)
  __asm__ volatile("cpuid" : "=a"(aRegs[0]), "=b"(aRegs[1]), "=d"(aRegs[2]), "=c"(aRegs[3]) : "a"(nLeaf), "c"(0u));
#else
  aRegs[0] = aRegs[1] = aRegs[2] = aRegs[3] = 0;
#endif
  return aRegs;
}

#define __debugbreak() ((void)0)

#include "Source/Win32Posix/Win32Posix.h"

#undef _countof
#define _countof(a) (sizeof(a) / sizeof((a)[0]))

extern "C" char* _strrev(char*);

#if defined(__FAST_MATH__)
#error "-ffast-math breaks std::isnan and the float bit patterns the game relies on"
#endif

// Where *p == *pExpected stores desired, else loads *p into *pExpected; true on a match.
template <class T, class U> static inline bool D2_AtomicCompareExchange(T* p, T* pExpected, U desired) {
    return __atomic_compare_exchange_n(p, pExpected, (T)desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
}

// Three bytes at p, little-endian, without touching a fourth.
static inline uint32_t d2_load24(const void* p) {
  const uint8_t* b = (const uint8_t*)p;
  return ((uint32_t)b[2] << 16) + ((uint32_t)b[1] << 8) + b[0];
}

// The item after a link of a Storm list. The link is { prev link, next item }; a negative next is
// ~&terminator.
struct D2StormLinkWords { D2StormLinkWords* m_prevlink; intptr_t m_next; };
static inline intptr_t D2_StormNextLink(const void* pLink, intptr_t nLinkOffset) {
  const D2StormLinkWords* pThis = (const D2StormLinkWords*)pLink;
  if (pThis->m_next < 0) return ~pThis->m_next;
  if (nLinkOffset < 0) nLinkOffset = (intptr_t)pThis - pThis->m_prevlink->m_next;
  return pThis->m_next + nLinkOffset;
}

// A parameter-check block: every D2_CHECK is evaluated, then one test runs the failure arm.
#define D2_CHECKS_BEGIN do { int d2Checks_ = -1
#define D2_CHECK(c) d2Checks_ &= (c) ? -1 : 0
#define D2_CHECK_BLANK(c, blank) if (c) blank; else d2Checks_ = 0
#define D2_CHECK_ELSE_BLANK(c, blank) if (!(c)) d2Checks_ = 0; else blank
#define D2_CHECKS_END(fail, r) if (!d2Checks_) { fail; return r; } } while (0)
#define D2_CHECKS_END_VOID(fail) if (!d2Checks_) { fail; return; } } while (0)

// Diablo 2 PRNG — LCG with multiplier 0x6AC690C5
#define D2_SEED_NEXT(seed) ((D2SeedStrc)((uint64_t)(uint32_t)(seed).nSeedLow * 0x6ac690c5u + (uint64_t)(uint32_t)(seed).nSeedHigh))
#define D2_SEED_NEXT_VAL(sv) ((D2SeedStrc)((uint64_t)(uint32_t)(sv) * 0x6ac690c5u + ((uint64_t)(sv) >> 32)))
#define D2_SEED_ROLL_INLINE inline __attribute__((always_inline))
template <class TSeed> static D2_SEED_ROLL_INLINE uint32_t D2_SeedRoll(TSeed* pSeed) {
    uint64_t lNext = (uint64_t)(uint32_t)pSeed->nSeedLow * 0x6ac690c5u + (uint64_t)(uint32_t)pSeed->nSeedHigh;
    pSeed->nSeedHigh = (uint32_t)(lNext >> 32);
    pSeed->nSeedLow = (uint32_t)lNext;
    return (uint32_t)lNext;
}
template <class TSeed> static D2_SEED_ROLL_INLINE uint32_t D2_SeedRollLimited(TSeed* pSeed, int nMax) {
    if (nMax <= 0) return 0;
    if ((nMax - 1) & nMax) return D2_SeedRoll(pSeed) % (uint32_t)nMax;
    return D2_SeedRoll(pSeed) & (uint32_t)(nMax - 1);
}

#define D2_FORCEINLINE inline __attribute__((always_inline))

// A shift count as the game counts on it: its low five bits.
#define D2_SHIFT_COUNT(n) ((n) & 0x1f)

// `T v; D2_UNINIT(v, x);`: the original game reads v before storing it on some path; x is the value it finds there.
#define D2_UNINIT(v, x) ((v) = (x))

#define _vsnprintf vsnprintf
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
// Read by Win32Posix (KernelTimeAndDate.cpp), where a replay can log or serve it (Win32PosixClock.h)
// as it does the Win32 clocks.
extern "C" __time32_t Win32PosixTime32(__time32_t* pTime);
#define _time32 Win32PosixTime32

BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nBytes, LPDWORD lpBytesWritten, LPOVERLAPPED lpOverlapped);
BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nBytes, LPDWORD lpBytesRead, LPOVERLAPPED lpOverlapped);
HANDLE CreateFileA(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode, LPSECURITY_ATTRIBUTES lpSec, DWORD dwCreationDisposition, DWORD dwFlagsAndAttributes, HANDLE hTemplate);
DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, PLONG lpDistanceToMoveHigh, DWORD dwMoveMethod);
DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);
DWORD GetFileAttributesA(LPCSTR lpFileName);
DWORD GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize);
void GetLocalTime(LPSYSTEMTIME lpSystemTime);
HANDLE GetCurrentProcess();
SHORT GetKeyState(int nVirtKey);
void SetRect(LPRECT lprc, int left, int top, int right, int bottom);
int WSAGetLastError();
int WSACleanup();
DWORD timeGetTime(void);

struct HIMC__ { int unused; };
struct tagWINDOWPLACEMENT { UINT length; UINT flags; UINT showCmd; POINT ptMinPosition; POINT ptMaxPosition; RECT rcNormalPosition; };
typedef tagWINDOWPLACEMENT WINDOWPLACEMENT;
typedef GUID IID;

// A value's bytes as another type.
static inline uintptr_t d2_bits_of(float fValue) { uintptr_t nBits = 0; memcpy(&nBits, &fValue, sizeof(float)); return nBits; }
static inline uintptr_t d2_bits_of(double dValue) { return d2_bits_of((float)dValue); }
static inline uintptr_t d2_bits_of(long double dValue) { return d2_bits_of((float)dValue); }
template <bool bWide> struct d2_bits_word { typedef uintptr_t type; };
template <> struct d2_bits_word<true> { typedef uint64_t type; };
template <class T> static inline typename d2_bits_word<(sizeof(T) > sizeof(uintptr_t))>::type d2_bits_of(const T& tValue) { typename d2_bits_word<(sizeof(T) > sizeof(uintptr_t))>::type nBits = 0; memcpy(&nBits, &tValue, sizeof(T) < sizeof(nBits) ? sizeof(T) : sizeof(nBits)); return nBits; }
template <class T, class S> static inline T d2_bits_as(const S& sValue) { T tValue = T(); memcpy(&tValue, &sValue, sizeof(T) < sizeof(S) ? sizeof(T) : sizeof(S)); return tValue; }

struct EHExceptionRecord;
struct EHRegistrationNode;
typedef void PFN_CrtExceptionFilter(EHExceptionRecord* pExceptionRecord, EHRegistrationNode* pRegistrationNode, CONTEXT* pContext, void* pDispatcherContext);

// A debug trace compiled out: its arguments are parsed but never evaluated.
#define D2_TRACE(...) ((void)0)

extern "C" void __cxa_pure_virtual(void);
#define _purecall __cxa_pure_virtual
extern "C" void __stdcall _eh_vector_constructor_iterator_(void* pArray, uint32_t nElementSize, int nCount, void (__fastcall *pfnConstructor)(void*), void (__fastcall *pfnDestructor)(void*));
extern "C" void __stdcall _eh_vector_destructor_iterator_(void* pArray, uint32_t nElementSize, int nCount, void (__fastcall *pfnDestructor)(void*));

// Smacker, Bink and JPEG (OpenD2/x64).
extern "C" void* __stdcall SmackOpen(const char* szName, uint32_t dwFlags, uint32_t dwExtraBuf);
extern "C" void __stdcall SmackClose(void* pSmack);
extern "C" int32_t __stdcall SmackDoFrame(void* pSmack);
extern "C" void __stdcall SmackNextFrame(void* pSmack);
extern "C" int32_t __stdcall SmackWait(void* pSmack);
extern "C" void __stdcall SmackToBuffer(void* pSmack, uint32_t nLeft, uint32_t nTop, uint32_t nPitch, uint32_t nDestHeight, void* pBuffer, uint32_t dwFlags);
extern "C" void* __stdcall BinkOpen(void* hFile, uint32_t dwFlags);
extern "C" void __stdcall BinkClose(void* pBink);
extern "C" int32_t __stdcall BinkDoFrame(void* pBink);
extern "C" void __stdcall BinkNextFrame(void* pBink);
extern "C" int32_t __stdcall BinkWait(void* pBink);
extern "C" int32_t __stdcall BinkCopyToBuffer(void* pBink, void* pDest, int32_t nDestPitch, uint32_t nDestHeight, uint32_t nDestX, uint32_t nDestY, uint32_t dwFlags);
extern "C" int32_t __stdcall BinkSetSoundSystem(void* (__stdcall* pfnOpen)(uint32_t), uint32_t dwDirectSound);
extern "C" void* __stdcall BinkOpenDirectSound(uint32_t dwDirectSound);
extern "C" int32_t __stdcall ijlInit(void* pJpegCoreProps);
extern "C" int32_t __stdcall ijlFree(void* pJpegCoreProps);
extern "C" int32_t __stdcall ijlWrite(void* pJpegCoreProps, int32_t nWriteOption);

// Array rows held by pointer.
typedef char D2Row_char_32[32];
typedef uint8_t D2Row_uint8_t_32768[32768];

// The shared constants (SOUND_NONE, UNIT_PLAYER, SKILL_Attack, ...).
#include "Source/D2Headers/d2_enums.h"

// The C runtime's path calls over Win32Posix's path mapping; after every system header, since it
// redirects names the C library declares.
#include "Source/Win32Posix/Win32PosixCrt.h"
