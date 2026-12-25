#include "Source/D2Client/UI/SpellSel.h"
#include "Source/D2Client/Core/Archive.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/D2GfxDataStrc.h"
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Msg.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Client/UI/CmdTbl.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/Panel.h"
#include "Source/D2Client/UI/SkillDesc.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Client/Unit/PlrSkills.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Win/D2Win.h"
#include "Source/D2gfx/D2gfx.public.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/Game/Game.data.h"
#include "Source/D2Common/Units/Units.inline.h"
#include "Source/D2Common/Skills/Skills.twin.inline.h"
#include "Source/D2Headers/D2UnitAccess.h"

static D2ClassIconWithNameStrc pSpellsClassSkillicon[7] = {
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\AmSkillicon"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\SoSkillicon"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\NeSkillicon"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\PaSkillicon"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\BaSkillicon"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\DrSkillicon"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\AsSkillicon"
    }
};
static int nSkillTreeActiveTab = 0x1;
static D2ClassIconWithNameStrc pSpellsClassSkilltree[7] = {
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_a_back"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_s_back"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_n_back"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_p_back"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_b_back"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_d_back"
    },
    {
        /* .pD2Archive = */ nullptr,
        /* .szSpelliconPath = */ "Spells\\skltree_i_back"
    }
};
static int gnSkillTreeHighlightIndex = 0x1;
static D2SpellSelGridRegionStrc gSpellSelGridRegion = {};
static int gSpellSelectionSkillIDs[16] = {};
static int gbSpellSelActiveRightSkillSlot = 0;
static int32_t gSpellSelLeftSkillBindings[16] = {};
static int gSpellSelRightSkillBindings[16] = {};
static DC6 * gpSpellSelSkillIconDC6 = 0;
static unsigned int gbSpellSelMouseHandFlag = {};
static int gbSpellSelSkillTreeNodeHovered[128] = {};
static int gaSpellSelSkillTreeState[128] = {};
static BOOL gbSpellSelSkillTreeBackground = 0;
static uint32_t BooleanWaitingForSkillingMaybe = 0;
static uint32_t gnSpellSelSkillTreeOffsetY = 0;
static uint32_t gnSpellSelSkillTreeClickY = 0;
static uint8_t gnSpellSelTabHighlightColor = 0;

namespace D2Client::UI::SpellSel {

// Returns 7.
int ReturnSeven() {
    return 7;
}

void __stdcall Init() {
    static int gaSpellSelKeyBindText[16];
    static uint16_t gawSpellSelLeftSkillSlots[8];

    gpSpellSelSkillIconDC6 = ui::ArchiveLoadOverlayImageUsedInGame("Spells\\Skillicon");
    pSpellsClassSkillicon[nD2PlayerClassID].pD2Archive = ui::ArchiveLoadOverlayImageUsedInGame(pSpellsClassSkillicon[nD2PlayerClassID].szSpelliconPath);

    int i;
    for (i = 0; i < (int)_countof(gaSpellSelKeyBindText); ++i) {
      gaSpellSelKeyBindText[i] = -1;
    }
    for (i = 0; i < (int)_countof(gSpellSelLeftSkillBindings); ++i) {
      gSpellSelLeftSkillBindings[i] = -1;
    }
    for (i = 0; i < (int)_countof(gSpellSelRightSkillBindings); ++i) {
      gSpellSelRightSkillBindings[i] = -1;
    }
    for (i = 0; i < (int)_countof(gSpellSelectionSkillIDs); ++i) {
      gSpellSelectionSkillIDs[i] = -1;
    }

    memset(&gSpellSelGridRegion, 0, sizeof(gSpellSelGridRegion));
    for (i = 0; i < (int)_countof(gSpellSelGridRegion.aRightHandSlots); ++i) {
      gSpellSelGridRegion.aRightHandSlots[i] = -1;
    }
    for (i = 0; i < (int)_countof(gawSpellSelLeftSkillSlots); ++i) {
      gawSpellSelLeftSkillSlots[i] = 0;
    }
}

void __stdcall Shutdown() {
    if (gpSpellSelSkillIconDC6) {
      Core::Archive::DC6FreeAndDelete(gpSpellSelSkillIconDC6);
      gpSpellSelSkillIconDC6 = 0;
    }
    if (pSpellsClassSkillicon[nD2PlayerClassID].pD2Archive) {
      Core::Archive::DC6FreeAndDelete(pSpellsClassSkillicon[nD2PlayerClassID].pD2Archive);
      pSpellsClassSkillicon[nD2PlayerClassID].pD2Archive = 0;
    }

    D2ClassIconWithNameStrc* pClassIconEntry = pSpellsClassSkillicon;
    do {
      if (pClassIconEntry->pD2Archive) {
        Core::Archive::DC6FreeAndDelete(pClassIconEntry->pD2Archive);
        pClassIconEntry->pD2Archive = 0;
      }

      pClassIconEntry++;
    } while ((intptr_t)pClassIconEntry < (intptr_t)((char*)&pSpellsClassSkillicon + sizeof(pSpellsClassSkillicon)));
}

DC6 * __fastcall ArchiveLoadSpellsClassSkillicon(short * pSkillId) {
    if (!pSkillId) {
      return pSpellsClassSkillicon[nD2PlayerClassID].pD2Archive;
    }

    int nCharClass = *pSkillId;
    nCharClass = D2Common::Skills::GetCharClassFromSkillId(nCharClass);
    if (nCharClass >= 0 && nCharClass <= 6) {
      DC6* pNewArchive;
      if (!pSpellsClassSkillicon[nCharClass].pD2Archive) {
        pNewArchive = ui::ArchiveLoadOverlayImageUsedInGame(pSpellsClassSkillicon[nCharClass].szSpelliconPath);
        pSpellsClassSkillicon[nCharClass].pD2Archive = pNewArchive;
      }

      return pSpellsClassSkillicon[nCharClass].pD2Archive;
    }

    return gpSpellSelSkillIconDC6;
}

void __fastcall SetMouseHandFlag(BOOL bLeftHand) {
    gbSpellSelMouseHandFlag = bLeftHand;
}

int32_t __fastcall GetSkillPalette(D2UnitStrc * pUnit, D2SkillStrc * pSkill) {
    int32_t nCanUseResult = UNIT::PlrSkills::CanUseSkillCheck(pUnit, pSkill);
    if (nCanUseResult) {
      return 4 + (nCanUseResult != 6 ? -3 : 0);
    }

    return 0;
}

void __fastcall DrawSkillTooltip(short * pSkillId, int32_t bShowExpanded, int32_t nSkillDescId, int32_t nStatId, int32_t nIconX, int32_t nIconY) {
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX < nIconX || nMouseX > nIconX + 0x30 || nMouseY < nIconY - 0x30 || nMouseY > nIconY) {
      bShowExpanded = 1;
    } else {
      bShowExpanded = (bShowExpanded == 1);
    }

    nMouseX = Cursor::GetMouseX();
    nMouseY = Cursor::GetMouseY();
    if (!(nMouseX >= nIconX && nMouseX <= nIconX + 0x30 && nMouseY >= nIconY - 0x30 && nMouseY <= nIconY)) {
      return;
    }

    SkillDesc::BuildSkillShortTooltip(UNIT::Player::GetPlayerUnitUI(), *pSkillId, nSkillDescId, nStatId, bShowExpanded, nIconX, nIconY);
}

void __fastcall DrawKeyBindingText(int32_t nCmdIndex, int32_t nX, int32_t nY, int32_t dwColor) {
    static uint16_t gSpellSelKeyNameBuffer[16] = {};
    static unsigned int gnSpellSelKeyBindTextDrawMode;

    uint16_t* pTruncEnd;
    uint16_t nKeyCode = CmdTbl::GetKeyForCommand(nCmdIndex, 1);
    if (nKeyCode == 0xffff) {
      return;
    }
    if (!(gnSpellSelKeyBindTextDrawMode & 1)) {
      gnSpellSelKeyBindTextDrawMode |= 1;
      memset(gSpellSelKeyNameBuffer, 0, sizeof(gSpellSelKeyNameBuffer));
    }

    uint16_t* pWszKeyName = CmdTbl::GetKeyDescForCommand(nCmdIndex, 1);
    int nTextWidth = D2Win::Src::D2WinFont::DrawText0(pWszKeyName);
    if (nTextWidth > 0x28) {
      int32_t nKeyNameLen;
      D2Lang::Unicode::UNISYS::strncpy(gSpellSelKeyNameBuffer, pWszKeyName, _countof(gSpellSelKeyNameBuffer));
      pWszKeyName = gSpellSelKeyNameBuffer;
      nKeyNameLen = D2Lang::Unicode::UNISYS::strlen(gSpellSelKeyNameBuffer);
      pTruncEnd = gSpellSelKeyNameBuffer + nKeyNameLen;
      do {
        pTruncEnd--;
        *pTruncEnd = L'\0';
        nTextWidth = D2Win::Src::D2WinFont::DrawText0(gSpellSelKeyNameBuffer);
      } while (nTextWidth > 0x28);
    }
    if (nTextWidth > 0xd) {
      nX += 0xd - nTextWidth;
    }

    D2Win::Src::D2WinFont::D2WinFontDrawText(pWszKeyName, nX, nY, dwColor, 0);
}

static void __stdcall sDrawKeyBindingsForLeftHand(int32_t nSlotIndex, short * pSkillId, int32_t nIconX, int32_t nIconY) {
    if (gSpellSelectionSkillIDs[0] == *pSkillId && gSpellSelLeftSkillBindings[0] == nSlotIndex && gSpellSelectionSkillIDs[0] != -1 && gSpellSelRightSkillBindings[0] == 1) {
      DrawKeyBindingText(0xe, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[1] == *pSkillId && gSpellSelLeftSkillBindings[1] == nSlotIndex && gSpellSelectionSkillIDs[1] != -1 && gSpellSelRightSkillBindings[1] == 1) {
      DrawKeyBindingText(0xf, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[2] == *pSkillId && gSpellSelLeftSkillBindings[2] == nSlotIndex && gSpellSelectionSkillIDs[2] != -1 && gSpellSelRightSkillBindings[2] == 1) {
      DrawKeyBindingText(0x10, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[3] == *pSkillId && gSpellSelLeftSkillBindings[3] == nSlotIndex && gSpellSelectionSkillIDs[3] != -1 && gSpellSelRightSkillBindings[3] == 1) {
      DrawKeyBindingText(0x11, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[4] == *pSkillId && gSpellSelLeftSkillBindings[4] == nSlotIndex && gSpellSelectionSkillIDs[4] != -1 && gSpellSelRightSkillBindings[4] == 1) {
      DrawKeyBindingText(0x12, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[5] == *pSkillId && gSpellSelLeftSkillBindings[5] == nSlotIndex && gSpellSelectionSkillIDs[5] != -1 && gSpellSelRightSkillBindings[5] == 1) {
      DrawKeyBindingText(0x13, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[6] == *pSkillId && gSpellSelLeftSkillBindings[6] == nSlotIndex && gSpellSelectionSkillIDs[6] != -1 && gSpellSelRightSkillBindings[6] == 1) {
      DrawKeyBindingText(0x14, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[7] == *pSkillId && gSpellSelLeftSkillBindings[7] == nSlotIndex && gSpellSelectionSkillIDs[7] != -1 && gSpellSelRightSkillBindings[7] == 1) {
      DrawKeyBindingText(0x15, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[8] == *pSkillId && gSpellSelLeftSkillBindings[8] == nSlotIndex && gSpellSelectionSkillIDs[8] != -1 && gSpellSelRightSkillBindings[8] == 1) {
      DrawKeyBindingText(0x2e, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[9] == *pSkillId && gSpellSelLeftSkillBindings[9] == nSlotIndex && gSpellSelectionSkillIDs[9] != -1 && gSpellSelRightSkillBindings[9] == 1) {
      DrawKeyBindingText(0x2f, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[10] == *pSkillId && gSpellSelLeftSkillBindings[10] == nSlotIndex && gSpellSelectionSkillIDs[10] != -1 && gSpellSelRightSkillBindings[10] == 1) {
      DrawKeyBindingText(0x30, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xb] == *pSkillId && gSpellSelLeftSkillBindings[0xb] == nSlotIndex && gSpellSelectionSkillIDs[0xb] != -1 && gSpellSelRightSkillBindings[0xb] == 1) {
      DrawKeyBindingText(0x31, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xc] == *pSkillId && gSpellSelLeftSkillBindings[0xc] == nSlotIndex && gSpellSelectionSkillIDs[0xc] != -1 && gSpellSelRightSkillBindings[0xc] == 1) {
      DrawKeyBindingText(0x32, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xd] == *pSkillId && gSpellSelLeftSkillBindings[0xd] == nSlotIndex && gSpellSelectionSkillIDs[0xd] != -1 && gSpellSelRightSkillBindings[0xd] == 1) {
      DrawKeyBindingText(0x33, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xe] == *pSkillId && gSpellSelLeftSkillBindings[0xe] == nSlotIndex && gSpellSelectionSkillIDs[0xe] != -1 && gSpellSelRightSkillBindings[0xe] == 1) {
      DrawKeyBindingText(0x34, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (!(gSpellSelectionSkillIDs[0xf] == *pSkillId && gSpellSelLeftSkillBindings[0xf] == nSlotIndex && gSpellSelectionSkillIDs[0xf] != -1 && gSpellSelRightSkillBindings[0xf] == 1)) {
      return;
    }

    DrawKeyBindingText(0x35, nIconX + 0x22, nIconY - 0x23, 4);
}

void __thiscall DrawSkillLevel(int32_t pThis, int32_t nScreenX, int32_t nIconY) {
    uint16_t wszLevelBuf[16];
    char szLevelBuf[16];
    memset(wszLevelBuf, 0, sizeof(wszLevelBuf));
    if (0 >= pThis) {
      return;
    }

    int32_t nTextWidth2 = 0x10;
    D2Lang::toUnicode(wszLevelBuf, _itoa(pThis, szLevelBuf, 10), nTextWidth2);
    nTextWidth2 = D2Lang::Unicode::UNISYS::strlen(wszLevelBuf);
    int32_t nTextWidth = D2Win::Src::D2WinFont::DrawText0(wszLevelBuf);
    if (nTextWidth > 0x28) {
      uint16_t* pWcharEnd;
      pWcharEnd = wszLevelBuf + nTextWidth2;
      do {
        *pWcharEnd = L'\0';
        pWcharEnd--;
        nTextWidth2 = D2Win::Src::D2WinFont::DrawText0(wszLevelBuf);
      } while (nTextWidth2 > 0x28);
    }

    D2Win::Src::D2WinFont::DrawText0(wszLevelBuf);
    D2Win::Src::D2WinFont::D2WinFontDrawText(wszLevelBuf, nScreenX + 4, nIconY - 1, 3, 0);
}

static void __stdcall sDrawKeyBindingsForRightHand(int32_t nSlotIndex, short * pSkillId, int32_t nIconX, int32_t nIconY) {
    if (gSpellSelectionSkillIDs[0] == *pSkillId && gSpellSelLeftSkillBindings[0] == nSlotIndex && gSpellSelectionSkillIDs[0] != -1 && !gSpellSelRightSkillBindings[0]) {
      DrawKeyBindingText(0xe, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[1] == *pSkillId && gSpellSelLeftSkillBindings[1] == nSlotIndex && gSpellSelectionSkillIDs[1] != -1 && !gSpellSelRightSkillBindings[1]) {
      DrawKeyBindingText(0xf, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[2] == *pSkillId && gSpellSelLeftSkillBindings[2] == nSlotIndex && gSpellSelectionSkillIDs[2] != -1 && !gSpellSelRightSkillBindings[2]) {
      DrawKeyBindingText(0x10, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[3] == *pSkillId && gSpellSelLeftSkillBindings[3] == nSlotIndex && gSpellSelectionSkillIDs[3] != -1 && !gSpellSelRightSkillBindings[3]) {
      DrawKeyBindingText(0x11, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[4] == *pSkillId && gSpellSelLeftSkillBindings[4] == nSlotIndex && gSpellSelectionSkillIDs[4] != -1 && !gSpellSelRightSkillBindings[4]) {
      DrawKeyBindingText(0x12, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[5] == *pSkillId && gSpellSelLeftSkillBindings[5] == nSlotIndex && gSpellSelectionSkillIDs[5] != -1 && !gSpellSelRightSkillBindings[5]) {
      DrawKeyBindingText(0x13, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[6] == *pSkillId && gSpellSelLeftSkillBindings[6] == nSlotIndex && gSpellSelectionSkillIDs[6] != -1 && !gSpellSelRightSkillBindings[6]) {
      DrawKeyBindingText(0x14, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[7] == *pSkillId && gSpellSelLeftSkillBindings[7] == nSlotIndex && gSpellSelectionSkillIDs[7] != -1 && !gSpellSelRightSkillBindings[7]) {
      DrawKeyBindingText(0x15, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[8] == *pSkillId && gSpellSelLeftSkillBindings[8] == nSlotIndex && gSpellSelectionSkillIDs[8] != -1 && !gSpellSelRightSkillBindings[8]) {
      DrawKeyBindingText(0x2e, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[9] == *pSkillId && gSpellSelLeftSkillBindings[9] == nSlotIndex && gSpellSelectionSkillIDs[9] != -1 && !gSpellSelRightSkillBindings[9]) {
      DrawKeyBindingText(0x2f, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[10] == *pSkillId && gSpellSelLeftSkillBindings[10] == nSlotIndex && gSpellSelectionSkillIDs[10] != -1 && !gSpellSelRightSkillBindings[10]) {
      DrawKeyBindingText(0x30, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xb] == *pSkillId && gSpellSelLeftSkillBindings[0xb] == nSlotIndex && gSpellSelectionSkillIDs[0xb] != -1 && !gSpellSelRightSkillBindings[0xb]) {
      DrawKeyBindingText(0x31, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xc] == *pSkillId && gSpellSelLeftSkillBindings[0xc] == nSlotIndex && gSpellSelectionSkillIDs[0xc] != -1 && !gSpellSelRightSkillBindings[0xc]) {
      DrawKeyBindingText(0x32, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xd] == *pSkillId && gSpellSelLeftSkillBindings[0xd] == nSlotIndex && gSpellSelectionSkillIDs[0xd] != -1 && !gSpellSelRightSkillBindings[0xd]) {
      DrawKeyBindingText(0x33, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (gSpellSelectionSkillIDs[0xe] == *pSkillId && gSpellSelLeftSkillBindings[0xe] == nSlotIndex && gSpellSelectionSkillIDs[0xe] != -1 && !gSpellSelRightSkillBindings[0xe]) {
      DrawKeyBindingText(0x34, nIconX + 0x22, nIconY - 0x23, 4);
    }
    if (!(gSpellSelectionSkillIDs[0xf] == *pSkillId && gSpellSelLeftSkillBindings[0xf] == nSlotIndex && gSpellSelectionSkillIDs[0xf] != -1 && !gSpellSelRightSkillBindings[0xf])) {
      return;
    }

    DrawKeyBindingText(0x35, nIconX + 0x22, nIconY - 0x23, 4);
}

void __fastcall DrawSkillIconWithQuantity(DC6 * pDC6, short * pSkillId, int32_t nSkillId, int32_t nQuantity, GLOBALPALLETE nGlobalPaletteShift, int32_t nSkillIdSlot, int32_t nIconX, int32_t bIsLeftHand) {
    D2UnitStrc* pAltWeapon;
    uint32_t bIsWeaponType;
    int32_t bIsThrowable;
    BOOL bIsStackable;
    D2GfxDataStrc sGfxData;
    D2InventoryStrc* pInventory;
    int nMouseXCheck = (int)*pSkillId;
    D2SkillsTxt* pSkillsTxt = nMouseXCheck >= 0 && nMouseXCheck < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillsCount ? D2Common::ITEMS::Items::sgptDataTable->pTxtSkills + nMouseXCheck : nullptr;
    if (!pSkillsTxt) {
      return;
    }

    nMouseXCheck = (int)pSkillsTxt->skilldesc;
    D2SkillDescTxt* pSkillDescTxt = nMouseXCheck >= 0 && nMouseXCheck < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillDescSize ? D2Common::ITEMS::Items::sgptDataTable->pTxtSkillDesc + nMouseXCheck : nullptr;
    if (!pSkillDescTxt) {
      return;
    }

    uint32_t nIconCel = pSkillDescTxt->iconcel;
    nMouseXCheck = Cursor::GetMouseX();
    int nMouseX = Cursor::GetMouseY();
    GLOBALPALLETE nPalette;
    if (nMouseXCheck >= nSkillIdSlot && nMouseXCheck <= nSkillIdSlot + 0x30 && nMouseX >= nIconX - 0x30 && nMouseX <= nIconX) {
      if (!nGlobalPaletteShift) {
        nPalette = (GLOBALPALLETE)0;
      } else if (nGlobalPaletteShift == PALETTE_RED) {
        nPalette = nGlobalPaletteShift;
      } else {
        nPalette = (GLOBALPALLETE)((nGlobalPaletteShift != PALETTE_GOLD ? -3 : 0) + PALETTE_GOLD);
      }
    } else {
      nPalette = nGlobalPaletteShift;
    }

    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pDC6;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = nIconCel;
    D2gfx::D2GFX::DrawShiftedImage(&sGfxData, nSkillIdSlot, nIconX, -1, DRAW_SOLID, nPalette);
    if (bIsLeftHand) {
      sDrawKeyBindingsForLeftHand(nSkillId, pSkillId, nSkillIdSlot, nIconX);
    } else {
      sDrawKeyBindingsForRightHand(nSkillId, pSkillId, nSkillIdSlot, nIconX);
    }

    D2UnitStrc* pPlayerUnit_lcl = UNIT::Player::GetPlayerUnitUI();
    if (pPlayerUnit_lcl) {
      D2UnitStrc* pEquippedWeapon;
      pInventory = pPlayerUnit_lcl->pInventory;
      if (pInventory) {
        switch (*pSkillId) {
          case 2:
          {
          pPlayerUnit_lcl = D2Common::INVENTORY::Inventory::GetEquipedWeapon(pInventory);
          if (pPlayerUnit_lcl) {
            bIsThrowable = D2Common::ITEMS::Items::GetTxtItemTypesThrowable(pPlayerUnit_lcl);
            if (bIsThrowable) {
              bIsStackable = D2Common::ITEMS::Items::IsStackable(pPlayerUnit_lcl);
              if (bIsStackable) {
                nQuantity = D2Common::Stats::StatsEx::StatsGetCurrentStat(pPlayerUnit_lcl, UNITSTAT_quantity, 0);
              }
            }
          }
            break;
          }
          case 4:
          {
            pEquippedWeapon = D2Common::INVENTORY::Inventory::GetEquipedWeapon(pInventory);
            pPlayerUnit_lcl = D2Common::INVENTORY::Inventory::GetItemByGridOffset(pInventory, 4);
            pAltWeapon = D2Common::INVENTORY::Inventory::GetItemByGridOffset(pInventory, 5);
            if (pEquippedWeapon == pPlayerUnit_lcl) {
              pPlayerUnit_lcl = pAltWeapon;
            }
            if (pPlayerUnit_lcl) {
              bIsWeaponType = D2Common::ITEMS::Items::ITEMSIsA(pPlayerUnit_lcl, ITEMTYPE_Weapon);
              if (bIsWeaponType) {
                bIsThrowable = D2Common::ITEMS::Items::GetTxtItemTypesThrowable(pPlayerUnit_lcl);
                if (bIsThrowable) {
                  bIsStackable = D2Common::ITEMS::Items::IsStackable(pPlayerUnit_lcl);
                  if (bIsStackable) {
                    nQuantity = D2Common::Stats::StatsEx::StatsGetCurrentStat(pPlayerUnit_lcl, UNITSTAT_quantity, 0);
                  }
                }
              }
            }
            break;
          }
        }
      }
    }

    DrawSkillLevel(nQuantity, nSkillIdSlot, nIconX);
}

void __fastcall DrawSkillIcon(short * pSkillId, int32_t nSlotIndex, int32_t nSkillId, GLOBALPALLETE nGlobalPaletteShift, int32_t nIconX, int32_t nIconY, int32_t bIsLeftHand) {
    DC6* pSkillArchive;
    uint32_t nSkillCharClass = D2Common::Skills::GetCharClassFromSkillId(*pSkillId);
    if (nSkillCharClass <= 6) {
      if (!pSpellsClassSkillicon[nSkillCharClass].pD2Archive) {
        pSpellsClassSkillicon[nSkillCharClass].pD2Archive = ui::ArchiveLoadOverlayImageUsedInGame(pSpellsClassSkillicon[nSkillCharClass].szSpelliconPath);
      }

      pSkillArchive = pSpellsClassSkillicon[nSkillCharClass].pD2Archive;
    } else {
      pSkillArchive = gpSpellSelSkillIconDC6;
    }

    int nSkill = *pSkillId;
    D2SkillsTxt* pSkillsTxt = nSkill >= 0 && nSkill < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillsCount ? &D2Common::ITEMS::Items::sgptDataTable->pTxtSkills[nSkill] : nullptr;
    if (!pSkillsTxt) {
      return;
    }

    int nSkillDesc = pSkillsTxt->skilldesc;
    D2SkillDescTxt* pSkillDescTxt = nSkillDesc >= 0 && nSkillDesc < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillDescSize ? &D2Common::ITEMS::Items::sgptDataTable->pTxtSkillDesc[nSkillDesc] : nullptr;
    if (!pSkillDescTxt) {
      return;
    }

    int nFrame = pSkillDescTxt->iconcel;
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX >= nIconX && nMouseX <= nIconX + 0x30) {
      nIconY = *(volatile int*)&nIconY;
      if (nMouseY >= nIconY - 0x30 && nMouseY <= nIconY) {
        if (!nGlobalPaletteShift) {
          nGlobalPaletteShift = 0;
        } else if (nGlobalPaletteShift == PALETTE_RED) {
          nGlobalPaletteShift = PALETTE_RED;
        } else {
          nGlobalPaletteShift = nGlobalPaletteShift == PALETTE_GOLD ? PALETTE_GOLD : PALETTE_RED;
        }
      }
    }

    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pSkillArchive;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = nFrame;
    D2gfx::D2GFX::DrawShiftedImage(&sGfxData, nIconX, nIconY, -1, DRAW_SOLID, nGlobalPaletteShift);
    if (bIsLeftHand) {
      sDrawKeyBindingsForLeftHand(nSlotIndex, pSkillId, nIconX, nIconY);
      DrawSkillLevel(nSkillId, nIconX, nIconY);
    } else {
      sDrawKeyBindingsForRightHand(nSlotIndex, pSkillId, nIconX, nIconY);
      DrawSkillLevel(nSkillId, nIconX, nIconY);
    }
}

static int32_t __stdcall sRegisterSkillSlot(int32_t nSlotX, int32_t bLeftHand, int32_t nGridY, D2SkillStrc * pSkill, int32_t nSlotIndex) {
    gSpellSelGridRegion.aSkillGrid[gSpellSelGridRegion.sGridIndex[0]] = nSlotX;
    gSpellSelGridRegion.aSkillGridRow2[gSpellSelGridRegion.sGridIndex[0]] = nSlotIndex;
    eD2Skills eSkillId = D2Common::Skills::GetSkillId(pSkill, ".\\UI\\spellsel.cpp", 0x23d);
    gSpellSelGridRegion.aLeftHandSlots[gSpellSelGridRegion.sGridIndex[0]] = eSkillId;
    D2Common::Skills::GetSkillData(pSkill, gSpellSelGridRegion.aRightHandSlots + gSpellSelGridRegion.sGridIndex[0], nullptr, nullptr, nullptr);
    *(uint32_t*)((char*)&gSpellSelGridRegion.sGridIndex + 1) = nGridY;
    gSpellSelGridRegion.sGridIndex[0]++;
    if (!bLeftHand) {
      nSlotX -= 0x30;
    } else {
      nSlotX += 0x30;
    }
    return nSlotX;
}

int __fastcall FindChargedSkill1(D2UnitStrc * pUnit, int32_t nTargetSkillId) {
    D2SkillsTxt* pSkillsTxt;
    int32_t nQuantity;
    if (!pUnit) {
      return 0;
    }

    D2SkillStrc* pSkill = D2Common::Units::GetFirstSkill(pUnit);
    while (pSkill && ((pSkillsTxt = D2Common::Skills::GetSkillsTxt(pSkill) , !pSkillsTxt || (nQuantity = D2Common::Skills::GetQuantity(pSkill) , nQuantity <= 0)) || pSkillsTxt->skill != nTargetSkillId)) {
      pSkill = D2Common::Skills::GetNext(pSkill);
    }

    return 0;
}

int __fastcall FindChargedSkill2(D2UnitStrc * pUnit, int32_t nTargetSkillId) {
    D2SkillsTxt* pSkillsTxt;
    int32_t nQuantity;
    if (!pUnit) {
      return 0;
    }

    D2SkillStrc* pSkill = D2Common::Units::GetFirstSkill(pUnit);
    while (pSkill && ((pSkillsTxt = D2Common::Skills::GetSkillsTxt(pSkill) , !pSkillsTxt || (nQuantity = D2Common::Skills::GetQuantity(pSkill) , nQuantity <= 0)) || pSkillsTxt->skill != nTargetSkillId)) {
      pSkill = D2Common::Skills::GetNext(pSkill);
    }

    return 0;
}

int __fastcall FindChargedSkill3(D2UnitStrc * pUnit, int32_t nTargetSkillId) {
    D2SkillsTxt* pSkillsTxt;
    int32_t nQuantity;
    if (!pUnit) {
      return 0;
    }

    D2SkillStrc* pSkill = D2Common::Units::GetFirstSkill(pUnit);
    while (pSkill && ((pSkillsTxt = D2Common::Skills::GetSkillsTxt(pSkill) , !pSkillsTxt || (nQuantity = D2Common::Skills::GetQuantity(pSkill) , nQuantity <= 0)) || pSkillsTxt->skill != nTargetSkillId)) {
      pSkill = D2Common::Skills::GetNext(pSkill);
    }

    return 0;
}

int __fastcall FindChargedSkill4(D2UnitStrc * pUnit, int32_t nTargetSkillId) {
    D2SkillsTxt* pSkillsTxt;
    int32_t nQuantity;
    if (!pUnit) {
      return 0;
    }

    D2SkillStrc* pSkill = D2Common::Units::GetFirstSkill(pUnit);
    while (pSkill && ((pSkillsTxt = D2Common::Skills::GetSkillsTxt(pSkill) , !pSkillsTxt || (nQuantity = D2Common::Skills::GetQuantity(pSkill) , nQuantity <= 0)) || pSkillsTxt->skill != nTargetSkillId)) {
      pSkill = D2Common::Skills::GetNext(pSkill);
    }

    return 0;
}

void __stdcall InputSpellSelectClick(D2UIMouseMsgStrc * pMsg) {
    if (!UNIT::Player::GetPlayerUnitUI()) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x3ba);
      exit(-1);
    }

    int nInitialMouseY = Cursor::GetMouseY();
    BOOL bHandled = FALSE;
    for (int i = 0; i < (int)_countof(gSpellSelGridRegion.aSkillGridRow2); i++) {
      int nSlotY = gSpellSelGridRegion.aSkillGridRow2[i];
      int nSlotX = gSpellSelGridRegion.aSkillGrid[i];
      int nMouseX = Cursor::GetMouseX();
      int nMouseY = Cursor::GetMouseY();
      if (nMouseX >= nSlotX && nMouseX <= nSlotX + 0x30 && nMouseY >= nSlotY - 0x30 && nMouseY <= nSlotY) {
        D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(UNIT::Player::GetPlayerUnitUI(), gSpellSelGridRegion.aLeftHandSlots[i], gSpellSelGridRegion.aRightHandSlots[i]);
        if (pSkill) {
          int nChargesLeft;
          if (D2Common::Skills::GetOwnerGUID(pSkill) != -1 && D2Common::Skills::GetSkillData(pSkill, nullptr, nullptr, nullptr, &nChargesLeft) && nChargesLeft <= 0) {
            if (ui::GetUIFlag(UI_SKILLSELECT)) {
              ui::SetUIFlag(UI_SKILLSELECT, UI_RESET, 0);
            }

            pMsg->dwResult = 0;
            pMsg->bHandled = 1;
            Storm::SMsgBreakHandlerChain(pMsg);
            return;
          }

          GAME::Msg::D2GSSendIntInt(0x3c, (gbSpellSelMouseHandFlag ? 0x80000000 : 0) + gSpellSelGridRegion.aLeftHandSlots[i], gSpellSelGridRegion.aRightHandSlots[i]);
          ui::SetUIFlag(UI_SKILLSELECT, UI_RESET, 0);
          gbSpellSelMouseHandFlag = 0;
          bHandled = TRUE;
          GAME::Game::UIResetInputState();
        }
      }
    }

    if (nInitialMouseY <= Inv::ScreenSizeY - 0x31 && !bHandled && ui::GetUIFlag(UI_SKILLSELECT)) {
      ui::SetUIFlag(UI_SKILLSELECT, UI_RESET, 0);
    }

    pMsg->dwResult = 0;
    pMsg->bHandled = 1;
    Storm::SMsgBreakHandlerChain(pMsg);
}

static void __stdcall ClearSkillBinding(short * pSkillId, int32_t nChargesLeft) {
    int nByteOffset;
    int nSlotMsgKey;
    int* pSlotSkillId = gSpellSelGridRegion.aLeftHandSlots;
    do {
      if (*pSlotSkillId == (int)*pSkillId) {
        nSlotMsgKey = 0xffff;
        nByteOffset = 0;
        do {
          if (gSpellSelectionSkillIDs[nByteOffset] == *pSlotSkillId && nChargesLeft <= 0) {
            gSpellSelectionSkillIDs[nByteOffset] = -1;
            gSpellSelRightSkillBindings[nByteOffset] = -1;
            gSpellSelLeftSkillBindings[nByteOffset] = -1;
            GAME::Msg::D2GSSendIntInt(0x51, nSlotMsgKey, -1);
          }

          nSlotMsgKey += 0x10000;
          nByteOffset++;
        } while (nSlotMsgKey < 0x10ffff);
      }

      pSlotSkillId++;
    } while ((intptr_t)pSlotSkillId < (intptr_t)((char*)(gSpellSelGridRegion.aLeftHandSlots + _countof(gSpellSelGridRegion.aLeftHandSlots))));
}

void __stdcall ClearChargedSkillBindings() {
    D2SkillsTxt* pSkillsTxt;
    int32_t nLine;
    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    D2SkillStrc* pSkill = D2Common::Units::GetFirstSkill(pUnit);
    if (!pSkill) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x47d);
      exit(-1);
    }

    do {
      pSkillsTxt = D2Common::Skills::GetSkillsTxt(pSkill);
      if (pSkillsTxt->aFlagBytes[4] & (uint8_t)Fog::BitBuffer::gadwBitMasks[4]) {
        nLine = D2Common::Skills::GetQuantity(pSkill);
        ClearSkillBinding(&pSkillsTxt->skill, nLine);
      }

      pSkill = D2Common::Skills::GetNext(pSkill);
    } while (pSkill);
}

void __fastcall HandleSkillSelection(int32_t nSlotIndex) {
    int nMouseY;
    int nSlotScreenY;
    int nSlotScreenX;
    int32_t nSkillSlotValue;
    for (int i = 0; i < (int)_countof(gSpellSelGridRegion.aSkillGridRow2); i++) {
      int nMouseX;
      nSlotScreenY = gSpellSelGridRegion.aSkillGridRow2[i];
      nSlotScreenX = gSpellSelGridRegion.aSkillGrid[i];
      nMouseX = Cursor::GetMouseX();
      nMouseY = Cursor::GetMouseY();
      if (nMouseX >= nSlotScreenX && nMouseX <= nSlotScreenX + 0x30 && nMouseY >= nSlotScreenY - 0x30 && nMouseY <= nSlotScreenY) {
        if (gSpellSelectionSkillIDs[nSlotIndex] != -1) {
          GAME::Msg::D2GSSendIntInt(0x51, nSlotIndex * 0x10000 + 0xffff, -1);
        }

        nSlotScreenY = gSpellSelGridRegion.aLeftHandSlots[i];
        gSpellSelectionSkillIDs[nSlotIndex] = nSlotScreenY;
        if (!gbSpellSelMouseHandFlag) {
          gSpellSelRightSkillBindings[nSlotIndex] = 0;
        } else {
          gSpellSelRightSkillBindings[nSlotIndex] = 1;
        }

        nSkillSlotValue = gSpellSelGridRegion.aRightHandSlots[i];
        gSpellSelLeftSkillBindings[nSlotIndex] = nSkillSlotValue;
        GAME::Msg::D2GSSendIntInt(0x51, nSlotIndex * 0x10000 + (gSpellSelRightSkillBindings[nSlotIndex] ? 0x8000 : 0) + nSlotScreenY, nSkillSlotValue);
        nSlotScreenY = 0;
        nSlotScreenX = 0xffff;
        do {
          if (gSpellSelectionSkillIDs[nSlotIndex] == gSpellSelectionSkillIDs[nSlotScreenY] && gSpellSelLeftSkillBindings[nSlotIndex] == gSpellSelLeftSkillBindings[nSlotScreenY] && nSlotIndex != nSlotScreenY) {
            gSpellSelectionSkillIDs[nSlotScreenY] = -1;
            gSpellSelRightSkillBindings[nSlotScreenY] = -1;
            gSpellSelLeftSkillBindings[nSlotScreenY] = -1;
            GAME::Msg::D2GSSendIntInt(0x51, nSlotScreenX, -1);
          }

          nSlotScreenX += 0x10000;
          nSlotScreenY++;
        } while (nSlotScreenX < 0x10ffff);
      }
    }
}

static int sIsSkillSlotValid(int32_t nSlot) {
    int nChargesLeft;
    if (gSpellSelectionSkillIDs[nSlot] == -1) {
      return 0;
    }

    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    if (!pUnit) {
      return 0;
    }

    D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(pUnit, gSpellSelectionSkillIDs[nSlot], gSpellSelLeftSkillBindings[nSlot]);
    if (!pSkill) {
      return 0;
    }

    int32_t nOwnerGUID = D2Common::Skills::GetOwnerGUID(pSkill);
    if (nOwnerGUID == -1) {
      return 1;
    }

    BOOL bHasSkillData = D2Common::Skills::GetSkillData(pSkill, nullptr, nullptr, nullptr, &nChargesLeft);
    if (!(bHasSkillData && nChargesLeft <= 0)) {
      return 1;
    }

    return 0;
}

void __fastcall ActivateSkillSlot(int32_t nSlot) {
    if (gSpellSelectionSkillIDs[nSlot] == -1) {
      return;
    }

    int bIsValid = sIsSkillSlotValid(nSlot);
    if (!bIsValid) {
      return;
    }

    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    gbSpellSelActiveRightSkillSlot = nSlot;
    GAME::Msg::D2GSSendIntInt(0x3c, (gSpellSelRightSkillBindings[nSlot] ? 0x80000000 : 0) + gSpellSelectionSkillIDs[nSlot], gSpellSelLeftSkillBindings[nSlot]);
    if (gSpellSelRightSkillBindings[nSlot]) {
      D2Common::Skills::SelectSkillLeft(pUnit, gSpellSelectionSkillIDs[nSlot], gSpellSelLeftSkillBindings[nSlot]);
      return;
    }

    D2Common::Skills::SelectSkillRight(pUnit, gSpellSelectionSkillIDs[nSlot], gSpellSelLeftSkillBindings[nSlot]);
}

void __fastcall SetSkillSlot(int32_t nSlotIndex, int32_t nSkillId, int32_t nRightHandBinding, int32_t nOwnerGUID) {
    gSpellSelectionSkillIDs[nSlotIndex] = nSkillId;
    gSpellSelRightSkillBindings[nSlotIndex] = nRightHandBinding;
    gSpellSelLeftSkillBindings[nSlotIndex] = nOwnerGUID;
}

void __fastcall DrawSkillRequirementTooltip(short * pwSkillId, int32_t bMouseOverIn, uint32_t nChargeCount, int32_t nScreenX, int32_t nBoxBottomY) {
    uint16_t wszTooltip[256];
    char szNumBuf[12];
    uint16_t wszNumBuf[10];
    short int* pSkillId = pwSkillId;
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX < nScreenX || nMouseX > nScreenX + 0x30 || nMouseY < nBoxBottomY - 0x30 || nMouseY > nBoxBottomY) {
      bMouseOverIn = 1;
    } else if (bMouseOverIn != 1) {
      bMouseOverIn = 0;
    }

    nMouseX = Cursor::GetMouseX();
    nMouseY = Cursor::GetMouseY();
    if (!(nMouseX >= nScreenX && nMouseX <= nScreenX + 0x30 && nMouseY >= nBoxBottomY - 0x30 && nMouseY <= nBoxBottomY)) {
      return;
    }

    uint16_t* pWszSep = D2Lang::StrTable::strtable::GetLocaleString(0xf9e);
    for (nMouseX = 0; nMouseX < (int)_countof(wszTooltip); nMouseX++) {
      wszTooltip[nMouseX] = L'\0';
    }

    uint16_t wStatName2Idx = SkillDesc::GetStatNameString((int)*pSkillId, 0);
    uint16_t wStatName1Idx = SkillDesc::GetStatNameString((int)*pSkillId, 1);
    uint16_t* pWszStr = D2Lang::StrTable::strtable::GetLocaleString(wStatName1Idx);
    D2Lang::Unicode::UNISYS::strcpy(wszTooltip, pWszStr);
    D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, pWszSep);
    pWszStr = D2Lang::StrTable::strtable::GetLocaleString(0x105c);
    D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, pWszStr);
    pWszStr = D2Lang::StrTable::strtable::GetLocaleString(0xf9d);
    D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, pWszStr);
    wszNumBuf[0] = L'\0';
    wszNumBuf[1] = 0;
    wszNumBuf[2] = 0;
    wszNumBuf[3] = 0;
    wszNumBuf[4] = 0;
    wszNumBuf[5] = 0;
    wszNumBuf[6] = 0;
    wszNumBuf[7] = 0;
    wszNumBuf[8] = 0;
    wszNumBuf[9] = 0;
    wsprintfA(szNumBuf, "%i", nChargeCount);
    D2Lang::toUnicode(wszNumBuf, szNumBuf, _countof(wszNumBuf) - 1);
    D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, wszNumBuf);
    D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, pWszSep);
    pWszStr = D2Lang::StrTable::strtable::GetLocaleString(wStatName2Idx);
    D2Lang::Unicode::UNISYS::toUnicode(wszTooltip, pWszStr);
    D2Win::Src::D2WinFont::TextTooltipSetAttributes(wszTooltip, nScreenX, nBoxBottomY - 0x32, bMouseOverIn, 1);
}

void __fastcall DrawSkillGrid(D2UnitStrc * pUnit, int32_t nGridStartX, BOOL bWeaponSwap, BOOL bShowTooltips, BOOL bChargedOnly) {

    int nCurY = Inv::ScreenSizeY - 0x56;
    int nLastRow = 0;
    const int nXStep = bWeaponSwap ? 0x30 : -0x30;
    uint8_t aListPoolSeen[0x100];
    memset(aListPoolSeen, 0, sizeof(aListPoolSeen));
    for (int nRow = 0; nRow < 5; ++nRow) {
      int nCurX = nGridStartX;
      D2SkillStrc* pNextSkill;
      for (D2SkillStrc* pCurSkill = D2Common::Units::GetFirstSkill(pUnit); pCurSkill; pCurSkill = pNextSkill) {
        pNextSkill = D2Common::Skills::GetNext(pCurSkill);
        D2SkillsTxt* pSkillsTxt = D2Common::Skills::GetSkillsTxt(pCurSkill);
        if (!pSkillsTxt) {
          continue;
        }
        int nSkillId = pSkillsTxt->skill;
        D2SkillsTxt* pSkillsTxt2 = nSkillId >= 0 && nSkillId < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillsCount ? D2Common::ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
        D2SkillDescTxt* pSkillDescTxt = nullptr;
        if (pSkillsTxt2) {
          int nDescId = pSkillsTxt2->skilldesc;
          pSkillDescTxt = nDescId >= 0 && nDescId < D2Common::ITEMS::Items::sgptDataTable->nTxtSkillDescSize ? D2Common::ITEMS::Items::sgptDataTable->pTxtSkillDesc + nDescId : nullptr;
        }
        if (!pSkillDescTxt) {
          continue;
        }
        if (bWeaponSwap && !(pSkillsTxt->aFlagBytes[3] & Fog::BitBuffer::gadwBitMasks[6])) {
          continue;
        }
        if (pSkillsTxt->aFlagBytes[0] & Fog::BitBuffer::gadwBitMasks[4]) {
          continue;
        }
        if (D2Common::Skills::GetFlags(pCurSkill) & 8) {
          continue;
        }
        int32_t nOwnerGUID = -1;
        int32_t nChargesLeft = 0;
        int32_t nChargeQty = 0;
        BOOL bIsCharged = D2Common::Skills::GetSkillData(pCurSkill, &nOwnerGUID, nullptr, nullptr, &nChargesLeft);
        if (!bWeaponSwap && !bIsCharged) {
          nChargeQty = D2Common::Skills::GetQuantity(pCurSkill);
          if (nChargeQty > 0 && (pSkillsTxt->aFlagBytes[4] & Fog::BitBuffer::gadwBitMasks[4])) {
            bIsCharged = 1;
          }
        }
        if (nRow < 4) {
          if (bIsCharged) {
            continue;
          }
          if (nRow != pSkillDescTxt->ListRow) {
            continue;
          }
        } else if (!bIsCharged) {
          continue;
        }

        GLOBALPALLETE nPalette;
        const int32_t nCanUse = UNIT::PlrSkills::CanUseSkillCheck(pUnit, pCurSkill);
        if (nCanUse) {
          nPalette = nCanUse == 6 ? PALETTE_GOLD : (GLOBALPALLETE)(PALETTE_GOLD - 3);
        } else {
          nPalette = (GLOBALPALLETE)0;
        }
        if (nLastRow < nRow) {
          nCurY -= 0x30;
          nLastRow = nRow;
        }
        if (pSkillDescTxt->ListPool > 0 && pSkillDescTxt->ListPool < 0x100) {
          if (aListPoolSeen[pSkillDescTxt->ListPool] > 0) {
            continue;
          }
          aListPoolSeen[pSkillDescTxt->ListPool] = 1;
        }
        if (!bShowTooltips) {
          if (!bChargedOnly) {
            SpellSel::DrawSkillIcon(&pSkillsTxt->skill, nOwnerGUID, nChargesLeft, nPalette, nCurX, nCurY, bWeaponSwap);
          }
          nCurX = sRegisterSkillSlot(nCurX, bWeaponSwap, nPalette, pCurSkill, nCurY);
        } else {
          if (!nChargeQty) {
            DrawSkillTooltip(&pSkillsTxt->skill, nPalette, D2Common::Skills::GetSkillLevel(pUnit, pCurSkill, 1), nChargesLeft, nCurX, nCurY);
          } else {
            DrawSkillRequirementTooltip(&pSkillsTxt->skill, nPalette, nChargeQty, nCurX, nCurY);
          }
          nCurX += nXStep;
        }
        switch (nRow) {
          case 1:
            break;
          case 2:
            break;
          case 3:
            break;
          case 4:
            break;
        }
      }
    }
}

void __fastcall CycleRightHandSkills(int32_t nSteps) {
    uint32_t bPlayerDead = UNIT::Player::IsPlayerDead();
    if (bPlayerDead) {
      return;
    }

    int nDir = nSteps > 0 ? 1 : -1;
    if (nSteps < 0) {
      nSteps = -nSteps;
    }
    if (!nSteps) {
      return;
    }

    int32_t nFoundSlot = -1;
    int nCurSlot = gbSpellSelActiveRightSkillSlot + nDir;
    for (int nSearchCount = 0; nSearchCount < 0x10; nSearchCount++) {
      if (nCurSlot < 0) {
        nCurSlot = 0xf;
      } else if (nCurSlot >= 0x10) {
        nCurSlot = 0;
      }

      if (gSpellSelectionSkillIDs[nCurSlot] != -1 && !gSpellSelRightSkillBindings[nCurSlot] && sIsSkillSlotValid(nCurSlot)) {
        nFoundSlot = nCurSlot;
        if (--nSteps == 0) {
          break;
        }
      }

      nCurSlot += nDir;
    }

    if (nFoundSlot == -1) {
      return;
    }

    ActivateSkillSlot(nFoundSlot);
}

void __stdcall DrawAllSkillGrids() {
    int nStartX;
    BOOL bIsLeftHand;
    BOOL bIsWeaponSwap;
    BOOL bShowTooltips;
    memset(&gSpellSelGridRegion, 0, sizeof(gSpellSelGridRegion));
    int32_t* pSlotPtr;
    pSlotPtr = gSpellSelGridRegion.aRightHandSlots;
    for (nStartX = 0x3c; nStartX; nStartX--) {
      *pSlotPtr = -1;
      pSlotPtr++;
    }

    if (!!gbSpellSelMouseHandFlag) {
      bIsLeftHand = 0;
      bShowTooltips = 0;
      bIsWeaponSwap = 1;
      gSpellSelGridRegion.sGridIndex[0] = 0;
      DrawSkillGrid(UNIT::Player::GetPlayerUnitUI(), 0x50, bIsWeaponSwap, bShowTooltips, bIsLeftHand);
      if (!gbSpellSelMouseHandFlag) {
        goto draw_right_grid_icons;
      }
    } else {
      draw_right_grid_icons:
      bIsLeftHand = 0;
      bShowTooltips = 0;
      bIsWeaponSwap = 0;
      gSpellSelGridRegion.sGridIndex[0] = 0;
      DrawSkillGrid(UNIT::Player::GetPlayerUnitUI(), ui::ScreenSizeX - 0x80, bIsWeaponSwap, bShowTooltips, bIsLeftHand);
      if (!gbSpellSelMouseHandFlag) {
        goto draw_right_grid_tooltips;
      }
    }

    DrawSkillGrid(UNIT::Player::GetPlayerUnitUI(), 0x50, 1, 1, 0);
    if (gbSpellSelMouseHandFlag) {
      return;
    }

    draw_right_grid_tooltips:
    bIsLeftHand = 0;
    bShowTooltips = 1;
    bIsWeaponSwap = 0;
    DrawSkillGrid(UNIT::Player::GetPlayerUnitUI(), ui::ScreenSizeX - 0x80, bIsWeaponSwap, bShowTooltips, bIsLeftHand);
}

void __stdcall ClearWaitingForSkillFlag2() {
    BooleanWaitingForSkillingMaybe = 0;
}

int __stdcall IsWaitingForSkill() {
    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    if (pUnit) {
      BOOL eState = D2Common::DATATBLS::ItemStats::StatsGetState(pUnit, STATE_uninterruptable);
      if (!eState) {
        return BooleanWaitingForSkillingMaybe;
      }

      return 1;
    } else {
      return BooleanWaitingForSkillingMaybe;
    }
}

void __stdcall ArchiveLoadSpellsClassSkilltree() {
    if (!pSpellsClassSkilltree[nD2PlayerClassID].szSpelliconPath) {
      Fog::Src::ErrorManager::UnrecoverableInternalErrorHalt("", Fog::Src::ErrorManager::GetInstructionPointer(), 0x88);
      exit(-1);
    }

    DC6* pArchive = ui::ArchiveLoadOverlayImageUsedInGame(pSpellsClassSkilltree[nD2PlayerClassID].szSpelliconPath);
    pSpellsClassSkilltree[nD2PlayerClassID].pD2Archive = pArchive;
}

void __stdcall FreeSkilltreeGraphic() {
    if (!pSpellsClassSkilltree[nD2PlayerClassID].pD2Archive) {
      return;
    }

    Core::Archive::DC6FreeAndDelete(pSpellsClassSkilltree[nD2PlayerClassID].pD2Archive);
    pSpellsClassSkilltree[nD2PlayerClassID].pD2Archive = 0;
}

static int32_t sGetSkillTreeRowOffset(char cSkillRow) {
    if (cSkillRow == '\x01') {
      return Inv::gnPanelOffsetY - 0x1a2 + Inv::ScreenSizeY;
    }
    if (cSkillRow == '\x02') {
      return Inv::gnPanelOffsetY - 0x15e + Inv::ScreenSizeY;
    }
    if (cSkillRow == '\x03') {
      return Inv::gnPanelOffsetY - 0x11a + Inv::ScreenSizeY;
    }
    if (cSkillRow == '\x04') {
      return Inv::gnPanelOffsetY - 0xd6 + Inv::ScreenSizeY;
    }
    if (cSkillRow == '\x05') {
      return Inv::gnPanelOffsetY - 0x91 + Inv::ScreenSizeY;
    }
    if (cSkillRow == '\x06') {
      return Inv::gnPanelOffsetY - 0x4d + Inv::ScreenSizeY;
    }

    return 0;
}

static inline int32_t sGetSkillTreeColumnOffset(char cSkillColumn) {
    if (cSkillColumn == '\x01') {
      return ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x131;
    }
    if (cSkillColumn == '\x02') {
      return ui::ScreenSizeX - Inv::gnPanelOffsetX - 0xec;
    }
    if (cSkillColumn == '\x03') {
      return ui::ScreenSizeX - Inv::gnPanelOffsetX - 0xa7;
    }

    return 0;
}

static inline void __stdcall DrawTabHeader(uint16_t * pThis, int32_t nYOffset) {
    const int nTextY = Inv::gnPanelOffsetY + Inv::ScreenSizeY + nYOffset - 0x1e0;
    ui::DrawTextCentered(WindowSizeX - Inv::gnPanelOffsetX - 0x5a, nTextY, WindowSizeX - Inv::gnPanelOffsetX, pThis, 0);
}

void __stdcall DrawSkilltreeBackground(DC6 * pDC6, int32_t nSkillTreeTab) {
    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pDC6;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = 0;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x140, Inv::gnPanelOffsetY - 0xe0 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 1;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x40, Inv::gnPanelOffsetY - 0xe0 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 2;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x140, Inv::gnPanelOffsetY - 0x30 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = 3;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x40, Inv::gnPanelOffsetY - 0x30 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    int nBaseFrame = nSkillTreeTab * 4;
    sGfxData.nFrameNumber = nBaseFrame;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x140, Inv::gnPanelOffsetY - 0xe0 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = nBaseFrame + 1;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x40, Inv::gnPanelOffsetY - 0xe0 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = nBaseFrame + 2;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x140, Inv::gnPanelOffsetY - 0x30 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
    sGfxData.nFrameNumber = nBaseFrame + 3;
    D2gfx::D2GFX::DrawImage(&sGfxData, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x40, Inv::gnPanelOffsetY - 0x30 + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
}

void __stdcall DrawSkillsWindowII() {
    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1083), 0x19);
    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1084), 0x25);
    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1085), 0x31);
    if (nD2PlayerClassID == CLASS_AMAZON) {
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1088), 0x96);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1089), 0xa2);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1086), 0xae);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108a), 0x102);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108b), 0x10e);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1086), 0x11a);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108c), 0x167);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108d), 0x173);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1086), 0x17f);
      return;
    }
    if (nD2PlayerClassID == CLASS_PALADIN) {
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108e), 0x9c);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108f), 0xa8);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1090), 0x108);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x108f), 0x114);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1091), 0x172);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1086), 0x17e);
      return;
    }
    if (nD2PlayerClassID == CLASS_NECROMANCER) {
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1092), 0x9c);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1087), 0xa8);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1093), 0x102);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1094), 0x10e);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1087), 0x11a);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1095), 0x178);
      return;
    }
    if (nD2PlayerClassID == CLASS_BARBARIAN) {
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1096), 0xa2);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1097), 0x108);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1098), 0x114);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1097), 0x172);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1086), 0x17e);
      return;
    }
    if (nD2PlayerClassID == CLASS_SORCERESS) {
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1099), 0x9c);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1087), 0xa8);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x109a), 0x108);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1087), 0x114);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x109b), 0x172);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x1087), 0x17e);
      return;
    }
    if (nD2PlayerClassID == CLASS_ASSASSIN) {
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57f4), 0x96);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57f5), 0xa2);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57f2), 0x108);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57f3), 0x114);
      DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57f1), 0x172);
      return;
    }
    if (nD2PlayerClassID != CLASS_DRUID) {
      return;
    }

    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57f0), 0xa2);
    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57ee), 0x108);
    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57ef), 0x114);
    DrawTabHeader(D2Lang::StrTable::strtable::GetLocaleString(0x57ed), 0x172);
}

