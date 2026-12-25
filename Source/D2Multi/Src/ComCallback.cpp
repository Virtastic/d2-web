#include "Source/D2Multi/Src/ComCallback.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/Chat/Ignorelist/IgnoreList.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2Multi/Src/ChatDlg.h"
#include "Source/D2Multi/OOGUtilities.h"
#include "Source/D2Win/D2Win.h"
#include "Source/Fog/Fog.h"
#include "Source/globals/globals.h"
#include "Source/D2Multi/D2Multi.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/Help.data.h"
#include "Source/D2Multi/Src/ChatDlg.data.h"
#include "Source/D2Multi/Src/ComCallback.data.h"
#include "Source/D2Multi/OOG.h"
#include "Source/D2Win/D2WinEditBox.h"

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

#ifndef D2_FREE_AT
#define D2_FREE_AT(p, szFile, nLine) Fog::Memory::FreeClientMemory((p), (szFile), (nLine), 0)
#endif

#ifndef D2_ALLOC_AT
#define D2_ALLOC_AT(size, szFile, nLine) Fog::Memory::AllocClientMemory((size), (szFile), (nLine), 0)
#endif

#ifndef D2_NEW_AT
#define D2_NEW_AT(T, szFile, nLine) ((T*)D2_ALLOC_AT(sizeof(T), (szFile), (nLine)))
#endif

static uint8_t gaBnetCdKeyCharDecodeTable[256] = {
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0x0,
    0xff,
    0x1,
    0xff,
    0x2,
    0x3,
    0x4,
    0x5,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0x6,
    0x7,
    0x8,
    0x9,
    0xa,
    0xb,
    0xc,
    0xff,
    0xd,
    0xe,
    0xff,
    0xf,
    0x10,
    0xff,
    0x11,
    0xff,
    0x12,
    0xff,
    0x13,
    0xff,
    0x14,
    0x15,
    0x16,
    0xff,
    0x17,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0x6,
    0x7,
    0x8,
    0x9,
    0xa,
    0xb,
    0xc,
    0xff,
    0xd,
    0xe,
    0xff,
    0xf,
    0x10,
    0xff,
    0x11,
    0xff,
    0x12,
    0xff,
    0x13,
    0xff,
    0x14,
    0x15,
    0x16,
    0xff,
    0x17,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff
};
static uint32_t gnCurrentChannelContextId = -0x1;
static pfnComCallback gaComCallbackDispatch[24] = {
    &D2Multi::ComCallback::ReturnTrueCallback,
    (pfnComCallback)&D2Multi::ComCallback::AddChannelUser,
    (pfnComCallback)&D2Multi::ComCallback::OnChannelUserJoinedCallback,
    (pfnComCallback)&D2Multi::ComCallback::HandleChannelUserLeave,
    &D2Multi::ComCallback::HandleWhisperReply,
    &D2Multi::ComCallback::HandleWhisperMessage,
    (pfnComCallback)&D2Multi::ComCallback::AppendErrorMessage,
    (pfnComCallback)&D2Multi::ComCallback::HandleJoinedChannel,
    &D2Multi::ComCallback::IgnoreChatEvent,
    (pfnComCallback)&D2Multi::ComCallback::HandleChannelJoin,
    &D2Multi::ComCallback::ProcessEmoteCommand,
    &D2Multi::ComCallback::IgnoreChatEvent,
    &D2Multi::ComCallback::IgnoreChatEvent,
    (pfnComCallback)&D2Multi::ComCallback::HandleInfoRequest1,
    (pfnComCallback)&D2Multi::ComCallback::HandleGameListError,
    (pfnComCallback)&D2Multi::ComCallback::HandleInfoRequest2,
    &D2Multi::ComCallback::IgnoreChatEvent,
    &D2Multi::ComCallback::IgnoreChatEvent,
    (pfnComCallback)&D2Multi::ComCallback::AppendErrorMessage,
    (pfnComCallback)&D2Multi::ComCallback::AppendInfoMessage,
    &D2Multi::ComCallback::IgnoreChatEvent,
    (pfnComCallback)&D2Multi::ComCallback::AppendErrorMessage,
    (pfnComCallback)&D2Multi::ComCallback::AppendErrorMessage,
    &D2Multi::ComCallback::ProcessWhisperCommand
};
char gszCurrentChannelName[256] = {};
static char gszBannerAdFileName[260] = {};
static D2ChannelUserStrc * gpChannelUserListHead = 0;
static D2ChannelUserNameNodeStrc * gpChannelUserLinkedListHead = 0;
static int gnChannelUserTotalCount = 0;
static int gnChannelUserCount = 0;
static int gnChannelUserListScrollOffset = 0;
D2ChannelUserStrc * gpCurrentChatRoomContext = 0;
uint32_t gdwLastChatSendTick = 0;

