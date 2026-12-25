#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/DataTbls/AnimTbls.h"
#include "Source/D2Common/Items/ItemMods.h"

// Forward declarations
struct D2CharStatsTxt;
struct D2DifficultyLevelsTxt;
struct D2InventoryStrc;
struct D2LightMapStrc;
struct D2LvlPrestTxt;
struct D2MissilesTxt;
struct D2MonSeqTxt;
struct D2MonStats2Txt;
struct D2MonStatsTxt;
struct D2ParsedTreasureClassStrc;
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct D2StatListExStrc;
struct D2TxtLinkNodeStrc;
struct D2UnitStrc;
typedef uint32_t eD2ElementalDamageTypeDWORD;
typedef uint32_t eD2Skills;
typedef uint32_t eD2States;
typedef uint32_t eD2UnitType;
typedef uint32_t eSkillEType;

struct D2TxtLinkSub0x08Strc;
struct D2SetItemsTxt;

#ifndef D2_DEFINED_D2AllStatesDataTbl
#define D2_DEFINED_D2AllStatesDataTbl
struct D2AllStatesDataTbl {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    short nStateId;
};

#endif // D2_DEFINED_D2AllStatesDataTbl
#ifndef D2_DEFINED_D2AnimDataBucketStrc
#define D2_DEFINED_D2AnimDataBucketStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AnimDataBucketStrc {
    int nCount; // number of records in this hash bucket
    D2AnimDataRecordStrc aRecords[1]; // nCount records follow inline (variable length)
}; D2_PACKED_END

#endif // D2_DEFINED_D2AnimDataBucketStrc
#ifndef D2_DEFINED_D2AnimDataStrc
#define D2_DEFINED_D2AnimDataStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AnimDataStrc {
    struct D2AnimDataRecordStrc * pRecords;
    struct D2AnimDataBucketStrc * pHashTable[256]; // 256 buckets indexed by the name hash; each points into the loaded AnimData.d2 image
    D2AnimDataRecordStrc pDefaultRecord;
}; D2_PACKED_END

#endif // D2_DEFINED_D2AnimDataStrc
#ifndef D2_DEFINED_D2BodyLocsTxt
#define D2_DEFINED_D2BodyLocsTxt
struct D2BodyLocsTxt {
    char code[4];
};

#endif // D2_DEFINED_D2BodyLocsTxt
#ifndef D2_DEFINED_D2ColorsTxt
#define D2_DEFINED_D2ColorsTxt
struct D2ColorsTxt {
    char code[4];
};

#endif // D2_DEFINED_D2ColorsTxt
#ifndef D2_DEFINED_D2CompCodeTxt
#define D2_DEFINED_D2CompCodeTxt
struct D2CompCodeTxt {
    char code[4];
};

#endif // D2_DEFINED_D2CompCodeTxt
#ifndef D2_DEFINED_D2ElemTypesTxt
#define D2_DEFINED_D2ElemTypesTxt
struct D2ElemTypesTxt {
    char code[4];
};

#endif // D2_DEFINED_D2ElemTypesTxt
#ifndef D2_DEFINED_D2EventsTxt
#define D2_DEFINED_D2EventsTxt
struct D2EventsTxt {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint16_t event;
};

#endif // D2_DEFINED_D2EventsTxt
#ifndef D2_DEFINED_D2ExperienceTxt
#define D2_DEFINED_D2ExperienceTxt
struct D2ExperienceTxt {
    int Class[7];
    int ExpRatio;
};

#endif // D2_DEFINED_D2ExperienceTxt
#ifndef D2_DEFINED_D2HireDescTxt
#define D2_DEFINED_D2HireDescTxt
struct D2HireDescTxt {
    char code[4];
};

#endif // D2_DEFINED_D2HireDescTxt
#ifndef D2_DEFINED_D2HirelingTxt
#define D2_DEFINED_D2HirelingTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2HirelingTxt {
    uint16_t version;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int id;
    int classId;
    int act;
    int difficulty;
    int seller;
    int gold;
    int level;
    int expPerLvl;
    int hp;
    int hpPerlvl;
    int defense;
    int defPerlvl;
    int str;
    int strPerlvl;
    int dex;
    int dexPerlvl;
    int ar;
    int arPerlvl;
    int share;
    int dmgMin;
    int dmgMax;
    int dmgPerlvl;
    int resist;
    int resistPerlvl;
    int defaultchance;
    int head;
    int torso;
    int weapon;
    int shield;
    int nSkillId[6];
    int nSkillChance[6];
    int nSkillChanceRerLvl[6];
    uint8_t nSkillMode[6];
    uint8_t nSkillLevel[6];
    uint8_t nSkillLvlPerLvl[6];
    uint8_t hiredesc;
    char namefirst[32];
    char namelast[32];
    char namelastNul; // the NUL CompileTxt writes after column namelast
    uint16_t nNameFirst;
    uint16_t nNameLast;
}; D2_PACKED_END
static_assert(sizeof(D2HirelingTxt) == 0x118, "D2HirelingTxt is 0x118 bytes");

#endif // D2_DEFINED_D2HirelingTxt
#ifndef D2_DEFINED_D2HitClassTxt
#define D2_DEFINED_D2HitClassTxt
struct D2HitClassTxt {
    char code[4];
};

#endif // D2_DEFINED_D2HitClassTxt
#ifndef D2_DEFINED_D2ItemsEventMethodStrc
#define D2_DEFINED_D2ItemsEventMethodStrc
struct D2ItemsEventMethodStrc {
    int (__fastcall *pfnMethod)(int32_t, int32_t, uint32_t, void *);
    int nArgCount; // Number of stack args to pop before call (0=none, 1=one, 2=two, 3=three+return)
};

#endif // D2_DEFINED_D2ItemsEventMethodStrc
#ifndef D2_DEFINED_D2ItemStatCostOpRelationStrc
#define D2_DEFINED_D2ItemStatCostOpRelationStrc
struct D2ItemStatCostOpRelationStrc {
    short nOpBaseStat;
    short nSourceStat;
    uint8_t nSourceOp;
    uint8_t nSourceOpParam;
};

#endif // D2_DEFINED_D2ItemStatCostOpRelationStrc
#ifndef D2_DEFINED_D2ItemTypesTxt
#define D2_DEFINED_D2ItemTypesTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ItemTypesTxt {
    char code[4];
    short equiv1;
    short equiv2;
    char repair;
    uint8_t body;
    uint8_t bodyloc1;
    uint8_t bodyloc2;
    short shoots;
    short quiver;
    uint8_t throwable;
    uint8_t reload;
    uint8_t reequip;
    uint8_t autostack;
    char magic;
    char rare;
    uint8_t normal;
    char charm;
    char gem;
    uint8_t beltable;
    uint8_t maxsock1;
    uint8_t maxsock25;
    char maxsock40;
    char treasureclass;
    char rarity;
    uint8_t staffmods;
    char costformula;
    char _class;
    char storepage;
    char varinvgfx;
    char invgfx[6][32];
}; D2_PACKED_END

#endif // D2_DEFINED_D2ItemTypesTxt
#ifndef D2_DEFINED_D2LevelDefsColor
#define D2_DEFINED_D2LevelDefsColor
struct D2LevelDefsColor {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    char Intensity;
    char Red;
    char Green;
    char Blue;
};

