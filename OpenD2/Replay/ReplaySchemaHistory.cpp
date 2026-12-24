// The schemas older logs were recorded with (ReplaySchemaDesc.h): none so far. When a change to the
// schema should keep older logs readable, add FormatDesc's lines of the schema before it here.
#include "OpenD2/Replay/ReplaySchemaDesc.h"

namespace Replay {

const HistoricalSchema * HistoricalSchemas(uint32_t * pnCount) {
    *pnCount = 0;
    return nullptr;
}

}  // namespace Replay
