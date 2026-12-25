#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/UI/Chat.h"
#include "Source/D2Client/mcp0x03data.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Chat/Ignorelist/IgnoreList.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2MCPClient/D2MCPClient.h"
#include "Source/D2Multi/Src/ComCallback.h"
#include "Source/D2Multi/D2MultiRoot.h"
#include "Source/D2Multi/OOGUtilities.h"
#include "Source/D2Sound/D2Sound.h"
#include "Source/D2Win/D2Win.h"
#include "Source/Fog/Fog.h"
#include "Source/D2Multi/D2Multi.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Help.data.h"
#include "Source/D2Multi/Src/ChatDlg.data.h"
#include "Source/D2Multi/Src/ComCallback.data.h"
#include "Source/D2Multi/OOG.h"
#include "Source/D2Multi/OOG/ChatDlg.h"
#include "Source/D2Multi/OOGUtilities.data.h"
#include "Source/D2Win/D2WinEditBox.h"
#include "Source/D2Win/D2WinImageEx.h"
#include "Source/D2Win/D2WinScrollbar.h"
#include "Source/D2Win/D2WinTimer.h"
#include "Source/D2Launch/Src/MainMenus.h"

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_DEFINED_FN_fnAppModeRun
#define D2_DEFINED_FN_fnAppModeRun
typedef int32_t (__fastcall *fnAppModeRun)(D2IniConfigStrc * pD2IniConfig);
#endif
#ifndef D2_DEFINED_FN_ChatDlgCallback
#define D2_DEFINED_FN_ChatDlgCallback
typedef int (__stdcall *ChatDlgCallback)(D2ControlMsg * pControlMsg);
#endif
#ifndef D2_DEFINED_FN_fpD2WinEditBoxFilter
#define D2_DEFINED_FN_fpD2WinEditBoxFilter
typedef int (__stdcall *fpD2WinEditBoxFilter)(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar);
#endif
#ifndef D2_DEFINED_FN_pfnMCPGameListEntry
#define D2_DEFINED_FN_pfnMCPGameListEntry
typedef void (__fastcall *pfnMCPGameListEntry)(uint32_t nEntryField0, uint32_t nEntryCount, uint32_t nEntryField2, uint32_t nListFlag, void * pEntryData);
#endif
#ifndef D2_DEFINED_FN_pfnFramePump
#define D2_DEFINED_FN_pfnFramePump
typedef int (__stdcall *pfnFramePump)(int nFrameIndex);
#endif

static char * gaszChatDlgProfileKeys[3] = { (char*)"profile\\sex", (char*)"profile\\location", (char*)"profile\\description" };
unsigned short CreateJoinGameRequestId = 0x1;
static uint8_t g_nLadderFilterMode = 0xff;
static uint8_t gnLadderCurrentFilterMode = 0xff;
static uint32_t gnChatRoomListSelectedBase = -0x1;
static uint32_t gbLadderFilterPending = 0x1;
static uint32_t gbLadderExpansionEnabled = 0x1;
int gnChatTabCompletionIndex = -0x1;
static int gnLadderBoardSelectedRank = -0x1;
static uint32_t gnLadderRequestedCharIndex = -0x1;

namespace D2Multi::OOGUtilities {
int32_t gaMultiFormFontParamsFont4[2] = { 0x4, 0x0 };
int32_t gaMultiFormFontParamsFont2[2] = { 0x2, 0x0 };
int32_t gaMultiFormFontParamsFont1[2] = { 0x1, 0x0 };
} // namespace D2Multi::OOGUtilities
namespace D2Multi::ChatDlg {
int32_t gaMultiFormFontParamsFont7[2] = { 0x7, 0x0 };
int32_t gaMultiTextBoxScrollbarGeom0[3] = { 0x190, 0x186, 0x13a };
int32_t gaMultiTextBoxScrollbarGeom1[3] = { 0x250, 0x189, 0xad };
int32_t gaMultiTextBoxScrollbarGeom2[3] = { 0x2f1, 0x18a, 0xc4 };
int32_t gaMultiTextBoxScrollbarGeom3[3] = { 0x2f1, 0x189, 0xc5 };
int32_t gaMultiTextBoxScrollbarGeom4[3] = { 0x2f4, 0x187, 0xee };
} // namespace D2Multi::ChatDlg
namespace D2Multi::OOGUtilities {
int32_t gaMultiTextBoxScrollbarGeom6[3] = { 0x2f1, 0x187, 0x10a };
} // namespace D2Multi::OOGUtilities
namespace D2Multi::ChatDlg {
FORMS_AnimFrameStrc gaMultiLogoAnimFrames[5] = {
    {
        /* .ppBaseImage = */ &gpDC6D2LogoBlackBnet,
        /* .ppOverlayImage = */ &gpDC6D2LogoBnet,
        /* .nDrawMode = */ 0x3,
        /* .nFrameDelay = */ 0x1
    },
    {
        /* .ppBaseImage = */ &gpDC6D2LogoBlackBnet,
        /* .ppOverlayImage = */ &gpDC6D2LogoBnet,
        /* .nDrawMode = */ 0x3,
        /* .nFrameDelay = */ 0x1
    },
    {
        /* .ppBaseImage = */ &gpDC6D2LogoBlackBnet,
        /* .ppOverlayImage = */ &gpDC6D2LogoBnet,
        /* .nDrawMode = */ 0x3,
        /* .nFrameDelay = */ 0x1
    },
    {
        /* .ppBaseImage = */ &gpDC6D2LogoBlackBnet,
        /* .ppOverlayImage = */ &gpDC6D2LogoBnet,
        /* .nDrawMode = */ 0x3,
        /* .nFrameDelay = */ 0x1
    },
    {
        /* .ppBaseImage = */ &gpDC6D2LogoBlackBnet,
        /* .ppOverlayImage = */ &gpDC6D2LogoBnet,
        /* .nDrawMode = */ 0x3,
        /* .nFrameDelay = */ 0x1
    }
};
} // namespace D2Multi::ChatDlg
namespace D2Multi::OOGUtilities {
FORMS_PredefinedFormStrc gaPredefinedForms_b[129] = {
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1b, 0x1d6, 0x50, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14b9,
        /* .pDC6 = */ &gpDC6ChatLeftButtons1,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::CheckUsername1,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x6b, 0x1d6, 0x50, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14ba,
        /* .pDC6 = */ &gpDC6ChatLeftButtons1,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::CheckUsername2,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0xbb, 0x1d6, 0x50, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14bc,
        /* .pDC6 = */ &gpDC6ChatLeftButtons1,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgOpenChatCommandsDialogRestoreFocus,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1b, 0x1ea, 0x48, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14bb,
        /* .pDC6 = */ &gpDC6ChatLeftButtons2,
        /* .fpOnPressCallback = */ &D2Multi::ComCallback::HandleGameListError1,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x63, 0x1ea, 0x60, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14be,
        /* .pDC6 = */ &gpDC6ChatLeftButtons3,
        /* .fpOnPressCallback = */ &D2Multi::ComCallback::HandleGameListError2,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0xc3, 0x1ea, 0x48, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14bd,
        /* .pDC6 = */ &gpDC6ChatLeftButtons2,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::CheckUsername3,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x215, 0x1d5, 0x78, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c0,
        /* .pDC6 = */ &gpDC6ChatRightTopButtons,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgDestroyFormsAndOpenCreateGameDialog,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x1
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x217, 0x1ea, 0x50, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c2,
        /* .pDC6 = */ &gpDC6ChatRightTopButtonsAlt,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgFreeFormsAndOpenChannelDialog,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x1
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x28c, 0x1d5, 0x78, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c1,
        /* .pDC6 = */ &gpDC6ChatRightTopButtons,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgDestroyFormsAndJoinGame,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x1
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x266, 0x1ea, 0x50, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c3,
        /* .pDC6 = */ &gpDC6ChatRightTopButtonsAlt,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgFreeFormsAndShowLadder,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x1
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2b5, 0x1ea, 0x50, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c4,
        /* .pDC6 = */ &gpDC6ChatRightTopButtonsAlt,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgShowGatewaySelectTitle,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2d5, 0x247, 0x19, 0x1e },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6ChatArrows,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressUserListPrevPage,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2ef, 0x247, 0x19, 0x1e },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6ChatArrows,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressUserListNextPage,
        /* .pTypeData = */ (void *)0x00000002,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2d5, 0x210, 0x19, 0x1e },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6ChatArrows,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressUserListPrevLine,
        /* .pTypeData = */ (void *)0x00000004,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2ef, 0x210, 0x19, 0x1e },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6ChatArrows,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressUserListNextLine,
        /* .pTypeData = */ (void *)0x00000006,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x91, 0x45, 0x1fe, 0x3c },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Smack,
        /* .aParams = */ { 0x91, 0x45, 0x1fe, 0x3c },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::OpenBrowserWithURL,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1b, 0x1e0, 0x78, 0x14 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x2b76,
        /* .pDC6 = */ &gpDC6ChatRightTopButtons,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::JoinDefaultChannel,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x92, 0x1e0, 0x78, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14bc,
        /* .pDC6 = */ &gpDC6ChatRightTopButtons,
        /* .fpOnPressCallback = */ &D2Multi::ComCallback::ChatDlgOpenChatCommandsDialogRestoreFocus2,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x8f, 0x24c, 0xe6, 0x57 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_AccountList,
        /* .aParams = */ { 0x28, 0x24f, 0x2d0, 0x4b },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1c, 0x19a, 0x162, 0x12a },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6ChatScrollbar,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiTextBoxScrollbarGeom0,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x4
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x1c, 0x1c2, 0x14f, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::SendChatMessageWide,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x16
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1c, 0x8a, 0x162, 0x3c },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_AnimImage,
        /* .aParams = */ { 0x54, 0x34, 0x93, 0x44 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiLogoAnimFrames,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6BlankBckg2,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1bf, 0x18e, 0x122, 0x10d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_AnimImage,
        /* .aParams = */ { 0x2d6, 0x34, 0x93, 0x44 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiLogoAnimFrames,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x18e, 0x1da, 0xc, 0xd },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6GemButton,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::ToggleLadderNews,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x4
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1b6, 0x12c, 0x146, 0x96 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_List,
        /* .aParams = */ { 0x1b6, 0xf0, 0x146, 0x32 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)gaFormList30InitialItems,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1b6, 0xc8, 0x146, 0x32 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_List,
        /* .aParams = */ { 0x1b6, 0xf0, 0x146, 0x32 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)gaFormList32InitialItems,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x10c, 0x15e, 0x108, 0xb0 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6PopUpOk,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x15f, 0x151, 0x60, 0x20 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x13ee,
        /* .pDC6 = */ &gpDC6CancelButtonBlankAlt,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::InvokeCallbackIfSet,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x15f, 0x151, 0x60, 0x20 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x13ef,
        /* .pDC6 = */ &gpDC6CancelButtonBlankAlt,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::InvokeCallbackIfSet,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x10c, 0x140, 0x108, 0x78 },
        /* .nExtraParam = */ 0xa,
        /* .nLabelAsLocaleStringId = */ 0x8,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::ChatDlg::gaMultiFormFontParamsFont7,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x9e, 0x1cc, 0x1e5, 0x122 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6PopUpLargest2,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0xcd, 0x1b8, 0x80, 0x23 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x13ef,
        /* .pDC6 = */ &gpDC6MediumButtonBlank2,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressChatWarningCancel,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x150, 0x1c6, 0x80, 0x23 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x13ee,
        /* .pDC6 = */ &gpDC6MediumButtonBlank2,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressChatWarningOk,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x9e, 0xf0, 0x1e5, 0x28 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0xac, 0x1a4, 0x1c9, 0xb4 },
        /* .nExtraParam = */ 0xa,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::ChatDlg::gaMultiFormFontParamsFont7,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &DCC_JoinGame,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1f0, 0x6a, 0xc8, 0x16 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ac, 0x79, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x25a, 0x79, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1af, 0xd4, 0xc8, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x1b0, 0x94, 0x9b, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::ProcessGameListEntry,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x25e, 0x94, 0x9b, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::ProcessGameListEntry,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x1
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1b0, 0x189, 0xa0, 0xad },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameScrollbar,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::HandleGameCreation,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiTextBoxScrollbarGeom1,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x5
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x252, 0x1b1, 0xac, 0x20 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x141f,
        /* .pDC6 = */ &gpDC6GameButtonBlank,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::ProcessGameListEntry,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1d7, 0xb9, 0xf, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameClickBox,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressNoAction,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x22a, 0xb9, 0xf, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameClickBox,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressNoAction,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x26e, 0xb9, 0xf, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameClickBox,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressNoAction,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2c9, 0xb9, 0xf, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameClickBox,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressNoAction,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x261, 0x189, 0x8f, 0xc2 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameScrollbar,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiTextBoxScrollbarGeom2,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x6
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6CreateJoinBckg,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1f0, 0x72, 0xc8, 0x16 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ab, 0x87, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ab, 0xbb, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x1b0, 0xa2, 0x9b, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::JoinChannelFromInput,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x25e, 0xa2, 0x9e, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1b0, 0x18d, 0x141, 0xc8 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameScrollbar,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::HandleChannelListDoubleClick,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiTextBoxScrollbarGeom3,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x5
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x29f, 0x1b1, 0x60, 0x20 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x13ee,
        /* .pDC6 = */ &gpLauncherImageResource2,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::JoinChannelFromInput,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6CreateGameBckg,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1f0, 0x6f, 0xc8, 0x16 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ab, 0x86, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ab, 0xbc, 0x12c, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ab, 0xf3, 0x12c, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x278, 0x132, 0x12c, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x10
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x278, 0x156, 0x12c, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x10
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x2c1, 0x156, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x1b0, 0xa2, 0x9e, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::MCPPrepareGameCreatePacket,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x1b0, 0xd9, 0x9e, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::MCPPrepareGameCreatePacket,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x1
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x1b0, 0x10c, 0x14d, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::MCPPrepareGameCreatePacket,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x291, 0x134, 0x1b, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::MCPPrepareGameCreatePacket,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_EditBox,
        /* .aParams = */ { 0x291, 0x156, 0x1b, 0x14 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::OOGUtilities::MCPPrepareGameCreatePacket,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x252, 0x1b1, 0xac, 0x20 },
        /* .nExtraParam = */ 0xd,
        /* .nLabelAsLocaleStringId = */ 0x141e,
        /* .pDC6 = */ &gpDC6GameButtonBlank,
        /* .fpOnPressCallback = */ (OnPress)&D2Multi::OOGUtilities::MCPPrepareGameCreatePacket,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1af, 0x155, 0xf, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameClickBox,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressLevelRestrictionCheckbox,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x287, 0x15a, 0x21, 0x1a },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6GreyLevelBox,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1ae, 0x17d, 0x10, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6RadioButton,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressDifficultyNormal,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x22b, 0x17d, 0x10, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6RadioButton,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressDifficultyNightmare,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2ba, 0x17d, 0x10, 0x10 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6RadioButton,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressDifficultyHell,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1cb, 0x17c, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x243, 0x17c, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x2d3, 0x17c, 0x96, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont1,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2a9, 0x128, 0xf, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NumberArrows3,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressMaxPlayersUp,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2a9, 0x136, 0xf, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NumberArrows4,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressMaxPlayersDown,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2a9, 0x14c, 0xf, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NumberArrows1,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressLevelRestrictionUp,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2a9, 0x15a, 0xf, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NumberArrows2,
        /* .fpOnPressCallback = */ &D2Multi::OOGUtilities::OnPressLevelRestrictionDown,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2a9, 0x15a, 0xf, 0x1a },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NumberGreyArrows,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x287, 0x137, 0x21, 0x1a },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6GreyLevelBox,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2a9, 0x137, 0xf, 0x1a },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NumberGreyArrows,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6LadderChoiceEXP,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1f0, 0x70, 0xc8, 0x16 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont2,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1cf, 0xee, 0x110, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c6,
        /* .pDC6 = */ &gpDC6WideButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderClassicHardcore,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1cf, 0xee, 0x110, 0x23 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x678,
        /* .pDC6 = */ &gpDC6WideButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlgOnPressDestroyAllForms,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1cf, 0xbc, 0x110, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x14c5,
        /* .pDC6 = */ &gpDC6WideButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderClassicSoftcore,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1cf, 0x152, 0x110, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x276b,
        /* .pDC6 = */ &gpDC6WideButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderExpansionHardcore,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1cf, 0x120, 0x110, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x276a,
        /* .pDC6 = */ &gpDC6WideButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderExpansionSoftcore,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1b1, 0x1b1, 0x60, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x13ef,
        /* .pDC6 = */ &gpLauncherImageResource2,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressCloseDialog,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Image,
        /* .aParams = */ { 0x19f, 0x1bf, 0x175, 0x175 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6HardcoreLadderBckg,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1a5, 0x88, 0x15e, 0x32 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::ChatDlg::gaMultiFormFontParamsFont7,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1b2, 0xa2, 0xd9, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1d4, 0xa2, 0xd9, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x254, 0xa2, 0xd9, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x280, 0xa2, 0xd9, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x2bf, 0xa2, 0xd9, 0xc },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1b2, 0x187, 0x139, 0xda },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6JoinGameScrollbar,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ (void*)&D2Multi::ChatDlg::gaMultiTextBoxScrollbarGeom4,
        /* .pFontOrCallback = */ (void*)&D2Multi::OOGUtilities::gaMultiFormFontParamsFont4,
        /* .nFlagsOrType = */ 0x4
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1b1, 0x1b1, 0x60, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x13ef,
        /* .pDC6 = */ &gpLauncherImageResource2,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressCloseLadderBoard,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x1ab, 0x95, 0x55, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6OverallTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderOverall,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x201, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6AmazonTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderAmazon,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x226, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6SorceressTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderSorceress,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x24b, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6NecromancerTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderNecromancer,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x270, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6PaladinTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderPaladin,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x295, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6BarbarianTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderBarbarian,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2ba, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6DruidTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderDruid,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2df, 0x95, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6AssassinTab,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderAssassin,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x1ab, 0x9d, 0x55, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x201, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x226, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x24b, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x270, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x295, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x2ba, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_TextBox,
        /* .aParams = */ { 0x2df, 0x9d, 0x24, 0x1d },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ nullptr,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ (void*)gaChatTextBoxFontParams,
        /* .nFlagsOrType = */ 0x2
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x277, 0x1b1, 0x46, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6YesNoButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderPageUp,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Button,
        /* .aParams = */ { 0x2bd, 0x1b1, 0x46, 0x20 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ &gpDC6YesNoButtonBlank,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnPressLadderPageDown,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    },
    {
        /* .neD2FormType = */ FORM_Timer,
        /* .aParams = */ { 0x64, 0x0, 0x0, 0x0 },
        /* .nExtraParam = */ 0x0,
        /* .nLabelAsLocaleStringId = */ 0x0,
        /* .pDC6 = */ nullptr,
        /* .fpOnPressCallback = */ &D2Multi::ChatDlg::OnTimerRequestLadderData,
        /* .pTypeData = */ nullptr,
        /* .pFontOrCallback = */ nullptr,
        /* .nFlagsOrType = */ 0x0
    }
};
} // namespace D2Multi::OOGUtilities
static int32_t gnLadderEntryTotal = 0;
static int32_t gnLadderListRowCount = 0;
::D2WinButton * gaChatUserListButtonArray[11] = {};
uint32_t gbChatOptionButtonState = 0;
static D2ControlStrc * FORMS_pListEx[32] = {};
namespace D2Multi::ChatDlg {
_RTL_CRITICAL_SECTION gChatDlgCritSect = {};
} // namespace D2Multi::ChatDlg
namespace D2Multi::OOGUtilities {
char gszOogChatInputBuffer[512] = {};
} // namespace D2Multi::OOGUtilities
static char gszLadderCharNameFilter[16] = {};
static D2ControlStrc * gpCtlLobbyChat[2] = {};
D2LobbyControlsStrc gpLobbyForm0 = {};
D2BNetClientCallbacksStrc * pNetworkUnknown = 0;
static int gnLadderScrollPageSize = 0;
uint32_t ghBannerAdProcess = 0;
static char * gapszProfileReadBuffers[3] = {};
char gszOogReplyCommandBuffer[256] = {};
static char gaChatDlgHistoryBuffer[10][256] = {};
static int FORMS_nListExCount = 0;
static uint32_t gbLadderNewsExpanded = 0;
uint32_t gdwGameJoinRequestTick = 0;
static uint32_t gnLadderScrollPos = 0;
static uint32_t gbLobbyInitialized = 0;
static D2CharSelCompStrc * gpChatDlgCharSelCompositeUnit = 0;
static DC6 * gpDC6BnetBackground = 0;
static DC6 * gpDC6WaitingRoomBackground = 0;
DC6 * gpDC6PopUpLargest2 = 0;
DC6 * gpDC6MediumButtonBlank2 = 0;
DC6 * gpDC6CursorOpenHand = 0;
DC6 * gpDC6CursorLRotate = 0;
DC6 * gpDC6ChatScrollbar = 0;
DC6 * gpDC6JoinGameScrollbar = 0;
DC6 * gpDC6ChatLeftButtons1 = 0;
DC6 * gpDC6ChatLeftButtons2 = 0;
DC6 * gpDC6ChatLeftButtons3 = 0;
DC6 * gpDC6ChatRightTopButtonsAlt = 0;
DC6 * gpDC6ChatRightTopButtons = 0;
DC6 * gpDC6ChatArrows = 0;
static ::D2WinTextBox * gpCtlConfirmDialog = 0;
D2ControlStrc * gpCtlLobbyAccountList = 0;
static ::D2WinButton * gpCtlLobbyLadderNewsToggle = 0;
::D2WinTextBox * pGameListCache = 0;
DC6 * DCC_JoinGame = 0;
DC6 * gpDC6BlankBckg2 = 0;
DC6 * gpDC6GemButton = 0;
DC6 * gpDC6GameButtonBlank = 0;
DC6 * gpDC6JoinGameClickBox = 0;
DC6 * gpDC6GreyLevelBox = 0;
DC6 * gpDC6RadioButton = 0;
static DC6 * gpDC6RadioButtonGrey = 0;
DC6 * gpDC6PopUpOk = 0;
DC6 * gpDC6CancelButtonBlankAlt = 0;
DC6 * gpDC6OverallTab = 0;
DC6 * gpDC6AmazonTab = 0;
DC6 * gpDC6SorceressTab = 0;
DC6 * gpDC6NecromancerTab = 0;
DC6 * gpDC6PaladinTab = 0;
DC6 * gpDC6BarbarianTab = 0;
DC6 * gpDC6DruidTab = 0;
DC6 * gpDC6AssassinTab = 0;
static ::D2WinButton * gpCtlLadderBtnOverall = 0;
static ::D2WinButton * gpCtlLadderBtnAmazon = 0;
static ::D2WinButton * gpCtlLadderBtnSorceress = 0;
static ::D2WinButton * gpCtlLadderBtnNecromancer = 0;
static ::D2WinButton * gpCtlLadderBtnPaladin = 0;
static ::D2WinButton * gpCtlLadderBtnBarbarian = 0;
static ::D2WinButton * gpCtlLadderBtnDruid = 0;
static ::D2WinButton * gpCtlLadderBtnAssassin = 0;
static DC6 * gpDC6SquelchAura = 0;
static DC6 * gpDC6SelectAura = 0;
DC6 * gpDC6NumberArrows1 = 0;
DC6 * gpDC6NumberArrows2 = 0;
DC6 * gpDC6NumberArrows3 = 0;
DC6 * gpDC6NumberArrows4 = 0;
DC6 * gpDC6NumberGreyArrows = 0;
DC6 * gpDC6CreateJoinBckg = 0;
static DC6 * gpDC6OkayButton = 0;
D2ControlStrc * gpCtlChannelDlgBackground = 0;
::D2WinTextBox * gpCtlChannelDlgTitle = 0;
::D2WinTextBox * gpCtlChannelNameLabel = 0;
::D2WinTextBox * gpCtlChannelListLabel = 0;
D2ControlStrc * gpCtlChannelOkButton = 0;
D2ControlStrc * gpCtlChannelDlgCancelButton = 0;
::D2WinEditBox * gpCtlChannelNameEditBox = 0;
::D2WinTextBox * gpCtlChannelList = 0;
static ::D2WinTextBox * g_pLadderBoardTextBox = 0;
static D2ControlStrc * ghWndGameNameEditBox = 0;
DC6 * gpDC6CreateGameBckg = 0;
static DC6 * gpDC6CreateGameButton = 0;
DC6 * gpDC6WideButtonBlank = 0;
DC6 * gpLauncherImageResource2 = 0;
DC6 * gpDC6YesNoButtonBlank = 0;
DC6 * gpDC6LadderChoiceEXP = 0;
DC6 * gpDC6HardcoreLadderBckg = 0;
DC6 * gpDC6PlayerProfileBckg = 0;
DC6 * gpDC6PlayerProfileBckg2 = 0;
DC6 * gpDC6HelpBckg = 0;
DC6 * gpDC6D2LogoBlackBnet = 0;
DC6 * gpDC6D2LogoBnet = 0;
static int gnChatHistoryEntryCount = 0;
uint32_t gnNotifyEnabled = 0;
uint32_t gbIsChannelScreen = 0;
static uint32_t gdwLadderRankRequestTimeout = 0;
uint32_t gnMCPConnectionRestoreResult = 0;
int gaFormList30InitialItems[4] = {};
int gaFormList32InitialItems[4] = {};
int32_t gaChatTextBoxFontParams[2] = {};
::D2WinTextBox * gpChatMessagesTextBox = 0;
::D2WinEditBox * gpChatDlgInputEditBox = 0;
static ::D2WinTextBox * BattleNetNews = 0;
::D2WinTextBox * gpControlJoinGameError = 0;
static uint32_t gnOpenBNetMode = 0;
ChatDlgCallback gpfnChatDlgCallback = (ChatDlgCallback)0;
D2ChatDlgUnknown_0x10 * gpChatMessageQueueHead = 0;
static D2ChatDlgUnknown_0x10 * gpChatMessageQueueTail = 0;
static D2ChatPlayerNameNodeStrc * gpChatPlayerNameListHead = 0;

