#pragma once

#include "Source/D2Headers/d2_platform.h"

namespace D2Sound::Src::D2SoundFast {
// Ambient sound table for area-based background audio. Array of {char* szFilename, int bPlayed} entries.
// Count stored in gaAmbientSoundFlags. PlayNextAmbientSound iterates through this table, alternates with
// gaAmbientSoundEntryTable based on gnAmbientSoundLanguageCode flag. Reset by ResetAmbientSoundFlags. One
// ambient track: the .wav path and whether it has played in the current cycle.
struct D2AmbientSoundEntryStrc {
    char * szFilename;
    int bPlayed;
};
extern D2AmbientSoundEntryStrc gAmbientSoundTable[8];
extern D2AmbientSoundEntryStrc gaAmbientSoundEntryTable[8];
extern uint32_t gnAmbientSoundCount;
extern uint32_t gnAmbientSoundLanguageCode;
extern uint32_t gbAmbientSoundLangInitialized;
} // namespace D2Sound::Src::D2SoundFast
