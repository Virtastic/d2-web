#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/D2ControlStrc.h"

// Forward declarations
struct D2CharSelStrc;
struct D2IniConfigStrc;
struct D2WinEditBox;
struct D2WinTextBox;
struct FORMS_AnimFrameStrc;
typedef uint16_t eD2PlayerStatus;
typedef uint32_t DRAWMODE;
typedef uint8_t eD2PlayerClassID;
struct D2ControlMsg;
#ifndef D2_DEFINED_FN_OnPress
#define D2_DEFINED_FN_OnPress
typedef BOOL (__stdcall *OnPress)(struct D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fpD2WinAnimImageNotify
#define D2_DEFINED_FN_fpD2WinAnimImageNotify
typedef void (__stdcall *fpD2WinAnimImageNotify)(void * pNotify);
#endif
#ifndef D2_DEFINED_FN_pfnUIMenuInstance
#define D2_DEFINED_FN_pfnUIMenuInstance
typedef void (__stdcall *pfnUIMenuInstance)();
#endif

#ifndef D2_DEFINED_D2BNetRealmEntryStrc
#define D2_DEFINED_D2BNetRealmEntryStrc
struct D2BNetRealmEntryStrc {
    char * szName; // realm name, AllocClientMemory copy (QueryAndBuildRealmList 0x119f); qsort key of CompareRealmNames
    char * szDescription; // realm description (0x11a4)
};

#endif // D2_DEFINED_D2BNetRealmEntryStrc
#ifndef D2_DEFINED_D2UIMsgMousePosStrc
#define D2_DEFINED_D2UIMsgMousePosStrc
struct D2UIMsgMousePosStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t nMouseX; // LOWORD(lParam): cursor x
    uint16_t nMouseY; // HIWORD(lParam): cursor y
};

#endif // D2_DEFINED_D2UIMsgMousePosStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinAnimImage {
    D2ControlStrc sControl;
    struct FORMS_AnimFrameStrc * pAnimFrames; // Five-row state table indexed by nAnimState (e.g. gaCharSelectAnimFramesAmazon); 0 = a static image drawn from sControl.pDC6. Non-zero also installs DrawAnim as sControl.fpDrawAnim.
    int nStaticFrameDelay; // Frame delay in 40 ms units for an image without pAnimFrames (sControl.pDC6 frames advance every nStaticFrameDelay*1000/25 ms); unused when pAnimFrames is set (the row's nFrameDelay is used). Form records b2/b3 give 1. Was pDC6Overlay: never a DC6.
    DWORD dwAnimStartTick; // GetTickCount when the current state's animation started; set at creation and on each state change (Push, UpdateFrame, TryAdvanceToPlaying). Was nAnimPosX.
    int nCurrentFrame; // Frame drawn this tick (sGfxData.nFrameNumber in Draw); recomputed from (GetTickCount() - dwAnimStartTick) / (row nFrameDelay * 40 ms), wrapping while the state loops, clamped to the last frame in states 2 and 4; reset to 0 on every state change. Was dwAnimStartTick.
    int nAnimState; // Row of pAnimFrames in use: 0 idle, 1 mouse over (DrawAnim hit test), 2 set by a press from 1 and becomes 3 when its frames run out, 4 set by a press or TryAdvanceToPlaying from 3 and becomes 1 when its frames run out. Read by GetCurrentState. Was nAnimPosY.
    DRAWMODE eDrawMode; // DRAWMODE for the base image (DrawImage eDrawMode in Draw); the constructor stores DRAW_SOLID (5) when given 0. Was nFrameIntervalMs.
    void (__stdcall *pfnOnStateChange)(void *);
    BOOL bAnimate; // Draw advances nCurrentFrame only while non-zero; 1 at creation, written by SetAnimate. Was bLooping.
}; D2_PACKED_END

#ifndef D2_DEFINED_D2WinAnimImageNotifyStrc
#define D2_DEFINED_D2WinAnimImageNotifyStrc
// The head of a D2ControlMsg (pControl, uMsg, wParam, uLParam): ClickOnClassCreate passes its
// D2ControlMsg to the same handlers, so the slots follow that packed layout on every ABI.
D2_PACKED_BEGIN struct __attribute__((packed)) D2WinAnimImageNotifyStrc {
    struct D2WinAnimImage * pAnimImage;
    uint32_t unk_04; // Not written by the only producer sUpdateFrame
    WPARAM unk_08; // Not written by the only producer sUpdateFrame
    BOOL bStateIsOne;
}; D2_PACKED_END