void __stdcall GetColorFromPaletteCThunk() {
    gnSpellSelTabHighlightColor = D2Win::Src::D2WinPalette::GetColorFromCurrentPallete(0, 0, 0);
}

void __stdcall DrawTabHighlight(int32_t nCurrentTab) {
    const int nCurMouseX = Cursor::GetMouseX();
    const int nCurMouseY = Cursor::GetMouseY();
    BOOL bTabHovered = FALSE;
    BOOL bBottomTabHovered = FALSE;
    BOOL bMiddleTabHovered = FALSE;
    BOOL bTopTabHovered = FALSE;
    int nHighlightY = 0;

recompute:
    gnSpellSelTabHighlightColor = D2Win::Src::D2WinPalette::GetColorFromCurrentPallete(0, 0, 0);
    if (nCurMouseX >= ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x59 && nCurMouseX <= ui::ScreenSizeX - Inv::gnPanelOffsetX + 1) {
      if (nCurrentTab == 1) {
        if (nCurMouseY <= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x9c && nCurMouseY >= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x108) {
          bMiddleTabHovered = TRUE;
          if (nCurrentTab != 1) goto recompute;
          goto middle_tab;
        } else if (nCurMouseY <= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x108 && nCurMouseY >= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x174) {
        top_tab:
          bTopTabHovered = TRUE;
          nHighlightY = Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x174;
          bTabHovered = TRUE;
          goto draw;
        }
        if (nCurrentTab != 1) goto recompute;
        goto draw;
      } else if (nCurrentTab == 2) {
        if (nCurMouseY <= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x108 && nCurMouseY >= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x174) {
          goto top_tab;
        } else if (nCurMouseY <= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x30 && nCurMouseY >= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x9c) {
          bBottomTabHovered = TRUE;
          if (nCurrentTab != 2) goto recompute;
          goto bottom_tab;
        }
      } else if (nCurrentTab == 3) {
        if (nCurMouseY <= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x9c && nCurMouseY >= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x108) {
          bMiddleTabHovered = TRUE;
        middle_tab:
          nHighlightY = Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x108;
          bTabHovered = TRUE;
          goto draw;
        } else if (nCurMouseY <= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x30 && nCurMouseY >= Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x9c) {
          bBottomTabHovered = TRUE;
        bottom_tab:
          nHighlightY = Inv::gnPanelOffsetY + Inv::ScreenSizeY - 0x9c;
          bTabHovered = TRUE;
          goto draw;
        }
      }
    }

draw:
    D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
    if (!bTabHovered) {
      return;
    }

    Engine::Gfx::DrawSolidRectExBySize(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x59, nHighlightY + 5, 0x5a, 0x14, (uint32_t)gnSpellSelTabHighlightColor, DRAW_DARKERSOLID);
    if (bBottomTabHovered) {
      ui::DrawTextCentered(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x59, nHighlightY + 0x14, 0x5a, D2Lang::StrTable::strtable::GetLocaleString(0x1082), 0);
    }
    if (bMiddleTabHovered) {
      ui::DrawTextCentered(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x59, nHighlightY + 0x14, 0x5a, D2Lang::StrTable::strtable::GetLocaleString(0x1081), 0);
    }
    if (bTopTabHovered) {
      ui::DrawTextCentered(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x59, nHighlightY + 0x14, 0x5a, D2Lang::StrTable::strtable::GetLocaleString(0x1080), 0);
    }
}

