#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2RealmCharListCacheEntryStrc;
struct D2WinButton;

extern char PreferredClosedRealm[256];
extern ::D2WinButton * gpCharSelScreenControl;
extern char PreferedClosedRealm2[256];
extern uint32_t gbCharSelectInProgress;
extern int nCharacterSelectionIndex;
extern uint32_t gnCharSelLoadedCharCount;
extern uint32_t gnCharSelCreateNewButtonClickCount;
extern D2RealmCharListCacheEntryStrc * gpRealmCharListCache;