#endif // D2_DEFINED_D2WinAnimImageNotifyStrc

#ifndef D2_DEFINED_D2UIMsgLParamUnion
#define D2_DEFINED_D2UIMsgLParamUnion
union D2UIMsgLParamUnion {
    LPARAM nLParam; // raw LPARAM; key messages test bit 30 (auto-repeat)
    int32_t bState; // D2ControlMsg notifies: the control's 32-bit state word
    D2UIMsgMousePosStrc sMousePos; // mouse messages: x in the low word, y in the high word
};

#endif // D2_DEFINED_D2UIMsgLParamUnion
#ifndef D2_DEFINED_D2ControlMsg
#define D2_DEFINED_D2ControlMsg
D2_PACKED_BEGIN struct __attribute__((packed)) D2ControlMsg {
    struct D2ControlStrc * pControl;
    int uMsg;
    WPARAM wParam;
    D2UIMsgLParamUnion uLParam; // LPARAM; same slot as D2UIMouseMsgStrc.uLParam
    uint32_t nCmdCode; // WM_COMMAND notification code; same slot as D2UIMouseMsgStrc.nCmdCode
    uint32_t dwReserved; // Zeroed by the stack builders (HandleMouseWheel); no forms handler reads it
    uint32_t bHandled; // Handler sets 1 to mark the message consumed
    uint32_t dwResult; // Handler result
}; D2_PACKED_END

