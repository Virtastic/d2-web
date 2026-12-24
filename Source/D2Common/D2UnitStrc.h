#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/Unit.h"

// Forward declarations
struct D2AnimDataRecordStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct D2GfxInfoUnkStrc;
struct D2GfxUnknown_0xa8;
struct D2InventoryStrc;
struct D2LightMapStrc;
struct D2MonSeqTxt;
struct D2ParticleStrc;
struct D2PoolManagerStrc;
struct D2SUnitMsgStrc;
struct D2SkillStrc;
struct D2StatListExStrc;
struct D2TimerStrc;
typedef uint32_t eD2UnitType;

#ifndef D2_DEFINED_D2GfxInfoStrc
#define D2_DEFINED_D2GfxInfoStrc
struct D2GfxInfoStrc {
    uint8_t nComponentFlags[40]; // Per-component flags/state, 20 entries x 2 bytes each. Stride-2 byte access via GetGfxInfoComponent(nComponent) = [nComponent*2]
    struct D2GfxInfoUnkStrc * pGfxInfoUnk; // Head of linked list of COF/mode cache entries
    struct D2GfxUnknown_0xa8 * pOverlayList; // Head of overlay linked list (nodes freed via FreeClientMemory in RemoveOverlayFromUnit)
    struct D2ParticleStrc * pParticle; // Particle system attachment
    uint32_t dwCofDataFlags; // COF data flags, initialized to 2 in AllocGfxInfo. Accessed via GFX_GetGfxInfoField34/GFX_SetGfxInfoField34
    int nPalShiftIndex; // Palette shift/gamma index
};

#endif // D2_DEFINED_D2GfxInfoStrc
#ifndef D2_DEFINED_D2HoverTextStrc
#define D2_DEFINED_D2HoverTextStrc
struct D2HoverTextStrc {
    int nStartFrame; // Base frame value computed from message length (len*8+0x7d), used as creation anchor
    int nExpireFrame;
    uint8_t nLanguageCode;
    uint8_t field_0x9;
    uint8_t field_0xa;
    uint8_t field_0xb;
    void * pTextLineList; // Pointer to word-wrapped text line list (44 bytes), freed in FreeHoverText via sFreeTextLineList
    char szMessage[256];
};

#endif // D2_DEFINED_D2HoverTextStrc
#ifndef D2_DEFINED_D2PathUnion
#define D2_DEFINED_D2PathUnion
union D2PathUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2StaticPathStrc * pStaticPath; // Used for ITEM, OBJECT, WARP
    struct D2DynamicPathStrc * pDynamicPath; // Used for PLAYER, MONSTER, MISSILE
};

#endif // D2_DEFINED_D2PathUnion
#ifndef D2_DEFINED_D2ServerCmdStrc
#define D2_DEFINED_D2ServerCmdStrc
struct D2ServerCmdStrc {
    int nBufferArraySize;
    int nUsedBuffersCount;
    uint32_t field2_0x8;
    char * aBuffers;
};

#endif // D2_DEFINED_D2ServerCmdStrc
#ifndef D2_DEFINED_D2SkillListStrc
#define D2_DEFINED_D2SkillListStrc
struct D2SkillListStrc {
    struct D2PoolManagerStrc * pMemory;
    struct D2SkillStrc * pFirstSkill;
    struct D2SkillStrc * pLeftSkill;
    struct D2SkillStrc * pRightSkill;
    struct D2SkillStrc * pCurrentSkill;
    struct D2LightMapStrc * pLight;
};

#endif // D2_DEFINED_D2SkillListStrc
#ifndef D2_DEFINED_D2UnionData0x64
#define D2_DEFINED_D2UnionData0x64
union D2UnionData0x64 {
    D2UnitDataClientSide pClientSide;
    D2UnitDataServerSide pServerSide;
};

#endif // D2_DEFINED_D2UnionData0x64
#ifndef D2_DEFINED_D2UnitDataUnion
#define D2_DEFINED_D2UnitDataUnion
union D2UnitDataUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2UnitDataPlayerStrc * pUnitDataPlayer;
    struct D2UnitDataMonsterStrc * pUnitDataMonster;
    struct D2UnitDataObjectStrc * pUnitDataObject;
    struct D2UnitDataMissileStrc * pUnitDataMissile;
    struct D2UnitDataItemStrc * pUnitDataItem;
};

