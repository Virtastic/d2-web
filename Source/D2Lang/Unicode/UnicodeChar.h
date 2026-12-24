#pragma once

#include <cstdint>
#include "Source/D2Lang/D2Lang.globals.h"

// Unicode's lower-case table, the 512 bytes after the upper-case one.
extern uint16_t gnNpcMenuQuestIdTable[256];

// The original's 2-byte wide character class.
struct UnicodeChar {
    uint16_t wChar;

    UnicodeChar(uint16_t wValue = 0) : wChar(wValue) {}

    // Unicode::toUpper (D2Lang exports ?toUpper@Unicode@@QBE?AU1@XZ): only the first 256 code
    // points have an upper-case mapping (_toUpperTable); the rest map to themselves.
    UnicodeChar toUpper() const {
        return wChar < 0x100 ? D2Lang::Unicode::UNISYS::CharacterLookupTable[wChar] : wChar;
    }

    // Unicode::toLower (D2Lang exports ?toLower@Unicode@@QBE?AU1@XZ): the lower-case twin of toUpper.
    UnicodeChar toLower() const {
        return wChar < 0x100 ? gnNpcMenuQuestIdTable[wChar] : wChar;
    }

    // Unicode::isPipe (D2Lang exports ?isPipe@Unicode@@QBEHXZ): the 0xFF colour-code lead-in.
    int isPipe() const {
        if (wChar < 0x100) {
            return wChar == 0xff;
        }

        return 0;
    }

    // Unicode::isASCII: below 0x80.
    int isASCII() const {
        return wChar < 0x80;
    }
};