namespace D2Multi::ChatDlg {

// App mode multiplayer init: stash module handle and return pointer to AppModeMultiplayerReturnAppModeCaller.
fnAppModeRun * (__fastcall AppModeMultiplayerInit)(HMODULE hModule) {
    static fnAppModeRun gpfnMultiplayerAppModeRun = &D2Multi::OOGUtilities::AppModeMultiplayerReturnAppModeCaller;

    return &gpfnMultiplayerAppModeRun;
}

// Multiplayer app mode shutdown (no-op).
void __stdcall AppModeMultiplayerShutdown() {

}

int __fastcall GetFlag0x04(int nFlags) {
    return nFlags & 4;
}

// Loads all predefined DC6 image resources for the Battle.net launcher UI. Constructs resource paths using
// sprintf into a reusable buffer, then loads each DC6 file via ImageLoadDC6 and stores the pointers in global
// variables (variables). Resources include popup backgrounds, buttons, tabs for each character class,
// scrollbars, and selection/squelch auras.
void __stdcall ImageLoadPredefinedImagesExEx() {
    char szPathBuffer[260];
    sprintf(szPathBuffer, "%s\\UI\\FrontEnd\\PopUpLargest2", "DATA\\GLOBAL");
    gpDC6PopUpLargest2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\FrontEnd\\MediumButtonBlank2", "DATA\\GLOBAL");
    gpDC6MediumButtonBlank2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\bnet", "DATA\\GLOBAL");
    gpDC6BnetBackground = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\waitingroombkgd", "DATA\\GLOBAL");
    gpDC6WaitingRoomBackground = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\CURSOR\\ohand", "DATA\\GLOBAL");
    gpDC6CursorOpenHand = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\CURSOR\\lrotate", "DATA\\GLOBAL");
    gpDC6CursorLRotate = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\scrollbar", "DATA\\GLOBAL");
    gpDC6ChatScrollbar = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\FRONTEND\\joingamescrollbars", "DATA\\GLOBAL");
    gpDC6JoinGameScrollbar = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\chatleftbuttons", "DATA\\GLOBAL");
    gpDC6ChatLeftButtons1 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\chatleftbuttons1", "DATA\\GLOBAL");
    gpDC6ChatLeftButtons2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\chatleftbuttons2", "DATA\\GLOBAL");
    gpDC6ChatLeftButtons3 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\chatrightbuttons", "DATA\\GLOBAL");
    gpDC6ChatRightTopButtonsAlt = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\chatrighttopbuttons", "DATA\\GLOBAL");
    gpDC6ChatRightTopButtons = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\chatarrows", "DATA\\GLOBAL");
    gpDC6ChatArrows = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\joingamebckg", "DATA\\GLOBAL");
    DCC_JoinGame = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\GameButtonBlank", "DATA\\GLOBAL");
    gpDC6GameButtonBlank = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\joingameclickbox", "DATA\\GLOBAL");
    gpDC6JoinGameClickBox = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\numberarrows", "DATA\\GLOBAL");
    gpDC6NumberArrows1 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\numberarrows", "DATA\\GLOBAL");
    gpDC6NumberArrows2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\numberarrows", "DATA\\GLOBAL");
    gpDC6NumberArrows3 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\numberarrows", "DATA\\GLOBAL");
    gpDC6NumberArrows4 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\numbergreyarrows", "DATA\\GLOBAL");
    gpDC6NumberGreyArrows = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\GreyLevelBox", "DATA\\GLOBAL");
    gpDC6GreyLevelBox = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\createjoinbckg", "DATA\\GLOBAL");
    gpDC6CreateJoinBckg = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\okaybutton", "DATA\\GLOBAL");
    gpDC6OkayButton = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\creategamebckg", "DATA\\GLOBAL");
    gpDC6CreateGameBckg = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\creategamebutton", "DATA\\GLOBAL");
    gpDC6CreateGameButton = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\widebuttonblank", "DATA\\GLOBAL");
    gpDC6WideButtonBlank = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\CancelButtonBlank", "DATA\\GLOBAL");
    gpLauncherImageResource2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\yesnobuttonblank", "DATA\\GLOBAL");
    gpDC6YesNoButtonBlank = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\D2logoBlackBnet", "DATA\\GLOBAL");
    gpDC6D2LogoBlackBnet = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\D2logoBnet", "DATA\\GLOBAL");
    gpDC6D2LogoBnet = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\blankbckg2", "DATA\\GLOBAL");
    gpDC6BlankBckg2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\gembutton", "DATA\\GLOBAL");
    gpDC6GemButton = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\LadderChoiceEXP", "DATA\\GLOBAL");
    gpDC6LadderChoiceEXP = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\HardcoreLadderBckg", "DATA\\GLOBAL");
    gpDC6HardcoreLadderBckg = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\PlayerProfileBckg", "DATA\\GLOBAL");
    gpDC6PlayerProfileBckg2 = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\PlayerProfileBckg", "DATA\\GLOBAL");
    gpDC6PlayerProfileBckg = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\HelpBckg", "DATA\\GLOBAL");
    gpDC6HelpBckg = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\radiobutton", "DATA\\GLOBAL");
    gpDC6RadioButton = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    sprintf(szPathBuffer, "%s\\UI\\BIGMENU\\radiobuttonGrey", "DATA\\GLOBAL");
    gpDC6RadioButtonGrey = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\PopUpOK", "DATA\\GLOBAL");
    gpDC6PopUpOk = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\CancelButtonBlank", "DATA\\GLOBAL");
    gpDC6CancelButtonBlankAlt = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\overalltab", "DATA\\GLOBAL");
    gpDC6OverallTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\amazontab", "DATA\\GLOBAL");
    gpDC6AmazonTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\sorceresstab", "DATA\\GLOBAL");
    gpDC6SorceressTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\necromancertab", "DATA\\GLOBAL");
    gpDC6NecromancerTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\paladintab", "DATA\\GLOBAL");
    gpDC6PaladinTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\barbariantab", "DATA\\GLOBAL");
    gpDC6BarbarianTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\druidtab", "DATA\\GLOBAL");
    gpDC6DruidTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\ui\\BIGMENU\\assassintab", "DATA\\GLOBAL");
    gpDC6AssassinTab = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\UncompOverlays\\SquelchAura", "DATA\\GLOBAL");
    gpDC6SquelchAura = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    wsprintfA(szPathBuffer, "%s\\UncompOverlays\\SelectAura", "DATA\\GLOBAL");
    gpDC6SelectAura = D2Win::Src::D2WinArchive::ImageLoadDC6(szPathBuffer, 0);
    D2Win::Src::D2Comp::SetSelectionAndAuraImages(gpDC6SquelchAura, gpDC6SelectAura);
}

void __stdcall LauncherFreeLauncherImages() {
    static DC6 * gpDC6LauncherImageNeverLoaded;

    if (gpDC6PopUpLargest2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6PopUpLargest2);
      gpDC6PopUpLargest2 = 0;
    }
    if (gpDC6MediumButtonBlank2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6MediumButtonBlank2);
      gpDC6MediumButtonBlank2 = 0;
    }
    if (gpDC6BnetBackground) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6BnetBackground);
      gpDC6BnetBackground = 0;
    }
    if (gpDC6WaitingRoomBackground) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6WaitingRoomBackground);
      gpDC6WaitingRoomBackground = 0;
    }
    if (gpDC6CursorOpenHand) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6CursorOpenHand);
      gpDC6CursorOpenHand = 0;
    }
    if (gpDC6CursorLRotate) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6CursorLRotate);
      gpDC6CursorLRotate = 0;
    }
    if (gpDC6ChatScrollbar) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatScrollbar);
      gpDC6ChatScrollbar = 0;
    }
    if (gpDC6JoinGameScrollbar) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6JoinGameScrollbar);
      gpDC6JoinGameScrollbar = 0;
    }
    if (gpDC6ChatLeftButtons1) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatLeftButtons1);
      gpDC6ChatLeftButtons1 = 0;
    }
    if (gpDC6ChatLeftButtons2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatLeftButtons2);
      gpDC6ChatLeftButtons2 = 0;
    }
    if (gpDC6ChatLeftButtons3) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatLeftButtons3);
      gpDC6ChatLeftButtons3 = 0;
    }
    if (gpDC6ChatRightTopButtonsAlt) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatRightTopButtonsAlt);
      gpDC6ChatRightTopButtonsAlt = 0;
    }
    if (gpDC6ChatRightTopButtons) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatRightTopButtons);
      gpDC6ChatRightTopButtons = 0;
    }
    if (gpDC6ChatArrows) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6ChatArrows);
      gpDC6ChatArrows = 0;
    }
    if (DCC_JoinGame) {
      D2Win::Src::D2WinArchive::ImageFreeImage(DCC_JoinGame);
      DCC_JoinGame = 0;
    }
    if (gpDC6GameButtonBlank) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6GameButtonBlank);
      gpDC6GameButtonBlank = 0;
    }
    if (gpDC6JoinGameClickBox) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6JoinGameClickBox);
      gpDC6JoinGameClickBox = 0;
    }
    if (gpDC6NumberArrows1) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6NumberArrows1);
      gpDC6NumberArrows1 = 0;
    }
    if (gpDC6NumberArrows2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6NumberArrows2);
      gpDC6NumberArrows2 = 0;
    }
    if (gpDC6NumberArrows3) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6NumberArrows3);
      gpDC6NumberArrows3 = 0;
    }
    if (gpDC6NumberArrows4) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6NumberArrows4);
      gpDC6NumberArrows4 = 0;
    }
    if (gpDC6NumberGreyArrows) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6NumberGreyArrows);
      gpDC6NumberGreyArrows = 0;
    }
    if (gpDC6GreyLevelBox) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6GreyLevelBox);
      gpDC6GreyLevelBox = 0;
    }
    if (gpDC6CreateJoinBckg) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6CreateJoinBckg);
      gpDC6CreateJoinBckg = 0;
    }
    if (gpDC6OkayButton) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6OkayButton);
      gpDC6OkayButton = 0;
    }
    if (gpDC6CreateGameBckg) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6CreateGameBckg);
      gpDC6CreateGameBckg = 0;
    }
    if (gpDC6CreateGameButton) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6CreateGameButton);
      gpDC6CreateGameButton = 0;
    }
    if (gpDC6LauncherImageNeverLoaded) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6LauncherImageNeverLoaded);
      gpDC6LauncherImageNeverLoaded = 0;
    }
    if (gpDC6WideButtonBlank) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6WideButtonBlank);
      gpDC6WideButtonBlank = 0;
    }
    if (gpLauncherImageResource2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpLauncherImageResource2);
      gpLauncherImageResource2 = 0;
    }
    if (gpDC6YesNoButtonBlank) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6YesNoButtonBlank);
      gpDC6YesNoButtonBlank = 0;
    }
    if (gpDC6D2LogoBlackBnet) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6D2LogoBlackBnet);
      gpDC6D2LogoBlackBnet = 0;
    }
    if (gpDC6D2LogoBnet) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6D2LogoBnet);
      gpDC6D2LogoBnet = 0;
    }
    if (gpDC6BlankBckg2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6BlankBckg2);
      gpDC6BlankBckg2 = 0;
    }
    if (gpDC6GemButton) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6GemButton);
      gpDC6GemButton = 0;
    }
    if (gpDC6LadderChoiceEXP) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6LadderChoiceEXP);
      gpDC6LadderChoiceEXP = 0;
    }
    if (gpDC6HardcoreLadderBckg) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6HardcoreLadderBckg);
      gpDC6HardcoreLadderBckg = 0;
    }
    if (gpDC6PlayerProfileBckg) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6PlayerProfileBckg);
      gpDC6PlayerProfileBckg = 0;
    }
    if (gpDC6HelpBckg) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6HelpBckg);
      gpDC6HelpBckg = 0;
    }
    if (gpDC6PlayerProfileBckg2) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6PlayerProfileBckg2);
      gpDC6PlayerProfileBckg2 = 0;
    }
    if (gpDC6RadioButton) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6RadioButton);
      gpDC6RadioButton = 0;
    }
    if (gpDC6RadioButtonGrey) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6RadioButtonGrey);
      gpDC6RadioButton = 0;
    }
    if (gpDC6PopUpOk) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6PopUpOk);
      gpDC6PopUpOk = 0;
    }
    if (gpDC6CancelButtonBlankAlt) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6CancelButtonBlankAlt);
      gpDC6CancelButtonBlankAlt = 0;
    }
    if (gpDC6OverallTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6OverallTab);
      gpDC6OverallTab = 0;
    }
    if (gpDC6AmazonTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6AmazonTab);
      gpDC6AmazonTab = 0;
    }
    if (gpDC6SorceressTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6SorceressTab);
      gpDC6SorceressTab = 0;
    }
    if (gpDC6NecromancerTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6NecromancerTab);
      gpDC6NecromancerTab = 0;
    }
    if (gpDC6PaladinTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6PaladinTab);
      gpDC6PaladinTab = 0;
    }
    if (gpDC6BarbarianTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6BarbarianTab);
      gpDC6BarbarianTab = 0;
    }
    if (gpDC6DruidTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6DruidTab);
      gpDC6DruidTab = 0;
    }
    if (gpDC6AssassinTab) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6AssassinTab);
      gpDC6AssassinTab = 0;
    }
    if (gpDC6SquelchAura) {
      D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6SquelchAura);
      gpDC6SquelchAura = 0;
    }
    if (!gpDC6SelectAura) {
      return;
    }

    D2Win::Src::D2WinArchive::ImageFreeImage(gpDC6SelectAura);
    gpDC6SelectAura = 0;
}

void __stdcall LauncherRestoreFocusToControl() {
    if (!gpChatDlgInputEditBox) {
      return;
    }

    D2Win::Src::D2WinMain::SetFocusedControl(&gpChatDlgInputEditBox->sControl);
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOG {

int __stdcall PrintCallbackSetFlag(D2ControlMsg * pControlMsg) {
    gnMCPConnectionRestoreResult = 1;
    return 1;
}

} // namespace D2Multi::OOG

namespace D2Multi::ChatDlg {

// OnPress of the chat-lobby user-list page-back button gpCtlLobbyUserListPrevPageButton:
// ScrollChannelUserList(-10); returns 1.
BOOL __stdcall OnPressUserListPrevPage(D2ControlMsg * pControlMsg) {
    ComCallback::ScrollChannelUserList(-10);
    return 1;
}

// OnPress of the chat-lobby user-list page-forward button gpCtlLobbyUserListNextPageButton:
// ScrollChannelUserList(10); returns 1.
BOOL __stdcall OnPressUserListNextPage(D2ControlMsg * pControlMsg) {
    ComCallback::ScrollChannelUserList(10);
    return 1;
}

// OnPress of the chat-lobby user-list line-back button gpCtlLobbyUserListPrevLineButton:
// ScrollChannelUserList(-1); returns 1.
BOOL __stdcall OnPressUserListPrevLine(D2ControlMsg * pControlMsg) {
    ComCallback::ScrollChannelUserList(-1);
    return 1;
}

// OnPress of the chat-lobby user-list line-forward button gpCtlLobbyUserListNextLineButton:
// ScrollChannelUserList(1); returns 1.
BOOL __stdcall OnPressUserListNextLine(D2ControlMsg * pControlMsg) {
    ComCallback::ScrollChannelUserList(1);
    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOGUtilities {

} // namespace D2Multi::OOGUtilities

namespace D2Multi::ChatDlg {

// Sets the active state of the game-list cache control pGameListCache via SetControlActive.
BOOL __fastcall LauncherSetGameListCacheActive(BOOL bActive) {
    D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, bActive);
    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOGUtilities {

int __stdcall DisableControlCallback(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, 1);
    return 1;
}

} // namespace D2Multi::OOGUtilities

namespace D2Multi::ChatDlg {

BOOL __stdcall IsLobbyInitialized() {
    return gbLobbyInitialized;
}

void __stdcall LauncherFreeLauncherForms() {
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlChannelDlgBackground);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlChannelDlgTitle);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlChannelNameLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlChannelListLabel);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlChannelOkButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlChannelDlgCancelButton);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlChannelNameEditBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlChannelList);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
    if (!gpChatDlgInputEditBox) {
      return;
    }

    D2Win::Src::D2WinMain::SetFocusedControl(&gpChatDlgInputEditBox->sControl);
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::ComCallback {

int __stdcall EditboxCallbackCOMCallbackClearChannelUserList(void * pUnused) {
    ClearChannelUserList();
    return 1;
}

} // namespace D2Multi::ComCallback

