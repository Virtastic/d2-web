#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;
struct D2WinSmack;
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif

namespace D2Win::Src::D2WinSmack {

// Calculates title prefix index based on character class and gender. Used for
// cinematics and titles. Class < 4 maps to index 0, < 8 to 1, < 12 to 2, else 3. If bIsExpansion non-zero and
// index > 0, adds 3.
char * __stdcall D2CompGetTitleFromProgress(int nCharClass, int32_t nActsCompleted, int32_t bHardcore, int32_t bIsExpansion);
BOOL __stdcall LoadAndDecodeSmacker(::D2WinSmack * pSmack, char * szFilePath, int32_t nFlags);
BOOL __stdcall CloseAndDeleteFile(::D2WinSmack * pSmack);
BOOL __fastcall Draw(::D2WinSmack * pSmack);
BOOL __stdcall Push(struct D2ControlMsg * pControlMsg);
::D2WinSmack * __fastcall D2WinSmack(int32_t nPosX, int32_t nPosY, int32_t nWidth, int32_t nHeight, OnPress pfnOnPress);
// Sets the smacker control's position: nPosX/nPosY go to the
// control header's dwPosX/dwPosY and to the smacker frame's draw position. The
// size is not touched. Validates form type is FORM_Smack.
BOOL __stdcall SetPosition(::D2WinSmack * pSmack, int32_t nPosX, int32_t nPosY);
BOOL __fastcall FormsFreeD2WinSmack(::D2WinSmack * pSmack);

} // namespace D2Win::Src::D2WinSmack