/*
 * d2realm's chat and login service. Every format is the 1.14d client's, from Source/Bnclient.
 */
#include <arpa/inet.h>

#include <set>

#include "Account.h"
#include "Realm.h"
#include "Rules.h"
#include "Store.h"

namespace Realm {

namespace {

bool ParseIp(const std::string& sIp, uint8_t aIp[4]) {
    return inet_pton(AF_INET, sIp.c_str(), aIp) == 1;
}

constexpr uint32_t kProductClassic = 0x44324456; /* 'D2DV' */
constexpr uint32_t kProductExpansion = 0x44325850; /* 'D2XP' */
constexpr uint32_t kVersionByte = 0x0e;           /* net_sid.cpp SendAuthInfo */

/* The client takes the first field as the logon it must use: 1 is SRP, which keeps the
   password off the wire and out of the account files (BnSend.cpp SendLogonRequest). */
constexpr uint32_t kLogonSrp = 1;

/* SID_AUTH_INFO (net_sid.cpp SendAuthInfo -> IncomingAuthInfo). */
bool AuthInfo(Conn& tConn, Reader& tBody) {
    tBody.U32(); /* protocol */
    tBody.U32(); /* platform */
    uint32_t nProduct = tBody.U32();
    uint32_t nVersion = tBody.U32();
    if (!tBody.Ok() || (nProduct != kProductClassic && nProduct != kProductExpansion) ||
        nVersion != kVersionByte) {
        LogRefused(tConn.sIp, "not the 1.14d client");
        return false;
    }
    tConn.bExpansion = nProduct == kProductExpansion;
    RandomBytes(&tConn.nServerToken, sizeof(tConn.nServerToken));

    Writer tReply;
    tReply.U32(kLogonSrp).U32(tConn.nServerToken).U32(0 /* UDP */).U32(0).U32(0 /* file time */);
    /* The version check file and formula. The client built here does not fetch or run it
       (net_sid.cpp IncomingAuthInfo). */
    tReply.Str("ver-IX86-1.mpq").Str("A=1 B=1 C=1 4 A=A^S B=B^C C=C^A A=A^B");
    SendBncs(tConn, 0x50, tReply);
    return true;
}

/* SID_AUTH_CHECK (net_sid.cpp SendAuthCheck -> IncomingAuthCheck): result 0 passes. The key
   hashes and the executable's checksum are not judged: this realm has nothing to hold them
   against. */
bool AuthCheck(Conn& tConn, Reader& tBody) {
    tBody.U32(); /* client token */
    tBody.U32(); /* executable version */
    tBody.U32(); /* executable hash */
    uint32_t nKeys = tBody.U32();
    if (!tBody.Ok() || nKeys < 1 || nKeys > 2) {
        return false;
    }
    tConn.bVersionChecked = true;
    Writer tReply;
    tReply.U32(0).Str("");
    SendBncs(tConn, 0x51, tReply);
    Log("#%u version check passed (%s)", tConn.nId, tConn.bExpansion ? "expansion" : "classic");
    return true;
}

/* SID_LOGONRESPONSE2 with status 6 (net_sid.cpp IncomingLogonResponse2): the client keeps the
   words and shows them in a box once the logon it waits for is answered as failed. The answers
   of an SRP logon have no words it reads. */
void Say(Conn& tConn, const std::string& sText) {
    Writer tReply;
    tReply.U32(6).Str(sText);
    SendBncs(tConn, 0x3a, tReply);
}

/* Guessing, in five minutes: ten wrong passwords for one account from one address, fifty
   from one address over all accounts, and then no more are taken from it. An account that a
   hundred have been tried on from anywhere answers everybody slowly, and refuses nobody for
   it: a stranger cannot keep its owner out. Accounts: at most as many made from one address in
   an hour as the rules say. */
constexpr int kMaxGuesses = 10;
constexpr int kMaxAddressGuesses = 50;
constexpr int kSlowGuesses = 100;
constexpr int64_t kSlowMs = 5000;
constexpr int64_t kGuessWindowMs = 5 * 60 * 1000;
constexpr int64_t kAccountWindowMs = 60 * 60 * 1000;

/* Whether a password for the account is taken from this connection's address. */
bool MayGuess(const Conn& tConn, const std::string& sName) {
    const std::string sFrom = "logon " + Guesser(tConn.sIp);
    return Allowed(sFrom, kMaxAddressGuesses, kGuessWindowMs) &&
        Allowed(sFrom + " " + Lower(sName), kMaxGuesses, kGuessWindowMs);
}

void WrongGuess(const Conn& tConn, const std::string& sName) {
    const std::string sFrom = "logon " + Guesser(tConn.sIp);
    Allow(sFrom, kMaxAddressGuesses, kGuessWindowMs);
    Allow(sFrom + " " + Lower(sName), kMaxGuesses, kGuessWindowMs);
    Allow("logon-of " + Lower(sName), kSlowGuesses, kGuessWindowMs);
}

/* Holds back the challenge, without which nothing can be tried. */
void SlowIfGuessed(Conn& tConn, const std::string& sName) {
    if (!Allowed("logon-of " + Lower(sName), kSlowGuesses, kGuessWindowMs)) {
        tConn.nHoldUntilMs = NowMs() + kSlowMs;
    }
}

/* SID_AUTH_ACCOUNTCREATE (net_sid.cpp SendAuthAccountCreate -> IncomingAuthAccountCreate):
   salt, verifier, name. 0 made, 4 taken, 7 blank, 8 bad characters, and one of this realm's own:
   0x20 too many from the address (retail's client reads any it does not know as 4). */
bool AccountCreate(Conn& tConn, Reader& tBody) {
    uint8_t aSalt[32], aVerifier[32];
    tBody.Raw(aSalt, sizeof(aSalt));
    tBody.Raw(aVerifier, sizeof(aVerifier));
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    uint32_t nStatus = 4;
    if (sName.empty()) {
        nStatus = 7;
    } else if (!ValidAccountName(sName)) {
        nStatus = 8;
    } else if (!Rules().bNewAccounts && !LoadAccount(sName, aSalt, aVerifier)) {
        /* No result of account creation has words for this: the client is told it worked, logs
           on at once, and is answered there. */
        tConn.sRefused = sName;
        nStatus = 0;
        LogRefused(tConn.sIp, "new accounts are closed");
    } else if (Allow("create " + Guesser(tConn.sIp), Rules().nAccountsPerHour, kAccountWindowMs)) {
        StoreResult eResult = CreateAccount(sName, aSalt, aVerifier);
        nStatus = eResult == STORE_OK ? 0 : 4;
        if (eResult == STORE_OK) {
            tConn.sMade = sName;
        }
        Log("#%u account %s: %s", tConn.nId, sName.c_str(), eResult == STORE_OK ? "made" : "not made");
    } else {
        LogRefused(tConn.sIp, "too many accounts");
        nStatus = 0x20;
    }
    Writer tReply;
    tReply.U32(nStatus);
    SendBncs(tConn, 0x52, tReply);
    return true;
}

/* SID_AUTH_ACCOUNTLOGON (net_sid.cpp SendAuthAccountLogon -> IncomingAuthAccountLogon):
   A, name; answered with status, salt, B. Status 1: no such account, 2 here: too many tries. */
bool AccountLogon(Conn& tConn, Reader& tBody) {
    uint8_t aPublic[32];
    tBody.Raw(aPublic, sizeof(aPublic));
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    tConn.sAccount.clear();
    tConn.tSrp = SrpSession();
    tConn.bSrpChanges = false;
    const std::string sRefused = std::move(tConn.sRefused);
    tConn.sRefused.clear();
    if (!sRefused.empty() && Lower(sRefused) == Lower(sName)) {
        Say(tConn, "New accounts are closed on this realm. Ask the person who runs it for one.");
        uint8_t aNone[20] = {0};
        Writer tReply;
        tReply.U32(0x0f).Raw(aNone, sizeof(aNone)).Str("");
        SendBncs(tConn, 0x54, tReply);
        return true;
    }
    uint8_t aSalt[32] = {0}, aVerifier[32];
    uint32_t nStatus = 1;
    if (!MayGuess(tConn, sName)) {
        LogRefused(tConn.sIp, "logon, too many failures");
        nStatus = 2;
    } else if (LoadAccount(sName, aSalt, aVerifier) &&
        SrpBegin(tConn.tSrp, Upper(sName), aSalt, aVerifier, aPublic)) {
        nStatus = 0;
        tConn.sLogonName = sName;
        SlowIfGuessed(tConn, sName);
    }
    Writer tReply;
    tReply.U32(nStatus).Raw(aSalt, 32).Raw(tConn.tSrp.aServerPublic, 32);
    SendBncs(tConn, 0x53, tReply);
    return true;
}

/* One logon for each account: whether another connection has it. A closed one is gone from
   the list; one whose peer vanished without a word stays until the idle limit. */
bool LoggedOn(const std::string& sAccount, const Conn& tSelf) {
    for (const Conn& tConn : Connections()) {
        if (&tConn != &tSelf && tConn.eService == SERVICE_BNCS && !tConn.bDead &&
            Lower(tConn.sAccount) == Lower(sAccount)) {
            return true;
        }
    }
    return false;
}

/* SID_AUTH_ACCOUNTLOGONPROOF (net_sid.cpp SendAuthAccountLogonProof ->
   IncomingAuthAccountLogonProof): M1, answered with status (2 wrong password), M2, text. */
bool AccountProof(Conn& tConn, Reader& tBody) {
    uint8_t aProof[20];
    tBody.Raw(aProof, sizeof(aProof));
    if (!tBody.Ok() || !tConn.tSrp.bActive || tConn.bSrpChanges) {
        return false;
    }
    tConn.tSrp.bActive = false; /* one proof for each challenge */
    uint8_t nDiffer = 0;
    for (int i = 0; i < 20; i++) {
        nDiffer |= aProof[i] ^ tConn.tSrp.aExpectedProof[i];
    }
    Writer tReply;
    /* Asked again: a challenge taken before the limit was reached is no way round it. */
    const bool bTaken = MayGuess(tConn, tConn.sLogonName);
    if (nDiffer || !bTaken) {
        if (bTaken) {
            WrongGuess(tConn, tConn.sLogonName);
        }
        uint8_t aNone[20] = {0};
        tReply.U32(2).Raw(aNone, sizeof(aNone)).Str("");
        Log("#%u %s: wrong password", tConn.nId, tConn.sLogonName.c_str());
    } else if (LoggedOn(tConn.sLogonName, tConn)) {
        /* Told only after the password proved right, so a stranger learns nothing. The client
           knows 0 and 2 by name: any other status is its general logon failure. */
        uint8_t aNone[20] = {0};
        tReply.U32(0x0f).Raw(aNone, sizeof(aNone)).Str("This account is already logged on.");
        Log("#%u %s: refused, already logged on", tConn.nId, tConn.sLogonName.c_str());
    } else if (Banned(tConn.sLogonName)) {
        uint8_t aNone[20] = {0};
        const std::string sNotice = BanNotice(tConn.sLogonName);
        Say(tConn, sNotice);
        tReply.U32(0x0f).Raw(aNone, sizeof(aNone)).Str(sNotice);
        Log("#%u %s: refused, banned", tConn.nId, tConn.sLogonName.c_str());
    } else {
        tConn.sAccount = tConn.sLogonName;
        ClearReset(tConn.sAccount); /* the password was not forgotten */
        if (Lower(tConn.sMade) == Lower(tConn.sAccount) && !HasEmail(tConn.sAccount)) {
            /* SID_SETEMAIL, empty, ahead of the answer: the client then shows its screen for
               registering an address (Launcher.cpp EnterEmailMessagePumper). */
            SendBncs(tConn, 0x59, Writer());
        }
        tConn.sMade.clear();
        tReply.U32(0).Raw(tConn.tSrp.aServerProof, 20).Str("");
        Log("#%u %s logged on", tConn.nId, tConn.sAccount.c_str());
    }
    SendBncs(tConn, 0x54, tReply);
    return true;
}

/* A challenge is for one password. While a reset code is out, "Change Password" asks for the
   code; one that does not prove it is asked for their own password the next time. By account
   and address, so what one stranger tries changes nothing for anybody else. */
std::set<std::string> gaOwnNext;

std::string Asker(const Conn& tConn, const std::string& sName) {
    return Guesser(tConn.sIp) + " " + Lower(sName);
}

/* SID_AUTH_ACCOUNTCHANGE (net_sid.cpp SendAuthAccountChange -> IncomingAuthAccountChange):
   A, name; answered with status (0 go on, 1 no such account), salt, B. A logon of its own: the
   old password (or a reset code) is proved as in SID_AUTH_ACCOUNTLOGON and counts against the
   same limits. */
bool AccountChange(Conn& tConn, Reader& tBody) {
    uint8_t aPublic[32];
    tBody.Raw(aPublic, sizeof(aPublic));
    std::string sName = tBody.Str(31);
    if (!tBody.Ok()) {
        return false;
    }
    tConn.tSrp = SrpSession();
    tConn.bSrpChanges = true;
    uint8_t aSalt[32] = {0}, aVerifier[32];
    uint32_t nStatus = 1;
    if (!MayGuess(tConn, sName)) {
        LogRefused(tConn.sIp, "password change, too many failures");
        nStatus = 2; /* a status the client takes as a failure */
    } else {
        tConn.bSrpReset = !gaOwnNext.erase(Asker(tConn, sName)) && LoadReset(sName, aSalt, aVerifier);
        if ((tConn.bSrpReset || LoadAccount(sName, aSalt, aVerifier)) &&
            SrpBegin(tConn.tSrp, Upper(sName), aSalt, aVerifier, aPublic)) {
            nStatus = 0;
            tConn.sLogonName = sName;
            SlowIfGuessed(tConn, sName);
        }
    }
    Writer tReply;
    tReply.U32(nStatus).Raw(aSalt, 32).Raw(tConn.tSrp.aServerPublic, 32);
    SendBncs(tConn, 0x55, tReply);
    return true;
}

/* SID_AUTH_ACCOUNTCHANGEPROOF (SendAuthAccountChangeProof -> IncomingAuthAccountChangeProof):
   M1 of the old password, the new salt and verifier; answered with status (2 wrong password)
   and M2. */
bool AccountChangeProof(Conn& tConn, Reader& tBody) {
    uint8_t aProof[20], aSalt[32], aVerifier[32];
    tBody.Raw(aProof, sizeof(aProof));
    tBody.Raw(aSalt, sizeof(aSalt));
    tBody.Raw(aVerifier, sizeof(aVerifier));
    if (!tBody.Ok() || !tConn.tSrp.bActive || !tConn.bSrpChanges) {
        return false;
    }
    tConn.tSrp.bActive = false;
    uint8_t nDiffer = 0;
    for (int i = 0; i < 20; i++) {
        nDiffer |= aProof[i] ^ tConn.tSrp.aExpectedProof[i];
    }
    uint32_t nStatus = 0;
    uint8_t aServer[20] = {0};
    const bool bTaken = MayGuess(tConn, tConn.sLogonName);
    if (nDiffer || !bTaken) {
        if (bTaken) {
            WrongGuess(tConn, tConn.sLogonName);
        }
        nStatus = 2;
        if (tConn.bSrpReset) {
            if (gaOwnNext.size() >= 1000) {
                gaOwnNext.clear();
            }
            gaOwnNext.insert(Asker(tConn, tConn.sLogonName));
        }
        Log("#%u %s: password not changed, wrong password", tConn.nId, tConn.sLogonName.c_str());
    } else if (ChangeAccount(tConn.sLogonName, aSalt, aVerifier)) {
        ClearReset(tConn.sLogonName);
        memcpy(aServer, tConn.tSrp.aServerProof, sizeof(aServer));
        Log("#%u %s: password changed", tConn.nId, tConn.sLogonName.c_str());
    } else {
        nStatus = 1;
        Log("#%u %s: password not changed, not stored", tConn.nId, tConn.sLogonName.c_str());
    }
    /* The 1.14d client waits for 0x56 and then reads the result its handler never writes (its 0x56 handler sets only a flag): it shows "password incorrect" after a
       change that worked. The result it reads is the one SID_CHANGEPASSWORD (0x31) sets, 1 for
       changed, so that goes first. */
    Writer tResult;
    tResult.U32(nStatus == 0);
    SendBncs(tConn, 0x31, tResult);
    Writer tReply;
    tReply.U32(nStatus).Raw(aServer, sizeof(aServer));
    SendBncs(tConn, 0x56, tReply);
    return true;
}

/* SID_RESETPASSWORD (BnSend.cpp SendResetPassword): account, address, from the login screen.
   The client waits for nothing and says its own piece. This realm sends no mail, so there is
   nothing to do, the same whether or not there is such an account. */
bool ResetPassword(Conn& tConn) {
    Log("#%u asked for a new password by mail: the realm sends none", tConn.nId);
    return true;
}

/* SID_CHANGEEMAIL (SendChangeEmail): account, the old address, the new one. No answer either
   way, so it tells nobody which accounts there are or what their address is. */
bool ChangeAccountEmail(Conn& tConn, Reader& tBody) {
    const std::string sName = tBody.Str(31);
    const std::string sOld = tBody.Str(255);
    const std::string sNew = tBody.Str(255);
    if (!tBody.Ok()) {
        return false;
    }
    /* A guess at an address, counted by who asks and by nothing else. */
    if (Allow("email " + Guesser(tConn.sIp), 5, kAccountWindowMs) && ChangeEmail(sName, sOld, sNew)) {
        Log("#%u %s: e-mail changed", tConn.nId, sName.c_str());
    }
    return true;
}

/* SID_SETEMAIL (SendSetEmail): the address, or empty for "don't register". Only for the account
   logged on, and only where it has none. */
bool SetAccountEmail(Conn& tConn, Reader& tBody) {
    const std::string sEmail = tBody.Str(255);
    if (tBody.Ok() && !sEmail.empty() && !HasEmail(tConn.sAccount) && SetEmail(tConn.sAccount, sEmail)) {
        Log("#%u %s: e-mail registered", tConn.nId, tConn.sAccount.c_str());
    }
    return tBody.Ok();
}

/* The terms the client shows before it makes an account (MainMenus.cpp
   UIMenuShowTermsOfService reads the file it downloads by this name). */
const char kTerms[] =
    "This is a private server, run by the person who gave you its address.\r\n"
    "\r\n"
    "It is not connected to Blizzard Entertainment or Battle.net.\r\n"
    "Do not use a password you use anywhere else.\r\n";

}  // namespace

/* The download request (BnDownload.cpp InitiateFileDownload, BnetDownloadFileII): version,
   platform, product, banner id and type, start offset, file time, name. The answer: header
   length, file size, banner id and type, file time, name, then the bytes from the offset. Only
   the terms are served, under a name checked letter by letter: the client writes a file of
   that name to its disk. */
bool HandleFileRequest(Conn& tConn, Reader& tBody) {
    tBody.U16(); /* protocol version */
    tBody.U32(); /* platform */
    tBody.U32(); /* product */
    tBody.U32(); /* banner id */
    tBody.U32(); /* banner type */
    uint32_t nStart = tBody.U32();
    tBody.U32();
    tBody.U32(); /* the client's file time */
    std::string sName = tBody.Str(64);
    const std::string sHead = "tos-unicode_", sTail = ".txt";
    if (!tBody.Ok() || sName.size() < sHead.size() + sTail.size() + 2 ||
        sName.size() > sHead.size() + sTail.size() + 3 || sName.compare(0, sHead.size(), sHead) ||
        sName.compare(sName.size() - sTail.size(), sTail.size(), sTail)) {
        return false;
    }
    for (size_t i = sHead.size(); i < sName.size() - sTail.size(); i++) {
        char c = sName[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
            return false;
        }
    }
    uint32_t nSize = (uint32_t)(sizeof(kTerms) - 1);
    if (nStart > nSize) {
        nStart = 0;
    }
    Writer tReply;
    tReply.U32((uint32_t)(24 + sName.size() + 1)).U32(nSize).U32(0).U32(0);
    tReply.U32(0).U32(0x01d00000 /* a fixed file time */).Str(sName);
    tReply.Raw(kTerms + nStart, nSize - nStart);
    tConn.aOut.insert(tConn.aOut.end(), tReply.a.begin(), tReply.a.end());
    Log("#%u sent the terms", tConn.nId);
    return true;
}

namespace {

/* SID_QUERYREALMS2 (MainMenus.cpp reads it): unused, count, then for each a word, the name
   and a description. */
bool QueryRealms(Conn& tConn) {
    Log("#%u asked for the realms", tConn.nId);
    Writer tReply;
    const RealmRules& tRules = Rules();
    tReply.U32(0).U32(1).U32(1).Str(tRules.sName)
        .Str(tRules.sDescription.empty() ? "Characters kept on this server" : tRules.sDescription);
    SendBncs(tConn, 0x40, tReply);
    return true;
}

/* SID_LOGONREALMEX (BnSend.cpp SendLogonRealmEx -> MainMenus.cpp ConnectToRealm): the answer
   is a cookie, a status, two words, the realm service's address and port (big endian), twelve
   words and the account's name; McpConnect.cpp SendStartUp gives the words back. The hash the
   client sends is of a fixed password: the logon on this connection is what proves who asks. */
bool LogonRealm(Conn& tConn, Reader& tBody) {
    uint8_t aIgnored[24];
    tBody.Raw(aIgnored, sizeof(aIgnored));
    tBody.Str(63); /* there is one realm: a client that has its earlier name means this one */
    if (!tBody.Ok()) {
        return false;
    }
    Log("#%u asked for the realm", tConn.nId);
    uint8_t aIp[4];
    Writer tReply;
    if (!ParseIp(Settings().sPublicIp, aIp)) {
        tReply.U32(0).U32(0x80000001u); /* 8 bytes: refused */
    } else {
        uint32_t aWords[16];
        IssueTicket(tConn, aWords);
        for (int i = 0; i < 4; i++) {
            tReply.U32(aWords[i]);
        }
        tReply.Raw(aIp, 4).U8(Settings().nMcpPort >> 8).U8(Settings().nMcpPort).U16(0);
        for (int i = 4; i < 16; i++) {
            tReply.U32(aWords[i]);
        }
        tReply.Str(tConn.sAccount);
    }
    SendBncs(tConn, 0x3e, tReply);
    return true;
}

/* The profile's three fields, by the names the client asks for them (ChatDlg.cpp
   gaszChatDlgProfileKeys), and what its edit boxes take. They are shown to whoever clicks the
   player in a channel; nothing else of an account is given out under any name. */
const char* const kProfileKeys[3] = {"profile\\sex", "profile\\location", "profile\\description"};
constexpr size_t kProfileSizes[3] = {8, 40, 200};

int ProfileKey(const std::string& sKey) {
    for (int i = 0; i < 3; i++) {
        if (sKey == kProfileKeys[i]) {
            return i;
        }
    }
    return -1;
}

std::vector<std::string> LoadProfile(const std::string& sAccount) {
    std::vector<std::string> aValues(3);
    const std::string s = ReadAccountFile(sAccount, ".profile");
    size_t nAt = 0;
    for (std::string& sValue : aValues) {
        size_t nEnd = s.find('\0', nAt);
        if (nEnd == std::string::npos) {
            break;
        }
        sValue = s.substr(nAt, nEnd - nAt);
        nAt = nEnd + 1;
    }
    return aValues;
}

/* SID_READUSERDATA (BnSend.cpp SendReadUserData): accounts, keys, a request id, the names. The
   client waits for the answer with "please wait" up, so there always is one. */
bool ReadUserData(Conn& tConn, Reader& tBody) {
    const uint32_t nAccounts = tBody.U32();
    const uint32_t nKeys = tBody.U32();
    const uint32_t nRequest = tBody.U32();
    if (!tBody.Ok() || nAccounts != 1 || nKeys > 8) {
        return false;
    }
    const std::string sAccount = tBody.Str(31);
    const std::vector<std::string> aValues = LoadProfile(sAccount);
    Writer tReply;
    tReply.U32(1).U32(nKeys).U32(nRequest);
    for (uint32_t i = 0; i < nKeys; i++) {
        const int nKey = ProfileKey(tBody.Str(63));
        tReply.Str(nKey < 0 ? std::string() : aValues[nKey]);
    }
    if (!tBody.Ok()) {
        return false;
    }
    SendBncs(tConn, 0x26, tReply);
    return true;
}

/* SID_WRITEUSERDATA (BnSend.cpp SendWriteUserData): accounts, keys, the account, the names,
   then the values. No answer. Only the account that is logged on is written. */
bool WriteUserData(Conn& tConn, Reader& tBody) {
    const uint32_t nAccounts = tBody.U32();
    const uint32_t nKeys = tBody.U32();
    if (!tBody.Ok() || nAccounts != 1 || nKeys > 8) {
        return false;
    }
    const std::string sAccount = tBody.Str(31);
    std::vector<int> aKeys;
    for (uint32_t i = 0; i < nKeys; i++) {
        aKeys.push_back(ProfileKey(tBody.Str(63)));
    }
    std::vector<std::string> aValues = LoadProfile(tConn.sAccount);
    for (uint32_t i = 0; i < nKeys; i++) {
        std::string sValue = tBody.Str(1023);
        if (aKeys[i] >= 0) {
            std::string sClean;
            for (char c : sValue) {
                if (((uint8_t)c >= 0x20 && c != 0x7f) || c == '\r' || c == '\n') {
                    sClean += c;
                }
            }
            aValues[aKeys[i]] = sClean.substr(0, kProfileSizes[aKeys[i]]);
        }
    }
    if (!tBody.Ok()) {
        return false;
    }
    if (Lower(sAccount) == Lower(tConn.sAccount) && Allow("profile " + Lower(tConn.sAccount), 20, 60 * 1000)) {
        std::string s;
        for (const std::string& sValue : aValues) {
            s += sValue;
            s += '\0';
        }
        WriteAccountFile(tConn.sAccount, ".profile", s);
    }
    return true;
}

}  // namespace

bool HandleBncs(Conn& tConn, uint8_t nId, Reader& tBody) {
    switch (nId) {
        case 0x00: /* keepalive */
        case 0x25: /* ping */
            return true;
        case 0x50:
            return AuthInfo(tConn, tBody);
    }
    if (!tConn.nServerToken) {
        return false;
    }
    switch (nId) {
        case 0x51:
            return AuthCheck(tConn, tBody);
    }
    if (!tConn.bVersionChecked) {
        return nId == 0x33; /* the client asks for a file before its check is answered */
    }
    switch (nId) {
        case 0x52:
            return AccountCreate(tConn, tBody);
        case 0x53:
            return AccountLogon(tConn, tBody);
        case 0x54:
            return AccountProof(tConn, tBody);
        case 0x55:
            return AccountChange(tConn, tBody);
        case 0x56:
            return AccountChangeProof(tConn, tBody);
        case 0x5a:
            return ResetPassword(tConn);
        case 0x5b:
            return ChangeAccountEmail(tConn, tBody);
    }
    if (tConn.sAccount.empty()) {
        Log("#%u bncs %02x ignored before logon", tConn.nId, nId);
        return true;
    }
    switch (nId) {
        case 0x0a:
            return EnterChat(tConn);
        case 0x0b:
            return ChannelList(tConn);
        case 0x0c: {
            const uint32_t nFlags = tBody.U32();
            std::string sChannel = tBody.Str(255);
            return tBody.Ok() && JoinChannel(tConn, sChannel, nFlags);
        }
        case 0x0e:
            return ChatCommand(tConn, tBody);
        case 0x10:
            /* Sent on the way into a game too: the name stays, so that commands typed in the
               game are taken and others can still whisper. */
            LeaveChat(tConn);
            return true;
        case 0x26:
            return ReadUserData(tConn, tBody);
        case 0x27:
            return WriteUserData(tConn, tBody);
        case 0x3e:
            return LogonRealm(tConn, tBody);
        case 0x40:
            return QueryRealms(tConn);
        case 0x46:
            return NewsInfo(tConn);
        case 0x59:
            return SetAccountEmail(tConn, tBody);
    }
    Log("#%u bncs %02x ignored (%zu bytes)", tConn.nId, nId, tBody.Left());
    return true;
}

}  // namespace Realm
