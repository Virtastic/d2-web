#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Fog.h"

// Forward declarations
struct D2CharSelStrc;
struct D2ControlMsg;
struct D2IniConfigStrc;

struct D2OogErrorDataStrc {
    eOogErrorCode eErrorCode; // Error dialog type to display
    void * pCustomData; // Optional: Character name or custom error string (used by codes 6, 10, 27)
};

D2_PACKED_BEGIN struct __attribute__((packed)) D2SaveFileBufferStrc {
    D2SaveFileHeaderStrc sHeader;
    uint8_t abTail[7857];
}; D2_PACKED_END

namespace D2Launch::Launcher {

BOOL __stdcall OnPressLoadCharListForPreferredRealm(struct D2ControlMsg * pControlMsg);
BOOL __stdcall HandleRealmChange(struct D2ControlMsg * pMsg);
BOOL __stdcall HandleUpdateToExpansion(struct D2ControlMsg * pControlMsg);
BOOL __stdcall StartGameWithSelectedCharacter(struct D2ControlMsg * pControlMsg);
int __fastcall InitNetworkLobbyQueue(struct D2IniConfigStrc * pIniConfig);
void __stdcall SetBusyFlag();
void __stdcall ClearBusyFlag();
BOOL __stdcall GetBusyFlag();
BOOL __stdcall IsBnetConnectInProgress();
int __stdcall CheckRevisionAndShowDialog(int nFrameIndex);
int __stdcall HandleBnetConnect1(int nFrameIndex);
int __stdcall PumpChangePasswordResponse(int nFrameIndex);
void __stdcall DisconnectFromBnet();
// Displays out-of-game error/message dialogs. Error code determines which localized string to show. Custom data used for character names or custom messages.
int __fastcall ShowOogErrorDialog(struct D2OogErrorDataStrc * pErrorData);
uint32_t __stdcall ConnectToBattleNet();
int __fastcall EnterEmailMessagePumper(struct D2IniConfigStrc * pIniConfig, int32_t bCreateAccount, int32_t nResponseCode);
void __stdcall UIMenuMainMenuWithoutMenuButWithDiabloLogo();
void __fastcall InitNewCharacterSaveFile(char * szCharacterName, BYTE nCharacterClass, uint8_t * pAppearanceBuffer, uint16_t wStatusFlags);
void __fastcall MarkCharacterHardcore(int32_t bHardcore);
uint32_t __fastcall WriteSaveFileToD2s(char * szCharacterName);
void __fastcall DeleteCharacterFiles(struct D2CharSelStrc * pCharSel, char * szSubdirectory);
uint32_t __fastcall LoadCharacterAppearanceFromD2s(char * szCharacterName, uint8_t * pOutputBuffer);
BOOL __fastcall UpdateSaveFileToExpansion(char * szCharname);
// 2 internal functions (defined in .cpp)

} // namespace D2Launch::Launcher