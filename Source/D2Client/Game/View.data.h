#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2SeedStrc;

extern D2SeedStrc gArcaneStarSeed;
extern int gnScaleFactor;

namespace D2Client::GAME::View {
extern D2SeedStrc gAncientsCloudSeed;
extern int gnSoundShakeVolume;
extern uint8_t * * gpViewPalPointerTable32x8;
extern uint8_t * gpViewPalByteTable32x16;
extern uint8_t * gpViewPalByteTable16x32;
extern uint8_t * * gpViewPalPointerTable32x32;
extern uint8_t * gpViewPalByteTable32x40;
} // namespace D2Client::GAME::View