namespace D2Multi::OOGUtilities {

// Edit-box key filter installed via SetMaxLength (set site) (fpFilterCallback). Clears the TCP/IP game-list selection then returns 1.
int __stdcall EditboxCallbackD2WinTextBoxSetSelectedLine(::D2WinEditBox * pEditBox, int nTextLen, char * pKeyChar) {
    D2Win::Src::D2WinTextBox::SetSelectedLine(gpCtlChannelList, -1);
    return 1;
}

int __stdcall WaitMCPThreadDonePump(int nFrameIndex) {
    DWORD dwWaitResult = 0;
    dwWaitResult = WaitForSingleObject(D2MCPClient::McpConnect::GetMCPThread(), dwWaitResult);
    if (!dwWaitResult || gnMCPConnectionRestoreResult) {
      D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    }

    return 1;
}

int __stdcall PollMCPCharLogonPump(int nFrameIndex) {
    D2MCPClient::McpConnect::ReadAndParsePacket();
    BOOL bCharLogonSuccess = D2MCPClient::McpConnect::GetCharLogonSuccess();
    if (!bCharLogonSuccess) {
      int32_t bHasPeerName;
      bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
      if (bHasPeerName && !gnMCPConnectionRestoreResult) {
        return 1;
      }
    }

    D2MCPClient::McpConnect::SetCharLogonSuccess(0);
    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return 1;
}

} // namespace D2Multi::OOGUtilities

namespace D2Multi::ChatDlg {

int __stdcall IsServerDown() {
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      int32_t bHasPeerName = D2MCPClient::McpConnect::HasPeerName();
      if (!bHasPeerName) {
        return -1;
      }
    }

    return 0;
}

static void sLauncherAllocCharSelectComponent(D2IniConfigStrc * pCharInfo) {
    int32_t nComponentMode = 5;
    if (pCharInfo->neD2PlayerStatus & PLAYERSTATUS_Hardcore && !(pCharInfo->neD2PlayerStatus & PLAYERSTATUS_Died)) {
      BOOL bIsExpansion;
      bIsExpansion = Fog::D2CheckExpansionGame();
      if (bIsExpansion || pCharInfo->eCTEMP_eD2PlayerClassID < 5) {
        nComponentMode = 1;
      }
    }

    gpChatDlgCharSelCompositeUnit = D2Win::Src::D2Comp::AllocCharSelectComponent((uint32_t)pCharInfo->eCTEMP_eD2PlayerClassID, nComponentMode, pCharInfo->abSelCharEquip1, (char*)pCharInfo->abSelCharEquip2);
    if (!gpChatDlgCharSelCompositeUnit) {
      return;
    }

    D2Win::Src::D2Comp::SetScreenX(gpChatDlgCharSelCompositeUnit, 0x42);
    D2Win::Src::D2Comp::SetScreenY(gpChatDlgCharSelCompositeUnit, 0x23b);
    D2Win::Src::D2Comp::SetAnimationSpeed(gpChatDlgCharSelCompositeUnit, 0);
    D2Win::Src::D2Comp::SetCurrentFrame(gpChatDlgCharSelCompositeUnit, 0);
}

static void sLauncherGetDifficultyNameStringId(int32_t nDifficulty, uint16_t * wszText) {
    uint16_t* pwszLocaleStr;
    switch (nDifficulty) {
      case 0:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0xfab);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      case 1:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0xfaa);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      case 2:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0xfa9);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      case 3:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0xfa8);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      case 4:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0xfa7);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      case 5:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x2771);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      case 6:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x2772);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
      default:
        pwszLocaleStr = D2Lang::StrTable::strtable::GetLocaleString(0x1507);
      D2Lang::Unicode::UNISYS::strcpy(wszText, pwszLocaleStr);
      return;
    }
}

// A wide character that starts out cleared.
struct ChatDlgWideChar {
    uint16_t wChar;
    ChatDlgWideChar() : wChar(0) {}
};

void __stdcall UIMenuCantTestItBeacuseItCrash() {
    void** apLobbySlots = (void**)&gpLobbyForm0;
    for (int i = 0; i < 17; i++) {
      apLobbySlots[i] = 0;
    }
    gpLobbyForm0.pCtlLobbyCreateButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 6);
    gpLobbyForm0.pCtlLobbyChannelButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 7);
    gpLobbyForm0.pCtlLobbyJoinButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 8);
    gpLobbyForm0.pCtlLobbyLadderButton = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 9);
    gpLobbyForm0.pCtlLobbyGameModePanel = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 10);
    gpLobbyForm0.pCtlLobbyUnknownPanel = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0xf);
    gpLobbyForm0.pCtlLobbyLadderMode = (::D2WinSmack*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x10);
    D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyChannelButton->sControl, 0);
    FORMS_PredefinedFormStrc* pFormDef = OOGUtilities::gaPredefinedForms_b + 0x11;
    for (int i = 0; i <= 1; i++) {
      gpCtlLobbyChat[i] = D2Win::Src::D2WinMain::FormsCreateAnyForm(pFormDef);
      pFormDef++;
    }

    gpCtlConfirmDialog = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x13);
    D2IniConfigStrc* pCharData = OOGUtilities::D2IniData_multiplayer;
    ChatDlgWideChar aClassName[100];
    uint16_t* wszClassName = &aClassName[0].wChar;
    char szText[100];
    szText[0] = '\0';
    const int nExpansionMask = pCharData->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion;
    const int nHardcoreMask = pCharData->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore;
    const int nProgress = pCharData->eCTEMP_eD2PlayerStatus >> 8 & 0x1f;
    char* szTitle = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(pCharData->eCTEMP_eD2PlayerClassID, nProgress, nHardcoreMask, nExpansionMask);
    if (szTitle) {
      strcat(szText, szTitle);
    }

    strcat(szText, OOGUtilities::D2IniData_multiplayer->szNAME);
    D2Win::Src::D2WinTextBox::SetTextFromAnsi(gpCtlConfirmDialog, szText, OOGUtilities::D2IniData_multiplayer->neD2PlayerStatus >> 2 & 1);
    sLauncherGetDifficultyNameStringId(OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerClassID, wszClassName);
    ChatDlgWideChar aLevelLine[100];
    uint16_t* wszLevelLine = &aLevelLine[0].wChar;
    ChatDlgWideChar aLevel[10];
    uint16_t* wszLevel = &aLevel[0].wChar;
    uint8_t nLevel = OOGUtilities::D2IniData_multiplayer->nSelCharLevel;
    sprintf(szText, " %d ", nLevel ? nLevel : 1);
    D2Lang::Unicode::UNISYS::win2Unicode(wszLevel, szText, _countof(aLevel) - 1);
    D2Lang::Unicode::UNISYS::strcpy(wszLevelLine, D2Lang::StrTable::strtable::GetLocaleString(0xfd9));
    D2Lang::Unicode::UNISYS::toUnicode(wszLevelLine, wszLevel);
    D2Lang::Unicode::UNISYS::toUnicode(wszLevelLine, wszClassName);
    D2Win::Src::D2WinTextBox::SetText(gpCtlConfirmDialog, wszLevelLine, 0, false, 0);
    /* Last Difficulty Setting Completed: */ D2Win::Src::D2WinTextBox::SetText(gpCtlConfirmDialog, D2Lang::StrTable::strtable::GetLocaleString(0x2b74), 0, false, 0);
    switch ((OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerStatus >> 8 & 0x1f) / (OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion ? 5 : 4)) {
      case 0:
        /* None */ D2Win::Src::D2WinTextBox::SetText(gpCtlConfirmDialog, D2Lang::StrTable::strtable::GetLocaleString(0x2b75), 0, false, 0);
        break;
      case 1:
        /* Normal */ D2Win::Src::D2WinTextBox::SetText(gpCtlConfirmDialog, D2Lang::StrTable::strtable::GetLocaleString(0x1424), 0, false, 0);
        break;
      case 2:
        /* Nightmare */ D2Win::Src::D2WinTextBox::SetText(gpCtlConfirmDialog, D2Lang::StrTable::strtable::GetLocaleString(0x1423), 0, false, 0);
        break;
      default:
        /* Hell */ D2Win::Src::D2WinTextBox::SetText(gpCtlConfirmDialog, D2Lang::StrTable::strtable::GetLocaleString(0x1422), 0, false, 0);
        break;
    }

    BattleNetNews = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x17);
    if (BattleNetNews) {
      /* Battle.net News Updates */ D2Win::Src::D2WinTextBox::SetText(BattleNetNews, D2Lang::StrTable::strtable::GetLocaleString(0x2b73), 3, false, 0);
    }
}

void __stdcall FreeLobbyChatForms() {
    D2ControlStrc** pForm = gpCtlLobbyChat;
    do {
      if (*pForm) {
        D2Win::Src::D2WinMain::FormsFreeAnyForm(pForm);
        *pForm = 0;
      }

      pForm++;
    } while ((intptr_t)pForm <= (intptr_t)&gpCtlLobbyChat[1]);

    if (!gpCtlConfirmDialog) {
      return;
    }

    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlConfirmDialog);
    gpCtlConfirmDialog = 0;
}

// Converts a Unix time (seconds since 1970) to a FILETIME (100 ns ticks since 1601).
static inline void UnixTimeToFileTime(uint32_t nUnixTime, FILETIME * pFileTime) {
    *pFileTime = d2_bits_as<FILETIME>(((uint64_t)nUnixTime + 11644473600ULL) * 10000000);
}

static void __stdcall sAddMultiLineText(::D2WinTextBox * pTextBox, int32_t bAddBlankLine, char * szText, int32_t nColor) {
    char* pcNewlinePos;
    char* pcLine;
    if ((int)strlen(szText) > 0) {
      while (*szText != '\0') {
        pcNewlinePos = 0;
        pcLine = szText;
        while (*szText != '\n' && *szText != '\0') {
          szText++;
        }
        if (*szText == '\n') {
          pcNewlinePos = szText;
          *szText = '\0';
          szText++;
        }
        D2Win::Src::D2WinTextBox::SetTextFromAnsi(pTextBox, pcLine, nColor);
        if (bAddBlankLine) {
          D2Win::Src::D2WinTextBox::SetTextFromAnsi(pTextBox, "", nColor);
        }
        if (pcNewlinePos) {
          *pcNewlinePos = '\n';
        }
      }
    } else {
      D2Win::Src::D2WinTextBox::SetTextFromAnsi(pTextBox, "", nColor);
    }
}

static D2ChatDlgUnknown_0x10 * __stdcall sStoreChatMsg(int32_t nColor, int32_t nLength, char * pString) {
    D2ChatDlgUnknown_0x10* pNode = D2_NEW_AT(D2ChatDlgUnknown_0x10, ".\\Src\\ChatDlg.cpp", 0xc1d);
    memset(pNode, 0, sizeof(*pNode));
    if (pNode) {
      if (!pString) {
        pNode->pszText = 0;
      } else {
        uint32_t nTextLength = Storm::Source::SSTR::SStrLen(pString);
        char* szBufferOutput = (char*)D2_ALLOC_AT(nTextLength + 1, ".\\Src\\ChatDlg.cpp", 0xc28);
        pNode->pszText = szBufferOutput;
        if (szBufferOutput) {
          Storm::Source::SSTR::SStrCopy(szBufferOutput, pString, 0x7fffffff);
        }
      }

      pNode->nColor = nColor;
      pNode->nLength = nLength;
    }

    return pNode;
}

static void sStoreData(char * szText, int32_t nColor, int32_t nLength) {
    D2ChatDlgUnknown_0x10* pChatNode = sStoreChatMsg(nColor, nLength, szText);
    if (!pChatNode) {
      return;
    }

    EnterCriticalSection(&gChatDlgCritSect);
    if (gpChatMessageQueueHead) {
      gpChatMessageQueueTail->pNext = pChatNode;
    } else {
      gpChatMessageQueueHead = pChatNode;
    }

    gpChatMessageQueueTail = pChatNode;
    LeaveCriticalSection(&gChatDlgCritSect);
}

void __stdcall ProcessPendingMessages() {
    while (true) {
      D2ChatDlgUnknown_0x10* pMemoryToFree;
      pMemoryToFree = 0;
      EnterCriticalSection(&gChatDlgCritSect);
      if (gpChatMessageQueueHead) {
        pMemoryToFree = gpChatMessageQueueHead;
        gpChatMessageQueueHead = gpChatMessageQueueHead->pNext;
      }

      LeaveCriticalSection(&gChatDlgCritSect);
      if (!pMemoryToFree) {
        break;
      }
      if (pMemoryToFree->nLength) {
        D2Win::Src::D2WinTextBox::ClearAllLines(gpChatMessagesTextBox);
      }
      if (pMemoryToFree->pszText) {
        sAddMultiLineText(gpChatMessagesTextBox, 0, pMemoryToFree->pszText, pMemoryToFree->nColor);
        if (pMemoryToFree->pszText) {
          D2_FREE_AT(pMemoryToFree->pszText, ".\\Src\\ChatDlg.cpp", 0xc38);
        }
      }

      D2_FREE_AT(pMemoryToFree, ".\\Src\\ChatDlg.cpp", 0xc39);
      D2Win::Src::D2WinTextBox::ScrollToLine(gpChatMessagesTextBox, 0);
    }
}

static void __stdcall sFormatFileTimeToDate(char * szText, int32_t nBufSize, FILETIME * pFileTime) {
    int nZeroCount;
    uint16_t wszWideBuf[256];
    _SYSTEMTIME systemTime;
    for (nZeroCount = 0; nZeroCount < (int)_countof(wszWideBuf); nZeroCount++) {
      wszWideBuf[nZeroCount] = L'\0';
    }

    FileTimeToSystemTime(pFileTime, &systemTime);
    GetDateFormatA(0x400, 2, &systemTime, (LPCSTR)0x0, szText, nBufSize);
    int cchWideChar = 0x100;
    uint16_t* pwszWide = wszWideBuf;
    nZeroCount = -1;
    DWORD dwFlags = 1;
    char* lpMultiByteStr = szText;
    MultiByteToWideChar(GetACP(), dwFlags, lpMultiByteStr, nZeroCount, (LPWSTR)pwszWide, cchWideChar);
    D2Lang::WideCharToUTF8(szText, (const UnicodeChar*)wszWideBuf, nBufSize);
}

int __fastcall DisplayTimestampedMessage(uint32_t nUnixTime, char * pszMessage) {
    char szDateStr[64];
    FILETIME localFileTime;
    FILETIME utcFileTime;
    if (!pszMessage) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xca4);
      exit(-1);
    }
    if (nUnixTime) {
      UnixTimeToFileTime(nUnixTime, &utcFileTime);
      FileTimeToLocalFileTime(&utcFileTime, &localFileTime);
      sFormatFileTimeToDate(szDateStr, 0x40, &localFileTime);
      sStoreData(szDateStr, 0, 0);
      sStoreData(pszMessage, 4, 0);
      sStoreData("", 0, 0);
    }

    return 1;
}

int __stdcall EnqueueClearMessage() {
    D2ChatDlgUnknown_0x10* pNode = D2_NEW_AT(D2ChatDlgUnknown_0x10, ".\\Src\\ChatDlg.cpp", 0xc1d);
    memset(pNode, 0, sizeof(*pNode));
    if (pNode) {
      pNode->pszText = 0;
      pNode->nColor = 0;
      pNode->nLength = 1;
      EnterCriticalSection(&gChatDlgCritSect);
      if (gpChatMessageQueueHead) {
        gpChatMessageQueueTail->pNext = pNode;
      } else {
        gpChatMessageQueueHead = pNode;
      }

      gpChatMessageQueueTail = pNode;
      LeaveCriticalSection(&gChatDlgCritSect);
    }

    return 1;
}

int __fastcall AppendTextToTextBox(uint16_t * wszText, int32_t nLineStyle) {
    if (gpChatMessagesTextBox) {
      D2Win::Src::D2WinTextBox::SetText(gpChatMessagesTextBox, wszText, nLineStyle, false, 1);
    }

    return 1;
}

BOOL __fastcall AppendTextToTextBoxForComCallback(uint16_t * wszText, int32_t nLineStyle) {
    if (gpChatMessagesTextBox) {
      D2Win::Src::D2WinTextBox::SetText(gpChatMessagesTextBox, wszText, nLineStyle, false, 1);
    }

    return 1;
}

int __fastcall FormsDisplayBattleNetNews(uint16_t * wszText) {
    if (BattleNetNews) {
      D2Win::Src::D2WinTextBox::ClearAllLines(BattleNetNews);
      D2Win::Src::D2WinTextBox::SetText(BattleNetNews, wszText, 3, false, 0);
    }

    return 1;
}

// Shows gpCtlChannelOkButton only while gpCtlChannelNameEditBox holds a non-empty name:
// SetControlVisible(gpCtlChannelOkButton, name non-empty). Run by that edit box's change callback and once at
// the end of OpenChannelDialog.
void __stdcall UpdateChannelOkButtonState() {
    char szText[32];
    uint16_t* pwszInput = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpCtlChannelNameEditBox->sControl);
    BOOL bHasText = 0;
    if (pwszInput) {
      D2Lang::Unicode::UNISYS::WideToMultiByte(szText, (uint16_t*)pwszInput, 0x1f);
      if (strlen(szText) >= 1) {
        bHasText = 1;
      }
    }

    D2Win::Src::D2WinMain::SetControlVisible(gpCtlChannelOkButton, bHasText);
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOG {

int __stdcall DrawCallbackSetModeAndClearMsgLoop(D2ControlMsg * pControlMsg) {
    gnOpenBNetMode = 4;
    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return 1;
}

} // namespace D2Multi::OOG

namespace D2Multi::ChatDlg {

static int32_t __stdcall sSomeStrCompare(char * szText1, char * szText2) {
    int nUpper1;
    int nUpper2;
    char* pcEnd1 = szText1;
    pcEnd1 = pcEnd1 + strlen(pcEnd1) + 1;
    if ((uint32_t)((intptr_t)pcEnd1 - (intptr_t)(szText1 + 1)) < (uint32_t)(int)strlen(szText2)) {
      return -1;
    }

    int nRemaining = (int)strlen(szText2);
    int nComparison;
    while (true) {
      if (!nRemaining) {
        return 0;
      }

      nRemaining--;
      nUpper1 = toupper((int)*szText1);
      nUpper2 = toupper((int)*szText2);
      nComparison = nUpper1 - nUpper2;
      if (nComparison != 0) {
        break;
      }

      szText1++;
      szText2++;
    }

    return (uint32_t)(nComparison > 0) * 2 - 1;
}

static BOOL sHandleNotifyCommand(char * szInput, char * szCommand) {
    uint16_t wszMessage[256];
    char szMessage[256];
    int nStrLen;
    nStrLen = (int)strlen(szCommand);
    int32_t nCmpResult = sSomeStrCompare(szInput, szCommand);
    if (!nCmpResult && (szInput[(int)nStrLen] == ' ' || szInput[(int)nStrLen] == '\0')) {
      int i;
      nCmpResult = sSomeStrCompare(szInput, szCommand);
      if (nCmpResult) {
        return 1;
      }

      gnNotifyEnabled = (uint32_t)!gnNotifyEnabled;
      for (i = 0; i < 0x80; i++) {
        ((uint32_t*)wszMessage)[i] = 0;
      }

      if (gnNotifyEnabled) {
        strcpy(szMessage, "Player entering/leaving notifications are enabled.");
      } else {
        strcpy(szMessage, "Player entering/leaving notifications are disabled.");
      }

      D2Lang::toUnicode(wszMessage, szMessage, 0x200);
      if (gpChatMessagesTextBox) {
        D2Win::Src::D2WinTextBox::SetText(gpChatMessagesTextBox, wszMessage, 3, false, 1);
      }

      return 1;
    }

    return 0;
}

static BOOL __stdcall sFindSubstringMatch(char * szText, int32_t nTargetHash, int32_t nWordLen) {
    if (!nWordLen) {
      return 0;
    }

    int nTextLen = Storm::Source::SSTR::SStrLen(szText);
    for (int nStart = 0; nStart <= nTextLen - nWordLen; ++nStart) {
      if (nStart > 0 && isalnum(szText[nStart - 1])) {
        continue;
      }
      if (nStart < nTextLen - nWordLen && isalnum((szText + nStart)[nWordLen])) {
        continue;
      }

      char cSaved = (szText + nStart)[nWordLen];
      (szText + nStart)[nWordLen] = '\0';
      int nHash = Storm::Source::SSTR::SStrHashHT((uint8_t*)(szText + nStart));
      (szText + nStart)[nWordLen] = cSaved;
      if (nHash == nTargetHash) {
        return 1;
      }
    }

    return 0;
}

BOOL __stdcall DetectCDKeyInString(char * szText) {
    char szKeyBuf[1024];
    uint32_t dwKeyOut2;
    uint32_t dwKeyType;
    int nCharsCollected = 0;
    int nLength = Storm::Source::SSTR::SStrLen(szText);
    for (int i = 0; i < nLength; i++) {
      if (nLength - i < 0x10 - nCharsCollected) {
        return 0;
      }

      char cCur = szText[i];
      if (cCur >= 'A' && cCur <= 'Z' || cCur >= 'a' && cCur <= 'z' || cCur >= '0' && cCur <= '9') {
        szKeyBuf[nCharsCollected] = cCur;
        nCharsCollected++;
      } else if (cCur != '-' && cCur != ' ') {
        nCharsCollected = 0;
        continue;
      }

      if (nCharsCollected == 0x10) {
        szKeyBuf[0x10] = '\0';
        if (ComCallback::DetectCDKeyInMessage(szKeyBuf, &dwKeyType, &dwKeyOut2) && (dwKeyType == 6 || dwKeyType == 7 || dwKeyType == 10 || dwKeyType == 0xc)) {
          return 1;
        }

        nCharsCollected = 0;
      }
    }

    return 0;
}

static D2ControlStrc * sFormsCreateAnyFormFromListEx(int32_t nFormIndex) {
    if (FORMS_nListExCount >= 0x20) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1475);
      exit(-1);
    }

    D2ControlStrc* pForm = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + nFormIndex);
    FORMS_pListEx[FORMS_nListExCount] = pForm;
    FORMS_nListExCount++;
    return pForm;
}