namespace D2Multi::ComCallback {

static int sHandleBannerAdFile(D2BnBannerAdMsgStrc * pBannerAdData) {
    char* pszExtension;
    int nExtChar;
    char szTempFileName[260];
    char szTempPath[260];
    DWORD dwBytesWritten;
    D2Win::Src::D2WinSmack::CloseAndDeleteFile(gpLobbyForm0.pCtlLobbyLadderMode);
    DWORD dwTempPathLen = GetTempPathA(sizeof(szTempPath), szTempPath);
    if (!dwTempPathLen) {
      strcpy(szTempPath, ".");
    }

    UINT nTempFileResult = GetTempFileNameA(szTempPath, "BNetAd", 0, szTempFileName);
    if (nTempFileResult > 0) {
      HANDLE hFile;
      DeleteFileA(gszBannerAdFileName);
      hFile = Fog::Source::SFile::CreateFileAThunk(szTempFileName, 0x40000000, 0, (LPSECURITY_ATTRIBUTES)0x0, 4, 0x8000000, nullptr);
      if (hFile != (HANDLE)-1) {
        Fog::Source::SFile::WriteFileThunk(hFile, pBannerAdData->pFileData, pBannerAdData->dwFileSize, &dwBytesWritten, (LPOVERLAPPED)0x0);
        Fog::Source::SFile::Win32CloseHandle(hFile);
      }

      // A server's ad may name a file without an extension.
      pszExtension = pBannerAdData->szFileName ? strrchr(pBannerAdData->szFileName, '.') : nullptr;
      if (!pszExtension) {
        return 1;
      }
      pszExtension++;
      nExtChar = tolower(*pszExtension);
      D2Win::Src::D2WinSmack::LoadAndDecodeSmacker(gpLobbyForm0.pCtlLobbyLadderMode, szTempFileName, nExtChar);
      strcpy(gszBannerAdFileName, szTempFileName);
    }

    ghBannerAdProcess = pBannerAdData->dwBannerId;
    D2_FREE_AT(pBannerAdData->szFileName, ".\\Src\\ComCallback.cpp", 0x386);
    D2_FREE_AT(pBannerAdData->pAllocation, ".\\Src\\ComCallback.cpp", 0x387);
    return 1;
}

// Returns gszCurrentChannelName, the name of the chat channel last joined (copied there by the "You have
// joined channel: %s" handler COMCALLBACK_HandleChannelError).
char * __stdcall GetCurrentChannelName() {
    return gszCurrentChannelName;
}

BOOL __fastcall ReturnTrueCallback(uint32_t dwUserFlags, uint32_t dwPing, char * szText1, char * szText2) {
    return 1;
}

static char gbChannelUserCountFormatPadding[50] = {};

// Keeps the text of a banner message (type 2).
static inline BOOL StoreBannerText(char * szText) {
    Storm::Source::SSTR::SStrCopy(gbChannelUserCountFormatPadding, szText, sizeof(gbChannelUserCountFormatPadding));
    return 1;
}

// Whether the portrait for a character class is male: the dead-hardcore ghost is 8 for a male and 9 for a
// female class (Amazon, Sorceress, Assassin, and the female ghost portrait itself).
static BOOL IsMaleClass(int nClass) {
    switch (nClass) {
      case CLASS_AMAZON:
      case CLASS_SORCERESS:
      case CLASS_ASSASSIN:
      case 9:
        return 0;
    }

    return 1;
}

// Parses BNet channel user data blob into D2ChannelUserStrc. Reads product tag (D2DV/D2XP/STAR/etc.) from
// pbRawData, extracts char class, experience, quest flags, merc data. Returns nCharClassId for the character
// portrait.
static uint8_t sCreateChannelUser(uint8_t * pbRawData, uint32_t nStatusFlags, D2ChannelUserStrc * pUser) {
    uint8_t byPortraitId = 7;
    BOOL bIsCharacter = FALSE;
    int nLength = (int)strlen((char*)pbRawData);
    pUser->nFlags = 0;
    if (nStatusFlags & 2) {
      byPortraitId = 0x13;
    } else {
      if (nStatusFlags & 8) {
        byPortraitId = 0x14;
        goto reset_char_data;
      }
      if (nStatusFlags & 1) {
        byPortraitId = 0x12;
        goto reset_char_data;
      }
      if (nStatusFlags & 4) {
        byPortraitId = 0x17;
        goto reset_char_data;
      }
      if (nStatusFlags & 0x101000) {
        byPortraitId = 0x15;
        goto reset_char_data;
      }
      if (nLength < 4) {
        byPortraitId = 7;
        goto reset_char_data;
      }

      bIsCharacter = TRUE;
    }

    if (nLength >= 4) {
      uint32_t dwProductTag = *(uint32_t*)pbRawData;
      nLength -= 4;
      pbRawData += sizeof(uint32_t);
      pUser->nSortRank = dwProductTag;
      switch (dwProductTag) {
        case 0x44324456: // 'D2DV'
        case 0x44325850: // 'D2XP'
        case 0x44325354: // 'D2ST'
        {
          if (!*pbRawData) {
            if (byPortraitId == 7) {
              byPortraitId = 0x18;
            }

            pUser->nSortRank = 0x554e4b4e; // 'UNKN'
            // A name of 48 or 49 letters runs into the character bytes.
            Storm::Source::SSTR::SStrCopy(pUser->szFormattedName, pUser->szUsername, sizeof(pUser->szFormattedName));
            break;
          }
          if (nLength <= 0) {
            Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x579);
            exit(-1);
          }

          // The original game copies both names up to a ',' that need not be there and
          // then reads 33 bytes it has not counted: realm name, ',', character name, ',', and
          // at least the 32 bytes below (the last may be the string's end), or no character.
          uint8_t* pbRealmEnd = (uint8_t*)memchr(pbRawData, ',', nLength);
          uint8_t* pbNameEnd = pbRealmEnd ? (uint8_t*)memchr(pbRealmEnd + 1, ',', pbRawData + nLength - (pbRealmEnd + 1)) : nullptr;
          if (!pbNameEnd || pbRealmEnd - pbRawData >= 0x20 || pbNameEnd - (pbRealmEnd + 1) >= 0x10 ||
              pbRawData + nLength - (pbNameEnd + 1) < 32 || pbNameEnd[1 + 2 + 11] > CLASS_ASSASSIN + 1 ||
              !pbNameEnd[1 + 2 + 11]) {
            goto unknown_product;
          }

          char* pszDst = pUser->szFormattedName + 0x10;
          while (*pbRawData != ',') {
            *pszDst++ = *pbRawData++;
          }

          pbRawData++;
          *pszDst = '\0';
          pszDst = pUser->szFormattedName;
          while (*pbRawData != ',') {
            *pszDst++ = *pbRawData++;
          }

          pbRawData++;
          *pszDst = '\0';
          Fog::Save::ReadEncodedInt14Bit(pbRawData);
          pbRawData += sizeof(uint16_t);
          int i;
          for (i = 0; i < 11; i++) {
            pUser->pbCharData[i] = *pbRawData++;
          }
          for (; i < (int)_countof(pUser->pbCharData); i++) {
            pUser->pbCharData[i] = 0xff;
          }
          if (!pUser->pbCharData[0]) {
            goto unknown_product;
          }

          pUser->nCharClassId = *pbRawData - 1;
          pbRawData++;
          for (i = 0; i < 11; i++) {
            pUser->szCharItems[i] = *pbRawData++;
          }
          for (; i < 16; i++) {
            ((uint8_t*)pUser->szCharItems)[i] = 0xff;
          }

          *(uint16_t*)(pUser->abCharLevel + 1) = *pbRawData++;
          pUser->nFlags = Fog::Save::ReadEncodedInt14Bit(pbRawData);
          pbRawData += sizeof(uint16_t);
          uint32_t dwFlags = pUser->nFlags;
          int nExpansion = dwFlags >> 5 & 1;
          int nHardcore = dwFlags >> 2 & 1;
          int nDead = dwFlags >> 3 & 1;
          int nLadder = dwFlags >> 6 & 1;
          pUser->nExpansionFlag = nExpansion;
          pUser->nHardcoreFlag = nHardcore;
          pUser->nDeadFlag = nDead;
          pUser->nLadderFlag = nLadder;
          if (bIsCharacter) {
            if (nHardcore && nDead) {
              byPortraitId = IsMaleClass(pUser->nCharClassId) ? 8 : 9;
            } else {
              byPortraitId = pUser->nCharClassId;
            }
          }

          *(short int*)&pUser->nCharLevel = (short int)Fog::Save::ReadEncodedInt14Bit(pbRawData);
          pbRawData += sizeof(uint16_t);
          *(uint8_t*)&pUser->bIsLadder = *pbRawData++;
          *(uint8_t*)&pUser->bIsLadder = *(uint8_t*)&pUser->bIsLadder == 0xff ? 0 : *(uint8_t*)&pUser->bIsLadder;
          pUser->abCharProgress[0] = *pbRawData++;
          pUser->abCharProgress[0] = pUser->abCharProgress[0] == 0xff ? 0 : pUser->abCharProgress[0];
          pUser->abCharProgress[1] = *pbRawData;
          pUser->abCharProgress[1] = pUser->abCharProgress[1] == 0xff ? 0 : pUser->abCharProgress[1];
          if (bIsCharacter) {
            return byPortraitId;
          }
          break;
        }
        case 0x43484154: // 'CHAT'
          if (bIsCharacter) {
            byPortraitId = 0x16;
          }
          break;
        case 0x4452544c: // 'DRTL'
        case 0x44534852: // 'DSHR'
        case 0x44545354: // 'DTST'
          if (bIsCharacter) {
            byPortraitId = 10;
          }
          break;
        case 0x53544152: // 'STAR'
        case 0x53534852: // 'SSHR'
        case 0x4a535452: // 'JSTR'
          if (bIsCharacter) {
            byPortraitId = 0xd;
          }
          break;
        case 0x53455850: // 'SEXP'
          if (bIsCharacter) {
            byPortraitId = 0xe;
          }
          break;
        case 0x5732424e: // 'W2BN'
          if (bIsCharacter) {
            byPortraitId = 0xf;
          }
          break;
        default:
        unknown_product:
          if (bIsCharacter) {
            pUser->nSortRank = 0x554e4b4e; // 'UNKN'
            byPortraitId = 7;
            Storm::Source::SSTR::SStrCopy(pUser->szFormattedName, pUser->szUsername, sizeof(pUser->szFormattedName));
          }
          break;
        case 0x57415233: // 'WAR3'
        case 0x57335850: // 'W3XP'
          if (bIsCharacter) {
            byPortraitId = 0x10;
          }
          break;
      }
    }

reset_char_data:
    for (int i = 0; i < (int)_countof(pUser->pbCharData); i++) {
      if (i == 1) {
        pUser->pbCharData[i] = 1;
      } else {
        pUser->pbCharData[i] = 0;
      }

      ((uint8_t*)pUser->szCharItems)[i] = 0xff;
    }

    return byPortraitId;
}

// Formats D2ChannelUserStrc data for display: splits clan*charname, converts to wide strings, extracts realm
// name, calls SetUnitDisplayStrings with portrait/name/realm/clan strings.
static void sFormatChannelUserData(D2ChannelUserStrc * pChannelUser) {
    char* pCharName;
    int nProductTag;
    uint16_t wszRealmName[52];
    uint16_t wszCharName[50];
    uint16_t wszDisplayName[52];
    uint16_t wszClanTag[32];
    uint16_t wszClanNameW[17];
    for (int i = 0; i < 51; i++) {
      wszDisplayName[i] = 0;
    }
    for (int i = 0; i < (int)_countof(wszClanNameW); i++) {
      wszClanNameW[i] = 0;
    }

    for (int i = 0; i < 51; i++) {
      wszRealmName[i] = 0;
    }
    char* pszUsername = pChannelUser->szUsername;
    for (int i = 0; i < (int)_countof(wszClanTag); i++) {
      wszClanTag[i] = 0;
    }

    if (pChannelUser->szUsername[0] == '*') {
      D2Lang::Unicode::UNISYS::win2Unicode(wszDisplayName, pszUsername, 0x32);
      wszClanNameW[0] = 0;
    } else {
      char* pszClanSep;
      char szClanName[50] = "";
      for (nProductTag = 0; nProductTag < (int)_countof(wszCharName); nProductTag++) {
        wszCharName[nProductTag] = L'\0';
      }

      if (*pszUsername == '*') {
        Storm::Source::SSTR::SStrCopy(szClanName, pszUsername, 0x7fffffff);
      } else if ((pszClanSep = Storm::Source::SSTR::SStrChr(pszUsername, '*')) != nullptr) {
        memcpy(szClanName, pszUsername, (intptr_t)pszClanSep - (intptr_t)pszUsername);
        szClanName[(intptr_t)pszClanSep - (intptr_t)pszUsername] = '\0';
      } else {
        Storm::Source::SSTR::SStrCopy(szClanName, pszUsername, 0x7fffffff);
      }

      pCharName = Storm::Source::SSTR::SStrChr(pszUsername, '*');
      if (!pCharName || !*++pCharName) {
        pCharName = pszUsername;
      }

      D2Lang::Unicode::UNISYS::win2Unicode(wszCharName, pCharName, _countof(wszCharName));
      D2Lang::Unicode::UNISYS::win2Unicode(wszDisplayName, "*", 0x32);
      D2Lang::Unicode::UNISYS::AppendWideStringN((uint16_t*)wszDisplayName, (uint16_t*)wszCharName, 0x32);
      D2Lang::Unicode::UNISYS::win2Unicode(wszClanNameW, szClanName, _countof(wszClanNameW) - 1);
    }

    D2Lang::Unicode::UNISYS::win2Unicode(wszRealmName, (char*)(pChannelUser->abCharProgress + 2), 0x32);
    D2Lang::Unicode::UNISYS::win2Unicode(wszClanTag, pChannelUser->szFormattedName + 0x10, _countof(wszClanTag));
    nProductTag = pChannelUser->nSortRank;
    uint16_t wCharLevel = 0;
    if (nProductTag == 0x44324456 || nProductTag == 0x44325354 || nProductTag == 0x44325850) {
      wCharLevel = *(uint16_t*)(pChannelUser->abCharLevel + 1);
    }

    D2Win::Src::D2Comp::SetUnitDisplayStrings(pChannelUser->pComposite, wszDisplayName, wszClanNameW, wszRealmName, wszClanTag, (uint32_t)wCharLevel, nProductTag);
}

// The account part of a Battle.net user name "Character*Account": the text after the '*', or the whole name when it has none.
static inline char* COMCALLBACK_GetAccountName(char* szUserName) {
    char* szAccountName = strchr(szUserName, '*');
    if (!szAccountName) {
      szAccountName = szUserName;
    } else {
      szAccountName++;
    }

    return szAccountName;
}

// Compares the account parts of two Battle.net user names, as strcmp does.
static inline int CompareAccountNames(char * szUserName, char * szOtherUserName) {
    char* szAccountName = COMCALLBACK_GetAccountName(szUserName); // the copy strips the first name before the second
    return strcmp(szAccountName, COMCALLBACK_GetAccountName(szOtherUserName));
}

