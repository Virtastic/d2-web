#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2GfxSettingsStrc;
struct D2RendererFunctionsStrc;

extern D2GfxSettingsStrc D2GFXRenderedData;
extern BOOL bD2GFX_Windowed;
extern uint32_t gnD2GFXResolutionMode;
extern D2RendererFunctionsStrc * RENDERER_CurrentRenderedFunctions;
// struct tagRECT rInitialWindowRect
// lpRect parameter of GetWindowRect
extern tagRECT rInitialWindowRect;
extern uint32_t EndCutScene2;
