#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;

namespace D2Client::Engine::Particle {

void __stdcall AllocParticle(struct D2UnitStrc * pUnit);
void __stdcall FreeParticle(struct D2UnitStrc * pUnit);
int32_t __stdcall GetX(struct D2UnitStrc * pUnit);
int32_t __stdcall GetY(struct D2UnitStrc * pUnit);
int32_t __stdcall GetScreenZ(struct D2UnitStrc * pUnit);
int32_t __stdcall GetPosXShifted(struct D2UnitStrc * pUnit);
int32_t __stdcall GetPosYShifted(struct D2UnitStrc * pUnit);
int32_t __stdcall GetPosZShifted(struct D2UnitStrc * pUnit);
int32_t __stdcall GetPosZRaw(struct D2UnitStrc * pUnit);
void __stdcall SetPosVectorShifted(struct D2UnitStrc * pUnit, int32_t nPosX, int32_t nPosY, int32_t nPosZ);
void __stdcall SetOffsetVector(struct D2UnitStrc * pUnit, int32_t nOffsetX, int32_t nOffsetY, int32_t nOffsetZ, BOOL bShifted);
void __stdcall SetVelocityOffset(struct D2UnitStrc * pUnit, int32_t nVelX, int32_t nVelY, int32_t nVelZ, int32_t bShifted);
void __stdcall SetBoundsOffset(struct D2UnitStrc * pUnit, int32_t nBoundX, int32_t nBoundY, int32_t nBoundZ, int32_t bShifted);
void __stdcall SetBounceParams(struct D2UnitStrc * pUnit, int32_t nDurationFrames, int32_t nZAnimScale);
int32_t __stdcall GetBounceCount(struct D2UnitStrc * pUnit);
void __fastcall ClearLifetimeFlag(struct D2UnitStrc * pUnit);
void __stdcall UpdatePosition(struct D2UnitStrc * pUnit);
void __fastcall InitProjectile(struct D2UnitStrc * pUnit, int32_t nInitialHeight, int32_t nBounceCount);
void __fastcall SetAttachedToOwner(struct D2UnitStrc * pUnit, BOOL bReset);
void __stdcall SetStopped(struct D2UnitStrc * pUnit);
void __stdcall SetStoppedWithFade(struct D2UnitStrc * pUnit);
BOOL __stdcall IsStoppedOrFading(struct D2UnitStrc * pUnit);
void __fastcall SetReverseDirection(struct D2UnitStrc * pUnit, BOOL bReset);

} // namespace D2Client::Engine::Particle