// Adds or updates a channel user in gpChannelUserLinkedListHead sorted list. Allocates 0x48-byte node, copies
// username and raw BNet data. Updates existing entry if username matches.
void __fastcall AddOrUpdateChannelUser(char * szUsername, uint8_t * pbRawData) {
    D2ChannelUserNameNodeStrc* pNode = gpChannelUserLinkedListHead;
    D2ChannelUserNameNodeStrc* pPrevNode = nullptr;
    char* pszStarPos = Storm::Source::SSTR::SStrChr(szUsername, '*');
    char* szName = pszStarPos && pszStarPos[1] ? pszStarPos + 1 : szUsername;
    while (pNode) {
      pszStarPos = Storm::Source::SSTR::SStrChr(pNode->szUsername, '*');
      if (!strcmp(pszStarPos && pszStarPos[1] ? pszStarPos + 1 : pNode->szUsername, szName)) {
        break;
      }

      pPrevNode = pNode;
      pNode = pNode->pNext;
    }

    if (pNode) {
      // Departs from the original game, here and below: a name without a character is copied whole into
      // the 18 bytes of this node.
      Storm::Source::SSTR::SStrCopy(pNode->szFormattedName, (char*)pbRawData, sizeof(pNode->szFormattedName));
      return;
    }

    if (gnChannelUserTotalCount >= 0x400) {
      D2ChannelUserNameNodeStrc* pOldestNode = gpChannelUserLinkedListHead;
      gpChannelUserLinkedListHead = pOldestNode->pNext;
      D2_FREE_AT(pOldestNode, ".\\Src\\ComCallback.cpp", 0x936);
      gnChannelUserTotalCount--;
    }

    D2ChannelUserNameNodeStrc* pNewNode = D2_NEW_AT(D2ChannelUserNameNodeStrc, ".\\Src\\ComCallback.cpp", 0x93a);
    Storm::Source::SSTR::SStrCopy(pNewNode->szUsername, szUsername, sizeof(pNewNode->szUsername));
    Storm::Source::SSTR::SStrCopy(pNewNode->szFormattedName, (char*)pbRawData, sizeof(pNewNode->szFormattedName));
    pNewNode->pNext = nullptr;
    if (pPrevNode) {
      pPrevNode->pNext = pNewNode;
    } else {
      gpChannelUserLinkedListHead = pNewNode;
    }

    gnChannelUserTotalCount++;
}

void __fastcall FormatChatMessage(char * szText1, char * szText2, char * szFormattedOutput) {
    *szFormattedOutput = '\0';
    *szText2 = '\0';
    // The original game copies without a bound: every caller gives 256 bytes for each
    // output.
    constexpr uint32_t kOutput = 256;
    if (*szText1 == '*') {
      Storm::Source::SSTR::SStrCopy(szFormattedOutput, szText1, kOutput);
      return;
    }

    char* pszAtPos = Storm::Source::SSTR::SStrChr(szText1, '@');
    char* pszStarPos = Storm::Source::SSTR::SStrChr(szText1, '*');
    if (pszAtPos && pszStarPos && pszAtPos < pszStarPos) {
      Storm::Source::SSTR::SStrCopy(szFormattedOutput, szText1, kOutput);
      if (char* pszCut = Storm::Source::SSTR::SStrChr(szFormattedOutput, '*')) {
        *pszCut = '\0';
      }
      return;
    }

    D2ChannelUserNameNodeStrc* pNameNode;
    for (pNameNode = gpChannelUserLinkedListHead; pNameNode; pNameNode = pNameNode->pNext) {
      if (!_stricmp(pNameNode->szUsername, szText1)) {
        break;
      }
    }

    if (pNameNode) {
      D2ChannelUserStrc* pUserListNode;
      for (pUserListNode = gpChannelUserListHead; pUserListNode; pUserListNode = pUserListNode->pNext) {
        if (!_stricmp(pUserListNode->szUsername, szText1)) {
          break;
        }
      }

      if (pUserListNode) {
        uint32_t dwFlags = D2Win::Src::D2Comp::GetFlags(pUserListNode->pComposite);
        if (Fog::BitBuffer::gadwBitMasks[6] & dwFlags || Fog::BitBuffer::gadwBitMasks[7] & dwFlags) {
          Storm::Source::SSTR::SStrCopy(szText2, D2Win::Src::D2Comp::GetTitlePrefix((uint32_t)pUserListNode->nCharClassId, (dwFlags >> 5 & 1) * 3 + (dwFlags >> 7 & 1) * 2 + (dwFlags >> 6 & 1), dwFlags >> 0xc & 1), kOutput);
        }
      }

      Storm::Source::SSTR::SStrCopy(szFormattedOutput, pNameNode->szFormattedName, kOutput);
    }

    char* pszNameEnd;
    if (*szText1 != '*' && (pszNameEnd = Storm::Source::SSTR::SStrChr(szText1, '*')) != nullptr) {
      const intptr_t nLength = min(pszNameEnd - szText1, (intptr_t)kOutput - 1);
      memcpy(szFormattedOutput, szText1, nLength);
      szFormattedOutput[nLength] = '\0';
      return;
    }

    Storm::Source::SSTR::SStrCopy(szFormattedOutput, szText1, kOutput);
}

BOOL __fastcall HandleGameListError(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szChannelName) {
    pNetworkUnknown->pfnSendJoinChannel(szChannelName, 1, 0);
    ChatDlg::ResetButtonsAndForms();
    return 1;
}

BOOL __fastcall IgnoreChatEvent(uint32_t dwUserFlags, uint32_t dwPing, char * szText1, char * szText2) {
    return 0;
}

static int32_t sCheckUserListFlags(uint32_t * pnEventData) {
    uint32_t nEventId = pnEventData[0];
    uint32_t dwUserFlags = pnEventData[1];
    uint32_t dwPing = pnEventData[2];
    char* szText1 = (char*)(pnEventData + 6);
    char* szText2 = szText1 + strlen(szText1) + 1;
    // The sender or user of an event is copied into buffers of 50 bytes
    // and more, so it is cut to what the channel list holds.
    constexpr size_t kUserName = sizeof(D2ChannelUserStrc::szUsername);
    if (strlen(szText1) >= kUserName) {
      szText1[kUserName - 1] = '\0';
    }
    if (nEventId < 0x18 && gaComCallbackDispatch[nEventId]) {
      BOOL nHandlerResult = gaComCallbackDispatch[nEventId](dwUserFlags, dwPing, szText1, szText2);
      if (nHandlerResult) {
        return nHandlerResult;
      }
    }

    return 1;
}

void __stdcall ClearChannelUserList() {
    uint32_t dwCompFlags;
    uint16_t* wszString;
    wszString = D2Win::Src::D2WinEditBox::FormsTextInputGetValue(&gpChatDlgInputEditBox->sControl);
    BOOL bVisible;
    bVisible = 0;
    if (wszString) {
      int32_t nLen;
      nLen = D2Lang::Unicode::UNISYS::strlen(wszString);
      if (nLen) {
        bVisible = 1;
      }
    }

    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pLobbyForm5, bVisible);
    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pLobbyForm0, bVisible);
    if (!gpCurrentChatRoomContext || !bVisible) {
      bVisible = 0;
    } else {
      bVisible = 1;
    }

    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pLobbyForm1, bVisible);
    uint32_t dwFlags;
    dwFlags = 0;
    if (gpCurrentChatRoomContext) {
      if (gpCurrentChatRoomContext->pComposite) {
        dwCompFlags = D2Win::Src::D2Comp::GetFlags(gpCurrentChatRoomContext->pComposite);
        dwFlags = Fog::BitBuffer::gadwBitMasks[9] & dwCompFlags;
      }
      if (gpCurrentChatRoomContext && !dwFlags) {
        bVisible = 1;
        goto set_squelch_buttons;
      }
    }

    bVisible = 0;
    set_squelch_buttons:
    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pLobbyForm3, bVisible);
    if (gpCurrentChatRoomContext && dwFlags) {
      D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pLobbyForm4, 1);
      return;
    }

    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pLobbyForm4, 0);
}

void __fastcall FormatWhisperFrom(uint16_t * wszText, int szSenderName) {
    int i;
    uint16_t wszBuffer[512];
    char szFormatted[4];
    uint16_t wszConverted[4];
    for (i = 0; i < (int)_countof(wszBuffer); i++) {
      wszBuffer[i] = L'\0';
    }

    wszConverted[0] = L'\0';
    wszConverted[1] = 0;
    wszConverted[2] = 0;
    uint16_t* pStr = D2Lang::StrTable::strtable::GetLocaleString(0xf9a);
    D2Lang::Unicode::UNISYS::strcpy(wszBuffer, pStr);
    wsprintfA(szFormatted, "%d", szSenderName);
    D2Lang::toUnicode(wszConverted, szFormatted, 2);
    D2Lang::Unicode::UNISYS::toUnicode(wszBuffer, wszConverted);
    if (*wszText == L'\0') {
      D2Lang::Unicode::UNISYS::strcpy(wszText, wszBuffer);
      return;
    }

    int32_t nTextLen = D2Lang::Unicode::UNISYS::strlen(wszText);
    if (nTextLen >= 500) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb7d);
      exit(-1);
    }

    D2Lang::Unicode::UNISYS::toUnicode(wszText, wszBuffer);
}