void __stdcall FormsFreeListEx() {
    int nIndex = 0;
    if (FORMS_nListExCount > 0) {
      D2ControlStrc** pForm;
      pForm = FORMS_pListEx;
      do {
        D2Win::Src::D2WinMain::FormsFreeAnyForm(pForm);
        nIndex++;
        pForm++;
      } while (nIndex < FORMS_nListExCount);
    }

    FORMS_nListExCount = 0;
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
    gdwGameJoinRequestTick = 0;
}

void __fastcall UIMenuDrawTitleAndSubtitleOnCenterScreen(uint16_t * wszTitle, uint16_t * wszSubTitle) {
    FormsFreeListEx();
    D2ControlStrc* pForm = sFormsCreateAnyFormFromListEx(0x25);
    D2Win::Src::D2WinMain::FormsSetGlobalFormImage(pForm, 0);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(pForm, 1);
    pForm = sFormsCreateAnyFormFromListEx(0x27);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(pForm, 1);
    ::D2WinTextBox* pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x28);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08((D2ControlStrc*)pTextBox, 1);
    D2Win::Src::D2WinTextBox::SetText(pTextBox, wszTitle, 0, false, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x29);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08((D2ControlStrc*)pTextBox, 1);
    D2Win::Src::D2WinTextBox::SetText(pTextBox, wszSubTitle, 0, false, 0);
}

int __stdcall FreeListCallback(D2ControlMsg * pControlMsg) {
    FormsFreeListEx();
    return 1;
}

BOOL __stdcall InvokeCallbackIfSet(D2ControlMsg * pControlMsg) {
    if (gpfnChatDlgCallback) {
      (*gpfnChatDlgCallback)(pControlMsg);
    }

    return 1;
}

// Opens the ladder type menu: background form 0x5d (gpDC6LadderChoiceEXP), title text box 0x5e (string
// 0x14c5), buttons 0x5f HARDCORE LADDER, 0x61 STANDARD LADDER, 0x62/0x63 expansion hardcore/standard ladder
// and 0x64 CANCEL (OnPressCloseDialog); 0x60 is never created.
void __stdcall OpenLadderTypeMenu() {
    sFormsCreateAnyFormFromListEx(0x5d);
    ::D2WinTextBox* pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x5e);
    uint16_t* pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14c5);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, pwszLabel);
    sFormsCreateAnyFormFromListEx(0x5f);
    sFormsCreateAnyFormFromListEx(0x61);
    sFormsCreateAnyFormFromListEx(0x62);
    sFormsCreateAnyFormFromListEx(99);
    D2ControlStrc* pControl = sFormsCreateAnyFormFromListEx(100);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(pControl);
}

int __stdcall UpdateButtonVisibility() {
    uint32_t bConfirmJoinVisible;
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    if (!(OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Died) || !(OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore)) {
      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyCreateButton->sControl, 1);
      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyJoinButton->sControl, 1);
    }
    if (OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
      bConfirmJoinVisible = 1;
      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyChannelButton->sControl, bConfirmJoinVisible);
    } else {
      bConfirmJoinVisible = (uint32_t)!gbLobbyInitialized;
      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyChannelButton->sControl, bConfirmJoinVisible);
    }

    D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyLadderButton->sControl, (uint32_t)!gbIsChannelScreen);
    return 1;
}

void __fastcall RequestLadderRank(char * szText, int32_t bHardcore, int32_t nLadderRequestMode) {
    if (!g_pLadderBoardTextBox) {
      return;
    }

    Storm::Source::SSTR::SStrCopy(gszLadderCharNameFilter, szText, 0x7fffffff);
    if (nLadderRequestMode) {
      g_nLadderFilterMode = bHardcore ? 0x13 : 0x1b;
    } else {
      g_nLadderFilterMode = !bHardcore ? 0x9 : 0;
    }

    gnLadderCurrentFilterMode = g_nLadderFilterMode;
    gnLadderBoardSelectedRank = -1;
    gnLadderRequestedCharIndex = -1;
    D2MCPClient::McpConnect::SendCharRank(szText, bHardcore, nLadderRequestMode);
    DWORD dwTickCount = GetTickCount();
    gdwLadderRankRequestTimeout = dwTickCount + 1000;
}

// Scrolls the ladder board up one page: selected rank -= gnLadderScrollPageSize, clamped at 0.
BOOL __stdcall OnPressLadderPageUp(D2ControlMsg * pControlMsg) {
    int nRank = gnLadderBoardSelectedRank - gnLadderScrollPageSize <= 0 ? 0 : gnLadderBoardSelectedRank - gnLadderScrollPageSize;
    g_nLadderFilterMode = gnLadderCurrentFilterMode;
    gnLadderBoardSelectedRank = nRank;
    return 1;
}

BOOL __stdcall OnPressLadderPageDown(D2ControlMsg * pControlMsg) {
    int nRank = gnLadderEntryTotal - gnLadderScrollPageSize;
    if (gnLadderScrollPageSize + gnLadderBoardSelectedRank < gnLadderEntryTotal - gnLadderScrollPageSize) {
      nRank = gnLadderScrollPageSize + gnLadderBoardSelectedRank;
    }

    g_nLadderFilterMode = gnLadderCurrentFilterMode;
    gnLadderBoardSelectedRank = nRank;
    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOG::ChatDlg {

void __stdcall GameListCallback() {

}

} // namespace D2Multi::OOG::ChatDlg

namespace D2Multi::ChatDlg {

void __stdcall UIMenuLadderBoardPrintClassButtonLabels() {
    uint16_t awszCharNames[112];
    memset(awszCharNames + 80, 0, 16 * sizeof(awszCharNames[0]));
    memset(awszCharNames + 16, 0, 16 * sizeof(awszCharNames[0]));
    memset(awszCharNames + 48, 0, 16 * sizeof(awszCharNames[0]));
    memset(awszCharNames + 96, 0, 16 * sizeof(awszCharNames[0]));
    memset(awszCharNames + 64, 0, 16 * sizeof(awszCharNames[0]));
    memset(awszCharNames + 32, 0, 16 * sizeof(awszCharNames[0]));
    memset(awszCharNames, 0, 16 * sizeof(awszCharNames[0]));
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames + 0x50, "AMA", 0x10);
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames + 0x10, "SOR", 0x10);
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames + 0x30, "NEC", 0x10);
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames + 0x60, "PAL", 0x10);
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames + 0x40, "BAR", 0x10);
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames + 0x20, "DRU", 0x10);
    D2Lang::Unicode::UNISYS::win2Unicode(awszCharNames, "ASN", 0x10);
    gpCtlLadderBtnOverall = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x6e);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnOverall, 1);
    ::D2WinTextBox* pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x76);
    uint16_t* pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14ce);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, pwszLabel);
    gpCtlLadderBtnAmazon = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x6f);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnAmazon, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x77);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames + 0x50);
    gpCtlLadderBtnSorceress = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x70);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnSorceress, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x78);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames + 0x10);
    gpCtlLadderBtnNecromancer = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x71);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnNecromancer, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x79);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames + 0x30);
    gpCtlLadderBtnPaladin = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x72);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnPaladin, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x7a);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames + 0x60);
    gpCtlLadderBtnBarbarian = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x73);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnBarbarian, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x7b);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames + 0x40);
    if (!gbLadderExpansionEnabled) {
      return;
    }

    gpCtlLadderBtnDruid = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x74);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnDruid, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x7c);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames + 0x20);
    gpCtlLadderBtnAssassin = (::D2WinButton*)sFormsCreateAnyFormFromListEx(0x75);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnAssassin, 0);
    pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x7d);
    D2Win::Src::D2WinImage::SetTextW(pTextBox, awszCharNames);
}

void __stdcall DisableAllLadderButtons() {
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnOverall, 0);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnAmazon, 0);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnSorceress, 0);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnNecromancer, 0);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnPaladin, 0);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnBarbarian, 0);
    if (!gbLadderExpansionEnabled) {
      return;
    }

    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnDruid, 0);
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnAssassin, 0);
}

void __stdcall ClearLadderBoard() {
    uint16_t awszDash[2];
    char szDash[2];
    D2Win::Src::D2WinTextBox::ClearAllLines(g_pLadderBoardTextBox);
    awszDash[0] = L'\0';
    awszDash[1] = 0;
    sprintf(szDash, "-");
    D2Lang::Unicode::UNISYS::win2Unicode(awszDash, szDash, _countof(awszDash));
    D2Win::Src::D2WinTextBox::AddLines(g_pLadderBoardTextBox, awszDash, gnLadderListRowCount, 4, false);
    D2Win::Src::D2WinTextBox::ScrollToLine(g_pLadderBoardTextBox, 0);
    gnLadderScrollPos = -2;
}

// Returns the ladder filter id for class tab nLadderTab (0 Overall .. 7 Assassin) in the same group as
// nCurrentFilterMode: groups start at 0, 9, 0x13 and 0x1b and hold 8 ids each; any other nCurrentFilterMode
// halts. The eight CHATDLG_OnPressLadder* tab handlers pass their tab and g_nLadderFilterMode and store the
// result back into it.
static int32_t __stdcall sGetLadderFilterForTab(int32_t nLadderTab, uint32_t nCurrentFilterMode) {
    int32_t nBase;
    if (nCurrentFilterMode >= 0x9 && nCurrentFilterMode <= 0x10) {
      nBase = 9;
    } else if (nCurrentFilterMode <= 7) {
      nBase = 0;
    } else if (nCurrentFilterMode >= 0x13 && nCurrentFilterMode <= 0x1a) {
      nBase = 0x13;
    } else if (nCurrentFilterMode >= 0x1b && nCurrentFilterMode <= 0x22) {
      nBase = 0x1b;
    } else {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x1a23);
      exit(-1);
    }

    return nBase + nLadderTab;
}

// OnPress handler of the ladder board's overall (all classes) tab: disables the ladder buttons, highlights
// gpCtlLadderBtnOverall, and unless the filter byte already shows tab 0 (value 0 or 9), sets
// gnLadderListRowCount to 1000 (0x3e8), clears the board, recomputes the filter via sGetLadderFilterForTab(0,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1.
BOOL __stdcall OnPressLadderOverall(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnOverall, 1);
    if (g_nLadderFilterMode != 9 && g_nLadderFilterMode) {
      int32_t nFilterMode;
      gnLadderListRowCount = 1000;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(0, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Amazon tab (class id 0 + 1): disables the ladder buttons, highlights
// gpCtlLadderBtnAmazon, and unless the filter byte already shows tab 1 (value 1 or 10), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(1,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1.
BOOL __stdcall OnPressLadderAmazon(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnAmazon, 1);
    if (g_nLadderFilterMode != 10 && g_nLadderFilterMode != 1) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(1, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Sorceress tab (class id 1 + 1): disables the ladder buttons,
// highlights gpCtlLadderBtnSorceress, and unless the filter byte already shows tab 2 (value 2 or 11), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(2,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1.
BOOL __stdcall OnPressLadderSorceress(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnSorceress, 1);
    if (g_nLadderFilterMode != 0xb && g_nLadderFilterMode != 2) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(2, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Necromancer tab (class id 2 + 1): disables the ladder buttons,
// highlights gpCtlLadderBtnNecromancer, and unless the filter byte already shows tab 3 (value 3 or 12), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(3,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1.
BOOL __stdcall OnPressLadderNecromancer(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnNecromancer, 1);
    if (g_nLadderFilterMode != 0xc && g_nLadderFilterMode != 3) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(3, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Paladin tab (class id 3 + 1): disables the ladder buttons, highlights
// gpCtlLadderBtnPaladin, and unless the filter byte already shows tab 4 (value 4 or 13), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(4,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1.
BOOL __stdcall OnPressLadderPaladin(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnPaladin, 1);
    if (g_nLadderFilterMode != 0xd && g_nLadderFilterMode != 4) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(4, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Barbarian tab (class id 4 + 1): disables the ladder buttons,
// highlights gpCtlLadderBtnBarbarian, and unless the filter byte already shows tab 5 (value 5 or 14), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(5,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1.
BOOL __stdcall OnPressLadderBarbarian(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnBarbarian, 1);
    if (g_nLadderFilterMode != 0xe && g_nLadderFilterMode != 5) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(5, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Druid tab (class id 5 + 1): disables the ladder buttons, highlights
// gpCtlLadderBtnDruid, and unless the filter byte already shows tab 6 (value 6 or 15), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(6,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1. The button exists only when
// gbLadderExpansionEnabled is set.
BOOL __stdcall OnPressLadderDruid(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnDruid, 1);
    if (g_nLadderFilterMode != 0xf && g_nLadderFilterMode != 6) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(6, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

// OnPress handler of the ladder board's Assassin tab (class id 6 + 1): disables the ladder buttons,
// highlights gpCtlLadderBtnAssassin, and unless the filter byte already shows tab 7 (value 7 or 16), sets
// gnLadderListRowCount to 200 (0xc8), clears the board, recomputes the filter via sGetLadderFilterForTab(7,
// g_nLadderFilterMode), resets the selected rank and flags a reload; returns 1. The button exists only when
// gbLadderExpansionEnabled is set.
BOOL __stdcall OnPressLadderAssassin(D2ControlMsg * pControlMsg) {
    DisableAllLadderButtons();
    D2Win::Src::D2WinButton::SetPressed(gpCtlLadderBtnAssassin, 1);
    if (g_nLadderFilterMode != 0x10 && g_nLadderFilterMode != 7) {
      int32_t nFilterMode;
      gnLadderListRowCount = 200;
      ClearLadderBoard();
      gbLadderFilterPending = 1;
      nFilterMode = sGetLadderFilterForTab(7, (uint32_t)g_nLadderFilterMode);
      g_nLadderFilterMode = (uint8_t)nFilterMode;
      gnLadderBoardSelectedRank = 0;
    }

    return 1;
}

void __stdcall ClearChatHistory() {
    char (*pbyHistorySlot)[256] = gaChatDlgHistoryBuffer;
    do {
      (*pbyHistorySlot)[0] = '\0';
      pbyHistorySlot++;
    } while ((intptr_t)pbyHistorySlot < (intptr_t)((char*)&gaChatDlgHistoryBuffer + sizeof(gaChatDlgHistoryBuffer)));

    gnChatTabCompletionIndex = -1;
    gnChatHistoryEntryCount = 0;
}

static void sAppendChatToHistory(char * szText) {
    memmove(gaChatDlgHistoryBuffer + 1, gaChatDlgHistoryBuffer, sizeof(gaChatDlgHistoryBuffer) - sizeof(gaChatDlgHistoryBuffer[0]));
    strcpy((char*)gaChatDlgHistoryBuffer, szText);
    gnChatHistoryEntryCount++;
    if (gnChatHistoryEntryCount < 10) {
      return;
    }

    gnChatHistoryEntryCount = 10;
}

void __fastcall SetControlParent(D2ControlStrc * pControl) {
    D2Win::Src::D2WinMain::SetControlField4(pControl, gpDC6RadioButtonGrey);
    D2Win::Src::D2WinMain::SetControlVisible(pControl, 0);
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOG::ChatDlg {

int __stdcall PrintCallbackSetFlag(uint32_t dwUnused) {
    gbChatOptionButtonState = 1;
    return 1;
}

} // namespace D2Multi::OOG::ChatDlg

namespace D2Multi::ChatDlg {

// Message-pump callback for ReadUserProfile: asks pfnGetStoredReadUserData for the 3 profile keys of 1
// account into gapszProfileReadBuffers with buffer sizes {8, 40, 200}, and ends the message loop once the
// reply is stored or the wait was cancelled. Always returns 1.
int __stdcall PollUserProfileReply(int nFrameIndex) {
    int anBufferSizes[3];
    anBufferSizes[0] = 8;
    anBufferSizes[1] = 0x28;
    anBufferSizes[2] = 200;
    int bReplyStored = pNetworkUnknown->pfnGetStoredReadUserData(3, 1, gapszProfileReadBuffers, anBufferSizes);
    if (bReplyStored || gbChatOptionButtonState) {
      D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    }

    return 1;
}

uint32_t __fastcall SendProfileData(char * szAccount, char * szSex, char * szLocation, char * szDescription) {
    char* aszProfileValues[3];
    aszProfileValues[1] = szLocation;
    aszProfileValues[0] = szSex;
    aszProfileValues[2] = szDescription;
    uint32_t nResult = pNetworkUnknown->pfnSendWriteUserData(szAccount, 3, gaszChatDlgProfileKeys, aszProfileValues);
    return nResult;
}

// Shows a line in the lobby chat text box, when it exists.
static inline void CHATDLG_PrintChatText(uint16_t* pwszText, int nColor) {
    if (gpChatMessagesTextBox) {
      D2Win::Src::D2WinTextBox::SetText(gpChatMessagesTextBox, pwszText, nColor, false, 1);
    }
}

BOOL __stdcall ToggleLadderNews(D2ControlMsg * pControlMsg) {
    if (gbLadderNewsExpanded) {
      D2Win::Src::D2WinButton::SetImageIndex(gpCtlLobbyLadderNewsToggle, 0);
      gbLadderNewsExpanded = 0;
      CHATDLG_PrintChatText(D2Lang::StrTable::strtable::GetLocaleString(0x14d7), 0xb);
    } else {
      D2Win::Src::D2WinButton::SetImageIndex(gpCtlLobbyLadderNewsToggle, 2);
      gbLadderNewsExpanded = 1;
      if (rand() % 1000 == 0) {
        CHATDLG_PrintChatText(D2Lang::StrTable::strtable::GetLocaleString(0x14d8), 0xb);
      } else if (rand() % 1000 == 0 && rand() % 1000 == 0) {
        uint16_t awszMessage[20];
        Fog::File::CONTAINER_InitializeBuffer(awszMessage, 2, 0x14, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        D2Lang::toUnicode(awszMessage, "Moooooooo!", 0xc);
        CHATDLG_PrintChatText(awszMessage, 9);
      } else {
        CHATDLG_PrintChatText(D2Lang::StrTable::strtable::GetLocaleString(0x14d6), 0xb);
      }
    }

    return 1;
}

// OnPress handler of the chat-commands dialog button (form record, FORM_Button, string 0x13ee, created by
// UIMenuDialogWindowChatCommands): calls FreeChatCommandsDialog; returns 1.
BOOL __stdcall OnPressChatCommandsOK(D2ControlMsg * pControlMsg) {
    OOGUtilities::FreeChatCommandsDialog();
    return 1;
}

void __stdcall RefreshGameNameDisplay() {
    int nClearCount;
    BOOL bActive;
    uint16_t awszGameNames[512];
    char aszGameNames[512];
    for (nClearCount = 0; nClearCount < (int)_countof(awszGameNames); nClearCount++) {
      awszGameNames[nClearCount] = L'\0';
    }

    if (!pGameListCache) {
      return;
    }

    aszGameNames[0] = '\0';
    D2ChatPlayerNameNodeStrc* pszNameNode;
    pszNameNode = gpChatPlayerNameListHead;
    int nUsedLen = 0;
    while (pszNameNode) {
      if (nUsedLen >= 0x200) {
        break;
      }

      strncat(aszGameNames, pszNameNode->szName, 0x200 - nUsedLen);
      int nLen = (int)strlen(aszGameNames);
      pszNameNode = pszNameNode->pNext;
      nUsedLen = nLen;
    }

    if (aszGameNames[0] == '\0') {
      bActive = 1;
    } else {
      bActive = 0;
    }

    D2Win::Src::D2WinMain::SetControlActive(ghWndGameNameEditBox, bActive);
    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(awszGameNames, aszGameNames, 0x200);
    D2Win::Src::D2WinTextBox::SetText(pGameListCache, awszGameNames, 1, false, 0);
}

void __stdcall FreePlayerNameList() {
    D2ChatPlayerNameNodeStrc* pMemoryToFree = gpChatPlayerNameListHead;
    while (pMemoryToFree) {
      D2ChatPlayerNameNodeStrc* pNext;
      pNext = pMemoryToFree->pNext;
      D2_FREE_AT(pMemoryToFree, ".\\Src\\ChatDlg.cpp", 0x1c01);
      pMemoryToFree = pNext;
    }

    gpChatPlayerNameListHead = 0;
}

int __stdcall CancelGameCreate() {
    D2MCPClient::McpConnect::SendCancelGameCreate();
    D2MCPClient::McpConnect::SetIsMPCJoinSuccesfull(0);
    return 1;
}

static void __stdcall sParseCommandArgument(int32_t nMaxLen, char * szSource, char * szDest) {
    char* pszSpace = Storm::Source::SSTR::SStrChr(szSource, ' ');
    if (pszSpace) {
      Storm::Source::SSTR::SStrCopy(szDest, pszSpace + 1, nMaxLen);
      return;
    }

    *szDest = '\0';
}

void __stdcall FreeAllForms() {
    static D2ControlStrc * gpChatDlgMainControl;

    OOGUtilities::UpdateGameListFilter();
    OOGUtilities::UIMenuDestroyLobbyAndJoinGameForms();
    LauncherFreeLauncherForms();
    FormsFreeListEx();
    OOGUtilities::CloseProfileDialog();
    g_pLadderBoardTextBox = 0;
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpControlJoinGameError);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpChatDlgMainControl);
    if (OOGUtilities::gnGameListFilterState == 1) {
      OOGUtilities::FreeChatCommandsDialog();
    }
    if (OOGUtilities::gpChatFormList == 0x3) {
      OOGUtilities::gpChatFormList = 0;
    }
    if (!pGameListCache) {
      return;
    }

    D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, 1);
}

BOOL __stdcall SetDestroyCallback(uint32_t dwUnused, ChatDlgCallback pfnCallback) {
    if (!pfnCallback) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x559);
      exit(-1);
    }

    FreeAllForms();
    gpfnChatDlgCallback = pfnCallback;
    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi {

BOOL __stdcall ChatDlgFreeFormsAndShowLadder(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    ChatDlg::FreeAllForms();
    ChatDlg::OpenLadderTypeMenu();
    return 1;
}

} // namespace D2Multi

namespace D2Multi::ChatDlg {

int __stdcall HandleTabCompletion(::D2WinEditBox * pEditBox, int nSize, char * szText) {
    if (*szText == '\x0e') {
      char szInputText[256];
      char szChannelName[256];
      char szArgPrefix[256];
      char szArgRemainder[256];
      uint16_t* pwszInput = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpChatDlgInputEditBox->sControl);
      if (pwszInput && gpCurrentChatRoomContext) {
        OOGUtilities::CopyChannelName(gpCurrentChatRoomContext->szUsername, szChannelName);
        uint16_t wszResult[256];
        Fog::File::CONTAINER_InitializeBuffer(wszResult, 2, 0x100, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
        D2Lang::Unicode::UNISYS::WideToMultiByte(szInputText, pwszInput, 0x100);
        const int nTextLength = strlen(szInputText);
        if ((int)strlen(szChannelName) + nTextLength > 0xff) {
          return 0;
        }

        strncpy(szArgPrefix, szInputText, nSize);
        szArgPrefix[nSize] = '\0';
        strncpy(szArgRemainder, &szInputText[nSize], nTextLength - nSize);
        szArgRemainder[nTextLength - nSize] = '\0';
        sprintf(szInputText, "%s%s%s", szArgPrefix, szChannelName, szArgRemainder);
        D2Lang::Unicode::UNISYS::win2Unicode(wszResult, szInputText, _countof(wszResult));
        D2Win::Src::D2WinEditBox::SetTextWide(gpChatDlgInputEditBox, wszResult);
      }
      return 0;
    }

    if (*szText == '\t') {
      if (gnChatHistoryEntryCount) {
        ++gnChatTabCompletionIndex;
        if (gnChatTabCompletionIndex >= gnChatHistoryEntryCount) {
          gnChatTabCompletionIndex = 0;
        }
        D2Win::Src::D2WinEditBox::SetTextFromAnsi(gpChatDlgInputEditBox, gaChatDlgHistoryBuffer[gnChatTabCompletionIndex]);
      }
      return 0;
    }

    return 1;
}

int __fastcall UIMenuDrawSpecificJoinGameError(uint16_t * wszText, ChatDlgCallback pfnCallback) {
    FreeAllForms();
    if (pGameListCache) {
      D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, 0);
    }

    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    gpControlJoinGameError = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x1d);
    D2Win::Src::D2WinImage::SetTextW(gpControlJoinGameError, wszText);
    gpfnChatDlgCallback = pfnCallback;
    return 1;
}

void __stdcall ResetButtonsAndForms() {
    FreeAllForms();
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    OOGUtilities::gpChatFormList = 0;
}

void __stdcall CreateAllForms() {
    char szRealmCharName[256];
    if (!gbLobbyInitialized) {
      return;
    }

    gbLobbyInitialized = 0;
    sprintf(szRealmCharName, "%s,%s", OOGUtilities::D2IniData_multiplayer->szCharacterRealm, OOGUtilities::D2IniData_multiplayer->szNAME);
    FreeLobbyChatForms();
    if (gpChatDlgCharSelCompositeUnit) {
      D2Win::Src::D2Comp::DestroyCompositeUnit(gpChatDlgCharSelCompositeUnit, 1);
    }

    gpChatDlgCharSelCompositeUnit = 0;
    D2Win::Src::D2WinMain::SetBackgroundDC6(gpDC6BnetBackground);
    gpLobbyForm0.pLobbyForm0 = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b);
    gpLobbyForm0.pLobbyForm1 = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 1);
    gpLobbyForm0.pLobbyForm2 = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 2);
    gpLobbyForm0.pLobbyForm3 = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 3);
    gpLobbyForm0.pLobbyForm4 = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 4);
    gpLobbyForm0.pLobbyForm5 = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 5);
    gpLobbyForm0.pCtlLobbyUserListPrevPageButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0xb);
    gpLobbyForm0.pCtlLobbyUserListNextPageButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0xc);
    gpLobbyForm0.pCtlLobbyUserListPrevLineButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0xd);
    gpLobbyForm0.pCtlLobbyUserListNextLineButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0xe);
    D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyChannelButton->sControl, 1);
    gpChatDlgInputEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x16);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gpChatDlgInputEditBox, (fpD2WinEditBoxFilter)HandleTabCompletion);
    D2Win::Src::D2WinEditBox::SetChangeCallback(gpChatDlgInputEditBox, ComCallback::EditboxCallbackCOMCallbackClearChannelUserList);
    D2Win::Src::D2WinMain::SetFocusedControl(&gpChatDlgInputEditBox->sControl);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpChatDlgInputEditBox, 200);
    ComCallback::ClearChannelUserList();
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListPrevPageButton, 1);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListNextPageButton, 1);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListPrevLineButton, 1);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListNextLineButton, 1);
    ::D2WinButton** ppButtonSlot = gaChatUserListButtonArray;
    int nYPos = 0x28;
    do {
      ::D2WinButton* pButton;
      pButton = D2Win::Src::D2WinButton::D2WinButton(nYPos, 0x24f, 0x3c, 100, nullptr, ComCallback::HandleUserListClick, 0, 0, 4, 0, nullptr);
      *ppButtonSlot = pButton;
      nYPos += 0x3c;
      ppButtonSlot++;
    } while (nYPos < 700);

    gpCtlLobbyAccountList = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x14);
    D2Win::Src::D2WinMain::SetControlActive(gpCtlLobbyAccountList, 0);
    gpCtlLobbyLadderNewsToggle = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x1c);
    if (!gbLadderNewsExpanded) {
      return;
    }

    D2Win::Src::D2WinButton::SetImageIndex(gpCtlLobbyLadderNewsToggle, 2);
}