#endif // D2_DEFINED_D2LevelDefsColor
#ifndef D2_DEFINED_D2LevelsTxt
#define D2_DEFINED_D2LevelsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LevelsTxt {
    uint16_t Id; // wLevelNo - level id (u16)
    char Pal;
    char Act;
    char Teleport;
    char Rain;
    char Mud;
    char NoPer;
    char IsInside;
    char DrawEdges;
    uint16_t unk0x0A; // unknown u16
    int WarpDist;
    short MonLvl[3];
    short MonLvlEx[3];
    int MonDen[3];
    char MonUMin[3];
    char MonUMax[3];
    char MonWndr;
    char MonSpcWalk;
    char Quest;
    char rangedspawn;
    uint8_t NumMon;
    uint8_t nValidMonCount;
    uint8_t nValinNMonCount;
    char nValidUMonCount;
    short mon[25];
    short nmon[25];
    short umon[25];
    short cmon[4];
    short cpct[4];
    short camt[4];
    uint8_t Waypoint;
    char ObjGrp[8];
    char ObjPrb[8];
    char LevelName[40];
    char LevelWarp[40];
    char EntryFile[40];
    uint8_t pad0x16D; // alignment pad before wszLevelName
    uint16_t wszLevelName[40];
    uint16_t wszLevelWarp[40];
    uint16_t pad0x20E; // alignment pad before Themes
    int Themes;
    int FloorFilter;
    int BlankScreen;
    uint8_t SoundEnv;
    uint8_t field_0x21d;
    uint8_t field_0x21e;
    uint8_t field_0x21f;
}; D2_PACKED_END

#endif // D2_DEFINED_D2LevelsTxt
#ifndef D2_DEFINED_D2MissCalcTxt
#define D2_DEFINED_D2MissCalcTxt
struct D2MissCalcTxt {
    char code[4];
};

#endif // D2_DEFINED_D2MissCalcTxt
#ifndef D2_DEFINED_D2MonAiTxt
#define D2_DEFINED_D2MonAiTxt
struct D2MonAiTxt {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint16_t AI;
};

#endif // D2_DEFINED_D2MonAiTxt
#ifndef D2_DEFINED_D2MonEquipTxt
#define D2_DEFINED_D2MonEquipTxt
struct D2MonEquipTxt {
    short monster;
    short level;
    bool oninit;
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    int item[3];
    signed char loc[3];
    signed char mod[3];
    uint8_t field_0x1a;
    uint8_t field_0x1b;
};

#endif // D2_DEFINED_D2MonEquipTxt
#ifndef D2_DEFINED_D2MonLvlTxt
#define D2_DEFINED_D2MonLvlTxt
struct D2MonLvlTxt {
    int AC[3];
    int L_AC[3];
    int TH[3];
    int L_TH[3];
    int HP[3];
    int L_HP[3];
    int DM[3];
    int L_DM[3];
    int XP[3];
    int L_XP[3];
};

#endif // D2_DEFINED_D2MonLvlTxt
#ifndef D2_DEFINED_D2MonModeTxtSmall
#define D2_DEFINED_D2MonModeTxtSmall
struct D2MonModeTxtSmall {
    char code[4];
};

#endif // D2_DEFINED_D2MonModeTxtSmall
#ifndef D2_DEFINED_D2MonPlaceTxt
#define D2_DEFINED_D2MonPlaceTxt
struct D2MonPlaceTxt {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint16_t code;
};

#endif // D2_DEFINED_D2MonPlaceTxt
#ifndef D2_DEFINED_D2MonPresetTxt
#define D2_DEFINED_D2MonPresetTxt
struct D2MonPresetTxt {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint8_t nAct;
    uint8_t nType;
    uint16_t wPlace;
};

#endif // D2_DEFINED_D2MonPresetTxt
#ifndef D2_DEFINED_D2MonPresetTxtPlace
#define D2_DEFINED_D2MonPresetTxtPlace
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonPresetTxtPlace {
    uint8_t Place : 1;
    uint8_t : 7;  // unused
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonPresetTxtPlace
#ifndef D2_DEFINED_D2MonPropTxtEntry
#define D2_DEFINED_D2MonPropTxtEntry
struct D2MonPropTxtEntry {
    int prop;
    int par;
    int min;
    int max;
};

#endif // D2_DEFINED_D2MonPropTxtEntry
#ifndef D2_DEFINED_D2MonSeqMonsterTbls
#define D2_DEFINED_D2MonSeqMonsterTbls
struct D2MonSeqMonsterTbls {
    struct D2MonSeqTxt * pMonSeqTxt;
    int nCounter1;
    int nCounter2;
};

#endif // D2_DEFINED_D2MonSeqMonsterTbls
#ifndef D2_DEFINED_D2MonSoundsTxt
#define D2_DEFINED_D2MonSoundsTxt
struct D2MonSoundsTxt {
    short Id;
    uint16_t pad0x02; // alignment pad (Id is word; Attack1 aligns to 4)
    int Attack1;
    int Att1Del;
    int Att1Prb;
    int Weapon1;
    int Wea1Del;
    int Wea1Vol;
    int Attack2;
    int Att2Del;
    int Att2Prb;
    int Weapon2;
    int Wea2Del;
    int Wea2Vol;
    int HitSound;
    int HitDelay;
    int DeathSound;
    int DeaDelay;
    int Skill[4];
    int Footstep;
    int FootstepLayer;
    int FsCnt;
    int FsOff;
    int FsPrb;
    int Neutral;
    int NeuTime;
    int Init;
    int Taunt;
    int Flee;
    uint8_t CvtMo1;
    uint8_t CvtTgt1;
    uint16_t pad0x7E; // alignment pad before CvtSk1
    int CvtSk1;
    uint8_t CvtMo2;
    uint8_t CvtTgt2;
    uint16_t pad0x86; // alignment pad before CvtSk2
    int CvtSk2;
    uint8_t CvtMo3;
    uint8_t CvtTgt3;
    uint16_t pad0x8E; // alignment pad before CvtSk3
    int CvtSk3;
};

#endif // D2_DEFINED_D2MonSoundsTxt
#ifndef D2_DEFINED_D2MonTypeTxt
#define D2_DEFINED_D2MonTypeTxt
struct D2MonTypeTxt {
    short type;
    short equiv1;
    short equiv2;
    short equiv3;
    short strsing;
    short strplur;
};

#endif // D2_DEFINED_D2MonTypeTxt
#ifndef D2_DEFINED_D2MonUModTxt
#define D2_DEFINED_D2MonUModTxt
struct D2MonUModTxt {
    short uniquemod;
    uint8_t field_0x2;
    uint8_t field_0x3;
    uint16_t version;
    char enabled;
    char xfer;
    char champion;
    uint8_t fpick;
    short exclude[2];
    short cpick[3];
    short upick[3];
    uint8_t field_0x1a;
    uint8_t field_0x1b;
    int constants;
};

#endif // D2_DEFINED_D2MonUModTxt
#ifndef D2_DEFINED_D2NpcTxt
#define D2_DEFINED_D2NpcTxt
struct D2NpcTxt {
    int npc;
    int sellMult;
    int buyMult;
    int repMult;
    int questflag[3]; // columns questflag A/B/C
    int questsellmult[3]; // columns questsellmult A/B/C
    int questbuymult[3]; // columns questbuymult A/B/C
    int questrepmult[3]; // columns questrepmult A/B/C
    int maxBuy[3];
};

#endif // D2_DEFINED_D2NpcTxt
#ifndef D2_DEFINED_D2OverlayTxt
#define D2_DEFINED_D2OverlayTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2OverlayTxt {
    uint16_t overlay;
    char Filename[64];
    short version;
    int Frames;
    uint8_t PreDraw;
    uint8_t field_0x49;
    uint8_t field_0x4a;
    uint8_t field_0x4b;
    int _1ofN;
    uint8_t Dir;
    char Open;
    char Beta;
    uint8_t field_0x53;
    int Xoffset;
    int Yoffset;
    int Height1;
    int Height2;
    int Height3;
    int Height4;
    int AnimRate;
    int InitRadius;
    int Radius;
    int LoopWaitTime;
    uint8_t Trans;
    char Red;
    char Green;
    char Blue;
    uint8_t NumDirections;
    char LocalBlood;
    uint8_t field_0x82;
    uint8_t field_0x83;
}; D2_PACKED_END

