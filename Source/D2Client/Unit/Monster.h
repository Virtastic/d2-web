#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2AiGeneralStrc;
struct D2MonStatsTxt;
struct D2MonsterAiParameterStruct;
struct D2PalShiftEntryStrc;
struct D2RoomStrc;
struct D2ServerMessageHandleStrc;
struct D2UnitStrc;
struct SGAMEDATA;
typedef uint32_t eD2MonsterAnimMode;
typedef uint32_t eMissilesId;
struct D2AiParamStrc;
#ifndef D2_DEFINED_FN_AI_Main
#define D2_DEFINED_FN_AI_Main
typedef void (__fastcall *AI_Main)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2AiParamStrc * pAiParam);
#endif
#ifndef D2_DEFINED_FN_fpMonsterAiForEach
#define D2_DEFINED_FN_fpMonsterAiForEach
typedef struct D2UnitStrc * (__fastcall *fpMonsterAiForEach)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pOther, struct D2MonsterAiParameterStruct * test);
#endif
#ifndef D2_DEFINED_FN_fpMonsterUModHandler
#define D2_DEFINED_FN_fpMonsterUModHandler
typedef void (__fastcall *fpMonsterUModHandler)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, uint32_t nUModId, int32_t bUnique);
#endif

struct D2MonStats2Txt;
struct D2MonsterNameStrc;

#ifndef D2_DEFINED_D2AiParamStrc
#define D2_DEFINED_D2AiParamStrc
struct D2AiParamStrc {
    struct D2AiGeneralStrc * pMonsterAiGeneral;
    void (__fastcall *fpAiFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *);
    struct D2UnitStrc * pTarget;
    int field_0xC;
    int nVelocity;
    int nDistanceToTarget;
    int bEngagedInCombat; // path/combat mode flag
    struct D2MonStatsTxt * pMonStats;
    struct D2MonStats2Txt * pMonStats2;
};

#endif // D2_DEFINED_D2AiParamStrc
#ifndef D2_DEFINED_D2ClientMonAnimModeEntryStrc
#define D2_DEFINED_D2ClientMonAnimModeEntryStrc
struct D2ClientMonAnimModeEntryStrc {
    int32_t nPathStepMode;
    int32_t nFrameAdvanceMode;
    int32_t nCompletionMode;
};

#endif // D2_DEFINED_D2ClientMonAnimModeEntryStrc
#ifndef D2_DEFINED_D2SCmdSetSpawnerMonsterStrc
#define D2_DEFINED_D2SCmdSetSpawnerMonsterStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SCmdSetSpawnerMonsterStrc {
    uint8_t nPacketId;
    uint32_t nUnitGUID;
    uint16_t wValue;
}; D2_PACKED_END

#endif // D2_DEFINED_D2SCmdSetSpawnerMonsterStrc
struct D2MercInitArgStrc {
    D2MercInitArgStrc() = default;
    D2MercInitArgStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2MercInitArgStrc(uint16_t wInitSeed, uint16_t wPad, uint32_t nSeed) : wInitSeed(wInitSeed), wPad(wPad), nSeed(nSeed) {}

    uint16_t wInitSeed;
    uint16_t wPad; // never written
    uint32_t nSeed;
    uint32_t dwUnused08; // never read by MercInitFromPacket
    uint32_t dwUnused0C;
};