// Battle.net game creation and joining functions - handle both realm and open bnet modes
uint32_t __fastcall CreateGame(mcp0x03data * pMcpData, char * szServerIp) {
    int32_t nHasPeer;
    uint16_t* pwszError;
    if (!OOGUtilities::DisableControlCallback) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x559);
      exit(-1);
    }

    FreeAllForms();
    gpfnChatDlgCallback = OOGUtilities::DisableControlCallback;
    strcpy(OOGUtilities::D2IniData_multiplayer->szGAMENAME, pMcpData->szGameName);
    strcpy(OOGUtilities::D2IniData_multiplayer->szGamePassword, pMcpData->szGamePassword);
    strcpy(OOGUtilities::D2IniData_multiplayer->szGameDescription, pMcpData->szGameDescription);
    OOGUtilities::gpChatFormList = 0x1;
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      nHasPeer = D2MCPClient::McpConnect::HasPeerName();
      if (nHasPeer) {
        OOGUtilities::D2IniData_multiplayer->nGAMETYPE = GAMETYPE_BNET_BETA;
        do {
          CreateJoinGameRequestId++;
        } while (!CreateJoinGameRequestId);
        D2MCPClient::McpConnect::SetIsMPCJoinSuccesfull(0);
        D2MCPClient::McpConnect::SendCreateGame(pMcpData, (int16_t)CreateJoinGameRequestId);
        OOGUtilities::LastGameRequestId = CreateJoinGameRequestId;
        return 1;
      }

      OOGUtilities::gpChatFormList = 0;
      /* No new games can be created right now, Please Join a game or try later. */ pwszError = D2Lang::StrTable::strtable::GetLocaleString(0x2b0c);
      UIMenuDrawSpecificJoinGameError(pwszError, OOGUtilities::DisableControlCallback);
      return 0;
    }

    OOGUtilities::D2IniData_multiplayer->nGAMETYPE = GAMETYPE_OBNET_HOST;
    strcpy(OOGUtilities::D2IniData_multiplayer->szSERVERIP, szServerIp);
    gnOpenBNetMode = 1;
    D2Win::Src::D2WinMain::SetCursorDC6(nullptr);
    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return 1;
}

// Battle.net game creation and joining functions - handle both realm and open bnet modes
BOOL __fastcall JoinGame(int16_t nJoinId, char * szGameName, char * szPassword, char * szServerIp) {
    OOGUtilities::gpChatFormList = 0x2;
    SetDestroyCallback(0, OOGUtilities::DisableControlCallback);
    OOGUtilities::D2IniData_multiplayer->nJOINID = nJoinId;
    strcpy(OOGUtilities::D2IniData_multiplayer->szGAMENAME, szGameName);
    strcpy(OOGUtilities::D2IniData_multiplayer->szGamePassword, szPassword);
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      if (D2MCPClient::McpConnect::HasPeerName()) {
        OOGUtilities::D2IniData_multiplayer->nGAMETYPE = GAMETYPE_BNET;
        do {
          CreateJoinGameRequestId++;
        } while (!CreateJoinGameRequestId);

        D2MCPClient::McpConnect::SendJoinGame(szGameName, szPassword, CreateJoinGameRequestId);
        OOGUtilities::LastGameRequestId = CreateJoinGameRequestId;
        D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, 1);
        return TRUE;
      }

      OOGUtilities::gpChatFormList = 0;
      UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1413), OOGUtilities::DisableControlCallback);
      return FALSE;
    }

    OOGUtilities::D2IniData_multiplayer->nGAMETYPE = GAMETYPE_OBNET_JOIN;
    strcpy(OOGUtilities::D2IniData_multiplayer->szSERVERIP, szServerIp);
    gnOpenBNetMode = 1;
    D2Win::Src::D2WinMain::SetCursorDC6(nullptr);
    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return TRUE;
}

// Change callback of gpCtlChannelNameEditBox: calls UpdateChannelOkButtonState and returns 1.
int __stdcall EditboxCallbackChatDlgUpdateChannelOkButtonState(void * pUnknown) {
    UpdateChannelOkButtonState();
    return 1;
}

// OnPress of the CANCEL button (form 0x26, record, string 0x13ef) of the chat password/CD-key warning popup:
// clears gpChatDlgInputEditBox and closes the popup (FormsFreeListEx); returns 1. The popup builder
// UIMenuDrawTitleAndSubtitleOnCenterScreen creates forms 0x25/0x27/0x28/0x29 but never 0x26, so this button
// is never shown in the original game.
BOOL __stdcall OnPressChatWarningCancel(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinEditBox::SetTextWide(gpChatDlgInputEditBox, nullptr);
    FormsFreeListEx();
    return 1;
}

void __fastcall UIMenuDrawTitleOnCenterSmaller(uint16_t * wszTitle, ChatDlgCallback pCallback) {
    FormsFreeListEx();
    D2ControlStrc* pForm = sFormsCreateAnyFormFromListEx(0x21);
    D2Win::Src::D2WinMain::FormsSetGlobalFormImage(pForm, 0);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(pForm, 1);
    pForm = sFormsCreateAnyFormFromListEx(0x22);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(pForm, 1);
    ::D2WinTextBox* pTitleTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x24);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08((D2ControlStrc*)pTitleTextBox, 1);
    D2Win::Src::D2WinTextBox::SetText(pTitleTextBox, wszTitle, 0, false, 0);
    gpfnChatDlgCallback = pCallback ? pCallback : FreeListCallback;
}

void __fastcall UIMenuPrintSmallTitleOnCenterScreen(uint16_t * wszText, ChatDlgCallback pCallback) {
    FormsFreeListEx();
    D2ControlStrc* pForm = sFormsCreateAnyFormFromListEx(0x21);
    D2Win::Src::D2WinMain::FormsSetGlobalFormImage(pForm, 0);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(pForm, 1);
    pForm = sFormsCreateAnyFormFromListEx(0x23);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08(pForm, 1);
    ::D2WinTextBox* pTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x24);
    D2Win::Src::D2WinMain::SetUnsetFlag0x08((D2ControlStrc*)pTextBox, 1);
    D2Win::Src::D2WinTextBox::SetText(pTextBox, wszText, 0, false, 0);
    gpfnChatDlgCallback = pCallback ? pCallback : FreeListCallback;

    gdwGameJoinRequestTick = GetTickCount();
}

// OnPress handler: UpdateButtonVisibility, then FreeAllForms; returns 1.
BOOL __stdcall OnPressCloseDialog(D2ControlMsg * pControlMsg) {
    UpdateButtonVisibility();
    FreeAllForms();
    return 1;
}

// OnPress handler of the ladder-board button gaPredefinedForms_b[0x6d] (FORM_Button, string 0x13ef), created
// by UIMenuLadderBoardPrintClassesAndTableHeaders: releases gpCtlLobbyChannelButton, gpCtlLobbyCreateButton
// and gpCtlLobbyJoinButton, destroys the chat forms (FreeAllForms) and reopens the ladder type menu
// (OpenLadderTypeMenu); returns 1.
BOOL __stdcall OnPressCloseLadderBoard(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    FreeAllForms();
    OpenLadderTypeMenu();
    return 1;
}

BOOL __stdcall UpdateChatRoomList() {
    bool bMatch;
    char szCell[256];
    int32_t nScrollPos = D2Win::Src::D2WinTextBox::GetScrollPosition(g_pLadderBoardTextBox);
    int32_t nVisibleLines = D2Win::Src::D2WinTextBox::GetVisibleLineCount(g_pLadderBoardTextBox);
    int32_t nEndLine = nVisibleLines + nScrollPos < gnLadderListRowCount ? nVisibleLines + nScrollPos : gnLadderListRowCount;
    while (nScrollPos < nEndLine) {
      uint16_t* pwszCell;
      pwszCell = D2Win::Src::D2WinTextBox::GetLineCellValue(g_pLadderBoardTextBox, nScrollPos, 0);
      D2Lang::Unicode::UNISYS::WideToMultiByte(szCell, (uint16_t*)pwszCell, 0x100);
      bMatch = !strcmp(szCell, "-");
      if (bMatch) {
        gnChatRoomListSelectedBase = nScrollPos / 16 << 4;
        gnLadderBoardSelectedRank = gnChatRoomListSelectedBase;
        return 1;
      }

      nScrollPos++;
    }

    return 0;
}

// Callback of the FORM_Timer record gaPredefinedForms_b[0x80], created by
// UIMenuLadderBoardPrintClassesAndTableHeaders: once gdwLadderRankRequestTimeout has passed and the ladder
// board text box exists, if the chat-room list changed (UpdateChatRoomList) or a filter change is pending and
// the selection moved, sends MCP 0x11 RequestLadderData for the selected rank and throttles the next request
// by 1000 ms; returns 1.
BOOL __stdcall OnTimerRequestLadderData(D2ControlMsg * pControlMsg) {
    static uint32_t gnChatRoomListPrevSelectedBase = -0x1;

    DWORD dwNow = GetTickCount();
    if (dwNow > gdwLadderRankRequestTimeout && g_pLadderBoardTextBox) {
      BOOL bRoomsUpdated;
      bRoomsUpdated = UpdateChatRoomList();
      if ((bRoomsUpdated || gbLadderFilterPending) && (gnLadderScrollPos != gnLadderBoardSelectedRank || gnChatRoomListSelectedBase != gnChatRoomListPrevSelectedBase)) {
        gnLadderCurrentFilterMode = g_nLadderFilterMode;
        gnLadderRequestedCharIndex = gnLadderBoardSelectedRank;
        D2MCPClient::McpConnect::SendRequestLadderData(g_nLadderFilterMode, (uint16_t)gnChatRoomListSelectedBase);
        dwNow = GetTickCount();
        gdwLadderRankRequestTimeout = dwNow + 1000;
        gnLadderScrollPos = gnLadderRequestedCharIndex;
        gnChatRoomListPrevSelectedBase = gnChatRoomListSelectedBase;
      }
    }

    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi {

BOOL __stdcall ChatDlgOnPressDestroyAllForms(D2ControlMsg * pControlMsg) {
    ChatDlg::FreeAllForms();
    return 1;
}

} // namespace D2Multi

namespace D2Multi::ChatDlg {

// Updates ladder board display after player click - renders rank cells with class colors and experience
void __fastcall HandleChatListClick(int32_t nStartRank, int32_t nRankCount, int32_t nEntryIndex, char nFilterMode, uint8_t * nLadderData) {
    static char * gaszPlayerClassTokens[7] = { (char*)"ama", (char*)"sor", (char*)"nec", (char*)"pal", (char*)"bar", (char*)"dru", (char*)"asn" };

    int nCmp;
    char* pbCopySrc;
    uint32_t nCopyLen;
    uint16_t wszNamePart[256];
    uint16_t wszEmptyMsg[256];
    char sScratch[256];
    D2LadderRowBufStrc sRowBuf;
    char szNumBuf[256];
    int nNextRank;
    uint32_t dwCharStats;
    if (!g_pLadderBoardTextBox) {
      return;
    }
    if (!nRankCount) {
      for (nCmp = 0; nCmp < 0x80; nCmp++) { ((uint32_t*)sRowBuf.wszCell)[nCmp] = 0; }

      for (nCmp = 0; nCmp < (int)_countof(wszNamePart); nCmp++) {
        wszNamePart[nCmp] = L'\0';
      }

      for (nCmp = 0; nCmp < (int)_countof(wszEmptyMsg); nCmp++) {
        wszEmptyMsg[nCmp] = L'\0';
      }

      OOGUtilities::GetProfileCharacterName(sScratch);
      D2Lang::Unicode::UNISYS::win2Unicode(wszNamePart, "Player \'%s\' is not on the ladder.", _countof(wszNamePart));
      D2Lang::Unicode::UNISYS::win2Unicode(wszEmptyMsg, sScratch, _countof(wszEmptyMsg));
      D2Lang::Unicode::UNISYS::sprintf(0x100, sRowBuf.wszCell, wszNamePart, wszEmptyMsg);
      UIMenuDrawSpecificJoinGameError(sRowBuf.wszCell, nullptr);
      return;
    }
    if ((uint8_t)nFilterMode != g_nLadderFilterMode) {
      return;
    }
    if (gnLadderBoardSelectedRank == -1) {
      D2Win::Src::D2WinTextBox::ScrollToLine(g_pLadderBoardTextBox, nStartRank);
      gnLadderRequestedCharIndex = nStartRank;
      gnLadderScrollPos = nStartRank;
      gnLadderBoardSelectedRank = nStartRank;
    }

    int nEndRank = nStartRank + nRankCount;
    if (nStartRank + nRankCount > gnLadderListRowCount) {
      nEndRank = gnLadderListRowCount;
    }
    if (nStartRank >= nEndRank) {
      return;
    }

    int nEntryStride = nEntryIndex + 0xc;
    uint8_t* pbEntry = nLadderData + 0xc;
    do {
      dwCharStats = *(uint32_t*)(pbEntry - 4);
      int nClass = dwCharStats & 0xf;
      int nLevel = (int)dwCharStats >> 0x10 & 0xff; // the game computes the level at the loop head, before strcmp and every call
      nCmp = strcmp((char*)pbEntry, gszLadderCharNameFilter);
      if (!nCmp) {
        nCopyLen = 0;
      } else {
        nCopyLen = (dwCharStats & 0x10 | 0x40) >> 4;
      }

      D2Win::Src::D2WinTextBox::ClearLineRow(g_pLadderBoardTextBox, nStartRank);
      D2Win::Src::D2WinTextBox::SetLineColor(g_pLadderBoardTextBox, nStartRank, nCopyLen);
      nNextRank = nStartRank + 1;
      _itoa(nNextRank, szNumBuf, 10);
      D2Win::Src::D2WinTextBox::SetLineCellTextA(g_pLadderBoardTextBox, szNumBuf, nStartRank, 0);
      sRowBuf.szName[0] = '\0';
      pbCopySrc = D2Win::Src::D2WinSmack::D2CompGetTitleFromProgress(nClass, dwCharStats >> 8 & 0x1f, dwCharStats & 0x20, dwCharStats & 0x40);
      if (pbCopySrc) {
        strcat(sRowBuf.szName, pbCopySrc);
      }

      strcat(sRowBuf.szName, (char*)pbEntry);
      D2Win::Src::D2WinTextBox::SetLineCellTextA(g_pLadderBoardTextBox, sRowBuf.szName, nStartRank, 1);
      D2Win::Src::D2WinTextBox::SetLineCellTextA(g_pLadderBoardTextBox, gaszPlayerClassTokens[nClass], nStartRank, 2);
      _itoa(nLevel, szNumBuf, 10);
      D2Win::Src::D2WinTextBox::SetLineCellTextA(g_pLadderBoardTextBox, szNumBuf, nStartRank, 3);
      for (nCmp = 0; nCmp < 0x80; nCmp++) { ((uint32_t*)sRowBuf.wszCell)[nCmp] = 0; }

      D2Lang::StrTable::strtable::FormatUInt64WithAbbrev(sRowBuf.wszCell, *(uint64_t*)(pbEntry - 0xc), 0xff);
      D2Win::Src::D2WinTextBox::SetLineCellTextWDirect(g_pLadderBoardTextBox, sRowBuf.wszCell, nStartRank, 4);
      pbEntry += nEntryStride;
      nStartRank = nNextRank;
    } while (nNextRank < nEndRank);
}

void __stdcall UIMenuLadderBoardPrintClassesAndTableHeaders() {
    UIMenuLadderBoardPrintClassButtonLabels();
    D2ControlStrc* pForm = sFormsCreateAnyFormFromListEx(0x6d);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(pForm);
    ::D2WinTextBox* pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x67);
    uint16_t* pwszLabel;
    if (D2Lang::StrTable::strtable::GetLanguageCode() == 3) {
      pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x2b54);
    } else {
      pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14c8);
    }
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x68);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14c9);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x69);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14ca);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x6b);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14cc);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x6a);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0xfd9);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    g_pLadderBoardTextBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x6c);
    D2Win::Src::D2WinTextBox::SetScrollbarStyle(g_pLadderBoardTextBox, 0x10);
    D2Win::Src::D2WinTextBox::SetColumnCount(g_pLadderBoardTextBox, 5);
    D2Win::Src::D2WinTextBox::SetLinePadding(g_pLadderBoardTextBox, 0, -6);
    D2Win::Src::D2WinTextBox::SetColumnWidth(g_pLadderBoardTextBox, 0, 0);
    D2Win::Src::D2WinTextBox::SetColumnAlignment(g_pLadderBoardTextBox, 0, 0x10);
    D2Win::Src::D2WinTextBox::SetColumnWidth(g_pLadderBoardTextBox, 1, 0x23);
    D2Win::Src::D2WinTextBox::SetColumnWidth(g_pLadderBoardTextBox, 2, 0xa5);
    D2Win::Src::D2WinTextBox::SetColumnWidth(g_pLadderBoardTextBox, 3, 0xc3);
    D2Win::Src::D2WinTextBox::SetColumnAlignment(g_pLadderBoardTextBox, 3, 0x10);
    D2Win::Src::D2WinTextBox::SetColumnWidth(g_pLadderBoardTextBox, 4, 0xdc);
    D2Win::Src::D2WinTextBox::SetColumnAlignment(g_pLadderBoardTextBox, 4, 0x10);
    ClearLadderBoard();
    ::D2WinTimer* pTimer = (::D2WinTimer*)sFormsCreateAnyFormFromListEx(0x80);
    D2Win::Src::D2WinTimer::DisableSpaceKey(pTimer);
    D2Win::Src::D2WinTimer::SetRepeating(pTimer);
    gszLadderCharNameFilter[0] = '\0';
}

