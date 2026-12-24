// The host environment (ReplayHost.h) of this build: the txt tables and data tables from D2Common's globals,
// the function addresses from the generated table (generated/ReplayTree.gen.cpp) and the asset keys from
// ReplayGame.cpp.
#pragma once

#include "OpenD2/Replay/ReplayHost.h"

namespace Replay {

const HostEnv & TreeHost();

// The generated table behind it: this build's function and its ID, sorted by ID.
struct TreeFunction {
    const void * pFunction;
    uint32_t nId;
};
const TreeFunction * TreeFunctions(uint32_t * pnCount);
bool TreeTxtRange(uint32_t nTable, const void ** ppBase, uint32_t * pnCount);
const void * TreeDataTables();
// The size of the server-to-client packet at p, by D2Net (ReplayGame.cpp); 0 when it cannot tell.
uint32_t TreeServerPacketSize(const uint8_t * p, uint32_t nAvail);

// The function of this build with this ID, or null when the table has none.
const void * TreeFunctionAt(uint32_t nId);

}  // namespace Replay
