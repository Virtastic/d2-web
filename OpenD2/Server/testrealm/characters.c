/*
 * The test host's characters: files <folder>/<name>.d2s. Any character that has such a file
 * is admitted, and what the engine saves goes back into it. Nobody is authenticated.
 */
#include <stdio.h>
#include <string.h>

#include "characters.h"

static od2_server ** gppServer = NULL;
static const char * gszFolder = NULL;

/* The character's file, or 0 for a name that could leave the folder. */
static int CharPath(const char * szName, char * szPath, size_t nSize) {
    if (!szName || !*szName || strchr(szName, '/') || strchr(szName, '.')) {
        return 0;
    }
    return (size_t)snprintf(szPath, nSize, "%s/%s.d2s", gszFolder, szName) < nSize;
}

static FILE * OpenCharacter(const char * szName, const char * szMode) {
    char szPath[1024];
    return CharPath(szName, szPath, sizeof(szPath)) ? fopen(szPath, szMode) : NULL;
}

static int32_t OD2_CALL ValidateJoin(void * pUser, const od2_join_request * pRequest, od2_join_grant * pGrant) {
    FILE * pFile = OpenCharacter(pRequest->char_name, "rb");
    (void)pUser;
    printf("testrealm: join of %s to game %u: %s\n", pRequest->char_name, (unsigned)pRequest->game_id,
        pFile ? "admitted" : "refused, no character file");
    fflush(stdout);
    if (!pFile) {
        return 0;
    }
    fclose(pFile);
    strcpy(pGrant->account_name, "test");
    return 1;
}

static void OD2_CALL LoadCharacter(void * pUser, const od2_character_request * pRequest) {
    static uint8_t aData[OD2_CHARACTER_SAVE_MAX];
    size_t nSize = 0;
    FILE * pFile = OpenCharacter(pRequest->char_name, "rb");
    (void)pUser;
    if (pFile) {
        nSize = fread(aData, 1, sizeof(aData), pFile);
        fclose(pFile);
    }
    printf("testrealm: load %s: %zu bytes\n", pRequest->char_name, nSize);
    fflush(stdout);
    if (nSize) {
        od2_character_deliver(*gppServer, pRequest->request_id, aData, (uint32_t)nSize);
    } else {
        od2_character_refuse(*gppServer, pRequest->request_id);
    }
}

static void OD2_CALL SaveCharacter(void * pUser, const od2_character_save * pSave) {
    FILE * pFile = OpenCharacter(pSave->char_name, "wb");
    (void)pUser;
    if (pFile) {
        fwrite(pSave->data, 1, pSave->size, pFile);
        fclose(pFile);
    }
    printf("testrealm: save %s: %u bytes%s\n", pSave->char_name, (unsigned)pSave->size,
        pFile ? "" : ", not written");
    fflush(stdout);
}

int CharactersSetup(od2_server ** ppServer, int argc, char ** argv, od2_realm_callbacks * pRealm) {
    if (argc < 2 || argv[1][0] == '-') {
        fprintf(stderr, "usage: testrealm <characters folder> [-exitafter <seconds>] [-classic]\n");
        return 0;
    }
    gppServer = ppServer;
    gszFolder = argv[1];
    pRealm->validate_join = &ValidateJoin;
    pRealm->load_character = &LoadCharacter;
    pRealm->save_character = &SaveCharacter;
    return 1;
}