#ifndef D2_DEFINED_D2MonMsgAnimModeStrc
#define D2_DEFINED_D2MonMsgAnimModeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonMsgAnimModeStrc {
    eD2MonsterAnimMode eMode; // Mode MonsterMessage sets for this message id; 0x10 = none (sIsModeMoveFlagSet rejects >= 0x10)
    int bCheckMoveFlag; // Nonzero: test the MonStats2 per-mode move flag
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonMsgAnimModeStrc
#ifndef D2_DEFINED_D2MonStats2Txt
#define D2_DEFINED_D2MonStats2Txt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MonStats2Txt {
    short Id;
    uint8_t field_0x2;
    uint8_t field_0x3;
    union {
        struct {
            uint8_t noGfxHitTest : 1;
            uint8_t noMap : 1;
            uint8_t noOvly : 1;
            uint8_t isSel : 1;
            uint8_t alSel : 1;
            uint8_t noSel : 1;
            uint8_t shiftSel : 1;
            uint8_t corpseSel : 1;
            uint8_t revive : 1;
            uint8_t isAtt : 1;
            uint8_t isSmall : 1; // Do not name small, this wont compile
            uint8_t large : 1;
            uint8_t soft : 1;
            uint8_t critter : 1;
            uint8_t shadow : 1;
            uint8_t noUniqueShift : 1;
            uint8_t compositeDeath : 1;
            uint8_t inert : 1;
            uint8_t objCol : 1;
            uint8_t deadCol : 1;
            uint8_t unflatDead : 1;
            uint8_t : 3;  // unused
        };
        uint8_t aFlagBytes[3]; // the same flag bits as bytes, the width the code tests them at (bit n = aFlagBytes[n >> 3] & (1 << (n & 7)))
    };
    uint8_t field_0x7;
    char SizeX;
    char SizeY;
    char spawnCol;
    char Height;
    uint8_t overlayHeight;
    uint8_t pixHeight;
    uint8_t MeleeRng;
    uint8_t field_0xf;
    int BaseW;
    char HitClass;
    uint8_t aComponents[16]; // HDv,TRv,LGv,Rav,Lav,RHv,LHv,SHv,S1v,S2v,S3v,S4v,S5v,S6v,S7v,S8v
    uint8_t byTotalFrames; // total frame count across component groups (written by MONSTERTBLS_ParseMonSeqField on final seq slot, clamped <=0xfe)
    uint8_t aCompCodes[192]; // component code table: 16 seq slots x 12 bytes (3 dwords each); resolved class ids from comp code names, MONSTERTBLS_ParseMonSeqField
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t HD[2]; // flag bit: byte 0xe8 mask 0x1
    uint8_t field_0xea;
    uint8_t field_0xeb;
    uint8_t TotalPieces;
    uint8_t field_0xed;
    uint8_t field_0xee;
    uint8_t field_0xef;
    uint8_t mDT[2]; // flag bit: byte 0xf0 mask 0x1
    uint8_t field_0xf2;
    uint8_t field_0xf3;
    uint8_t byDirDT[16]; // dDT - NumDirections for Dead mode
    uint8_t A1mv[2]; // flag bit: byte 0x104 mask 0x10
    uint8_t field_0x106;
    uint8_t field_0x107;
    uint8_t byInfernoLen; // InfernoLen - number of inferno (channeled) sub-anims
    uint8_t byInfernoAnim; // InfernoAnim - inferno animation rate
    uint8_t byInfernoRollback; // InfernoRollback - inferno rollback frame
    char byResurrectMode; // ResurrectMode - mode code resurrected monster plays in (FIELDTYPE_CODE_CHAR via pTxtMonModeLink)
    uint16_t wResurrectSkill; // ResurrectSkill — skill used when resurrecting
    short nHtTop; // htTop — hit-test box top
    short nHtLeft; // htLeft — hit-test box left
    short nHtWidth; // htWidth — hit-test box width
    short nHtHeight; // htHeight — hit-test box height
    uint8_t field_0x116;
    uint8_t field_0x117;
    int nAutomapCel; // automapCel — cel to display on automap for this monster
    uint8_t byLocalBlood; // localBlood — local blood type (0=none, 1=small, 2=large)
    uint8_t byBleed; // bleed — blood count multiplier
    uint8_t byLight; // light — light radius
    uint8_t byLgtR; // light red component (AllocLightMap R param)
    uint8_t byLgtG; // light green component (AllocLightMap G param)
    uint8_t byLgtB; // light blue component (AllocLightMap B param)
    uint8_t byUtrans[3]; // Utrans — unique colour transform (normal difficulty)
    uint8_t field_0x125;
    uint8_t field_0x126;
    uint8_t field_0x127;
    int nHeart; // Heart — body part item code (4-char raw)
    int nBodyPart; // BodyPart — body part item code (4-char raw)
    uint8_t byRestore; // restore - whether monster respawns
    uint8_t field_0x131;
    uint8_t field_0x132;
    uint8_t field_0x133;
}; D2_PACKED_END

#endif // D2_DEFINED_D2MonStats2Txt
struct D2MonsterAiSelectTarget {
    uint32_t nY;
    int nRisk;
    uint32_t field2_0x8;
    struct D2UnitStrc * pTarget;
    uint32_t nCount;
};

#ifndef D2_DEFINED_D2MonsterAnimModeFlagsStrc
#define D2_DEFINED_D2MonsterAnimModeFlagsStrc
struct D2MonsterAnimModeFlagsStrc {
    int nSequenceFlags;
    int nAltFlags;
    int bHasMonStats;
};

