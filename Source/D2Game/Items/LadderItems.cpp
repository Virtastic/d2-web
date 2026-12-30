#include "Source/D2Game/Items/LadderItems.h"

#include <stdlib.h>

namespace D2Game::ITEMS::LadderItems {

namespace {

bool gbEverywhere = false;
bool gbConfigured = false;

} // namespace

void Configure(bool bEverywhere) {
    gbConfigured = true;
    gbEverywhere = bEverywhere;
}

bool Everywhere() {
    if (!gbConfigured) {
        const char * sz = getenv("D2_LADDER_ITEMS");
        Configure(sz && atoi(sz) == 1);
    }
    return gbEverywhere;
}

} // namespace D2Game::ITEMS::LadderItems
