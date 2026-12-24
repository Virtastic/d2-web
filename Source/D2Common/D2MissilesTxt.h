#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2MissilesTxt
#define D2_DEFINED_D2MissilesTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MissilesTxt {
    uint16_t Missile;
    uint8_t field_0x2;
    uint8_t field_0x3;
    union {
        struct {
            uint8_t LastCollide : 1; // missiles.txt flag bit 0 (0x1 of byte 0x04)
            uint8_t Explosion : 1; // missiles.txt flag bit 1 (0x2 of byte 0x04)
            uint8_t Pierce : 1; // missiles.txt flag bit 2 (0x4 of byte 0x04)
            uint8_t CanSlow : 1; // missiles.txt flag bit 3 (0x8 of byte 0x04)
            uint8_t CanDestroy : 1; // missiles.txt flag bit 4 (0x10 of byte 0x04)
            uint8_t ClientSend : 1; // missiles.txt flag bit 5 (0x20 of byte 0x04)
            uint8_t GetHit : 1; // missiles.txt flag bit 6 (0x40 of byte 0x04)
            uint8_t SoftHit : 1; // missiles.txt flag bit 7 (0x80 of byte 0x04)
            uint8_t ApplyMastery : 1; // missiles.txt flag bit 8 (0x1 of byte 0x05)
            uint8_t ReturnFire : 1; // missiles.txt flag bit 9 (0x2 of byte 0x05)
            uint8_t Town : 1; // missiles.txt flag bit 10 (0x4 of byte 0x05)
            uint8_t SrcTown : 1; // missiles.txt flag bit 11 (0x8 of byte 0x05)
            uint8_t NoMultiShot : 1; // missiles.txt flag bit 12 (0x10 of byte 0x05)
            uint8_t NoUniqueMod : 1; // missiles.txt flag bit 13 (0x20 of byte 0x05)
            uint8_t Half2HSrc : 1; // missiles.txt flag bit 14 (0x40 of byte 0x05)
            uint8_t MissileSkill : 1; // missiles.txt flag bit 15 (0x80 of byte 0x05)
        };
        uint8_t aFlagBytes[2]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x6;
    uint8_t field_0x7;
    short nCltDoFunc; // function index (ClientFrameUpdate reads it as an index)
    short nCltHitFunc; // function index
    short nSrvDoFunc; // function index
    short nSrvHitFunc; // function index
    short nSrvDmgFunc; // function index (Hits reads it as an index)
    short TravelSound;
    short HitSound;
    short ExplosionMissile;
    short SubMissile1;
    short SubMissile2;
    short SubMissile3;
    short CltSubMissile1;
    short CltSubMissile2;
    short CltSubMissile3;
    short HitSubMissile1;
    short HitSubMissile2;
    short HitSubMissile3;
    short HitSubMissile4;
    short CltHitSubMissile1;
    short CltHitSubMissile2;
    short CltHitSubMissile3;
    short CltHitSubMissile4;
    short ProgSound;
    short ProgOverlay;
    int Param1;
    int Param2;
    int Param3;
    int Param4;
    int Param5;
    int sHitPar1;
    int sHitPar2;
    int sHitPar3;
    int CltParam1;
    int CltParam2;
    int CltParam3;
    int CltParam4;
    int CltParam5;
    int cHitPar1;
    int cHitPar2;
    int cHitPar3;
    int dParam1;
    int dParam2;
    uint32_t SrvCalc1;
    uint32_t CltCalc1;
    uint32_t SHitCalc1;
    uint32_t CHitCalc1;
    uint32_t DmgCalc1;
    char HitClass;
    uint8_t field_0x95;
    short Range;
    short LevRange;
    uint8_t Vel;
    uint8_t VelLev;
    uint8_t MaxVel;
    uint8_t field_0x9d;
    short Accel;
    short animrate;
    short xoffset;
    short yoffset;
    short zoffset;
    uint32_t HitFlags;
    short ResultFlags;
    uint8_t KnockBack;
    uint8_t field_0xaf;
    int MinDamage;
    int MaxDamage;
    int MinLevDam1;
    int MinLevDam2;
    int MinLevDam3;
    int MinLevDam4;
    int MinLevDam5;
    int MaxLevDam1;
    int MaxLevDam2;
    int MaxLevDam3;
    int MaxLevDam4;
    int MaxLevDam5;
    int DmgSymPerCalc;
    char EType;
    uint8_t field_0xe5;
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    int EMin;
    int EMax;
    int MinELev1;
    int MinELev2;
    int MinELev3;
    int MinELev4;
    int MinELev5;
    int MaxELev1;
    int MaxELev2;
    int MaxELev3;
    int MaxELev4;
    int MaxELev5;
    int EDmgSymPerCalc;
    int ELen;
    int ELevLen1;
    int ELevLen2;
    int ELevLen3;
    uint8_t CltSrcTown;
    uint8_t SrcDamage;
    uint8_t SrcMissDmg;
    char Holy;
    uint8_t Light;
    uint8_t Flicker;
    char Red;
    char Green;
    char Blue;
    uint8_t InitSteps;
    uint8_t Activate;
    char LoopAnim;
    char CelFile[64];
    uint8_t AnimLen;
    uint8_t field_0x179;
    uint8_t field_0x17a;
    uint8_t field_0x17b;
    int RandStart;
    char SubLoop;
    uint8_t SubStart;
    uint8_t SubStop;
    uint8_t CollideType;
    char Collision;
    char ClientCol;
    char CollideKill;
    char CollideFriend;
    char NextHit;
    uint8_t NextDelay;
    uint8_t Size;
    char ToHit;
    char AlwaysExplode;
    char Trans;
    char Qty;
    uint8_t field_0x18f;
    int SpecialSetup;
    short Skill;
    char HitShift;
    uint8_t field_0x197;
    uint8_t field_0x198;
    uint8_t field_0x199;
    uint8_t field_0x19a;
    uint8_t field_0x19b;
    int DamageRate;
    uint8_t NumDirections;
    uint8_t AnimSpeed;
    char LocalBlood;
    uint8_t field_0x1a3;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MissilesTxt