void __stdcall OpenLadderClassicSoftcore() {
    uint16_t* pwszLabel;
    gbLadderExpansionEnabled = 0;
    gpCtlLadderBtnOverall = 0;
    gpCtlLadderBtnAmazon = 0;
    gpCtlLadderBtnSorceress = 0;
    gpCtlLadderBtnNecromancer = 0;
    gpCtlLadderBtnPaladin = 0;
    gpCtlLadderBtnBarbarian = 0;
    gpCtlLadderBtnDruid = 0;
    gpCtlLadderBtnAssassin = 0;
    g_pLadderBoardTextBox = 0;
    gnLadderListRowCount = 1000;
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      int32_t nHasPeer;
      nHasPeer = D2MCPClient::McpConnect::HasPeerName();
      if (!nHasPeer) {
        pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1413);
        UIMenuDrawSpecificJoinGameError(pwszLabel, nullptr);
        return;
      }
    }

    sFormsCreateAnyFormFromListEx(0x65);
    ::D2WinTextBox* pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x66);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14c5);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    UIMenuLadderBoardPrintClassesAndTableHeaders();
    gnLadderScrollPos = -2;
    gnLadderCurrentFilterMode = 0x23;
    gnLadderScrollPageSize = 0x10;
    gnLadderEntryTotal = 1000;
    D2MCPClient::McpConnect::SetGameListCallbacks((pfnMCPGameListEntry)HandleChatListClick, OOG::ChatDlg::GameListCallback);
}

void __stdcall OpenLadderClassicHardcore() {
    uint16_t* pwszLabel;
    gbLadderExpansionEnabled = 0;
    gpCtlLadderBtnOverall = 0;
    gpCtlLadderBtnAmazon = 0;
    gpCtlLadderBtnSorceress = 0;
    gpCtlLadderBtnNecromancer = 0;
    gpCtlLadderBtnPaladin = 0;
    gpCtlLadderBtnBarbarian = 0;
    gpCtlLadderBtnDruid = 0;
    gpCtlLadderBtnAssassin = 0;
    g_pLadderBoardTextBox = 0;
    gnLadderListRowCount = 1000;
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      int32_t nHasPeer;
      nHasPeer = D2MCPClient::McpConnect::HasPeerName();
      if (!nHasPeer) {
        pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1413);
        UIMenuDrawSpecificJoinGameError(pwszLabel, nullptr);
        return;
      }
    }

    sFormsCreateAnyFormFromListEx(0x65);
    ::D2WinTextBox* pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x66);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x14c6);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    UIMenuLadderBoardPrintClassesAndTableHeaders();
    gnLadderScrollPos = -2;
    gnLadderCurrentFilterMode = 0x23;
    gnLadderScrollPageSize = 0x10;
    gnLadderEntryTotal = 1000;
    D2MCPClient::McpConnect::SetGameListCallbacks((pfnMCPGameListEntry)HandleChatListClick, OOG::ChatDlg::GameListCallback);
}

void __stdcall OpenLadderExpansionSoftcore() {
    uint16_t* pwszLabel;
    gbLadderExpansionEnabled = 1;
    gpCtlLadderBtnOverall = 0;
    gpCtlLadderBtnAmazon = 0;
    gpCtlLadderBtnSorceress = 0;
    gpCtlLadderBtnNecromancer = 0;
    gpCtlLadderBtnPaladin = 0;
    gpCtlLadderBtnBarbarian = 0;
    gpCtlLadderBtnDruid = 0;
    gpCtlLadderBtnAssassin = 0;
    g_pLadderBoardTextBox = 0;
    gnLadderListRowCount = 1000;
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      int32_t nHasPeer;
      nHasPeer = D2MCPClient::McpConnect::HasPeerName();
      if (!nHasPeer) {
        pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1413);
        UIMenuDrawSpecificJoinGameError(pwszLabel, nullptr);
        return;
      }
    }

    sFormsCreateAnyFormFromListEx(0x65);
    ::D2WinTextBox* pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x66);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x276a);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    UIMenuLadderBoardPrintClassesAndTableHeaders();
    gnLadderScrollPos = -2;
    gnLadderCurrentFilterMode = 0x23;
    gnLadderScrollPageSize = 0x10;
    gnLadderEntryTotal = 1000;
    D2MCPClient::McpConnect::SetGameListCallbacks((pfnMCPGameListEntry)HandleChatListClick, OOG::ChatDlg::GameListCallback);
}

void __stdcall OpenLadderExpansionHardcore() {
    uint16_t* pwszLabel;
    gbLadderExpansionEnabled = 1;
    gpCtlLadderBtnOverall = 0;
    gpCtlLadderBtnAmazon = 0;
    gpCtlLadderBtnSorceress = 0;
    gpCtlLadderBtnNecromancer = 0;
    gpCtlLadderBtnPaladin = 0;
    gpCtlLadderBtnBarbarian = 0;
    gpCtlLadderBtnDruid = 0;
    gpCtlLadderBtnAssassin = 0;
    g_pLadderBoardTextBox = 0;
    gnLadderListRowCount = 1000;
    if (OOGUtilities::D2IniData_multiplayer->szCharacterRealm[0] != '\0') {
      int32_t nHasPeer;
      nHasPeer = D2MCPClient::McpConnect::HasPeerName();
      if (!nHasPeer) {
        pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x1413);
        UIMenuDrawSpecificJoinGameError(pwszLabel, nullptr);
        return;
      }
    }

    sFormsCreateAnyFormFromListEx(0x65);
    ::D2WinTextBox* pHeaderBox = (::D2WinTextBox*)sFormsCreateAnyFormFromListEx(0x66);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x276b);
    D2Win::Src::D2WinImage::SetTextW(pHeaderBox, pwszLabel);
    UIMenuLadderBoardPrintClassesAndTableHeaders();
    gnLadderScrollPos = -2;
    gnLadderCurrentFilterMode = 0x23;
    gnLadderScrollPageSize = 0x10;
    gnLadderEntryTotal = 1000;
    D2MCPClient::McpConnect::SetGameListCallbacks((pfnMCPGameListEntry)HandleChatListClick, OOG::ChatDlg::GameListCallback);
}

// OnPress handler of a ladder-board button: destroys the chat forms (FreeAllForms), opens the ladder with
// OpenLadderClassicSoftcore, sets the ladder type byte g_nLadderFilterMode = 9 and gnLadderBoardSelectedRank
// = 0; returns 1.
BOOL __stdcall OnPressLadderClassicSoftcore(D2ControlMsg * pControlMsg) {
    FreeAllForms();
    OpenLadderClassicSoftcore();
    g_nLadderFilterMode = 9;
    gnLadderBoardSelectedRank = 0;
    return 1;
}

// OnPress handler of a ladder-board button: destroys the chat forms (FreeAllForms), opens the ladder with
// OpenLadderExpansionSoftcore, sets the ladder type byte g_nLadderFilterMode = 0x1b and
// gnLadderBoardSelectedRank = 0; returns 1.
BOOL __stdcall OnPressLadderExpansionSoftcore(D2ControlMsg * pControlMsg) {
    FreeAllForms();
    OpenLadderExpansionSoftcore();
    g_nLadderFilterMode = 0x1b;
    gnLadderBoardSelectedRank = 0;
    return 1;
}

// OnPress handler of a ladder-board button: destroys the chat forms (FreeAllForms), opens the ladder with
// OpenLadderExpansionHardcore, sets the ladder type byte g_nLadderFilterMode = 0x13 and
// gnLadderBoardSelectedRank = 0; returns 1.
BOOL __stdcall OnPressLadderExpansionHardcore(D2ControlMsg * pControlMsg) {
    FreeAllForms();
    OpenLadderExpansionHardcore();
    g_nLadderFilterMode = 0x13;
    gnLadderBoardSelectedRank = 0;
    return 1;
}

// Reads szAccount's profile\sex, profile\location and profile\description keys (gaszChatDlgProfileKeys)
// through pfnSendReadUserData into szSex, szLocation and szDescription (destinations kept in
// gapszProfileReadBuffers), shows a wait title and pumps messages with PollUserProfileReply until the reply
// is stored or the title is cancelled. Returns TRUE when the read completed, FALSE when cancelled
// (gbChatOptionButtonState set by PrintCallbackSetFlag).
uint32_t __fastcall ReadUserProfile(char * szAccount, char * szSex, char * szLocation, char * szDescription) {
    gapszProfileReadBuffers[1] = szLocation;
    gapszProfileReadBuffers[0] = szSex;
    gapszProfileReadBuffers[2] = szDescription;
    pNetworkUnknown->pfnSendReadUserData(szAccount, 3, 1, gaszChatDlgProfileKeys);
    gbChatOptionButtonState = 0;
    uint16_t* pwszTitle = D2Lang::StrTable::strtable::GetLocaleString(0x147b);
    UIMenuPrintSmallTitleOnCenterScreen(pwszTitle, (ChatDlgCallback)OOG::ChatDlg::PrintCallbackSetFlag);
    D2Win::Src::D2WinMain::MessagePump(PollUserProfileReply);
    FormsFreeListEx();
    return (uint32_t)!gbChatOptionButtonState;
}

// At the dispatch it is the message id; the body reads it as a player id. The two readings are not
// reconciled.
void __fastcall StorePlayerName(uint32_t nPlayerId, uint32_t nDataLength, void * pMessageData) {
    D2ChatPlayerNameNodeStrc* pNode;
    D2ChatPlayerNameNodeStrc* pCur;
    for (pNode = gpChatPlayerNameListHead; pNode; pNode = pNode->pNext) {
      if (pNode->nPlayerId == nPlayerId) {
        goto store_name;
      }
    }

    pNode = D2_NEW_AT(D2ChatPlayerNameNodeStrc, ".\\Src\\ChatDlg.cpp", 0x1bae);
    pNode->nPlayerId = nPlayerId;
    pCur = gpChatPlayerNameListHead;
    if (!pCur || pCur->nPlayerId > (int)nPlayerId) {
      pNode->pNext = pCur;
      gpChatPlayerNameListHead = pNode;
    } else {
      D2ChatPlayerNameNodeStrc* pPrev = pCur;
      do {
        if (pCur->nPlayerId >= (int)nPlayerId) {
          break;
        }

        pPrev = pCur;
        pCur = pCur->pNext;
      } while (pCur);

      pNode->pNext = pCur;
      pPrev->pNext = pNode;
    }

    store_name:
    Storm::Source::SSTR::SStrCopy(pNode->szName, (char*)pMessageData, 0x200);
    RefreshGameNameDisplay();
}

} // namespace D2Multi::ChatDlg

namespace D2Multi {

BOOL __stdcall ChatDlgShowGatewaySelectTitle(D2ControlMsg * pControlMsg) {
    uint16_t* wszText = D2Lang::StrTable::strtable::GetLocaleString(0x147b);
    ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(wszText, nullptr);
    gnOpenBNetMode = 4;
    D2Win::Src::D2WinMain::ClearMessageLoopFlag();
    return 1;
}

} // namespace D2Multi

namespace D2Multi::OOGUtilities {

// Opens a URL in the default system browser by querying registry for .html file association. Reads
// "SOFTWARE\\Classes\\.html" to get file type, then reads "SOFTWARE\\Classes\\{type}\\shell\\open\\command"
// to get the command line. Appends the URL to the command string, creates a process via CreateProcessA with
// NORMAL_PRIORITY_CLASS flag, and closes process handles. Shows error dialog (locale 5340) if registry lookup
// fails. Uses 1024-byte buffers for registry paths and 1025-byte buffer for final command line construction.
int __stdcall OpenBrowserWithURL(D2ControlMsg * pControlMsg) {
    char* pszUrl;
    pszUrl = pNetworkUnknown->pfnSendQueryAdURL(ghBannerAdProcess);
    if (!pszUrl || !*pszUrl) {
      return 1;
    }

    if (::STORM_LaunchURL(pszUrl)) {
      pNetworkUnknown->pfnSendClickAd(ghBannerAdProcess, 1);
      ChatDlg::UIMenuDrawTitleOnCenterSmaller(D2Lang::StrTable::strtable::GetLocaleString(0x14dc), nullptr);
      return 0;
    }

    pNetworkUnknown->pfnSendClickAd(ghBannerAdProcess, 0);
    return 1;
}

// Opens the Create/Join Channels dialog: title 0x148d "Create/Join Channels", labels 0x148e "Channel Name"
// and 0x148f "Channels", the channel-name edit box gpCtlChannelNameEditBox (submit JoinChannelFromInput)
// prefilled with gszCurrentChannelName, the OK button gpCtlChannelOkButton and the channel list
// gpCtlChannelList filled with the two channel names saved in the multiplayer ini data, then the names
// returned by pfnSendGetChannelList.
void __stdcall OpenChannelDialog() {
    int nCmpResult;
    char* szChannelName;
    uint8_t* pbCmpB;
    gpCtlChannelDlgBackground = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x38);
    gpCtlChannelDlgTitle = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x39);
    uint16_t* pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x148d);
    D2Win::Src::D2WinImage::SetTextW(gpCtlChannelDlgTitle, pwszLabel);
    gpCtlChannelNameLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x3a);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x148e);
    D2Win::Src::D2WinImage::SetTextW(gpCtlChannelNameLabel, pwszLabel);
    gpCtlChannelListLabel = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x3b);
    pwszLabel = D2Lang::StrTable::strtable::GetLocaleString(0x148f);
    D2Win::Src::D2WinImage::SetTextW(gpCtlChannelListLabel, pwszLabel);
    gpCtlChannelOkButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x3f);
    gpCtlChannelDlgCancelButton = D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 100);
    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpCtlChannelDlgCancelButton);
    gpCtlChannelNameEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x3c);
    D2Win::Src::D2WinEditBox::SetMaxLength(gpCtlChannelNameEditBox, 0x20);
    D2Win::Src::D2WinEditBox::SetFilterCallback(gpCtlChannelNameEditBox, EditboxCallbackD2WinTextBoxSetSelectedLine);
    D2Win::Src::D2WinEditBox::SetChangeCallback(gpCtlChannelNameEditBox, ChatDlg::EditboxCallbackChatDlgUpdateChannelOkButtonState);
    gpCtlChannelList = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(gaPredefinedForms_b + 0x3e);
    uint8_t* pbChannelList = (uint8_t*)pNetworkUnknown->pfnSendGetChannelList((uint8_t)(char)D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & 0x20);
    if (D2IniData_multiplayer->szFirstChannel[0]) {
      D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpCtlChannelList, D2IniData_multiplayer->szFirstChannel);
    }
    if (D2IniData_multiplayer->szChannel[0]) {
      nCmpResult = strcmp(D2IniData_multiplayer->szFirstChannel, D2IniData_multiplayer->szChannel);
      if (nCmpResult) {
        D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpCtlChannelList, D2IniData_multiplayer->szChannel);
      }
    }

    uint8_t byCur = *pbChannelList;
    do {
      uint8_t* pbCmpA;
      if (!byCur) {
        szChannelName = ComCallback::GetCurrentChannelName();
        D2Win::Src::D2WinEditBox::SetTextFromAnsi(gpCtlChannelNameEditBox, szChannelName);
        D2Win::Src::D2WinMain::SetFocusedControl(&gpCtlChannelNameEditBox->sControl);
        D2Win::Src::D2WinEditBox::SelectAll(gpCtlChannelNameEditBox);
        D2Win::Src::D2WinTextBox::ScrollToLine(gpCtlChannelList, 0);
        ChatDlg::UpdateChannelOkButtonState();
        return;
      }

      pbCmpA = (uint8_t*)D2IniData_multiplayer->szChannel;
      pbCmpB = pbChannelList;
      if (!*pbCmpA || (nCmpResult = strcmp((char*)pbCmpB, (char*)pbCmpA) , nCmpResult != 0)) {
        D2Win::Src::D2WinTextBox::SetTextFromAnsiSimple(gpCtlChannelList, (char*)pbChannelList);
      }

      byCur = *pbChannelList;
      while (byCur) {
        pbChannelList++;
        byCur = *pbChannelList;
      }

      pbChannelList++;
      byCur = *pbChannelList;
    } while (true);
}

void __fastcall JoinChannelAndFreeForms(char * szChannelName) {
    pNetworkUnknown->pfnSendJoinChannel(szChannelName, 0, 0);
    ChatDlg::FreeAllForms();
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    gpChatFormList = 0;
}