void __stdcall SkilltreeDrawBackground() {
    static int gaSpellSelTabHighlightX[21] = {
    0x0,
    -0x95,
    -0xdc,
    -0x131,
    -0x131,
    -0x131,
    -0x95,
    -0x131,
    -0x95,
    -0x131,
    -0x131,
    -0xdc,
    -0x131,
    -0x95,
    -0x131,
    -0x95,
    -0x95,
    -0x95,
    -0x95,
    -0xdc,
    -0x95
};

    D2GfxDataStrc sGfxData;
    int nTabHighlightX = gaSpellSelTabHighlightX[nSkillTreeActiveTab + (uint32_t)nD2PlayerClassID * 3];
    if (nTabHighlightX == -0x95) {
      gnSkillTreeHighlightIndex = 1;
    } else if (nTabHighlightX == -0xdc) {
      gnSkillTreeHighlightIndex = 2;
    } else if (nTabHighlightX == -0x131) {
      gnSkillTreeHighlightIndex = 3;
    }

    nTabHighlightX += ui::ScreenSizeX - Inv::gnPanelOffsetX;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = ui::GetBuySellBtnDC6();
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = gbSpellSelSkillTreeBackground != 0 ? 11 : 10;
    D2gfx::D2GFX::DrawImage(&sGfxData, nTabHighlightX, Inv::gnPanelOffsetY - 0x3f + Inv::ScreenSizeY, -1, DRAW_SOLID, nullptr);
}

