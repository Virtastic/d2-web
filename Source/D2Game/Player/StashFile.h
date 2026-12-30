#pragma once

// The files the stash pages are kept in, apart from the engine: a character's own pages (<name>.d2x) and
// the pages its owner's characters share (_LOD_SharedStashSave.sss, _LOD_HC_SharedStashSave.sss). The
// layout is the one players of PlugY know, so that files move both ways; after it comes a trailer of our
// own, which a reader of the plain layout does not look at.
//
//   personal   "CSTM" "01" u32 0                  u32 pages, page...
//   shared     "SSS\0" "01"  or  "SSS\0" "02" u32 gold    u32 pages, page...
//   page       "ST" u32 flags, name, 0, item list ("JM", u16 count, items as in a .d2s)
//   trailer    u32 length of each page's item list, u32 pages, u32 CRC-32 of all before it, "OD2P"
//
// An item list does not say how long it is. The trailer does; without one the caller measures the list.

#include <stddef.h>
#include <stdint.h>

#include <functional>
#include <string>
#include <vector>

namespace D2Game::PLAYER::StashFile {

enum eKind { PERSONAL = 0, SHARED = 1 };

constexpr size_t kNameMax = 20;              // letters of a page's name
constexpr size_t kPageBytesMax = 0x4000;     // one page's item list
constexpr size_t kFileBytesMax = 0x200000;   // one file
constexpr uint32_t kPagesMax = 1000;         // in one file

struct Page {
    uint32_t nFlags = 0;
    std::string sName;
    std::vector<uint8_t> aItems = {'J', 'M', 0, 0};

    uint32_t Count() const { return aItems.size() < 4 ? 0 : (uint32_t)(aItems[2] | aItems[3] << 8); }
    bool Empty() const { return !Count() && sName.empty(); }
};

struct Book {
    uint32_t nGold = 0;
    std::vector<Page> aPages;
};

// The bytes of the item list at pData, of which at most nSize are there; 0 when it is none.
using Measure = std::function<size_t(const uint8_t * pData, size_t nSize)>;

// The file's bytes. Pages after the last one with something in it are left out.
std::vector<uint8_t> Write(eKind kind, const Book & book);

// False when the file is not whole: the caller must then leave it as it is, never write over it.
// No bytes at all are a book without pages.
bool Read(eKind kind, const uint8_t * pData, size_t nSize, const Measure & fnMeasure, Book & book);

} // namespace D2Game::PLAYER::StashFile
