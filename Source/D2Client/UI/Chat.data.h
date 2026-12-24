#pragma once

#include "Source/D2Headers/d2_platform.h"

extern int cChatCmdExclaim;
extern char gaChatInputBuffer;
extern uint32_t gnChatInputTextCursorPosition;
extern int gnChatInputTextLength;
extern uint16_t gwcImeCompositionBuffer[32];
// WCHAR[32] IME composition string (64 bytes), drawn by DrawIMEComposition. Filled from the GCS_COMPSTR (8)
// string converted by MultiByteToWideChar, capped at 31 characters; element [31] is the terminator written.
// Cleared ([0]=0) after the GCS_RESULTSTR (0x800) commit, in
// InputHandleIMEStartComposition, InputHandleIMEEndComposition, InitIME and ShutdownIME.
extern uint16_t gwcIMECompositionString[32];