int __stdcall JoinChannelFromInput(D2ControlStrc * dwUnused) {
    BOOL bVisible = D2Win::Src::D2WinMain::GetControlVisible(gpCtlChannelOkButton);
    if (!bVisible) {
      return 0;
    }

    uint16_t* pwszInput = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpCtlChannelNameEditBox->sControl);
    if (pwszInput) {
      char szChannel[256];
      D2Lang::Unicode::UNISYS::WideToMultiByte(szChannel, (uint16_t*)pwszInput, 0x100);
      JoinChannelAndFreeForms(szChannel);
    }

    return 1;
}

int __stdcall JoinDefaultChannel(D2ControlMsg * pControlMsg) {
    char szDefaultChannel[32];
    BOOL nIsConnected = pNetworkUnknown->pfnIsSocketConnected();
    if (!nIsConnected) {
      uint16_t* wszTitle;
      wszTitle = D2Lang::StrTable::strtable::GetLocaleString(0x14e7);
      ChatDlg::UIMenuDrawTitleOnCenterSmaller(wszTitle, OOG::DrawCallbackSetModeAndClearMsgLoop);
    } else {
      pNetworkUnknown->pfnNewsShutdown();
      ChatDlg::EnqueueClearMessage();
      ChatDlg::CreateAllForms();
      int32_t bRegLoaded = Storm::Source::SReg::SRegLoadString("Diablo II", "Default Channel", 0, szDefaultChannel, sizeof(szDefaultChannel));
      char* szChannelName;
      if (bRegLoaded) {
        szChannelName = szDefaultChannel;
      } else {
        szChannelName = "";
      }

      JoinChannelAndFreeForms(szChannelName);
    }

    return 1;
}

static int32_t gaOOGUtilChannelListLangNames = -0x2;
static unsigned int gdwLastChannelListClickTick;

// Whether this click on channel list line nSelectedLine completes a double click (same line within
// 500 ms); otherwise remembers the line and the time.
static inline BOOL OOGUTIL_IsChannelListDoubleClick(int32_t nSelectedLine) {
    DWORD dwTickNow = GetTickCount();
    if (nSelectedLine == gaOOGUtilChannelListLangNames && dwTickNow - gdwLastChannelListClickTick <= 500) {
      return 1;
    }

    gaOOGUtilChannelListLangNames = nSelectedLine;
    gdwLastChannelListClickTick = dwTickNow;
    return 0;
}

int __stdcall HandleChannelListDoubleClick(D2ControlMsg * pControlMsg) {
    int32_t nSelectedLine = D2Win::Src::D2WinTextBox::GetSelectedLine(gpCtlChannelList);
    if (nSelectedLine == -1) {
      return 0;
    }

    if (pControlMsg->uMsg == 0x201 && OOGUTIL_IsChannelListDoubleClick(nSelectedLine)) {
      uint16_t* pwszChannelName = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpCtlChannelNameEditBox->sControl);
      if (pwszChannelName) {
        char szChannelName[256];
        D2Lang::Unicode::UNISYS::WideToMultiByte(szChannelName, pwszChannelName, sizeof(szChannelName));
        JoinChannelAndFreeForms(szChannelName);
      }

      return 0;
    }

    uint16_t* pwszLineText = D2Win::Src::D2WinTextBox::GetSelectedLineText(gpCtlChannelList);
    if (pwszLineText) {
      D2Win::Src::D2WinEditBox::SetTextWide(gpCtlChannelNameEditBox, pwszLineText);
      D2Win::Src::D2WinMain::SetFocusedControl(nullptr);
    }

    return 0;
}

void __stdcall AbleToJoinGameOrBanned(int32_t bBanned) {
    uint16_t* pwszMessage;
    if (bBanned) {
      int32_t bHasPeer;
      bHasPeer = D2MCPClient::McpConnect::HasPeerName();
      if (!bHasPeer) {
        /*  Lost Connection to battle.net. */ pwszMessage = D2Lang::StrTable::strtable::GetLocaleString(0x14e7);
        ChatDlg::UIMenuDrawTitleOnCenterSmaller(pwszMessage, OOG::DrawCallbackSetModeAndClearMsgLoop);
        return;
      }

      gpChatFormList = 0;
      /* No new games can be created right now, Please Join a game or try later. */ pwszMessage = D2Lang::StrTable::strtable::GetLocaleString(0x2b0c);
      ChatDlg::UIMenuDrawSpecificJoinGameError(pwszMessage, DisableControlCallback);
      if (pGameListCache) {
        D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, 0);
        return;
      }
    } else {
      if (!gpChatFormList && gpControlJoinGameError) {
        ChatDlg::FreeAllForms();
      }
      if (!(D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Died) || !(D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore)) {
        D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyCreateButton->sControl, 1);
        D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyJoinButton->sControl, 1);
      }

      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyLadderButton->sControl, (uint32_t)!gbIsChannelScreen);
      if (pGameListCache) {
        D2Win::Src::D2WinMain::SetControlActive(&pGameListCache->sControl, 1);
      }
    }
}

int __stdcall JoinOrCreateGame(DWORD dwUnused) {
    static unsigned int gdwLastGameInfoPollTick;
    static unsigned int gdwOOGLobbyGameListRefreshTick;
    static uint32_t gdwLastNetworkHeartbeatTick;

    tagRECT rcCursor;
    SetRect(&rcCursor, 0x91, 0xb, 0x28f, 0x47);
    if (D2Win::Src::D2WinMain::TestMouseInRect(&rcCursor)) {
      D2Win::Src::D2WinMain::SetCursorDC6(gpDC6CursorLRotate);
    } else {
      D2Win::Src::D2WinMain::SetCursorDC6(gpDC6CursorOpenHand);
    }

    if (gpChatFormList == 2 && gdwGameJoinRequestTick > 0) {
      if (GetTickCount() - gdwGameJoinRequestTick > 30000) {
        gpChatFormList = 0;
        /* Join Failed */
        ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1415), nullptr);
        gdwGameJoinRequestTick = 0;
      }
    }

    uint32_t nLoopActivity;
    do {
      nLoopActivity = ComCallback::CheckGameJoinability() | D2MCPClient::McpConnect::ReadAndParsePacket();

      switch (gpChatFormList) {
        case 3:
          if (D2MCPClient::McpConnect::HasPeerName()) {
            D2McpGameInfoStrc* pMcpCharBuf = D2MCPClient::McpConnect::GetCharSelectBuffer();
            const uint16_t nGSRequestId = pMcpCharBuf->wRequestId;
            if (nGSRequestId) {
              if (nGSRequestId == LastGameRequestId) {
                const int32_t nResult = D2MCPClient::McpConnect::GetD2GSJoinResult();
                if (nResult == 0x33) {
                  RefreshGameListDisplay();
                  D2MCPClient::McpConnect::ClearCharSelectBuffer();
                } else if (nResult == 0x32) {
                  UIMenuDestroyLobbyAndJoinGameForms();
                  AbleToJoinGameOrBanned(1);
                  D2MCPClient::McpConnect::ClearCharSelectBuffer();
                } else if (pMcpCharBuf->nHasMoreData) {
                  RefreshGameListDisplay();
                  D2MCPClient::McpConnect::ClearCharSelectBuffer();
                } else {
                  AddGameToCache(pMcpCharBuf);
                  D2MCPClient::McpConnect::ClearCharSelectBuffer();
                }
              } else {
                if (nGSRequestId == gwLastGameInfoRequestId) {
                  DisplayGameDetails(pMcpCharBuf);
                }
                D2MCPClient::McpConnect::ClearCharSelectBuffer();
              }
            }
          }
          break;

        case 2:
          if (D2MCPClient::McpConnect::HasPeerName()) {
            const int nGSRequestId = (uint16_t)D2MCPClient::McpConnect::GetD2GSRequestId();
            if (nGSRequestId && nGSRequestId == LastGameRequestId) {
              switch (D2MCPClient::McpConnect::GetD2GSJoinResult()) {
                case 0: {
                  D2IniData_multiplayer->nGAMETYPE = GAMETYPE_BNET;
                  D2IniData_multiplayer->nJOINID = (short int)D2MCPClient::McpConnect::GetD2GSGameToken();
                  D2IniData_multiplayer->nCOMINT = D2MCPClient::McpConnect::GetD2GSGameHash();
                  const char* pszGsIp = D2MCPClient::McpConnect::GetD2GSConnectIp();
                  char* pszServerIpDst = D2IniData_multiplayer->szSERVERIP;
                  char cIpChar;
                  do {
                    cIpChar = *pszGsIp;
                    *pszServerIpDst = cIpChar;
                    pszGsIp++;
                    pszServerIpDst++;
                  } while (cIpChar != '\0');

                  gnOpenBNetMode = 1;
                  pNetworkUnknown->pfnSendNotifyJoin(D2IniData_multiplayer->szGAMENAME, D2IniData_multiplayer->szGamePassword);
                  D2Win::Src::D2WinMain::SetCursorDC6(nullptr);
                  D2Win::Src::D2WinMain::ClearMessageLoopFlag();
                  return 1;
                }
                case 0x2a:
                  gpChatFormList = 0;
                  /* Game does not exist. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1427), DisableControlCallback);
                  break;
                case 0x29:
                  gpChatFormList = 0;
                  /* Game name and password don't match. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1428), DisableControlCallback);
                  break;
                case 0x2b:
                  gpChatFormList = 0;
                  /* Game is Full. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1429), DisableControlCallback);
                  break;
                case 0x2c:
                  gpChatFormList = 0;
                  /* You do not meet the level restrictions for this game. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x142a), DisableControlCallback);
                  break;
                case 0x73:
                  gpChatFormList = 0;
                  if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
                    /* Your character must kill Baal to play in a Nightmare game. */
                    ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x5522), DisableControlCallback);
                  } else {
                    /* Your character must kill Diablo to play in a Nightmare game. */
                    ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x14f4), DisableControlCallback);
                  }
                  break;
                case 0x74:
                  gpChatFormList = 0;
                  if (D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
                    /* Your character must kill Baal in Nightmare difficulty to play in a Hell game. */
                    ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x5521), DisableControlCallback);
                  } else {
                    /* Your character must kill Diablo in Nightmare difficulty to play in a Hell game. */
                    ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x14f3), DisableControlCallback);
                  }
                  break;
                case 0x7d:
                  gpChatFormList = 0;
                  if (D2IniData_multiplayer->isLadder) {
                    /* A Non-Ladder character cannot join a game created by a Ladder character. */
                    ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x2ab1), DisableControlCallback);
                  } else {
                    /* A Ladder character cannot join a game created by a Non-Ladder character. */
                    ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x2ab2), DisableControlCallback);
                  }
                  break;
                case 0x71:
                  gpChatFormList = 0;
                  /* Hardcore and Normal Characters may not be in the same game. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1426), DisableControlCallback);
                  break;
                case 0x78:
                  gpChatFormList = 0;
                  /* A Diablo II character cannot join a game created by a Diablo II Expansion character. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x2775), DisableControlCallback);
                  break;
                case 0x79:
                  gpChatFormList = 0;
                  /* A Diablo II Expansion character cannot join a game created by a Diablo II character. */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x2776), DisableControlCallback);
                  break;
                default:
                  gpChatFormList = 0;
                  /* Join Failed */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1415), DisableControlCallback);
                  break;
              }
            }
          }
          break;

        case 1:
          if (D2MCPClient::McpConnect::HasPeerName()) {
            const int nGSRequestId = (uint16_t)D2MCPClient::McpConnect::GetD2GSRequestId();
            if (nGSRequestId && nGSRequestId == LastGameRequestId) {
              switch (D2MCPClient::McpConnect::GetD2GSJoinResult()) {
                case 0:
                  gpChatFormList = 0x2;
                  do {
                    CreateJoinGameRequestId++;
                  } while (!CreateJoinGameRequestId);

                  D2MCPClient::McpConnect::SendJoinGame(D2IniData_multiplayer->szGAMENAME, D2IniData_multiplayer->szGamePassword, CreateJoinGameRequestId);
                  LastGameRequestId = CreateJoinGameRequestId;
                  pNetworkUnknown->pfnSendStartAdvEx3(D2IniData_multiplayer->szGAMENAME, D2IniData_multiplayer->szGamePassword, "", 0);
                  break;
                case 0x1e:
                  gpChatFormList = 0;
                  /* Invalid Game Name */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1411), DisableControlCallback);
                  break;
                case 0x1f:
                  gpChatFormList = 0;
                  /* A Game Already Exists With That Name */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1412), DisableControlCallback);
                  break;
                case 0x20:
                  gpChatFormList = 0;
                  /* Server Down */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1413), DisableControlCallback);
                  break;
                default:
                  gpChatFormList = 0;
                  /* Error Creating Game */
                  ChatDlg::UIMenuDrawSpecificJoinGameError(D2Lang::StrTable::strtable::GetLocaleString(0x1414), DisableControlCallback);
                  break;
              }
            }
          }
          break;
      }

      int bPolled = 0;
      DWORD dwElapsed = GetTickCount() - gdwLastNetworkHeartbeatTick;
      if (dwElapsed >= 15000) {
        gdwLastNetworkHeartbeatTick += dwElapsed;
        bPolled = 1;
        pNetworkUnknown->pfnSendCheckAd();
        const uint16_t nPlayerStatus = D2IniData_multiplayer->eCTEMP_eD2PlayerStatus;
        if (!(nPlayerStatus & PLAYERSTATUS_Died) || !(nPlayerStatus & PLAYERSTATUS_Hardcore)) {
          int bCanJoin = 0;
          if (D2IniData_multiplayer->szCharacterRealm[0] != '\0' && !D2MCPClient::McpConnect::HasPeerName()) {
            bCanJoin = 1;
          }
          AbleToJoinGameOrBanned(bCanJoin);
        }
      }
      if (gpChatFormList == 3) {
        dwElapsed = GetTickCount() - gdwOOGLobbyGameListRefreshTick;
        if (dwElapsed >= 15000) {
          gdwOOGLobbyGameListRefreshTick += dwElapsed;
          bPolled = 1;
          RequestGameList();
        }
      }
      dwElapsed = GetTickCount() - gdwLastGameInfoPollTick;
      if (dwElapsed >= 1000) {
        gdwLastGameInfoPollTick += dwElapsed;
        bPolled = 1;
        RequestGameInfo();
      }

      ChatDlg::ProcessPendingMessages();
      if (!bPolled) {
        return 0;
      }
    } while (nLoopActivity);
    return 1;
}

// Attempts to restore MCP connection: displays connection message, creates thread if peer data exists, sends CharLogon packet. Returns 1 on success, 0 on failure.
uint32_t __stdcall RestoreMCPConnection() {
    if (D2IniData_multiplayer->szCharacterRealm[0] == '\0') {
      return 1;
    }
    if (!pNetworkUnknown) {
      return 0;
    }

    BOOL bConnected = pNetworkUnknown->pfnIsSocketConnected();
    if (!bConnected) {
      return 0;
    }

    int32_t nResult = D2MCPClient::McpConnect::HasPeerName();
    if (nResult) {
      return 1;
    }

    gnMCPConnectionRestoreResult = nResult;
    uint16_t* pwszMessage = D2Lang::StrTable::strtable::GetLocaleString(0x147b);
    ChatDlg::UIMenuPrintSmallTitleOnCenterScreen(pwszMessage, OOG::PrintCallbackSetFlag);
    uint32_t* pPeerData = (uint32_t*)pNetworkUnknown->pfnSendLogonRealmEx(D2IniData_multiplayer->szCharacterRealm, "password");
    if (!(pPeerData && *pPeerData > 8)) {
      return 0;
    }

    D2MCPClient::McpConnect::MCPConnectCreateThread(pPeerData + 1);
    D2Win::Src::D2WinMain::MessagePump(WaitMCPThreadDonePump);
    ChatDlg::FormsFreeListEx();
    if (!gnMCPConnectionRestoreResult) {
      nResult = D2MCPClient::McpConnect::HasPeerName();
      if (nResult) {
        nResult = D2MCPClient::McpConnect::GetD2GSJoinResult();
        if (!nResult) {
          D2MCPClient::McpConnect::SendCharLogonThunk(D2IniData_multiplayer->szNAME);
          D2Win::Src::D2WinMain::MessagePump(PollMCPCharLogonPump);
          ChatDlg::FormsFreeListEx();
          nResult = D2MCPClient::McpConnect::GetD2GSJoinResult();
          return (uint32_t)!nResult;
        }
      }
    }

    ChatDlg::FormsFreeListEx();
    return 0;
}

} // namespace D2Multi::OOGUtilities