void __fastcall FormatWhisperTo(uint16_t * wszText, int szTargetName) {
    int i;
    uint16_t wszBuffer[512];
    char szFormatted[4];
    uint16_t wszConverted[4];
    for (i = 0; i < (int)_countof(wszBuffer); i++) {
      wszBuffer[i] = L'\0';
    }

    wszConverted[0] = L'\0';
    wszConverted[1] = 0;
    wszConverted[2] = 0;
    uint16_t* pStr = D2Lang::StrTable::strtable::GetLocaleString(0xf9a);
    D2Lang::Unicode::UNISYS::strcpy(wszBuffer, pStr);
    wsprintfA(szFormatted, "%d", szTargetName);
    D2Lang::toUnicode(wszConverted, szFormatted, 2);
    D2Lang::Unicode::UNISYS::toUnicode(wszBuffer, wszConverted);
    if (*wszText == L'\0') {
      D2Lang::Unicode::UNISYS::strcpy(wszText, wszBuffer);
      return;
    }

    {
      int32_t nTextLen;
      nTextLen = D2Lang::Unicode::UNISYS::strlen(wszText);
      if (nTextLen >= 500) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0xb9b);
        exit(-1);
      }

      D2Lang::Unicode::UNISYS::toUnicode(wszBuffer, wszText);
    }
    D2Lang::Unicode::UNISYS::strcpy(wszText, wszBuffer);
}

BOOL __stdcall CheckGameJoinability() {
    D2BnBannerAdMsgStrc msgBuffer[12];
    int nMsgType;
    int nResult = pNetworkUnknown->pfnDequeueMessage(&nMsgType, msgBuffer);
    if (!nResult) {
      return 0;
    }

    switch (nMsgType) {
      case 0:
        {
          sCheckUserListFlags(&msgBuffer[0].dwBannerId);
          break;
        }
      case 2:
        {
          return StoreBannerText((char*)msgBuffer);
        }
      case 3:
        {
          sHandleBannerAdFile(msgBuffer);
          return 1;
        }
    }

    return 1;
}

BOOL __stdcall ChatDlgOpenChatCommandsDialogRestoreFocus2(D2ControlMsg * pControlMsg) {
    OOGUtilities::UIMenuDialogWindowChatCommands();
    ChatDlg::LauncherRestoreFocusToControl();
    return 1;
}

static int __fastcall PrintChannelText(char * szText, int32_t nColor) {
    int i;
    uint16_t wszText[576];
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szText, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, nColor);
    return 1;
}

static void __stdcall sAppendChatWithUser(char * szUsername, char * szMessage, int dwToTarget, int32_t nColor) {
    int i;
    uint16_t wszMessage[576];
    uint16_t wszMain[576];
    for (i = 0; i < (int)_countof(wszMain); i++) {
      wszMain[i] = L'\0';
    }

    for (i = 0; i < (int)_countof(wszMessage); i++) {
      wszMessage[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::win2Unicode(wszMain, szUsername, _countof(wszMain));
    D2Lang::Unicode::UNISYS::win2Unicode(wszMessage, szMessage, _countof(wszMessage));
    OOGUtilities::AppendChatText(wszMain);
    OOGUtilities::AppendChatText(wszMessage);
    FormatWhisperTo(wszMain, dwToTarget);
    FormatWhisperFrom(wszMain, nColor);
    D2Lang::Unicode::UNISYS::toUnicode(wszMain, wszMessage);
    ChatDlg::AppendTextToTextBoxForComCallback(wszMain, nColor);
}

#define COMCALLBACK_COMPILER_BARRIER() __asm__ __volatile__("" ::: "memory")

// Sets or clears bit nBit of dwState by bCondition, through the shared bit tables.
#define COMCALLBACK_SET_STATE_BIT(dwState, nBit, bCondition) if (bCondition) dwState |= Fog::BitBuffer::gadwBitMasks[nBit]; else dwState &= Fog::BitBuffer::gadwInvBitMasks[nBit]

// The sort rank of a channel user's status: away 4, operator 3, do-not-disturb 2, squelched 1.
static inline int COMCALLBACK_GetStatusRank(const uint32_t* pStatusFlags) {
    const uint32_t dwFlags = *pStatusFlags;
    if (dwFlags & 2) {
      return 4;
    }
    if (dwFlags & 8) {
      return 3;
    }
    if (dwFlags & 1) {
      return 2;
    }
    if ((uint8_t)dwFlags & 4) {
      return 1;
    }
    return 0;
}

// The progress tier of a channel user's character: 0 to 3 by its title level, on the expansion or
// classic scale.
#define COMCALLBACK_MAY_ALIAS __attribute__((may_alias))
struct COMCALLBACK_MAY_ALIAS D2ChannelUserFlagBits {
    uint16_t nLow : 5;
    uint16_t bExpansion : 1;
    uint16_t nMid : 2;
    uint16_t nTitleLevel : 5;
};

static inline int COMCALLBACK_GetTitleTier(D2ChannelUserStrc * pUser) {
    const D2ChannelUserFlagBits* pBits = (const D2ChannelUserFlagBits*)&pUser->nFlags;
    const int nLevel = pBits->nTitleLevel;
    if (pBits->bExpansion) {
      if (nLevel >= 15) {
        return 3;
      }
      if (nLevel >= 10) {
        return 2;
      }
      return nLevel >= 5;
    }
    if (nLevel >= 12) {
      return 3;
    }
    if (nLevel >= 8) {
      return 2;
    }
    return nLevel >= 4;
}

void __stdcall UpdateChannelUserList() {
    int nIndex;
    if (gpChannelUserListHead) {
      // Insertion sort by status rank, highest first.
      D2ChannelUserStrc* pSorted = gpChannelUserListHead;
      D2ChannelUserStrc** ppNext = &gpChannelUserListHead->pNext;
      D2ChannelUserStrc* pPending = *ppNext;
      COMCALLBACK_COMPILER_BARRIER();
      *ppNext = 0;
      while (pPending) {
        nIndex = COMCALLBACK_GetStatusRank(&pPending->nStatusFlags);
        D2ChannelUserStrc* pPrev = 0;
        BOOL bInserted = 0;
        D2ChannelUserStrc* pScan = pSorted;
        while (pScan && !bInserted) {
          if (nIndex > COMCALLBACK_GetStatusRank(&pScan->nStatusFlags)) {
            D2ChannelUserStrc* pInsert = pPending;
            pPending = pInsert->pNext;
            pInsert->pNext = pScan;
            if (pPrev) {
              pPrev->pNext = pInsert;
              bInserted = 1;
            } else {
              pSorted = pInsert;
              bInserted = 1;
            }
          } else {
            pPrev = pScan;
            pScan = pScan->pNext;
          }
        }

        if (!bInserted) {
          pPrev->pNext = pPending;
          D2ChannelUserStrc* pLast = pPending;
          pPending = pLast->pNext;
          pLast->pNext = 0;
        }
      }
      gpChannelUserListHead = pSorted;
    }

    D2ChannelUserStrc* pUser = gpChannelUserListHead;
    int32_t nScreenY = 0x46;
    nIndex = 0;
    if (gpChannelUserListHead) {
      do {
        uint32_t dwState;
        uint32_t dwStatusFlags;
        if (nIndex >= gnChannelUserListScrollOffset && nIndex < gnChannelUserListScrollOffset + 0xb) {
          D2Win::Src::D2Comp::SetScreenX(pUser->pComposite, nScreenY);
          dwState = 0xf;
          COMCALLBACK_SET_STATE_BIT(dwState, 0xb, pUser->nStatusFlags & 9);
          const uint16_t nUserFlags = pUser->nFlags;
          COMCALLBACK_SET_STATE_BIT(dwState, 4, nUserFlags & 8);
          COMCALLBACK_SET_STATE_BIT(dwState, 5, nUserFlags & 4);
          COMCALLBACK_SET_STATE_BIT(dwState, 0xc, nUserFlags & 0x20);
          const int nTitleTier = COMCALLBACK_GetTitleTier(pUser);
          COMCALLBACK_SET_STATE_BIT(dwState, 6, nTitleTier & 1);
          COMCALLBACK_SET_STATE_BIT(dwState, 7, nTitleTier & 2);
          if (nIndex & 1) {
            dwState |= Fog::BitBuffer::gadwBitMasks[8];
          }
          COMCALLBACK_SET_STATE_BIT(dwState, 9, *(uint8_t*)&pUser->nStatusFlags & 0x20);
          COMCALLBACK_SET_STATE_BIT(dwState, 10, pUser == gpCurrentChatRoomContext);
          nScreenY += 0x3c;
        } else {
          dwStatusFlags = pUser->nStatusFlags;
          dwState = 0;
          COMCALLBACK_SET_STATE_BIT(dwState, 0xb, dwStatusFlags & 9);
          const uint16_t nUserFlags = pUser->nFlags;
          COMCALLBACK_SET_STATE_BIT(dwState, 4, nUserFlags & 8);
          COMCALLBACK_SET_STATE_BIT(dwState, 5, nUserFlags & 4);
          COMCALLBACK_SET_STATE_BIT(dwState, 0xc, nUserFlags & 0x20);
          const D2IniConfigStrc* pCharData = *(D2IniConfigStrc* volatile*)&OOGUtilities::D2IniData_multiplayer;
          BOOL bIncompatible = pCharData->isLadder != (uint8_t)pUser->bIsLadder;
          const uint16_t nStatus = pCharData->eCTEMP_eD2PlayerStatus;
          bIncompatible |= (nStatus & PLAYERSTATUS_Hardcore) && !pUser->nHardcoreFlag;
          bIncompatible |= !(nStatus & PLAYERSTATUS_Hardcore) && pUser->nHardcoreFlag;
          bIncompatible |= (nStatus & PLAYERSTATUS_Expansion) && !pUser->nExpansionFlag;
          bIncompatible |= !(nStatus & PLAYERSTATUS_Expansion) && pUser->nExpansionFlag;
          COMCALLBACK_SET_STATE_BIT(dwState, 0xd, bIncompatible);
          const int nTitleTier = COMCALLBACK_GetTitleTier(pUser);
          COMCALLBACK_SET_STATE_BIT(dwState, 6, nTitleTier & 1);
          COMCALLBACK_SET_STATE_BIT(dwState, 7, nTitleTier & 2);
          COMCALLBACK_SET_STATE_BIT(dwState, 9, dwStatusFlags & 0x20);
          COMCALLBACK_SET_STATE_BIT(dwState, 10, pUser == gpCurrentChatRoomContext);
        }
        D2Win::Src::D2Comp::SetFlags(pUser->pComposite, dwState);
        nIndex++;
        pUser = pUser->pNext;
      } while (pUser);
    }
}

// Adds channel user to the visual list: stores status flags, parses raw data via CreateChannelUser, copies
// username, creates D2COMP composite, formats display data, updates channel user list UI.
static void __stdcall sAddUserToChannelList(D2ChannelUserStrc * pChannelUser, char * szUsername, uint8_t * pbRawData, uint32_t nStatusFlags) {
    pChannelUser->nStatusFlags = nStatusFlags;
    uint8_t nCharClass = sCreateChannelUser(pbRawData, nStatusFlags, pChannelUser);
    Storm::Source::SSTR::SStrCopy(pChannelUser->szUsername, szUsername, sizeof(pChannelUser->szUsername));
    int nPaletteShift = 5;
    if (pChannelUser->nFlags & 4 && !(pChannelUser->nFlags & 8) && (Fog::D2CheckExpansionGame() || nCharClass < 5)) {
      nPaletteShift = 1;
    }

    D2Win::Src::D2Comp::CreateCompositeUnit(pChannelUser->pComposite, nCharClass, nPaletteShift, pChannelUser->pbCharData, pChannelUser->szCharItems);
    sFormatChannelUserData(pChannelUser);
    UpdateChannelUserList();
}

void __stdcall ClearChannelListView() {
    uint32_t dwFlags;
    if (gpCurrentChatRoomContext) {
      if (!gpCurrentChatRoomContext->pComposite) {
        Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x85a);
        exit(-1);
      }

      dwFlags = D2Win::Src::D2Comp::GetFlags(gpCurrentChatRoomContext->pComposite);
      D2Win::Src::D2Comp::SetFlags(gpCurrentChatRoomContext->pComposite, Fog::BitBuffer::gadwInvBitMasks[10] & dwFlags);
      gpCurrentChatRoomContext = 0;
      gnCurrentChannelContextId = -1;
    }

    BOOL nLauncherFlag = ChatDlg::IsLobbyInitialized();
    if (nLauncherFlag) {
      return;
    }

    ClearChannelUserList();
}

// Handles BNet channel join event. Finds matching user in gpChannelUserListHead by username, then calls
// AddUserToChannelList to build the visual composite. Returns 1 on match, 0 if not found.
BOOL __fastcall HandleChannelJoin(uint32_t dwUserFlags, uint32_t dwPing, char * szUsername, uint8_t * pbRawData) {
    D2ChannelUserStrc* pChannelUser = gpChannelUserListHead;
    if (gpChannelUserListHead) {
      do {
        if (!strcmp(pChannelUser->szUsername, szUsername)) {
          sAddUserToChannelList(pChannelUser, szUsername, pbRawData, dwUserFlags);
          return 1;
        }

        pChannelUser = pChannelUser->pNext;
      } while (pChannelUser);
    }

    return 0;
}

// Formats and displays a Battle.net channel chat message with the username prefix in angle brackets, then forwards to the chat text display function.
static void __stdcall sAppendChatWithColor(char * szUsername, int nColor, char * szMessage, int nStatusRank) {
    char szPrefixed[256];
    snprintf(szPrefixed, sizeof(szPrefixed), "<%s> ", szUsername);
    sAppendChatWithUser(szPrefixed, szMessage, nStatusRank, nColor);
}

// Broadcasts chat message from local player to Battle.net channel. Retrieves current username from network
// interface, finds matching user in channel list to determine status flags (operator/speaker/moderator),
// formats message with username and clan tag prefix, then dispatches to chat system with appropriate color
// based on user status (0=operator red, 3=speaker/moderator yellow, 4=normal white).
void __fastcall BroadcastChatMessage(char * szMessageBody) {
    char* pszNameKey;
    char szChatMessageBuffer[256];
    char szClanTag[256];
    char szFormattedMessage[256];
    char szUsername[256];
    uint32_t dwStatusFlags;
    D2ChannelUserStrc* pCurUser;
    char* pszScan;
    Storm::Source::SSTR::SStrCopy(szUsername, (char*)pNetworkUnknown->pfnGetChannelNamePtr(), sizeof(szUsername));
    int dwStatusRank;
    dwStatusRank = 4;
    int32_t nChatColor;
    nChatColor = 0;
    for (pCurUser = gpChannelUserListHead; pCurUser; pCurUser = pCurUser->pNext) {
      int nCmpResult;
      pszScan = Storm::Source::SSTR::SStrChr(pCurUser->szUsername, '*');
      if (!pszScan || (pszNameKey = pszScan + 1 , !pszScan[1])) {
        pszNameKey = pCurUser->szUsername;
      }

      nCmpResult = strcmp(pszNameKey, (char*)(uint8_t*)szUsername);
      if (!nCmpResult) {
        Storm::Source::SSTR::SStrCopy(szUsername, pCurUser->szUsername, sizeof(szUsername));
        dwStatusFlags = pCurUser->nStatusFlags;
        if (dwStatusFlags & 2) {
          dwStatusRank = 0;
        } else {
          if (dwStatusFlags & 1) {
            dwStatusRank = 3;
            nChatColor = 3;
          } else if (dwStatusFlags & 8) {
            dwStatusRank = 3;
            nChatColor = 3;
          }
        }

        break;
      }
    }

    FormatChatMessage(szUsername, szChatMessageBuffer, szClanTag);
    if (strlen(szClanTag)) {
      if (strlen(szChatMessageBuffer)) {
        snprintf(szFormattedMessage, sizeof(szFormattedMessage), "<%s%s> ", szChatMessageBuffer, szClanTag);
      } else {
        snprintf(szFormattedMessage, sizeof(szFormattedMessage), "<%s> ", szClanTag);
      }
    } else {
      snprintf(szFormattedMessage, sizeof(szFormattedMessage), "<%s> ", szUsername);
    }

    sAppendChatWithUser(szFormattedMessage, szMessageBody, dwStatusRank, nChatColor);
}

// Handles incoming BNet whisper message. Checks ignore list, finds sender in channel user list for status
// flags, formats sender/message and appends to chat with appropriate color.
BOOL __fastcall HandleWhisperMessage(uint32_t dwUserFlags, uint32_t dwPing, char * szUsername, char * szText) {
    char szOutput[256];
    char szClanTag[256];
    char szFormattedSender[256];
    FormatChatMessage(szUsername, szClanTag, szFormattedSender);
    ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
    if (pIgnoreList->CheckIgnored(szUsername)) {
      return 1;
    }

    pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
    if (pIgnoreList->CheckAccountNameIgnored(szText)) {
      return 1;
    }

    int nStatusRank = 4;
    int nChatColor = 0;
    for (D2ChannelUserStrc* pUser = gpChannelUserListHead; pUser; pUser = pUser->pNext) {
      if (!strcmp(pUser->szUsername, szUsername)) {
        uint32_t dwStatusFlags = pUser->nStatusFlags;
        if (dwStatusFlags & 2) {
          nStatusRank = 0;
        } else if (dwStatusFlags & 1) {
          nStatusRank = 3;
          nChatColor = 3;
        } else if (dwStatusFlags & 8) {
          nStatusRank = 3;
          nChatColor = 3;
        }

        break;
      }
    }

    if (strlen(szFormattedSender) != 0) {
      if (strlen(szClanTag) != 0) {
        snprintf(szOutput, sizeof(szOutput), "%s%s", szClanTag, szFormattedSender);
      } else {
        Storm::Source::SSTR::SStrCopy(szOutput, szFormattedSender, sizeof(szOutput));
      }

      sAppendChatWithColor(szOutput, nChatColor, szText, nStatusRank);
    } else {
      sAppendChatWithColor(szUsername, nChatColor, szText, nStatusRank);
    }

    return 1;
}

BOOL __fastcall AppendErrorMessage(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szText) {
    int i;
    uint16_t wszText[576];
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szText, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, 3);
    return 1;
}

