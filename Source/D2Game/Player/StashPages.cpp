#include "Source/D2Game/Player/StashPages.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <map>
#include <string>

#include "Source/D2Client/D2BattleNetEventCallbackTable.h"
#include "Source/D2Client/D2ClientStrc.h"
#include "Source/D2Client/Game/Game/SGAMEDATA.h"
#include "Source/D2Common/D2Common.h"
#include "Source/D2Common/D2UnitStrc.h"
#include "Source/D2Common/Inventory/Inventory.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/Units/Units.h"
#include "Source/D2Game/D2Game.h"
#include "Source/D2Game/D2GameRoot.h"
#include "Source/D2Game/Game/Clients.h"
#include "Source/D2Game/Game/SCmd.h"
#include "Source/D2Game/Game/Server.data.h"
#include "Source/D2Game/Items/ItemMode.h"
#include "Source/D2Game/Items/Items/Drop.h"
#include "Source/D2Game/Player/PlayerSave.h"
#include "Source/D2Game/Player/StashFile.h"
#include "Source/D2Game/Unit/Item.h"
#include "Source/D2Game/Unit/SUnit.h"
#include "Source/D2Headers/D2UnitAccess.h"
#include "Source/D2Headers/d2_enums.h"
#include "Source/Fog/Fog.h"
#include "Source/Fog/Source/SFile.h"
#include "Source/globals/globals.h"

