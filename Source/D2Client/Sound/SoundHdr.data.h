#pragma once

#include "Source/D2Headers/d2_platform.h"
#include "Source/globals/globals.h"

// Forward declarations
struct D2SoundListNodeStrc;
struct D2SoundsTxt;

extern D2CutsceneDescStrc gdwSoundHeaderCacheIndex[8];
extern D2SoundsTxt * pTxtSounds;
extern D2SoundListNodeStrc * gpSoundLRUListHead;