BOOL __fastcall AppendInfoMessage(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szText) {
    int i;
    uint16_t wszText[576];
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szText, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, 1);
    return 1;
}

BOOL __fastcall HandleInfoRequest1(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szInfoArg) {
    int i;
    uint16_t wszText[576];
    char szFormatted[500];
    sprintf(szFormatted, "The channel \"%s\" is full. If you are having problems using Battle.net commands, please click the Help button.", szInfoArg);
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szFormatted, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, 1);
    return 1;
}

BOOL __fastcall HandleInfoRequest2(uint32_t dwUserFlags, uint32_t dwPing, uint32_t szUnused, char * szInfoArg) {
    int i;
    uint16_t wszText[576];
    char szFormatted[500];
    sprintf(szFormatted, "The channel \"%s\" is restricted. If you are having problems using Battle.net commands, please click the Help button.", szInfoArg);
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szFormatted, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, 1);
    return 1;
}

static void __fastcall CheckWhisperTarget(char * szUsername, char * szMessage) {
    int i;
    uint16_t wszText[576];
    char szFormatted[500];
    sprintf(szFormatted, "*%s %s*", szUsername, szMessage);
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szFormatted, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, 5);
}

BOOL __fastcall ProcessWhisperCommand(uint32_t dwUserFlags, uint32_t dwPing, char * szRawText, char * szWhisperText) {
    char szFormattedMsg[256];
    char szWhisperBody[256];
    char szWhisperTarget[256];
    FormatChatMessage(szRawText, szWhisperTarget, szWhisperBody);
    ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
    ::IgnoreList* pAccountIgnoreList;
    if (pIgnoreList->CheckIgnored(szRawText)
        || (pAccountIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist(), pAccountIgnoreList->CheckAccountNameIgnored(szWhisperText))) {
      return 1;
    }

    if (strlen(szWhisperBody)) {
      if (strlen(szWhisperTarget)) {
        snprintf(szFormattedMsg, sizeof(szFormattedMsg), "%s%s", szWhisperTarget, szWhisperBody);
      } else {
        Storm::Source::SSTR::SStrCopy(szFormattedMsg, szWhisperBody, sizeof(szFormattedMsg));
      }
      CheckWhisperTarget(szFormattedMsg, szWhisperText);
    } else {
      CheckWhisperTarget(szRawText, szWhisperText);
    }

    return 1;
}

