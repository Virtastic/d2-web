#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ObjGroupTxt;
struct D2ObjectsTxt;
struct D2PoolManagerStrc;
struct D2ShrinesTxt;

#ifndef D2_DEFINED_D2ObjGroupTxt
#define D2_DEFINED_D2ObjGroupTxt
struct D2ObjGroupTxt {
    uint32_t dwId[8];
    uint8_t nDensity[8];
    uint8_t nProbability[8];
    uint8_t nShrines;
    uint8_t nWells;
    uint16_t pad0x32;
};

#endif // D2_DEFINED_D2ObjGroupTxt
#ifndef D2_DEFINED_D2ShrinesTxt
#define D2_DEFINED_D2ShrinesTxt
struct D2ShrinesTxt {
    uint8_t nCode;
    uint8_t pad0x01[3];
    uint32_t dwArg0;
    uint32_t dwArg1;
    uint32_t dwDurationInFrames;
    uint8_t nResetTimeInMins;
    uint8_t nRarity;
    char szViewname[32];
    char szNiftyphrase[128];
    uint8_t nEffectClass;
    uint8_t pad0xB3;
    uint32_t dwLevelMin;
};

#endif // D2_DEFINED_D2ShrinesTxt
#ifndef D2_DEFINED_D2ObjectsTxt
#define D2_DEFINED_D2ObjectsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjectsTxt {
    char Name[64];
    uint16_t NameWideString[64];
    char Token[2];
    char TokenNul; // the NUL CompileTxt writes after column Token
    char SpawnMax;
    bool Selectable[8];
    char TrapProb;
    uint8_t field_0xcd;
    uint8_t field_0xce;
    uint8_t field_0xcf;
    int SizeX;
    int SizeY;
    uint32_t FrameCnt[8]; // per-mode frame count, 24.8 fixed point; read with an unsigned >> 8
    short FrameDelta[8];
    bool CycleAnim[8];
    uint8_t Lit[8];
    bool BlocksLight[8];
    bool HasCollision[8];
    bool IsAttackable;
    uint8_t Start[8];
    char OrderFlag[8];
    bool EnvEffect;
    bool IsDoor;
    bool BlocksVis;
    char Orientation;
    bool PreOperate;
    char Trans;
    bool Mode[8];
    uint8_t field_0x147;
    int Xoffset;
    int Yoffset;
    bool Draw;
    bool HD;
    bool TR;
    bool LG;
    bool RA;
    bool LA;
    bool RH;
    bool LH;
    bool SH;
    bool S1;
    bool S2;
    bool S3;
    bool S4;
    bool S5;
    bool S6;
    bool S7;
    bool S8;
    uint8_t TotalPieces;
    uint8_t XSpace;
    uint8_t YSpace;
    char Red;
    char Green;
    char Blue;
    char SubClass;
    int NameOffset;
    uint8_t field_0x16c;
    bool MonsterOK;
    char OperateRange;
    uint8_t ShrineFunction; // read zero-extended (movzx) by sDispatchShrineServerActivate
    char Act;
    bool Lockable;
    bool Gore;
    bool Restore;
    bool RestoreVirgins;
    bool Sync;
    uint8_t field_0x176;
    uint8_t field_0x177;
    int Parm[8]; // Objects.txt Parm0..Parm7; the bin field table (TXT loader) fills them
    char nTgtFX;
    char nTgtFY;
    char nTgtBX;
    char nTgtBY;
    char Damage;
    bool CollisionSubst;
    uint8_t field_0x19e;
    uint8_t field_0x19f;
    int Left;
    int Top;
    int Width;
    int Height;
    char Beta;
    uint8_t InitFn;
    uint8_t PopulateFn;
    char OperateFn;
    eD2ObjectClientFn ClientFn;
    bool Overlay;
    char BlockMissile;
    uint8_t DrawUnder;
    bool OpenWarp;
    uint8_t field_0x1b9;
    uint8_t field_0x1ba;
    uint8_t field_0x1bb;
    int AutoMap;
}; D2_PACKED_END

#endif // D2_DEFINED_D2ObjectsTxt

namespace D2Common::DATATBLS::ObjectTbls {

struct D2ObjectsTxt * __stdcall ObjectsGetLine(int32_t nClassId);
// Returns the D2ObjGroupTxt record at the given index, or NULL if the index is out of range (>= nTxtObjGroupSize).
struct D2ObjGroupTxt * __stdcall GetObjGroupTxtRecord(int32_t nIndex);
struct D2ShrinesTxt * __stdcall ShrinesGetLine(int32_t nShrineId);
int32_t __stdcall GetShrinesSize();
// Builds the field-descriptor table for Objects.txt (158
// columns: name, animation frame counts/deltas, per-mode flags, components, parms, draw/AI function indices,
// etc.) and compiles it into the global sgpTxtObjects bin table via CompileTxt.
// Post-compile per row: zeroes the wide-name buffer, resolves the localized display name from the string
// table into it, and left-shifts the eight FrameCnt fields by 8 (fixed-point scale). Side-effects: writes
// sgpTxtObjects / nTxtObjectsSize. Called once at data-table load.
void __fastcall AllocTxtObjects(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxtObjects();
void __stdcall FreeObjGroupTxt();
void __fastcall AllocTxtObjgroup(struct D2PoolManagerStrc * pMemory);
void __fastcall AllocTxtShrines(struct D2PoolManagerStrc * pMemory);
void __stdcall ShrinesFree();

} // namespace D2Common::DATATBLS::ObjectTbls