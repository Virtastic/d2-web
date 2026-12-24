#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

namespace D2Client::GAME::Rendering {

void __stdcall ResetStats();
void __fastcall InitGamma(DWORD dwGamma);
void __stdcall SetCurrentEngineToOne();
bool HardwareLook();
uint8_t FadeAlpha(uint8_t nAlpha);
void __stdcall DrawRenderStats();
void __stdcall DrawUIFPSStats();
void __stdcall StatListResetIfNotUpdating();

} // namespace D2Client::GAME::Rendering