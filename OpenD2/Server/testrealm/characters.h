/*
 * What the test host asks about players: the join and character callbacks of the realm
 * contract (opend2/server.h). A realm links testrealm.c with its own file in place of
 * characters.c.
 */
#ifndef TESTREALM_CHARACTERS_H
#define TESTREALM_CHARACTERS_H

#include "opend2/server.h"

/* Takes the host's own arguments (argv[1] on) and the server, before it runs; sets
 * validate_join, load_character and save_character. 0: the arguments do not serve. */
int CharactersSetup(od2_server ** ppServer, int argc, char ** argv, od2_realm_callbacks * pRealm);

#endif