namespace D2Game::PLAYER::StashPages {

const Files * gpFilesBeingSaved = nullptr;

namespace {

namespace Inventory = D2Common::INVENTORY::Inventory;
namespace Items = D2Common::ITEMS::Items;
using StashFile::Book;
using StashFile::Page;
using StashFile::PERSONAL;
using StashFile::SHARED;

constexpr uint32_t kItemFormat = 0x60;     // of a 1.14d save
constexpr uint32_t kFramesBetween = 3;     // game frames between two changes of the page
constexpr uint32_t kStatusHardcore = 0x4;  // of a character's status

struct State {
    D2UnitStrc * pUnit = nullptr;
    Book aBooks[2];
    bool abOpen[2] = {false, false};  // whether the file was whole and may be written again
    int nBook = PERSONAL;             // the page shown
    size_t nPage = 0;
    uint32_t nLastChange = 0;
    Files kept;
};

struct Delivery {
    std::vector<uint8_t> aOwn, aShared;
    bool bShared = false;
};

bool gbOn = false;
bool gbConfigured = false;
size_t gnMax[2] = {100, 100};
// The engine runs its games on one thread; this is only used there, Deliver too.
std::map<D2ClientStrc *, State> gStates;
std::map<std::string, Delivery> gDeliveries;

std::string Lower(const char * sz) {
    std::string s(sz ? sz : "");
    for (char & c : s) {
      c = c >= 'A' && c <= 'Z' ? (char)(c + 32) : c;
    }
    return s;
}

State * Find(D2UnitStrc * pUnit) {
    if (!pUnit) {
      return nullptr;
    }
    for (auto & entry : gStates) {
      if (entry.second.pUnit == pUnit) {
        return &entry.second;
      }
    }
    return nullptr;
}

std::vector<D2UnitStrc *> ItemsShown(D2UnitStrc * pUnit) {
    std::vector<D2UnitStrc *> a;
    for (D2UnitStrc * pNode = Inventory::GetFirstItem(pUnit->pInventory); pNode; pNode = Inventory::GetNextItem(pNode)) {
      D2UnitStrc * pItem = Inventory::GetCarriedItem(pNode);
      if (InStash(pItem)) {
        a.push_back(pItem);
      }
    }
    return a;
}

// The items in the stash as an item list.
bool WriteShown(D2UnitStrc * pUnit, std::vector<uint8_t> & aList) {
    aList = {'J', 'M', 0, 0};
    uint32_t nCount = 0;
    for (D2UnitStrc * pItem : ItemsShown(pUnit)) {
      uint8_t aItem[8192];
      const int32_t nSize = Items::SerializeItem(pItem, aItem, sizeof(aItem), (D2StatListExStrc*)1, 1, 0);
      if (nSize <= 0 || aList.size() + (size_t)nSize > StashFile::kPageBytesMax) {
        return false;
      }
      aList.insert(aList.end(), aItem, aItem + nSize);
      nCount++;
    }
    aList[2] = (uint8_t)nCount;
    aList[3] = (uint8_t)(nCount >> 8);
    return true;
}

void RemoveShown(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    D2ClientStrc * pClient = UNIT::SUnit::UnitGetClient(pUnit, __FILE__, __LINE__);
    for (D2UnitStrc * pItem : ItemsShown(pUnit)) {
      uint32_t nFlags = 0;
      Items::SetServerSideFlag(&nFlags, ITEMFLAG_REMOVED, 1);
      GAME::SCmd::SendRemoveItemFromContainer(pClient, pUnit, pItem, (eD2ItemFlag)nFlags);
      ITEMS::ItemMode::DeleteItemFromInventory(pGame, pUnit, pItem, 0);
    }
}

// Reads a page's list into the empty stash. The client does not know these items: they are new to it.
bool ReadShown(::SGAMEDATA * pGame, D2UnitStrc * pUnit, const Page & page) {
    if (!page.Count()) {
      return true;
    }
    std::vector<uint8_t> aList = page.aItems;
    uint32_t nRead = 0;
    // Putting an item into the inventory takes the one on the cursor out of it. The player may carry an
    // item from page to page, so it is set aside meanwhile.
    D2UnitStrc * pHeld = Inventory::INVENTORYGetHandItem(pUnit->pInventory);
    Inventory::SetCursorItem(pUnit->pInventory, nullptr);
    const int nResult = PlayerSave::PlrSaveLoadItemListFromStream(pGame, pUnit, aList.data(), kItemFormat, (int32_t)aList.size(), 0, &nRead);
    if (pHeld) {
      Inventory::SetCursorItem(pUnit->pInventory, pHeld);
    }
    const std::vector<D2UnitStrc *> aItems = ItemsShown(pUnit);
    for (D2UnitStrc * pItem : aItems) {
      Items::EditItemDataD2ItemCmd(pItem, ITEMCMD_INVENTORY_PUT_ITEM, 0);
      Items::EditItemDataD2ItemCmd(pItem, ITEMCMD_INVENTORY_ADD_ITEM, 1);
      Inventory::UpsertToUpdateList(pUnit->pInventory, pItem);
    }
    return !nResult && nRead == aList.size() && aItems.size() == page.Count();
}

void Tell(D2UnitStrc * pUnit, const State & state) {
    const Book & book = state.aBooks[state.nBook];
    D2SCmdSystemMsgStrc message;
    memset(&message, 0, sizeof(message));
    message.nPacketId = 0x5a;
    message.nMessageType = MESSAGE_PAGE;
    message.nColor = (uint8_t)((state.nBook == SHARED ? PAGE_SHARED : 0) | (state.abOpen[SHARED] ? 0 : PAGE_SHARED_CLOSED));
    message.nMessageValue = (uint32_t)state.nPage | (uint32_t)std::max(book.aPages.size(), state.nPage + 1) << 16;
    strncpy(message.szName1, book.aPages[state.nPage].sName.c_str(), sizeof(message.szName1) - 1);
    GAME::SCmd::SendEventMessagesThunk(UNIT::SUnit::UnitGetClient(pUnit, __FILE__, __LINE__), &message);
}

// The page shown is written into its book, which is otherwise as old as the last change.
bool WriteBack(D2UnitStrc * pUnit, State & state) {
    std::vector<uint8_t> aList;
    if (!WriteShown(pUnit, aList)) {
      return false;
    }
    state.aBooks[state.nBook].aPages[state.nPage].aItems = std::move(aList);
    return true;
}

bool Show(::SGAMEDATA * pGame, D2UnitStrc * pUnit, State & state, int nBook, size_t nPage) {
    if (nBook == state.nBook && nPage == state.nPage) {
      return true;
    }
    if (!WriteBack(pUnit, state)) {
      return false;
    }
    RemoveShown(pGame, pUnit);
    if (!ReadShown(pGame, pUnit, state.aBooks[nBook].aPages[nPage])) {
      // The other page stays as it is stored, and this one comes back.
      RemoveShown(pGame, pUnit);
      ReadShown(pGame, pUnit, state.aBooks[state.nBook].aPages[state.nPage]);
      return false;
    }
    state.nBook = nBook;
    state.nPage = nPage;
    return true;
}

// From the inventory to the first free place of the page shown, or back.
void MoveItem(::SGAMEDATA * pGame, D2UnitStrc * pUnit, uint32_t nItem) {
    D2UnitStrc * pItem = UNIT::SUnit::FindUnitFromTable(pGame, UNIT_ITEM, nItem);
    if (!pItem || UnitGetType(pItem) != UNIT_ITEM || UnitGetMode(pItem) != Container || !Inventory::CheckDoItemBelongToInventory(pUnit->pInventory, pItem)
        || Inventory::INVENTORYGetHandItem(pUnit->pInventory) || UNIT::HasPendingInventoryUpdates(pGame, pUnit)) {
      return;
    }
    const eInventoryPage eFrom = Items::GetContainingInventoryPage(pItem);
    if (eFrom != INVPAGE_INVENTORY && eFrom != INVPAGE_STASH) {
      return;
    }

    const int32_t nX = D2Common::Units::GetXPosFromDynamicPathUnit(pItem);
    const int32_t nY = D2Common::Units::GetYPosFromDynamicPathUnit(pItem);
    uint32_t nResult = 0;
    if (!ITEMS::ItemMode::TakeItemToCursor(pGame, pUnit, nItem, &nResult, 0, 0, nullptr, 0)) {
      return;
    }
    Items::SetItemDataPage(pItem, eFrom == INVPAGE_STASH ? INVPAGE_INVENTORY : INVPAGE_STASH);
    if (!ITEMS::ItemMode::ItemToInventory(const_cast<char*>(__FILE__), __LINE__, pGame, pUnit, nItem, 0, 0, 1, 1, nullptr)) {
      Items::SetItemDataPage(pItem, eFrom);
      ITEMS::ItemMode::ItemToInventory(const_cast<char*>(__FILE__), __LINE__, pGame, pUnit, nItem, nX, nY, 0, 1, nullptr);
      UNIT::SUnit::InitUpdateEventAttachEventSound(pUnit, 0x13, pUnit);
    }
    // The client has it at the old place still, and is to make it anew.
    Items::EditItemDataItemFlag(pItem, ITEMFLAG_RELOAD, 1);
}

// The length of an item list that does not say it: its items are made and thrown away again.
size_t MeasureList(::SGAMEDATA * pGame, const uint8_t * pData, size_t nSize) {
    if (nSize < 4 || pData[0] != 'J' || pData[1] != 'M') {
      return 0;
    }
    size_t nAt = 4;
    uint32_t nItems = (uint32_t)(pData[2] | pData[3] << 8);
    while (nItems) {
      D2UnitDataItemDetailsStrc details;
      int nBytes = 0;
      if (nAt >= nSize) {
        return 0;
      }
      uint8_t * pItemData = const_cast<uint8_t*>(pData + nAt);
      Items::ITEMSReadInfoFromStreamVersioned(pItemData, (int)(nSize - nAt), 1, &details, kItemFormat);
      if (details.classId == -1) {
        return 0;
      }
      D2UnitStrc * pItem = ITEMS::Items::Drop::ITEMSCreateEx(pGame, nullptr, pItemData, nSize - nAt, 1, &details, &nBytes, kItemFormat);
      if (pItem) {
        UNIT::SUnit::FreeServerUnit(pGame, pItem);
      }
      if (nBytes <= 0) {
        return 0;
      }
      nAt += (size_t)nBytes;
      nItems += details.usedSockets;
      nItems--;
    }
    return nAt <= nSize ? nAt : 0;
}

std::string SavePath(const std::string & sName) {
    char szFolder[1024];
    Fog::Source::SFile::GetAndCreateSavePath(szFolder, sizeof(szFolder));
    return szFolder + sName;
}

std::string SharedName(uint32_t nStatus) {
    return nStatus & kStatusHardcore ? "_LOD_HC_SharedStashSave.sss" : "_LOD_SharedStashSave.sss";
}

// False when the file is there and cannot be read.
bool ReadFile(const std::string & sPath, std::vector<uint8_t> & aData) {
    aData.clear();
    FILE * pFile = fopen(sPath.c_str(), "rb");
    if (!pFile) {
      return true;
    }
    uint8_t aPart[4096];
    size_t n;
    while ((n = fread(aPart, 1, sizeof(aPart), pFile)) && aData.size() <= StashFile::kFileBytesMax) {
      aData.insert(aData.end(), aPart, aPart + n);
    }
    const bool bOk = !ferror(pFile);
    fclose(pFile);
    return bOk;
}

// Beside the file first, so that a stop in the middle leaves the old one.
bool WriteFile(const std::string & sPath, const std::vector<uint8_t> & aData) {
    const std::string sNew = sPath + ".new";
    FILE * pFile = fopen(sNew.c_str(), "wb");
    if (!pFile) {
      return false;
    }
    bool bOk = fwrite(aData.data(), 1, aData.size(), pFile) == aData.size();
    bOk = !fclose(pFile) && bOk;
    if (!bOk || rename(sNew.c_str(), sPath.c_str())) {
      DeleteFileA(sNew.c_str());
      return false;
    }
    return true;
}

} // namespace

bool InStash(D2UnitStrc * pItem) {
    return pItem && UnitGetMode(pItem) == Container && Items::GetContainingInventoryPage(pItem) == INVPAGE_STASH;
}

void Configure(bool bOn, int nOwnMax, int nSharedMax) {
    gbConfigured = true;
    gbOn = bOn;
    gnMax[PERSONAL] = (size_t)std::min(std::max(nOwnMax, 1), (int)StashFile::kPagesMax);
    gnMax[SHARED] = (size_t)std::min(std::max(nSharedMax, 1), (int)StashFile::kPagesMax);
}

bool On() {
    if (!gbConfigured) {
      const char * sz = getenv("D2_STASH");
      Configure(sz && atoi(sz) == 1, 100, 100);
    }
    return gbOn;
}

void Deliver(const char * szCharName, const uint8_t * pOwn, size_t nOwn, const uint8_t * pShared, size_t nShared, bool bShared) {
    Delivery & delivery = gDeliveries[Lower(szCharName)];
    delivery.aOwn.assign(pOwn, pOwn + nOwn);
    delivery.aShared.assign(pShared, pShared + nShared);
    delivery.bShared = bShared;
}

#if D2_TARGET_SERVER
void Forget(const char * szCharName) {
    gDeliveries.erase(Lower(szCharName));
}
#endif

void OnPlayerLoaded(::SGAMEDATA * pGame, D2ClientStrc * pClient, D2UnitStrc * pUnit) {
    if (!On() || !pGame || !pClient || !pUnit) {
      return;
    }
    const std::string sName = Lower(GAME::Clients::GetCharName(pClient));
    Delivery delivery;
    auto itDelivery = gDeliveries.find(sName);
    if (itDelivery == gDeliveries.end()) {
      if (BattleNetServerService) {
        return;  // a realm that does not keep pages
      }
    } else {
      delivery = std::move(itDelivery->second);
      gDeliveries.erase(itDelivery);
    }
    if (!pGame->bExpansion || pGame->nGameType == SGAMETYPE_OBNET_HOST || pGame->nGameType == SGAMETYPE_LAN_HOST) {
      return;
    }

    bool abRead[2] = {true, delivery.bShared};
    if (!BattleNetServerService) {
      abRead[PERSONAL] = ReadFile(SavePath(std::string(GAME::Clients::GetCharName(pClient)) + ".d2x"), delivery.aOwn);
      abRead[SHARED] = ReadFile(SavePath(SharedName(pClient->nCharacterStatus)), delivery.aShared);
    }

    State & state = gStates[pClient];
    state = State();
    state.pUnit = pUnit;
    const StashFile::Measure fnMeasure = [pGame](const uint8_t * pData, size_t nSize) { return MeasureList(pGame, pData, nSize); };
    const std::vector<uint8_t> * apData[2] = {&delivery.aOwn, &delivery.aShared};
    for (int nBook = PERSONAL; nBook <= SHARED; nBook++) {
      Book & book = state.aBooks[nBook];
      state.abOpen[nBook] = abRead[nBook] && StashFile::Read((StashFile::eKind)nBook, apData[nBook]->data(), apData[nBook]->size(), fnMeasure, book);
      if (!state.abOpen[nBook]) {
        book = Book();
      }
    }

    // The first page is the stash as the .d2s has it. A file made elsewhere may have items there too:
    // they get a page of their own.
    Book & own = state.aBooks[PERSONAL];
    if (own.aPages.empty()) {
      own.aPages.emplace_back();
    } else if (own.aPages[0].Count()) {
      Page first;
      first.nFlags = own.aPages[0].nFlags;
      own.aPages.insert(own.aPages.begin(), first);
    }
    if (state.aBooks[SHARED].aPages.empty()) {
      state.aBooks[SHARED].aPages.emplace_back();
    }
    FilesForSave(pGame, pUnit, state.kept);
}

void OnClientRemoved(D2ClientStrc * pClient) {
    gStates.erase(pClient);
}

void OnStashOpened(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    (void)pGame;
    const State * pState = Find(pUnit);
    if (pState) {
      Tell(pUnit, *pState);
    }
}

bool OnButton(::SGAMEDATA * pGame, D2UnitStrc * pUnit, uint16_t nButton, uint32_t nValue) {
    State * pState = Find(pUnit);
    if (!pState || !IsButton(nButton)) {
      return false;
    }
    // At a stash, that is, and not in a trade: a trade keeps a copy of the whole inventory to put back.
    eD2UnitType eWith;
    uint32_t nWith;
    if (!UNIT::SUnit::GetInteractInfo(pUnit, &eWith, &nWith) || eWith != UNIT_OBJECT) {
      return false;
    }
    if (nButton == BUTTON_MOVE) {
      MoveItem(pGame, pUnit, nValue);
      return true;
    }
    if ((uint32_t)pGame->dwGameFrame - pState->nLastChange < kFramesBetween || UNIT::HasPendingInventoryUpdates(pGame, pUnit)) {
      return true;
    }

    int nBook = pState->nBook;
    size_t nPage = pState->nPage;
    std::vector<Page> & aPages = pState->aBooks[nBook].aPages;
    switch (nButton) {
      case BUTTON_PREVIOUS:
        nPage = nPage ? nPage - 1 : 0;
        break;
      case BUTTON_NEXT:
        if (nPage + 1 < std::max(aPages.size(), gnMax[nBook])) {
          nPage++;
        }
        break;
      case BUTTON_FIRST:
        nPage = 0;
        break;
      case BUTTON_LAST:
        nPage = aPages.size() - 1;
        while (nPage && aPages[nPage].Empty()) {
          nPage--;
        }
        break;
      case BUTTON_OTHER:
        nBook = nBook == PERSONAL ? SHARED : PERSONAL;
        nPage = 0;
        break;
    }

    // A page without a file to go to would be lost: only the first page is in the .d2s.
    if (!pState->abOpen[nBook] && (nBook != PERSONAL || nPage)) {
      Tell(pUnit, *pState);
      return true;
    }
    if (nPage >= pState->aBooks[nBook].aPages.size()) {
      pState->aBooks[nBook].aPages.resize(nPage + 1);
    }
    pState->nLastChange = pGame->dwGameFrame;
    Show(pGame, pUnit, *pState, nBook, nPage);
    Tell(pUnit, *pState);
    return true;
}

void ShowFirstPage(::SGAMEDATA * pGame, D2UnitStrc * pUnit) {
    State * pState = Find(pUnit);
    if (pState) {
      Show(pGame, pUnit, *pState, PERSONAL, 0);
    }
}

const std::vector<uint8_t> * FirstPageForSave(D2UnitStrc * pUnit) {
    const State * pState = Find(pUnit);
    return pState && (pState->nBook != PERSONAL || pState->nPage) ? &pState->aBooks[PERSONAL].aPages[0].aItems : nullptr;
}

bool HasPages(D2UnitStrc * pUnit) {
    return Find(pUnit) != nullptr;
}

bool FilesForSave(::SGAMEDATA * pGame, D2UnitStrc * pUnit, Files & files) {
    (void)pGame;
    State * pState = Find(pUnit);
    if (!pState || !WriteBack(pUnit, *pState)) {
      return false;
    }
    files = Files();
    files.bOwn = pState->abOpen[PERSONAL];
    files.bShared = pState->abOpen[SHARED];
    if (files.bOwn) {
      Book own = pState->aBooks[PERSONAL];
      own.aPages[0].aItems = Page().aItems;  // these are in the .d2s
      files.aOwn = StashFile::Write(PERSONAL, own);
    }
    if (files.bShared) {
      files.aShared = StashFile::Write(SHARED, pState->aBooks[SHARED]);
    }
    return true;
}

bool Changed(D2UnitStrc * pUnit, const Files & files) {
    const State * pState = Find(pUnit);
    return pState && (files.aOwn != pState->kept.aOwn || files.aShared != pState->kept.aShared);
}

void Kept(D2UnitStrc * pUnit, const Files & files) {
    State * pState = Find(pUnit);
    if (pState) {
      pState->kept = files;
    }
}

// The list and the ".staged" files are the page's (web/saves.mjs, commit and finish): it finishes at its
// next start what a tab closed in the middle left undone.
bool SaveWithCharacter(::SGAMEDATA * pGame, D2UnitStrc * pUnit, const char * szCharName, const uint8_t * pSave, size_t nSave) {
    const State * pState = Find(pUnit);
    if (!pState) {
      return false;
    }
    Files files;
    if (!FilesForSave(pGame, pUnit, files)) {
      Fog::Src::LogManager::LogFileWriteStringToFile("Unable to store the stash of %s, so not the player either", szCharName);
      return true;
    }
    const std::string sJournal = SavePath("d2changes.json");
    // Left by a save that could not be written: all files of this one take the place of that one's.
    FILE * pLeft = fopen(sJournal.c_str(), "rb");
    if (pLeft) {
      fclose(pLeft);
      DeleteFileA(sJournal.c_str());
    }
    std::vector<std::pair<std::string, std::vector<uint8_t>>> aChanges;
    if (files.bOwn && (pLeft || files.aOwn != pState->kept.aOwn)) {
      aChanges.push_back({std::string(szCharName) + ".d2x", files.aOwn});
    }
    if (files.bShared && (pLeft || files.aShared != pState->kept.aShared)) {
      D2ClientStrc * pClient = UNIT::SUnit::UnitGetClient(pUnit, __FILE__, __LINE__);
      aChanges.push_back({SharedName(pClient->nCharacterStatus), files.aShared});
    }
    if (aChanges.empty()) {
      return false;
    }
    aChanges.push_back({std::string(szCharName) + ".d2s", std::vector<uint8_t>(pSave, pSave + nSave)});

    std::string sList;
    bool bOk = true;
    for (const auto & change : aChanges) {
      bOk = bOk && WriteFile(SavePath(change.first + ".staged"), change.second);
      sList += (sList.empty() ? "\"" : ",\"") + change.first + "\"";
    }
    sList = "{\"writes\":[" + sList + "],\"removes\":[]}";
    // From here on the save counts: all of it will be there, now or after the next start.
    bOk = bOk && WriteFile(sJournal, std::vector<uint8_t>(sList.begin(), sList.end()));
    if (bOk) {
      for (const auto & change : aChanges) {
        bOk = WriteFile(SavePath(change.first), change.second) && bOk;
      }
      if (bOk) {
        // remove() does not know this kind of path.
        bOk = DeleteFileA(sJournal.c_str());
        Kept(pUnit, files);
      }
    }
    if (!bOk) {
      Fog::Src::LogManager::LogFileWriteStringToFile("Unable to store the player %s with the stash", szCharName);
      return true;
    }
    for (const auto & change : aChanges) {
      DeleteFileA(SavePath(change.first + ".staged").c_str());
    }
    return true;
}

} // namespace D2Game::PLAYER::StashPages