#endif // D2_DEFINED_D2ControlMsg
namespace D2Launch::MainMenus {

BOOL RequiredUserAction();
BOOL InsertPlayCd();
BOOL InsertExpansionCd();
void __fastcall CryptoByteSwap16Array(uint16_t * pArray, uint32_t nCount);
void __fastcall SetGlobalValue1(pfnUIMenuInstance pfnMenuInstance);
void __fastcall SetGlobalFlag(int32_t nValue);
void __stdcall ImageLoadPredefinedImages();
void __stdcall ImageFreePredefinedImages();
int __fastcall SetPaletteForDraw(char * szPaletteDat, char * szPalettePl2);
struct D2ControlStrc * __fastcall FormsCreateAnyFormFromList(int32_t nFormIndex);
void __stdcall FormsFreeList();
struct D2ControlStrc * __fastcall FormsCreateAnyFormFromListExEx(int32_t nFormIndex);
void __stdcall FormsFreeLists();
void __fastcall CreateMessageBox(uint16_t * wszText1, uint16_t * wszText2, int32_t nButton1LabelId, int32_t nButton2LabelId, OnPress pfnOnPress1, OnPress pfnOnPress2, int32_t bEnableHotkeys, int32_t bSingleButtonEscape);
void __stdcall SetConnectFlag();
BOOL __stdcall GetGlobalValue2();
void __stdcall UIMenuPleaseWaitWithCancelButton();
BOOL __stdcall OnPressShowBnetConnectFailedPopup(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuPleaseWaitWithWorkingCancelButton();
void __stdcall FormsFreeListJmp();
void __stdcall UIMenuDownloadingPatch();
void __stdcall UpdateProgressBar();
void __stdcall ClearPatchDownloadFlag();
BOOL __stdcall GetPatchDownloadFlag();
BOOL __stdcall ReadBattleNetRegistry();
uint32_t __stdcall CheckBattleNetIPFlag();
void __stdcall UIMenuMainScreenBeforeMenu();
void __stdcall CloseAndLaunchCharSelect();
int __stdcall CheckCharNameChar(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
int __stdcall EditBoxFilterLoginPassword(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
int __stdcall CheckGameNameChar(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
int __stdcall EditBoxFilterCheckCharNameForBnetDisconnect(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
int __stdcall EditBoxFilterBnetAccountFormsPassword(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
void __fastcall SetGlobalValue3(uint32_t bShowBNetRealmPanel);
void __stdcall UpdateIPAddressDisplay();
BOOL __stdcall OnPressUpdateIpAddressDisplay(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuTCPIPOptions();
BOOL __stdcall DisableControlIfDataNonZero(struct D2ControlMsg * pControlData);
BOOL __stdcall DisableControlIfDataNonZero2(struct D2ControlMsg * pControlData);
void __stdcall UIMenuCreateBattleNetAccount();
void __stdcall UIMenuBackgroundAndExpansionText();
int __stdcall PollRevisionCheckPump(int nFrameIndex);
BOOL __stdcall OnPressCreateBattleNetAccount(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ScrollListExUp(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ScrollListExDown(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuAreYouSureToCreateHardcoreCharacter();
int __stdcall CheckCharacterName(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
void __stdcall CheckCharacterNameCallback();
void __stdcall ValidatePasswordChangeForm();
BOOL __stdcall OnPressToggleLadderFlag(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressToggleExpansionFlag(struct D2ControlMsg * pControlMsg);
int __fastcall SetClassDescriptionTooltip(int32_t bSetTooltip, int32_t nClassId, uint16_t wPrimaryStrId, uint16_t wSecondaryStrId);
BOOL __stdcall SetSorceressDescription(struct D2WinAnimImageNotifyStrc * pNotify);
BOOL __stdcall SetAmazonDescription(struct D2WinAnimImageNotifyStrc * pNotify);
BOOL __stdcall SetAssassinDescription(struct D2WinAnimImageNotifyStrc * pNotify);
BOOL __stdcall SetDruidDescription(struct D2WinAnimImageNotifyStrc * pNotify);
BOOL __stdcall SetNecromancerDescription(struct D2WinAnimImageNotifyStrc * pNotify);
BOOL __stdcall SetBarbarianDescription(struct D2WinAnimImageNotifyStrc * pNotify);
BOOL __stdcall SetPaladinDescription(struct D2WinAnimImageNotifyStrc * pNotify);
void __stdcall SetExitAppModeResult();
BOOL __stdcall AddRealmToList(struct D2BNetRealmEntryStrc * pRealmEntry);
BOOL __stdcall FreeRealmList();
// qsort comparator for the realm list (g_pBNetRealmList elements): strcmp of the two entries' szName.
int CompareRealmNames(LPCVOID pRealmA, LPCVOID pRealmB);
int __stdcall GetRealmCount();
char * __fastcall GetRealmName(int32_t nIndex);
int __stdcall MenuFrameCallback(int nControlIndex);
BOOL __stdcall SaveFileFindAllSaveFiles();
BOOL __stdcall OnPressGotoCharacterSelect(struct D2ControlMsg * pControlMsg);
BOOL __stdcall Test(struct D2ControlMsg * pControlMsg);
void __stdcall AppendCreditsEnd();
uint16_t * __stdcall LoadCreditsFile(uint32_t * pnCharCount);
void __stdcall SyncCreditsColumns();
int __fastcall DisplayCredits(int32_t nReserved);
BOOL __stdcall InitCreditsScreen(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuSelectCinematics(int32_t nCineLevel);
void __fastcall UIMenuPleaseInsertExpansionCdWithNotWorkingCancelButton(int32_t nMode);
BOOL __stdcall ShowCinematicsMenu(struct D2ControlMsg * pControlMsg);
void __stdcall GetAndDispatchAllPossible();
BOOL __stdcall OnPressSetInsertPlayCd(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressSetInsertPlayCdForCinematicDisc(struct D2ControlMsg * pControlMsg);
BOOL __stdcall ShowCinematicsMenuAndSetFlag(struct D2ControlMsg * pControlMsg);
int __stdcall PollDisconnectFlagPump(int nFrameIndex);
void __stdcall UIMenuPleaseInsertCinematicDiscWithCancelAndNotWorkingOkButtons();
BOOL __stdcall OnPressTcpIpOptions(struct D2ControlMsg * pControlMsg);
uint32_t __fastcall DetectDoubleClick(struct D2ControlMsg * pMsg);
void __stdcall UIMenuShowRealmNameOnButton();
BOOL __stdcall FreeSoundAndClearMessageLoop(struct D2ControlMsg * pControlMsg);
int __stdcall HandleNetworkPacket(int nFrameIndex);
int __stdcall ClearLoopFlagPump(int nFrameIndex);
BOOL __stdcall UIMenuTCPIPAddressInput(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressStartTcpIpTimer(struct D2ControlMsg * pControlMsg);
int __stdcall CreateGameServerThreadPump(int nFrameIndex);
BOOL __stdcall CheckCharacterSaveFileExists();
BOOL __stdcall OnPressInvokeCurrentMenuInstance(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuChangePassword();
BOOL __stdcall OnPressSaveAccountNameAndShowDisconnected(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressShowDisconnectedFromBattleNet2(struct D2ControlMsg * pControlMsg);
uint32_t __stdcall PollMCPThreadStatus();
int __stdcall PollMCPThreadStatusPump(int nFrameIndex);
uint32_t __fastcall ConnectToRealm(uint8_t * pszRealmName, int32_t bSilent);
void __stdcall UIMenuPleaseReadAfterCreatingAccount();
void __stdcall ImageLoadPredefinedImagesEx();
BOOL __stdcall OnPressDestroyFormList(struct D2ControlMsg * pControlMsg);
void __stdcall AdjustFormsForKorean();
int __stdcall PollMCPConnectionPump(int nFrameIndex);
int __stdcall PollMCPCharLogonPump(int nFrameIndex);
int __stdcall PollMCPJoinGamePump(int nFrameIndex);
int __stdcall PollMCPCreateGamePump(int nFrameIndex);
void __fastcall UIMenuCreatePopupWithContent(uint16_t * wszTitle, uint16_t * wszContent, pfnUIMenuInstance pMenuInstance);
void __fastcall UIMenuCreatePopupWithContentAndFooter(uint16_t * wszTitle, uint16_t * wszContent, uint16_t * wszFooter, pfnUIMenuInstance pMenuInstance);
void __fastcall UIMenuCrashingCantTestIt(uint16_t * wszText1, uint16_t * wszText2, uint16_t * wszText3, uint16_t * wszText4, pfnUIMenuInstance pfnMenuInstance);
void __fastcall ShowPopupDialog(uint16_t * wszText, pfnUIMenuInstance pfnMenuInstance, int32_t bHasCancel);
void __fastcall ShowPopupWithCancel(uint16_t * wszText, pfnUIMenuInstance pfnMenuInstance);
void __fastcall UIMenuCreateSmallPopup(uint16_t * wszTitle, pfnUIMenuInstance pfnMenuInstance);
BOOL __stdcall DismissPopup(struct D2ControlStrc * pControl);
void __stdcall PlayExpansionIntro();
void __stdcall PlayD2Intro();
void __stdcall UIMenuMainMenu();
BOOL __stdcall UIMenuShowTermsOfService();
int __stdcall EditboxCallbackMainMenuCheckCharacterNameCallback(void * pUnused);
int __stdcall EditboxCallbackMainMenuValidatePasswordChangeForm(void * pUnknown);
int __stdcall ClickOnClassCreate(struct D2ControlMsg * pControlMsg);
void __stdcall QueryAndBuildRealmList();
BOOL __stdcall OnPressCreditsEndCheck(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayIntroCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayAct2StartCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayAct3StartCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayAct4StartCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayAct4EndCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayExpansionIntroCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressPlayExpansionOutroCinematic(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressReloadMediaMpqAndReturnToMainMenu(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressShowGatewaySelect(struct D2ControlMsg * pControlMsg);
BOOL __stdcall StorePreferedRealmAgain(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressDestroyListsAndReturnToMainMenu(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuConnectToServerCallback(struct D2ControlStrc * pUnusedArg);
BOOL __fastcall DeleteCharacterOnRealm(struct D2CharSelStrc * pCharSel, uint8_t * pszRealm);
uint32_t __fastcall UpgradeCharacterToExpansion(struct D2CharSelStrc * pCharSel, uint8_t * pszRealm);
int __fastcall SelectedCharBnetSingleTcpIp(struct D2CharSelStrc * charName, eD2PlayerStatus pPlayerStatus, eD2PlayerClassID nClassId, char * pRealm);
BOOL __stdcall UIMenuPlayIntroAndReturnToMainScreen(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuMainMenuThunk(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressReturnToMainMenu(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuAndOneMorePleaseWait(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressReturnToMainMenuForCreditsAndMainMenuAgain(struct D2ControlMsg * pControlMsg);
BOOL __stdcall HandlePasswordChange(struct D2ControlStrc * pControl);
void __fastcall UIMenuAnotherSmallPopupWithContentAndSomeKindofTypeSelection(uint16_t * wszContent, pfnUIMenuInstance pfnMenuInstance, int32_t bTwoButtons);
BOOL __stdcall OnPressCancelTermsOfServiceDownload(struct D2ControlMsg * pControlMsg);
void __stdcall PlaysBlizzardNorthCutScene();
void __stdcall UIMenuMainMenuAgain();
void __stdcall UIMenuCreateHeroSinglePlayer();
int32_t __fastcall AppModeLauncherReturnAppModeCaller(struct D2IniConfigStrc * pD2IniData);
BOOL __stdcall OnPressSinglePlayer(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressSelectOpenBattleNet(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressSelectBattleNet(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressRealmList(struct D2ControlMsg * pMsg);
uint32_t __stdcall UIMenuCreateHeroSinglePlayerThunk(struct D2ControlMsg * pControlMsg);
void __stdcall MCPHandleCharCreation();
BOOL __stdcall OnPressLogIn(struct D2ControlStrc * pControl);
BOOL __stdcall OnPressReturnToMainMenuAgain(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressNewAccountNoticeOk(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressDestroyListAndReturnToMainMenuAgain(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressCommitNewCharacterAndStartGame(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressCreateHeroSinglePlayer(struct D2ControlMsg * pControlMsg);
void __stdcall UIMenuConfirmCreateCharacter();
BOOL __stdcall OnSubmitCreateBattleNetAccount(struct D2ControlStrc * pControl);
BOOL __stdcall OnPressCreateCharacterOk(struct D2ControlStrc * pControl);
void __stdcall BnetConnectionProgress();
BOOL __stdcall OnPressConfirmSkipEmailPopup(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressAcceptEmailAddress(struct D2ControlMsg * pControlMsg);
void __stdcall EnterEmailCleanup();
int __stdcall EditboxCallbackMainMenuEnterEmailCleanup(void * pUnknown);
void __stdcall UIMenuEnterEmailAddress();
int __stdcall EnterEmailAddressPump(int nFrameIndex);
BOOL __stdcall EnterEmailCallback();
void __stdcall ShowDisconnectMessage();
int __stdcall EditboxCallbackMainMenuShowDisconnectMessage(void * pUnknown);
void __stdcall UIMenuYouWereDisconnectedFromBattleNet();
void __stdcall UIMenuYouWereDisconnectedFromBattleNet2();
BOOL __stdcall OnPressChangePassword2(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressShowDisconnectedFromBattleNet(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressReturnToMainMenuAgainForBnetDisconnected2(struct D2ControlMsg * pControlMsg);
void __stdcall ShowDisconnectMessage2();
int __stdcall EditboxCallbackMainMenuShowDisconnectMessage2(void * pUnknown);
void __stdcall UIMenuYouWereDisconnectedFromBattleNet3();
BOOL __stdcall OnPressShowDisconnectedFromBattleNet2ForBnetDisconnected3(struct D2ControlMsg * pControlMsg);
int __stdcall BnetConnectionPollCallback(int nFrameIndex);
void __stdcall UIMenuConnectinToBattleNetWitProgressDots();
BOOL __stdcall OnPressSubmitEmailAddress(struct D2ControlMsg * pControlMsg);
BOOL __stdcall OnPressShowDisconnectedFromBattleNet2ForBnetDisconnected(struct D2ControlMsg * pControlMsg);
BOOL __stdcall UIMenuYouWereDisconnectedFromBattleNet3Thunk(struct D2ControlMsg * pControlMsg);
BOOL __stdcall HandleEmailChange(struct D2ControlStrc * pControl);
BOOL __stdcall OnSubmitResetPassword(struct D2ControlStrc * pControl);
int __stdcall PollBNConnectionPump(int nFrameIndex);
// 9 internal functions (defined in .cpp)

} // namespace D2Launch::MainMenus