#endif // D2_DEFINED_D2MonsterAnimModeFlagsStrc
#ifndef D2_DEFINED_D2MonsterCofStatusEntryStrc
#define D2_DEFINED_D2MonsterCofStatusEntryStrc
struct D2MonsterCofStatusEntryStrc {
    int nModeLoadStatus[20]; // Load status per mode: 0=not loaded, 1=loaded
    int nModePrecacheStatus[20]; // Precache status per mode: 0=not started, 1=in progress
};

#endif // D2_DEFINED_D2MonsterCofStatusEntryStrc
union D2MonsterData0x2c {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    struct D2MonsterNameStrc * pMonsterName; // Clientside name
    struct D2AiParamStrc * pAiParam; // Serverside Ai param
};

struct D2MonsterDataComponents {
    uint8_t HD;
    uint8_t TR;
    uint8_t LG;
    uint8_t RA;
    uint8_t LA;
    uint8_t RH;
    uint8_t LH;
    uint8_t SH;
    uint8_t S1;
    uint8_t S2;
    uint8_t S3;
    uint8_t S4;
    uint8_t S5;
    uint8_t S6;
    uint8_t S7;
    uint8_t S8;
};

#ifndef D2_DEFINED_D2MonsterEquipEntryStrc
#define D2_DEFINED_D2MonsterEquipEntryStrc
struct D2MonsterEquipEntryStrc {
    char szItemCode[4]; // space-padded item code
    int dwBodyLocAndFlag; // 0x101..0x10a, read with the code by EquipFromClassTable
};

#endif // D2_DEFINED_D2MonsterEquipEntryStrc
#ifndef D2_DEFINED_D2MonsterForEachStruct
#define D2_DEFINED_D2MonsterForEachStruct
struct D2MonsterForEachStruct {
    int value;
    struct D2UnitStrc * (__fastcall *pCallBack)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, struct D2MonsterAiParameterStruct *);
};

#endif // D2_DEFINED_D2MonsterForEachStruct
struct D2MonsterModeStrc {
    struct D2AiGeneralStrc * pMonsterAiGeneral; // AI general data (also flag bytes [0..1] cleared on path/target change). Aliases D2AiParamStrc.pMonsterAiGeneral
    void (__fastcall *fpAiFunction)(::SGAMEDATA *, struct D2UnitStrc *, struct D2AiParamStrc *); // AI main fn / cached path target unit. Aliases D2AiParamStrc.fpAiFunction
    struct D2UnitStrc * pTarget; // Cached path target unit (GetXSP1). Aliases D2AiParamStrc.pTarget
    int nCachedTargetY; // Cached path target Y coord. Aliases D2AiParamStrc.field_0xC
    int nVelocity; // Velocity percent override. Aliases D2AiParamStrc.nVelocity
    int nDistanceToTarget; // Distance-to-target (10 when target present). Aliases D2AiParamStrc.nDistanceToTarget
    int nStoredX; // Stored position X; consumed/zeroed by sConsumeStoredPosition
    int nStoredY; // Stored position Y; consumed/zeroed by sConsumeStoredPosition
    uint8_t nStoredFlags; // Stored position flags byte; consumed/zeroed by sConsumeStoredPosition
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
};

#ifndef D2_DEFINED_D2MonsterNameStrc
#define D2_DEFINED_D2MonsterNameStrc
struct D2MonsterNameStrc {
    uint16_t wszMonsterName[18];
};

#endif // D2_DEFINED_D2MonsterNameStrc
#ifndef D2_DEFINED_D2MonsterPalShiftSlotStrc
#define D2_DEFINED_D2MonsterPalShiftSlotStrc
struct D2MonsterPalShiftSlotStrc {
    int32_t nMonsterId;
    struct D2PalShiftEntryStrc * pPalShift;
};

#endif // D2_DEFINED_D2MonsterPalShiftSlotStrc
#ifndef D2_DEFINED_D2MonsterUModHandlerRowStrc
#define D2_DEFINED_D2MonsterUModHandlerRowStrc
struct D2MonsterUModHandlerRowStrc {
    void (__fastcall *pfnModeStart)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // Mode start: run before a monster mode change other than GetHit (DispatchUModModeStart, index 0)
    void (__fastcall *pfnModeChange)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // Mode change: run after the mode's start handler (DispatchUModModeChange, index 1)
    void (__fastcall *pfnEvent)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // Scheduled monster timer event 7 (DispatchUModEvent, index 2)
    void (__fastcall *pfnAttackHit)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // The monster's own attack landed (DispatchUModOnAttack from DamageApplyDamageToUnit, index 3)
    void (__fastcall *pfnDamaged)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // The monster was hit (DispatchUModDamaged from GetHitCalculation, index 4)
    void (__fastcall *pfnMissile)(::SGAMEDATA *, struct D2UnitStrc *, uint32_t, int32_t); // The monster created a missile
};

