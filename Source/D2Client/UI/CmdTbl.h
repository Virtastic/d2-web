#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UIMouseMsgStrc;
typedef uint32_t eD2LevelId;

typedef int32_t * PD2KeyBindSlot;

#ifndef D2_DEFINED_D2KeyBindStrc
#define D2_DEFINED_D2KeyBindStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2KeyBindStrc {
    int32_t nCmdIndex;
    uint16_t wKeyCode; // VK code of bound key; 0xFFFF = unbound
    int32_t nSlot;
}; D2_PACKED_END

#endif // D2_DEFINED_D2KeyBindStrc
struct D2KeyFileHeaderStrc {
    uint16_t wSignature; // 0x5357
    uint16_t wVersion; // 0x25
    uint16_t wDataSize; // 0x47a
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2CmdTbl_Line0x50f {
    uint16_t wMagic;
    uint16_t wVersion;
    uint16_t wSize;
    D2KeyBindStrc aBindings[114];
}; D2_PACKED_END

D2_PACKED_BEGIN struct __attribute__((packed)) D2KeyFileStrc {
    short wVersion; // Key-file format version; 0x25 is the version the loader accepts
    D2KeyBindStrc aBindings[114]; // The 114 key bindings, 10 bytes each, exactly as they sit in the .key file
}; D2_PACKED_END

namespace D2Client::UI::CmdTbl {

void __stdcall ToggleRunMode();
void __stdcall ToggleAlwaysRun();
void __stdcall SetClickModifier();
void __stdcall ShowEscMenu();
void __stdcall CyclePrevSkill();
void __stdcall CycleNextSkill();
void __stdcall SwapWeaponSet();
void __stdcall ToggleMercInventory();
void __stdcall InvokeMouseLeftButtonHandler();
void __stdcall InvokeCallback0x1144();
void __stdcall InvokeCallback0x1152();
void __stdcall InvokeMouseRightButtonHandler();
void __stdcall InvokeCallback0x1148();
void __stdcall InvokeMouseMiddleButtonHandler();
void __fastcall InvokeCallbackByParam(int32_t nScrollDirection);
void __stdcall RebuildDerivedBindings();
void __stdcall WriteKeyFile();
void __stdcall LoadDefaultKeyBindings(DWORD bUseInstallDir);
void __fastcall ResetKeyBindingsToDefaults(DWORD bUseInstallDir);
uint16_t __fastcall GetKeyForCommand(int32_t nCmdIndex, int32_t nSlot);
BOOL __fastcall IsBindableKey(uint16_t wKeyCode);
BOOL __fastcall SetKeyBinding(int32_t nCmdIndex, int32_t nSlot, uint32_t nKeyCode, uint16_t * pErrorCode);
void __stdcall AcceptKeyBindings();
void __stdcall SaveKeyBindings();
void __stdcall RevertKeyBindings();
void __fastcall UnbindCommand(int32_t nCmdIndex, int32_t nSlot);
uint32_t __fastcall IsCommandBound(int32_t nCmdIndex, int32_t nSlot);
uint16_t * __fastcall GetKeyNameForCommand(int32_t nCmdIndex, int32_t nSlot);
uint16_t * __fastcall GetKeyDescForCommand(int32_t nCmdIndex, int32_t nSlot);
void __stdcall WindowsKeyPressedEvent(struct D2UIMouseMsgStrc * pMsg);
void __stdcall InputDispatchKeyCommand(struct D2UIMouseMsgStrc * pMsg);
void __fastcall ToggleKeyConfigMode(int32_t nEnable, int32_t bUpdateUIHandlers);
void __stdcall LoadUserKeyBindings();
void __stdcall InitKeyBindings();
void __stdcall ExitKeyConfigMode();
void __fastcall InitKeyConfigUI(int32_t nFadeInDuration, int32_t nHoldDuration, int32_t nFadeOutDuration, eD2LevelId eLevelId, int32_t bForce);
void StaticInitUnknown1();
void StaticInitGwKeyNameBuffer();
// 2 internal functions (defined in .cpp)

} // namespace D2Client::UI::CmdTbl