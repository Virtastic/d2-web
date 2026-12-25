/*
 * The host's channel into the running realm (Admin.cpp says what it takes).
 */
#ifndef D2REALM_ADMIN_H
#define D2REALM_ADMIN_H

#include <string>

namespace Realm {

/* Listens on a Unix socket at sPath; an empty one: no channel. The realm runs without it when it
   cannot be made. */
void OpenAdmin(const std::string& sPath);
/* Serves what is ready, on the server's thread; waits for nothing. */
void PollAdmin();
void CloseAdmin();

}  // namespace Realm

#endif
