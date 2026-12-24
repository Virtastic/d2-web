#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

#ifndef D2_DEFINED_D2MonStatsTxtTC
#define D2_DEFINED_D2MonStatsTxtTC
struct D2MonStatsTxtTC {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    short TreasureClass1;
    short TreasureClass2;
    short TreasureClass3;
    short TreasureClass4;
};

#endif // D2_DEFINED_D2MonStatsTxtTC
#ifndef D2_DEFINED_D2MonStatsTxt
#define D2_DEFINED_D2MonStatsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonStatsTxt {
    uint16_t Id;
    short BaseId;
    short NextInClass;
    uint16_t NameStr;
    uint16_t DescStr;
    uint8_t field_0xa;
    uint8_t field_0xb;
    union {
        struct {
            uint8_t isSpawn : 1; // 0b1
            uint8_t isMelee : 1; // 0b10
            uint8_t noRatio : 1; // 0b100
            uint8_t opendoors : 1; // 0b1000
            uint8_t SetBoss : 1; // 0b10000
            uint8_t BossXfer : 1; // 0b100000
            uint8_t boss : 1; // 0b1000000
            uint8_t primeevil : 1; // 0b10000000
            uint8_t npc : 1; // 0b1
            uint8_t interact : 1; // 0b01
            uint8_t inTown : 1; // 0b001
            uint8_t lUndead : 1;
            uint8_t hUndead : 1;
            uint8_t demon : 1;
            uint8_t flying : 1;
            uint8_t killable : 1;
            uint8_t switchai : 1;
            uint8_t nomultishot : 1;
            uint8_t neverCount : 1;
            uint8_t petIgnore : 1;
            uint8_t deathDmg : 1;
            uint8_t genericSpawn : 1;
            uint8_t zoo : 1;
            uint8_t placespawn : 1;
            uint8_t inventory : 1;
            uint8_t enabled : 1;
            uint8_t NoShldBlock : 1;
            uint8_t noaura : 1;
            uint8_t rangedtype : 1;
            uint8_t : 3;  // unused
        };
        uint8_t aFlagBytes[4]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    char Code[4];
    short MonSound;
    short UMonSound;
    short MonStatsEx;
    short MonProp;
    short MonType;
    short AI;
    short spawn;
    char spawnx;
    char spawny;
    char spawnmode;
    uint8_t field_0x25;
    short minion1;
    short minion2;
    short nMonEquipId;
    uint8_t PartyMin;
    uint8_t PartyMax;
    char Rarity;
    uint8_t MinGrp;
    char MaxGrp;
    uint8_t sparsePopulate;
    short Velocity;
    short Run;
    short wWalkAnimSpeed;
    short wRunAnimSpeed;
    short MissA1;
    short MissA2;
    short MissS1;
    short MissS2;
    short MissS3;
    short MissS4;
    short MissC;
    short MissSQ;
    uint8_t nMaxChainId; // 0x4A max chain id for monster summon chains (read by GetMonsterChainInfo); not a monstats.txt column
    uint8_t nChainId; // 0x4B chain id for monster summon chains (read by GetMonsterChainInfo); not a monstats.txt column
    uint8_t Align;
    uint8_t TransLvl;
    uint8_t threat;
    uint8_t aidel[3]; // monstats.txt aidel / aidel(N) / aidel(H), indexed by difficulty.
    char aidist[3]; // monstats.txt aidist / aidist(N) / aidist(H), indexed by difficulty. Signedness unproven, so char was kept.
    uint8_t field_0x55;
    short aip[8][3]; // monstats.txt aip1..aip8 x {,(N),(H)}. aip[k][difficulty] with k=0..7 == column aip(k+1).
    D2MonStatsTxtTC TreasureClass[3];
    uint8_t TCQuestId;
    char TCQuestCP;
    uint8_t aDrain[3]; // Drain / Drain(N) / Drain(H), indexed by difficulty (monstats.txt loader descriptors)
    uint8_t aToBlock[3]; // ToBlock / ToBlock(N) / ToBlock(H), indexed by difficulty (monstats.txt loader descriptors)
    char Crit;
    uint8_t field_0xa7;
    short SkillDamage;
    short aLevel[3]; // Level / Level(N) / Level(H), indexed by difficulty
    short aMinHP[3]; // MinHP / MinHP(N) / MinHP(H), indexed by difficulty (monstats.txt loader descriptors)
    short aMaxHP[3]; // MaxHP / MaxHP(N) / MaxHP(H), indexed by difficulty (monstats.txt loader descriptors)
    short aAC[3]; // AC / AC(N) / AC(H), indexed by difficulty (monstats.txt loader descriptors)
    short aA1TH[3]; // A1TH / A1TH(N) / A1TH(H), indexed by difficulty (monstats.txt loader descriptors)
    short aA2TH[3]; // A2TH / A2TH(N) / A2TH(H), indexed by difficulty (monstats.txt loader descriptors)
    short aS1TH[3]; // S1TH / S1TH(N) / S1TH(H), indexed by difficulty (monstats.txt loader descriptors)
    short aExp[3]; // Exp / Exp(N) / Exp(H), indexed by difficulty (monstats.txt loader descriptors)
    short aA1MinD[3]; // A1MinD / A1MinD(N) / A1MinD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aA1MaxD[3]; // A1MaxD / A1MaxD(N) / A1MaxD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aA2MinD[3]; // A2MinD / A2MinD(N) / A2MinD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aA2MaxD[3]; // A2MaxD / A2MaxD(N) / A2MaxD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aS1MinD[3]; // S1MinD / S1MinD(N) / S1MinD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aS1MaxD[3]; // S1MaxD / S1MaxD(N) / S1MaxD(H), indexed by difficulty (monstats.txt loader descriptors)
    uint8_t aElMode[3]; // El1Mode / El2Mode / El3Mode, indexed by element slot (monstats.txt loader descriptors)
    uint8_t aElType[3]; // El1Type / El2Type / El3Type, indexed by element slot
    uint8_t aElPct[3][3]; // [element][difficulty]: El1Pct..El3Pct(H); walks it with stride 3 per element
    uint8_t field_0x10d;
    short aEl1MinD[3]; // El1MinD / El1MinD(N) / El1MinD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl2MinD[3]; // El2MinD / El2MinD(N) / El2MinD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl3MinD[3]; // El3MinD / El3MinD(N) / El3MinD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl1MaxD[3]; // El1MaxD / El1MaxD(N) / El1MaxD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl2MaxD[3]; // El2MaxD / El2MaxD(N) / El2MaxD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl3MaxD[3]; // El3MaxD / El3MaxD(N) / El3MaxD(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl1Dur[3]; // El1Dur / El1Dur(N) / El1Dur(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl2Dur[3]; // El2Dur / El2Dur(N) / El2Dur(H), indexed by difficulty (monstats.txt loader descriptors)
    short aEl3Dur[3]; // El3Dur / El3Dur(N) / El3Dur(H), indexed by difficulty (monstats.txt loader descriptors)
    short aResDm[3]; // ResDm / ResDm(N) / ResDm(H), indexed by difficulty (monstats.txt loader descriptors)
    short aResMa[3]; // ResMa / ResMa(N) / ResMa(H), indexed by difficulty (monstats.txt loader descriptors)
    short aResFi[3]; // ResFi / ResFi(N) / ResFi(H), indexed by difficulty (monstats.txt loader descriptors)
    short aResLi[3]; // ResLi / ResLi(N) / ResLi(H), indexed by difficulty (monstats.txt loader descriptors)
    short aResCo[3]; // ResCo / ResCo(N) / ResCo(H), indexed by difficulty (monstats.txt loader descriptors)
    short aResPo[3]; // ResPo / ResPo(N) / ResPo(H), indexed by difficulty (monstats.txt loader descriptors)
    char aColdEffect[3]; // coldeffect / coldeffect(N) / coldeffect(H), indexed by difficulty (monstats.txt loader descriptors)
    uint8_t field_0x16b;
    uint8_t SendSkills[4]; // bit per monster skill slot; tests it bytewise: SendSkills[n>>3] & (1<<(n&7))
    short aSkill[8]; // Skill1..Skill8, indexed by monster skill slot (monstats.txt loader descriptors)
    char aSkMode[8]; // Sk1mode..Sk8mode, indexed by monster skill slot (monstats.txt loader descriptors)
    short aSkSeq[8]; // Sk1seq..Sk8seq, indexed by monster skill slot (monstats.txt loader descriptors)
    char aSkLvl[8]; // Sk1lvl..Sk8lvl, indexed by monster skill slot (monstats.txt loader descriptors)
    int DamageRegen;
    uint8_t SplEndDeath;
    char SplGetModeChart;
    char SplEndGeneric;
    char SplClientEnd;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonStatsTxt