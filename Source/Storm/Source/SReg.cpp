#include "Source/Storm/Source/SReg.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SSTR.h"
#include "Source/D2Headers/d2_platform.h"

namespace Storm::Source::SReg {

BOOL __stdcall SRegGetBaseKey(uint8_t byFlags, char * szText, int32_t nBufSize) {
    D2_CHECKS_BEGIN;
    D2_CHECK(szText);
    D2_CHECK(nBufSize);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    if (byFlags & 2) {
      SSTR::SStrCopy(szText, "Software\\Battle.net\\", nBufSize);
    } else {
      SSTR::SStrCopy(szText, "Software\\Blizzard Entertainment\\", nBufSize);
    }

    return 1;
}

// Worker for SRegDeleteValue: deletes one registry value.
BOOL __fastcall InternalDeleteEntry(DWORD byFlags, char * pszSubKey, LPCSTR szValueName) {
    LPCSTR szValue = szValueName;
    BOOL bSuccess = FALSE;
    char szKeyPath[MAX_PATH];
    HKEY hKey;
    szKeyPath[0] = '\0';
    if (!(byFlags & 0x10)) {
      SRegGetBaseKey((uint8_t)byFlags, szKeyPath, sizeof(szKeyPath));
    }

    SSTR::SStrPack(szKeyPath, pszSubKey, sizeof(szKeyPath));
    LSTATUS nUserError = 0;
    if ((byFlags & 5) != 4) {
      LSTATUS nError = RegOpenKeyExA(HKEY_CURRENT_USER, szKeyPath, 0, 0x20019, &hKey);
      if (!nError) {
        nError = RegDeleteValueA(hKey, szValue);
        if (nError) {
          nUserError = nError;
        }

        nError = RegCloseKey(hKey);
      }

      if (nError) {
        nUserError = nError;
      }

      if (!nUserError) {
        bSuccess = TRUE;
      }
    }

    LSTATUS nMachineError = 0;
    if ((byFlags & 5) != 1) {
      LSTATUS nError = RegOpenKeyExA(HKEY_LOCAL_MACHINE, szKeyPath, 0, 0x20019, &hKey);
      if (!nError) {
        nError = RegDeleteValueA(hKey, szValue);
        if (nError) {
          nMachineError = nError;
        }

        nError = RegCloseKey(hKey);
      }

      if (nError) {
        nMachineError = nError;
      }

      if (!nMachineError) {
        return TRUE;
      }
    }

    if (bSuccess) {
      return bSuccess;
    }

    if (nUserError) {
      SetLastError(nUserError);
    } else {
      SetLastError(nMachineError);
    }

    return *(volatile BOOL*)&bSuccess;
}

static BOOL __stdcall InternalLoadEntry(char * pszSubKey, LPCSTR szValueName, uint8_t byFlags, LPDWORD pdwType, LPBYTE pbData, DWORD dwBufSize, LPDWORD pdwDataLen) {
    char szKeyPath[260];
    *pdwDataLen = 0;
    HKEY hKey;
    hKey = (HKEY)0x0;
    LSTATUS dwErrCode;
    dwErrCode = 0x3f3;
    szKeyPath[0] = '\0';
    if (!(byFlags & 0x10)) {
      SRegGetBaseKey(byFlags, szKeyPath, 0x104);
    }

    SSTR::SStrPack(szKeyPath, pszSubKey, sizeof(szKeyPath));
    if (!(byFlags & 4)) {
      dwErrCode = RegOpenKeyExA(HKEY_CURRENT_USER, szKeyPath, 0, 0x20019, &hKey);
      if (!dwErrCode) {
        *pdwDataLen = dwBufSize;
        dwErrCode = RegQueryValueExA(hKey, szValueName, (LPDWORD)0x0, pdwType, pbData, pdwDataLen);
        RegCloseKey(hKey);
      }
    }
    if (dwErrCode && !(byFlags & 1)) {
      dwErrCode = RegOpenKeyExA(HKEY_LOCAL_MACHINE, szKeyPath, 0, 0x20019, &hKey);
      if (!dwErrCode) {
        *pdwDataLen = dwBufSize;
        dwErrCode = RegQueryValueExA(hKey, szValueName, (LPDWORD)0x0, pdwType, pbData, pdwDataLen);
        RegCloseKey(hKey);
      }
    }
    if (!dwErrCode) {
      return 1;
    }

    SetLastError(dwErrCode);
    return 0;
}

static int __stdcall InternalSaveEntry(char * pszSubKey, LPCSTR szValueName, uint32_t dwType, uint8_t * pbData, uint32_t dwDataLen, uint32_t dwFlags) {
    DWORD dwDisposition;
    HKEY hKey;
    char szKeyPath[260];
    uint8_t* pbDataLocal;
    pbDataLocal = pbData;
    szKeyPath[0] = '\0';
    if (!(dwFlags & 0x10)) {
      SRegGetBaseKey((uint8_t)dwFlags, szKeyPath, 0x104);
    }

    SSTR::SStrPack(szKeyPath, pszSubKey, sizeof(szKeyPath));
    DWORD dwErrCode;
    dwErrCode = RegCreateKeyExA((dwFlags & 4) != 0 ? HKEY_LOCAL_MACHINE : HKEY_CURRENT_USER, szKeyPath, 0, (LPSTR)0x0, 0, 0x20006, (LPSECURITY_ATTRIBUTES)0x0, &hKey, &dwDisposition);
    if (!dwErrCode) {
      dwErrCode = RegSetValueExA(hKey, szValueName, 0, dwType, pbDataLocal, dwDataLen);
      if (!dwErrCode) {
        if (dwFlags & 8) {
          dwErrCode = RegFlushKey(hKey);
          if (dwErrCode) {
            goto close_key_and_fail;
          }
        }

        dwErrCode = RegCloseKey(hKey);
        if (!dwErrCode) {
          return 1;
        }
      }

      close_key_and_fail:
      RegCloseKey(hKey);
    }

    SetLastError(dwErrCode);
    return 0;
}

BOOL __stdcall SRegDeleteValue(char * pszSubKey, LPCSTR szValueName, DWORD byFlags) {
    D2_CHECKS_BEGIN;
    D2_CHECK(pszSubKey);
    D2_CHECK(*pszSubKey != '\0');
    D2_CHECK(szValueName);
    D2_CHECK(*szValueName != '\0');
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    int nResult = InternalDeleteEntry(byFlags, pszSubKey, szValueName);
    return nResult;
}

int32_t __stdcall SRegLoadData(char * pszSubKey, char * szValueName, int32_t nFlags, LPBYTE pbData, DWORD dwBufSize, LPDWORD pdwDataLen) {
    D2_CHECKS_BEGIN;
    D2_CHECK(pszSubKey);
    D2_CHECK(*pszSubKey != '\0');
    D2_CHECK(szValueName);
    D2_CHECK(*szValueName != '\0');
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    LPDWORD pdwDataLenActual = pdwDataLen;
    if (!pdwDataLen) {
      pdwDataLenActual = (LPDWORD)&pszSubKey;
    }

    BOOL nResult = InternalLoadEntry(pszSubKey, szValueName, (uint8_t)nFlags, (LPDWORD)&szValueName, pbData, dwBufSize, pdwDataLenActual);
    return nResult;
}

BOOL __stdcall SRegLoadString(char * szSubKey, char * szValueName, int32_t nFlags, LPSTR szOutBuf, DWORD dwOutBufSize) {
    DWORD dwType;
    DWORD dwDataLen;
    D2_CHECKS_BEGIN;
    D2_CHECK(szSubKey);
    D2_CHECK(*szSubKey != '\0');
    D2_CHECK(szValueName);
    D2_CHECK(*szValueName != '\0');
    D2_CHECK(szOutBuf);
    D2_CHECK(dwOutBufSize);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    if (!InternalLoadEntry(szSubKey, szValueName, (uint8_t)nFlags, &dwType, (LPBYTE)szOutBuf, dwOutBufSize, &dwDataLen)) {
      return 0;
    }

    switch (dwType) {
      case 4: // REG_DWORD
        {
          DWORD dwValue = *(LPDWORD)szOutBuf;
          wsprintfA(szOutBuf, "%u", dwValue);
        }
        break;

      case 1: // REG_SZ
        szOutBuf[dwOutBufSize - 1 < dwDataLen ? dwOutBufSize - 1 : dwDataLen] = '\0';
        break;
    }

    return 1;
}

BOOL __stdcall SRegLoadValue(char * pTree, char * pKey, uint8_t byFlags, int32_t * pnOut) {
    D2_CHECKS_BEGIN;
    D2_CHECK(pTree);
    D2_CHECK(*pTree != '\0');
    D2_CHECK(pKey);
    D2_CHECK(*pKey != '\0');
    D2_CHECK(pnOut);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    DWORD dwType;
    char szBuffer[256];
    DWORD dwDataLen;
    szBuffer[0] = '\0';
    if (!InternalLoadEntry(pTree, pKey, byFlags, &dwType, (LPBYTE)szBuffer, 0x100, &dwDataLen)) {
      return 0;
    }

    switch (dwType) {
      case 4: // REG_DWORD
        *pnOut = *(int32_t*)szBuffer;
        break;

      case 1: // REG_SZ
        *pnOut = strtoul(szBuffer, nullptr, 0);
        break;
    }

    return 1;
}

BOOL __stdcall SRegSaveData(char * pszSubKey, LPCSTR szValueName, uint32_t nFlags, BYTE * pbData, DWORD dwDataLen) {
    D2_CHECKS_BEGIN;
    D2_CHECK(pszSubKey);
    D2_CHECK(*pszSubKey != '\0');
    D2_CHECK(szValueName);
    D2_CHECK(*szValueName != '\0');
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    if (!pbData) {
      pbData = (uint8_t*)"";
    }

    int nResult = InternalSaveEntry(pszSubKey, szValueName, (nFlags & 0x80 | 0x60) >> 5, pbData, dwDataLen, nFlags);
    return nResult;
}

BOOL __stdcall SRegSaveString(char * pszSubKey, LPCSTR szValueName, int32_t nFlags, char * pszValue) {
    D2_CHECKS_BEGIN;
    D2_CHECK(pszSubKey);
    D2_CHECK(*pszSubKey != '\0');
    D2_CHECK(szValueName);
    D2_CHECK(*szValueName != '\0');
    D2_CHECK(pszValue);
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    return InternalSaveEntry(pszSubKey, szValueName, 1, (uint8_t*)pszValue, SSTR::SStrLen(pszValue) + 1, nFlags);
}

BOOL __stdcall SRegSaveValue(char * szRegistry, LPCSTR szRegistryKey, int32_t nFlags, int32_t nValue) {
    D2_CHECKS_BEGIN;
    D2_CHECK(szRegistry);
    D2_CHECK(*szRegistry != '\0');
    D2_CHECK(szRegistryKey);
    D2_CHECK(*szRegistryKey != '\0');
    D2_CHECKS_END(SErr::SErrSetLastError(0x57), 0);
    int nResult = InternalSaveEntry(szRegistry, szRegistryKey, 4, (uint8_t*)&nValue, 4, nFlags);
    return nResult;
}

} // namespace Storm::Source::SReg