namespace D2Multi::ChatDlg {

int __fastcall RunChatLobbyScreen(D2IniConfigStrc * pD2IniConfig) {

    D2ControlStrc* pCreatedForm;
    ::D2WinButton* pUserListButton;
    uint32_t dwFlags;
    FORMS_PredefinedFormStrc* pPredefFormIter;
    ::D2WinButton** ppUserListBtn;
    D2ControlStrc** pForm;
    D2LobbyControlsStrc* ppFormIter;
    char szRealmAndName[256];
    if (!D2Lang::StrTable::strtable::TablesLoadStrings(D2Win::Src::D2WinArchive::GetMemoryPool(), nullptr, Fog::D2CheckExpansionGame())) {
      return 1;
    }

    OOGUtilities::gpChatFormList = 0;
    gnOpenBNetMode = 0;
    gbLobbyInitialized = 1;
    pNetworkUnknown = pD2IniConfig->pBNetClientCallbacks;
    if (!pNetworkUnknown) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xce7);
      exit(-1);
    }

    if (!pNetworkUnknown->pfnIsSocketConnected()) {
      gnOpenBNetMode = 4;
    } else {
    ImageLoadPredefinedImagesExEx();
    D2Win::Src::D2WinMain::SetCursorDC6(gpDC6CursorOpenHand);
    gpChatMessagesTextBox = 0;
    if (OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
      D2Win::Src::D2WinMain::SetBackgroundDC6(gpDC6BnetBackground);
    } else {
      D2Win::Src::D2WinMain::SetBackgroundDC6(gpDC6WaitingRoomBackground);
    }
    if (OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
      ppFormIter = &gpLobbyForm0;
      pPredefFormIter = OOGUtilities::gaPredefinedForms_b;
      do {
        pCreatedForm = D2Win::Src::D2WinMain::FormsCreateAnyForm(pPredefFormIter);
        ppFormIter->pLobbyForm0 = pCreatedForm;
        pPredefFormIter++;
        ppFormIter = (D2LobbyControlsStrc*)&ppFormIter->pLobbyForm1;
      } while ((intptr_t)pPredefFormIter < (intptr_t)(OOGUtilities::gaPredefinedForms_b + 17));

      BattleNetNews = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x17);
    } else {
      UIMenuCantTestItBeacuseItCrash();
      sLauncherAllocCharSelectComponent(pD2IniConfig);
    }

    gpChatMessagesTextBox = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x15);
    if (OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
      gpChatDlgInputEditBox = (::D2WinEditBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x16);
      D2Win::Src::D2WinEditBox::SetFilterCallback(gpChatDlgInputEditBox, (fpD2WinEditBoxFilter)HandleTabCompletion);
      D2Win::Src::D2WinEditBox::SetChangeCallback(gpChatDlgInputEditBox, ComCallback::EditboxCallbackCOMCallbackClearChannelUserList);
      D2Win::Src::D2WinMain::SetFocusedControl(&gpChatDlgInputEditBox->sControl);
      D2Win::Src::D2WinEditBox::SetMaxLength(gpChatDlgInputEditBox, 200);
      ComCallback::ClearChannelUserList();
      D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListPrevPageButton, 1);
      D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListNextPageButton, 1);
      D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListPrevLineButton, 1);
      D2Win::Src::D2WinMain::SetUnsetFlag0x08(gpLobbyForm0.pCtlLobbyUserListNextLineButton, 1);
      ppUserListBtn = gaChatUserListButtonArray;
      int nX = 0x28;
      do {
        pUserListButton = D2Win::Src::D2WinButton::D2WinButton(nX, 0x24f, 0x3c, 100, nullptr, ComCallback::HandleUserListClick, 0, 0, 4, 0, nullptr);
        *ppUserListBtn = pUserListButton;
        nX += 0x3c;
        ppUserListBtn++;
      } while (nX < 700);

      gpCtlLobbyAccountList = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x14);
      D2Win::Src::D2WinMain::SetControlActive(gpCtlLobbyAccountList, 0);
      gpCtlLobbyLadderNewsToggle = (::D2WinButton*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x1c);
      if (gbLadderNewsExpanded) {
        D2Win::Src::D2WinButton::SetImageIndex(gpCtlLobbyLadderNewsToggle, 2);
      }
    }

    ClearChatHistory();
    FreeAllForms();
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyChannelButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    OOGUtilities::gpChatFormList = 0;
    D2ControlStrc* pGameListForm = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x18);
    ghWndGameNameEditBox = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x19);
    pGameListCache = (::D2WinTextBox*)D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x1a);
    D2MCPClient::McpConnect::SetMessageCallback(StorePlayerName);
    D2MCPClient::McpConnect::SendMotd();
    RefreshGameNameDisplay();
    D2ControlStrc* pGameInfoForm = D2Win::Src::D2WinMain::FormsCreateAnyForm(OOGUtilities::gaPredefinedForms_b + 0x1b);
    if (OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Died && OOGUtilities::D2IniData_multiplayer->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Hardcore) {
      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyCreateButton->sControl, 0);
      D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyJoinButton->sControl, 0);
    }

    D2Win::Src::D2WinMain::ControlSetEscapeButton(gpLobbyForm0.pCtlLobbyGameModePanel);
    D2Sound::Src::D2SoundFast::InitSoundEffectBuffers();
    D2Sound::Src::D2SoundFast::LoadWavFile("data\\global\\sfx\\cursor\\button.wav");
    if (D2Sound::Src::D2SoundFast::GetOptionsMusic()) {
      D2Sound::Src::D2SoundFast::SetMusicEnabled(1);
    }

    gbIsChannelScreen = (uint32_t)(OOGUtilities::D2IniData_multiplayer->nScreenToShow == 4);
    D2Win::Src::D2WinMain::SetControlVisible(&gpLobbyForm0.pCtlLobbyLadderButton->sControl, (uint32_t)!gbIsChannelScreen);
    if (OOGUtilities::RestoreMCPConnection()) {
      sprintf(szRealmAndName, "%s,%s", pD2IniConfig->szCharacterRealm, pD2IniConfig->szNAME);
      dwFlags = 0;
      if (pD2IniConfig->eCTEMP_eD2PlayerStatus & PLAYERSTATUS_Expansion) {
        dwFlags = 1;
      }
      if (OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
        dwFlags |= 2;
      }

      pNetworkUnknown->pfnEnterChatAndJoinChannel(pD2IniConfig->szNAME, szRealmAndName, (char*)0x25, pD2IniConfig->szChannel, dwFlags);
    } else {
      Fog::Src::LogManager::LogFileWriteStringToFile("[D2MULTI]  Could not restore MCP connection.");
      pNetworkUnknown->pfnDisconnect();
    }

    if (pNetworkUnknown->pfnIsSocketConnected()) {
      D2MCPClient::McpConnect::SetIsMPCJoinSuccesfull(0);
      InitializeCriticalSection(&gChatDlgCritSect);
      if (!OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
        // Both callbacks return int here; the news sender takes void-returning ones and ignores the result.
        typedef void (__fastcall *fnNewsEntryCallback)(uint32_t, char *);
        typedef void (__stdcall *fnNewsDoneCallback)();
        pNetworkUnknown->pfnSendNewsInfo((fnNewsEntryCallback)DisplayTimestampedMessage, (fnNewsDoneCallback)EnqueueClearMessage);
      }

      /* Wait until game is either created or failed */ D2Win::Src::D2WinMain::MessagePump((pfnFramePump)OOGUtilities::JoinOrCreateGame);
      if (D2MCPClient::McpConnect::GetIsMPCJoinSuccesfull()) {
        D2MCPClient::McpConnect::SendCancelGameCreate();
        D2MCPClient::McpConnect::SetIsMPCJoinSuccesfull(0);
      }
      if (!OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
        pNetworkUnknown->pfnNewsShutdown();
      }

      DeleteCriticalSection(&gChatDlgCritSect);
      pNetworkUnknown->pfnSendLeaveChat();
      if (gnOpenBNetMode != 4) {
        D2MCPClient::McpConnect::FreeMCP();
      }
    } else {
      gnOpenBNetMode = 4;
    }

    D2Sound::Src::D2SoundFast::FreeSoundEffectBuffers();
    ComCallback::ClearAllChannelUsers();
    D2Win::Src::D2Comp::FreeAllCompositeUnits();
    FreeAllForms();
    FreePlayerNameList();
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpChatMessagesTextBox);
    if (BattleNetNews) {
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&BattleNetNews);
    }

    D2Win::Src::D2WinMain::FormsFreeAnyForm(&pGameListForm);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&pGameInfoForm);
    D2Win::Src::D2WinMain::FormsFreeAnyForm(&ghWndGameNameEditBox);
    D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&pGameListCache);
    if (gpCtlLobbyLadderNewsToggle) {
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlLobbyLadderNewsToggle);
    }
    if (gpChatDlgInputEditBox) {
      D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpChatDlgInputEditBox);
    }

    ppUserListBtn = gaChatUserListButtonArray;
    do {
      if (*ppUserListBtn) {
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)ppUserListBtn);
      }

      *ppUserListBtn = 0;
      ppUserListBtn++;
    } while ((intptr_t)ppUserListBtn < (intptr_t)((char*)&gaChatUserListButtonArray + sizeof(gaChatUserListButtonArray)));

    D2Win::Src::D2WinMain::FormsFreeAnyForm(&gpCtlLobbyAccountList);
    ppFormIter = &gpLobbyForm0;
    do {
      if (ppFormIter->pLobbyForm0) {
        D2Win::Src::D2WinMain::FormsFreeAnyForm(&ppFormIter->pLobbyForm0);
      }

      ppFormIter->pLobbyForm0 = 0;
      ppFormIter = (D2LobbyControlsStrc*)&ppFormIter->pLobbyForm1;
    } while ((intptr_t)ppFormIter < (intptr_t)((char*)&gpLobbyForm0 + sizeof(gpLobbyForm0)));

    if (!OOGUtilities::D2IniData_multiplayer->szChannel[0]) {
      pForm = gpCtlLobbyChat;
      do {
        if (*pForm) {
          D2Win::Src::D2WinMain::FormsFreeAnyForm(pForm);
          *pForm = 0;
        }

        pForm++;
      } while ((intptr_t)pForm <= (intptr_t)&gpCtlLobbyChat[1]);

      if (gpCtlConfirmDialog) {
        D2Win::Src::D2WinMain::FormsFreeAnyForm((D2ControlStrc**)&gpCtlConfirmDialog);
        gpCtlConfirmDialog = 0;
      }
    }

    D2Win::Src::D2WinMain::SetBackgroundDC6(nullptr);
    D2Win::Src::D2WinMain::SetCursorDC6(nullptr);
    LauncherFreeLauncherImages();
    }
    D2Lang::StrTable::strtable::StringTableFreeStringTables();
    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOGUtilities {

int32_t __fastcall AppModeMultiplayerReturnAppModeCaller(D2IniConfigStrc * pD2IniConfig) {
    D2IniData_multiplayer = pD2IniConfig;
    D2Win::D2GFX::UIInit();
    D2Win::D2GFX::SetVideoMode(1);
    ChatDlg::RunChatLobbyScreen(pD2IniConfig);
    D2Win::Src::D2WinMain::FreeInGameGFX();
    return gnOpenBNetMode;
}

} // namespace D2Multi::OOGUtilities

namespace D2Multi::ChatDlg {

// Handles the /reply command for out-of-game chat. Parses the reply target from gszOogReplyCommandBuffer,
// validates token count is exactly 2 (command + message), and formats a whisper message ("/w *target
// message") to send via the network interface. Shows error messages if no reply target exists or if command
// syntax is incorrect. The second space-separated token of the typed line, located in a scratch copy and
// mapped back into the line; 0 when the line has fewer than two tokens.
static __forceinline int OOGUTIL_FindReplyMessage(char * szText, char * szCopy, char ** ppMessage) {
    strcpy(szCopy, szText);
    char szDelimiter[2] = " ";
    char* pToken = strtok(szCopy, szDelimiter);
    int nTokenCount = 0;
    while (pToken) {
      if (++nTokenCount == 2) {
        *ppMessage = szText + (pToken - szCopy);
        return 1;
      }

      pToken = strtok(nullptr, szDelimiter);
    }

    return 0;
}

static uint32_t sHandleReplyCommand(char * szText, char * szCommand) {
    const size_t nCommandLen = strlen(szCommand);
    if (!sSomeStrCompare(szText, szCommand)) {
      if (szText[nCommandLen] == ' ' || !szText[nCommandLen]) {
        char szMessageBuffer[260];
        if (!strlen(gszOogReplyCommandBuffer)) {
          ChatDlgWideChar aOutput[0x100];
          uint16_t* wszOutputBuffer = &aOutput[0].wChar;
          sprintf(szMessageBuffer, "Nobody to reply to!");
          D2Lang::toUnicode(wszOutputBuffer, szMessageBuffer, _countof(aOutput));
          if (gpChatMessagesTextBox) {
            D2Win::Src::D2WinTextBox::SetText(gpChatMessagesTextBox, wszOutputBuffer, 1, false, 1);
          }

          return 1;
        }

        char szCommandBuffer[0x100];
        sprintf(szCommandBuffer, "%s ", szCommand);
        char szTokenBuffer[0x100];
        char* szMessage;
        if (!OOGUTIL_FindReplyMessage(szText, szTokenBuffer, &szMessage)) {
          uint16_t wszOutputBuffer[0x100];
          Fog::File::CONTAINER_InitializeBuffer(wszOutputBuffer, 2, 0x100, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
          sprintf(szMessageBuffer, "Correct usage is: %s (message)", szCommand);
          D2Lang::toUnicode(wszOutputBuffer, szMessageBuffer, _countof(wszOutputBuffer));
          if (gpChatMessagesTextBox) {
            D2Win::Src::D2WinTextBox::SetText(gpChatMessagesTextBox, wszOutputBuffer, 1, false, 1);
          }

          return 1;
        }
        if (!pNetworkUnknown->pfnIsSocketConnected()) {
          UIMenuDrawTitleOnCenterSmaller(D2Lang::StrTable::strtable::GetLocaleString(0x14e7), OOG::DrawCallbackSetModeAndClearMsgLoop);
          return 1;
        }

        sprintf(szMessageBuffer, "/w *%s %s", gszOogReplyCommandBuffer, szMessage);
        pNetworkUnknown->pfnSendChatCommand((uint8_t*)szMessageBuffer);
        return 1;
      }
    }

    return 0;
}

// OnPress handler of a ladder-board button: destroys the chat forms (FreeAllForms), opens the ladder with
// OpenLadderClassicHardcore, sets the ladder type byte g_nLadderFilterMode = 0 and gnLadderBoardSelectedRank
// = 0; returns 1.
BOOL __stdcall OnPressLadderClassicHardcore(D2ControlMsg * pControlMsg) {
    FreeAllForms();
    OpenLadderClassicHardcore();
    g_nLadderFilterMode = 0;
    gnLadderBoardSelectedRank = 0;
    return 1;
}

} // namespace D2Multi::ChatDlg

namespace D2Multi {

// OnPress of the chat-lobby CHANNEL button gpCtlLobbyChannelButton (gaPredefinedForms_b[7], string 0x14c2):
// releases the JOIN, LADDER and CREATE buttons, destroys the lobby side forms and opens the Create/Join
// Channels dialog (OpenChannelDialog); returns 1.
BOOL __stdcall ChatDlgFreeFormsAndOpenChannelDialog(D2ControlMsg * pControlMsg) {
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyJoinButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyLadderButton, 0);
    D2Win::Src::D2WinButton::SetPressed(gpLobbyForm0.pCtlLobbyCreateButton, 0);
    ChatDlg::FreeAllForms();
    OOGUtilities::OpenChannelDialog();
    return 1;
}

} // namespace D2Multi

namespace D2Multi::ChatDlg {

void __fastcall HandleChatCommands(char * szText) {
    sAppendChatToHistory(szText);
    if (sHandleReplyCommand(szText, "/r")) {
      return;
    }

    if (sHandleReplyCommand(szText, "/reply")) {
      return;
    }

    if (sHandleNotifyCommand(szText, "/d2notify")) {
      return;
    }

    if (!sSomeStrCompare(szText, "/ignorepersist")) {
      D2Common::Chat::Ignorelist::GetIgnorelist()->SavePersistentSetting(!D2Common::Chat::Ignorelist::GetIgnorelist()->GetPersistentSetting());
      if (D2Common::Chat::Ignorelist::GetIgnorelist()->GetPersistentSetting()) {
        AppendTextToTextBox(D2Lang::StrTable::strtable::GetLocaleString(0x2ba1), 3);
      } else {
        AppendTextToTextBox(D2Lang::StrTable::strtable::GetLocaleString(0x2ba2), 3);
      }
      return;
    }

    if (!sSomeStrCompare(szText, "/ignore ") || !sSomeStrCompare(szText, "/squelch ")) {
      uint16_t wszFormatBuffer[0x208];
      uint16_t wszOutputBuffer[0x208];
      uint16_t wszNameWide[0x22];
      char szName[0x11];
      Fog::File::CONTAINER_InitializeBuffer(wszFormatBuffer, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      Fog::File::CONTAINER_InitializeBuffer(wszOutputBuffer, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      Fog::File::CONTAINER_InitializeBuffer(wszNameWide, 2, 0x22, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      sParseCommandArgument(0x11, szText, szName);
      if (!Storm::Source::SSTR::SStrCmpI(&szName[1], OOGUtilities::D2IniData_multiplayer->szLastBnetAccount, 0x7fffffff)) {
        return;
      }

      D2Lang::toUnicode(wszNameWide, szName, _countof(wszNameWide));
      if (D2Common::Chat::Ignorelist::GetIgnorelist()->AddByPattern(szName)) {
        D2Lang::Unicode::UNISYS::sprintf(0x208, wszFormatBuffer, D2Lang::StrTable::strtable::GetLocaleString(0x2ba3), wszNameWide);
      } else {
        D2Lang::Unicode::UNISYS::sprintf(0x208, wszFormatBuffer, D2Lang::StrTable::strtable::GetLocaleString(0x2ba4), wszNameWide);
      }
      D2Lang::Unicode::UNISYS::toUnicode(wszOutputBuffer, wszFormatBuffer);
      AppendTextToTextBox(wszOutputBuffer, 3);
      return;
    }

    if (!sSomeStrCompare(szText, "/unignore ") || !sSomeStrCompare(szText, "/unsquelch ")) {
      uint16_t wszFormatBuffer[0x208];
      uint16_t wszOutputBuffer[0x208];
      uint16_t wszNameWide[0x22];
      char szName[0x11];
      Fog::File::CONTAINER_InitializeBuffer(wszFormatBuffer, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      Fog::File::CONTAINER_InitializeBuffer(wszOutputBuffer, 2, 0x208, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      Fog::File::CONTAINER_InitializeBuffer(wszNameWide, 2, 0x22, D2Lang::Unicode::UNISYS::StringZeroOneWCHAR);
      sParseCommandArgument(0x11, szText, szName);
      D2Lang::toUnicode(wszNameWide, szName, _countof(wszNameWide));
      if (D2Common::Chat::Ignorelist::GetIgnorelist()->RemoveByPattern(szName)) {
        D2Lang::Unicode::UNISYS::sprintf(0x208, wszFormatBuffer, D2Lang::StrTable::strtable::GetLocaleString(0x2ba5), wszNameWide);
      } else {
        D2Lang::Unicode::UNISYS::sprintf(0x208, wszFormatBuffer, D2Lang::StrTable::strtable::GetLocaleString(0x2ba6), wszNameWide);
      }
      D2Lang::Unicode::UNISYS::toUnicode(wszOutputBuffer, wszFormatBuffer);
      AppendTextToTextBox(wszOutputBuffer, 3);
      return;
    }

    if (!sSomeStrCompare(szText, "/filtermsg ")) {
      char szFilter[0x104];
      sParseCommandArgument(0x104, szText, szFilter);
      if (D2Common::Chat::Ignorelist::GetIgnorelist()->AddByAccountName(szFilter)) {
        AppendTextToTextBox(D2Lang::StrTable::strtable::GetLocaleString(0x2ba7), 3);
      } else {
        AppendTextToTextBox(D2Lang::StrTable::strtable::GetLocaleString(0x2ba8), 3);
      }
      return;
    }

    if (!sSomeStrCompare(szText, "/unfiltermsg ")) {
      char szFilter[0x104];
      sParseCommandArgument(0x104, szText, szFilter);
      if (D2Common::Chat::Ignorelist::GetIgnorelist()->RemoveByAccountName(szFilter)) {
        AppendTextToTextBox(D2Lang::StrTable::strtable::GetLocaleString(0x2ba9), 3);
      } else {
        AppendTextToTextBox(D2Lang::StrTable::strtable::GetLocaleString(0x2baa), 3);
      }
      return;
    }

    if (!sSomeStrCompare(szText, "/homechannel ") || !sSomeStrCompare(szText, "/defaultchannel ") || !sSomeStrCompare(szText, "/home ")) {
      char szChannelName[0x20];
      sParseCommandArgument(0x20, szText, szChannelName);
      Storm::Source::SReg::SRegSaveString("Diablo II", "Default Channel", 0, szChannelName);
      return;
    }

    if (!sSomeStrCompare(szText, "/home")) {
      char szChannelName[0x20];
      if (Storm::Source::SReg::SRegLoadString("Diablo II", "Default Channel", 0, szChannelName, sizeof(szChannelName))) {
        OOGUtilities::JoinChannelAndFreeForms(szChannelName);
      }
      return;
    }

    if (!pNetworkUnknown->pfnIsSocketConnected()) {
      UIMenuDrawTitleOnCenterSmaller(D2Lang::StrTable::strtable::GetLocaleString(0x14e7), OOG::DrawCallbackSetModeAndClearMsgLoop);
      return;
    }

    pNetworkUnknown->pfnSendChatCommand((uint8_t*)szText);
}

} // namespace D2Multi::ChatDlg

namespace D2Multi::OOGUtilities {

int __stdcall ChatSendOutOfGameMessage() {
    uint16_t* wszTitle;
    if (gszOogChatInputBuffer[0] == '/') {
      ChatDlg::HandleChatCommands(gszOogChatInputBuffer);
    } else {
      BOOL bConnected;
      bConnected = pNetworkUnknown->pfnIsSocketConnected();
      if (!bConnected) {
        wszTitle = D2Lang::StrTable::strtable::GetLocaleString(0x14e7);
        ChatDlg::UIMenuDrawTitleOnCenterSmaller(wszTitle, OOG::DrawCallbackSetModeAndClearMsgLoop);
        return 1;
      }

      pNetworkUnknown->pfnSendChatCommand((uint8_t*)gszOogChatInputBuffer);
      ComCallback::BroadcastChatMessage(gszOogChatInputBuffer);
    }

    D2Win::Src::D2WinEditBox::SetTextWide(gpChatDlgInputEditBox, nullptr);
    int32_t nVisibleLines = D2Win::Src::D2WinTextBox::GetVisibleLineCount(gpChatMessagesTextBox);
    int32_t nTotalLines = D2Win::Src::D2WinTextBox::GetLineCount(gpChatMessagesTextBox);
    if (nTotalLines > nVisibleLines) {
      D2Win::Src::D2WinTextBox::ScrollToLine(gpChatMessagesTextBox, nTotalLines - nVisibleLines);
    }

    return 1;
}

// OnPress of the OK button (form 0x27, record, string 0x13ee) of the chat password/CD-key warning popup that
// SendChatMessage opens: calls ChatSendOutOfGameMessage (the caller already emptied gszOogChatInputBuffer)
// and closes the popup (FormsFreeListEx); returns 1.
BOOL __stdcall OnPressChatWarningOk(D2ControlMsg * pControlMsg) {
    ChatSendOutOfGameMessage();
    ChatDlg::FormsFreeListEx();
    return 1;
}

} // namespace D2Multi::OOGUtilities

namespace D2Multi::ChatDlg {

int __fastcall SendChatMessage(char * szText, int32_t bUseChannelPrefix) {
    BOOL bIsCommand = *szText == '/';
    Storm::Source::SMem::SMemZero(OOGUtilities::gszOogChatInputBuffer, sizeof(OOGUtilities::gszOogChatInputBuffer));
    if (bUseChannelPrefix && !bIsCommand && gpCurrentChatRoomContext) {
      sprintf(OOGUtilities::gszOogChatInputBuffer, "/whisper *%s %s", OOGUtilities::GetAccountName(gpCurrentChatRoomContext->szUsername), szText);
    } else {
      strcpy(OOGUtilities::gszOogChatInputBuffer, szText);
    }

    if (sFindSubstringMatch(szText, *(int32_t*)OOGUtilities::D2IniData_multiplayer->abPasswordHashAndLength, *(int32_t*)(OOGUtilities::D2IniData_multiplayer->abPasswordHashAndLength + 4))) {
      UIMenuDrawTitleAndSubtitleOnCenterScreen(D2Lang::StrTable::strtable::GetLocaleString(0x2b37), D2Lang::StrTable::strtable::GetLocaleString(0x2b38));
      OOGUtilities::gszOogChatInputBuffer[0] = '\0';
      return 0;
    }

    if (DetectCDKeyInString(szText)) {
      UIMenuDrawTitleAndSubtitleOnCenterScreen(D2Lang::StrTable::strtable::GetLocaleString(0x2b7a), D2Lang::StrTable::strtable::GetLocaleString(0x2b7b));
      OOGUtilities::gszOogChatInputBuffer[0] = '\0';
      return 0;
    }

    return OOGUtilities::ChatSendOutOfGameMessage();
}

void StaticInitChatMultiplayerUIActive() {

    Storm::Source::SSTR::SStrHash("Header", 0, 0);
}

void StaticInitGbChatLobbyInitialize() {

    Storm::Source::SSTR::SStrHash("Game Time", 0, 0);
}

} // namespace D2Multi::ChatDlg