#endif // D2_DEFINED_D2OverlayTxt
#ifndef D2_DEFINED_D2ParsedChestTreasureClassStrc
#define D2_DEFINED_D2ParsedChestTreasureClassStrc
struct D2ParsedChestTreasureClassStrc {
    struct D2ParsedTreasureClassStrc * Chest[3];
};

#endif // D2_DEFINED_D2ParsedChestTreasureClassStrc
#ifndef D2_DEFINED_D2PassiveSkillsPerClassStrc
#define D2_DEFINED_D2PassiveSkillsPerClassStrc
struct D2PassiveSkillsPerClassStrc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    short nSkillId;
};

#endif // D2_DEFINED_D2PassiveSkillsPerClassStrc
#ifndef D2_DEFINED_D2PetTypeTxt
#define D2_DEFINED_D2PetTypeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2PetTypeTxt {
    uint32_t petType;
    union {
        struct {
            uint8_t warp : 1; // flag bit: byte 0x4 mask 0x1
            uint8_t range : 1; // flag bit: byte 0x4 mask 0x2
            uint8_t partysend : 1; // flag bit: byte 0x4 mask 0x4
            uint8_t unsummon : 1; // flag bit: byte 0x4 mask 0x8
            uint8_t automap : 1; // flag bit: byte 0x4 mask 0x10
            uint8_t drawhp : 1; // flag bit: byte 0x4 mask 0x20
            uint8_t : 2;  // unused
        };
        uint8_t aFlagBytes[1]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x5;
    uint8_t field_0x6;
    uint8_t field_0x7;
    short group;
    short basemax;
    uint16_t name;
    uint8_t icontype;
    char baseicon[32];
    char micon[4][32];
    char micon4Nul; // the NUL CompileTxt writes after column micon4
    uint8_t field_0xb0;
    uint8_t field_0xb1;
    short mclass[4];
    uint8_t field_0xba;
    uint8_t field_0xbb;
    int nSkillIndexCounter;
    short nSkillId[16];
}; D2_PACKED_END

#endif // D2_DEFINED_D2PetTypeTxt
#ifndef D2_DEFINED_D2PlayerClassTxt
#define D2_DEFINED_D2PlayerClassTxt
struct D2PlayerClassTxt {
    char code[4];
};

#endif // D2_DEFINED_D2PlayerClassTxt
#ifndef D2_DEFINED_D2PlrModeTxt
#define D2_DEFINED_D2PlrModeTxt
struct D2PlrModeTxt {
    char code[4];
};

#endif // D2_DEFINED_D2PlrModeTxt
#ifndef D2_DEFINED_D2PropertiesTxt
#define D2_DEFINED_D2PropertiesTxt
struct D2PropertiesTxt {
    uint16_t code;
    char set[7];
    uint8_t field_0x9;
    short val[7];
    char func[7];
    uint8_t field_0x1f;
    short stat[7];
};

#endif // D2_DEFINED_D2PropertiesTxt
#ifndef D2_DEFINED_D2SetItemsTxtEntry
#define D2_DEFINED_D2SetItemsTxtEntry
struct D2SetItemsTxtEntry {
    int apropa;
    int apara;
    int amina;
    int amaxa;
    int apropb;
    int aparb;
    int aminb;
    int amaxb;
};

#endif // D2_DEFINED_D2SetItemsTxtEntry
#ifndef D2_DEFINED_D2SetsTxtPStrc
#define D2_DEFINED_D2SetsTxtPStrc
struct D2SetsTxtPStrc {
    int pcodea;
    int pparama; // property parameter (FIELDTYPE_LINKER_INT), not a pointer
    int pmina;
    int pmaxa;
    int pcodeb;
    int pparamb; // property parameter (FIELDTYPE_LINKER_INT), not a pointer
    int pminb;
    int pmaxb;
};

#endif // D2_DEFINED_D2SetsTxtPStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SkillCalcContextStrc {
    struct D2UnitStrc * pUnit;
    eD2Skills nSkillId;
    int32_t nSkillLevel;
}; D2_PACKED_END

#ifndef D2_DEFINED_D2SkillCalcTxt
#define D2_DEFINED_D2SkillCalcTxt
struct D2SkillCalcTxt {
    char code[4];
};

#endif // D2_DEFINED_D2SkillCalcTxt
#ifndef D2_DEFINED_D2SkillDescTxt
#define D2_DEFINED_D2SkillDescTxt
struct D2SkillDescTxt {
    short skilldesc;
    int8_t skillpage;
    uint8_t skillrow;
    uint8_t skillcolumn;
    int8_t ListRow;
    uint8_t ListPool;
    uint8_t iconcel;
    uint16_t strName;
    short strShort;
    uint16_t strLong;
    short strAlt;
    short strMana;
    uint16_t descdam;
    uint16_t descatt;
    uint8_t field_0x16;
    uint8_t field_0x17;
    uint32_t ddamCalc1;
    uint32_t ddamCalc2;
    uint8_t dmelem[3];
    uint8_t field_0x23;
    uint32_t dmmin[3];
    uint32_t dmmax[3];
    short descmissile[3];
    uint8_t descline[6];
    uint8_t dsc2line[4];
    uint8_t dsc3line[7];
    uint8_t field_0x53;
    uint16_t desctexta[6];
    short dsc2texta[4];
    short dsc3texta[7];
    uint16_t desctextb[6];
    short dsc2textb[4];
    short dsc3textb[7];
    uint32_t desccalca[6];
    uint32_t dsc2calca[4];
    uint32_t dsc3calca[7];
    uint32_t desccalcb[6];
    uint32_t dsc2calcb[4];
    uint32_t dsc3calcb[7];
};

#endif // D2_DEFINED_D2SkillDescTxt
#ifndef D2_DEFINED_D2SkillsHeaderTxt
#define D2_DEFINED_D2SkillsHeaderTxt
struct D2SkillsHeaderTxt {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint16_t skill;
};

#endif // D2_DEFINED_D2SkillsHeaderTxt
#ifndef D2_DEFINED_D2SkillsPerClassCounter
#define D2_DEFINED_D2SkillsPerClassCounter
struct D2SkillsPerClassCounter {
    int Amazon;
    int Sorceress;
    int Necromancer;
    int Paladin;
    int Barbarian;
    int Druid;
    int Assassin;
};

#endif // D2_DEFINED_D2SkillsPerClassCounter
struct D2SkillsPerClassStrc {
    short Amazon;
    short Sorceress;
    short Necromancer;
    short Paladin;
    short Barbarian;
    short Druid;
    short Assassin;
};

#ifndef D2_DEFINED_D2SoundsTxtSmall
#define D2_DEFINED_D2SoundsTxtSmall
struct D2SoundsTxtSmall {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    short Sound;
};

#endif // D2_DEFINED_D2SoundsTxtSmall
#ifndef D2_DEFINED_D2StatesDataTbls
#define D2_DEFINED_D2StatesDataTbls
struct D2StatesDataTbls {
    uint32_t nStateBitmask[40]; // Bitmask: bit N set => state N has this flag (dword nStateIdx>>5, bit nStateIdx&0x1f); built by BuildStatesDataBitMask
};

