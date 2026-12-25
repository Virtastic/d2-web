// Fog's error manager (Src/ErrorManager.cpp) outside an error: the error state and the
// error-during-error check, the path shortening of the messages, the call-site address the halt
// macros pass, the empty thread hooks and the silent debug formatter. Nothing here reaches
// ErrorHandler or a halt. Pure: no tables.
#include "Source/Fog/Src/ErrorManager.h"
#include "OpenD2/Server/test/engine/engine_test.h"

#include <stdint.h>
#include <string.h>

namespace Fog::Src::ErrorManager {
int ERRORMANAGER_ReturnTrue();
int ERRORMANAGER_ReturnFalse(void * pOutBuffer, uint32_t * pnBufferSize);
}  // namespace Fog::Src::ErrorManager

namespace {

namespace Err = Fog::Src::ErrorManager;

void * __attribute__((noinline)) FirstSite() { return Err::GetInstructionPointer(); }
void * __attribute__((noinline)) SecondSite() { return Err::GetInstructionPointer(); }

}  // namespace

TEST_CASE("fog: the error state is clear outside an error") {
    CHECK(Err::GetErrorState() == 0u);
    // No error is being handled, so this is not an error during an error.
    CHECK(Err::CheckErrorDuringError((char *)".\\Src\\Test.cpp", 12, (char *)"reason") == 0);
    CHECK(Err::ReturnZero() == 0);
    CHECK(Err::GetErrorState() == 0u);
}

TEST_CASE("fog: the thread hooks and the silent debug formatter leave the error state alone") {
    // The registration hooks read none of their registers.
    Err::RegisterThread(1234, nullptr);
    Err::UnregisterThread(0);
    Err::NoOpThread1(1, nullptr);
    Err::NoOpThread2(1, nullptr);
    Err::NoOpThread3(1, nullptr);
    Err::NoOpThread4(1, nullptr);
    Err::NoOpThread5(1, nullptr);
    Err::NoOpThread6(1, nullptr);
    Err::NoOpThread7(1, nullptr);
    Err::NoOpReserved1(0);
    Err::NoOpReserved2(0);
    Err::NoOpReserved3(0);
    Err::NoOpReserved4(0);
    Err::NoOpReserved5(0);
    Err::NoOpReserved6(0);
    // Flags 2 (no debugger output), 4 (time stamp) and 8 (reads Caps Lock); without flag 1 nothing
    // is logged.
    Err::FormatDebugOutputVariadic(2 | 4 | 8, (char *)"%s %d", "silent", 7);
    Err::FormatDebugOutputVariadic(2, (char *)"plain");
    CHECK(Err::GetErrorState() == 0u);
}

TEST_CASE("fog: error messages keep the whole source path") {
    // The prefix it strips is strlen(".\\Src\\ErrorManager.cpp") (22) minus
    // strlen("Fog\\Src\\ErrorManager.cpp") (24): negative, so clamped to 0.
    char szPath[] = ".\\Src\\Excel\\Excel.cpp";
    CHECK(Err::StripPathPrefixToRelative(szPath) == szPath);
    char szShort[] = "a";
    CHECK(Err::StripPathPrefixToRelative(szShort) == szShort);
    char szEmpty[] = "";
    CHECK(Err::StripPathPrefixToRelative(szEmpty) == szEmpty);
}

TEST_CASE("fog: GetInstructionPointer gives the address of its call site") {
    void * pFirst = FirstSite();
    void * pSecond = SecondSite();
    CHECK(pFirst != nullptr);
    CHECK(pSecond != nullptr);
#ifndef D2_TEST_NO_CODE_ADDRESSES
    CHECK(pFirst != pSecond);
#endif
    // The same site gives the same address each time.
    CHECK(FirstSite() == pFirst);
    void * apLoop[3];
    for (int i = 0; i < 3; i++) {
        apLoop[i] = Err::GetInstructionPointer();
    }
    CHECK(apLoop[0] == apLoop[1]);
    CHECK(apLoop[1] == apLoop[2]);
#ifndef D2_TEST_NO_CODE_ADDRESSES
    CHECK(apLoop[0] != pFirst);
#endif
}

TEST_CASE("fog: the error manager's constant hooks") {
    uint8_t aBuffer[4] = {1, 2, 3, 4};
    uint32_t nSize = sizeof(aBuffer);
    CHECK(Err::ERRORMANAGER_ReturnTrue() == 1);
    CHECK(Err::ERRORMANAGER_ReturnFalse(aBuffer, &nSize) == 0);
    CHECK(nSize == sizeof(aBuffer));
    CHECK(aBuffer[0] == 1);
}
