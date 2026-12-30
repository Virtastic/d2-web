#include "Source/D2Game/Player/StashFile.h"

#include <string.h>

namespace D2Game::PLAYER::StashFile {

namespace {

constexpr char kTrailer[4] = {'O', 'D', '2', 'P'};

uint32_t Crc32(const uint8_t * p, size_t n) {
    uint32_t nCrc = 0xffffffffu;
    for (size_t i = 0; i < n; i++) {
      nCrc ^= p[i];
      for (int k = 0; k < 8; k++) {
        nCrc = nCrc >> 1 ^ (nCrc & 1 ? 0xedb88320u : 0);
      }
    }
    return ~nCrc;
}

void Put(std::vector<uint8_t> & a, const void * p, size_t n) {
    a.insert(a.end(), (const uint8_t*)p, (const uint8_t*)p + n);
}

void Put32(std::vector<uint8_t> & a, uint32_t n) {
    const uint8_t aBytes[4] = {(uint8_t)n, (uint8_t)(n >> 8), (uint8_t)(n >> 16), (uint8_t)(n >> 24)};
    Put(a, aBytes, sizeof(aBytes));
}

uint32_t Get32(const uint8_t * p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

struct Reader {
    const uint8_t * p;
    size_t n;
    size_t at = 0;

    size_t Left() const { return n - at; }
    bool Is(const char * sz, size_t nLength) {
      if (Left() < nLength || memcmp(p + at, sz, nLength)) {
        return false;
      }
      at += nLength;
      return true;
    }
    bool U32(uint32_t & nValue) {
      if (Left() < 4) {
        return false;
      }
      nValue = Get32(p + at);
      at += 4;
      return true;
    }
    bool Text(std::string & s) {
      const void * pEnd = memchr(p + at, 0, Left());
      if (!pEnd) {
        return false;
      }
      const size_t nLength = (size_t)((const uint8_t*)pEnd - (p + at));
      s.assign((const char*)p + at, nLength);
      at += nLength + 1;
      return true;
    }
    bool ListAt(size_t nOffset) const {
      return Left() >= nOffset + 4 && p[at + nOffset] == 'J' && p[at + nOffset + 1] == 'M';
    }
};

} // namespace

std::vector<uint8_t> Write(eKind kind, const Book & book) {
    size_t nPages = book.aPages.size();
    while (nPages && book.aPages[nPages - 1].Empty()) {
      nPages--;
    }

    std::vector<uint8_t> a;
    if (kind == PERSONAL) {
      Put(a, "CSTM01", 6);
      Put32(a, 0);
    } else if (book.nGold) {
      Put(a, "SSS\0" "02", 6);
      Put32(a, book.nGold);
    } else {
      Put(a, "SSS\0" "01", 6);
    }

    Put32(a, (uint32_t)nPages);
    for (size_t i = 0; i < nPages; i++) {
      const Page & page = book.aPages[i];
      Put(a, "ST", 2);
      Put32(a, (page.nFlags & ~1u) | (kind == SHARED ? 1u : 0u));
      Put(a, page.sName.c_str(), page.sName.size() < kNameMax ? page.sName.size() : kNameMax);
      a.push_back(0);
      Put(a, page.aItems.data(), page.aItems.size());
    }

    for (size_t i = 0; i < nPages; i++) {
      Put32(a, (uint32_t)book.aPages[i].aItems.size());
    }
    Put32(a, (uint32_t)nPages);
    Put32(a, Crc32(a.data(), a.size()));
    Put(a, kTrailer, sizeof(kTrailer));
    return a;
}

bool Read(eKind kind, const uint8_t * pData, size_t nSize, const Measure & fnMeasure, Book & book) {
    book = Book();
    if (!nSize) {
      return true;
    }
    if (nSize > kFileBytesMax) {
      return false;
    }

    // The trailer, when it is there, has to be right.
    std::vector<uint32_t> aLengths;
    size_t nEnd = nSize;
    bool bTrailer = false;
    if (nSize >= 12 && !memcmp(pData + nSize - 4, kTrailer, sizeof(kTrailer))) {
      const uint32_t nPages = Get32(pData + nSize - 12);
      if (Crc32(pData, nSize - 8) != Get32(pData + nSize - 8) || nPages > kPagesMax || nSize - 12 < (size_t)nPages * 4) {
        return false;
      }
      nEnd = nSize - 12 - (size_t)nPages * 4;
      for (uint32_t i = 0; i < nPages; i++) {
        aLengths.push_back(Get32(pData + nEnd + (size_t)i * 4));
      }
      bTrailer = true;
    }

    Reader in{pData, nEnd};
    uint32_t nUnused;
    if (kind == PERSONAL) {
      if (!in.Is("CSTM01", 6) || !in.U32(nUnused)) {
        return false;
      }
    } else if (in.Is("SSS\0" "02", 6)) {
      if (!in.U32(book.nGold)) {
        return false;
      }
    } else if (!in.Is("SSS\0" "01", 6)) {
      return false;
    }

    uint32_t nPages;
    if (!in.U32(nPages) || nPages > kPagesMax || (bTrailer && nPages != aLengths.size())) {
      return false;
    }

    for (uint32_t i = 0; i < nPages; i++) {
      Page page;
      if (!in.Is("ST", 2)) {
        return false;
      }
      // Older files have no flags: there the list follows the name at once.
      const void * pNameEnd = memchr(pData + in.at, 0, in.Left());
      const size_t nName = pNameEnd ? (size_t)((const uint8_t*)pNameEnd - (pData + in.at)) : in.Left();
      if ((bTrailer || !in.ListAt(nName + 1)) && !in.U32(page.nFlags)) {
        return false;
      }
      if (!in.Text(page.sName) || !in.ListAt(0)) {
        return false;
      }
      if (page.sName.size() > kNameMax) {
        page.sName.resize(kNameMax);
      }

      const size_t nLength = bTrailer ? aLengths[i] : fnMeasure ? fnMeasure(pData + in.at, in.Left()) : 0;
      if (nLength < 4 || nLength > in.Left() || nLength > kPageBytesMax) {
        return false;
      }
      page.aItems.assign(pData + in.at, pData + in.at + nLength);
      in.at += nLength;
      book.aPages.push_back(std::move(page));
    }

    return !bTrailer || in.at == nEnd;
}

} // namespace D2Game::PLAYER::StashFile
