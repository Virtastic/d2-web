#pragma once

#include "Source/D2Headers/d2_platform.h"

// Render buffer pitch (bytes per scanline) for tile drawing. Set by fpFillYBufferTable from nWidth parameter.
// Used by fpDrawVisTile, fpDrawBlendedVisTile, fpDrawRoofTile, fpDrawGroundTile to calculate Y-offsets when
// blitting tile data to framebuffer.
extern int32_t gRenderBufferPitch;