#endif // D2_DEFINED_D2UnitDataUnion
#ifndef D2_DEFINED_uD2UnitMode
#define D2_DEFINED_uD2UnitMode
union uD2UnitMode {
    eD2PlayerAnimMode ePlayerMode; // match with plrmode..txt
    eD2MonsterAnimMode eMonsterMode; // match with monmode.txt
    eD2ObjectAnimMode eObjectMode; // match with objmode.txt
    eD2ItemAnimMode eItemMode; // holds up information about container
    eCollisionFlags eMissileCollision; // hold up information about missile collision
    uint32_t field_1c;
    uint32_t field_3;
};

#endif // D2_DEFINED_uD2UnitMode
#pragma pack(push, 1)
struct D2UnitStrc {
    eD2UnitType eUnitType; // 0=PLAYER 1=MONSTER 2=OBJECT 3=MISSILE 4=ITEM 5=WARP
    int nClassId; // hcIdx from PlrClass/MonStats/Objects/Missiles/Items/LvlWarps txt
    struct D2PoolManagerStrc * pMemory;
    uint32_t nUnitGUID;
    uD2UnitMode eAnimMode;
    D2UnitDataUnion pUnitData;
    eAct nAct;
    uint8_t unk0x19[3]; // alignment padding
    struct D2DrlgActStrc * pDrlgAct;
    D2SeedStrc sSeed;
    int nInitSeed;
    D2PathUnion pPath;
    struct D2MonSeqTxt * pAnimSeq;
    int nSeqFrameCount;
    int nSeqFrame;
    uint32_t nSeqAnimSpeed;
    uint32_t nSeqMode;
    int nGfxCurrentFrame; // nSeqCurrentFramePrecise - 8-bit fixed point
    int32_t nFrameCount; // frame count in 8-bit fixed point (frames << 8)
    short nAnimSpeed;
    uint8_t nActionFrame;
    uint8_t unk0x4F; // alignment padding
    struct D2AnimDataRecordStrc * pAnimData;
    struct D2GfxInfoStrc * pGfxInfo;
    uint8_t * pGfxDataCopy; // struct D2GfxDataStrc* - copy of pGfxInfo
    struct D2StatListExStrc * pStatsEx;
    struct D2InventoryStrc * pInventory;
    D2UnionData0x64 uSideData; // server/client union 0x64-0x90
    eD2UnitType eOwnerType;
    uint32_t nOwnerGUID;
    eD2UnitType eKillerType;
    uint32_t nKillerGUID;
    struct D2HoverTextStrc * pHoverText;
    struct D2SkillListStrc * pSkillsList;
    uint8_t * pCombat; // D2CombatStrc*
    uint32_t dwLastHitClass;
    uint32_t unk0xB4; // unknown
    uint32_t dwDropItemCode; // 4CC item code set by quest/object systems e.g. ' 2mc' ' bks'
    uint32_t unk0xBC; // unknown[0]
    uint32_t unk0xC0; // unknown[1]
    eD2UnitFlags eUnitFlags; // dwFlags
    eD2UnitFlagsEx eUnitFlagsEx; // dwFlagEx
    uint8_t * pUnused0xCC; // may be quest related
    int nNodeTableIndex; // dwNodeIndex
    uint32_t dwTickCount;
    struct D2ServerCmdStrc * pServerCmd; // dwSrvTickCount(server) / pPacketList(client)
    struct D2TimerStrc * pTimerList; // head of this unit's timer list (D2TimerStrc.pNextTimerOnUnit chain)
    struct D2UnitStrc * pChangeNextUnit; // pUnitNext_0 - change list next
    struct D2UnitStrc * pListNext; // pUnitNext - hash table next
    struct D2UnitStrc * pRoomNext; // pRoomFirstUnit - room unit list next
    struct D2SUnitMsgStrc * pMsgFirst; // SUnitMsgActual
    struct D2SUnitMsgStrc * pMsgLast; // SUnitMsgQueue
};
#pragma pack(pop)