static BOOL __stdcall sSkilltreeIsMouseOnSkillNode(int32_t nNodeScreenX, int32_t nNodeScreenY, int32_t nHitWidth, int32_t nHitHeight) {
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    if (nMouseX >= nNodeScreenX && nMouseX <= nNodeScreenX + nHitWidth && nMouseY >= nNodeScreenY - nHitHeight && nMouseY <= nNodeScreenY) {
      return 1;
    }

    return 0;
}

void __stdcall SkilltreeDrawSkillTree() {
    int nMouseX;
    int nMouseY;
    BOOL nScreenY;
    int nScreenX;
    int nTooltipY;
    if (gnSkillTreeHighlightIndex == 1) {
      nTooltipY = Inv::gnPanelOffsetY - 0x3f + Inv::ScreenSizeY;
      nScreenX = ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x95;
      nMouseX = Cursor::GetMouseX();
      nMouseY = Cursor::GetMouseY();
      if (nMouseX < nScreenX || nMouseX > nScreenX + 0x22 || nMouseY < nTooltipY - 0x22 || nMouseY > nTooltipY) {
        return;
      }

      D2Win::Src::D2WinFont::TextTooltipSetAttributes(D2Lang::StrTable::strtable::GetLocaleString(0x1030), ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x86, Inv::gnPanelOffsetY - 0x62 + Inv::ScreenSizeY, 0, 1);
    } else if (gnSkillTreeHighlightIndex == 2) {
      nTooltipY = Inv::gnPanelOffsetY - 0x3f + Inv::ScreenSizeY;
      nScreenX = ui::ScreenSizeX - Inv::gnPanelOffsetX - 0xdc;
      nMouseX = Cursor::GetMouseX();
      nMouseY = Cursor::GetMouseY();
      if (nMouseX < nScreenX || nMouseX > nScreenX + 0x22 || nMouseY < nTooltipY - 0x22 || nMouseY > nTooltipY) {
        return;
      }

      D2Win::Src::D2WinFont::TextTooltipSetAttributes(D2Lang::StrTable::strtable::GetLocaleString(0x1030), ui::ScreenSizeX - Inv::gnPanelOffsetX - 0xcd, Inv::gnPanelOffsetY - 0x62 + Inv::ScreenSizeY, 0, 1);
    } else {
      if (gnSkillTreeHighlightIndex != 3) {
        return;
      }

      nScreenY = sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x131, Inv::gnPanelOffsetY - 0x3f + Inv::ScreenSizeY, 0x22, 0x22);
      if (!nScreenY) {
        return;
      }

      D2Win::Src::D2WinFont::TextTooltipSetAttributes(D2Lang::StrTable::strtable::GetLocaleString(0x1030), ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x122, Inv::gnPanelOffsetY - 0x62 + Inv::ScreenSizeY, 0, 1);
    }

}

