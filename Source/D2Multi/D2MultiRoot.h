#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlMsg;

namespace D2Multi {

BOOL __stdcall ChatDlgFreeFormsAndShowLadder(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ChatDlgOnPressDestroyAllForms(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ChatDlgShowGatewaySelectTitle(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ChatDlgFreeFormsAndOpenChannelDialog(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ChatDlgDestroyFormsAndJoinGame(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ChatDlgDestroyFormsAndOpenCreateGameDialog(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ChatDlgOpenChatCommandsDialogRestoreFocus(struct D2ControlMsg * pControlMsg);

} // namespace D2Multi