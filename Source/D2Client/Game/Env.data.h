#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DataArrayStrc;

extern int gnWeatherCurrentTransitionState;

namespace D2Client::Draw::Weather {
extern int gnWeatherRngRangeMax;
extern int gnWeatherRngRangeMaxAct5;
extern int gnWeatherOffsetXModulo;
extern int gnWeatherParticleOffsetYModulo;
extern int gnWeatherRngRangeMin;
extern int gnWeatherRngRangeMinAct5;
extern D2DataArrayStrc * pEnvironmentSplashes;
extern D2DataArrayStrc * pEnvironmentBubbles;
extern D2DataArrayStrc * pEnvironmentParticles;
} // namespace D2Client::Draw::Weather