void __stdcall InputSkillTreeLeftClick(D2UIMouseMsgStrc * pMsg) {
    int nClickX = pMsg->uLParam.sMousePos.nMouseX;
    int nClickY = pMsg->uLParam.sMousePos.nMouseY;
    if (Panel::CalcBeltSlotIndex(pMsg)) {
      return;
    }

    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    if (!pPlayer) {
      return;
    }

    uint32_t nClassId = UnitGetClass(pPlayer);
    if (nClickY > Inv::ScreenSizeY - 0x30) {
      return;
    }

    if (!gnSpellSelSkillTreeClickY) {
      GAME::Game::ClearQueuedClicks();
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    if (nClickX > ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x140 && nClickX < ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x58) {
      if (D2Common::Stats::StatsEx::GetUnitStat(pPlayer, UNITSTAT_newskills, 0) <= 0) {
        for (int i = 0; i < D2Common::Skills::AmountOfSkillsByClassId(nClassId); i++) {
          eD2Skills eSkill = D2Common::Skills::GetClassSkillByIndex(nClassId, i);
          D2SkillsTxt* pSkillTxt = D2Common::Skills::GetLine(eSkill);
          if (!pSkillTxt) {
            continue;
          }

          D2SkillDescTxt* pSkillDesc = D2Common::Skills::GetSkillDescription(eSkill);
          if (!pSkillDesc) {
            continue;
          }

          if (nSkillTreeActiveTab == pSkillDesc->skillpage) {
            int32_t nRowY = sGetSkillTreeRowOffset(pSkillDesc->skillrow);
            if (nClickY > nRowY - 0x30 && nClickY < nRowY) {
              int32_t nColumnX = sGetSkillTreeColumnOffset(pSkillDesc->skillcolumn);
              if (nClickX > nColumnX && nClickX < nColumnX + 0x30 && !gaSpellSelSkillTreeState[i] && !(pSkillTxt->aFlagBytes[0] & (uint8_t)Fog::BitBuffer::gadwBitMasks[4])) {
                GAME::Msg::D2GSSendIntInt(0x3c, (int)pSkillTxt->skill, -1);
                ui::SetUIFlag(UI_SKILLTREE, UI_RESET, 0);
                continue;
              }
            }
          }

          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
          Storm::SMsgBreakHandlerChain(pMsg);
        }

        pMsg->bHandled = 1;
        pMsg->dwResult = 0;
        Storm::SMsgBreakHandlerChain(pMsg);
      }
    }

    if (nClickX >= ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x58) {
      if (nClickX <= ui::ScreenSizeX - Inv::gnPanelOffsetX) {
        int nPrevTab = nSkillTreeActiveTab;
        if (nClickY > Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x174 && nClickY < Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x109) {
          nSkillTreeActiveTab = 3;
        }
        if (nClickY > Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x108 && nClickY < Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x9d) {
          nSkillTreeActiveTab = 2;
        }
        if (nClickY > Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x9c && nClickY < Inv::ScreenSizeY - 0x31) {
          nSkillTreeActiveTab = 1;
        }
        if (nSkillTreeActiveTab != nPrevTab) {
          Sound::SoundPlaySound(SOUND_CURSOR_SWITCH, nullptr, 0, 0, 0);
        }
      }

      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
    }

    if (gnSkillTreeHighlightIndex == 1) {
      if (sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x95, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x3f, 0x22, 0x22)) {
        Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
        gbSpellSelSkillTreeBackground = 1;
      }
    } else if (gnSkillTreeHighlightIndex == 2) {
      if (sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0xdc, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x3f, 0x22, 0x22)) {
        Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
        gbSpellSelSkillTreeBackground = 1;
      }
    } else if (gnSkillTreeHighlightIndex == 3) {
      if (sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x131, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x3f, 0x22, 0x22)) {
        Sound::SoundPlaySound(SOUND_CURSOR_BUTTON_CLICK, nullptr, 0, 0, 0);
        gbSpellSelSkillTreeBackground = 1;
      }
    }

    if (nClickX > ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x140 && nClickX < ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x58) {
      if (D2Common::Stats::StatsEx::GetUnitStat(pPlayer, UNITSTAT_newskills, 0) > 0) {
        for (int i = 0; i < D2Common::Skills::AmountOfSkillsByClassId(nClassId); i++) {
          eD2Skills eSkill = D2Common::Skills::GetClassSkillByIndex(nClassId, i);
          if (!D2Common::Skills::GetLine(eSkill)) {
            continue;
          }

          D2SkillDescTxt* pSkillDesc = D2Common::Skills::GetSkillDescription(eSkill);
          if (!pSkillDesc) {
            continue;
          }
          if (nSkillTreeActiveTab != pSkillDesc->skillpage) {
            continue;
          }

          int32_t nRowY = sGetSkillTreeRowOffset(pSkillDesc->skillrow);
          if (nClickY <= nRowY - 0x30 || nClickY >= nRowY) {
            continue;
          }

          int32_t nColumnX = sGetSkillTreeColumnOffset(pSkillDesc->skillcolumn);
          if (nClickX <= nColumnX || nClickX >= nColumnX + 0x30 || gaSpellSelSkillTreeState[i]) {
            continue;
          }

          gaSpellSelSkillTreeState[i] = 1;
          gbSpellSelSkillTreeNodeHovered[i] = 3;
          Cursor::UIHandleCursorMouseMove(pMsg);
          pMsg->bHandled = 1;
          pMsg->dwResult = 0;
          Sound::SoundPlaySound(SOUND_CURSOR_POINT_DROP, nullptr, 0, 0, 0);
          Storm::SMsgBreakHandlerChain(pMsg);
          return;
        }

        pMsg->bHandled = 1;
        pMsg->dwResult = 0;
        Storm::SMsgBreakHandlerChain(pMsg);
        return;
      }

      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    pMsg->bHandled = 0;
}