static void __stdcall sFormatWhisperReply(uint8_t * pbReplyText, uint8_t * pbSenderName, char * szReplyArg) {
    uint8_t* pbScanReply;
    int nCmp;
    uint16_t wszUnicode[576];
    char szFormatted[500];
    uint8_t ch;
    uint8_t* pbScanSender;
    pbScanSender = pbSenderName;
    do {
      ch = *pbScanSender;
      pbScanSender[(intptr_t)gszOogReplyCommandBuffer - (intptr_t)pbSenderName] = ch;
      pbScanSender++;
    } while (ch);

    if (*pbReplyText) {
      char* pchStar;
      if (*pbReplyText == 0x2a) {
        pchStar = Storm::Source::SSTR::SStrChr((char*)pbSenderName, '*');
        if (!pchStar || (pbScanSender = (uint8_t*)++pchStar , !*pchStar)) {
          pbScanSender = pbSenderName;
        }

        pchStar = Storm::Source::SSTR::SStrChr((char*)pbReplyText, '*');
        if (!pchStar || (pbScanReply = (uint8_t*)(pchStar + 1) , !pchStar[1])) {
          pbScanReply = pbReplyText;
        }

        nCmp = strcmp((char*)pbScanReply, (char*)pbScanSender);
        if (!nCmp) {
          goto format_plain_whisper;
        }
      }

      snprintf(szFormatted, sizeof(szFormatted), "%s (*%s) whispers: %s", (char*)pbReplyText, (char*)pbSenderName, szReplyArg);
    } else {
      format_plain_whisper:
      snprintf(szFormatted, sizeof(szFormatted), "%s whispers: %s", (char*)pbReplyText, szReplyArg);
    }

    for (nCmp = 0; nCmp < (int)_countof(wszUnicode); nCmp++) {
      wszUnicode[nCmp] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszUnicode, szFormatted, 0x240);
    OOGUtilities::AppendChatText(wszUnicode);
    ChatDlg::AppendTextToTextBoxForComCallback(wszUnicode, 2);
}

// The account part of a "character*account" chat name: the text after the '*', or the whole name
// when it has no '*' or nothing follows it.
static inline char* COMCALLBACK_SkipCharacterName(char* szName) {
    char* pchStar = Storm::Source::SSTR::SStrChr(szName, '*');
    if (pchStar) {
      pchStar++;
      if (*pchStar) {
        return pchStar;
      }
    }

    return szName;
}

BOOL __fastcall HandleWhisperReply(uint32_t dwUserFlags, uint32_t dwPing, char * szText, char * szAccountName) {
    char szWhisperBody[256];
    char szWhisperTarget[256];
    char szFormattedMsg[256];
    FormatChatMessage(szText, szWhisperTarget, szWhisperBody);
    ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
    ::IgnoreList* pAccountIgnoreList;
    if (pIgnoreList->CheckIgnored(szText)
        || (pAccountIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist(), pAccountIgnoreList->CheckAccountNameIgnored(szAccountName))) {
      return 1;
    }

    if (strlen(szWhisperBody)) {
      if (strlen(szWhisperTarget)) {
        snprintf(szFormattedMsg, sizeof(szFormattedMsg), "%s%s", szWhisperTarget, szWhisperBody);
      } else {
        Storm::Source::SSTR::SStrCopy(szFormattedMsg, szWhisperBody, sizeof(szFormattedMsg));
      }
      sFormatWhisperReply((uint8_t*)szFormattedMsg, (uint8_t*)COMCALLBACK_SkipCharacterName(szText), szAccountName);
    } else {
      sFormatWhisperReply(nullptr, (uint8_t*)COMCALLBACK_SkipCharacterName(szText), szAccountName);
    }

    return 1;
}

static void __fastcall CheckEmoteTarget(char * szPlayerName, char * szEmoteText) {
    int i;
    uint16_t wszText[576];
    char szFormatted[500];
    sprintf(szFormatted, "You whisper to %s: %s", szPlayerName, szEmoteText);
    for (i = 0; i < (int)_countof(wszText); i++) {
      wszText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszText, szFormatted, 0x240);
    OOGUtilities::AppendChatText(wszText);
    ChatDlg::AppendTextToTextBoxForComCallback(wszText, 2);
}

BOOL __fastcall ProcessEmoteCommand(uint32_t dwUserFlags, uint32_t dwPing, char * szText, char * szEmoteArg) {
    char szEmoteBody[256];
    char szEmoteTarget[256];
    char szFormattedMsg[256];
    FormatChatMessage(szText, szEmoteTarget, szEmoteBody);
    if (strlen(szEmoteBody) != 0) {
      if (strlen(szEmoteTarget) != 0) {
        snprintf(szFormattedMsg, sizeof(szFormattedMsg), "%s%s", szEmoteTarget, szEmoteBody);
      } else {
        Storm::Source::SSTR::SStrCopy(szFormattedMsg, szEmoteBody, sizeof(szFormattedMsg));
      }

      CheckEmoteTarget(szFormattedMsg, szEmoteArg);
      return 1;
    }

    char* pszNameKey = Storm::Source::SSTR::SStrChr(szText, '*');
    if (pszNameKey && pszNameKey[1]) {
      pszNameKey++;
    } else {
      pszNameKey = szText;
    }

    CheckEmoteTarget(pszNameKey, szEmoteArg);
    return 1;
}

// Scrolls the chat-lobby user list by nScrollDelta rows: clamps gnChannelUserListScrollOffset to
// 0..gnChannelUserCount-11 (0 when fewer than 12 users), rebuilds the list through UpdateChannelUserList when
// the offset changed, and shows the back/forward scroll buttons only when there is something to scroll to.
void __fastcall ScrollChannelUserList(int32_t nScrollDelta) {
    int nOldOffset = gnChannelUserListScrollOffset;
    BOOL bShowUpArrows = FALSE;
    BOOL bShowDownArrows = FALSE;
    if (gnChannelUserCount <= 0xb) {
      gnChannelUserListScrollOffset = 0;
    } else {
      gnChannelUserListScrollOffset = min(max(gnChannelUserListScrollOffset + nScrollDelta, 0), gnChannelUserCount - 0xb); // windef.h min/max macros
      if (gnChannelUserListScrollOffset > 0) {
        bShowUpArrows = TRUE;
      }

      if (gnChannelUserListScrollOffset < gnChannelUserCount - 0xb) {
        bShowDownArrows = TRUE;
      }
    }

    if (gnChannelUserListScrollOffset != nOldOffset) {
      UpdateChannelUserList();
    }

    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pCtlLobbyUserListPrevPageButton, bShowUpArrows);
    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pCtlLobbyUserListNextPageButton, bShowDownArrows);
    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pCtlLobbyUserListPrevLineButton, bShowUpArrows);
    D2Win::Src::D2WinMain::SetControlVisible(gpLobbyForm0.pCtlLobbyUserListNextLineButton, bShowDownArrows);
}

BOOL __stdcall HandleUserListClick(D2ControlMsg * pnClickMsg) {

    int nButton = 0;
    for (;;) {
      if (nButton >= 11) {
        return 0;
      }
      if ((::D2WinButton*)pnClickMsg->pControl == gaChatUserListButtonArray[nButton]) {
        break;
      }
      ++nButton;
    }

    int nUserIndex = gnChannelUserListScrollOffset + nButton;
    if (pnClickMsg->uMsg == 0x205) {
      int nIndex = 0;
      for (D2ChannelUserStrc* pUser = gpChannelUserListHead; pUser; ++nIndex, pUser = pUser->pNext) {
        if (nIndex == nUserIndex) {
          OOGUtilities::CloseProfileDialog();
          char* szName = pUser->szUsername;
          char* szAccount = Storm::Source::SSTR::SStrChr(szName, '*');
          if (szAccount && szAccount[1]) {
            ++szAccount;
          } else {
            szAccount = szName;
          }

          if (!strcmp(szAccount, OOGUtilities::D2IniData_multiplayer->szLastBnetAccount)) {
            OOGUtilities::CreateEditProfileDialog(pUser->szFormattedName, pUser->nHardcoreFlag, pUser->nExpansionFlag);
            return 1;
          }

          OOGUtilities::CreateViewProfileDialog(szName, pUser->szFormattedName, pUser->nHardcoreFlag, pUser->nExpansionFlag);
          return 1;
        }
      }
    } else {
      if (nUserIndex == gnCurrentChannelContextId) {
        ClearChannelListView();
        return 1;
      }
      if (nUserIndex < gnChannelUserCount) {
        ClearChannelListView();
        int nIndex = 0;
        for (D2ChannelUserStrc* pUser = gpChannelUserListHead; pUser; ++nIndex, pUser = pUser->pNext) {
          if (nIndex == nUserIndex) {
            if (!pUser->pComposite) {
              Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x135);
              exit(-1);
            }

            uint32_t dwCompFlags = D2Win::Src::D2Comp::GetFlags(pUser->pComposite);
            D2Win::Src::D2Comp::SetFlags(pUser->pComposite, Fog::BitBuffer::gadwBitMasks[10] | dwCompFlags);
            gpCurrentChatRoomContext = pUser;
            gnCurrentChannelContextId = nUserIndex;
            ClearChannelUserList();
          }
        }
      }
    }

    return 1;
}