#endif // D2_DEFINED_D2StatesDataTbls
#ifndef D2_DEFINED_D2StatesTxt
#define D2_DEFINED_D2StatesTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatesTxt {
    short state;
    short overlay[4];
    short castoverlay;
    short removerlay;
    short pgsvoverlay;
    union {
        struct {
            struct {
                uint8_t nosend : 1;
                uint8_t aura : 1;
                uint8_t hide : 1;
                uint8_t transform : 1;
                uint8_t pgsv : 1;
                uint8_t active : 1;
                uint8_t remhit : 1;
                uint8_t damblue : 1;
                uint8_t damred : 1;
                uint8_t attblue : 1;
                uint8_t attred : 1;
                uint8_t curse : 1;
                uint8_t curable : 1;
                uint8_t plrstaydeath : 1;
                uint8_t monstaydeath : 1;
                uint8_t bossstaydeath : 1;
                uint8_t disguise : 1;
                uint8_t restrict : 1;
                uint8_t blue : 1;
                uint8_t armblue : 1;
                uint8_t rfblue : 1;
                uint8_t rcblue : 1;
                uint8_t rlblue : 1;
                uint8_t rpblue : 1;
                uint8_t stambarblue : 1;
                uint8_t armred : 1;
                uint8_t rfred : 1;
                uint8_t rcred : 1;
                uint8_t rlred : 1;
                uint8_t rpred : 1;
                uint8_t exp : 1;
                uint8_t shatter : 1;
            };
            struct {
                uint8_t life : 1;
                uint8_t udead : 1;
                uint8_t green : 1;
                uint8_t nooverlays : 1;
                uint8_t noclear : 1;
                uint8_t bossinv : 1;
                uint8_t meleeonly : 1;
                uint8_t notondead : 1;
            };
        };
        uint8_t aFlagBytes[5]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    short stat;
    short setfunc;
    short remfunc;
    short group;
    char colorpri;
    char colorshift;
    char light_r;
    char light_g;
    char light_b;
    uint8_t field_0x25;
    short onsound;
    short offsound;
    short itemtype;
    uint8_t itemtrans;
    uint8_t gfxtype;
    short gfxclass;
    short cltevent;
    short clteventfunc;
    short cltactivefunc;
    short srvactivefunc;
    short skill;
    short missile;
}; D2_PACKED_END

#endif // D2_DEFINED_D2StatesTxt
#ifndef D2_DEFINED_D2StorePageTxt
#define D2_DEFINED_D2StorePageTxt
struct D2StorePageTxt {
    char code[4];
};

#endif // D2_DEFINED_D2StorePageTxt
#ifndef D2_DEFINED_D2SuperUniquesTxt
#define D2_DEFINED_D2SuperUniquesTxt
struct D2SuperUniquesTxt {
    short Superunique;
    short Name;
    int Class;
    int hcIdx;
    int Mod[3];
    int MonSound;
    int MinGrp;
    int MaxGrp;
    char AutoPos;
    char EClass;
    char Stacks;
    char Replaceable;
    char Utrans[3];
    uint8_t field_0x2b;
    short TC[3];
    uint8_t field_0x32;
    uint8_t field_0x33;
};

#endif // D2_DEFINED_D2SuperUniquesTxt
#ifndef D2_DEFINED_D2TxtLinkStrc
#define D2_DEFINED_D2TxtLinkStrc
struct D2TxtLinkStrc {
    int nRecords;
    int nCapacity; // Current capacity of pEntries array (doubles on realloc)
    struct D2TxtLinkSub0x08Strc * pTxtLinkSub0x08;
    struct D2TxtLinkNodeStrc * pTxtLinkNode;
};

#endif // D2_DEFINED_D2TxtLinkStrc
#ifndef D2_DEFINED_D2TxtLinkSub0x08Strc
#define D2_DEFINED_D2TxtLinkSub0x08Strc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TxtLinkSub0x08Strc {
    char szItemCode[4];
    uint32_t nRecords;
}; D2_PACKED_END

#endif // D2_DEFINED_D2TxtLinkSub0x08Strc
#ifndef D2_DEFINED_D2UniqueSetItemsTxtEntry
#define D2_DEFINED_D2UniqueSetItemsTxtEntry
struct D2UniqueSetItemsTxtEntry {
    int prop;
    int par;
    int min;
    int max;
};

#endif // D2_DEFINED_D2UniqueSetItemsTxtEntry
#ifndef D2_DEFINED_D2ItemStatCostTxt
#define D2_DEFINED_D2ItemStatCostTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ItemStatCostTxt {
    uint16_t stat;
    uint16_t pad_02;
    uint8_t aItemStatFlags[4]; // bit array: aItemStatFlags[n >> 3] & gadwBitMasks[n & 7]; bit n is D2ItemStatCostFlags (1 << n)
    uint8_t sendBits;
    uint8_t sendParamBits;
    char csvbits;
    char csvparam;
    int divide;
    int multiply;
    int add;
    char valshift;
    uint8_t saveBits[2]; // [0] = Save Bits, [1] = Save Bits 109 (1.09 save format); indexed by the save-version flag
    uint8_t pad_1B;
    int saveAdd[2]; // [0] = Save Add, [1] = Save Add 109 (1.09 save format); indexed by the save-version flag
    int saveParamBits;
    int unused_28;
    int minaccr;
    uint8_t encode;
    uint8_t pad_31;
    uint16_t maxstat;
    short descpriority;
    uint8_t descfunc;
    char descval;
    uint16_t descstrpos;
    uint16_t descstrneg;
    uint16_t descstr2;
    short dgrp;
    uint8_t dgrpfunc;
    char dgrpval;
    short dgrpstrpos;
    short dgrpstrneg;
    short dgrpstr2;
    short itemevent1;
    short itemevent2;
    short itemeventfunc1;
    short itemeventfunc2;
    char keepzero;
    uint8_t bHasOpBaseDependencies;
    uint8_t bReferencedByOpStat;
    uint8_t bHasOp4Or5Dependency;
    uint8_t op;
    uint8_t opParam;
    uint16_t opBase;
    short opStat1;
    short opStat2;
    short opStat3;
    short aOpBaseDependents[64];
    D2ItemStatCostOpRelationStrc aOpRelations[16];
    uint16_t pad_13E;
    int nChargedSkillLevelBits;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ItemStatCostTxt
#ifndef D2_DEFINED_D2LevelDefsTxt
#define D2_DEFINED_D2LevelDefsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LevelDefsTxt {
    int QuestFlag;
    int QuestFlagEx;
    int Layer;
    int SizeX[3];
    int SizeY[3];
    int OffsetX;
    int OffsetY;
    int Depend;
    eD2DrlgType DrlgType;
    int LevelType;
    int SubType;
    int SubTheme;
    int SubWaypoint;
    int SubShrine;
    int Vis[8];
    int Warp[8];
    D2LevelDefsColor ColorInfo;
    int Portal;
    int Position;
    int SaveMonsters;
    int LOSDraw;
}; D2_PACKED_END

#endif // D2_DEFINED_D2LevelDefsTxt
#ifndef D2_DEFINED_D2MonPropTxt
#define D2_DEFINED_D2MonPropTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonPropTxt {
    int Id;
    D2MonPropTxtEntry entry[3][6];
    char chance[3][6];
    uint8_t field_0x136;
    uint8_t field_0x137;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonPropTxt
#ifndef D2_DEFINED_D2ParsedActTreasureClassStrc
#define D2_DEFINED_D2ParsedActTreasureClassStrc
struct D2ParsedActTreasureClassStrc {
    D2ParsedChestTreasureClassStrc Act[5];
};

#endif // D2_DEFINED_D2ParsedActTreasureClassStrc
#ifndef D2_DEFINED_D2SetsTxt
#define D2_DEFINED_D2SetsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2SetsTxt {
    short index;
    short name;
    uint16_t version;
    uint8_t field_0x6;
    uint8_t field_0x7;
    uint8_t field_0x8;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    int nTxtSetItemsCount;
    D2SetsTxtPStrc aPartialBonus[4];
    D2SetsTxtFStrc aFullBonus[8];
    struct D2SetItemsTxt * pTxtSetItems[6];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SetsTxt
#ifndef D2_DEFINED_D2SetItemsTxt
#define D2_DEFINED_D2SetItemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2SetItemsTxt {
    short nId; // Set ID
    char index[32];
    short version;
    uint16_t stringId;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint32_t dwItemCode; // base item code as a fourcc (compared as a dword with ItemsTxt dwCode)
    short set;
    short setIndex;
    short lvl;
    short lvlReq;
    int rarity;
    int costMult;
    int costAdd;
    char chrtransform;
    char invtransform;
    char flippyfile[32];
    char invfile[32];
    short dropsound;
    short usesound;
    char dropsfxframe;
    uint8_t addFunc;
    D2UniqueSetItemsTxtEntry sEntry[9];
    D2SetItemsTxtEntry sEntryEx[5];
}; D2_PACKED_END

#endif // D2_DEFINED_D2SetItemsTxt
#ifndef D2_DEFINED_D2UniqueItemsTxt
#define D2_DEFINED_D2UniqueItemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2UniqueItemsTxt {
    int16_t wId; // runtime row index assigned on load
    char index[32];
    uint16_t wNameStr; // string table ID for unique item name
    short version;
    uint16_t pad0x26; // alignment padding
    uint32_t dwItemCode; // base item code as a fourcc (compared as a dword with ItemsTxt dwCode)
    union {
        struct {
            uint8_t enabled : 1; // flag bit: byte 0x2c mask 0x1
            uint8_t nolimit : 1; // flag bit: byte 0x2c mask 0x2
            uint8_t carry1 : 1; // flag bit: byte 0x2c mask 0x4
            uint8_t ladder : 1; // flag bit: byte 0x2c mask 0x8
            uint8_t : 4;  // unused
        };
        uint8_t aFlagBytes[1]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    int rarity; // read as a dword by the unique roll (RollUniqueItem)
    short lvl;
    short lvlReq;
    char chrtransform;
    char invtransform;
    char flippyfile[32];
    char invfile[32];
    uint16_t pad0x7A; // alignment padding
    int costMult;
    int costAdd;
    short dropsound;
    short usesound;
    char dropsfxframe;
    uint8_t pad0x89[3]; // alignment padding
    D2UniqueSetItemsTxtEntry sEntry[12];
}; D2_PACKED_END

#endif // D2_DEFINED_D2UniqueItemsTxt
#ifndef D2_DEFINED_D2ParsedDifficultyTreasureClassStrc
#define D2_DEFINED_D2ParsedDifficultyTreasureClassStrc
struct D2ParsedDifficultyTreasureClassStrc {
    D2ParsedActTreasureClassStrc Difficulty[3];
};