void __stdcall ClickOnScreenSkillWindow(D2UIMouseMsgStrc * pMsg) {
    const int nClickX = pMsg->uLParam.sMousePos.nMouseX;
    const int nClickY = pMsg->uLParam.sMousePos.nMouseY;
    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    if (!pUnit) {
      return;
    }

    const uint32_t classId = UnitGetClass(pUnit);
    Cursor::UIHandleCursorMouseUp(pMsg);
    if (Panel::CalcBeltSlotIndex(pMsg)) {
      return;
    }

    if (!gnSpellSelSkillTreeClickY) {
      GAME::Game::ClearQueuedClicks();
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    if (gbSpellSelSkillTreeBackground) {
      gbSpellSelSkillTreeBackground = 0;
      if (gnSkillTreeHighlightIndex == 1) {
        if (sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x95, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x3f, 0x22, 0x22)) {
          ui::SetUIFlag(UI_SKILLTREE, UI_TOGGLE, 0);
        }
      } else if (gnSkillTreeHighlightIndex == 2) {
        if (sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0xdc, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x3f, 0x22, 0x22)) {
          ui::SetUIFlag(UI_SKILLTREE, UI_TOGGLE, 0);
        }
      } else if (gnSkillTreeHighlightIndex == 3) {
        if (sSkilltreeIsMouseOnSkillNode(ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x131, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 0x3f, 0x22, 0x22)) {
          ui::SetUIFlag(UI_SKILLTREE, UI_TOGGLE, 0);
        }
      }

      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    if (nClickX > ui::ScreenSizeX / 2) {
      const int32_t nNewSkills = D2Common::Stats::StatsEx::GetUnitStat(pUnit, UNITSTAT_newskills, 0);
      if (nNewSkills > 0) {
        for (int skillIdOfClass = 0; skillIdOfClass < D2Common::Skills::AmountOfSkillsByClassId(classId); skillIdOfClass++) {
          const eD2Skills eSkill = D2Common::Skills::GetClassSkillByIndex(classId, skillIdOfClass);
          D2SkillsTxt* pSkillTxt = D2Common::Skills::GetLine(eSkill);
          if (!pSkillTxt) {
            continue;
          }

          D2SkillDescTxt* pSkillDesc = D2Common::Skills::GetSkillDescription(eSkill);
          if (!pSkillDesc) {
            continue;
          }

          if (nSkillTreeActiveTab == pSkillDesc->skillpage) {
            const int32_t nRowY = sGetSkillTreeRowOffset(pSkillDesc->skillrow);
            if (nClickY > nRowY - 0x30 && nClickY < nRowY) {
              const int32_t nColumnX = sGetSkillTreeColumnOffset(pSkillDesc->skillcolumn);
              if (nClickX > nColumnX && nClickX < nColumnX + 0x30 && gaSpellSelSkillTreeState[skillIdOfClass] == 1) {
                if (pSkillTxt->skpoints != -1) {
                  int32_t nSkillLevel = 0;
                  D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(pUnit, eSkill, -1);
                  if (pSkill) {
                    nSkillLevel = D2Common::Skills::GetSkillLevel(pUnit, pSkill, 0);
                  }

                  if (D2Common::Skills::D2GetSkillCalc(pUnit, pSkillTxt->skpoints, eSkill, nSkillLevel) > nNewSkills) {
                    goto release_pressed_node;
                  }
                }

                {
                  int32_t nSkillLevel = 0;
                  D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(pUnit, eSkill, -1);
                  if (pSkill) {
                    nSkillLevel = D2Common::Skills::GetSkillLevel(pUnit, pSkill, 0);
                  }

                  if (nSkillLevel <= D2Common::Skills::GetMaxLevelForSkill((int)pSkillTxt->skill) && !IsWaitingForSkill()) {
                    GAME::Msg::D2GSSendShort(';', (uint16_t)eSkill);
                    BooleanWaitingForSkillingMaybe = 0;
                  }
                }

              release_pressed_node:
                gaSpellSelSkillTreeState[skillIdOfClass] = 0;
                gbSpellSelSkillTreeNodeHovered[skillIdOfClass] = 0;
                pMsg->bHandled = 1;
                pMsg->dwResult = 0;
                Storm::SMsgBreakHandlerChain(pMsg);
                return;
              }
            }
          }

          if (gaSpellSelSkillTreeState[skillIdOfClass] != -1) {
            gaSpellSelSkillTreeState[skillIdOfClass] = 0;
            gbSpellSelSkillTreeNodeHovered[skillIdOfClass] = 0;
          }
        }
      }

      GAME::Game::ClearQueuedClicks();
      pMsg->bHandled = 1;
      pMsg->dwResult = 0;
      Storm::SMsgBreakHandlerChain(pMsg);
      return;
    }

    pMsg->bHandled = 0;
}

void __stdcall SkilltreeFreeResources() {
    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    if (!pUnit) {
      return;
    }

    int nSkillIdx = 0;
    uint32_t nClassId = D2Common::Units::GetClassId(pUnit);
    int32_t nSkillCount = D2Common::Skills::AmountOfSkillsByClassId(nClassId);
    if (nSkillCount <= 0) {
      return;
    }

    do {
      if (gaSpellSelSkillTreeState[nSkillIdx] == 1) {
        gaSpellSelSkillTreeState[nSkillIdx] = 0;
      }

      nSkillIdx++;
      nClassId = D2Common::Units::GetClassId(pUnit);
      nSkillCount = D2Common::Skills::AmountOfSkillsByClassId(nClassId);
    } while (nSkillIdx < nSkillCount);
}