// Handles Battle.net game list errors by auto-squelching spamming users. When chat room context exists and
// throttle timer expires (1000ms cooldown), extracts username from context (strips clan tag *prefix), formats
// "/squelch *username" command, sends to network layer, clears channel view, and optionally adds user to
// ignore list if not self-squelching. Returns 1 on success, 0 if network send fails.
BOOL __stdcall HandleGameListError1(D2ControlMsg * pControlMsg) {
    ::IgnoreList* pIgnoreList;
    char szSquelchCommand[256];
    char szUsername[256];
    if (!gpCurrentChatRoomContext) {
      return 1;
    }

    strcpy(szUsername, gpCurrentChatRoomContext->szUsername);
    DWORD dwTick = GetTickCount();
    if (!(dwTick >= gdwLastChatSendTick + 1000)) {
      return 1;
    }

    gdwLastChatSendTick = dwTick;
    char* pchScan = Storm::Source::SSTR::SStrChr(szUsername, '*');
    if (!pchScan || (pchScan++ , *pchScan == '\0')) {
      pchScan = szUsername;
    }

    sprintf(szSquelchCommand, "/squelch *%s", pchScan);
    ClearChannelListView();
    BOOL nSendResult = pNetworkUnknown->pfnIsSocketConnected();
    if (!nSendResult) {
      uint16_t* wszTitle;
      wszTitle = D2Lang::StrTable::strtable::GetLocaleString(0x14e7);
      ChatDlg::UIMenuDrawTitleOnCenterSmaller(wszTitle, OOG::DrawCallbackSetModeAndClearMsgLoop);
      return 0;
    }

    pNetworkUnknown->pfnSendChatCommand((uint8_t*)szSquelchCommand);
    D2Win::Src::D2WinEditBox::SetTextWide(gpChatDlgInputEditBox, nullptr);
    pchScan = Storm::Source::SSTR::SStrChr(szUsername, '*');
    if (!pchScan || (pchScan++ , *pchScan == '\0')) {
      pchScan = szUsername;
    }

    int32_t nCmpResult = Storm::Source::SSTR::SStrCmpI(pchScan, OOGUtilities::D2IniData_multiplayer->szLastBnetAccount, 0x7fffffff);
    if (nCmpResult) {
      pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
      pIgnoreList->AddByPattern(szUsername);
    }

    return 1;
}

BOOL __stdcall HandleGameListError2(D2ControlMsg * pControlMsg) {
    uint8_t szSquelchCommand[256];
    char szUsername[256];
    if (!gpCurrentChatRoomContext) {
      return 1;
    }

    strcpy(szUsername, gpCurrentChatRoomContext->szUsername);
    DWORD dwTick = GetTickCount();
    if (!(dwTick >= gdwLastChatSendTick + 1000)) {
      return 1;
    }

    gdwLastChatSendTick = dwTick;
    char* pchScan = Storm::Source::SSTR::SStrChr(szUsername, '*');
    if (!pchScan || (pchScan++ , *pchScan == '\0')) {
      pchScan = szUsername;
    }

    sprintf((char*)szSquelchCommand, "/unsquelch *%s", pchScan);
    ClearChannelListView();
    BOOL nSendResult = pNetworkUnknown->pfnIsSocketConnected();
    if (!nSendResult) {
      uint16_t* wszTitle;
      wszTitle = D2Lang::StrTable::strtable::GetLocaleString(0x14e7);
      ChatDlg::UIMenuDrawTitleOnCenterSmaller(wszTitle, OOG::DrawCallbackSetModeAndClearMsgLoop);
      return 0;
    }

    pNetworkUnknown->pfnSendChatCommand(szSquelchCommand);
    D2Win::Src::D2WinEditBox::SetTextWide(gpChatDlgInputEditBox, nullptr);
    ::IgnoreList* pIgnoreList = D2Common::Chat::Ignorelist::GetIgnorelist();
    pIgnoreList->RemoveByPattern(szUsername);
    return 1;
}

