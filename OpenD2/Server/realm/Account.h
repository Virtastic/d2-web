/*
 *  */
#ifndef D2REALM_ACCOUNT_H
#define D2REALM_ACCOUNT_H

#include <stdint.h>

#include <string>

namespace Realm {

/* A new one-time code for an account there is, good for a day; empty when it cannot be kept. */
std::string IssueReset(const std::string& sAccount);
/* The salt and verifier of a code still good. */
bool LoadReset(const std::string& sAccount, uint8_t aSalt[32], uint8_t aVerifier[32]);
void ClearReset(const std::string& sAccount);

/* The host's bans (Admin.cpp): an account, and with it the address it came from, if one is given.
   A banned address reaches neither service. Ending an account's ban ends its addresses' too.
   Store.h has Banned(). */
bool AddressBanned(const std::string& sIp);
bool Ban(const std::string& sAccount, const std::string& sIp);
bool Unban(const std::string& sAccount);

/* An account's address, optional: kept in accounts/<account>.email, in no log and in no answer.
   SetEmail takes an empty one to remove it. ChangeEmail needs the one kept (the client's
   "Change Email" screen, which asks no password). */
bool ValidEmail(const std::string& s);
bool HasEmail(const std::string& sAccount);
bool SetEmail(const std::string& sAccount, const std::string& sEmail);
bool ChangeEmail(const std::string& sAccount, const std::string& sOld, const std::string& sNew);

}  // namespace Realm

#endif
