/*
 * Putting a backup back (Restore.cpp), over the host's channel (Admin.cpp).
 */
#ifndef D2REALM_RESTORE_H
#define D2REALM_RESTORE_H

#include <stdint.h>

#include <memory>
#include <string>
#include <vector>

namespace Realm {

/* Whether the realm could have written this: a path in the data folder, a folder's with a slash
   at its end, and a file's size. Only these go into a backup and come back out of one. */
bool DataPath(const std::string& sPath, uint64_t nSize);

/* Before the store is opened: finishes the swap of a restore a crash cut short, and removes what
   one left behind. False when the data cannot be made whole. */
bool RestoreRecover(const std::string& sData);

class Restore;

/* "restore <bytes>" or "restore-account <account> <bytes>", with what came after its line. Null
   when the request is not one that can be followed: sOut then has the answer. */
std::shared_ptr<Restore> StartRestore(const std::vector<std::string>& aWords, std::string sAhead, std::string& sOut);
/* Reads and does a little, at each tick. False once it is over, the answer then added to sOut. */
bool StepRestore(Restore& tRestore, int nFd, std::string& sOut);
/* Whether one is under way; no season ends meanwhile. */
bool RestoreRunning();

}  // namespace Realm

#endif