// Creates or updates Battle.net channel user entry. If user doesn't exist in list, allocates
// D2ChannelUserStrc (180 bytes), copies username and character data, creates character composite sprite with
// class/items/level, randomizes animation frame, formats display name, appends to linked list, increments
// channel user count, formats channel title "Channel Name (N)" as Unicode, displays in chat window, sorts
// list, and updates UI. If user exists, updates via sAddUserToChannelList instead.
D2ChannelUserStrc * __stdcall CreateChannelUserEntry(char * szUsername, uint32_t * pCharDataAndItems, uint32_t dwStatusFlags) {
    static uint32_t gbChannelUserSeedInitialized;

    D2ChannelUserStrc* pUser = gpChannelUserListHead;
    if (gpChannelUserListHead) {
      while (pUser) {
        if (!CompareAccountNames(pUser->szUsername, szUsername)) {
          sAddUserToChannelList(pUser, szUsername, (uint8_t*)pCharDataAndItems, dwStatusFlags);
          return pUser;
        }

        pUser = pUser->pNext;
      }
    }

    pUser = D2_NEW_AT(D2ChannelUserStrc, ".\\Src\\ComCallback.cpp", 0x6d4);
    memset(pUser, 0, sizeof(*pUser));
    Storm::Source::SSTR::SStrCopy(pUser->szUsername, szUsername, sizeof(pUser->szUsername));
    pUser->nStatusFlags = dwStatusFlags;
    uint8_t nCharClassId = sCreateChannelUser((uint8_t*)pCharDataAndItems, dwStatusFlags, pUser);
    int nMode = 5;
    if (pUser->nFlags & 4 && !(pUser->nFlags & 8) && !(pUser->nStatusFlags & 2) && (Fog::D2CheckExpansionGame() || nCharClassId < 5)) {
      nMode = 1;
    }

    pUser->pComposite = D2Win::Src::D2Comp::AllocCharSelectComponent(nCharClassId, nMode, pUser->pbCharData, pUser->szCharItems);
    if (!pUser->pComposite) {
      pUser->nCharClassId = 7;
      for (int i = 0; i < (int)_countof(pUser->pbCharData); i++) {
        if (i == 1) {
          pUser->pbCharData[i] = 1;
        } else {
          pUser->pbCharData[i] = 0;
        }

        pUser->szCharItems[i] = -1;
      }

      pUser->pComposite = D2Win::Src::D2Comp::AllocCharSelectComponent(pUser->nCharClassId, 5, pUser->pbCharData, pUser->szCharItems);
    }

    if (!pUser->pComposite) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x708);
      exit(-1);
    }

    D2Win::Src::D2Comp::SetScreenY(pUser->pComposite, 0x23b);
    D2Win::Src::D2Comp::SetAnimationSpeed(pUser->pComposite, 0);
    if (!gbChannelUserSeedInitialized) {
      srand(GetTickCount());
      gbChannelUserSeedInitialized = 1;
    }

    int nFrames = D2Win::Src::D2Comp::GetNumFrames(pUser->pComposite) << 8;
    D2Win::Src::D2Comp::SetCurrentFrame(pUser->pComposite, rand() % nFrames);
    sFormatChannelUserData(pUser);
    if (gpChannelUserListHead) {
      D2ChannelUserStrc* pTail = gpChannelUserListHead;
      while (pTail->pNext) {
        pTail = pTail->pNext;
      }

      pTail->pNext = pUser;
    } else {
      gpChannelUserListHead = pUser;
    }

    AddOrUpdateChannelUser(pUser->szUsername, (uint8_t*)pUser->szFormattedName);
    char szChannelUserCount[256];
    gnChannelUserCount++;
    sprintf(szChannelUserCount, "%s (%d)", gszCurrentChannelName, gnChannelUserCount);
    uint16_t wszChannelTitleBuffer[576];
    for (int i = 0; i < (int)_countof(wszChannelTitleBuffer); i++) {
      wszChannelTitleBuffer[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::win2Unicode(wszChannelTitleBuffer, szChannelUserCount, _countof(wszChannelTitleBuffer));
    ChatDlg::FormsDisplayBattleNetNews(wszChannelTitleBuffer);
    ScrollChannelUserList(0);
    UpdateChannelUserList();
    return pUser;
}

BOOL __fastcall AddChannelUser(uint32_t dwUserFlags, uint32_t dwPing, uint32_t * pszUsername, uint32_t * pCharData) {
    CreateChannelUserEntry((char*)pszUsername, pCharData, dwUserFlags);
    return 1;
}

static void sOnChannelUserJoined(uint32_t * pCharData, uint32_t dwUserFlags, uint32_t * pszUsername) {
    char szNotifyMsg[500];
    D2ChannelUserStrc* pCreatedUser = CreateChannelUserEntry((char*)pszUsername, pCharData, dwUserFlags);
    if (!gnNotifyEnabled) {
      return;
    }

    if (strlen(pCreatedUser->szFormattedName) != 0) {
      sprintf(szNotifyMsg, "%s has joined the channel.", pCreatedUser->szFormattedName);
    } else {
      sprintf(szNotifyMsg, "%s has joined the channel.", (char*)pszUsername);
    }

    PrintChannelText(szNotifyMsg, 5);
}

BOOL __fastcall OnChannelUserJoinedCallback(uint32_t dwUserFlags, uint32_t dwPing, uint32_t * pszUsername, uint32_t * pCharData) {
    sOnChannelUserJoined(pCharData, dwUserFlags, pszUsername);
    return 1;
}

// Removes user from Battle.net channel list. Searches linked list for username match (strips clan tag *prefix
// for comparison), unlinks from list, displays "username has left the channel" message if gnNotifyEnabled
// flag set, clears channel view if was selected user, destroys character composite sprite, frees
// D2ChannelUserStrc memory, decrements global channel user count, formats updated channel title "Channel Name
// (N)" as Unicode, and refreshes UI. Returns after first match found.
void __stdcall RemoveChannelUser(char * szUsername) {
    uint16_t wszChannelTitleBuffer[576];
    char szChannelUserCount[256];
    D2ChannelUserStrc* pPreviousUser = nullptr;
    D2ChannelUserStrc* pUser = gpChannelUserListHead;
    while (pUser) {
      if (!CompareAccountNames(pUser->szUsername, szUsername)) {
        break;
      }

      pPreviousUser = pUser;
      pUser = pUser->pNext;
    }

    if (pUser) {
      if (gnNotifyEnabled) {
        char szLeaveMessage[500];
        if (pUser->szFormattedName && strlen(pUser->szFormattedName) != 0) {
          sprintf(szLeaveMessage, "%s has left the channel.", pUser->szFormattedName);
        } else {
          sprintf(szLeaveMessage, "%s has left the channel.", pUser->szUsername);
        }

        PrintChannelText(szLeaveMessage, 5);
      }
      if (pPreviousUser) {
        pPreviousUser->pNext = pUser->pNext;
      } else {
        gpChannelUserListHead = pUser->pNext;
      }
      if (gpCurrentChatRoomContext == pUser) {
        ClearChannelListView();
      }

      D2Win::Src::D2Comp::DestroyCompositeUnit(pUser->pComposite, 1);
      pUser->pComposite = 0;
      D2_FREE_AT(pUser, ".\\Src\\ComCallback.cpp", 0x7fe);
    }

    gnChannelUserCount--;
    sprintf(szChannelUserCount, "%s (%d)", gszCurrentChannelName, gnChannelUserCount);
    for (int i = 0; i < (int)_countof(wszChannelTitleBuffer); i++) {
      wszChannelTitleBuffer[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::win2Unicode(wszChannelTitleBuffer, szChannelUserCount, _countof(wszChannelTitleBuffer));
    ChatDlg::FormsDisplayBattleNetNews(wszChannelTitleBuffer);
    ScrollChannelUserList(0);
    UpdateChannelUserList();
}

void __stdcall ClearAllChannelUsers() {
    int i;
    uint16_t wszUserCountText[576];
    char szChannelUserCount[256];
    D2ChannelUserStrc* pNextUser;
    ClearChannelListView();
    D2ChannelUserStrc* pMemoryToFree = gpChannelUserListHead;
    while (pMemoryToFree) {
      pNextUser = pMemoryToFree->pNext;
      D2Win::Src::D2Comp::DestroyCompositeUnit(pMemoryToFree->pComposite, 1);
      pMemoryToFree->pComposite = 0;
      D2_FREE_AT(pMemoryToFree, ".\\Src\\ComCallback.cpp", 0x822);
      pMemoryToFree = pNextUser;
    }

    gpChannelUserListHead = 0;
    D2ChannelUserNameNodeStrc* pLinkedNode = gpChannelUserLinkedListHead;
    while (pLinkedNode) {
      D2ChannelUserNameNodeStrc* pNextLinkedNode;
      pNextLinkedNode = pLinkedNode->pNext;
      D2_FREE_AT(pLinkedNode, ".\\Src\\ComCallback.cpp", 0x82a);
      pLinkedNode = pNextLinkedNode;
    }

    gpChannelUserLinkedListHead = 0;
    gnChannelUserTotalCount = 0;
    gnChannelUserCount = 0;
    sprintf(szChannelUserCount, "%s (%d)", gszCurrentChannelName, 0);
    for (i = 0; i < (int)_countof(wszUserCountText); i++) {
      wszUserCountText[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::win2Unicode(wszUserCountText, szChannelUserCount, _countof(wszUserCountText));
    ChatDlg::FormsDisplayBattleNetNews(wszUserCountText);
    gnChannelUserListScrollOffset = 0;
    ScrollChannelUserList(0);
}

BOOL __fastcall HandleChannelUserLeave(uint32_t dwUserFlags, uint32_t dwPing, uint32_t * pUnused, uint32_t dwUnused) {
    RemoveChannelUser((char*)pUnused);
    return 1;
}

// Chat event handler at gaComCallbackDispatch[7]: prints "You have joined channel: %s" to the chat box,
// copies szChannelName into gszCurrentChannelName and the multiplayer ini data (last channel, and the
// first-channel slot if empty), shows every gaChatUserListButtonArray button, deactivates
// gpCtlLobbyAccountList and clears the channel user list. Returns 1.
BOOL __fastcall HandleJoinedChannel(uint32_t dwUserFlags, uint32_t dwPing, uint32_t dwUnused, char * szChannelName) {
    int i;
    uint16_t wszChannelMsg[576];
    char szFormatted[500];
    sprintf(szFormatted, "You have joined channel: %s", szChannelName);
    for (i = 0; i < (int)_countof(wszChannelMsg); i++) {
      wszChannelMsg[i] = L'\0';
    }

    D2Lang::Unicode::UNISYS::StringConvertCharToWchar(wszChannelMsg, szFormatted, 0x240);
    OOGUtilities::AppendChatText(wszChannelMsg);
    ChatDlg::AppendTextToTextBoxForComCallback(wszChannelMsg, 5);
    // A server's channel name of 32 letters or more overflows the settings.
    Storm::Source::SSTR::SStrCopy(gszCurrentChannelName, szChannelName, sizeof(gszCurrentChannelName));
    Storm::Source::SSTR::SStrCopy(OOGUtilities::D2IniData_multiplayer->szChannel, gszCurrentChannelName, sizeof(OOGUtilities::D2IniData_multiplayer->szChannel));
    if (!OOGUtilities::D2IniData_multiplayer->szFirstChannel[0]) {
      Storm::Source::SSTR::SStrCopy(OOGUtilities::D2IniData_multiplayer->szFirstChannel, gszCurrentChannelName, sizeof(OOGUtilities::D2IniData_multiplayer->szFirstChannel));
    }

    ::D2WinButton** ppChatUserBtn = gaChatUserListButtonArray;
    do {
      D2Win::Src::D2WinMain::SetControlVisible(&(*ppChatUserBtn)->sControl, 1);
      ppChatUserBtn++;
    } while ((intptr_t)ppChatUserBtn < (intptr_t)((char*)&gaChatUserListButtonArray + sizeof(gaChatUserListButtonArray)));

    D2Win::Src::D2WinMain::SetControlActive(gpCtlLobbyAccountList, 0);
    ClearAllChannelUsers();
    return 1;
}

// The value of a CD-key character, -1 for a character a key cannot hold.
int __fastcall FindCDKeyChar(uint8_t chKey) {
    return (char)gaBnetCdKeyCharDecodeTable[chKey];
}

// The value of a hex digit, either case.
int __fastcall HexDigitValue(char cHexDigit) {
    char cLower = (char)tolower((int)cHexDigit);
    return cLower >= 'a' ? cLower - 0x57 : cLower - 0x30;
}

// Whether every character of a string is one a CD key can hold.
BOOL __fastcall IsCDKeyText(const uint8_t * pbText) {
    while (*pbText) {
      if (gaBnetCdKeyCharDecodeTable[*pbText++] > 0x17) {
        return 0;
      }
    }

    return 1;
}

// The upper-case hex digit of the low nibble of nValue.
uint32_t __fastcall ToHexDigit(uint32_t nValue) {
    uint32_t nDigit = nValue & 0xf;
    if (nDigit >= 10) {
      nDigit += 0x37;
    } else {
      nDigit += 0x30;
    }
    return nDigit;
}

void __fastcall RemoveUserFromList(char * nStrBase, uint32_t * pnCarryMask) {
    uint32_t nBitMask = 1;
    *pnCarryMask = 0;
    uint8_t* pbHexPair = (uint8_t*)(nStrBase + 1);
    int nByteCount = 8;
    do {
      uint32_t nSum = FindCDKeyChar(pbHexPair[-1]) * 0x18 + FindCDKeyChar(*pbHexPair);
      if (nSum >= 0x100) {
        nSum -= 0x100;
        *pnCarryMask |= nBitMask;
      }

      pbHexPair[-1] = ToHexDigit(nSum >> 4);
      *pbHexPair = ToHexDigit(nSum);
      pbHexPair += 2;
      nBitMask *= 2;
    } while (--nByteCount);
}

BOOL __fastcall DetectCDKeyInMessage(char * szChatText, uint32_t * pnKeyHi, uint32_t * pnKeyLo) {
    uint8_t byChar;
    int nVal;
    int nDelta;
    uint8_t abKeyBuf[20];
    char szKeyLoHex[8];
    uint32_t nChecksum;
    *pnKeyHi = 0;
    *pnKeyLo = 0;
    strcpy((char*)abKeyBuf, szChatText);
    if (!IsCDKeyText(abKeyBuf)) {
      return 0;
    }

    RemoveUserFromList((char*)abKeyBuf, &nChecksum);
    uint32_t nHash = 3;
    uint32_t nIdx = 0;
    do {
      nHash += nHash * 2 ^ HexDigitValue((char)abKeyBuf[nIdx]);
      nIdx++;
    } while (nIdx < 0x10);

    if ((uint8_t)nHash != nChecksum) {
      return 0;
    }

    nVal = 0xf;
    do {
      byChar = abKeyBuf[nVal];
      nHash = (uint32_t)(nVal + 0x7) & 0xf;
      abKeyBuf[nVal] = abKeyBuf[nHash];
      nVal--;
      abKeyBuf[nHash] = byChar;
    } while (nVal >= 0);

    nChecksum = 0x13ac9741;
    nVal = 0xf;
    do {
      nDelta = toupper((int)(char)abKeyBuf[nVal]);
      byChar = (uint8_t)nDelta;
      abKeyBuf[nVal] = byChar;
      if ((char)byChar <= '7') {
        abKeyBuf[nVal] = (uint8_t)nChecksum & 7 ^ byChar;
        nChecksum >>= 3;
      } else if ((char)byChar < 'A') {
        abKeyBuf[nVal] = (uint8_t)nVal & 1 ^ byChar;
      }

      nVal--;
    } while (nVal >= 0);

    Storm::Source::SSTR::SStrCopy((char*)&nChecksum, (char*)abKeyBuf, 3);
    Storm::Source::SSTR::SStrCopy(szKeyLoHex, (char*)(abKeyBuf + 2), sizeof(szKeyLoHex) - 1);
    *pnKeyHi = strtoul((char*)&nChecksum, nullptr, 0x10);
    *pnKeyLo = strtoul(szKeyLoHex, nullptr, 0x10);
    return 1;
}

} // namespace D2Multi::ComCallback