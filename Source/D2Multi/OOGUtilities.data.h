#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ControlStrc;
struct D2GameListEntryStrc;
struct D2WinButton;
struct D2WinEditBox;
struct D2WinTextBox;

namespace D2Multi::OOGUtilities {
extern D2GameListEntryStrc gbLanGameListEntryNamePadding2[1000];
extern D2GameListEntryStrc gbLanGameListEntryNamePadding[1000];
extern char gszOOGRequestedGameName[256];
extern uint16_t gwLastGameInfoRequestId;
extern ::D2WinTextBox * gpOOGGameListTextBox;
extern ::D2WinTextBox * gpOogGameListDetailsPanelControl;
extern D2ControlStrc * gpOOGJoinGameButton;
extern D2ControlStrc * gpCtlGameListStatus;
extern D2ControlStrc * gpOOGLobbyControl2;
extern ::D2WinEditBox * gpOogGamePasswordEditControl;
extern ::D2WinEditBox * gpCtlGameListTop;
extern ::D2WinTextBox * gpCtlJoinGameLabel;
extern ::D2WinTextBox * pUIGameUsername;
extern ::D2WinTextBox * pUIGamePassword;
extern ::D2WinTextBox * pUIGamePlayers;
extern D2ControlStrc * gpCtlCreateGameDlgBackground;
extern ::D2WinTextBox * gpCtlCreateGameDlgTitle;
extern ::D2WinTextBox * gpCtlGameNameLabelOrQueueStatus;
extern ::D2WinTextBox * gpCtlCreateGamePasswordLabel;
extern ::D2WinTextBox * gUIGameListServerMessageText;
extern ::D2WinTextBox * gUIGameListMaxPlayersLabel;
extern ::D2WinTextBox * gUIGameListLevelRestrictionLabel;
extern ::D2WinTextBox * gUIGameListLevelRestrictionLevelsLabel;
extern D2ControlStrc * gUIGameListMaxPlayersInactiveImage;
extern D2ControlStrc * gUIGameListMaxPlayersInactiveArrowButton;
extern D2ControlStrc * gUIGameListMaxPlayersUpButton;
extern ::D2WinButton * gUIGameListMaxPlayersDownButton;
extern D2ControlStrc * gUIGameListLevelRestrictionUpButton;
extern ::D2WinButton * gUIGameListLevelRestrictionDownButton;
extern D2ControlStrc * gUIGameListLevelRestrictionInactiveArrowButton;
extern D2ControlStrc * gUIGameListCreateButton;
extern ::D2WinEditBox * gpOogGameNameEditControl;
extern ::D2WinEditBox * gUIGameListGameNameEditBox;
extern ::D2WinEditBox * gUIGameListGamePasswordEditBox;
extern ::D2WinEditBox * gUIGameListMaxPlayersEditBox;
// Edit box control handle for level restriction field in Create Game dialog (TCP/IP mode only). Populated in
// OpenCreateGameDialog, read by MCPPrepareGameCreatePacket.
extern ::D2WinEditBox * gUILevelRestrictionEditBox;
extern ::D2WinButton * gUIGameListLevelRestrictionCheckbox;
extern D2ControlStrc * gUIGameListLevelRestrictionInactiveImage;
extern D2ControlStrc * gpCtlCreateGameDlgCancelButton;
extern ::D2WinButton * gUIGameListDifficultyNormalButton;
extern ::D2WinButton * gUIGameListDifficultyNightmareButton;
extern ::D2WinButton * gUIGameListDifficultyHellButton;
extern ::D2WinTextBox * gUIGameListStatusLabel;
extern ::D2WinTextBox * gUIGameListPlayerListText;
extern ::D2WinTextBox * gUIGameListActLabel;
extern D2ControlStrc * gpProfileViewBackground;
extern ::D2WinTextBox * gpProfileViewAccountName;
extern ::D2WinTextBox * gpProfileViewSex;
extern ::D2WinTextBox * gpProfileViewLocation;
extern ::D2WinTextBox * gpProfileViewDescription;
extern D2ControlStrc * gpProfileEditBackground;
extern ::D2WinTextBox * gpProfileEditAccountName;
extern ::D2WinEditBox * gpProfileEditSex;
extern ::D2WinEditBox * gpProfileEditLocation;
extern ::D2WinEditBox * gpProfileEditDescription;
extern D2ControlStrc * gpProfileCloseButton;
extern ::D2WinTextBox * gUIPlayerProfileCharacterNameLabel;
extern ::D2WinTextBox * gUIPlayerProfileCharacterLevelLabel;
extern ::D2WinTextBox * gUIPlayerProfileCharacterClassLabel;
extern ::D2WinTextBox * gUIPlayerProfileExperienceLabel;
extern D2ControlStrc * gpProfileOKButton;
extern D2ControlStrc * gpProfileLadderButton;
extern ::D2WinTextBox * gUIPlayerProfilePlaytimeLabel;
extern int32_t gnProfileDialogMode;
extern ::D2WinTextBox * gpChatCommandsTitle;
extern ::D2WinTextBox * gpChatCommandsTextBox;
extern D2ControlStrc * gpChatCommandsOKButton;
extern D2ControlStrc * gpChatCommandsBackground;
extern uint32_t gnGameListFilterState;
extern uint32_t gnMCPCreateGamePendingFlag;
extern int gnFilteredGameListCount;
extern int nGameListDifficultyFilter;
extern uint32_t CreateGameDifflevel;
extern char gszProfileCharacterName[16];
extern int gnProfileUserHardcoreFlag;
extern int gnProfileUserExpansionFlag;
} // namespace D2Multi::OOGUtilities
