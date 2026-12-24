// Data of module D2Sound that no single translation unit holds. Declarations another
// module references come first; the rest compile only inside D2Sound.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SoundSmpStrc;
struct IKsPropertySet;

namespace D2Sound {
extern uint32_t LanguageCode;
} // namespace D2Sound
namespace D2Sound::Sound {
extern GUID gIID_IDirectSound3DBuffer;
extern GUID gIID_IKsPropertySet;
extern uint8_t gEAXPropertyGuid_Reserved2[16];
extern IKsPropertySet * gpDirectSoundEAXInterface;
} // namespace D2Sound::Sound