#endif // D2_DEFINED_D2ParsedDifficultyTreasureClassStrc
#ifndef D2_DEFINED_D2DataTableTxtStrc
#define D2_DEFINED_D2DataTableTxtStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DataTableTxtStrc {
    struct D2PlayerClassTxt * pTxtPlayerClass;
    struct D2TxtLinkStrc * pTxtPlayerClassLink;
    struct D2BodyLocsTxt * pTxtBodyLocs;
    struct D2TxtLinkStrc * pTxtBodyLocsLink;
    struct D2StorePageTxt * pTxtStorePage;
    struct D2TxtLinkStrc * pTxtStorePageLink;
    struct D2ElemTypesTxt * pTxtElemTypes;
    struct D2TxtLinkStrc * pTxtElemTypesLink;
    struct D2HitClassTxt * pTxtHitClass;
    struct D2TxtLinkStrc * pTxtHitClassLink;
    struct D2MonModeTxtSmall * pTxtMonMode;
    struct D2TxtLinkStrc * pTxtMonModeLink;
    struct D2PlrModeTxt * pTxtPlrMode;
    struct D2TxtLinkStrc * pTxtPlrModeLink;
    struct D2SkillCalcTxt * pTxtSkillCalc;
    struct D2TxtLinkStrc * pTxtSkillCalcLink;
    void * pSkillsCode;
    int nSkillsCodeSize;
    int nSkillsCodeCapacity;
    void * pSkillDescCode;
    int nSkillDescCodeSize;
    int nSkillDescCodeCapacity;
    struct D2MissCalcTxt * pTxtMissCalc;
    struct D2TxtLinkStrc * pTxtMissCalcLink;
    void * pMissCode;
    int nMissCodeSize;
    int nMissCodeCapacity;
    struct D2SkillsHeaderTxt * pTxtSkillsHeader;
    struct D2TxtLinkStrc * pTxtSkillsHeaderLink;
    struct D2EventsTxt * pTxtEvents;
    struct D2TxtLinkStrc * pTxtEventsLink;
    struct D2CompCodeTxt * pTxtCompCode;
    struct D2TxtLinkStrc * pTxtCompCodeLink;
    int nTxtCompCodeSize;
    struct D2MonAiTxt * pTxtMonAi;
    struct D2TxtLinkStrc * pTxtMonAiLink;
    int nTxtMonAiSize;
    struct D2TxtLinkStrc * sTxtItemsLink;
    void * pItemsCode;
    int nItemsCodeSize;
    int nItemsCodeCapacity;
    struct D2PropertiesTxt * pTxtProperties;
    struct D2TxtLinkStrc * pTxtPropertiesLink;
    int nTxtPropertiesSize;
    struct D2TxtLinkStrc * pTxtRunesLink;
    struct D2HireDescTxt * pTxtHireDesc;
    struct D2TxtLinkStrc * pTxtHireDescLink;
    struct D2StatesTxt * pTxtStates;
    struct D2TxtLinkStrc * pTxtStatesLink;
    int nTxtStatesSize;
    struct D2StatesDataTbls * pStatesDataTbls;
    struct D2StatesDataTbls * pSingleStateDataTbl[40];
    struct D2AllStatesDataTbl * pAllStatesDataTblFlag0x04;
    short nAllStatesDataTblFlag0x04Size;
    uint8_t field_0x172;
    uint8_t field_0x173;
    struct D2AllStatesDataTbl * pAllStatesDataTblFlag0x0B;
    short nAllStatesDataTblFlag0x0BSize;
    uint8_t field_0x17a;
    uint8_t field_0x17b;
    uint16_t * pAllStatesDataTblFlag0x10;
    short nAllStatesDataTblFlag0x10Size;
    uint8_t field_0x182;
    uint8_t field_0x183;
    uint16_t * pAllStatesDataTblFlag0x05;
    short nAllStatesDataTblFlag0x05Size;
    uint8_t field_0x18a;
    uint8_t field_0x18b;
    uint16_t * pStatesItemTypesDataTbl;
    short nStatesItemTypesDataTblSize;
    uint8_t field_0x192;
    uint8_t field_0x193;
    struct D2SoundsTxtSmall * pTxtSounds;
    struct D2TxtLinkStrc * pTxtSoundsLink;
    int nTxtSoundsSize;
    struct D2HirelingTxt * pTxtHireling;
    int nTxtHirelingSize;
    int nTxtHirelingIdLines[512];
    struct D2NpcTxt * pTxtNpc;
    int nTxtNpcSize;
    struct D2ColorsTxt * pTxtColors;
    struct D2TxtLinkStrc * pTxtColorsLink;
    struct D2TxtLinkStrc * pTxtMonsterTblsLink;
    struct D2ParsedTreasureClassStrc * pParsedTreasureClass;
    int nParsedTreasureClassSize;
    D2ParsedDifficultyTreasureClassStrc pParsedTreasureClassDiffActChestABC;
    struct D2MonStatsTxt * pTxtMonStats;
    struct D2TxtLinkStrc * pTxtMonStatsLink;
    int nTxtMonStatsSize;
    struct D2MonSoundsTxt * pTxtMonSounds;
    struct D2TxtLinkStrc * pTxtMonSoundsLink;
    int nTxtMonSoundsSize;
    struct D2MonStats2Txt * pTxtMonStatsEx;
    struct D2TxtLinkStrc * pTxtMonStats2Link;
    int nTxtMonStatsExSize;
    struct D2MonPlaceTxt * pTxtMonPlace;
    struct D2TxtLinkStrc * pTxtMonPlaceLink;
    int nTxtMonPlaceSize;
    struct D2MonPresetTxtPlace * pTxtMonPresetPlace;
    struct D2MonPresetTxt * pTxtMonPresetPerAct[5];
    int pTxtMonPresetPerActId[5];
    struct D2SuperUniquesTxt * pTxtSuperUniques;
    struct D2TxtLinkStrc * pTxtSuperUniquesLink;
    int nTxtSuperUniquesSize;
    uint16_t aTxtSuperUniquesHardcoded[66];
    struct D2MissilesTxt * pTxtMissiles;
    struct D2TxtLinkStrc * pTxtMissilesLink;
    int nTxtMissilesSize;
    struct D2MonLvlTxt * pTxtMonLvl;
    int nTxtMonLvlSize;
    struct D2MonSeqTxt * pTxtMonSeq;
    struct D2TxtLinkStrc * pTxtMonSeqLink;
    int nTxtMonSeqSize;
    struct D2MonSeqMonsterTbls * pMonSeqMonsterTbls;
    int nMonSeqMonsterTblsSize;
    struct D2SkillDescTxt * pTxtSkillDesc;
    struct D2TxtLinkStrc * pTxtSkillDescLink;
    int nTxtSkillDescSize;
    struct D2SkillsTxt * pTxtSkills;
    struct D2TxtLinkStrc * pTxtSkillsLink;
    int nTxtSkillsCount;
    struct D2SkillsPerClassCounter * pSkillsPerClassCounter;
    int nSkillCountMaxPerClass;
    int16_t * pSkillsPerClassStrc;
    int nPassiveSkillsCount;
    struct D2PassiveSkillsPerClassStrc * pPassiveSkillsPerClassStrc;
    struct D2TxtLinkStrc * pTxtOverlayLink;
    struct D2OverlayTxt * pTxtOverlay;
    int nTxtOverlaySize;
    struct D2CharStatsTxt * pTxtCharStats;
    int nTxtCharStatsSize;
    struct D2ItemStatCostTxt * pTxtItemStatCost;
    struct D2TxtLinkStrc * pTxtItemStatCostLink;
    int nTxtItemStatCostSize;
    short * pItemStatCostDescPriority;
    int nItemStatCostDescPrioritySize;
    struct D2MonEquipTxt * pTxtMonEquip;
    int nTxtMonEquipSize;
    struct D2PetTypeTxt * pTxtPetType;
    struct D2TxtLinkStrc * pTxtPetTypeLink;
    int nTxtPetTypeSize;
    struct D2TxtLinkStrc * pTxtItemTypesLink;
    struct D2ItemTypesTxt * pTxtItemTypes;
    int nTxtItemTypesSize;
    int nItemTypesEquivRowDwords;
    void * pTxtItemTypesUnknown;
    struct D2TxtLinkStrc * pTxtSetsLink;
    struct D2SetsTxt * pTxtSets;
    int nTxtSetsSize;
    struct D2TxtLinkStrc * pTxtSetItemsLink;
    struct D2SetItemsTxt * pTxtSetItems;
    int nTxtSetItemsSize;
    struct D2TxtLinkStrc * pTxtUniqueItemsLink;
    struct D2UniqueItemsTxt * pTxtUniqueItems;
    int nTxtUniqueItemsSize;
    struct D2TxtLinkStrc * pTxtMonPropLink;
    struct D2MonPropTxt * pTxtMonProp; // structure need to be checked if it spawns properly
    int nTxtMonPropSize;
    struct D2TxtLinkStrc * pTxtMonTypeLink;
    struct D2MonTypeTxt * pTxtMonType;
    int nTxtMonTypeSize;
    void * pTxtMonTypeUnknown; // Allocated inside of MonType
    int nMonTypeEquivRowDwords; // Allocated inside of MonType
    struct D2TxtLinkStrc * pTxtMonUmodLink;
    struct D2MonUModTxt * pTxtMonUmod;
    int nTxtMonUmodSize;
    struct D2LevelsTxt * pTxtLevels;
    int nTxtLevelsSize;
    struct D2LevelDefsTxt * pTxtLevelDefs;
    struct D2LvlPrestTxt * pTxtLvlPrest;
    int nTxtLvlPrestSize;
    int nChargedSkillLevelBits;
    int dwChargedSkillLevelMask;
    struct D2AnimDataStrc * pAnimTbls;
    struct D2ExperienceTxt * pTxtExperience;
    struct D2DifficultyLevelsTxt * pTxtDifficultyLevels;
    int nTxtDifficultyLevelsSize;
    BOOL bUseTxt;
    int nRoomDataGenerationB; // copied from D2DrlgStrc.nRoomDataGeneration; a counter, not a pointer
    int nRoomDataFreeGenerationB; // copied from D2DrlgStrc.nRoomDataFreeGeneration in DrlgRoomExUpdateClientRoomExActivation; a counter, not a pointer
    int nRoomDataFreeGenerationA; // copied from D2DrlgStrc.nRoomDataFreeGeneration in DrlgRoomExUpdateClientRoomExActivation; a counter, not a pointer
    int nRoomDataGenerationA; // copied from D2DrlgStrc.nRoomDataGeneration in DrlgRoomExUpdateClientRoomExActivation; a counter, not a pointer
}; D2_PACKED_END