static void __stdcall SkilltreeDrawSkillNode(eD2Skills eSkill, D2SkillsTxt * pSkillTxt, int32_t nDisplayLevel, int32_t nSkillIconState, GLOBALPALLETE nGlobalPaletteShift) {
    D2SkillDescTxt* pSkillDesc = D2Common::Skills::GetSkillDescriptionInline(eSkill);
    if (!pSkillDesc) {
      return;
    }

    int32_t nRowY = sGetSkillTreeRowOffset(pSkillDesc->skillrow);
    int32_t nColumnX = sGetSkillTreeColumnOffset(pSkillDesc->skillcolumn);
    int nMouseX = Cursor::GetMouseX();
    int nMouseY = Cursor::GetMouseY();
    DC6* pIcons = ArchiveLoadSpellsClassSkillicon(nullptr);
    uint32_t nFrame = pSkillDesc->iconcel;
    if (nSkillIconState == 1) {
      nFrame++;
    }
    if (nMouseX > nColumnX && nMouseX < nColumnX + 0x30 && nMouseY > nRowY - 0x30 && nMouseY < nRowY) {
      nGlobalPaletteShift = PALETTE_BLUE;
    }
    if (!(pSkillTxt->aFlagBytes[1] & (uint8_t)Fog::BitBuffer::gadwBitMasks[2])) {
      nGlobalPaletteShift = PALETTE_RED;
    }

    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    int nBaseLevel = D2Common::Skills::GetSkillLevel(pPlayer, D2Common::Skills::GetSkillByIdAndOwner(pPlayer, eSkill, -1), 0);
    int32_t nBonus = D2Common::Skills::GetSkillBonus(pPlayer, eSkill);
    if (!nBaseLevel && nBonus && nSkillIconState != -1) {
      nGlobalPaletteShift = PALETTE_BLUE;
    }

    D2GfxDataStrc sGfxData;
    memset(&sGfxData, 0, sizeof(sGfxData));
    sGfxData.pDC6 = pIcons;
    sGfxData.nDirection = 0;
    sGfxData.nFrameNumber = nFrame;
    D2gfx::D2GFX::DrawShiftedImage(&sGfxData, nColumnX, nRowY, -1, DRAW_SOLID, nGlobalPaletteShift);
    if (nMouseX > nColumnX && nMouseX < nColumnX + 0x30 && nMouseY > nRowY - 0x30 && nMouseY < nRowY) {
      if (nSkillIconState != -1) {
        SkillDesc::BuildSkillTooltip(UNIT::Player::GetPlayerUnitUI(), eSkill, nDisplayLevel, 0, nColumnX, nRowY);
      } else {
        SkillDesc::BuildSkillTooltipNoMaxLevelCheck(UNIT::Player::GetPlayerUnitUI(), eSkill, nDisplayLevel, 0, nColumnX, nRowY);
      }
    }

    if (nBaseLevel || nDisplayLevel) {
      uint16_t wszLevel[10];
      wszLevel[0] = L'\0';
      wszLevel[1] = 0;
      wszLevel[2] = 0;
      wszLevel[3] = 0;
      wszLevel[4] = 0;
      wszLevel[5] = 0;
      wszLevel[6] = 0;
      wszLevel[7] = 0;
      wszLevel[8] = 0;
      wszLevel[9] = 0;
      char szLevel[12];
      wsprintfA(szLevel, "%d", nDisplayLevel);
      D2Lang::toUnicode(wszLevel, szLevel, _countof(wszLevel) - 1);
      if (nDisplayLevel > 9) {
        D2Win::Src::D2WinFont::SetAndReturnLastFont(4);
        nColumnX -= 4;
      } else {
        D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
      }

      int32_t nColor = 0;
      pPlayer = UNIT::Player::GetPlayerUnitUI();
      int32_t nLevelBonus = D2Common::Skills::GetSkillBonus(pPlayer, eSkill);
      if (nLevelBonus > 0) {
        nColor = 3;
      } else if (nLevelBonus < 0) {
        nColor = 1;
      }

      D2Win::Src::D2WinFont::D2WinFontDrawText(wszLevel, nColumnX + 0x30, nRowY + 0xc, nColor, 0);
    }
}

void __stdcall DrawSkillSkillsWithAvailableSkills() {
    D2UnitStrc* pPlayer = UNIT::Player::GetPlayerUnitUI();
    if (!pPlayer) {
      return;
    }

    int nClassId = UnitGetClass(pPlayer);
    char szNewSkills[12];
    uint16_t wszNewSkills[10];
    wszNewSkills[0] = L'\0';
    wszNewSkills[1] = L'\0';
    wszNewSkills[2] = L'\0';
    wszNewSkills[3] = L'\0';
    wszNewSkills[4] = L'\0';
    wszNewSkills[5] = L'\0';
    wszNewSkills[6] = L'\0';
    wszNewSkills[7] = L'\0';
    wszNewSkills[8] = L'\0';
    wszNewSkills[9] = L'\0';
    wsprintfA(szNewSkills, "%i", D2Common::Stats::StatsEx::GetUnitStat(pPlayer, UNITSTAT_newskills, 0));
    D2Lang::toUnicode(wszNewSkills, szNewSkills, _countof(wszNewSkills) - 1);
    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    if ((pUnit && D2Common::DATATBLS::ItemStats::StatsGetState(pUnit, STATE_uninterruptable)) || BooleanWaitingForSkillingMaybe) {
      D2Win::Src::D2WinFont::D2WinFontDrawText(wszNewSkills, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x34, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 400, 1, 0);
    } else {
      D2Win::Src::D2WinFont::D2WinFontDrawText(wszNewSkills, ui::ScreenSizeX - Inv::gnPanelOffsetX - 0x34, Inv::gnPanelOffsetY + Inv::ScreenSizeY - 400, 0, 0);
    }

    BOOL bCanSkill;
    int nCurLevel;
    int32_t nNewSkillPoints = D2Common::Stats::StatsEx::GetUnitStat(pPlayer, UNITSTAT_newskills, 0);
    for (int i = 0; i < D2Common::Skills::AmountOfSkillsByClassId(nClassId); i++) {
      eD2Skills eSkill = D2Common::Skills::GetClassSkillByIndex(nClassId, i);
      D2SkillsTxt* pSkillTxt = D2Common::Skills::TXT_Skills_GetLineInline(eSkill);
      if (!pSkillTxt) {
        continue;
      }

      D2SkillDescTxt* pSkillDescTxt = D2Common::Skills::GetSkillDescriptionInline(eSkill);
      if (!pSkillDescTxt || nSkillTreeActiveTab != pSkillDescTxt->skillpage) {
        continue;
      }

      if (D2Common::Skills::SkillCalcIfWeCanSkillThisSkill(pPlayer, eSkill)) {
        bCanSkill = TRUE;
        nCurLevel = 0;
        D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(pPlayer, eSkill, -1);
        if (pSkill) {
          nCurLevel = D2Common::Skills::GetSkillLevel(pPlayer, pSkill, 0);
        }

        if (nCurLevel >= D2Common::Skills::GetMaxLevelForSkill(pSkillTxt->skill)) {
          bCanSkill = FALSE;
        }

        if (!D2Common::Skills::CheckRequiredAttributes(pPlayer, eSkill)) {
          bCanSkill = FALSE;
        }

        int nRequiredPoints = 1;
        if (pSkillTxt->skpoints != -1) {
          nRequiredPoints = D2Common::Skills::D2GetSkillCalc(pPlayer, pSkillTxt->skpoints, eSkill, nCurLevel);
        }

        if (nNewSkillPoints >= nRequiredPoints && bCanSkill) {
          if (gaSpellSelSkillTreeState[i] != 1) {
            gaSpellSelSkillTreeState[i] = 0;
            gbSpellSelSkillTreeNodeHovered[i] = 0;
          }
        } else {
          gaSpellSelSkillTreeState[i] = -1;
          gbSpellSelSkillTreeNodeHovered[i] = 5;
        }

        int nBaseLevel = 0;
        if (pSkill) {
          nBaseLevel = D2Common::Skills::GetSkillLevel(pPlayer, pSkill, 1);
        }

        SkilltreeDrawSkillNode(eSkill, pSkillTxt, nBaseLevel, gaSpellSelSkillTreeState[i], gbSpellSelSkillTreeNodeHovered[i]);
      } else {
        gaSpellSelSkillTreeState[i] = -1;
        gbSpellSelSkillTreeNodeHovered[i] = 5;
        int nBaseLevel;
        D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(pPlayer, pSkillTxt->skill, -1);
        if (pSkill && (nBaseLevel = D2Common::Skills::GetSkillLevel(pPlayer, pSkill, 1))) {
          SkilltreeDrawSkillNode(eSkill, pSkillTxt, nBaseLevel, gaSpellSelSkillTreeState[i], gbSpellSelSkillTreeNodeHovered[i]);
        } else {
          SkilltreeDrawSkillNode(eSkill, pSkillTxt, 0, gaSpellSelSkillTreeState[i], gbSpellSelSkillTreeNodeHovered[i]);
        }
      }
    }
}

void __stdcall SkilltreeDrawAllSkillNodes() {
    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    if (!pUnit) {
      return;
    }

    if (!gnSpellSelSkillTreeOffsetY) {
      uint16_t wszLevelBuf[10];
      char szLevelBuf[12];
      wszLevelBuf[0] = 0;
      wszLevelBuf[1] = 0;
      wszLevelBuf[2] = 0;
      wszLevelBuf[3] = 0;
      wszLevelBuf[4] = 0;
      wszLevelBuf[5] = 0;
      wszLevelBuf[6] = 0;
      wszLevelBuf[7] = 0;
      wszLevelBuf[8] = 0;
      wszLevelBuf[9] = 0;
      wsprintfA(szLevelBuf, "%d", gnSpellSelSkillTreeOffsetY);
      D2Lang::toUnicode(wszLevelBuf, szLevelBuf, _countof(wszLevelBuf) - 1);
      const int nRight = ui::ScreenSizeX - Inv::gnPanelOffsetX;
      ui::DrawTextCentered(nRight - 0x41, Inv::ScreenSizeY + Inv::gnPanelOffsetY - 400, nRight - 0x19, wszLevelBuf, 0);
    }

    for (int nSkillIdx = 0; nSkillIdx < D2Common::Skills::AmountOfSkillsByClassId(D2Common::Units::GetClassId(pUnit)); ++nSkillIdx) {
      eD2Skills eSkill = D2Common::Skills::GetClassSkillByIndex(D2Common::Units::GetClassId(pUnit), nSkillIdx);
      D2SkillsTxt* pSkillTxt = D2Common::Skills::TXT_Skills_GetLineInline(eSkill);
      if (!pSkillTxt) {
        continue;
      }

      D2SkillDescTxt* pSkillDescTxt = D2Common::Skills::GetSkillDescriptionInline(eSkill);
      if (!pSkillDescTxt || nSkillTreeActiveTab != pSkillDescTxt->skillpage) {
        continue;
      }

      gaSpellSelSkillTreeState[nSkillIdx] = -1;
      gbSpellSelSkillTreeNodeHovered[nSkillIdx] = 5;
      int nSkillLevel = 0;
      D2SkillStrc* pSkill = D2Common::Skills::GetSkillByIdAndOwner(pUnit, eSkill, -1);
      if (pSkill) {
        nSkillLevel = D2Common::Skills::GetSkillLevel(pUnit, pSkill, 1);
        if (nSkillLevel > 0) {
          gaSpellSelSkillTreeState[nSkillIdx] = 0;
          gbSpellSelSkillTreeNodeHovered[nSkillIdx] = 0;
        }
      }

      SkilltreeDrawSkillNode(eSkill, pSkillTxt, nSkillLevel, gaSpellSelSkillTreeState[nSkillIdx], gbSpellSelSkillTreeNodeHovered[nSkillIdx]);
    }
}

void __stdcall DrawSkillWindow() {

    D2UnitStrc* pUnit = UNIT::Player::GetPlayerUnitUI();
    D2Win::Src::D2WinFont::SetAndReturnLastFont(1);
    gnSpellSelSkillTreeClickY = 1;
    DrawSkilltreeBackground(pSpellsClassSkilltree[nD2PlayerClassID].pD2Archive, nSkillTreeActiveTab);
    DrawSkillsWindowII();
    int32_t nNewSkills = D2Common::Stats::StatsEx::GetUnitStat(pUnit, UNITSTAT_newskills, 0);
    if (nNewSkills > 0) {
      gnSpellSelSkillTreeOffsetY = 1;
      DrawSkillSkillsWithAvailableSkills();
    } else {
      gnSpellSelSkillTreeOffsetY = 0;
      SkilltreeDrawAllSkillNodes();
    }

    SkilltreeDrawBackground();
    SkilltreeDrawSkillTree();
    DrawTabHighlight(nSkillTreeActiveTab);
}

} // namespace D2Client::UI::SpellSel