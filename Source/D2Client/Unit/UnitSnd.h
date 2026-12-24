#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2DrlgTileDataStrc;
struct D2MonSoundsTxt;
struct D2RoomStrc;
struct D2UnitStrc;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eD2UnitType;

namespace D2Client::UNIT::UnitSnd {

int __fastcall GetSkillCastSound(struct D2UnitStrc * pUnit, uint32_t nAnimMode);
uint32_t __fastcall GetSkillStartSound(struct D2UnitStrc * pUnit, uint32_t nAnimMode);
void __fastcall ResolveSoundFromFlags(struct D2UnitStrc * pUnit, uint32_t nAnimFlags, int32_t bExcludePlayerMonster, int * pnSoundIdOut, int * pnSecondarySoundIdOut);
int __fastcall GetHitSound(struct D2UnitStrc * pSoundTable, uint32_t nAnimMode);
void __fastcall AllocUnitSfxData(struct D2UnitStrc * pUnit, int32_t nChannelHandle);
void __fastcall FreeSfxData(struct D2UnitStrc * pUnit, int32_t nSearchValue);
int32_t __fastcall GetMissileSound(struct D2UnitStrc * pUnit, int32_t nSound);
int __fastcall GetMissileLoopSound(struct D2UnitStrc * pUnit);
void __fastcall IterateUnitSfxData(struct D2UnitStrc * pUnit, int32_t bForceStop);
void __fastcall UpdatePositionalAudio(struct D2UnitStrc * pUnit);
int32_t __fastcall GetGroundMaterial(struct D2UnitStrc * pUnit);
int32_t __fastcall GetFootstepSound(struct D2UnitStrc * pUnit, int32_t bIsRunning);
void __fastcall PlayUnitFootstepSound(struct D2UnitStrc * pUnit);
void __fastcall StopAllSkillSounds(struct D2UnitStrc * pUnit);
void __stdcall UpdateNeutralSound(struct D2UnitStrc * pUnit, int32_t bForceStop);
void __stdcall StopAllCombatSounds(struct D2UnitStrc * pUnit);
void __fastcall UpdateUnitSfxOnModeChange(struct D2UnitStrc * pUnit);
void __fastcall PlayAttackSound(struct D2UnitStrc * pUnit, int32_t nAttackMode, uint32_t bPlayDelayed);
void __fastcall PlayPlayerSound(struct D2UnitStrc * pUnit, uint16_t nAnimModeParam);
void __fastcall PlaySoundForMercenary(int32_t nUnitGUID, uint8_t eUnitType, int32_t nSoundCmd);
void __fastcall MuteOrUnmuteUnitSounds(struct D2UnitStrc * pUnit, int32_t nMuteDelta);
void __stdcall SoundUpdateAmbientMusic();
void __fastcall PlayUnitInitSound(struct D2UnitStrc * pUnit);
void __fastcall DispatchModeChangeSound(struct D2UnitStrc * pUnit, int32_t nAnimMode, int32_t nMode);
// 28 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::UnitSnd