#endif // D2_DEFINED_D2DataTableTxtStrc
namespace D2Common::Skills {

__attribute__((noinline)) inline struct D2SkillsTxt * __fastcall GetLine(eD2Skills eSkill);
__attribute__((noinline)) inline void __fastcall StoreLastSkillHit(eSkillEType pSkill, struct D2UnitStrc * pUnit, eD2UnitType nUnitType, uint32_t nUid);
inline struct D2SkillDescTxt * __fastcall GetSkillDescription(eD2Skills eSkillId);
__attribute__((noinline)) inline int32_t __fastcall GetMaxLevelForSkill(int32_t skillId);
inline int32_t __fastcall GetManaCostMultiplier(int32_t nSkillId);
inline int32_t __fastcall MissileGetBoltSpeed(int32_t nSkillId, int32_t nSkillLevel);
__attribute__((noinline)) inline int32_t __fastcall GetSkillRange(eD2Skills eSkill, int32_t pnSkillLevel);
inline int32_t __fastcall GetSkilParam1(eD2Skills eSkill);
__attribute__((noinline)) inline int32_t __fastcall GetSkilParam2(eD2Skills eSkill);
__attribute__((noinline)) inline int32_t __fastcall GetSkilParam3(eD2Skills eSkill);
inline int32_t __fastcall GetSkillParam4(int32_t nSkillId, int32_t nSkillLevel);
__attribute__((noinline)) inline int32_t __fastcall GetTxtSkillParam5(int32_t nSkillId);
// Returns the passivestate field from D2SkillsTxt for the given skill ID. Returns 0 if invalid or no passive state.
int __stdcall GetPassiveState(int nSkillId);
int __stdcall GetSkillMode(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
struct D2SkillListStrc * __stdcall CreateSkillsList(struct D2PoolManagerStrc * pMemory);
struct D2SkillStrc * __stdcall GetNext(struct D2SkillStrc * pSkill);
struct D2SkillStrc * __stdcall GetFirstSkill(struct D2SkillListStrc * pSkillsList);
struct D2SkillStrc * __fastcall GetSkillByIdAndOwner(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nOwnerGUID);
// Thin wrapper around UNIT_GetSkill. Called from 82+ sites including skill spawn, hit calculation, etc.
struct D2SkillStrc * __fastcall GetSkillByEnum(struct D2UnitStrc * pUnit, eD2Skills eSkill);
struct D2LightMapStrc * __stdcall SwapLightMap(struct D2UnitStrc * pUnit, struct D2LightMapStrc * pLight);
int32_t __stdcall GetOwnerGUID(struct D2SkillStrc * pSkill);
BOOL __stdcall GetSkillData(struct D2SkillStrc * pSkill, int32_t * pOwnerGUID, eD2Skills * pSkillId, int32_t * pLevel, int32_t * pCharges);
void __stdcall SelectSkillLeft(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nOwnerGUID);
void __stdcall SelectSkillRight(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nOwnerGUID);
eD2Skills __stdcall GetSkillId(struct D2SkillStrc * pSkill, char * szName, int32_t nLine);
struct D2SkillsTxt * __fastcall GetSkillsTxt(struct D2SkillStrc * pSkill);
// Returns the effective level of a skill, optionally including level bonuses. Clamps result between 0 and max experience table level.
int __stdcall GetSkillLevel(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill, BOOL bApplyBonus);
int32_t __stdcall GetSkillBonus(struct D2UnitStrc * pUnit, eD2Skills eSkill);
void __stdcall SetSkillMode(struct D2SkillStrc * pSkill, uint32_t nMode);
int32_t __stdcall GetMode(struct D2SkillStrc * pSkill);
int32_t __stdcall GetParam1(struct D2SkillStrc * pSkill);
int32_t __stdcall GetParam2(struct D2SkillStrc * pSkill);
int32_t __stdcall GetParam3(struct D2SkillStrc * pSkill);
int32_t __stdcall GetParam4(struct D2SkillStrc * pSkill);
void __stdcall SetParam1(struct D2SkillStrc * pSkill, int32_t nPar1);
void __stdcall SetParam2(struct D2SkillStrc * pSkill, int32_t nPar2);
void __stdcall SetParam3(struct D2SkillStrc * pSkill, int32_t nPar3);
void __stdcall SetParam4(struct D2SkillStrc * pSkill, int32_t nPar4);
void __stdcall SetFlags(struct D2SkillStrc * pSkill, int32_t nFlags);
int32_t __stdcall GetFlags(struct D2SkillStrc * pSkill);
BOOL __stdcall SkillCalcIfWeCanSkillThisSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill);
uint32_t __stdcall CheckRequiredAttributes(struct D2UnitStrc * pUnit, eD2Skills eSkill);
uint32_t __stdcall CalcToHit(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel);
int32_t __stdcall GetTotalSkillLevel(struct D2UnitStrc * pUnit, eD2Skills eSkill);
int32_t __stdcall CalcManaCost(eD2Skills eSkillId, int32_t nSkillLevel);
int32_t __stdcall MinDamage(struct D2UnitStrc * pUnit, int32_t eSkillId, int32_t nSkillLevel, BOOL bApplyMastery);
int32_t __stdcall MaxDamage(struct D2UnitStrc * pUnit, int32_t eSkillId, int32_t nSkillLevel, int32_t bApplyElemBonus);
int32_t __stdcall GetElementalLength(struct D2UnitStrc * pUnit, int32_t eSkillId, int32_t nSkillLevel, int32_t nUnused);
int32_t __stdcall GetCharClassFromSkillId(int32_t eSkillId);
uint32_t __stdcall GetCharClassFromSkillIdValidated(int32_t eSkillId, int * pOutCharClass);
int32_t __stdcall GetQuantity(struct D2SkillStrc * pSkill);
void __stdcall SetQuantity(struct D2SkillStrc * pSkill, int32_t nQuantity);
void __stdcall GetStateTransformGfx(struct D2UnitStrc * pUnit, eD2UnitType * pUnitType, int * pGfxClass, int * pAnimMode, char * szFile, int32_t nLine);
int32_t __stdcall GetSkillWeaponClass(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
uint32_t __stdcall D2CheckIfCorpseIsConsumable(struct D2UnitStrc * pUnit, int32_t bCheckDead);
uint32_t __stdcall IsCorpseValidForRevive(struct D2UnitStrc * pUnit);
int __stdcall IsSelectableCorpse(struct D2UnitStrc * pUnit);
uint32_t __stdcall CanReviveMonster(struct D2UnitStrc * pUnit);
int __stdcall IsSelectableCorpse2(struct D2UnitStrc * pUnit);
int __stdcall IsSelectableCorpse3(struct D2UnitStrc * pUnit);
int32_t __stdcall GetThrownWeaponBonus(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit1, struct D2SkillStrc * pSkill, int32_t nThrowBonusType, struct D2UnitStrc * pUnit2);
int32_t __stdcall GetItemBonusDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, struct D2SkillStrc * pSkill, int32_t nDamageType);
uint32_t __stdcall HasLineOfSight(LONG nSrcX, LONG nSrcY, LONG nDestX, LONG nDestY, struct D2RoomStrc * pRoom, int32_t eCollisionFlag);
uint32_t __stdcall HasLineOfSightToUnit(LONG nSrcX, LONG nSrcY, struct D2UnitStrc * pUnit, int32_t eCollisionFlag);
int32_t __stdcall CalcManaCostShifted(int32_t eSkillId, int32_t nSkillLevel);
int32_t __stdcall GetParam01WithDiminishing(int32_t nLevel, int32_t nSkillId);
int32_t __stdcall GetParam45WithDiminishing(int32_t nLevel, int32_t nSkillId);
uint32_t __stdcall FindTeleportPosition(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t * pnDestX, uint32_t * pnDestY);
int __stdcall GetArrowModifierSkill(struct D2UnitStrc * pUnit, int * pnStatLevel);
uint32_t __stdcall CheckSkillFlagBit1(int32_t nSkillId);
BOOL __stdcall StatesRemoveDisguiseStates(struct D2UnitStrc * pUnit);
eD2Skills __stdcall GetClassSkillByIndex(uint32_t nClassId, int32_t nSkillIndex);
int32_t __stdcall AmountOfSkillsByClassId(uint32_t nClassId);
int32_t __stdcall GetConcentrationDamageBonus(struct D2UnitStrc * pUnit, int32_t nSkillId);
void __stdcall CalcKickDamage(struct D2UnitStrc * pUnit, int * pnMinDamage, int * pnMaxDamage, int * pnDamagePercent);
int32_t __stdcall D2GetSkillCalc(struct D2UnitStrc * pUnit, int32_t calc, eD2Skills eSkill, int32_t nSkillLvl);
uint32_t __stdcall EvalDescCalcBytecode(struct D2UnitStrc * pUnit, uint32_t nCalcOffset, eD2Skills eSkillId, int32_t nSkillLevel);
void __stdcall UpdatePassiveSkillStats(struct D2UnitStrc * pUnit, eD2Skills eSkill);
void __stdcall UpdateAllPassiveSkills(struct D2UnitStrc * pUnit);
void __stdcall RemoveSkillCallback(struct D2UnitStrc * pUnit, eD2Skills eSkill, char * szSourceFile, int32_t nLine);
struct D2SkillStrc * __stdcall AllocSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill);
void __stdcall AddSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t bRemoveAtZero, char * szFile, int32_t nLine);
void __stdcall AddOrRemoveItemSkillThunk(struct D2UnitStrc * pUnit, int32_t nOwnerGUID, int32_t eSkill, int32_t nLevel, int32_t nCharges, int32_t bRemove);
int32_t __stdcall CanUseSkill(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
void __stdcall SetSkillLevelBonus(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nLevelBonus);
void __stdcall AdjustSkillLevelBonus(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nDelta);
int32_t __stdcall CalcMinDamage(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nSkillLevel, int32_t bUseWeaponDamage);
int32_t __stdcall CalcMaxDamage(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nSkillLevel, int32_t bUseWeaponDamage);
void __stdcall FillSkillsList(struct D2UnitStrc * pUnit);
// Calculates a skill parameter value using Param[6] and
// Param[7] from SkillsTxt. Formula: (level - 1) * Param[7] + Param[6]. Returns 0 if skill ID or level is
// invalid.
int32_t __fastcall CalcSkillParam(eD2Skills eSkill, int32_t nSkillLevel);
int GetPassiveSkillsCount();
short __fastcall GetPassiveSkillId(int nIndex);
int __fastcall Min(int nLeft, int nRight, uint32_t nOperand3, void * pContext);
int __fastcall Max(int nLeft, int nRight, uint32_t nOperand3, void * pContext);
int __fastcall RandomRange(int32_t pnMinVal, int32_t nRange, uint32_t nUnused, struct D2SkillCalcContextStrc * pnSeed);
int __fastcall GetMissileSpecialParam(int32_t nParamIndex, uint8_t bParamType, uint32_t nUnused, struct D2SkillCalcContextStrc * ppContext);
int32_t __fastcall GetUnitStatValue(eD2UnitStat eUnitStat, int32_t nShiftCount, uint32_t nUnused, struct D2UnitStrc * * ppContext);
int32_t __stdcall GetRangeType(struct D2SkillStrc * pSkill);
struct D2SkillStrc * __fastcall GetLeftSkill(struct D2SkillListStrc * pSkillsList);
struct D2SkillStrc * __fastcall GetRightSkill(struct D2SkillListStrc * pSkillsList);
void __fastcall SetCurrentSkill(struct D2SkillListStrc * pPlayerSkills, struct D2SkillStrc * pSkill);
struct D2SkillStrc * __fastcall GetCurrentSkill(struct D2SkillListStrc * pSkillsList);
struct D2LightMapStrc * __stdcall GetLightMap(struct D2UnitStrc * pUnit);
void __stdcall FreeSkillList(struct D2UnitStrc * pUnit);
BOOL __stdcall SetCharges(struct D2SkillStrc * pSkill, int32_t nCharges);
uint32_t __fastcall GetSequenceId(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
int32_t __stdcall GetShrineBonus(struct D2UnitStrc * pUnit);
int __stdcall GetTargetInfo(struct D2SkillStrc * pSkill);
void __stdcall SetTargetInfo(struct D2SkillStrc * pSkill, int32_t nTargetInfo);
int __stdcall GetTargetType(struct D2SkillStrc * pSkill);
void __stdcall SetTargetType(struct D2SkillStrc * pSkill, int32_t nTargetType);
void __stdcall ClearTargetInfoAndType(struct D2SkillStrc * pSkill);
int32_t __stdcall GetReqLevel(eD2Skills eSkill);
int32_t __stdcall GetRequiredLevel(struct D2UnitStrc * pUnit, eD2Skills eSkill);
int32_t __fastcall GetSkillLevelById(struct D2UnitStrc * pUnit, eD2Skills eSkill);
int32_t __fastcall GetValueByLevelBreakpoints(int32_t nLevel, int * pLevelArray);
int __stdcall CheckAnimModeForMonster(int32_t eAnimMode, int32_t nMonId);
void __stdcall InitSkillSequence(struct D2UnitStrc * pUnit, int32_t bIsPlayerUnit, int32_t nSeqId);
int32_t __stdcall CalcDamageReduction(int32_t nLevel);
int32_t __fastcall CalcSynergyValueRecursive(int32_t nLevel, int32_t nMinVal, int32_t nMaxVal);
int32_t __stdcall CalcDiminishingReturns(int32_t nLevel, int32_t nMinVal, int32_t nMaxVal);
int32_t __stdcall GetParam23WithDiminishing(int32_t nLevel, int32_t nSkillId);
void __stdcall NoOpThreeArgs(int nUnused1, int nUnused2, int nUnused3);
int __stdcall CalcAttackFrames(struct D2UnitStrc * pUnit);
uint32_t __stdcall EvalDescCalcValue(struct D2UnitStrc * pUnit, uint8_t byCalcType, eD2Skills eSkill, int nSkillLevel);
uint32_t __fastcall DescCalcCallbackEval(uint8_t nCalcCode, struct D2SkillCalcContextStrc * pCalcCtx);
int __fastcall EvalSkillDescCalcCurrentLevel(eD2Skills eSkill, uint8_t byCalcType, uint32_t nUnused, struct D2UnitStrc * * ppUnit);
uint32_t __fastcall EvalSkillDescCalcChained(eD2Skills eSkill, uint8_t byInnerCalcType, uint8_t bCalcIndex, struct D2SkillCalcContextStrc * ppUnit);
void __stdcall AddOrRemoveItemSkill(struct D2UnitStrc * pUnit, int32_t nOwnerGUID, eD2Skills eSkill, int32_t nLevel, int32_t nCharges, int32_t bRemove);
// Checks whether the unit satisfies a skill's weapon/ammo requirement before the skill can be used. If the
// skill record has flag 0x10 set it instead checks the skill's nQuantity (charge/ammo count > 0). Otherwise
// it branches on the skill record's weapon-requirement code: 2 and 4 require an equipped throwable weapon (or
// its item_throwable stat) in main/alt hand via GetEquippedWeaponInfo + sGetWeaponByHand; 5 requires a melee
// weapon of ITEMTYPE_Weapon and dual-wield capability. Any other code returns 1 (no requirement). Returns
// nonzero if the requirement is met, 0 otherwise. Evaluates a passive skill's elemental calc value for a
// specific element type (0=min fire/0x156, 1=min cold/0x157, 2=min lightning/0x158). Searches the skill's
// passivestat array for the matching stat ID, then calls D2GetSkillCalc on the corresponding passivecalc
// slot. Returns 0 if the skill/level is invalid or the element type is not found in passivestat.
uint32_t __stdcall GetPassiveElementCalc(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nSkillLevel, int32_t nElementType);
// 18 internal functions (defined in .cpp)

} // namespace D2Common::Skills