#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2SkillsTxt
#define D2_DEFINED_D2SkillsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2SkillsTxt {
    short skill;
    uint8_t field_0x2;
    uint8_t field_0x3;
    union {
        struct {
            struct {
                uint8_t decquant : 1; // skills.txt flag bit 0 (byte 0x04 mask 0x1)
                uint8_t lob : 1; // skills.txt flag bit 1 (byte 0x04 mask 0x2)
                uint8_t progressive : 1; // skills.txt flag bit 2 (byte 0x04 mask 0x4)
                uint8_t finishing : 1; // skills.txt flag bit 3 (byte 0x04 mask 0x8)
                uint8_t passive : 1; // skills.txt flag bit 4 (byte 0x04 mask 0x10)
                uint8_t aura : 1; // skills.txt flag bit 5 (byte 0x04 mask 0x20)
                uint8_t periodic : 1; // skills.txt flag bit 6 (byte 0x04 mask 0x40)
                uint8_t prgstack : 1; // skills.txt flag bit 7 (byte 0x04 mask 0x80)
                uint8_t InTown : 1; // skills.txt flag bit 8 (byte 0x05 mask 0x1)
                uint8_t Kick : 1; // skills.txt flag bit 9 (byte 0x05 mask 0x2)
                uint8_t InGame : 1; // skills.txt flag bit 10 (byte 0x05 mask 0x4)
                uint8_t repeat : 1; // skills.txt flag bit 11 (byte 0x05 mask 0x8)
                uint8_t stsuccessonly : 1; // skills.txt flag bit 12 (byte 0x05 mask 0x10)
                uint8_t stsounddelay : 1; // skills.txt flag bit 13 (byte 0x05 mask 0x20)
                uint8_t weaponsnd : 1; // skills.txt flag bit 14 (byte 0x05 mask 0x40)
                uint8_t immediate : 1; // skills.txt flag bit 15 (byte 0x05 mask 0x80)
                uint8_t noammo : 1; // skills.txt flag bit 16 (byte 0x06 mask 0x1)
                uint8_t enhanceable : 1; // skills.txt flag bit 17 (byte 0x06 mask 0x2)
                uint8_t durability : 1; // skills.txt flag bit 18 (byte 0x06 mask 0x4)
                uint8_t UseAttackRate : 1; // skills.txt flag bit 19 (byte 0x06 mask 0x8)
                uint8_t TargetableOnly : 1; // skills.txt flag bit 20 (byte 0x06 mask 0x10)
                uint8_t SearchEnemyXY : 1; // skills.txt flag bit 21 (byte 0x06 mask 0x20)
                uint8_t SearchEnemyNear : 1; // skills.txt flag bit 22 (byte 0x06 mask 0x40)
                uint8_t SearchOpenXY : 1; // skills.txt flag bit 23 (byte 0x06 mask 0x80)
                uint8_t TargetCorpse : 1; // skills.txt flag bit 24 (byte 0x07 mask 0x1)
                uint8_t TargetPet : 1; // skills.txt flag bit 25 (byte 0x07 mask 0x2)
                uint8_t TargetAlly : 1; // skills.txt flag bit 26 (byte 0x07 mask 0x4)
                uint8_t TargetItem : 1; // skills.txt flag bit 27 (byte 0x07 mask 0x8)
                uint8_t AttackNoMana : 1; // skills.txt flag bit 28 (byte 0x07 mask 0x10)
                uint8_t ItemTgtDo : 1; // skills.txt flag bit 29 (byte 0x07 mask 0x20)
                uint8_t leftskill : 1; // skills.txt flag bit 30 (byte 0x07 mask 0x40)
                uint8_t interrupt : 1; // skills.txt flag bit 31 (byte 0x07 mask 0x80)
            };
            struct {
                uint8_t TgtPlaceCheck : 1; // skills.txt flag bit 32 (byte 0x08 mask 0x1)
                uint8_t ItemCheckStart : 1; // skills.txt flag bit 33 (byte 0x08 mask 0x2)
                uint8_t ItemCltCheckStart : 1; // skills.txt flag bit 34 (byte 0x08 mask 0x4)
                uint8_t general : 1; // skills.txt flag bit 35 (byte 0x08 mask 0x8)
                uint8_t scroll : 1; // skills.txt flag bit 36 (byte 0x08 mask 0x10)
                uint8_t usemanaondo : 1; // skills.txt flag bit 37 (byte 0x08 mask 0x20)
                uint8_t warp : 1; // skills.txt flag bit 38 (byte 0x08 mask 0x40)
                uint8_t : 1;  // unused
            };
        };
        uint8_t aFlagBytes[5]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    char charclass;
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    char anim;
    char monanim;
    char seqtrans;
    char seqnum;
    char range;
    char SelectProc;
    uint8_t seqinput;
    uint8_t field_0x17;
    short itypea1;
    short itypea2;
    short itypea3;
    short itypeb1;
    short itypeb2;
    short itypeb3;
    short etypea1;
    short etypea2;
    short etypeb1;
    short etypeb2;
    short srvstfunc;
    short srvdofunc;
    short srvprgfunc[3];
    uint8_t field_0x36;
    uint8_t field_0x37;
    int prgcalc[3];
    uint8_t prgdam;
    uint8_t field_0x45;
    short srvmissile[4];
    short srvoverlay;
    int aurafilter;
    short aurastat[6];
    int auralencalc;
    int aurarangecalc;
    int aurastatcalc[6];
    short aurastate;
    short auratargetstate;
    short auraevent[3];
    short auraeventfunc[3];
    short auratgtevent;
    short auratgteventfunc;
    short passivestate;
    short passiveitype;
    short passivestat[5];
    uint8_t field_0xa2;
    uint8_t field_0xa3;
    int passivecalc[5];
    short passiveevent;
    short passiveeventfunc;
    short summon;
    char pettype;
    char summode;
    int petmax;
    short sumskill[5];
    uint8_t field_0xce;
    uint8_t field_0xcf;
    int sumskcalc[5];
    short sumumod;
    short sumoverlay;
    short cltmissile[4];
    short cltmissiled;
    short cltstfunc;
    short cltdofunc;
    short cltprgfunc[3];
    short stsound;
    short stsoundclass;
    short dosound;
    short dosounda;
    short dosoundb;
    short castoverlay;
    short tgtoverlay;
    short tgtsound;
    short prgoverlay;
    short prgsound;
    short cltoverlaya;
    short cltoverlayb;
    int cltcalc[3];
    uint8_t ItemTarget;
    uint8_t field_0x121;
    short ItemCastSound;
    short ItemCastOverlay;
    uint8_t field_0x126;
    uint8_t field_0x127;
    int perdelay;
    short maxlvl;
    short ResultFlags;
    int HitFlags;
    int HitClass;
    int calc[4];
    int Param[8];
    uint8_t weapsel;
    uint8_t field_0x169;
    short ItemEffect;
    short ItemCltEffect;
    uint8_t field_0x16e;
    uint8_t field_0x16f;
    int skpoints;
    short reqlevel;
    short reqstr;
    short reqdex;
    short reqint;
    short reqvit;
    short reqskill[3];
    short startmana;
    short minmana;
    short manashift;
    short mana;
    short lvlmana;
    uint8_t attackrank;
    uint8_t lineofsight;
    int delay;
    short skilldesc;
    uint8_t field_0x196;
    uint8_t field_0x197;
    int ToHit;
    int LevToHit;
    int ToHitCalc;
    char HitShift;
    uint8_t SrcDam;
    uint8_t field_0x1a6;
    uint8_t field_0x1a7;
    int MinDam;
    int MaxDam;
    int MinLevDam[5];
    int MaxLevDam[5];
    int DmgSymPerCalc;
    eD2ElementalDamageType EType; // 1-byte element type, then padding
    uint8_t field_0x1dd;
    uint8_t field_0x1de;
    uint8_t field_0x1df;
    int EMin;
    int EMax;
    int EMinLev[5];
    int EMaxLev[5];
    int EDmgSymPerCalc;
    int ELen;
    int ELevLen[3];
    int ELenSymPerCalc;
    char restrict;
    uint8_t field_0x229;
    short state[3];
    uint8_t aitype;
    uint8_t field_0x231;
    short aibonus;
    int costmult;
    int costadd;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SkillsTxt