#endif // D2_DEFINED_D2MonsterUModHandlerRowStrc
// =============================================================================
// Global data (co-located with struct definitions)
// =============================================================================

namespace D2Client::UNIT::Monster {

extern D2MonMsgAnimModeStrc gaMonMsgAnimModeTable[30];

// Iterates the monster's MonUModList
// (up to 9 modifiers) and calls, for each slot, the function pointer at gapMonUniqueModDispatchTable[modIdx*5
// + nIndex], passing bIsChampion. nIndex selects the lifecycle phase (e.g. apply, remove). Skips null
// entries. Guards: unit must be a monster with valid pMonData and a non-null mod list.
void __stdcall MonUniqueDispatchModifierByIndex(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nIndex);
void __fastcall MonUniqueDispatchModIdle(struct D2UnitStrc * pUnit);
void __fastcall MonUniqueDispatchModWalk(struct D2UnitStrc * pUnit);
void __fastcall MonUniqueDispatchModGetHit(struct D2UnitStrc * pUnit);
void __fastcall MonUniqueDispatchModDeath(struct D2UnitStrc * pUnit);
void __fastcall MonUniqueDispatchModAttack(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __fastcall BuildUniqueName(struct D2UnitStrc * pUnit, uint16_t * wszText, int32_t nPrefixId, uint16_t nSuffixId);
uint32_t __fastcall GetNameModifierStringId(struct D2UnitStrc * pUnit, uint16_t wMask);
void __fastcall SetMonStatsTxtAndType(struct D2UnitStrc * pUnit, uint16_t wParam);
int32_t * __fastcall GetMonsterAi(struct D2UnitStrc * pUnit);
int32_t __fastcall GetOwnerGUID(struct D2UnitStrc * pUnit);
void __fastcall SetOwnerGUID(struct D2UnitStrc * pUnit, int32_t nOwnerGUID);
int * __fastcall GetAiDataPtr(struct D2UnitStrc * pUnit);
void __fastcall InitLightMap(struct D2UnitStrc * pUnit);
BOOL __fastcall IsMonsterChampion(struct D2UnitStrc * pUnit);
int32_t __fastcall IsMonsterGhostly(struct D2UnitStrc * pUnit);
BOOL __fastcall IsMonsterUnique(struct D2UnitStrc * pUnit);
int32_t __fastcall IsMonsterMinion(struct D2UnitStrc * pUnit);
BOOL __fastcall IsMonsterSuperUnique(struct D2UnitStrc * pUnit);
void __fastcall ExplodeOwnerMissile(struct D2UnitStrc * pUnit);
uint32_t __fastcall CheckCatapultFiringPosition(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t dwUnused, uint32_t dwUnused2);
void __fastcall InitMonsterUnit(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nOverrideMode, int32_t nY, int32_t nClassId, uint32_t nAnimMode);
void __fastcall FreeMonster(struct D2UnitStrc * pUnit);
void __fastcall TransformToClassId(struct D2UnitStrc * pUnit, int32_t nClassId);
void __stdcall SpawnFetishMissileSpread(struct D2UnitStrc * pUnit, eMissilesId nMissileId, int32_t nTargetX, int32_t nTargetY);
void __fastcall SpawnBloodParticles(struct D2UnitStrc * pUnit, int nDefaultCount, int nBloodDirSlot);
void __fastcall MonsterMessage(int32_t nMessageType, struct D2UnitStrc * pUnit, struct D2ServerMessageHandleStrc * pMessage);
void __fastcall MercInitFromPacket(struct D2UnitStrc * pUnit, struct D2MercInitArgStrc * pMercInit);
int __fastcall CanBeConverted(struct D2UnitStrc * pUnit);
void __fastcall CMonstersSetSpawnerMonsterClass(struct D2SCmdSetSpawnerMonsterStrc * pPacket);
uint32_t __fastcall UpdateMonsterAnimByMode(struct D2UnitStrc * pUnit, struct D2ClientMonAnimModeEntryStrc * pAnimModeEntry);
void __fastcall UpdateUnitNameplate(struct D2UnitStrc * pDynamicPath);
void StaticInitGnMonsterUniqueNameBuffer();
// 11 internal functions (defined in .cpp)

} // namespace D2Client::UNIT::Monster