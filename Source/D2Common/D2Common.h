// Public interface of D2Common: the functions, globals and types the other modules use.

#pragma once

#include <cstdint>
#include <cstddef>
#include "Source/D2Headers/d2_platform.h"
#include "Source/Fog/Fog.h"

// Forward declarations
class ChatIgnoreList;
struct D2AiGeneralStrc;
struct D2AllStatesDataTbl;
struct D2AnimDataBucketStrc;
struct D2AnimDataRecordStrc;
struct D2AnimDataStrc;
struct D2ArenaTxt;
struct D2ArmTypeTxt;
struct D2BeltsTxt;
struct D2BitBufferStrc;
struct D2BodyLocsTxt;
struct D2BooksTableStrc;
struct D2BooksTxt;
struct D2CUnitEventStrc;
struct D2ChangedStatArrayStrc;
struct D2CharStatsTxt;
struct D2ClientStrc;
struct D2ColorsTxt;
struct D2CompCodeTxt;
struct D2CompositTxt;
struct D2CorpseStrc;
struct D2CubeInputStrc;
struct D2CubeMainTxt;
struct D2CubeOutputStrc;
struct D2DataTableTxtStrc;
struct D2DifficultyLevelsTxt;
struct D2DrlgActStrc;
struct D2DrlgActWarpsInfoStrc;
struct D2DrlgAnimTileGridStrc;
struct D2DrlgCoordListStrc;
struct D2DrlgCoordStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgDeleteStrc;
struct D2DrlgEnvironmentStrc;
struct D2DrlgExitPointStrc;
struct D2DrlgFileStrc;
struct D2DrlgGridStrc;
struct D2DrlgLevelDataEntry;
struct D2DrlgLevelDataList;
struct D2DrlgLevelDataPresetArea;
union D2DrlgLevelDataUnion;
struct D2DrlgLevelDataWildernessLevel;
struct D2DrlgLevelLinkNodeStrc;
struct D2DrlgLevelPlacementStrc;
struct D2DrlgLevelStrc;
struct D2DrlgLevelWarpCoordinatesStrc;
struct D2DrlgMapStrc;
union D2DrlgOrthLinkUnion;
struct D2DrlgOrthStrc;
struct D2DrlgOutdoorRoomStrc;
struct D2DrlgPresetRoomStrc;
struct D2DrlgPresetTypeIndexStrc;
struct D2DrlgPresetTypeStrc;
struct D2DrlgRoomCoordsStrc;
union D2DrlgRoomExDataUnion;
struct D2DrlgRoomExRoomTileNodeStrc;
struct D2DrlgRoomTilesStrc;
struct D2DrlgSpawnPointStrc;
struct D2DrlgStrc;
struct D2DrlgSubstGroupStrc;
struct D2DrlgTileDataStrc;
struct D2DrlgTileGridStrc;
struct D2DrlgTileLinkStrc;
struct D2DrlgVertexStrc;
struct D2DrlgWallLayerGridsStrc;
struct D2DynamicPathCoordsStrc;
union D2DynamicPathCoordsUnion;
struct D2DynamicPathStrc;
struct D2ElemTypesTxt;
struct D2EventsTxt;
struct D2ExperienceTxt;
struct D2SCmdPresetTalkMessageStrc;
struct D2SCmdPresetTalkMessageListStrc;
struct D2GambleTableStrc;
struct D2GemsTxt;
struct D2GfxInfoUnkStrc;
struct D2GfxUnknown_0xa8;
struct D2GridScreenCoordinates;
struct D2GroundSubTileStrc;
struct D2HireDescTxt;
struct D2HirelingHireData;
struct D2HirelingTxt;
struct D2HitClassTxt;
struct D2HoverTextStrc;
struct D2InventoryBodyStrc;
struct D2InventoryEntryStrc;
struct D2InventoryGridInfoStrc;
struct D2InventoryScreenCoordinates;
struct D2InventoryStrc;
struct D2InventoryToBeUpdatedStrc;
struct D2ItemInventoryNodeStrc;
struct D2ItemRatioTxt;
struct D2ItemStatCostOpRelationStrc;
struct D2ItemStatCostTxt;
struct D2ItemTypesTxt;
struct D2ItemsTableStrc;
struct D2ItemsTxt;
struct D2LRUCacheNodeStrc;
struct D2LevelDefsColor;
struct D2LevelDefsTxt;
struct D2LevelsTxt;
struct D2LightMapStrc;
struct D2LowQualityItemsTableStrc;
struct D2LowQualityItemsTxt;
struct D2LvlMazeTxt;
struct D2LvlPrestTxt;
struct D2LvlSubTxt;
struct D2LvlWarpTxt;
struct D2MagicAffixTableStrc;
struct D2MagicAffixTxt;
struct D2MagixAffixModStrc;
struct D2MapAIStrc;
struct D2MissCalcTxt;
struct D2MissileDamageDataStrc;
struct D2MissileStreamStrc;
struct D2MissilesTxt;
struct D2MonAiTxt;
struct D2MonEquipTxt;
struct D2MonLvlTxt;
struct D2MonModeTxt;
struct D2MonModeTxtSmall;
struct D2MonPlaceTxt;
struct D2MonPresetTxt;
struct D2MonPresetTxtPlace;
struct D2MonPropTxt;
struct D2MonPropTxtEntry;
struct D2MonSeqMonsterTbls;
struct D2MonSeqTxt;
struct D2MonSoundsTxt;
struct D2MonStats2Txt;
struct D2MonStatsInitStrc;
struct D2MonStatsTxt;
struct D2MonStatsTxtTC;
struct D2MonTypeTxt;
struct D2MonUModTxt;
struct D2NpcTxt;
struct D2ObjGroupTxt;
struct D2ObjTypeTxt;
struct D2ObjectsTxt;
struct D2OverlayTxt;
struct D2ParsedActTreasureClassStrc;
struct D2ParsedChestTreasureClassStrc;
struct D2ParsedDifficultyTreasureClassStrc;
struct D2ParsedTreasureClassStrc;
struct D2ParticleStrc;
struct D2PassiveSkillsPerClassStrc;
struct D2PathPointStrc;
struct D2PetTypeTxt;
struct D2PlayerClassTxt;
struct D2PlrModeTxt;
struct D2PlrTypeModeTxt;
struct D2PoolManagerStrc;
struct D2PresetUnitStrc;
struct D2PropertiesTxt;
struct D2QualityItemsTableStrc;
struct D2QualityItemsTxt;
struct D2RareAffixTableStrc;
struct D2RareAffixTxt;
struct D2RoomCollisionGridStrc;
struct D2RoomCoordListStrc;
struct D2RoomExStrc;
struct D2RoomStrc;
struct D2RuneTableStrc;
struct D2RunesTxt;
struct D2RunesTxtTableStrc;
struct D2SUnitEventStrc;
struct D2SeedStrc;
struct D2SetItemsTxt;
struct D2SetItemsTxtEntry;
struct D2SetsTxt;
struct D2SetsTxtFStrc;
struct D2SetsTxtPStrc;
struct D2ShrinesTxt;
struct D2SkillCalcTxt;
struct D2SkillDescTxt;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsHeaderTxt;
struct D2SkillsPerClassCounter;
struct D2SkillsTxt;
struct D2SoundListNodeStrc;
struct D2SoundsTxtSmall;
struct D2StatInfoStrc;
struct D2StatKeyStrc;
union D2StatKeyUnion;
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2StatStrc;
struct D2StatesDataTbls;
struct D2StatesTxt;
struct D2StaticPathStrc;
struct D2StorePageTxt;
struct D2SuperUniquesTxt;
struct D2TileLibraryEntryStrc;
struct D2TileLibraryHashStrc;
struct D2TimerArgStrc;
struct D2TxtLinkNodeStrc;
struct D2TxtLinkStrc;
struct D2TxtLinkSub0x08Strc;
struct D2UniqueItemsTxt;
struct D2UniqueSetItemsTxtEntry;
struct D2UnitDataClientSide;
struct D2UnitDataItemDetailsStrc;
struct D2UnitDataItemStrc;
struct D2UnitDataMissileStrc;
struct D2UnitDataMonsterStrc;
struct D2UnitDataObjectStrc;
struct D2UnitDataPlayerStrc;
struct D2UnitDataServerSide;
struct D2UnitFindArgStrc;
struct D2UnitFindDataStrc;
struct D2UnitFindsStrc;
struct D2UnitQuestDataListStrc;
struct D2UnitStrc;
struct D2WaypointStrc;
struct D2fpSkillFuncSub;
class IgnoreList;
struct MappingEntryNode;
struct SGAMEDATA;
struct StringEntryNode;

#ifndef D2_DEFINED_FN_ACTCALLBACKFN
#define D2_DEFINED_FN_ACTCALLBACKFN
typedef void (__fastcall *ACTCALLBACKFN)(struct D2RoomStrc * pRoom);
#endif
#ifndef D2_DEFINED_FN_PFN_StatExpireCallback
#define D2_DEFINED_FN_PFN_StatExpireCallback
typedef void (__fastcall *PFN_StatExpireCallback)(struct D2UnitStrc * pUnit, eD2States eState, struct D2StatListExStrc * pStatList);
#endif
#ifndef D2_DEFINED_FN_ROOMCALLBACKFN
#define D2_DEFINED_FN_ROOMCALLBACKFN
typedef BOOL (__stdcall *ROOMCALLBACKFN)(struct D2RoomStrc * pRoom, void * pArgs);
#endif
#ifndef D2_DEFINED_FN_UNITFINDTEST
#define D2_DEFINED_FN_UNITFINDTEST
typedef int (__fastcall *UNITFINDTEST)(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
#endif
#ifndef D2_DEFINED_FN_fAutoMap
#define D2_DEFINED_FN_fAutoMap
typedef void (__stdcall *fAutoMap)(struct D2RoomStrc * pDrlgRoomEx);
#endif
#ifndef D2_DEFINED_FN_fTownAutoMap
#define D2_DEFINED_FN_fTownAutoMap
typedef void (__stdcall *fTownAutoMap)(eD2LevelId eD2LevelId, int FileIndex, int nCenterX, int nCenterY);
#endif
#ifndef D2_DEFINED_FN_fpLevelDataEntry
#define D2_DEFINED_FN_fpLevelDataEntry
typedef BOOL (__fastcall *fpLevelDataEntry)(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
#endif
#ifndef D2_DEFINED_FN_fpMissileSrvDoFuncData
#define D2_DEFINED_FN_fpMissileSrvDoFuncData
typedef int (__fastcall *fpMissileSrvDoFuncData)(struct D2UnitStrc * pUnit, void * pContext);
#endif
#ifndef D2_DEFINED_FN_fpStatListExChangeCb
#define D2_DEFINED_FN_fpStatListExChangeCb
typedef void (__fastcall *fpStatListExChangeCb)(::SGAMEDATA * pGame, struct D2UnitStrc * pUnit, struct D2UnitStrc * pItemOwner, eD2Skills eSkill, int32_t nOldValue, int32_t nNewValue);
#endif
#ifndef D2_DEFINED_FN_fpUnitTest
#define D2_DEFINED_FN_fpUnitTest
typedef int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitStrc *);
#endif
#ifndef D2_DEFINED_FN_pfnItemTransactionCb
#define D2_DEFINED_FN_pfnItemTransactionCb
typedef void (__fastcall *pfnItemTransactionCb)(::SGAMEDATA * pGame, struct D2UnitStrc * pItem, struct D2UnitStrc * pPlayer);
#endif
#ifndef D2_DEFINED_FN_pfnMonsterSpawnClassIdCb
#define D2_DEFINED_FN_pfnMonsterSpawnClassIdCb
typedef int32_t (__fastcall *pfnMonsterSpawnClassIdCb)(struct D2UnitStrc * pUnit);
#endif
#ifndef D2_DEFINED_FN_pfnStatChangedCb
#define D2_DEFINED_FN_pfnStatChangedCb
typedef void (__fastcall *pfnStatChangedCb)(struct D2UnitStrc * pUnit, int nStatId, uint32_t dwValue, struct D2UnitStrc * pOwner);
#endif

#ifndef D2_DEFINED_ChatIgnoreList
#define D2_DEFINED_ChatIgnoreList
// ChatIgnoreList: the chat ignore-list interface. IgnoreList implements it. Its implicit constructor and its
// destructor are Ignorelist.cpp's; the destructor is also what the IgnoreList constructor's and destructor's
// unwind funclets call.
class ChatIgnoreList {
public:
    virtual int32_t AddByPattern(char * szPattern) = 0;
    virtual int32_t RemoveByPattern(char * szPattern) = 0;
    virtual int32_t CheckIgnored(char * szPlayerName) = 0;
    virtual int32_t AddByAccountName(char * szAccountName) = 0;
    virtual int32_t RemoveByAccountName(char * szAccountName) = 0;
    virtual int32_t CheckAccountNameIgnored(char * szAccountName) = 0;
    virtual BOOL AddAccountMapping(char * szRaw, int32_t nRawLen) = 0;
    virtual int32_t GetMappedValue(char * szKey, char * szOut, int32_t nOutSize) = 0;
    virtual int32_t GetPersistentSetting() = 0;
    virtual void SavePersistentSetting(int32_t nPersistent) = 0;
    virtual void ClearAccountMappings() = 0;
    virtual ~ChatIgnoreList();

    // Storm's inline operator delete (SMemFree with the "delete" tag), which the scalar deleting
    // destructors expand. A list is built with placement new on a Storm block (`::new (SMemAlloc(...))`),
    // whose unwind funclet frees through the global placement delete.
    static void operator delete(void * pMem) {
      if (pMem) {
        Storm::Source::SMem::SMemFree(pMem, "delete", -1, 0);
      }
    }
};
#endif // D2_DEFINED_ChatIgnoreList
#ifndef D2_DEFINED_D2Act5SpecialPresetStrc
#define D2_DEFINED_D2Act5SpecialPresetStrc
struct D2Act5SpecialPresetStrc {
    int eLevelId;
    int nPresetArg; // last-but-one argument of SpawnOutdoorLevelPresetEx
    int bFarSide;
    int nLvlPrestVert; // used when the level is not wider than tall
    int nLvlPrestHorz; // used when the level is wider than tall
};
#endif // D2_DEFINED_D2Act5SpecialPresetStrc
#ifndef D2_DEFINED_D2AllStatesDataTbl
#define D2_DEFINED_D2AllStatesDataTbl
struct D2AllStatesDataTbl {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    short nStateId;
};
#endif // D2_DEFINED_D2AllStatesDataTbl
#ifndef D2_DEFINED_D2AnimDataRecordStrc
#define D2_DEFINED_D2AnimDataRecordStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2AnimDataRecordStrc {
    char szAnimDataName[8];
    int nFrames;
    uint32_t nAnimSpeed;
    uint8_t pFrameFlags[144];
}; D2_PACKED_END
#endif // D2_DEFINED_D2AnimDataRecordStrc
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
#ifndef D2_DEFINED_D2AutoMapLvlTbls
#define D2_DEFINED_D2AutoMapLvlTbls
struct D2AutoMapLvlTbls {
    int nLevelType;
    int nOrientation;
    uint8_t nStyle; // 0xff = any style
    uint8_t nStartSequence; // 0xff = any sequence
    uint8_t nEndSequence;
    uint8_t pad0x0B;
    int nCellNo[4];
    int nSize;
};
#endif // D2_DEFINED_D2AutoMapLvlTbls
#ifndef D2_DEFINED_D2BinFieldExcelStrc
#define D2_DEFINED_D2BinFieldExcelStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BinFieldExcelStrc {
    char * pD2Archive;
    char * pDataStart; // Pointer to start of data rows in the TSV buffer (after the header row)
    uint32_t nLinesCount; // Number of data lines (rows), excluding header and Expansion-tagged rows
    int nColumnCount; // Number of tab-separated columns counted in the header row
}; D2_PACKED_END
#endif // D2_DEFINED_D2BinFieldExcelStrc
#ifndef D2_DEFINED_D2BitBufferStrc
#define D2_DEFINED_D2BitBufferStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2BitBufferStrc {
    uint8_t * pBuffer;
    uint32_t nBitsInBuffer;
    uint32_t nCurrentPos;
    uint32_t nBitsAtPos;
    BOOL bEnd;
}; D2_PACKED_END
#endif // D2_DEFINED_D2BitBufferStrc
#ifndef D2_DEFINED_D2BodyLocsTxt
#define D2_DEFINED_D2BodyLocsTxt
struct D2BodyLocsTxt {
    char code[4];
};
#endif // D2_DEFINED_D2BodyLocsTxt
#ifndef D2_DEFINED_D2BooksTableStrc
#define D2_DEFINED_D2BooksTableStrc
struct D2BooksTableStrc {
    int nSize;
    struct D2BooksTxt * pTable;
};
#endif // D2_DEFINED_D2BooksTableStrc
#ifndef D2_DEFINED_D2BooksTxt
#define D2_DEFINED_D2BooksTxt
struct D2BooksTxt {
    uint16_t name; // binfields FIELDTYPE_KEY_WORD
    char spellicon; // binfields FIELDTYPE_CHAR
    uint8_t field_0x3;
    int pSpell; // binfields FIELDTYPE_INT
    int scrollskill; // binfields FIELDTYPE_NAME_INT
    int bookskill; // binfields FIELDTYPE_NAME_INT
    int basecost; // binfields FIELDTYPE_INT
    int costpercharge; // binfields FIELDTYPE_INT
    char scrollspellcode[4]; // binfields FIELDTYPE_RAW4
    char bookspellcode[4]; // binfields FIELDTYPE_RAW4
};
#endif // D2_DEFINED_D2BooksTxt
#ifndef D2_DEFINED_D2ChangedStatArrayStrc
#define D2_DEFINED_D2ChangedStatArrayStrc
struct D2ChangedStatArrayStrc {
    int * pChangedStatIds; // Sorted array of packed stat IDs (statIndex<<16|subIndex)
    short wCount; // Number of changed stat IDs
    short wCapacity; // Allocated capacity (grows by 4)
};
#endif // D2_DEFINED_D2ChangedStatArrayStrc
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
#ifndef D2_DEFINED_D2CompositListStrc
#define D2_DEFINED_D2CompositListStrc
struct D2CompositListStrc {
    char iItemType[4];
    int nWeaponClassIndex;
};
#endif // D2_DEFINED_D2CompositListStrc
#ifndef D2_DEFINED_D2CompositTxt
#define D2_DEFINED_D2CompositTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2CompositTxt {
    char name[32];
    char token[4];
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
}; D2_PACKED_END
#endif // D2_DEFINED_D2CompositTxt
#ifndef D2_DEFINED_D2CorpseStrc
#define D2_DEFINED_D2CorpseStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2CorpseStrc {
    eD2UnitType eUnitType; // corpse unit type; nCorpseCount counts non-player entries
    int nUnitGUID; // corpse unit GUID (RoomCorpseGetGUID)
    uint32_t dwFlags; // third argument of AddCorpse
    struct D2CorpseStrc * pNext; // next corpse
}; D2_PACKED_END
#endif // D2_DEFINED_D2CorpseStrc
#ifndef D2_DEFINED_D2CubeInputStrc
#define D2_DEFINED_D2CubeInputStrc
struct D2CubeInputStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    uint16_t wFlagsAndUpgrade; // Packed word: low byte flags (useitem=1,usetype=2,nos=4,sock=8,eth=0x10,upg=0x80,bas=0x100,exc=0x200,eli=0x400,nru=0x800). Bit 0x40=unique/set. High byte is nUpgradeBase (class ID for upgrade type).
    uint16_t nItemClassId;
    uint16_t nUniqueItemId;
    uint8_t nQuality;
    uint8_t nQuantity;
};
#endif // D2_DEFINED_D2CubeInputStrc
#ifndef D2_DEFINED_D2CubeOutputModStrc
#define D2_DEFINED_D2CubeOutputModStrc
struct D2CubeOutputModStrc {
    int nMod;
    short nModParam;
    short nModMin;
    short nModMax;
    uint8_t nModChance;
    uint8_t pad0x0B;
};
#endif // D2_DEFINED_D2CubeOutputModStrc
#ifndef D2_DEFINED_D2CubeOutputStrc
#define D2_DEFINED_D2CubeOutputStrc
struct D2CubeOutputStrc {
    uint16_t wFlagsAndUpgrade; // Packed word: bits 0-10 are output flags (mod=1,sock=2,eth=4,uns=0x10,rem=0x20,reg=0x40,exc=0x80,eli=0x100,rep=0x200,rch=0x400,set=8). High byte is nUpgradeBase (upgrade tier 0=normal,1=exceptional,2=elite).
    uint16_t nItemClassId;
    uint16_t nUniqueItemId;
    uint8_t nQuality;
    uint8_t nQuantity;
    uint8_t nType;
    uint8_t nLvl;
    uint8_t nPLvl;
    uint8_t nILvl;
    uint16_t wPrefixId[3];
    uint16_t wSuffixId[3];
    D2CubeOutputModStrc aMods[5];
};
#endif // D2_DEFINED_D2CubeOutputStrc
#ifndef D2_DEFINED_D2CubeMainTxt
#define D2_DEFINED_D2CubeMainTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2CubeMainTxt {
    uint8_t nEnabled;
    uint8_t nLadder;
    uint8_t nMinDiff;
    uint8_t nClass;
    uint8_t nOp;
    uint8_t pad0x05[3];
    int nOpParam;
    int nValue;
    uint8_t nNumInputs;
    uint8_t pad0x11;
    uint16_t wVersion;
    D2CubeInputStrc pInputItem[7];
    D2CubeOutputStrc pOutputItem[3];
}; D2_PACKED_END
#endif // D2_DEFINED_D2CubeMainTxt
#ifndef D2_DEFINED_D2ParsedChestTreasureClassStrc
#define D2_DEFINED_D2ParsedChestTreasureClassStrc
struct D2ParsedChestTreasureClassStrc {
    struct D2ParsedTreasureClassStrc * Chest[3];
};
#endif // D2_DEFINED_D2ParsedChestTreasureClassStrc
#ifndef D2_DEFINED_D2ParsedActTreasureClassStrc
#define D2_DEFINED_D2ParsedActTreasureClassStrc
struct D2ParsedActTreasureClassStrc {
    D2ParsedChestTreasureClassStrc Act[5];
};
#endif // D2_DEFINED_D2ParsedActTreasureClassStrc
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
#ifndef D2_DEFINED_D2DrlgActEnvironmentData
#define D2_DEFINED_D2DrlgActEnvironmentData
struct D2DrlgActEnvironmentData {
    int nLenght;
    int nEnvData;
    int nLightColorRGB; // Packed RGB: byte[0]=R, byte[1]=G, byte[2]=B for global ambient light
};
#endif // D2_DEFINED_D2DrlgActEnvironmentData
#ifndef D2_DEFINED_D2DrlgTileDataStrc
#define D2_DEFINED_D2DrlgTileDataStrc
struct D2DrlgTileDataStrc {
    int nScreenX; // Screen X coordinate (from minimap->screen transform)
    int nScreenY; // Screen Y coordinate (from minimap->screen transform + 0x28)
    int nPosX; // Tile X relative to room origin
    int nPosY; // Tile Y relative to room origin
    struct D2RoomCoordListStrc * pRoomCoordList; // Room coord-list entry this wall tile belongs to (from the coord-index grid), NULL when the room has none; used for player-occlusion tests
    int nFlags; // Tile draw flags: 0x400 hidden while alpha is 0, 0x8 hidden after a fade-to-hide, 0x1c000 render-layer mask, 0x20000 drawn this frame (dWallPass)
    struct D2TileLibraryEntryStrc * pTileLibraryEntry; // Pointer to DT1 tile library entry
    int nTileType; // Tile orientation/type (0=floor, 3=left wall, 4=right wall, 0xD=shadow, etc)
    struct D2DrlgTileDataStrc * pNext; // Next tile in linked list (or next in array when no links)
    int nTransitionFlags; // Bit0 = wall currently faded for player occlusion (selects aIntensityTable_Mode1 in dWallPass), bit1 = fade in progress, bit2 = hide when the fade ends (sAddWallTile, dWallPass)
    uint8_t nCurrentAlpha; // Current wall alpha (0xFF opaque, 0 hidden); drawn via DrawTransWallTile when not 0xFF, interpolated nAlphaStart->nAlphaEnd while nTransitionFlags bit1 is set (dWallPass, Wall2DrawWallTilesWithAlpha)
    uint8_t nAlphaStart; // Fade start alpha; sAddWallTile sets 0x80/0xFF when the wall starts fading, the room-tile initialisers 0xFF
    uint8_t nAlphaEnd; // Fade target alpha; copied to nCurrentAlpha when the fade deadline nFadeEndTime passes
    uint8_t nIntensity; // unused
    int nFadeEndTime; // GetTickCount() timestamp when fade animation ends
};
#endif // D2_DEFINED_D2DrlgTileDataStrc
#ifndef D2_DEFINED_D2DrlgActStrc
#define D2_DEFINED_D2DrlgActStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgActStrc {
    eD2LevelId eLevelIdFirst; // First level in the act (used by client)
    struct D2DrlgEnvironmentStrc * pEnvironment; // Day/night environment cycle
    eD2LevelId nLevelId; // Server-side initial level ID
    int dwInitSeed; // Map generation seed
    struct D2RoomStrc * pRoom; // Head of active room linked list
    uint8_t nActNo; // Act number (0-4)
    uint8_t pad15[3]; // Padding/alignment
    D2DrlgTileDataStrc sTileCache; // Cached tile data, initialized via InitCache
    struct D2DrlgStrc * pDrlg; // DRLG act misc controller
    void (__fastcall *pCallback)(struct D2RoomStrc *); // Room allocation callback function
    int bClientSide; // BOOL - TRUE if client-side act
    int bRoomDirty; // BOOL - Set to 1 when a room is allocated (AllocRoom)
    int bDrlgDeleteIsSet; // BOOL - Set when DRLG delete is pending
    struct D2PoolManagerStrc * pMemory; // Server memory pool manager
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgActStrc
#ifndef D2_DEFINED_D2DrlgActWarpsInfoStrc
#define D2_DEFINED_D2DrlgActWarpsInfoStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgActWarpsInfoStrc {
    eD2LevelId nLevelId;
    eD2LevelId nTargetArea[8];
    int nWarpId[8];
    struct D2DrlgActWarpsInfoStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgActWarpsInfoStrc
#ifndef D2_DEFINED_D2DrlgAnimTileGridStrc
#define D2_DEFINED_D2DrlgAnimTileGridStrc
struct D2DrlgAnimTileGridStrc {
    struct D2DrlgTileDataStrc * * ppTileData; // Array of tile data pointers (one per animation frame)
    int nFrames; // Number of animation frames
    int nCurrentFrame; // Current animation frame index
    int nFrameStep; // per-tick frame advance (8.8) added to nCurrentFrame by AnimateTile; AllocAnimatedTiles third argument, 0x50 when zero
    struct D2DrlgAnimTileGridStrc * pNext; // Next animated tile in linked list
};
#endif // D2_DEFINED_D2DrlgAnimTileGridStrc
#ifndef D2_DEFINED_D2DrlgCoordIndexCtxStrc
#define D2_DEFINED_D2DrlgCoordIndexCtxStrc
struct D2DrlgCoordIndexCtxStrc {
    struct D2RoomExStrc * pRoomEx;
    struct D2DrlgGridStrc * pCoordGrid;
    struct D2DrlgGridStrc * pOrientGrid;
    struct D2DrlgGridStrc * nReserved0C; // zeroed, no reader found
    struct D2DrlgGridStrc * pFloorFlagsGrid;
    struct D2DrlgGridStrc * pFloorGrid;
    int32_t nCoordIndex; // in/out counter
    uint32_t dwCoordFlags;
};
#endif // D2_DEFINED_D2DrlgCoordIndexCtxStrc
#ifndef D2_DEFINED_D2DrlgGridStrc
#define D2_DEFINED_D2DrlgGridStrc
struct D2DrlgGridStrc {
    eD2GridCellFlags * pCellsFlags; // Pointer to array of cell flags. NULL if grid not initialized.
    int * pCellsRowOffsets; // Array of row start offsets into pCellsFlags (one per nHeight rows).
    int nWidth; // Number of cells per row (X dimension).
    int nHeight; // Number of rows (Y dimension).
    int bIsSubGrid; // If nonzero, pCellsFlags is shared/embedded in another buffer and not freed by FreeGrid.
};
#endif // D2_DEFINED_D2DrlgGridStrc
#ifndef D2_DEFINED_D2DrlgCoordListStrc
#define D2_DEFINED_D2DrlgCoordListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgCoordListStrc {
    int eFlags; // Bit 0: simple/single coord, Bit 1: has grids allocated
    int nListSize; // Number of D2RoomCoordListStrc entries
    D2DrlgGridStrc sOrientationGrid; // Grid for wall/orientation indices
    D2DrlgGridStrc sCoordIndexGrid; // Grid mapping subtile positions to coord regions
    struct D2RoomCoordListStrc * pCoord; // Array of room coord list entries (size = nListSize)
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgCoordListStrc
#ifndef D2_DEFINED_D2DrlgCoordsStrc
#define D2_DEFINED_D2DrlgCoordsStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgCoordsStrc {
    POINT WorldPosition;
    POINT WorldSize;
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgCoordsStrc
#ifndef D2_DEFINED_D2DrlgCoordStrc
#define D2_DEFINED_D2DrlgCoordStrc
struct D2DrlgCoordStrc {
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};
#endif // D2_DEFINED_D2DrlgCoordStrc
#ifndef D2_DEFINED_D2DrlgDeleteStrc
#define D2_DEFINED_D2DrlgDeleteStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgDeleteStrc {
    eD2UnitType eUnitType;
    int nUnitGUID;
    struct D2DrlgDeleteStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgDeleteStrc
#ifndef D2_DEFINED_D2DrlgEnvironmentStrc
#define D2_DEFINED_D2DrlgEnvironmentStrc
struct D2DrlgEnvironmentStrc {
    int nTimeIndex; // Current cycle index (0-5), wraps at 6
    int nEnvironmentData; // Current period-of-day value from environment data table
    int nTicks; // Current tick count within the cycle phase
    int nGlobalLightIntensity; // Light intensity (0-255), clamped per act
    uint32_t dwInitTick; // GetTickCount() at allocation time
    int nUnused; // Unused field, set to 0 at alloc
    uint8_t nGlobalLightRed; // Red channel of global light color
    uint8_t nGlobalLightGreen; // Green channel of global light color
    uint8_t nGlobalLightBlue; // Blue channel of global light color
    uint8_t nPad1B; // Padding
    float fCos; // Negative cosine of light angle (for intensity calculation)
    float fLast; // Previous light value, always set to 0.0
    float fSin; // Sine of light angle (for intensity calculation)
    int nTimeRate; // Current time rate multiplier from gnTimeRates table
    int nTimeRateIndex; // Index into gnTimeRates[] (0-2), cycles via SetNextTimeRate
    int bEclipse; // BOOL - TRUE during Tainted Sun quest eclipse effect
    int nLastBaseTime; // Last base time (nTicks/nTimeRate), used for change detection in UpdateCycleIndex
};
#endif // D2_DEFINED_D2DrlgEnvironmentStrc
#ifndef D2_DEFINED_D2DrlgExitPointStrc
#define D2_DEFINED_D2DrlgExitPointStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgExitPointStrc {
    int nWorldX; // Exit point world X
    int nWorldY; // Exit point world Y
    uint8_t eType; // Exit type/direction code (e.g. 0..4); written byte-wide, 4=none
    uint8_t _pad9[3]; // padding
    int field_C; // unknown (unused in observed exit functions)
    int field_10; // unknown (unused in observed exit functions)
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgExitPointStrc
#ifndef D2_DEFINED_D2DrlgFileStrc
#define D2_DEFINED_D2DrlgFileStrc
struct D2DrlgFileStrc {
    int nAct; // DS1 act field (version >= 10). Values 1 or 2 enable tag/subst layer.
    void * pDS1File; // Raw loaded DS1 file buffer. Freed with FreeClientMemory.
    int unk0x08; // Unused/zeroed. Never written after memset init.
    int nWidth; // DS1 width in cells (from the DS1 header)
    int nHeight; // DS1 height in cells (from the DS1 header)
    int nWallLayers; // Number of wall layers (1-4, capped at 4)
    int nFloorLayers; // Number of floor layers (1-2, default 1)
    void * pTileTypeLayer[4]; // Wall orientation/direction data pointers per wall layer
    void * pWallLayer[4]; // Wall cell/flags data pointers per wall layer
    void * pFloorLayer[2]; // Floor cell data pointers per floor layer
    void * pShadowLayer; // Shadow layer data pointer
    void * pSubstGroupTags; // Substitution group tag layer data. Present when nAct is 1 or 2.
    int nSubstGroups; // Number of substitution groups (version >= 12)
    struct D2DrlgSubstGroupStrc * pSubstGroups; // Array of substitution groups. Separately allocated, freed with FreeServerMemory.
    struct D2PresetUnitStrc * pPresetUnit; // Linked list head of preset units (objects, monsters, items parsed from DS1)
    int unk0x58; // Unknown. Zeroed on init, no known writes.
};
#endif // D2_DEFINED_D2DrlgFileStrc
#ifndef D2_DEFINED_D2DrlgLevelDataEntry
#define D2_DEFINED_D2DrlgLevelDataEntry
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgLevelDataEntry {
    BOOL (__fastcall *nfpLevelDataEntry)(struct D2DrlgLevelPlacementStrc *);
    eD2LevelId neD2LevelId;
    int nNodeLevelEntryIdPrev;
    int nNodeLevelEntryIdNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgLevelDataEntry
#ifndef D2_DEFINED_D2DrlgLevelDataList
#define D2_DEFINED_D2DrlgLevelDataList
struct D2DrlgLevelDataList {
    D2DrlgLevelDataEntry aEntry[15];
};
#endif // D2_DEFINED_D2DrlgLevelDataList
#ifndef D2_DEFINED_D2DrlgLevelDataPresetArea
#define D2_DEFINED_D2DrlgLevelDataPresetArea
struct D2DrlgLevelDataPresetArea {
    struct D2DrlgMapStrc * pDrlgMap; // Pointer to the main DrlgMap for this preset level. Set in InitializeRoomEx via AllocDrlgMap. Cleared to NULL on free.
    int nPickedFile; // Index of the randomly picked map file variant (0-based). Set from RandomRandomNumberSelector over LvlPrest.Files count. -1 if only one file variant.
};
#endif // D2_DEFINED_D2DrlgLevelDataPresetArea
#ifndef D2_DEFINED_D2DrlgLevelDataUnion
#define D2_DEFINED_D2DrlgLevelDataUnion
union D2DrlgLevelDataUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2LvlMazeTxt * pTxtLvlMaze; // when DRLG Type is DRLGTYPE_RandomMaze
    struct D2DrlgLevelDataPresetArea * pDrlgLevelPresetData; // when DRLG Type is DRLGTYPE_PresetArea
    struct D2DrlgLevelDataWildernessLevel * pDrlgLevelOutdoorsData; // when DRLG Type is DRLGTYPE_WildernessLevel
};
#endif // D2_DEFINED_D2DrlgLevelDataUnion
#ifndef D2_DEFINED_D2DrlgLevelDataWildernessLevel
#define D2_DEFINED_D2DrlgLevelDataWildernessLevel
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgLevelDataWildernessLevel {
    uint32_t dwFlags; // Flags: 0x04=right border, 0x08=left border, 0x10=mid split, 0x20=has corner fill, 0x40=has preset placed, 0x80=top-left town, 0x100=top-right town, 0x200=left town, 0x400=bottom-left town
    D2DrlgGridStrc sGridPreset; // Grid for preset level IDs / orientation
    D2DrlgGridStrc sGridLink; // Grid for vis/link flags between adjacent levels
    D2DrlgGridStrc sGridOutdoor; // Grid for outdoor placement flags (borders, presets, waypoints, shrines)
    D2DrlgGridStrc sGridMisc; // Grid for miscellaneous outdoor flags
    eD2GridCellFlags * pGridCoordsCellFlags; // Coords grid cell flags array (initialized to NULL)
    int * pGridCoordsRowOffsets; // Coords grid row offsets array (initialized to NULL)
    int nGridCoordsWidth; // Coords grid width = WorldSize.x / 8
    int nGridCoordsHeight; // Coords grid height = WorldSize.y / 8
    struct D2DrlgVertexStrc * pVertices; // Main vertex circular linked list defining level boundary
    struct D2DrlgVertexStrc * pAdjacentVertices[6]; // Per-exit adjacent-level vertex lists / path heads, indexed by exit index (0..5)
    D2DrlgExitPointStrc aExitPoints1[6]; // Per-exit point array (6 exits). Built by BuildExitPointArray; source side in FindPathBetweenExits
    D2DrlgExitPointStrc aExitPoints2[6]; // Per-exit point array (6 exits). START coords in FindPathBetweenExits
    D2DrlgExitPointStrc aExitPoints3[6]; // Per-exit point array (6 exits). TARGET coords in FindPathBetweenExits
    D2DrlgExitPointStrc aExitPoints4[6]; // Per-exit point array (6 exits). Computed target positions by CalcExitTargetPositions
    int nExitCount; // Number of exit points (0..6); zeroed then incremented as exits are built
    struct D2DrlgOrthStrc * pOrthData; // Linked list of orthogonal room connection data, freed by FreeRoomData
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgLevelDataWildernessLevel
#ifndef D2_DEFINED_D2DrlgLevelLinkNodeStrc
#define D2_DEFINED_D2DrlgLevelLinkNodeStrc
struct D2DrlgLevelLinkNodeStrc {
    int nLevelPrestId; // LvlPrest.txt id the files belong to
    int nFileCount; // Files the preset has
    int nFileIndex; // File used last; the next use takes the one after it
    struct D2DrlgLevelLinkNodeStrc * pNext; // Next node in linked list (confirmed from free loop)
};
#endif // D2_DEFINED_D2DrlgLevelLinkNodeStrc
#ifndef D2_DEFINED_D2SeedStrc
#define D2_DEFINED_D2SeedStrc
struct D2SeedStrc {
    D2SeedStrc() = default;
    D2SeedStrc(uint64_t v) { *reinterpret_cast<uint64_t*>(this) = v; }
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }
    D2SeedStrc(uint32_t nLow, uint32_t nHigh) : nSeedLow(nLow), nSeedHigh(nHigh) {}

    uint32_t nSeedLow;
    uint32_t nSeedHigh;
};
#endif // D2_DEFINED_D2SeedStrc
#ifndef D2_DEFINED_D2DrlgLevelPlacementStrc
#define D2_DEFINED_D2DrlgLevelPlacementStrc
#pragma pack(push, 1)
struct D2DrlgLevelPlacementStrc {
    D2SeedStrc sSeed;
    D2DrlgCoordsStrc aCoordsAndSize[15];
    struct D2DrlgLevelDataList * pLevelData;
    int aCurrentDir[15];
    int aInitialDir[15];
    int aStepCounter[15];
    int aFlipState[15];
    int nCurrentNode;
    eD2LevelId neD2LevelId;
};
#pragma pack(pop)
#endif // D2_DEFINED_D2DrlgLevelPlacementStrc
#ifndef D2_DEFINED_D2DrlgLevelWarpCoordinatesStrc
#define D2_DEFINED_D2DrlgLevelWarpCoordinatesStrc
struct D2DrlgLevelWarpCoordinatesStrc {
    int32_t anX[9];
    int32_t anY[9];
    int32_t nEntriesCount;
};
#endif // D2_DEFINED_D2DrlgLevelWarpCoordinatesStrc
#ifndef D2_DEFINED_D2DrlgSpawnPointStrc
#define D2_DEFINED_D2DrlgSpawnPointStrc
struct D2DrlgSpawnPointStrc {
    int nX;
    int nY;
    int nSpawnType;
};
#endif // D2_DEFINED_D2DrlgSpawnPointStrc
#ifndef D2_DEFINED_D2DrlgLevelStrc
#define D2_DEFINED_D2DrlgLevelStrc
#pragma pack(push, 1)
struct D2DrlgLevelStrc {
    int eDrlgType;
    uint32_t dwFlags;
    int nRoomExCount;
    uint32_t nActiveCount;
    struct D2RoomExStrc * pRoomExFirst;
    D2DrlgLevelDataUnion pDrlgLevelData; // Union: struct D2LvlMazeTxt* (maze), struct D2DrlgLevelDataPresetArea* (preset), struct D2DrlgLevelDataWildernessLevel* (wilderness)
    uint32_t nUnknown_018;
    D2DrlgCoordsStrc sCoordinatesAndSize;
    D2DrlgSpawnPointStrc aSpawnPoints[32]; // D2DrlgSpawnPointStrc[32] - 32 spawn points, 12 bytes each = 384 total
    struct D2DrlgLevelStrc * pLevelNext;
    struct D2DrlgMapStrc * pDrlgMapFirst; // Head of linked list of DrlgMap entries for this level
    struct D2DrlgStrc * pDrlg;
    uint32_t nSpecialPresetCellCount;
    void * pAutomapEx;
    int nLevelType;
    D2SeedStrc sSeed;
    struct D2DrlgLevelLinkNodeStrc * pLevelLinkNodeFirst; // Head of linked list of level link nodes. Freed in sFreeLevelSubStructs (Drlg.cpp line 0xC5). Node has pNext.
    int eD2LevelId;
    int dwInactiveFrames;
    int nSpawnPointCount;
    int nLastRoomExCoordsIndex;
    D2DrlgLevelWarpCoordinatesStrc sWarpCoordinates; // Warp coordinate data: 9 X coords, 9 Y coords, and entry count. Accessed via GetWarpCoordinatesFromRoomEx returning pLevel
    int * pRoomExStateFlags;
};
#pragma pack(pop)
#endif // D2_DEFINED_D2DrlgLevelStrc
#ifndef D2_DEFINED_D2DrlgMapStrc
#define D2_DEFINED_D2DrlgMapStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgMapStrc {
    int nNumber; // LvlPrest ID
    int nRandomMapFileSelector; // Randomly selected file index from pTxtLevelPrest->Files
    struct D2LvlPrestTxt * pTxtLevelPrest;
    struct D2DrlgFileStrc * pDrlgFile; // Loaded DS1 file data
    int nRealOffsetX; // World X position
    int nRealOffsetY; // World Y position
    int nSizeX; // Width in tiles
    int nSizeY; // Height in tiles
    struct D2DrlgVertexStrc * pVertices; // Vertices linked list. Non-null also acts as bHasInfo for pMapGrid.
    D2DrlgGridStrc pMapGrid; // Embedded grid structure (20 bytes)
    struct D2PresetUnitStrc * pPresetUnit; // Linked list of preset units from DrlgFile
    int bInited; // BOOL - Set to 1 during AllocDrlgMap
    int nPops; // Number of pop locations
    int * pPopsIndex; // Array of pop tile indices [nPops]
    int * pPopsSubIndex; // Array of pop sub-indices [nPops]
    int * pPopsOrientation; // Array of pop orientations [nPops]
    struct D2DrlgCoordStrc * pPosLocation; // Array of pop location coordinates [nPops]
    struct D2DrlgMapStrc * pNext; // Next DrlgMap in linked list (pLevel->pDrlgMapFirst)
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgMapStrc
#ifndef D2_DEFINED_D2DrlgOrthLinkUnion
#define D2_DEFINED_D2DrlgOrthLinkUnion
union D2DrlgOrthLinkUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2RoomExStrc * pRoomEx; // nType==1: linked room
    struct D2DrlgLevelStrc * pLevel; // nType==0: linked level
};
#endif // D2_DEFINED_D2DrlgOrthLinkUnion
#ifndef D2_DEFINED_D2DrlgOrthStrc
#define D2_DEFINED_D2DrlgOrthStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgOrthStrc {
    D2DrlgOrthLinkUnion pLink; // Linked level (nType==0) or room (nType==1)
    eDrlgDirection neDrlgDirection;
    int bIsDrlgTypePresetArea; // BOOL: whether linked level/room is a preset area
    int nType; // 0=level link (pRoomEx is struct D2DrlgLevelStrc*), 1=room link (pRoomEx is struct D2RoomExStrc*)
    struct D2DrlgCoordsStrc * psCoordinatesAndSize; // Points to sCoordinatesAndSize of linked level or sCoords of linked room
    struct D2DrlgOrthStrc * pNext; // Next node in linked list
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgOrthStrc
#ifndef D2_DEFINED_D2DrlgOutdoorRoomStrc
#define D2_DEFINED_D2DrlgOutdoorRoomStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgOutdoorRoomStrc {
    D2DrlgGridStrc pOrientationGrid; // Orientation/shadow grid for outdoor tiles
    D2DrlgGridStrc pWallGrid; // Wall grid for outdoor tiles
    D2DrlgGridStrc pFloorGrid; // Floor grid for outdoor tiles
    D2DrlgGridStrc pCellGrid; // Cell/shadow grid for outdoor tiles
    uint8_t * pVertex; // struct D2DrlgVertexStrc* - vertex linked list for path/border
    int dwFlags; // Outdoor room flags (bit 0x80 = border)
    int dwFlagsEx; // Extended outdoor room flags
    int field_5C; // Unknown
    int field_60; // Unknown
    int nSubType; // SubType from LevelDefs.txt
    int nSubTheme; // SubTheme from LevelDefs.txt
    int nSubThemePicked; // Random subtheme variant picked (0-31)
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgOutdoorRoomStrc
#ifndef D2_DEFINED_D2DrlgPresetRoomStrc
#define D2_DEFINED_D2DrlgPresetRoomStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgPresetRoomStrc {
    int nLevelPrest;
    int nPickedFile;
    struct D2DrlgMapStrc * pMap;
    uint32_t nFlags;
    D2DrlgGridStrc pWallGrid[4];
    D2DrlgGridStrc pOrientationGrid[4];
    D2DrlgGridStrc pFloorGrid[2];
    D2DrlgGridStrc pCellGrid;
    struct D2DrlgGridStrc * pMazeGrid;
    POINT * pNavigationPoints; // world points of the room's tomb/grave tiles (Burial Grounds etc.); the duplicate type D2DrlgRoomExDataPreset names this slot sWorldPointsBurialGrounds
    int nNavigationPointsCount; // count for pNavigationPoints (nWorldPointsBurialGroundsSize in D2DrlgRoomExDataPreset)
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgPresetRoomStrc
#ifndef D2_DEFINED_D2DrlgPresetTypeIndexStrc
#define D2_DEFINED_D2DrlgPresetTypeIndexStrc
struct D2DrlgPresetTypeIndexStrc {
    int nLevelId;
    int nFirstIndex;
    int nLastIndex;
};
#endif // D2_DEFINED_D2DrlgPresetTypeIndexStrc
#ifndef D2_DEFINED_D2DrlgPresetTypeStrc
#define D2_DEFINED_D2DrlgPresetTypeStrc
struct D2DrlgPresetTypeStrc {
    int nOrientation;
    int nType;
    int nSubIndex;
    int nUnitId;
    int eUnitType;
    int nOffsetX; // added to the room-to-world X before bounds check
    int nOffsetY; // added to the room-to-world Y before bounds check
};
#endif // D2_DEFINED_D2DrlgPresetTypeStrc
#ifndef D2_DEFINED_D2DrlgPresetTypeTablesStrc
#define D2_DEFINED_D2DrlgPresetTypeTablesStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgPresetTypeTablesStrc {
    D2DrlgPresetTypeIndexStrc aIndex[37];
    int nAlignPad;
    D2DrlgPresetTypeStrc aTypes[34];
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgPresetTypeTablesStrc
#ifndef D2_DEFINED_D2DrlgReplaceRoomStrc
#define D2_DEFINED_D2DrlgReplaceRoomStrc
struct D2DrlgReplaceRoomStrc {
    int nSourceLevelPrestId;
    int nDestLevelPrestId;
    int nDestPickedFile;
    int nDirection;
};
#endif // D2_DEFINED_D2DrlgReplaceRoomStrc
#ifndef D2_DEFINED_D2DrlgRoomCoordsStrc
#define D2_DEFINED_D2DrlgRoomCoordsStrc
struct D2DrlgRoomCoordsStrc {
    int dwXStart;
    int dwYStart;
    int dwXSize;
    int dwYSize;
    RECT sTileRect;
};
#endif // D2_DEFINED_D2DrlgRoomCoordsStrc
#ifndef D2_DEFINED_D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds
#define D2_DEFINED_D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds
struct D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds {
    POINT PointsList[6]; // A list of points where BloodRaven is moving to
};
#endif // D2_DEFINED_D2DrlgRoomExDataPresetWorldCoordinatesBurialGrounds
#ifndef D2_DEFINED_D2DrlgRoomExDataUnion
#define D2_DEFINED_D2DrlgRoomExDataUnion
union D2DrlgRoomExDataUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2DrlgOutdoorRoomStrc * pRoomExDataOutdoorRoom; // nPresetType == 1: outdoor room (AllocOutdoorRoomData)
    struct D2DrlgPresetRoomStrc * pRoomExDataPreset; // nPresetType == 2: maze and preset rooms
};
#endif // D2_DEFINED_D2DrlgRoomExDataUnion
#ifndef D2_DEFINED_D2DrlgRoomExRoomTileNodeStrc
#define D2_DEFINED_D2DrlgRoomExRoomTileNodeStrc
struct D2DrlgRoomExRoomTileNodeStrc {
    struct D2RoomExStrc * pRoomEx; // room on the other side of the warp; sAllocRoomTile stores the linked room, GetWarpDestinationRoom follows it
    struct D2DrlgRoomExRoomTileNodeStrc * pRoomTileNext;
    BOOL bEnabled; // AllocRoomTile sets 1; GetShadows returns no warp record while 0
    struct D2DrlgTileDataStrc * pTileListSetOnSelect; // tile list (linked via D2DrlgTileDataStrc.pNext) whose nFlags bit 8 UpdateWarpRoomExSelect sets
    struct D2LvlWarpTxt * pLvlWarpTxt; // struct D2LvlWarpTxt* for the currently-selected warp tile
    struct D2DrlgTileDataStrc * pTileListClearedOnSelect; // tile list whose nFlags bit 8 UpdateWarpRoomExSelect clears
};
#endif // D2_DEFINED_D2DrlgRoomExRoomTileNodeStrc
#ifndef D2_DEFINED_D2DrlgRoomTilesStrc
#define D2_DEFINED_D2DrlgRoomTilesStrc
struct D2DrlgRoomTilesStrc {
    struct D2DrlgTileDataStrc * pWallTiles; // Wall tile data array (each element 0x30 bytes)
    int nWallTilesCount; // Number of wall tiles allocated
    struct D2DrlgTileDataStrc * pFloorTiles; // Floor tile data array (each element 0x30 bytes)
    int nFloorTilesCount; // Number of floor tiles allocated
    struct D2DrlgTileDataStrc * pRoofTiles; // Roof/shadow tile data array (each element 0x30 bytes)
    int nRoofTilesCount; // Number of roof tiles allocated
};
#endif // D2_DEFINED_D2DrlgRoomTilesStrc
#ifndef D2_DEFINED_D2RoomExStrc
#define D2_DEFINED_D2RoomExStrc
#pragma pack(push, 1)
struct D2RoomExStrc {
    struct D2DrlgOrthStrc * pOrth; // struct D2DrlgOrthStrc* - linked list of orthogonal room connections
    int nSeed; // Initial seed value
    struct D2RoomExStrc * * ppDrlgRoomsExNear; // struct D2RoomExStrc** - array of near room pointers
    uint16_t awRoomsInList[4]; // Max near rooms array capacity
    D2SeedStrc sSeed; // Room seed (nSeedLow + nSeedHigh)
    struct D2RoomExStrc * pStatusNext; // Forward link in activation priority doubly-linked list
    D2DrlgRoomExDataUnion pRoomExData; // struct D2DrlgOutdoorRoomStrc* for outdoor rooms (nPresetType==1), struct D2DrlgPresetRoomStrc* for maze and preset rooms (nPresetType==2)
    struct D2RoomExStrc * pRoomExNext; // Next room in level list
    int eRoomExFlags; // D2DrlgRoomFlags bitmask
    int nDrlgRoomsExNearCount; // Number of near rooms
    struct D2RoomStrc * pRoom; // Active room (struct D2RoomStrc*), NULL when not tiled
    D2DrlgCoordsStrc sCoords; // Room coordinates: WorldPosition.x/y, WorldSize.x/y
    uint8_t fRoomStatus; // Room activation status/priority (0-4)
    uint8_t field_0x45;
    uint8_t field_0x46;
    uint8_t field_0x47;
    int nPresetType; // 1=outdoor room, 2=preset/maze room
    struct D2DrlgRoomExRoomTileNodeStrc * pRoomTileNodes; // warp tile nodes (D2DrlgRoomExRoomTileNodeStrc, 0x18 each), linked via pRoomTileNext; sAllocRoomTile pushes, FreeDrlgRoomTile frees
    int nDT1Mask; // Bitmask of DT1 tile files to load
    struct D2DrlgTileGridStrc * pRoomTiles; // Room tile data - holds walls/floors/shadows tile arrays
    struct D2DrlgLevelStrc * pLevel; // Parent level
    struct D2PresetUnitStrc * pPresetUnit; // Linked list head of preset units (monsters/objects/items)
    int dwOtherFlags; // Secondary flags field
    struct D2DrlgCoordListStrc * pDrlgCoordList; // Logical room info / coord regions
    void * apTiles[32]; // struct D2TileLibraryHashStrc*[32] - tile cache slots
    struct D2RoomExStrc * pStatusPrev; // Backward link in activation priority doubly-linked list
};
#pragma pack(pop)
#endif // D2_DEFINED_D2RoomExStrc
#ifndef D2_DEFINED_D2DrlgStrc
#define D2_DEFINED_D2DrlgStrc
#pragma pack(push, 1)
struct D2DrlgStrc {
    D2SeedStrc nSeed;
    int nRoomDataGeneration;
    struct D2TileLibraryHashStrc * apTileProjects[32];
    uint32_t dwFlags;
    struct D2DrlgActWarpsInfoStrc * pWarpsInfo;
    int nStaffTombLevel; // Act II: Horadric staff tomb level id (LEVEL_TALRASHASTOMB1 + staffOffset 0..6).
    uint8_t nRoomInitBatchCount;
    uint8_t _pad099[3];
    struct SGAMEDATA * pGame;
    D2RoomExStrc aSubA0[4]; // 4 RoomEx activation priority-queue sentinels (priority 0-3); intrusive circular doubly-linked list heads. Each is a D2RoomExStrc punned as a list sentinel (only pStatusNext/pStatusPrev/fRoomStatus used).
    uint8_t nDifficulty;
    uint8_t _pad451[3];
    void (__stdcall *pfAutoMap)(struct D2RoomStrc *);
    uint32_t dwGameLowSeed; // Unrolled act init seed (dwInitSeed param).
    uint8_t nActivationCountdown;
    uint8_t _pad45D[3];
    struct D2RoomExStrc * pActivationIterator; // struct D2RoomExStrc* - iterator for room activation loop
    struct D2PoolManagerStrc * pDS1MemPool;
    int nRoomDataFreeGeneration;
    struct D2DrlgActStrc * pAct;
    uint32_t dwStartSeed; // Rolled drlg seed (SEED_RollRandomNumber of nSeed); used to seed each level.
    int bJungleInterlink; // Act III: jungle interlink flag = seed LSB.
    struct D2PoolManagerStrc * pMemoryPool;
    struct D2DrlgLevelStrc * pLevel;
    uint8_t nActNo;
    uint8_t _pad481[3];
    int nBossTombLevel; // Act II: Duriel/boss tomb level id (LEVEL_TALRASHASTOMB1 + bossOffset 0..6, != staff).
    void (__stdcall *pfTownAutoMap)(eD2LevelId, int, int, int);
};
#pragma pack(pop)
#endif // D2_DEFINED_D2DrlgStrc
#ifndef D2_DEFINED_D2DrlgSubstGroupStrc
#define D2_DEFINED_D2DrlgSubstGroupStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgSubstGroupStrc {
    D2DrlgCoordStrc tBox; // Bounding box of the substitution group (nPosX, nPosY, nWidth, nHeight)
    int nProbability; // Substitution probability/chance (DS1 version >= 13)
    int nVariantCount; // Unknown substitution group field
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgSubstGroupStrc
#ifndef D2_DEFINED_D2DrlgTileGridStrc
#define D2_DEFINED_D2DrlgTileGridStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2DrlgTileGridStrc {
    struct D2DrlgTileLinkStrc * pMapLinks; // Linked list of tile links (wall/floor classification). In warp nodes: struct D2RoomExStrc* target room
    struct D2DrlgAnimTileGridStrc * pAnimTiles; // Linked list of animated tile grids. In warp nodes: pNext for linked list
    int nWalls; // Current wall tile write index (used during tile creation)
    int nFloors; // Current floor tile write index (used during tile creation)
    int nShadows; // Current shadow/roof tile write index (used during tile creation). In warp nodes: warp destination ID
    D2DrlgRoomTilesStrc sRoomTiles; // Wall tile data array (0x30 bytes per element)
}; D2_PACKED_END
#endif // D2_DEFINED_D2DrlgTileGridStrc
#ifndef D2_DEFINED_D2DrlgTileLinkStrc
#define D2_DEFINED_D2DrlgTileLinkStrc
struct D2DrlgTileLinkStrc {
    bool bFloor; // 0 = wall type, non-zero = floor type
    uint8_t field_0x1;
    uint8_t field_0x2;
    uint8_t field_0x3;
    struct D2DrlgTileDataStrc * pTileData; // Head of tile data linked list
    struct D2DrlgTileLinkStrc * pNext; // Next tile link in list
};
#endif // D2_DEFINED_D2DrlgTileLinkStrc
#ifndef D2_DEFINED_D2DrlgVertexStrc
#define D2_DEFINED_D2DrlgVertexStrc
struct D2DrlgVertexStrc {
    int nPosX;
    int nPosY;
    uint8_t nDirection;
    uint32_t dwFlags;
    struct D2DrlgVertexStrc * pNext;
};
#endif // D2_DEFINED_D2DrlgVertexStrc
#ifndef D2_DEFINED_D2DrlgWallLayerGridsStrc
#define D2_DEFINED_D2DrlgWallLayerGridsStrc
struct D2DrlgWallLayerGridsStrc {
    struct D2RoomExStrc * pRoomEx; // Target room being processed
    struct D2DrlgGridStrc * apTileTypeGrids[4]; // Per-wall-layer tile type grids (pDrlgGrid[0..3]); iterated in parallel with apWallGrids up to nWallLayerCount
    struct D2DrlgGridStrc * apWallGrids[4]; // Per-wall-layer wall flag grids; array of 4, only first nWallLayerCount slots used
    struct D2DrlgGridStrc * pFloorGrid; // Floor flags grid for the room
    int nUnk_0x28; // Set to 0 during init
    int nWallLayerCount; // Number of wall layers from DS1 file; bounds apWallGrids/apTileTypeGrids iteration loops
    int nSubTypeLookupId; // LvlDefs txt sub-type entry index (SubWaypoint or SubShrine) for this room
    int nSubTypeIndex; // Current iteration index within the sub-type set (0-based)
    int nSubTypeCount; // Number of sub-type entries to process (from room eRoomExFlags bits)
};
#endif // D2_DEFINED_D2DrlgWallLayerGridsStrc
#ifndef D2_DEFINED_D2DynamicPathCoordsStrc
#define D2_DEFINED_D2DynamicPathCoordsStrc
struct D2DynamicPathCoordsStrc {
    operator uint64_t() const { return *reinterpret_cast<const uint64_t*>(this); }

    short nOffsetX;
    uint16_t nPosX;
    short nOffsetY;
    uint16_t nPosY;
};
#endif // D2_DEFINED_D2DynamicPathCoordsStrc
#ifndef D2_DEFINED_D2DynamicPathCoordsUnion
#define D2_DEFINED_D2DynamicPathCoordsUnion
union D2DynamicPathCoordsUnion {
    D2DynamicPathCoordsStrc tSubtile;
    POINT tFixed;
};
#endif // D2_DEFINED_D2DynamicPathCoordsUnion
#ifndef D2_DEFINED_D2PathPointStrc
#define D2_DEFINED_D2PathPointStrc
struct D2PathPointStrc {
    D2PathPointStrc() = default;
    D2PathPointStrc(uint32_t v) { *reinterpret_cast<uint32_t*>(this) = v; }
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }
    D2PathPointStrc(uint16_t nPosX, uint16_t nPosY) : nX(nPosX), nY(nPosY) {}

    uint16_t nX;
    uint16_t nY;
};
#endif // D2_DEFINED_D2PathPointStrc
#ifndef D2_DEFINED_D2DynamicPathStrc
#define D2_DEFINED_D2DynamicPathStrc
#pragma pack(push, 1)
struct D2DynamicPathStrc {
    D2DynamicPathCoordsUnion Coords; // Fixed-point world pos (hi=tile, lo=subtile)
    POINT ScreenPos; // Screen X/Y derived from world coords
    D2PathPointStrc tTargetCoord; // Target subtile X/Y; read and copied as one dword
    D2PathPointStrc tPrevTargetCoord; // Previous target X/Y; copied as one dword
    D2PathPointStrc tSavedTargetCoord; // Saved/final target X/Y; copied as one dword
    struct D2RoomStrc * pRoom; // Current room the unit occupies
    struct D2RoomStrc * pRoomNext; // Previous/next room during transitions
    int nPathPointIndex; // Current index in PathPoints array
    int dwPathPoints; // Number of path points (max 77)
    struct D2DynamicPathStrc * pServerPath; // Server-authoritative path copy synced by SyncPathFromServer
    struct D2UnitStrc * pOwner; // Unit that owns this path
    int nFlags; // eD2DynamicPathFlags bitmask
    int nSavedPathPoints; // Saved path point count, cleared during recalc
    int ePathType; // eD2PathTypes - current path type
    int dwPrevPathType; // eD2PathTypes - previous path type
    int nUnitSize; // Unit collision size (from GetUnitSizeX)
    eD2CollisionShapeType nCollisionPattern; // Unit interaction width
    int nCollisionFlag; // Collision flag for this unit type (0x80=player, 0x100=monster)
    int nMoveTestCollisionMask; // Collision check pattern / AI flags
    short eCollisionFlag; // Result collision flags from movement
    short _pad56; // Alignment padding
    struct D2UnitStrc * pTargetUnit; // Unit being targeted
    int eTargetType; // eD2UnitType of target
    int nTargetGUID; // GUID of target unit
    uint8_t nDirection; // Current facing direction 0-63
    uint8_t nNewDirection; // New direction being turned toward
    uint8_t nDiffDirection; // Direction diff for smooth turning
    uint8_t nMissileSubOffset; // Secondary missile offset param (unused)
    uint8_t nMissileOffset; // Missile angular offset (used in ApplyMissileOffset)
    uint8_t _pad69; // Unused padding
    int nDirectionVectorX; // Direction unit vector X (fixed-point)
    int nDirectionVectorY; // Direction unit vector Y (fixed-point)
    int nVelocityX; // Velocity X component (velocity * dirVecX >> 8)
    int nVelocityY; // Velocity Y component (velocity * dirVecY >> 8)
    short _pad7A; // Alignment padding
    int dwVelocity; // Current movement speed (fixed-point, default 0x800)
    int nCurrentVelocity; // Saved velocity before acceleration
    int nMaxVelocity; // Max velocity for acceleration
    int nAcceleration; // Acceleration per tick
    int nAccelerationCounter; // Ticks since last accel step (triggers at >4)
    uint8_t nDist; // Dist value (settable)
    uint8_t nDistMax;
    uint8_t nIdaStarVariable;
    uint8_t nStepNum; // Step number counter
    uint8_t nDistance; // Distance traveled (0-255)
    uint8_t _pad95; // Alignment padding
    uint8_t _pad96; // Alignment padding
    uint8_t _pad97; // Alignment padding
    int nDirOffset; // Direction offset per path type (set by SetPathType)
    D2PathPointStrc PathPoints[78]; // Path waypoints array (78 entries, index 0=current pos, 1-77=waypoints)
    int nSaveCoordsSize; // Number of saved collision coords / init coords size
    D2PathPointStrc SaveCoords[10]; // Saved collision test coords / init coords
};
#pragma pack(pop)
#endif // D2_DEFINED_D2DynamicPathStrc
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
#ifndef D2_DEFINED_D2fpSkillFuncArg
#define D2_DEFINED_D2fpSkillFuncArg
struct D2fpSkillFuncArg {
    struct D2UnitStrc * pUnit;
    int32_t nSize;
    struct D2fpSkillFuncSub * pSub;
};
#endif // D2_DEFINED_D2fpSkillFuncArg
#ifndef D2_DEFINED_D2fpSkillFuncSub
#define D2_DEFINED_D2fpSkillFuncSub
D2_PACKED_BEGIN struct __attribute__((packed)) D2fpSkillFuncSub {
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pMissile;
    eD2Skills eSkillNo;
    int32_t nSkillLevel;
    int nTargetLimit; // missile callbacks: hit limit (MISSILE_CltHitFn25 sets it from cHitPar2, clamped to >= 1; CreateAtTarget compares it with the hit count)
    eMissilesId nMissileTxtNo;
}; D2_PACKED_END
#endif // D2_DEFINED_D2fpSkillFuncSub
#ifndef D2_DEFINED_D2GambleTableStrc
#define D2_DEFINED_D2GambleTableStrc
struct D2GambleTableStrc {
    int nSize;
    int * pTable; // rows of the gamble item list (item code per row)
    int anLevelLimit[100]; // per item level, the number of gamble rows whose level is at most that
};
#endif // D2_DEFINED_D2GambleTableStrc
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
#ifndef D2_DEFINED_D2GridScreenCoordinates
#define D2_DEFINED_D2GridScreenCoordinates
struct D2GridScreenCoordinates {
    uint8_t nGridCols; // Grid column count (low byte of former nGridX int)
    uint8_t nGridRows; // Grid row count (high byte of former nGridX int)
    short pad_02; // Padding
    int nPixelLeft; // Grid left pixel edge (screen X)
    int nRight;
    int nTop;
    int nBottom;
    uint8_t nCellWidth; // Cell pixel width
    uint8_t nCellHeight; // Cell pixel height
    short pad_16; // Padding to maintain size 24
};
#endif // D2_DEFINED_D2GridScreenCoordinates
#ifndef D2_DEFINED_D2SCmdPresetTalkMessageStrc
#define D2_DEFINED_D2SCmdPresetTalkMessageStrc
struct D2SCmdPresetTalkMessageStrc {
    short nMessage;
    uint8_t field_0x2;
    uint8_t field_0x3;
    int nType;
    struct D2SCmdPresetTalkMessageStrc * pPrev;
};
#endif // D2_DEFINED_D2SCmdPresetTalkMessageStrc
#ifndef D2_DEFINED_D2SCmdPresetTalkMessageListStrc
#define D2_DEFINED_D2SCmdPresetTalkMessageListStrc
struct D2SCmdPresetTalkMessageListStrc {
    struct D2PoolManagerStrc * pMemory;
    uint16_t nCount;
    uint8_t field_0x6;
    uint8_t field_0x7;
    struct D2SCmdPresetTalkMessageStrc * pMessage;
};
#endif // D2_DEFINED_D2SCmdPresetTalkMessageListStrc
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
#ifndef D2_DEFINED_D2InventoryEntryStrc
#define D2_DEFINED_D2InventoryEntryStrc
struct D2InventoryEntryStrc {
    int nLeft;
    int nRight;
    int nTop;
    int nBottom;
    uint8_t nWidth;
    uint8_t nHeight;
    uint16_t wPad; // Copied as an opaque 16-bit value in GetBodyDimensions
};
#endif // D2_DEFINED_D2InventoryEntryStrc
#ifndef D2_DEFINED_D2InventoryBodyStrc
#define D2_DEFINED_D2InventoryBodyStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2InventoryBodyStrc {
    D2InventoryEntryStrc rArm;
    D2InventoryEntryStrc torso;
    D2InventoryEntryStrc lArm;
    D2InventoryEntryStrc head;
    D2InventoryEntryStrc neck;
    D2InventoryEntryStrc rHand;
    D2InventoryEntryStrc lHand;
    D2InventoryEntryStrc belt;
    D2InventoryEntryStrc feet;
    D2InventoryEntryStrc gloves;
}; D2_PACKED_END
#endif // D2_DEFINED_D2InventoryBodyStrc
#ifndef D2_DEFINED_D2InventoryGridInfoStrc
#define D2_DEFINED_D2InventoryGridInfoStrc
struct D2InventoryGridInfoStrc {
    struct D2UnitStrc * pFirstItem; // First item in this grid page
    struct D2UnitStrc * pLastItem; // Last item in this grid page
    uint8_t bWidth;
    uint8_t bHeight;
    short nPad;
    struct D2UnitStrc * * pGridCells; // Width*Height flat array of struct D2UnitStrc* cells (one per grid square), indexed [bWidth*y + x]
};
#endif // D2_DEFINED_D2InventoryGridInfoStrc
#ifndef D2_DEFINED_D2InventorySizesStrc
#define D2_DEFINED_D2InventorySizesStrc
struct D2InventorySizesStrc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    uint8_t Width;
    uint8_t Height;
};
#endif // D2_DEFINED_D2InventorySizesStrc
#ifndef D2_DEFINED_D2InventoryStrc
#define D2_DEFINED_D2InventoryStrc
struct D2InventoryStrc {
    int nSignatureMagic; // Always 0x01020304
    struct D2PoolManagerStrc * pMemory;
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pFirstItem;
    struct D2UnitStrc * pLastItem;
    struct D2InventoryGridInfoStrc * pGrids; // Array of grid info entries
    int nGridCount;
    int dwPrimaryWeaponGUID;
    struct D2UnitStrc * pCursorItem; // Item held on cursor
    int nOwnerGUID;
    int nItemCount;
    struct D2InventoryToBeUpdatedStrc * pUpdates; // Linked list of pending updates
    struct D2InventoryToBeUpdatedStrc * pUpdatesLast;
    struct D2CorpseStrc * pCorpse; // Corpse linked list head
    struct D2CorpseStrc * pCorpseLast;
    int nCorpseCount;
};
#endif // D2_DEFINED_D2InventoryStrc
#ifndef D2_DEFINED_D2InventoryToBeUpdatedStrc
#define D2_DEFINED_D2InventoryToBeUpdatedStrc
struct D2InventoryToBeUpdatedStrc {
    uint32_t nUnitGuid;
    struct D2InventoryToBeUpdatedStrc * pNext;
};
#endif // D2_DEFINED_D2InventoryToBeUpdatedStrc
#ifndef D2_DEFINED_D2InventoryTxt
#define D2_DEFINED_D2InventoryTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2InventoryTxt {
    int invLeft;
    int invRight;
    int nTop;
    int invBottom;
    D2GridScreenCoordinates sGrid;
    D2InventoryBodyStrc pBody;
}; D2_PACKED_END
#endif // D2_DEFINED_D2InventoryTxt
#ifndef D2_DEFINED_D2ItemCalcContextStrc
#define D2_DEFINED_D2ItemCalcContextStrc
struct D2ItemCalcContextStrc {
    struct D2UnitStrc * pUnit;
    struct D2UnitStrc * nContext;
};
#endif // D2_DEFINED_D2ItemCalcContextStrc
#ifndef D2_DEFINED_D2ItemInventoryNodeStrc
#define D2_DEFINED_D2ItemInventoryNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2ItemInventoryNodeStrc {
    struct D2InventoryStrc * pInventory; // Socketed items inventory
    struct D2UnitStrc * pPrevItem; // Previous item in linked list
    struct D2UnitStrc * pNextItem; // Next item in linked list
    eD2InventoryGrid eInventoryGrid; // Grid type
    eD2InventoryGridType eInventoryGridType; // Grid subtype
    uint8_t unk0xE;
    uint8_t unk0xF;
    struct D2UnitStrc * pPrevItemInPage; // Previous item in page linked list
    struct D2UnitStrc * pNextItemInPage; // Next item in page linked list
}; D2_PACKED_END
#endif // D2_DEFINED_D2ItemInventoryNodeStrc
#ifndef D2_DEFINED_D2ItemStatCostOpRelationStrc
#define D2_DEFINED_D2ItemStatCostOpRelationStrc
struct D2ItemStatCostOpRelationStrc {
    short nOpBaseStat;
    short nSourceStat;
    uint8_t nSourceOp;
    uint8_t nSourceOpParam;
};
#endif // D2_DEFINED_D2ItemStatCostOpRelationStrc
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
#ifndef D2_DEFINED_D2ItemsTxt
#define D2_DEFINED_D2ItemsTxt
struct D2ItemsTxt {
    char szFlippyFile[32];
    char szInvFile[32];
    char szUniqueInvFile[32];
    char szSetInvFile[32];
    int dwCode; // item code fourcc (e.g. 'box '), compared as a dword like dwNormCode/dwUberCode/dwUltraCode
    int dwNormCode;
    int dwUberCode;
    int dwUltraCode;
    int dwAlternateGfx;
    int dwPSpell;
    short wState;
    short wCState1;
    short wCState2;
    short wStat[3];
    int dwCalc[3];
    int dwLen;
    uint8_t nSpellDesc; // spelldesc column; sFormatItemSpellDescText switches on it
    uint8_t pad_0xB5; // not written by the items.txt parser
    short wSpellDescStr;
    int dwSpellDescCalc;
    int dwBetterGem;
    int dwWClass;
    int dw2HandedWClass;
    int dwTMogType;
    int dwMinAc;
    int dwMaxAc;
    int dwGambleCost;
    int dwSpeed;
    int dwBitfield1;
    int dwCost;
    int dwMinStack;
    int dwMaxStack;
    int dwSpawnStack;
    int dwGemOffset;
    short wNameStr;
    short wVersion;
    short wAutoPrefix;
    uint16_t wMissileType;
    char nRarity;
    uint8_t nLevel;
    uint8_t nMinDam;
    uint8_t nMaxDam;
    uint8_t nMinMisDam;
    uint8_t nMaxMisDam;
    uint8_t n2HandMinDam;
    uint8_t n2HandMaxDam;
    short nRangeAdder;
    short nStrBonus;
    short nDexBonus;
    uint16_t nReqStr;
    uint16_t wReqDex;
    char bAbsorbs;
    char bInvWidth;
    char bInvHeight;
    uint8_t bBlock;
    uint8_t bDurability;
    char bNoDurability;
    char bMissile;
    char bComponent;
    uint8_t bRArm;
    uint8_t bLArm;
    uint8_t bTorso;
    uint8_t bLegs;
    uint8_t bRSPad;
    uint8_t bLSPad;
    bool b2Handed;
    uint8_t bUseable;
    short wType;
    short wType2;
    short bSubType;
    short wDropSound;
    short wUseSound;
    char bDropSfxFrame;
    uint8_t bUnique;
    uint8_t bQuest;
    char bQuestDiffCheck;
    char bTransparent;
    uint8_t bTransTbl;
    char pad0x12E;
    char bLightRadius;
    uint8_t bBelt;
    char bAutoBelt;
    bool bStackable;
    char bSpawnable;
    char bSpellIcon;
    uint8_t bDurWarning;
    uint8_t bQntWarning;
    bool bHasInv;
    uint8_t bGemSockets;
    uint8_t bTransmogrify;
    uint8_t bTMogMin;
    uint8_t bTMogMax;
    uint8_t bHitClass;
    bool b1or2Handed;
    uint8_t bGemApplyType;
    char bLevelReq;
    uint8_t bMagicLvl;
    uint8_t bTransform;
    uint8_t bInvTrans;
    uint8_t bCompactSave;
    char bSkipName;
    bool bNameable;
    char bAkaraMin;
    char bGheedMin;
    char bCharsiMin;
    char bFaraMin;
    char bLysanderMin;
    char bDrognanMin;
    char bHraltiMin;
    char bAlkorMin;
    char bOrmusMin;
    char bElzixMin;
    char bAshearaMin;
    char bCainMin;
    char bHalbuMin;
    char bJamellaMin;
    char bMalahMin;
    char bLarzukMin;
    char bDrehyaMin;
    char bAkaraMax;
    char bGheedMax;
    char bCharsiMax;
    char bFaraMax;
    char bLysanderMax;
    char bDrognanMax;
    char bHraltiMax;
    char bAlkorMax;
    char bOrmusMax;
    char bElzixMax;
    char bAshearaMax;
    char bCainMax;
    char bHalbuMax;
    char bJamellaMax;
    char bMalahMax;
    char bLarzukMax;
    char bDrehyaMax;
    char bAkaraMagicMin;
    char bGheedMagicMin;
    char bCharsiMagicMin;
    char bFaraMagicMin;
    char bLysanderMagicMin;
    char bDrognanMagicMin;
    char bHraltiMagicMin;
    char bAlkorMagicMin;
    char bOrmusMagicMin;
    char bElzixMagicMin;
    char bAshearaMagicMin;
    char bCainMagicMin;
    char bHalbuMagicMin;
    char bJamellaMagicMin;
    char bMalahMagicMin;
    char bLarzukMagicMin;
    char bDrehyaMagicMin;
    char bAkaraMagicMax;
    char bGheedMagicMax;
    char bCharsiMagicMax;
    char bFaraMagicMax;
    char bLysanderMagicMax;
    char bDrognanMagicMax;
    char bHraltiMagicMax;
    char bAlkorMagicMax;
    char bOrmusMagicMax;
    char bElzixMagicMax;
    char bAshearaMagicMax;
    char bCainMagicMax;
    char bHalbuMagicMax;
    char bJamellaMagicMax;
    char bMalahMagicMax;
    char bLarzukMagicMax;
    char bDrehyaMagicMax;
    char bAkaraMagicLvl;
    char bGheedMagicLvl;
    char bCharsiMagicLvl;
    char bFaraMagicLvl;
    char bLysanderMagicLvl;
    char bDrognanMagicLvl;
    char bHraltiMagicLvl;
    char bAlkorMagicLvl;
    char bOrmusMagicLvl;
    char bElzixMagicLvl;
    char bAshearaMagicLvl;
    char bCainMagicLvl;
    char bHalbuMagicLvl;
    char bJamellaMagicLvl;
    char bMalahMagicLvl;
    char bLarzukMagicLvl;
    char bDrehyaMagicLvl;
    char pad0x19B;
    int dwNightmareUpgrade;
    int dwHellUpgrade;
    char bPermStoreItem;
    char bMultibuy;
    int16_t pad422; // padding
};
#endif // D2_DEFINED_D2ItemsTxt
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
#ifndef D2_DEFINED_D2LvlMazeTxt
#define D2_DEFINED_D2LvlMazeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlMazeTxt {
    eD2LevelId Level; // ID from D2LevelsTxt
    int Rooms[3]; // the minimum number of .ds1 map sections that will make up the maze in Normal, Nightmare and Hell difficulties.
    int SizeX; // The size in the X\Y direction of any component ds1 map section.
    int SizeY; // The size in the X\Y direction of any component ds1 map section.
    int Merge; // Possibly related to how adjacent .ds1s are connected with each other, but what the different values are for is unknown.
}; D2_PACKED_END
#endif // D2_DEFINED_D2LvlMazeTxt
#ifndef D2_DEFINED_D2LvlPrestTxt
#define D2_DEFINED_D2LvlPrestTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlPrestTxt {
    int Def;
    eD2LevelId LevelId;
    int Populate;
    int Logicals;
    int Outdoors;
    int Animate;
    int KillEdge;
    int FillBlanks;
    int Expansion;
    int nFrameStep; // animated-tile frame step (8.8) passed to AllocAnimTiles, 0x50 when zero; AllocTxtLvlprest parses no column into it
    int SizeX;
    int SizeY;
    int AutoMap;
    int Scan;
    int Pops;
    int PopPad;
    int Files;
    char File[6][60];
    int Dt1Mask;
}; D2_PACKED_END
#endif // D2_DEFINED_D2LvlPrestTxt
#ifndef D2_DEFINED_D2LvlSubTxt
#define D2_DEFINED_D2LvlSubTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlSubTxt {
    int Type;
    char File[60];
    int CheckAll;
    int BordType;
    int Dt1Mask;
    int GridSize;
    struct D2DrlgFileStrc * pDrlgFile;
    D2DrlgGridStrc pTileTypeGrid[4];
    D2DrlgGridStrc pWallGrid[4];
    D2DrlgGridStrc pFloorGrid;
    D2DrlgGridStrc pShadowGrid;
    int Prob[5];
    int Trials[5];
    int Max[5];
    int Expansion;
}; D2_PACKED_END
#endif // D2_DEFINED_D2LvlSubTxt
#ifndef D2_DEFINED_D2LvlTypesTxt
#define D2_DEFINED_D2LvlTypesTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2LvlTypesTxt {
    char File[32][60];
    uint8_t Act;
    uint8_t field_0x781;
    uint8_t field_0x782;
    uint8_t field_0x783;
    int Expansion;
}; D2_PACKED_END
#endif // D2_DEFINED_D2LvlTypesTxt
#ifndef D2_DEFINED_D2LvlTypeTileLibrariesStrc
#define D2_DEFINED_D2LvlTypeTileLibrariesStrc
struct D2LvlTypeTileLibrariesStrc {
    void * pTileProject[32]; // Somehing with TileProjects
    uint8_t field_0x80;
    uint8_t field_0x81;
    uint8_t field_0x82;
    uint8_t field_0x83;
    uint8_t field_0x84;
    uint8_t field_0x85;
    uint8_t field_0x86;
    uint8_t field_0x87;
    uint8_t field_0x88;
    uint8_t field_0x89;
    uint8_t field_0x8a;
    uint8_t field_0x8b;
    uint8_t field_0x8c;
    uint8_t field_0x8d;
    uint8_t field_0x8e;
    uint8_t field_0x8f;
    uint8_t field_0x90;
    uint8_t field_0x91;
    uint8_t field_0x92;
    uint8_t field_0x93;
    uint8_t field_0x94;
    uint8_t field_0x95;
    uint8_t field_0x96;
    uint8_t field_0x97;
    uint8_t field_0x98;
    uint8_t _pad0x99[0x41];
    uint8_t field_0xda;
    uint8_t field_0xdb;
    uint8_t field_0xdc;
    uint8_t field_0xdd;
    uint8_t field_0xde;
    uint8_t field_0xdf;
    uint8_t field_0xe0;
    uint8_t field_0xe1;
    uint8_t field_0xe2;
    uint8_t field_0xe3;
    uint8_t field_0xe4;
    uint8_t field_0xe5;
    uint8_t field_0xe6;
    uint8_t field_0xe7;
    uint8_t field_0xe8;
    uint8_t field_0xe9;
    uint8_t field_0xea;
    uint8_t field_0xeb;
    uint8_t field_0xec;
    uint8_t field_0xed;
    uint8_t field_0xee;
    uint8_t field_0xef;
    uint8_t field_0xf0;
    uint8_t field_0xf1;
    uint8_t field_0xf2;
    uint8_t field_0xf3;
    uint8_t field_0xf4;
    uint8_t field_0xf5;
    uint8_t field_0xf6;
    uint8_t field_0xf7;
    uint8_t field_0xf8;
    uint8_t field_0xf9;
    uint8_t field_0xfa;
    uint8_t field_0xfb;
    uint8_t field_0xfc;
    uint8_t field_0xfd;
    uint8_t field_0xfe;
    uint8_t field_0xff;
    uint8_t field_0x100;
    uint8_t field_0x101;
    uint8_t field_0x102;
    uint8_t field_0x103;
    uint8_t field_0x104;
    uint8_t field_0x105;
    uint8_t field_0x106;
    uint8_t field_0x107;
    uint8_t field_0x108;
    uint8_t field_0x109;
    uint8_t field_0x10a;
    uint8_t field_0x10b;
    uint8_t field_0x10c;
    uint8_t field_0x10d;
    uint8_t field_0x10e;
    uint8_t field_0x10f;
    uint8_t field_0x110;
    uint8_t field_0x111;
    uint8_t field_0x112;
    uint8_t field_0x113;
    uint8_t field_0x114;
    uint8_t field_0x115;
    uint8_t field_0x116;
    uint8_t field_0x117;
    uint8_t field_0x118;
    uint8_t field_0x119;
    uint8_t field_0x11a;
    uint8_t field_0x11b;
    uint8_t field_0x11c;
    uint8_t _pad0x11D[0x341];
    uint8_t field_0x45e;
    uint8_t field_0x45f;
    uint8_t field_0x460;
    uint8_t field_0x461;
    uint8_t field_0x462;
    uint8_t field_0x463;
    uint8_t field_0x464;
    uint8_t field_0x465;
    uint8_t field_0x466;
    uint8_t field_0x467;
    uint8_t field_0x468;
    uint8_t _pad0x469[0xB81];
    uint8_t field_0xfea;
    uint8_t field_0xfeb;
    uint8_t field_0xfec;
    uint8_t field_0xfed;
    uint8_t field_0xfee;
    uint8_t field_0xfef;
    uint8_t field_0xff0;
    uint8_t field_0xff1;
    uint8_t field_0xff2;
    uint8_t field_0xff3;
    uint8_t field_0xff4;
    uint8_t field_0xff5;
    uint8_t field_0xff6;
    uint8_t field_0xff7;
    uint8_t field_0xff8;
    uint8_t field_0xff9;
    uint8_t field_0xffa;
    uint8_t field_0xffb;
    uint8_t field_0xffc;
    uint8_t field_0xffd;
    uint8_t field_0xffe;
    uint8_t field_0xfff;
};
#endif // D2_DEFINED_D2LvlTypeTileLibrariesStrc
#ifndef D2_DEFINED_D2LvlWarpTxt
#define D2_DEFINED_D2LvlWarpTxt
struct D2LvlWarpTxt {
    int Id;
    int SelectX;
    int SelectY;
    int SelectDX;
    int SelectDY;
    int ExitWalkX;
    int ExitWalkY;
    int OffsetX;
    int OffsetY;
    int LitVersion;
    int Tiles;
    int Direction;
};
#endif // D2_DEFINED_D2LvlWarpTxt
#ifndef D2_DEFINED_D2MagicAffixTableStrc
#define D2_DEFINED_D2MagicAffixTableStrc
struct D2MagicAffixTableStrc {
    int nSize; // total row count across all three sub-tables
    struct D2MagicAffixTxt * pTable; // base of the 0x90-byte row array
    struct D2MagicAffixTxt * pSuffixStart; // magicsuffix rows; the suffix range runs from here to pPrefixStart
    struct D2MagicAffixTxt * pPrefixStart; // magicprefix rows; the prefix range runs from here to pAutoMagicStart
    struct D2MagicAffixTxt * pAutoMagicStart; // automagic rows; that range runs from here to pTable + nSize*0x90
};
#endif // D2_DEFINED_D2MagicAffixTableStrc
#ifndef D2_DEFINED_D2MagixAffixModStrc
#define D2_DEFINED_D2MagixAffixModStrc
struct D2MagixAffixModStrc {
    int code;
    int param;
    int min;
    int max;
};
#endif // D2_DEFINED_D2MagixAffixModStrc
#ifndef D2_DEFINED_D2MagicAffixTxt
#define D2_DEFINED_D2MagicAffixTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2MagicAffixTxt {
    char name[32];
    uint16_t wNameStr; // string table ID for affix name (GetLocaleString index)
    short version;
    D2MagixAffixModStrc mod[3];
    bool spawnable;
    uint8_t pad0x55; // alignment padding after spawnable
    uint8_t transformcolor;
    uint8_t pad0x57; // alignment padding after transformcolor
    int level;
    int group;
    int maxlevel;
    bool rare;
    uint8_t levelreq;
    char classspecific;
    uint8_t class_;
    uint8_t classlevelreq;
    uint8_t pad0x69; // alignment padding after classlevelreq
    short include_type[7];
    short exclude_type[5];
    uint8_t frequency;
    uint8_t pad0x83; // alignment padding after frequency
    int divide;
    int multiply;
    int add;
}; D2_PACKED_END
#endif // D2_DEFINED_D2MagicAffixTxt
#ifndef D2_DEFINED_D2MissCalcTxt
#define D2_DEFINED_D2MissCalcTxt
struct D2MissCalcTxt {
    char code[4];
};
#endif // D2_DEFINED_D2MissCalcTxt
#ifndef D2_DEFINED_D2MissileCalcContextStrc
#define D2_DEFINED_D2MissileCalcContextStrc
struct D2MissileCalcContextStrc {
    struct D2UnitStrc * pMissile;
    struct D2UnitStrc * pOwner;
    int nMissileId;
    int nMissileLevel;
};
#endif // D2_DEFINED_D2MissileCalcContextStrc
#ifndef D2_DEFINED_D2MissileStreamStrc
#define D2_DEFINED_D2MissileStreamStrc
struct D2MissileStreamStrc {
    int * pStream;
    int nStreamSize;
};
#endif // D2_DEFINED_D2MissileStreamStrc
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
#ifndef D2_DEFINED_D2MonItemPercentTxt
#define D2_DEFINED_D2MonItemPercentTxt
struct D2MonItemPercentTxt {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    char HeartPercent; // binfields FIELDTYPE_CHAR
    char BodyPartPercent; // binfields FIELDTYPE_CHAR
    char TreasureClassPercent; // binfields FIELDTYPE_CHAR
    char ComponentPercent; // binfields FIELDTYPE_CHAR
};
#endif // D2_DEFINED_D2MonItemPercentTxt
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
#ifndef D2_DEFINED_D2MonSeqMonsterTbls
#define D2_DEFINED_D2MonSeqMonsterTbls
struct D2MonSeqMonsterTbls {
    struct D2MonSeqTxt * pMonSeqTxt;
    int nCounter1;
    int nCounter2;
};
#endif // D2_DEFINED_D2MonSeqMonsterTbls
#ifndef D2_DEFINED_D2MonSeqTxt
#define D2_DEFINED_D2MonSeqTxt
struct D2MonSeqTxt {
    short sequence;
    uint8_t mode;
    uint8_t frame;
    uint8_t dir;
    uint8_t event;
};
#endif // D2_DEFINED_D2MonSeqTxt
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
#ifndef D2_DEFINED_D2ObjModeTxt
#define D2_DEFINED_D2ObjModeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjModeTxt {
    char name[32];
    char token[4];
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ObjModeTxt
#ifndef D2_DEFINED_D2ObjTypeTxt
#define D2_DEFINED_D2ObjTypeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2ObjTypeTxt {
    char name[32];
    char token[4];
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
}; D2_PACKED_END
#endif // D2_DEFINED_D2ObjTypeTxt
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
#ifndef D2_DEFINED_D2PassiveSkillsPerClassStrc
#define D2_DEFINED_D2PassiveSkillsPerClassStrc
struct D2PassiveSkillsPerClassStrc {
    operator uint16_t() const { return *reinterpret_cast<const uint16_t*>(this); }

    short nSkillId;
};
#endif // D2_DEFINED_D2PassiveSkillsPerClassStrc
#ifndef D2_DEFINED_D2PathUnion
#define D2_DEFINED_D2PathUnion
union D2PathUnion {
    operator uintptr_t() const { return *reinterpret_cast<const uintptr_t*>(this); }

    struct D2StaticPathStrc * pStaticPath; // Used for ITEM, OBJECT, WARP
    struct D2DynamicPathStrc * pDynamicPath; // Used for PLAYER, MONSTER, MISSILE
};
#endif // D2_DEFINED_D2PathUnion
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
#ifndef D2_DEFINED_D2PlrTypeModeTxt
#define D2_DEFINED_D2PlrTypeModeTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2PlrTypeModeTxt {
    char szName[32];
    char szToken[4];
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    uint8_t field_0x2c;
    uint8_t field_0x2d;
    uint8_t field_0x2e;
    uint8_t field_0x2f;
    uint8_t field_0x30;
    uint8_t field_0x31;
    uint8_t field_0x32;
    uint8_t field_0x33;
}; D2_PACKED_END
#endif // D2_DEFINED_D2PlrTypeModeTxt
#ifndef D2_DEFINED_D2PresetUnitStrc
#define D2_DEFINED_D2PresetUnitStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2PresetUnitStrc {
    int nMode; // Mode flag - 1 for monsters from monpreset.txt, 3 for items (item code encoded)
    int nClassId; // Unit class ID - MonStats ID for monsters, Object ID for objects
    int nPosX; // X position in world coordinates (sub-tile units)
    struct D2PresetUnitStrc * pPresetUnitNext; // Next preset unit in linked list
    struct D2MapAIStrc * pMapAI; // path points: {nSize, D2PathPosStrc[nSize]}; ParsePresetsOfDrlgFile fills it, CopyMapAI deep-copies it
    eD2UnitType eType; // Unit type (UNIT_MONSTER=1, UNIT_OBJECT=2, UNIT_ITEM=4, UNIT_WARP=5)
    int nPosY; // Y position in world coordinates (sub-tile units)
    int nFlags; // Flags bitmask (bit 0 = auto-generated object)
}; D2_PACKED_END
#endif // D2_DEFINED_D2PresetUnitStrc
#ifndef D2_DEFINED_D2ProfilingDumpFrequency
#define D2_DEFINED_D2ProfilingDumpFrequency
D2_PACKED_BEGIN struct __attribute__((packed)) D2ProfilingDumpFrequency {
    char szFunction[104]; // profiled function's display name
    LARGE_INTEGER liTime; // accumulated QueryPerformanceCounter ticks
    int nCount; // number of AccumulateTime calls
    int nUnused; // never accessed
}; D2_PACKED_END
#endif // D2_DEFINED_D2ProfilingDumpFrequency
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
#ifndef D2_DEFINED_D2QualityItemsTableStrc
#define D2_DEFINED_D2QualityItemsTableStrc
struct D2QualityItemsTableStrc {
    int nSize;
    struct D2QualityItemsTxt * pTable;
};
#endif // D2_DEFINED_D2QualityItemsTableStrc
#ifndef D2_DEFINED_D2QualityItemsTxt
#define D2_DEFINED_D2QualityItemsTxt
D2_PACKED_BEGIN struct __attribute__((packed)) D2QualityItemsTxt {
    bool armor;
    bool weapon;
    bool shield;
    bool scepter;
    bool wand;
    bool staff;
    bool bow;
    bool boots;
    bool gloves;
    bool belt;
    uint8_t nummods;
    uint8_t field_0xb;
    D2MagixAffixModStrc mod[2];
    char effect1[32];
    char effect2[32];
    uint8_t field_0x6c;
    uint8_t field_0x6d;
    uint8_t field_0x6e;
    uint8_t field_0x6f;
}; D2_PACKED_END
#endif // D2_DEFINED_D2QualityItemsTxt
#ifndef D2_DEFINED_D2RoomCollisionGridStrc
#define D2_DEFINED_D2RoomCollisionGridStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RoomCollisionGridStrc {
    D2DrlgRoomCoordsStrc sCoords; // Subtile world position/size + tile rect, copied from room coords
    eCollisionFlags * pMapStart; // Pointer to collision data array (eCollisionFlags[width*height]), points to &aMap[0]
    eCollisionFlags aMap[1]; // Variable-length collision flag array, indexed as [y*width+x], actual size = sCoords.dwXSize*sCoords.dwYSize
}; D2_PACKED_END
#endif // D2_DEFINED_D2RoomCollisionGridStrc
#ifndef D2_DEFINED_D2RoomCoordListStrc
#define D2_DEFINED_D2RoomCoordListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RoomCoordListStrc {
    RECT pBox;
    RECT pRect;
    BOOL bNode;
    BOOL nRoomActive;
    int nIndex;
    struct D2RoomCoordListStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2RoomCoordListStrc
#ifndef D2_DEFINED_D2RoomStrc
#define D2_DEFINED_D2RoomStrc
#pragma pack(push, 1)
struct D2RoomStrc {
    struct D2RoomStrc * * ppRoomList; // Array of adjacent/near active rooms
    uint32_t nClientsMax; // Capacity of pClients array
    struct D2DrlgRoomTilesStrc * pRoomTiles; // Wall/floor/roof tile data arrays
    int nIdleTicks; // Ticks since last client present (0 when clients in room)
    struct D2RoomExStrc * pRoomEx; // Back-pointer to DRLG room
    int nCurrentDeathIndex; // Low byte is the write index into nLastDeadGUIDs; masked & 3 at DUNGEON 1876.
    struct D2DrlgDeleteStrc * pDrlgDelete; // Linked list of pending deletions
    struct D2UnitStrc * pUnitUpdate; // Head of unit update linked list (via pUnitNext_0)
    struct D2RoomCollisionGridStrc * pCollisionGrid; // Subtile collision map
    uint32_t nRoomListCount; // Number of entries in ppRoomList
    int nAllies; // Count of allied units (players + friendly monsters)
    struct D2DrlgActStrc * pDrlgAct; // Parent act
    int dwUnk0x30; // Unknown field
    int eFlags; // Room flags: bit0=initialized, bit1=unitInactiveProcessed, bit2=updateLocked
    uint32_t nLastDeadGUIDs[4]; // Ring of the last four dead unit GUIDs. DUNGEON 1875 does (&base)[idx] = nUnitGUID with idx advanced as (idx + 1) & 3, so this is one array, not four scalars.
    struct D2ClientStrc * * pClients; // Array of client pointers (struct D2ClientStrc*[nClientsMax])
    D2DrlgRoomCoordsStrc sCoords; // Room coordinates in subtile and tile space
    D2SeedStrc sSeed; // Room RNG seed
    struct D2UnitStrc * pUnitList; // Head of unit linked list (via pRoomFirstUnit)
    int nClientsCount; // Current number of clients in pClients array
    struct D2RoomStrc * pDrlgRoomNext; // Next room in act room linked list (D2DrlgActStrc.pRoom)
};
#pragma pack(pop)
#endif // D2_DEFINED_D2RoomStrc
#ifndef D2_DEFINED_D2RunesTxt
#define D2_DEFINED_D2RunesTxt
struct D2RunesTxt {
    char name[64]; // binfields FIELDTYPE_ASCII
    char rune_name[64]; // binfields FIELDTYPE_ASCII
    char complete; // binfields FIELDTYPE_CHAR
    char server; // binfields FIELDTYPE_CHAR
    uint16_t wStringId;
    uint8_t field_0x84;
    uint8_t field_0x85;
    short itype1; // binfields FIELDTYPE_CODE_SHORT
    short itype2; // binfields FIELDTYPE_CODE_SHORT
    short itype3; // binfields FIELDTYPE_CODE_SHORT
    short itype4; // binfields FIELDTYPE_CODE_SHORT
    short itype5; // binfields FIELDTYPE_CODE_SHORT
    short itype6; // binfields FIELDTYPE_CODE_SHORT
    short etype1; // binfields FIELDTYPE_CODE_SHORT
    short etype2; // binfields FIELDTYPE_CODE_SHORT
    short etype3; // binfields FIELDTYPE_CODE_SHORT
    int rune1; // binfields FIELDTYPE_CODE_INT
    int rune2; // binfields FIELDTYPE_CODE_INT
    int rune3; // binfields FIELDTYPE_CODE_INT
    int rune4; // binfields FIELDTYPE_CODE_INT
    int rune5; // binfields FIELDTYPE_CODE_INT
    int rune6; // binfields FIELDTYPE_CODE_INT
    int t1code1; // binfields FIELDTYPE_NAME_INT
    int t1param1; // binfields FIELDTYPE_LINKER_INT
    int t1min1; // binfields FIELDTYPE_SIGNEDINT
    int t1max1; // binfields FIELDTYPE_SIGNEDINT
    int t1code2; // binfields FIELDTYPE_NAME_INT
    int t1param2; // binfields FIELDTYPE_LINKER_INT
    int t1min2; // binfields FIELDTYPE_SIGNEDINT
    int t1max2; // binfields FIELDTYPE_SIGNEDINT
    int t1code3; // binfields FIELDTYPE_NAME_INT
    int t1param3; // binfields FIELDTYPE_LINKER_INT
    int t1min3; // binfields FIELDTYPE_SIGNEDINT
    int t1max3; // binfields FIELDTYPE_SIGNEDINT
    int t1code4; // binfields FIELDTYPE_NAME_INT
    int t1param4; // binfields FIELDTYPE_LINKER_INT
    int t1min4; // binfields FIELDTYPE_SIGNEDINT
    int t1max4; // binfields FIELDTYPE_SIGNEDINT
    int t1code5; // binfields FIELDTYPE_NAME_INT
    int t1param5; // binfields FIELDTYPE_LINKER_INT
    int t1min5; // binfields FIELDTYPE_SIGNEDINT
    int t1max5; // binfields FIELDTYPE_SIGNEDINT
    int t1code6; // binfields FIELDTYPE_NAME_INT
    int t1param6; // binfields FIELDTYPE_LINKER_INT
    int t1min6; // binfields FIELDTYPE_SIGNEDINT
    int t1max6; // binfields FIELDTYPE_SIGNEDINT
    int t1code7; // binfields FIELDTYPE_NAME_INT
    int t1param7; // binfields FIELDTYPE_LINKER_INT
    int t1min7; // binfields FIELDTYPE_SIGNEDINT
    int t1max7; // binfields FIELDTYPE_SIGNEDINT
};
#endif // D2_DEFINED_D2RunesTxt
#ifndef D2_DEFINED_D2RunesTxtTableStrc
#define D2_DEFINED_D2RunesTxtTableStrc
struct D2RunesTxtTableStrc {
    int nSize;
    struct D2RunesTxt * pTable;
};
#endif // D2_DEFINED_D2RunesTxtTableStrc
#ifndef D2_DEFINED_D2SetsTxtFStrc
#define D2_DEFINED_D2SetsTxtFStrc
struct D2SetsTxtFStrc {
    int fcode;
    int fparam;
    int fmin;
    int fmax;
};
#endif // D2_DEFINED_D2SetsTxtFStrc
#ifndef D2_DEFINED_D2RuneTableStrc
#define D2_DEFINED_D2RuneTableStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2RuneTableStrc {
    char szName[64]; // runeword name (ASCII, starts here, 64 bytes)
    char szRuneName[64]; // rune name column (ASCII, starts here, 64 bytes)
    char completed;
    uint8_t server;
    uint16_t wNameStr; // string table ID for runeword name (FindString of name field, written post-load)
    uint8_t _pad_0x84;
    uint8_t _pad_0x85;
    short itype1;
    short itype2; // included item type 2
    short itype3; // included item type 3
    short itype4; // included item type 4
    short itype5; // included item type 5
    short itype6; // included item type 6
    short etype1;
    short etype2; // excluded item type 2
    short etype3; // excluded item type 3
    int rune1;
    int rune2;
    int rune3;
    int rune4;
    int rune5;
    int rune6;
    D2SetsTxtFStrc sEntry[7]; // t1code1..t1code7 property entries (t1code/t1param/t1min/t1max x7)
}; D2_PACKED_END
#endif // D2_DEFINED_D2RuneTableStrc
#ifndef D2_DEFINED_D2ServerCmdStrc
#define D2_DEFINED_D2ServerCmdStrc
struct D2ServerCmdStrc {
    int nBufferArraySize;
    int nUsedBuffersCount;
    uint32_t field2_0x8;
    char * aBuffers;
};
#endif // D2_DEFINED_D2ServerCmdStrc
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
#ifndef D2_DEFINED_D2UniqueSetItemsTxtEntry
#define D2_DEFINED_D2UniqueSetItemsTxtEntry
struct D2UniqueSetItemsTxtEntry {
    int prop;
    int par;
    int min;
    int max;
};
#endif // D2_DEFINED_D2UniqueSetItemsTxtEntry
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
#ifndef D2_DEFINED_D2SkillArgStrc
#define D2_DEFINED_D2SkillArgStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2SkillArgStrc {
    int nFlags;
    struct D2UnitStrc * pOwner;
    struct D2UnitStrc * pMissile;
    struct D2UnitStrc * pTarget; // target unit; MakeMissile/CreatingMissile pass it to GetXPos/GetYPosFromDynamicPathUnit
    eMissilesId nMissileTxtNo;
    int nX;
    int nY;
    int nUnitX;
    int nUnitY;
    uint32_t nParticleParam;
    int nVelocityOverride;
    eD2Skills eSkillNo;
    int32_t nSkillLevel; // skill/missile level: CreatingMissile scales VelLev and LevRange by it, calls Missile::SetLevel and sEvalDamageAndSetStats with it; NET 0x73 fills it from nSkillLevel
    uint32_t nSubLoopMult;
    uint32_t nLightOverride;
    uint32_t field_0x3c;
    uint32_t nStartFrame;
    uint32_t nActivateFrame;
    uint32_t nAttBonus; // monster tohit stat, used when nFlags & 0x1000 (CreatingAMissile)
    uint32_t nTotalFrames;
    uint32_t nLightRadius; // unused
    void (__fastcall *fpFunction)(struct D2UnitStrc *, intptr_t);
    intptr_t nFunctionParam; // second argument of fpFunction (fpMissileInitFunction nFunctionParam): a missile index, quadrant offset, revive count or a unit pointer depending on the caller; MakeMissile passes it through as int32_t
}; D2_PACKED_END
#endif // D2_DEFINED_D2SkillArgStrc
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
#ifndef D2_DEFINED_D2SkillStrc
#define D2_DEFINED_D2SkillStrc
struct D2SkillStrc {
    struct D2SkillsTxt * pRecord; // Pointer to skill txt record
    struct D2SkillStrc * pNext; // Next skill in linked list
    int nMode; // Animation mode (anim/monanim from txt)
    int fFlags; // Skill flags (8=client-allocated)
    int dwTargetInfo; // Target info (unit GUID or coordinates)
    int dwTargetType; // Target type
    int nPar1; // Skill parameter 1 (generic)
    int nPar2; // Skill parameter 2 (generic)
    int nPar3; // Skill parameter 3 (generic)
    int nPar4; // Skill parameter 4 (generic)
    int nLevel; // Base skill level (hard points)
    int nLevelBonus; // Bonus skill levels from items/passives
    int nQuantity; // Quantity (scroll/book charges)
    int nOwnerGUID; // Owner item GUID (-1 for innate skills)
    int nCharges; // Remaining charges (item skills)
    int bItemSkill; // 1 if granted by item, 0 if innate
};
#endif // D2_DEFINED_D2SkillStrc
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
#ifndef D2_DEFINED_D2StaticPathStrc
#define D2_DEFINED_D2StaticPathStrc
struct D2StaticPathStrc {
    struct D2RoomStrc * pRoom; // Room the static unit is in
    int nScreenX; // Screen X coord (warp target X for warps)
    int nScreenY; // Screen Y coord (warp target Y for warps)
    int nPosX; // World tile X position
    int nPosY; // World tile Y position
    int nUnkX; // Unknown X
    int nUnkY; // Unknown Y
    uint8_t nDirection; // Facing direction
    uint8_t bRoomNeedsUpdate;
    uint8_t field_0x1E;
    uint8_t field_0x1F;
};
#endif // D2_DEFINED_D2StaticPathStrc
#ifndef D2_DEFINED_D2StatInfoStrc
#define D2_DEFINED_D2StatInfoStrc
struct D2StatInfoStrc {
    struct D2StatStrc * pStatInfo; // Pointer to sorted array of D2StatStrc
    short wStatCount; // Number of stats in array
    short wStatCapacity; // Allocated capacity (grows by 4)
};
#endif // D2_DEFINED_D2StatInfoStrc
#ifndef D2_DEFINED_D2StatKeyStrc
#define D2_DEFINED_D2StatKeyStrc
struct D2StatKeyStrc {
    operator uint32_t() const { return *reinterpret_cast<const uint32_t*>(this); }

    uint16_t wSubIndex;
    uint16_t wStatIndex;
};
#endif // D2_DEFINED_D2StatKeyStrc
#ifndef D2_DEFINED_D2StatKeyUnion
#define D2_DEFINED_D2StatKeyUnion
union D2StatKeyUnion {
    D2StatKeyStrc sKey;
    int32_t nPackedStatId; // wStatIndex<<16 | wSubIndex as one key
};
#endif // D2_DEFINED_D2StatKeyUnion
#ifndef D2_DEFINED_D2StatListStrc
#define D2_DEFINED_D2StatListStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatListStrc {
    struct D2PoolManagerStrc * pMemory; // Memory pool for allocations
    struct D2UnitStrc * pUnitAttached; // Unit this stat list is attached to (the owner's unit)
    eD2UnitType eOwnerType; // Unit type of the stat list creator
    int nOwnerGUID; // GUID of the stat list creator
    int nFlags; // eD2StatListFlags bitmask
    eD2States eState; // State associated with this list (e.g. frozen, amplify_damage)
    int nTimeout; // Frame countdown for expiration (decremented each frame)
    eD2Skills eSkill; // Skill that created this stat list
    int nSkillLevel; // Level of the skill that created this list
    D2StatInfoStrc sBaseStats; // Base stat array
    struct D2StatListExStrc * pPrevLink; // Previous stat list in linked chain (used for iteration)
    struct D2StatListExStrc * pNextLink; // Next stat list in linked chain
    struct D2StatListExStrc * pParent; // Parent stat list (the unit's main D2StatListExStrc)
    void (__fastcall *fpExpire)(struct D2UnitStrc *, eD2States, struct D2StatListExStrc *); // Callback when stat list expires/is removed, fn(struct D2StatListExStrc*)
}; D2_PACKED_END
#endif // D2_DEFINED_D2StatListStrc
#ifndef D2_DEFINED_D2StatListExStrc
#define D2_DEFINED_D2StatListExStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatListExStrc {
    D2StatListStrc sStatList; // Base stat list (60 bytes) - contains base stats, links, flags
    struct D2StatListExStrc * pActiveHead; // Head of active child stat list chain (items, buffs)
    struct D2StatListExStrc * pInactiveHead; // Head of inactive/disabled child stat list chain (flag 0x2000)
    struct D2UnitStrc * pOwner; // The unit that owns this stat list
    D2StatInfoStrc sFullStats; // Combined/full stat array (base + all child contributions)
    D2ChangedStatArrayStrc sChangedStats; // Array of changed packed stat IDs for network sync (4 bytes each)
    int * pStateFlags; // Dynamic bitfield array: [0..N-1]=active states, [N..2N-1]=changed states
    void (__fastcall *fpCallback)(::SGAMEDATA *, struct D2UnitStrc *, struct D2UnitStrc *, eD2Skills, int32_t, int32_t);
    struct SGAMEDATA * pGame; // Game context pointer
}; D2_PACKED_END
#endif // D2_DEFINED_D2StatListExStrc
#ifndef D2_DEFINED_D2StatStrc
#define D2_DEFINED_D2StatStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2StatStrc {
    D2StatKeyUnion uKey; // stat key: halves or packed (see D2StatKeyUnion)
    int nStatValue;
}; D2_PACKED_END
#endif // D2_DEFINED_D2StatStrc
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
#ifndef D2_DEFINED_D2TileLibraryEntryStrc
#define D2_DEFINED_D2TileLibraryEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TileLibraryEntryStrc {
    int nDirection;
    uint16_t nRoofHeight;
    short nFlags;
    int nHeight;
    int nWidth;
    int nHeightToBottom;
    int nOrientation;
    int nIndex;
    int nSubIndex;
    int nFrame_Rarity;
    int transparentColorRGB24; // Transparent colour, RGB24
    BYTE abSubTileFlags[25]; // 25 subtile flag bytes (5x5); sSerializeTileSet copies them as 6 dwords + 1 byte from D2TileCmpTileSetStrc.abSubTileFlags; TileGetTileFlags returns this array.
    uint8_t field_0x41;
    short nTextureCacheIndex; // 1-based floor-texture cache slot, 0 = not cached.
    int field14_0x44;
    int dwBlockDataOffset; // Archive byte offset of tile block data; passed to D2FileSeekFile in AllocEntry
    int nBlockDataSize;
    int nSubTiles; // subtile record count; every tile renderer loops 0..nSubTiles over pSubTiles
    struct D2GroundSubTileStrc * pSubTiles; // subtile records (D2GroundSubTileStrc; the renderers index them by byte offset)
    char * szFilePath; // DT1 file path; AllocEntry passes it to CheckIfFileExists and reads nBlockDataSize bytes from it into pSubTiles
    struct D2LRUCacheNodeStrc * pLruNode; // sprite-cache LRU node; AllocEntry moves it to front, FreeEntry frees it
}; D2_PACKED_END
#endif // D2_DEFINED_D2TileLibraryEntryStrc
#ifndef D2_DEFINED_D2TimerArgStrc
#define D2_DEFINED_D2TimerArgStrc
struct D2TimerArgStrc {
    void * pTimerList; // Head of the timer node list, which FrreeTimer walks before it frees this struct.
    int nUnitGUID;
};
#endif // D2_DEFINED_D2TimerArgStrc
#ifndef D2_DEFINED_D2TxtLinkNodeStrc
#define D2_DEFINED_D2TxtLinkNodeStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2TxtLinkNodeStrc {
    char szText[32];
    int nLinkIndex;
    struct D2TxtLinkNodeStrc * pPrevious;
    struct D2TxtLinkNodeStrc * pNext;
}; D2_PACKED_END
#endif // D2_DEFINED_D2TxtLinkNodeStrc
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
#ifndef D2_DEFINED_D2UnitDataClientSide
#define D2_DEFINED_D2UnitDataClientSide
struct D2UnitDataClientSide {
    struct D2LightMapStrc * pLight; // Unit light map (freed in FreeAnyUnit)
    uint32_t dwStartLight; // Initial light radius (set by UNIT_SetLightRadiusX)
    int32_t nPaletteIndex; // Palette shift index
    uint8_t bUnitSfx; // True if SFX mode has been initialized for this unit
    uint8_t field_0xd;
    uint8_t field_0xe;
    uint8_t field_0xf;
    uint32_t nSfxMode; // Current animation mode for SFX playback
    struct D2SoundListNodeStrc * pUnitSfxData; // Linked list of sound sample data attached to unit
    uint32_t dwSfxTicks; // Tick count for general SFX timing
    uint32_t dwSfxAsyncTicks; // Tick count for async SFX (neutral sounds etc)
    uint32_t dwSfxStepTicks; // Tick count for footstep SFX timing
    BOOL bHasActiveSound; // True if unit currently has active sounds playing
    uint16_t nLastClickX; // Last click X coordinate
    uint16_t nLastClickY; // Last click Y coordinate
    struct D2CUnitEventStrc * pCUnitEventList; // Linked list of client unit events (state GFX callbacks)
};
#endif // D2_DEFINED_D2UnitDataClientSide
#ifndef D2_DEFINED_D2UnitDataServerSide
#define D2_DEFINED_D2UnitDataServerSide
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataServerSide {
    uint32_t dwInteractGUID; // GUID of the unit being interacted with (-1 = none)
    eD2UnitType dwInteractType; // eD2UnitType of the interacted unit (6 = none)
    uint8_t bInteracting; // 1 if currently interacting with an NPC/object
    uint8_t field_0x9;
    int16_t nEventSound; // event sound (timer update type) set by InitUpdateEventAttachEventSound, sent by SendSoundPacketToClient
    struct D2UnitStrc * pUpdateUnit; // Pointer to the unit being updated
    struct D2UnitQuestDataListStrc * pQuestEventList; // Linked list of quest event data attached to this unit
    uint8_t bSparkChest; // True if this is a sparkly chest
    uint8_t field_0x15;
    uint8_t field_0x16;
    uint8_t field_0x17;
    struct D2TimerArgStrc * pTimerArgs; // Timer arguments for object portals etc.
    struct SGAMEDATA * pGame; // Pointer to the game this unit belongs to
    uint8_t field_0x20;
    uint8_t field_0x21;
    uint8_t field_0x22;
    uint8_t field_0x23;
    uint8_t field_0x24;
    uint8_t field_0x25;
    uint8_t field_0x26;
    uint8_t field_0x27;
    uint8_t field_0x28;
    uint8_t field_0x29;
    uint8_t field_0x2a;
    uint8_t field_0x2b;
    struct D2SUnitEventStrc * pSrvUnitEventList; // server unit-event list (SUnitEvent.cpp), head = newest
}; D2_PACKED_END
#endif // D2_DEFINED_D2UnitDataServerSide
#ifndef D2_DEFINED_D2UnionData0x64
#define D2_DEFINED_D2UnionData0x64
union D2UnionData0x64 {
    D2UnitDataClientSide pClientSide;
    D2UnitDataServerSide pServerSide;
};
#endif // D2_DEFINED_D2UnionData0x64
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
#ifndef D2_DEFINED_D2UniqueNameTablesStrc
#define D2_DEFINED_D2UniqueNameTablesStrc
struct D2UniqueNameTablesStrc {
    uint16_t * apTable[4];
    int anSize[4];
};
#endif // D2_DEFINED_D2UniqueNameTablesStrc
#ifndef D2_DEFINED_D2UnitDataItemStrc
#define D2_DEFINED_D2UnitDataItemStrc
#pragma pack(push, 1)
struct D2UnitDataItemStrc {
    eD2ItemQuality eQuality; // Item quality (normal, magic, rare, unique, etc)
    D2SeedStrc sSeed; // Item seed for random generation
    int32_t nPlayerGUID; // GUID of player who owns this item, -1 if none
    int nModSeed; // Modifier seed for affixes
    eD2ItemCmd eItemCmd; // Current item command/action
    eD2ItemFlag dwItemFlags; // Item flags bitmask
    int nRealmData0;
    int nRealmData1;
    int nActionStamp; // Action timestamp
    int nFileIndex; // File/record index
    int nItemLevel; // Item level (ilvl)
    uint16_t wItemVersion; // Item version
    uint16_t wRarePrefix; // Rare name prefix index
    uint16_t wRareSuffix; // Rare name suffix index
    uint16_t wAutoMagic; // Automagic affix index
    uint16_t wMagicPrefix[3]; // Magic prefix indices (up to 3)
    uint16_t wMagicSuffix[3]; // Magic suffix indices (up to 3)
    eD2BodyLoc eBodyLoc; // Body location when equipped
    eInventoryPage ePage; // Current inventory page
    uint8_t eExchangePage; // Exchange/trade page
    uint8_t ePreviousPage; // Previous page before move
    uint8_t nEarLevel; // Ear level (for player ears)
    BYTE bVariant; // Item variant flag
    char szPlayerName[16]; // Player name (for ears/personalized items)
    int16_t wRuneWordIndex; // Runeword ID
    D2ItemInventoryNodeStrc sInvNode; // Socketed items inventory
};
#pragma pack(pop)
#endif // D2_DEFINED_D2UnitDataItemStrc
#ifndef D2_DEFINED_D2UnitDataMissileStrc
#define D2_DEFINED_D2UnitDataMissileStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitDataMissileStrc {
    int unk0x00; // Unknown dword 0
    int dwStreamMissileAndRange; // two int16: nStreamMissile, nStreamRange
    int16_t nActivateFrame; // Frame at which missile activates
    int16_t nSkillNo; // Skill ID that created this missile
    int16_t nSkillLevel; // Level of skill that created this missile
    int16_t nTotalFrames; // Total animation frames
    int16_t nCurrentFrame; // Current animation frame
    int16_t unk0x12;
    uint32_t dwMissileFlags; // Missile behavior flags
    eD2UnitType eOwnerType; // Unit type of the missile owner
    int32_t nOwnerGUID; // GUID of the owner unit, -1 if none
    eD2UnitType eTargetType; // Unit type of the target
    int32_t nTargetGUID; // GUID of the target unit
    int nHomeStatus; // Homing status
    int sCoords; // Target/origin coordinates (packed short x,y)
    struct D2MissileStreamStrc * pStream; // Unknown last field
}; D2_PACKED_END
#endif // D2_DEFINED_D2UnitDataMissileStrc
#ifndef D2_DEFINED_D2UnitDataObjectStrc
#define D2_DEFINED_D2UnitDataObjectStrc
struct D2UnitDataObjectStrc {
    struct D2ObjectsTxt * pTxtObjectsLine; // Pointer to Objects.txt record
    uint8_t nShrineId; // Shrine ID / interaction type; on a portal object it is the destination level id (DrawUnitUnderMouse passes it to GetLevelNameByLevelId)
    uint8_t nPortalFlags; // Portal flags, get/set in GetObjectPortalFlags/SetObjectPortalFlags
    uint8_t pad0x06; // Alignment padding before pTxtShrinesLine pointer
    uint8_t pad0x07; // Alignment padding before pTxtShrinesLine pointer
    struct D2ShrinesTxt * pTxtShrinesLine; // Pointer to Shrines.txt record
    int32_t nActivatingPlayerGUID; // Player GUID+1 who activated shrine (0=inactive). Set by OperateFuncActivateShrine, cleared by ObjmodeDeactivateShrine. Sent via 0x4D UnitCastSkill packet.
    int32_t unk0x10;
    int32_t unk0x14;
    int32_t nX; // Object X subtile coordinate, used in FindRoomBySubtileCoordinates
    int32_t nY; // Object Y subtile coordinate, used in FindRoomBySubtileCoordinates
    int32_t nLinkedPortalX; // X position of linked portal exit. Set by LinkPortalCoords from pUnit2->nPosX.
    int32_t nLinkedPortalY; // Y position of linked portal exit. Set by LinkPortalCoords from pUnit2->nPosY.
    char szOwnerName[16]; // Owner name, set by SetObjectDataOwnerName, 16 chars max
};
#endif // D2_DEFINED_D2UnitDataObjectStrc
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
#ifndef D2_DEFINED_D2UnitFindDataStrc
#define D2_DEFINED_D2UnitFindDataStrc
struct D2UnitFindDataStrc {
    struct D2PoolManagerStrc * pMemory;
    struct D2UnitFindsStrc * pUnitsArray;
    struct D2RoomStrc * pRoom;
    int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitFindArgStrc *);
    struct D2UnitFindArgStrc * pUnitFindArg;
    int nFlags;
    int nCountedUnits;
    int nUnitFindsSize;
    int nX;
    int nY;
    int nDistance;
};
#endif // D2_DEFINED_D2UnitFindDataStrc
#ifndef D2_DEFINED_D2UnitFindsStrc
#define D2_DEFINED_D2UnitFindsStrc
struct D2UnitFindsStrc {
    struct D2UnitStrc * aFoundUnitsList[15];
};
#endif // D2_DEFINED_D2UnitFindsStrc
#ifndef D2_DEFINED_D2UnitStatDiminishedEntryStrc
#define D2_DEFINED_D2UnitStatDiminishedEntryStrc
D2_PACKED_BEGIN struct __attribute__((packed)) D2UnitStatDiminishedEntryStrc {
    int nDiminishedFlag; // 1 = apply diminished formula, 0 = pass through
    int nBaseOffset; // Base value for diminishing returns formula
    eD2UnitStat eStat; // Stat enum queried via ITEM_GetMinimalStatValueShifted
}; D2_PACKED_END
#endif // D2_DEFINED_D2UnitStatDiminishedEntryStrc
#ifndef D2_DEFINED_D2UnkOutdoorStrc
#define D2_DEFINED_D2UnkOutdoorStrc
struct D2UnkOutdoorStrc {
    struct D2DrlgLevelStrc * pLevel;
    struct D2DrlgGridStrc * pCoordsGrid; // Pointer into pDrlgLevelData (bounds/coord grid)
    struct D2DrlgGridStrc * pPrimaryFloorGrid; // Pointer into pDrlgLevelData (primary floor grid)
    struct D2DrlgGridStrc * pWallGrid; // Pointer into pDrlgLevelData (wall/collision grid)
    int nLevelPrestId; // Base preset ID for border lookups
    int nPrevBorderPresetId; // Previous border preset index to avoid repeats; init -1, max 0x3E
    int nLvlSubId;
    BOOL (__fastcall *pfnIsPresetFree)(struct D2DrlgLevelStrc *, int32_t, int32_t); // Callback: test if grid cell preset slot is free (IsGridCellPresetFree)
    BOOL (__fastcall *pfnTestPreset)(struct D2DrlgLevelStrc *, int32_t, int32_t, int32_t, int32_t, int32_t);
    BOOL (__fastcall *pfnValidateBorderCell)(struct D2DrlgLevelStrc *, int32_t, int32_t, int32_t, int32_t, uint32_t);
    int32_t (__fastcall *pfnGetBorderPreset)(struct D2DrlgLevelStrc *, int32_t, int32_t);
    void (__fastcall *pfnAlterAdjacentCells)(struct D2DrlgLevelStrc *, int32_t, int32_t);
    void (__fastcall *pfnSetBlankCell)(struct D2DrlgLevelStrc *, int32_t, int32_t);
    void (__fastcall *pfnSpawnPreset)(struct D2DrlgLevelStrc *, int, int, int, int, int);
};
#endif // D2_DEFINED_D2UnkOutdoorStrc
#ifndef D2_DEFINED_D2WaypointStrc
#define D2_DEFINED_D2WaypointStrc
struct D2WaypointStrc {
    uint16_t nSignature; // valid signatures are 0x102(default), 0 and 0x101
    uint16_t aWaypointBits[7];
};
#endif // D2_DEFINED_D2WaypointStrc

// Functions
namespace D2Common {
BOOL __stdcall ProcessSetItemEquip(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t nEquipMode, int32_t bUpdateStates);
} // namespace D2Common
namespace D2Common::Chat {
struct D2HoverTextStrc * __stdcall Alloc(struct D2PoolManagerStrc * pMemory, char * szMessage, int32_t nDuration);
void __stdcall Free(struct D2PoolManagerStrc * pMemory, struct D2HoverTextStrc * pHoverText);
int32_t __stdcall GetExpireFrame(struct D2HoverTextStrc * pHover);
void __stdcall TextCopyHoverMessageString(struct D2HoverTextStrc * pHover, char * szMessageOut);
void * __stdcall HoverTextGetTextLineList(struct D2HoverTextStrc * pHover);
void __stdcall HoverTextSetTextLineList(struct D2HoverTextStrc * pHoverText, void * pTextLineList);
uint8_t __stdcall GetLanguageCode(struct D2HoverTextStrc * pHoverText);
void __stdcall SetLanguageCode(struct D2HoverTextStrc * pHover, uint8_t nLanguageCode);
} // namespace D2Common::Chat
namespace D2Common::Chat::Ignorelist {
void __stdcall Shutdown();
void __stdcall InitIgnorelist();
::IgnoreList * __stdcall GetIgnorelist();
// Null stub for ignore list initialization - called during client mode init
void __stdcall Init7();
} // namespace D2Common::Chat::Ignorelist
namespace D2Common::Chat::Ignorelist::MappingEntryNode {
::MappingEntryNode * __thiscall ScalarDeletingDestructor(::MappingEntryNode * pThis, uint32_t dwFlags);
} // namespace D2Common::Chat::Ignorelist::MappingEntryNode
namespace D2Common::Chat::Ignorelist::StringEntryNode {
::StringEntryNode * __thiscall ScalarDeletingDestructor(::StringEntryNode * pThis, uint32_t dwFlags);
} // namespace D2Common::Chat::Ignorelist::StringEntryNode
namespace D2Common::Collision {
struct D2RoomStrc * __fastcall DungeonFindRoomGame(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
int32_t __stdcall GetDistanceBetweenUnits(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __stdcall GetCollisionDistance(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget);
int32_t __stdcall GetDistanceToXY(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
uint32_t __stdcall IsUnitInRange(struct D2UnitStrc * pUnit, int * pnPosition, int32_t nRange);
struct D2UnitStrc * __stdcall CallCollisionFunc(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, fpMissileSrvDoFuncData pfnFilter, void * pContext, int32_t nWidth);
eCollisionFlags __stdcall CheckCollisionBlockPlayerMissile(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eCollisionFlags eCollisionFlag);
void __stdcall AddCollision(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eCollisionFlags eCollisionFlag);
void __stdcall RemoveCollision(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t eCollisionFlag);
eCollisionFlags __stdcall CheckCollisionVector(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, uint32_t nVectorX, uint32_t nVectorY, int32_t eCollisionFlag);
eCollisionFlags __stdcall CheckCollisionBlockAllType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
int32_t __stdcall CheckCollisionBlockPlayerType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
eCollisionFlags __stdcall CheckCollisionBlockAllWidth(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
BOOL __stdcall TestCollision(struct D2RoomStrc * pRoom, POINT * nIterY, POINT * pPoint2, int32_t eCollisionFlag);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithMaxDistance(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, BOOL bAllowNeighboorRooms, int32_t nMaxDistance);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithNeighboorRooms(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, BOOL bAllowNeighboorRooms);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithIncrementValue(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, int32_t nPosIncrementValue);
struct D2RoomStrc * __stdcall GetFreeCoordinatesWithFieldCoords(struct D2RoomStrc * pRoom, POINT * pPoint, POINT * pFieldCoords, int32_t nUnitSize, int32_t eCollisionFlag, int32_t eCollisionFlagField, BOOL bAllowNeighboorRooms);
void __fastcall FindFreeCoordSpiral(struct D2RoomStrc * pRoom, POINT * pPoint, int32_t nUnitSize, int32_t eCollisionFlag, struct D2RoomStrc * * ppRoom);
void __stdcall AddCollisionWidth(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
void __stdcall AddCollisionType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
void __stdcall RemoveCollisionWidth(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionUnitSize nWidth, int32_t eCollisionFlag);
void __stdcall RemoveCollisionType(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, eD2CollisionShapeType nType, int32_t eCollisionFlag);
} // namespace D2Common::Collision
namespace D2Common::COMPOSIT::Composit {
uint32_t __stdcall GetWeaponClassWithTransform(struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory, uint32_t * pnWeaponClassIndex, int32_t nMode, int32_t bIgnoreTransform);
BOOL __stdcall DoesBodyHaveAppearanceColors(int32_t nBodyIndex);
BOOL __stdcall HasWeaponDrawn(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetBodyPartTransform(eD2BodyLocDWORD nBodyIndex, uint8_t * pbyTransforms);
void __stdcall GetCofPathWithTransform(struct D2UnitStrc * pUnit, LPSTR szText, int * pnWeaponClass, int32_t bBuildFullPath, uint32_t bSpecialHandling, struct D2InventoryStrc * pInventory, uint32_t nModeOverride);
} // namespace D2Common::COMPOSIT::Composit
namespace D2Common::DATATBLS::ArenaTbls {
struct D2ArenaTxt * __fastcall GetArenaTxtRecord(int32_t nArenaType);
uint32_t __fastcall GetClassFromCharTemplateTxt(int32_t nTemplate, int32_t nLevel);
} // namespace D2Common::DATATBLS::ArenaTbls
namespace D2Common::DATATBLS::BeltsTbls {
void __stdcall GetBeltsLine(int32_t nIndex, int32_t bHigherRes, struct D2BeltsTxt * pRecord);
void __stdcall GetInvRectFromBeltsTxt(int32_t nIndex, int32_t bHigherRes, int32_t * pInvRect, int32_t nBoxId);
} // namespace D2Common::DATATBLS::BeltsTbls
namespace D2Common::DATATBLS::DataTbls {
__attribute__((noinline)) inline struct D2StatesTxt * __fastcall StatesGetLine(eD2States eState);
__attribute__((noinline)) inline int32_t __fastcall D2ApplyPercent(int32_t nValue, int32_t nPercent, int32_t n100Percent);
inline struct D2CharStatsTxt * __fastcall InvGetCharStatsTxtLine(int32_t nClassId);
inline int32_t __fastcall GetSkillParam4(eD2Skills eSkill);
DWORD __stdcall ExperienceGetLineLevel(int32_t ePlayerClass, int32_t nLevel);
// Returns experience.txt row 0 (the MaxLvl row) Class[ePlayerClass], falling back to Class[0] outside 0..6.
int32_t __stdcall ExperienceGetMaxLevel(int32_t ePlayerClass);
int __stdcall GetLevelFromExperience(int32_t ePlayerClass, uint32_t nExperience);
struct D2DifficultyLevelsTxt * __stdcall GetDifficultyLevels(int32_t nDifficulty);
void __stdcall SgtDataTableSetupIfUseTxt(int32_t nMode);
DWORD __stdcall ExperienceGetExpRatio(int32_t nLevel);
void __stdcall FreeTables();
void __stdcall InitTxtFiles(struct D2PoolManagerStrc * pMemory, int32_t nZero2, int32_t bGametypeIsOBNetHost);
} // namespace D2Common::DATATBLS::DataTbls
namespace D2Common::DATATBLS::ItemStats {
__attribute__((noinline)) inline struct D2ItemStatCostTxt * __fastcall ItemStatCostGetLine(eD2UnitStat eUnitStat);
void __stdcall SetState(struct D2UnitStrc * pUnit, eD2States eState, int32_t bSet);
BOOL __stdcall StatsGetState(struct D2UnitStrc * pUnit, eD2States eState);
void __stdcall D2StatesTogglegfx(struct D2UnitStrc * pUnit, int32_t nStateId, int32_t bSet);
void __stdcall StatesClearGfxFlags(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasAnyGfxFlag(struct D2UnitStrc * pUnit);
int * __stdcall StatesAssertGetGfxFlags(struct D2UnitStrc * pUnit);
void __stdcall StatesFilterStatesByContext(struct D2UnitStrc * pUnit, int32_t bIsBoss);
int * __stdcall UnitGetStateListStateFlagsThunk(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray1(eD2States eState);
BOOL __stdcall StatesHasAuraFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasPgsvFlagState(struct D2UnitStrc * pUnit);
void __stdcall StatesMovePgsvToGfx(struct D2UnitStrc * pUnit);
int __stdcall StatesHasHideFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasActiveFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRemHitFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasDamBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasDamRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasAttBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasAttRedFlagState(struct D2UnitStrc * pUnit);
// Returns (pUnit->eUnitFlagsEx >> 3) & 1, the UNITFLAGEX_ISSHAPESHIFTED bit; 0 for a NULL unit.
BOOL __stdcall UnitsIsShapeshifted(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray11(eD2States eState);
uint32_t __stdcall CheckStateFlagArray12(uint32_t nStateId);
uint32_t __stdcall StatesDoesStateStayOnDeath(struct D2UnitStrc * pUnit, int nStateId);
BOOL __stdcall StatesHasArmBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRfBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRcBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRlBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRpBlueFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasArmRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRfRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRcRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRlRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasRpRedFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasExpFlagState(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckStateFlagArray30(uint32_t nStateId);
BOOL __stdcall StatesHasShatterFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasLifeFlagState(struct D2UnitStrc * pUnit);
int __stdcall StatesHasUdeadFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall StatesHasGreenFlagState(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckUnitHasStateFlagIndex(struct D2UnitStrc * pUnit, uint32_t nFlagArrayIdx);
} // namespace D2Common::DATATBLS::ItemStats
namespace D2Common::DATATBLS::ItemTbls {
__attribute__((noinline)) inline struct D2SetsTxt * __fastcall GetSetsLine(int32_t nSetId);
__attribute__((noinline)) inline struct D2SetItemsTxt * __fastcall GetSetItemsLine(int32_t nSetItemId);
inline struct D2UniqueItemsTxt * __fastcall InvGetUniqueItemsTxtLine(int32_t nFileIndex);
struct D2ItemsTableStrc * __stdcall ItemsGetSize();
uint32_t __stdcall MapOldItemIndexToCurrent(int32_t nOldItemIndex);
struct D2ItemsTxt * __stdcall ItemsGetLine(uint32_t nItemClassId);
struct D2ItemsTxt * __stdcall ConvertItemCodeToClassIdAndGetItemsTxtLine(uint32_t dwItemCode, int * pClassId);
int32_t __stdcall ItemsConvertItemCodeToItemClassId(uint32_t szTag);
struct D2MagicAffixTableStrc * __stdcall MagicAffixesGetTableInfo();
struct D2MagicAffixTxt * __stdcall MagicaffixesGetLine(int32_t nAffixIndex);
struct D2RareAffixTableStrc * __stdcall RareAffixesGetTableInfo();
// Returns rare affix group line for given 1-based index (72 bytes/entry). Used for rare item name generation (GetItemName).
struct D2RareAffixTxt * __stdcall RareAffixesGetLine(int32_t nIndex);
// Returns pointer to nTxtQualityItemsSize global. Used for unique/set item lookup.
struct D2QualityItemsTableStrc * __stdcall QualityItemsGetTableInfo();
// Returns D2QualityItemsTxt* for given index. Used for unique/set item table lookup.
struct D2QualityItemsTxt * __stdcall QualityItemsGetLine(int32_t nIndex);
// Returns gem/rune table line for given index (192 bytes/entry). Used for socketed item property application.
struct D2GemsTxt * __stdcall GemsGetLine(int32_t nIndex);
// Returns the books.txt table record - the 8 bytes holding {nSize, pTable}, not a lone int.
struct D2BooksTableStrc * __stdcall BooksGetTableInfo();
// Returns book table line for given index (32 bytes/entry). Used for scroll/book skill ID lookup.
struct D2BooksTxt * __stdcall BooksGetLine(int32_t nIndex);
// Returns pointer to nTxtLowQualityItemsSize global. Used for crude/damaged quality item lookup.
struct D2LowQualityItemsTableStrc * __stdcall LowQualityItemsGetTableInfo();
// Returns low quality item table line for given index (34 bytes/entry). Used for crude/damaged quality application.
struct D2LowQualityItemsTxt * __stdcall LowQualityItemsGetLine(int32_t nIndex);
struct D2ItemRatioTxt * __stdcall QualityRatioGetLine(uint32_t nItemClassId, uint32_t dwUnused, uint16_t nQualityTier);
struct D2GambleTableStrc * __stdcall GetGambleTableSize();
void __stdcall CopyRunewordRecord(int32_t nRunewordId, char * pSourceRecord);
} // namespace D2Common::DATATBLS::ItemTbls
namespace D2Common::DATATBLS::LvlTbls {
struct D2LevelsTxt * __stdcall LevelsGetLine(eD2LevelId eLevel);
uint8_t __stdcall LevelCanHaveRain(eD2LevelId eLevel);
uint8_t __stdcall GetNoPer(uint32_t nLevelId);
uint8_t __stdcall LevelCanHaveMud(eD2LevelId eLevel);
int32_t __stdcall LevelsGetMonLvlForDifficulty(eD2LevelId eLevel, eD2Difficulty nDifficulty, BOOL bIsExpansion);
struct D2LevelDefsTxt * __fastcall LevelDefsGetLine(eD2LevelId eLevel);
BOOL __stdcall LvlTypesCheckIfTypeIsAssignedToAct(int32_t nLvlTypeId, char nAct);
void __stdcall GetLvlTypeFilename(int32_t nLvlType, int32_t nFileIndex, uint8_t * szFilename);
int32_t __fastcall GetRandomCellNo(int32_t nLevelType, int32_t nOrientation, int32_t nIndex, int32_t nSubIndex);
} // namespace D2Common::DATATBLS::LvlTbls
namespace D2Common::DATATBLS::MissileTbls {
__attribute__((noinline)) inline struct D2MissilesTxt * __fastcall GetMissleById(int32_t nMissileId);
int32_t __stdcall CalcVelocity(int32_t nMissileId, int32_t nLevel);
} // namespace D2Common::DATATBLS::MissileTbls
namespace D2Common::DATATBLS::MonsterTbls {
__attribute__((noinline)) inline struct D2MonStatsTxt * __fastcall MonStatsGetLine(int32_t nMonStatsId);
__attribute__((noinline)) inline struct D2MonStats2Txt * __fastcall MonStatsGetMonStats2(int32_t nClassId);
inline BOOL __fastcall MonStatsGetFlagsByBitOffset(int32_t nMonStatsId, TxtMonStatsField0x0c nBitOffset);
__attribute__((noinline)) inline int32_t __fastcall MonStatsGetBaseId(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline BOOL __fastcall MonStatsMonStats2GetFlagsByBitOffset(int32_t nMonStatsId, TXTMonStats2Field0x04DWORD nBitOffset);
__attribute__((noinline)) inline int32_t __fastcall CheckClassId(int32_t nClassId);
inline uint32_t __fastcall GetSomeMonsterStatFlag(int32_t nMonsterClassId, uint32_t nStatBitIndex);
inline int32_t __fastcall CheckMonStatId(int32_t nMonStatsId);
int32_t __stdcall GetUpgradeDataByMonStatsId(int32_t nMonStatsId, uint32_t * pnMaxChainId, int32_t * pnChainId);
BOOL __stdcall CalcLevelScaledStats(int32_t nMonStatsId, int32_t bIsChampion, uint32_t nDifficultyIdx, int32_t nMonLevel, uint32_t nStatFlags, struct D2MonStatsInitStrc * pOutStats);
uint16_t * __fastcall GetRandomUniquePrefix2(struct D2UnitStrc * pUnit);
uint16_t * __fastcall GetRandomUniqueSuffix(struct D2UnitStrc * pUnit);
uint16_t * __fastcall GetRandomUniqueAppelation(struct D2UnitStrc * pUnit);
struct D2ParsedTreasureClassStrc * __stdcall TcGetParsedTreasureClassByLevel(uint16_t nTreasureClassId, int32_t nLevel);
struct D2ParsedTreasureClassStrc * __stdcall GetChestTreasureClass(int32_t nDifficulty, int32_t nAct, int32_t nTier);
struct D2SuperUniquesTxt * __stdcall SuperUniquesGetLine(int32_t nSuperUnique);
int32_t __stdcall GetSuperUniquesTxtCount();
struct D2HirelingTxt * __stdcall GetHirelingText(int32_t bIsExpansion, int32_t nHirelingId, int32_t nLevel);
struct D2HirelingTxt * __stdcall GetHirelingEntry(int32_t bIsExpansion, int32_t nNpcClassId, int32_t nDifficulty, struct D2HirelingTxt * pPrevEntry);
struct D2HirelingTxt * __stdcall GetHirelingDataTable(int32_t nVersion, int32_t nAct, int32_t nDifficulty, struct D2HirelingTxt * pHirelingTxt);
struct D2MonSoundsTxt * __stdcall TxtGetMonSoundsLine(int32_t nSoundId);
struct D2MonSoundsTxt * __stdcall GetMonSoundsTxtRecord(int32_t nMonStatsId);
int32_t __stdcall MapSuperUniqueId(int32_t nType, int32_t nSuperUniqueId);
} // namespace D2Common::DATATBLS::MonsterTbls
namespace D2Common::DATATBLS::ObjectTbls {
struct D2ObjectsTxt * __stdcall ObjectsGetLine(int32_t nClassId);
// Returns the D2ObjGroupTxt record at the given index, or NULL if the index is out of range (>= nTxtObjGroupSize).
struct D2ObjGroupTxt * __stdcall GetObjGroupTxtRecord(int32_t nIndex);
struct D2ShrinesTxt * __stdcall ShrinesGetLine(int32_t nShrineId);
int32_t __stdcall GetShrinesSize();
} // namespace D2Common::DATATBLS::ObjectTbls
namespace D2Common::DATATBLS::OverlayTbls {
int32_t __stdcall Get1ofN(int32_t nOverlayId);
uint32_t __stdcall GetComponentsData(struct D2UnitStrc * pUnit, uint32_t nIndex);
uint32_t __stdcall MonsterGetComponentOverlay(struct D2UnitStrc * pUnit, uint32_t nComponentIdx, uint32_t nVariantIdx);
uint32_t __stdcall GetMonsterComponentOverlay(int32_t nMonStatId, uint32_t nComponentIdx, uint32_t nVariantIdx);
} // namespace D2Common::DATATBLS::OverlayTbls
namespace D2Common::DATATBLS::TokTbls {
struct D2PlrTypeModeTxt * __stdcall TxtGetPlrTypeModeLine(uint32_t nMode, int32_t nModeIndex);
struct D2MonModeTxt * __stdcall TxtGetMonModeLine(uint32_t nId, int32_t nModeIndex);
struct D2ObjTypeTxt * __stdcall TxtGetObjTypeModeLine(uint32_t nId, int32_t nModeIndex);
struct D2CompositTxt * __stdcall TxtCompositGetLine(int32_t nId);
struct D2ArmTypeTxt * __stdcall TxtGetArmTypeLine(int32_t nId);
void __stdcall GetInvDimensions(int32_t neInventoryPage, int32_t nScreenMode, struct D2InventoryScreenCoordinates * pOutput);
void __stdcall GetGridDimensions(int32_t neInventoryPage, int32_t nScreenMode, struct D2GridScreenCoordinates * pOutput);
void __stdcall GetBodyDimensions(int32_t neInventoryPage, int32_t nScreenMode, struct D2InventoryEntryStrc * pOutput, eInventoryBodyLoc eBodyLoc);
} // namespace D2Common::DATATBLS::TokTbls
namespace D2Common::Drlg {
void __fastcall PlayerSetSkillHitFlagAndStoreTarget(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nUnitType, int32_t nUid);
int32_t __stdcall LevelDefsGetLevelType(eD2LevelId eLevel);
eAct __stdcall GetActNoFromLevelNumber(eD2LevelId eLevel);
int32_t __stdcall LevelDefsGetSaveMonsters(eD2LevelId eLevel);
int32_t __stdcall LevelDefsGetLOSDraw(eD2LevelId eLevel);
void __stdcall CheckAll(struct D2DrlgWallLayerGridsStrc * pWallLayerGrids, struct D2LvlSubTxt * pSubTxt);
BOOL __fastcall LevelDataEntry(struct D2DrlgLevelPlacementStrc * pLevelPlacement);
} // namespace D2Common::Drlg
namespace D2Common::Drlg::Preset {
// Deep-copies a preset unit's D2MapAIStrc path (8-byte header + nSize*12-byte D2PathPosStrc).
struct D2MapAIStrc * __fastcall CopyMapAI(struct D2PoolManagerStrc * pMemory, struct D2MapAIStrc * pSrcMapAI);
struct D2MapAIStrc * __fastcall TransferMapAI(struct D2MapAIStrc * * ppSrcMapAI, struct D2MapAIStrc * * ppDstMapAI);
void __fastcall FreeSpawnPointList(struct D2PoolManagerStrc * pMemory, struct D2MapAIStrc * pMapAI);
} // namespace D2Common::Drlg::Preset
namespace D2Common::Drlg::Transform {
void __stdcall CoordsMapToScreen(int32_t * pX, int32_t * pY);
void __stdcall MapWorldToScreenCoords(int32_t * pX, int32_t * pY);
void __stdcall CoordsMiniMapToScreen(int32_t * pX, int32_t * pY);
void __stdcall OrthToIsoCoordsDiv160(int32_t nX, int32_t nY, int32_t * pX, int32_t * pY);
void __stdcall OrthToIsoCoordsDiv32(int32_t nX, int32_t nY, int32_t * pX, int32_t * pY);
void __stdcall ScreenToWorldShift5(int32_t * pX, int32_t * pY);
void __stdcall CoordsRoomToWorld(int32_t * pX, int32_t * pY);
} // namespace D2Common::Drlg::Transform
namespace D2Common::DUNGEON::Dungeon {
// Allocates D2DrlgActStrc, fills core fields, allocates DRLG act misc (server/client path), allocates environment, and initializes tile cache.
struct D2DrlgActStrc * __stdcall AllocAct(BYTE nActNo, int32_t dwInitSeed, BOOL bClientSide, ::SGAMEDATA * pGame, BYTE nDifficulty, struct D2PoolManagerStrc * pMemory, eD2LevelId eLevel, fAutoMap pfAutoMap, fTownAutoMap pfTownAutoMap);
struct D2UnitStrc * __stdcall TakeStairsInternal(struct D2RoomStrc * pRoom, eD2LevelId eLevelId, struct D2LvlWarpTxt * * ppRoomEx);
// Returns the D2LvlWarpTxt record of the warp node whose Id matches the warp unit's class id, or NULL if the node is disabled.
struct D2LvlWarpTxt * __stdcall GetLvlWarpTxtForWarpUnit(struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
struct D2DrlgTileDataStrc * __stdcall DrlgRoomGetFloorTilesFromRoom(struct D2RoomStrc * pRoom, int * pFloorCount);
struct D2DrlgTileDataStrc * __stdcall DrlgRoomGetWallTilesFromRoom(struct D2RoomStrc * pRoom, int * pWallCount);
struct D2DrlgTileDataStrc * __stdcall DrlgRoomGetRoofTilesFromRoom(struct D2RoomStrc * pRoom, int * pRoofCount);
struct D2DrlgTileDataStrc * __stdcall GetTileDataFromAct(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgRoomGetRoomCoordinates(struct D2RoomStrc * pRoom, struct D2DrlgRoomCoordsStrc * pCoords);
void __stdcall DrlgRoomGetAdjacentRoomsList(struct D2RoomStrc * pRoom, struct D2RoomStrc * * * pppRoomList, int * pNumRooms);
void __stdcall CallRoomCallback(struct D2RoomStrc * pRoom, ROOMCALLBACKFN pfnRoomCallback, void * pArgs);
int32_t * __stdcall DrlgRoomGetMinimapRect(struct D2RoomStrc * pRoom, int32_t * pRect);
void __stdcall GetRGBIntensityFromRoom(struct D2RoomStrc * pRoom, char * nIntensity, char * nRed, char * nGreen, char * nBlue);
struct D2RoomStrc * __stdcall FindRoomBySubtileCoordinates(struct D2DrlgActStrc * pDrlgAct, int32_t nX, int32_t nY);
struct D2RoomStrc * __stdcall FindActSpawnLocation(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nSpawnTypeOrMode, int * pX, int * pY);
struct D2UnitStrc * __stdcall DrlgRoomGetFirstUnitInRoom(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomIncreaseAlliedCount(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomDecreaseAlliedCount(struct D2RoomStrc * pRoom);
struct D2PresetUnitStrc * __stdcall GetPresetUnitsFromRoom(struct D2RoomStrc * pRoom);
void __stdcall AddRoomData(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nX, int32_t nY, struct D2RoomStrc * pRoomCache);
void __stdcall RemoveRoomData(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nX, int32_t nY, struct D2RoomStrc * pRoom);
// Extracts RoomEx pointers from two D2RoomStrc and calls DrlgRoomExSwapActiveRoomEx. Used when a client transitions between rooms to swap active room data.
void __stdcall DrlgRoomSwapRoomDataForRoomEx(struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
// Tail-calls DrlgRoomExGetRoomByCoords (D2RoomStrc*) as its final statement, dropping the result.
struct D2RoomStrc * __stdcall DrlgRoomGetRoomFromActAndCoord(struct D2DrlgActStrc * pDrlgAct, int32_t nX, int32_t nY);
struct D2RoomStrc * __stdcall DrlgRoomGetRoomFromAct(struct D2DrlgActStrc * pDrlgAct);
eD2LevelId __stdcall DrlgRoomGetLevelIdFromRoom(struct D2RoomStrc * pRoom);
eD2LevelId __stdcall GetWarpDestinationLevel(struct D2RoomStrc * pRoom, eD2LevelId eLevel);
eD2LevelId __stdcall GetLevelIdFromPopulatedRoom(struct D2RoomStrc * pRoom);
BOOL __stdcall HasWaypoint(struct D2RoomStrc * pRoom);
void __stdcall AllocDrlgDelete(struct D2RoomStrc * pRoom, eD2UnitType eUnitType, int32_t nUnitGUID);
void __stdcall DrlgRoomFreeDrlgDelete(struct D2RoomStrc * pRoom);
struct D2DrlgDeleteStrc * __stdcall GetDrlgDeleteFromRoom(struct D2RoomStrc * pRoom);
BOOL __stdcall DrlgRoomTestRoomCanUntile(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
BOOL __stdcall DrlgRoomAreAllNearRoomsActive(struct D2RoomStrc * pRoom);
int32_t __stdcall DrlgRoomIsUnitInactiveProcessed(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomSetUnitInactiveProcessed(struct D2RoomStrc * pRoom, BOOL bSet);
void __stdcall DrlgRoomAddClientToRoom(struct D2RoomStrc * pRoom, struct D2ClientStrc * nClientId);
void __stdcall DrlgRoomRemoveClientFromRoom(struct D2RoomStrc * pRoom, struct D2ClientStrc * nClientId);
int32_t __stdcall DrlgRoomGetIdleTicks(struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomRemoveRoomFromAct(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
void __stdcall DrlgRoomSwapActiveRoomExBetweenLevels(struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
void __stdcall FreeDungeons(struct D2DrlgActStrc * pDrlgAct);
// Tail-calls CheckLOSDraw (uint32_t) as its final statement, dropping the result. The null-pRoom early-out has no computed value (don't-care on that path only).
uint32_t __stdcall DrlgRoomCheckLOSDraw(struct D2RoomStrc * pRoom);
struct D2DrlgStrc * __stdcall GetDrlgFromAct(struct D2DrlgActStrc * pDrlgAct);
int32_t __stdcall GetInitSeedFromAct(struct D2DrlgActStrc * pDrlgAct);
struct D2RoomExStrc * __fastcall GetRoomExFromRoom(struct D2RoomStrc * pRoom);
BOOL __stdcall IsTownLevelId(int32_t nLevelId);
BOOL __stdcall DrlgRoomIsRoomInTown(struct D2RoomStrc * pRoom);
int32_t __stdcall ReturnFalseForRoom(struct D2RoomStrc * pRoom);
eD2LevelId __stdcall GetTownLevelIdFromActNo(uint8_t nAct);
BOOL __stdcall DrlgRoomHasOutdoorBorder(struct D2RoomStrc * pRoom);
int32_t __stdcall GetNumberOfPopulatedRoomsInLevel(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel);
struct D2DrlgLevelWarpCoordinatesStrc * __stdcall GetWarpCoordinatesFromRoom(struct D2RoomStrc * pRoom);
void __stdcall UpdateWarpRoomSelect(struct D2RoomStrc * pRoom, eD2LevelId eLevel);
void __stdcall UpdateWarpRoomDeselect(struct D2RoomStrc * pRoom, eD2LevelId eLevel);
void __stdcall UpdatePops(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, BOOL bOtherRoom);
struct D2RoomCoordListStrc * __stdcall DrlgRoomGetCoordListFromSubtilePos(struct D2RoomStrc * pRoom, int32_t nSubtileX, int32_t nSubtileY);
struct D2RoomCoordListStrc * __stdcall GetCoordList(struct D2RoomStrc * pRoom);
int32_t __stdcall GetPortalFlagFromLevelId(eD2LevelId eLevel);
eD2LevelId __stdcall GetTownLevelIdFromAct(struct D2DrlgActStrc * pDrlgAct);
eD2LevelId __stdcall GetHoradricStaffTombLevelId(struct D2DrlgActStrc * pDrlgAct);
void __stdcall ToggleHasPortalFlagRoom(struct D2RoomStrc * pRoom, BOOL bReset);
void __stdcall AnimateTiles(struct D2RoomStrc * pRoom);
void __stdcall InitRoomTileAnimation(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom, struct D2RoomStrc * pRoom2);
void __stdcall SetActCallbackFunc(struct D2DrlgActStrc * pDrlgAct, ::ACTCALLBACKFN pFunc);
void __stdcall SaveKilledUnitGUID(struct D2RoomStrc * pRoom, int32_t nUnitGUID);
void __stdcall FreeAct(struct D2DrlgActStrc * pDrlgAct);
struct D2RoomStrc * __stdcall SpawnUnit(struct D2DrlgActStrc * pDrlgAct, eD2LevelId eLevel, int32_t nSpawnTypeOrMode, int * pnSpawnX, int * pnSpawnY, uint32_t nUnitSize);
int32_t __stdcall GetGridIndex(struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
void __stdcall DrlgRoomExUpdateClientRoomExActivation(struct D2DrlgStrc * pDrlg);
} // namespace D2Common::DUNGEON::Dungeon
namespace D2Common::Environment {
BOOL __stdcall DrlgEnvUpdatePeriodOfDay(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom);
BOOL __stdcall DrlgEnvUpdateCycleIndex(struct D2DrlgActStrc * pDrlgAct, int32_t nActNo);
void __stdcall DrlgEnvGetLightColorFromAct(struct D2DrlgActStrc * pDrlgAct, uint8_t * nRed, uint8_t * nGreen, uint8_t * nBlue);
int32_t __stdcall DrlgEnvGetIntensityFromAct(struct D2DrlgActStrc * pDrlgAct);
int32_t __stdcall DrlgEnvGetPeriodOfDayFromAct(struct D2DrlgActStrc * pDrlgAct, int32_t * pBaseTime);
int32_t __stdcall DrlgEnvGetCycleIndexFromAct(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgEnvInitEnvironment(struct D2DrlgActStrc * pDrlgAct, struct D2RoomStrc * pRoom, int32_t nIndex, int32_t nAngle, BOOL bEclipse);
void __stdcall DrlgEnvGetCycleIndexTicksEclipseFromAct(struct D2DrlgActStrc * pDrlgAct, int * pTimeIndex, int * pTicks, BOOL * pEclipse);
void __stdcall DrlgEnvTaintedSunBegin(struct D2DrlgActStrc * pDrlgAct);
void __stdcall DrlgEnvTaintedSunEnd(struct D2DrlgActStrc * pDrlgAct);
} // namespace D2Common::Environment
namespace D2Common::INVENTORY::Inventory {
struct D2InventoryStrc * __stdcall CreatePlayerInventory(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
void __stdcall FreeInventory(struct D2InventoryStrc * pInventory);
BOOL __stdcall CheckDoItemBelongToInventory(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall RemoveItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
BOOL __stdcall PutItemInInventory(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, uint32_t dwUnused);
struct D2UnitStrc * __stdcall GetFirstItem(struct D2InventoryStrc * pInventory);
int __stdcall FindItemGridPosition(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t eInvPage, int * ppnOutX, int * pnOutY, uint8_t byPage);
BOOL __stdcall AutoPlaceItemInGrid(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t eInvPage, int32_t nGridX, uint8_t nPage, char * szFile, int32_t nLine);
BOOL __stdcall CheckGridCollisions(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t nGridX, int32_t nGridY, int32_t eInvPage, struct D2UnitStrc * * ppCollidedItemOut, int * pnCollidingItemCount, uint8_t nPage);
BOOL __stdcall CheckGridOccupancy(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t nGridX, int32_t nGridY, int32_t eInvPage, struct D2UnitStrc * * pnOutItem, uint8_t nPageByte, int bCheckBox);
BOOL __stdcall PlaceItemAtCoords(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t nGridX, int32_t nGridY, int32_t eInvPage, int32_t nUnused, uint8_t bGridIndex);
void __stdcall CheckDebug(char * szFilename, uint32_t nLine, struct D2InventoryStrc * pInventory, int32_t nX, int32_t nY, eInventoryPage eDebugPage, uint32_t dwUnused, uint8_t nInvPage);
void __stdcall GetResurrectLevelOverride(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall GetUnitAndXAndY(struct D2InventoryStrc * pInventory, int32_t nGridX, int32_t nGridY, int * pnOutX, int * pnOutY, int32_t eInvPage, uint8_t nGridSize);
BOOL __stdcall GetItemAtBodyLoc(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int32_t eBodyLoc);
struct D2UnitStrc * __stdcall GetItemByGridOffset(struct D2InventoryStrc * pInventory, int32_t nGridOffset);
void __stdcall NoOpBodyLoc(struct D2InventoryStrc * pInventory, uint32_t nBodyLoc);
struct D2UnitStrc * __stdcall GetEquipedWeapon(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall GetPrimaryWeapon(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall FindWornItemByType(struct D2InventoryStrc * pInventory, uint32_t nItemType);
uint32_t __stdcall IsItemLocationValid(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
int32_t __stdcall GetItemXPosition(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
void __stdcall SetCursorItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
struct D2UnitStrc * __stdcall INVENTORYGetHandItem(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall FindBackpackItemForStack(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit1, struct D2UnitStrc * pUnit2);
struct D2UnitStrc * __stdcall FindEquippedItemForStack(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit1, struct D2UnitStrc * pUnit2);
struct D2UnitStrc * __stdcall FindMatchingScrollBook(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pScrollItem, struct D2UnitStrc * pStartAfterItem);
BOOL __stdcall CanPlaceItemInBelt(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, uint32_t nBeltSlot);
void __stdcall OnBeltChanged(struct D2InventoryStrc * pInventory, uint32_t dwUnused);
BOOL __stdcall FindBeltSlotForPotion(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit, int * pnOutSlotIndex);
int __stdcall PlacePotionInBelt(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall GetItemInBeltSlot(struct D2InventoryStrc * pInventory, uint32_t nBeltSlot);
BOOL __stdcall CheckBeltSlotAndGetItem(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItemUnit, uint32_t nBeltSlot, struct D2UnitStrc * * ppOutItem);
BOOL __stdcall GetEquippedShield(struct D2InventoryStrc * pInventory, struct D2UnitStrc * * ppUnit);
BOOL __stdcall GetEquippedWeaponInfo(struct D2InventoryStrc * pInventory, struct D2UnitStrc * * ppUnit, int32_t * eBodyLoc, BOOL * bResult);
uint32_t __stdcall CanMoveEquippedToPage(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pPlayer, uint32_t nBodyLoc, int32_t ePage);
void __stdcall RemoveAllItems(struct D2InventoryStrc * pInventory);
struct D2InventoryToBeUpdatedStrc * __stdcall GetUpdates(struct D2InventoryStrc * pInventory);
void __stdcall FreeUpdatesFromInventory(struct D2InventoryStrc * pInventory);
void __stdcall UpsertToUpdateList(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pItem);
struct D2InventoryToBeUpdatedStrc * __stdcall GetNextUpdate(struct D2InventoryToBeUpdatedStrc * pUpdate);
uint32_t __stdcall GetUpdatesUUid(struct D2InventoryToBeUpdatedStrc * pInventoryToBeUpdated);
int32_t __stdcall ItemItemsInItem(struct D2InventoryStrc * pInventory);
struct D2UnitStrc * __stdcall FindItemByType(struct D2InventoryStrc * pInventory, int nItemType, struct D2UnitStrc * pAfterItem);
void __stdcall UpdatePrimaryWeapon(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
void __stdcall SwapPrimaryWeaponOnRemoval(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
int __stdcall GetWeaponHandedness(struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory);
void __stdcall SetOwnerGUID(struct D2InventoryStrc * pInventory, int32_t nUnitGUID);
int32_t __stdcall GetOwnerGUID(struct D2InventoryStrc * pInventory);
void __stdcall AddCorpse(struct D2InventoryStrc * pInventory, int32_t nUnitGUID, uint32_t dwFlags, eD2UnitType eUnitType);
BOOL __stdcall RemoveCorpse(struct D2InventoryStrc * pInventory, int32_t nGUID, int32_t eUnitType);
struct D2CorpseStrc * __stdcall GetCorpse(struct D2InventoryStrc * pInventory);
uint32_t __stdcall GetCorpseCount(struct D2InventoryStrc * pInventory);
// Returns pCorpse->pNext.
struct D2CorpseStrc * __stdcall GetNextCorpse(struct D2CorpseStrc * pCorpse);
int32_t __stdcall RoomCorpseGetGUID(struct D2CorpseStrc * pCorpse);
int32_t __stdcall CorpseGetMercClassId(struct D2CorpseStrc * pCorpse);
eD2UnitType __stdcall CorpseGetData(struct D2CorpseStrc * pRoom);
int32_t __stdcall GetEquipActionForBodySlot(struct D2UnitStrc * pUnit, eD2BodyLocDWORD nBodyLoc, struct D2UnitStrc * pItem, int bSkipRequirementsCheck);
struct D2UnitStrc * __stdcall GetNextItem(struct D2UnitStrc * pUnit);
// Returns the item unit if pUnit is of type ITEM (unitType == 4), otherwise returns null.
struct D2UnitStrc * __stdcall GetCarriedItem(struct D2UnitStrc * pUnit);
int32_t __stdcall ItemGetGUID(struct D2UnitStrc * pUnit);
int32_t __stdcall ItemGetItemDataD2InventoryGridType(struct D2UnitStrc * pUnit);
BOOL __stdcall FreeRecursiveInventorysWithChilds(struct D2InventoryStrc * pInventory);
BOOL __stdcall CanItemsBeTraded(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, BOOL * pnFailedSide);
void __stdcall GetCurrentItemOnBodyLocation(struct D2UnitStrc * pUnit, struct D2InventoryStrc * pInventory, struct D2UnitStrc * * ppUnit, uint32_t bodyLoc);
void __stdcall SaveCharAppearance(struct D2UnitStrc * pUnit, char * pArray1, char * pArray2);
} // namespace D2Common::INVENTORY::Inventory
namespace D2Common::ITEMS::ItemMods {
int __stdcall FindChargedSkill(struct D2UnitStrc * pUnit, int32_t nSkillId, int32_t nSkillLevel, int32_t * pnCharges, struct D2StatListExStrc * * ppStatList);
BOOL __stdcall SetChargedSkillCharges(struct D2UnitStrc * pUnit, int32_t nSkillId, uint32_t nChargeSlot, uint32_t nNewChargeCount);
int32_t __stdcall GetByTimeAdjustment(int nPackedByTime, uint32_t nPeriodOfDay, int32_t nTimeOfDay, uint32_t * pnTimePeriod, int * pnMinValue, int * pnMaxValue);
void __stdcall ApplyEtherealBonus(struct D2UnitStrc * pUnit);
BOOL __stdcall CanApplyAutomod(struct D2UnitStrc * pUnit, struct D2MagicAffixTxt * pMagicAffixTxt);
BOOL __stdcall CanApplyAffix(struct D2UnitStrc * pUnit, struct D2RareAffixTxt * pRareAffixTxt);
uint32_t __stdcall MatchesRepairType(struct D2UnitStrc * pUnit, char * szRepairModes);
void __stdcall RollGemRuneType(struct D2UnitStrc * pUnit);
// Already-documented (existing description is accurate and detailed — expansion property pipeline iterating up to 7 func slots from D2PropertiesTxt).
void __stdcall ApplyPropertyToUnitStatsExpansion(uint32_t nType, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, void * pUnused, uint32_t dwUnused, uint32_t dwUnused2, struct D2SetsTxtFStrc * pSetsTxtF, int32_t nState, uint32_t dwStatListFlags, struct D2UnitStrc * pContextUnit);
void __stdcall ApplyRuneAndGemStats(uint32_t nType, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pUnit, struct D2MagicAffixTxt * pMagicAffixLine, uint32_t nGemModType, uint32_t bClearStat);
int __stdcall RollRunewordMostlikely(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, uint32_t dwUnused);
void __stdcall ApplyRunewordProperties(struct D2UnitStrc * pUnit, struct D2SetsTxtFStrc * pProperty, int32_t bExpansion);
} // namespace D2Common::ITEMS::ItemMods
namespace D2Common::ITEMS::Items {
uint32_t __stdcall EvaluateItemFormula(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, uint32_t nOffset);
void __stdcall CreateDataItem(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
void __stdcall Free(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
eD2BodyLoc __stdcall GetBodyLocation(struct D2UnitStrc * pUnit);
void __stdcall SetBodyLoc(struct D2UnitStrc * pUnit, eD2BodyLoc eBodyLoc);
struct D2SeedStrc * __stdcall GetItemSeed(struct D2UnitStrc * pUnit);
void __stdcall ResetItemSeed(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetModSeed(struct D2UnitStrc * pUnit);
void __stdcall SetModSeed(struct D2UnitStrc * pUnit, int32_t nModSeed);
// Returns nQuality from D2UnitDataItemStrc. Returns 2 (NORMAL) if unit is null, not an item, or has no item
// data.
int __stdcall GetItemQuality(struct D2UnitStrc * pUnit);
void __stdcall SetItemQuality(struct D2UnitStrc * pUnit, eD2ItemQuality eItemQuality);
uint16_t __stdcall GetMagicPrefix(struct D2UnitStrc * pUnit, int32_t nIndex);
void __stdcall SetMagixPrefix(struct D2UnitStrc * pUnit, int16_t wMagicPrefix, int32_t nIndex);
// Returns nAutoMagic from D2UnitDataItemStrc. Returns 0 if unit is null, not an item, or has no item data.
uint16_t __stdcall GetAutoMagic(struct D2UnitStrc * pUnit);
void __stdcall SetAutoMagic(struct D2UnitStrc * pUnit, int16_t wAutoMagic);
// Returns magic suffix ID at nIndex from D2UnitDataItemStrc. Returns 0 if unit is null, not an item, or has no item data.
uint16_t __stdcall GetMagicSuffix(struct D2UnitStrc * pUnit, int nIndex);
void __stdcall SetMagicSuffix(struct D2UnitStrc * pUnit, int16_t wMagicSuffix, int32_t nIndex);
uint16_t __stdcall GetRarePrefix(struct D2UnitStrc * pUnit);
void __stdcall SetRarePrefix(struct D2UnitStrc * pUnit, int16_t wRarePrefix);
uint16_t __stdcall GetRareSuffix(struct D2UnitStrc * pUnit);
void __stdcall SetRareSuffix(struct D2UnitStrc * pUnit, int16_t wRareSuffix);
BOOL __stdcall CheckItemFlag(struct D2UnitStrc * pUnit, eD2ItemFlag neD2ItemFlag, int32_t nLine, char * szText);
void __stdcall EditItemDataItemFlag(struct D2UnitStrc * pUnit, eD2ItemFlag eItemFlag, BOOL bSet);
eD2ItemFlag __stdcall GetItemDataD2ItemFlag(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckItemDataD2ItemCmd(struct D2UnitStrc * pUnit, eD2ItemCmd eItemCmd);
void __stdcall EditItemDataD2ItemCmd(struct D2UnitStrc * pUnit, eD2ItemCmd eItemCmd, BOOL bRemove);
int32_t __stdcall GetItemDataItemLevel(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataItemLevel(struct D2UnitStrc * pUnit, int32_t nLevel);
eInventoryPage __stdcall GetContainingInventoryPage(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataPage(struct D2UnitStrc * pUnit, eInventoryPage ePage);
void __stdcall SetItemDataExchangePage(struct D2UnitStrc * pUnit, uint8_t eExchangePage);
uint8_t __stdcall GetItemDataPreviousPage(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataPreviousPage(struct D2UnitStrc * pUnit, uint8_t ePreviousPage);
char * __stdcall GetItemDataPlayerName(struct D2UnitStrc * pUnit);
void __stdcall SetPlayerName(struct D2UnitStrc * pItem, char * szName);
uint8_t __stdcall GetItemDataEarLevel(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataEarLevel(struct D2UnitStrc * pUnit, uint8_t nEarLevel);
uint8_t __stdcall GetItemDataVariant(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataVariant(struct D2UnitStrc * pUnit, BYTE bVariant);
int32_t __stdcall IsQuiver(int32_t nItemType);
uint32_t __stdcall GetItemsTxtCode(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtAlternateGfxIfExists(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemsTxtComponent(struct D2UnitStrc * pUnit);
void __stdcall GetItemsTxtWidthAndHeight(struct D2UnitStrc * pUnit, char * pWidth, char * pHeight, char * szSourceFile, int32_t dwUnused2);
eD2ItemTypes __stdcall GetType(uint32_t nItemClassId);
uint8_t __stdcall GetItemsTxtLevel(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckFlag(eD2ItemFlag neD2ItemFlag, eD2ItemFlag eD2ItemFlag2);
void __stdcall SetServerSideFlag(uint32_t * bFlagsByte, uint32_t nFlagMask, int32_t bSet);
BOOL __stdcall ItemTypesCheckIfTypeIsThrowable(int32_t nItemType);
uint32_t __stdcall GetItemsTxtMissileType(struct D2UnitStrc * pUnit);
BOOL __stdcall IsTwoHanded(struct D2UnitStrc * pUnit);
// Returns bStackable from D2ItemsTxt for the given item unit. Halts if ItemsTxt lookup fails.
BOOL __stdcall IsStackable(struct D2UnitStrc * pUnit);
BOOL __stdcall InventoryCheckIfItemCanBeAutoBelted(struct D2InventoryStrc * pInventory, struct D2UnitStrc * pUnit);
int32_t __stdcall IsUseable(struct D2UnitStrc * pUnit);
int32_t __stdcall IsUnique(struct D2UnitStrc * pUnit);
int32_t __stdcall IsQuestItem(struct D2UnitStrc * pUnit);
// Returns max stack size (base from ItemsTxt + stat bonus), capped at 511. Halts if unit is null or not an item.
int __stdcall GetMaxStack(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtSpawnStack(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtMinStack(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemsTxtQntWarning(struct D2UnitStrc * pUnit);
int16_t __stdcall GetItemsTxtStrBonus(struct D2UnitStrc * pUnit);
int16_t __stdcall GetItemsTxtDexBonus(struct D2UnitStrc * pUnit);
int32_t __stdcall GetItemsTxtHasInv(struct D2UnitStrc * pUnit);
uint32_t __stdcall CheckIfItemHasDurability(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetSocketsCount(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetItemsTxtGemApplyType(struct D2UnitStrc * pUnit);
uint32_t __stdcall ItemTypesCheckEquivalence(uint32_t nItemClassId, eD2ItemTypes eItemType);
uint32_t __stdcall CheckItemTypeEquivalence(eD2ItemTypes eItemType1, eD2ItemTypes eItemType2);
uint32_t __stdcall ITEMSIsA(struct D2UnitStrc * pUnit, eD2ItemTypes eItemType);
uint32_t __stdcall GetBitFieldAnd0x01(uint32_t nItemClassId);
uint32_t __stdcall GetBitFieldAnd0x02(uint32_t nItemClassId);
// Returns dwFileIndex from D2UnitDataItemStrc. Halts if unit is null, not an item, or has no item data.
int __stdcall GetItemDataFileIndex(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataFileIndex(struct D2UnitStrc * pUnit, DWORD dwFileIndex);
void __stdcall SetItemDataPlayerGUID(struct D2UnitStrc * pUnit, int32_t nPlayerGUID);
int32_t __stdcall GetItemDataPlayerGUID(struct D2UnitStrc * pUnit);
uint16_t __stdcall GetWeaponAnimClass(struct D2UnitStrc * pUnit);
int32_t __stdcall CheckItemsTxtTransmogrify(struct D2UnitStrc * pUnit);
// Returns 1 when the unit is an item whose quality is Magic or better (quality in [4,9]), 0 otherwise.
int32_t __stdcall CheckItemDataItemQualityIsMagicOrBetter(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckItemDataD2ItemFlagMonster(struct D2UnitStrc * pUnit);
int32_t __stdcall BarbarianCheckItemDataB1or2HandedIsTrue(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall CheckItemQuantity(struct D2UnitStrc * pUnit);
BOOL __stdcall ReturnFalseForUnitItem1(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
uint32_t __stdcall GetEquippedSetItemsMask(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t bIncludeItem);
struct D2SetItemsTxt * __stdcall GetSetItemsLine(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfItemIsNotBrokenAndNotDisabled(struct D2UnitStrc * pUnit);
int32_t __stdcall PlayerGetUnidentifiedItemsCount(struct D2UnitStrc * pUnit);
int32_t __stdcall GetBonusLifeBasedOnClass(struct D2UnitStrc * pPlayer, int32_t nValue);
int32_t __stdcall GetBonusManaBasedOnClass(struct D2UnitStrc * pPlayer, int32_t nValue);
uint16_t __stdcall GetItemDataItemVersion(struct D2UnitStrc * pUnit);
void __stdcall SetItemDataItemVersion(struct D2UnitStrc * pUnit, int16_t wItemVersion);
int __stdcall CalcWeaponAttackSpeed(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
BOOL __stdcall CheckChargedSkillFullyCharged(struct D2UnitStrc * pItem, BOOL * pOutFullyCharged);
uint32_t __stdcall GetItemDataD2ItemFlagIsEthereal(struct D2UnitStrc * pUnit);
BOOL __stdcall ITEMSReadInfoFromStreamVersioned(uint8_t * pBytesAfterId, size_t size, BOOL isSave, struct D2UnitDataItemDetailsStrc * itemData, int32_t nFileVersion);
int32_t __stdcall GetTxtSetItemsSetIndex(struct D2UnitStrc * pUnit);
eD2ItemTypes __stdcall GetItemDataType(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetRequiredLevel(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __stdcall GetTxtItemTypesThrowable(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesBeltable(struct D2UnitStrc * pUnit);
int __stdcall GetSpellIcon(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesStaffmods(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetMaxSockCount(struct D2UnitStrc * pUnit);
void __stdcall RollSocketCount(struct D2UnitStrc * pUnit, int nMaxSocksRandom);
uint32_t __stdcall IsSocketable(struct D2UnitStrc * pUnit);
struct D2RuneTableStrc * __stdcall CalcRunewordByItem(struct D2UnitStrc * pItem);
int32_t __stdcall ItemTypesCheckClass(struct D2UnitStrc * pUnit);
eD2PlayerClassIDDWORD __stdcall ItemTypesGetClass(struct D2UnitStrc * pUnit);
uint8_t * __stdcall GetItemColor(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, char * pColor, int32_t nTransType);
BOOL __stdcall IsValidImbumeItem(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfItemCanBeNamed(struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfItemCanHaveSockets(struct D2UnitStrc * pUnit);
BOOL __stdcall AreStackablesEqual(struct D2UnitStrc * pItem1, struct D2UnitStrc * pItem2);
void __stdcall ExtractItemDetails(uint8_t * pBytesAfterId, size_t size, BOOL isSave, struct D2UnitDataItemDetailsStrc * itemData);
int32_t __stdcall LoadFromSaveData(struct D2UnitStrc * pUnit, uint8_t * pSaveData, size_t nSize, uint32_t bCheckHeader, uint32_t * pnSocketedItemCount, uint32_t nVersion, int * pUnitDataItemDetails);
uint32_t __stdcall CanBeRepaired(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesShoots(struct D2UnitStrc * pUnit);
int32_t __stdcall GetTxtItemTypesQuiver(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesAutostack(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesReload(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesReequip(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetTxtItemTypesStorepage(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetTxtItemTypesVarinvgfx(struct D2UnitStrc * pUnit);
D2Row_char_32 * __stdcall GetTxtItemTypesInvgfx(struct D2UnitStrc * pUnit, uint32_t nGfxIndex);
uint32_t __stdcall GetTxtItemTypesRare(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesMagic(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetTxtItemTypesNormal(struct D2UnitStrc * pUnit);
void __stdcall GetTxtItemTypesBodyLoc1andBodyLoc2(struct D2UnitStrc * pUnit, eD2BodyLoc * nBodyLoc1, eD2BodyLoc * nBodyLoc2);
BOOL __stdcall CheckEquipRequirements(struct D2UnitStrc * pUnit, struct D2UnitStrc * pCharUnit, int32_t bIncludeSocketedStats, int * pnStrength, int * pnDexterity, int * pnLevel);
int32_t __stdcall CheckBodyLocationFit(struct D2UnitStrc * pItem, uint32_t eBodyLoc);
int32_t __stdcall CalcTransactionCostThunk(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t nDifficulty, struct D2BitBufferStrc * pQuestBitBuffer, int32_t nNpcId, int32_t nTransactionType);
// Takes only pItem.
uint32_t __stdcall GetRequiredBodyType(struct D2UnitStrc * pItem);
int32_t __stdcall CalcRepairAllCost(::SGAMEDATA * unk, struct D2UnitStrc * pPlayer, int32_t nNpcId, int32_t nDifficulty, struct D2BitBufferStrc * pBitBuffer, pfnItemTransactionCb pfnCallback);
uint32_t __stdcall IsActiveCharm(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
int32_t __stdcall SerializeItem(struct D2UnitStrc * pUnit, uint8_t * pBitStream, size_t nBitStreamSize, struct D2StatListExStrc * pStatListEx, BOOL bAllItems, BOOL bIsCrude);
} // namespace D2Common::ITEMS::Items
namespace D2Common::Logging {
void LogLine(int32_t nGame, int32_t nFrame, int32_t nClient, int32_t nLogType, char * szFilename, int32_t nLine, char * szFormatString, ...);
} // namespace D2Common::Logging
namespace D2Common::Logging::ProfCore {
void __stdcall CloseProfCore();
void __stdcall D2ProfileDump();
} // namespace D2Common::Logging::ProfCore
namespace D2Common::Merc {
struct D2MonSeqTxt * __stdcall GetSequenceTxt(struct D2UnitStrc * pUnit);
int32_t __stdcall GetCounter1(struct D2UnitStrc * pUnit);
int32_t __stdcall GetCounter2(struct D2UnitStrc * pUnit);
void __stdcall AnimGetSequenceFrameInfo(struct D2MonSeqTxt * pSeqData, int32_t nStartFrame, int32_t nEndFrame, uint32_t * pnMode, uint32_t * pnFrame, uint32_t * pnDirection, uint32_t * pnEvent);
void __stdcall AnimGetEventFrame(struct D2MonSeqTxt * pSeqData, int32_t nFrameIdx, int32_t * pnEvent);
uint16_t * __fastcall GetMercTypeString(uint32_t nIndex);
int32_t __fastcall GetMercAct(BOOL bIsExpansion, int32_t nClassId, uint16_t nMercNameId);
int32_t __stdcall GetBaseExperience(int32_t nLevel, int32_t nExpPerLevel);
uint32_t __stdcall GetReviveCost(struct D2UnitStrc * pUnit);
BOOL __fastcall RollMercStats(int32_t nVersion, struct D2UnitStrc * pUnit, int32_t nMercSeed, int32_t nAct, int32_t nDifficulty, struct D2HirelingHireData * pHireData);
} // namespace D2Common::Merc
namespace D2Common::Monsters::MONSTERS {
inline int32_t __fastcall GetMonsterClassByDifficulty(int32_t nMonstatId, int32_t nDifficulty);
// Returns the missile id that a monster should fire at its current animation event frame. If pCurrentFrame is
// nonzero, scans forward through GetEventFrameInfo to find a throw/shoot event (type 1 or 2) within the delta
// since the last frame; returns ~MISSILE_Arrow (-1) if none found. Then indexes aMonstatsIndexUnknown by anim
// mode and monster class to get the missile id.
eMissilesId __stdcall GetMissileForAnimEvent(struct D2UnitStrc * pUnit, int32_t pCurrentFrame);
uint8_t __stdcall GetGfxOffsetTable2(uint8_t byDirection);
void __stdcall GetCompositeDimensions(uint8_t nDirection, int * pnOffsetX, int * pnOffsetY);
void __fastcall SetSuperUniqueName(struct D2UnitStrc * pUnit, uint16_t * wszText);
BOOL __stdcall IsSandLeaper(struct D2UnitStrc * pUnit, int32_t bSkip);
uint32_t __stdcall IsDemon(struct D2UnitStrc * pUnit);
BOOL __stdcall IsMonsterUndead(struct D2UnitStrc * pUnit);
uint32_t __stdcall UnitIsMarkedBoss(struct D2MonStatsTxt * pMonStatsTxt, struct D2UnitStrc * pUnit);
BOOL __stdcall CheckIfMonsterIsDead(struct D2UnitStrc * pUnit);
int32_t __stdcall SummonOrSpawnMode(struct D2UnitStrc * pUnit, int32_t bUseMonStatsSpawn, int32_t nSkillId, int32_t nMode, int * pnMode, int * pnSpawnX, int * pnSpawnY);
void __stdcall OnInitMonster3(struct D2UnitStrc * pUnit, uint32_t dwUnused);
uint8_t __stdcall GetMaxLightRadiusFromEquipment(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMonsterBaseId(struct D2RoomStrc * pRoom, int32_t nMonsterId);
uint32_t __stdcall CheckMonStatFlag0xcBit7(struct D2UnitStrc * pUnit);
void __stdcall GetUpgradeSkillsAndCount(struct D2UnitStrc * pUnit, uint32_t * pdwAnimFlags, uint32_t * pdwValidFlags);
uint32_t __stdcall GetMercType(struct D2UnitStrc * pUnit);
void __stdcall ApplyDifficultyScaling(struct D2UnitStrc * pUnit, int32_t bExpansion, uint8_t byDifficulty);
void __stdcall GetSpawnParameters(struct D2UnitStrc * pUnit, int * pnMonId, uint32_t * pnPosX, uint32_t * pnPosY, eD2MonsterAnimMode * pdwSpawnMode, int32_t nRandSeed, pfnMonsterSpawnClassIdCb pfnCallback);
} // namespace D2Common::Monsters::MONSTERS
namespace D2Common::PATH::DynamicPath {
void __stdcall FreePath(struct D2PoolManagerStrc * pMemory, void * pPath);
void __stdcall InterpolateDirection(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetVelocities(struct D2DynamicPathStrc * pDynamicPath, int32_t nValue, char * szFile, int32_t nLine);
int32_t __stdcall GetVelocity(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetMaxVelocity(struct D2DynamicPathStrc * pDynamicPath, int32_t nMaxVelocity);
void __stdcall SetAcceleration(struct D2DynamicPathStrc * pDynamicPath, int32_t nAcceleration);
void __stdcall ZeroPathPointsSize(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetUnsetFlags0x20(struct D2DynamicPathStrc * pDynamicPath, int32_t bSet);
uint32_t __stdcall GetFlags0x20(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetPathPointsSize(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetPathPointsSize(struct D2DynamicPathStrc * pDynamicPath, int32_t nSize);
int32_t __stdcall GetPathPoint(struct D2DynamicPathStrc * pDynamicPath, struct D2PathPointStrc * * pPathPoint);
uint8_t __stdcall GetDirection(struct D2DynamicPathStrc * pDynamicPath);
uint8_t __stdcall UpdateDirection(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetNewDirection(struct D2DynamicPathStrc * pDynamicPath, uint8_t bRawDirection);
void __stdcall SetDirectionAndNewDirection(struct D2DynamicPathStrc * pDynamicPath, uint8_t nDirection);
int32_t __stdcall GetXPos(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetYPos(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetPrecisionX(struct D2DynamicPathStrc * pDynamicPath, int32_t nX);
void __stdcall SetPrecisionY(struct D2DynamicPathStrc * pDynamicPath, int32_t nY);
uint32_t __stdcall GetXSP1(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall GetYSP1(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall GetXSP3(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall GetYSP3(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetLastPathPointX(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetLastPathPointY(struct D2DynamicPathStrc * pDynamicPath);
struct D2RoomStrc * __stdcall GetNextRoom(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall ResetNextRoom(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetSP1(struct D2DynamicPathStrc * pDynamicPath, int nX, int nY);
void __stdcall SetUnset0x02Flag(struct D2DynamicPathStrc * pDynamicPath, BOOL bSetUnset);
void __stdcall SetTarget(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit);
void __stdcall GetTargetTypeAndGUID(struct D2DynamicPathStrc * pDynamicPath, eD2UnitType * pUnitType, int * pTargetGUID);
struct D2UnitStrc * __stdcall GetTargetUnit(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetCollisionType(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall ChangeCollisionType(struct D2DynamicPathStrc * pDynamicPath, int32_t eCollisionFlag);
int32_t __stdcall GetMoveTestCollisionMask(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetMoveTestCollisionMask(struct D2DynamicPathStrc * pDynamicPath, int32_t nCollisionMask);
void __stdcall SetPathType(struct D2DynamicPathStrc * pDynamicPath, int ePathType);
void __stdcall RestoreVelocityAndPathType(struct D2DynamicPathStrc * pDynamicPath);
int __stdcall GetPathType(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetDistance(struct D2DynamicPathStrc * pDynamicPath, uint8_t nDistance);
uint8_t __stdcall GetDistance(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall OverwriteDistanceAndMaxDistance(struct D2DynamicPathStrc * pDynamicPath, uint8_t nDistance);
uint8_t __stdcall GetMaxDistance(struct D2DynamicPathStrc * pDynamicPath);
eCollisionFlags __stdcall CheckAndGetCollisionFlag(struct D2DynamicPathStrc * pDynamicPath);
int32_t __stdcall GetInitCoords(struct D2DynamicPathStrc * pDynamicPath, struct D2PathPointStrc * * ppPathPoints);
void __stdcall SetUnsetFlags0x40(struct D2DynamicPathStrc * pDynamicPath, int32_t bSet);
void __stdcall ResetSP2(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetStepNum(struct D2DynamicPathStrc * pDynamicPath, uint8_t nStepNum);
int32_t __stdcall GetStepNum(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall SetDistanceWithChecks(struct D2DynamicPathStrc * pDynamicPath, uint32_t nDistance);
int32_t __stdcall GetUnitCollisionPattern(struct D2UnitStrc * pUnit);
void __stdcall SetUnitCollisionPattern(struct D2UnitStrc * pUnit, int32_t nCollisionPattern);
void __stdcall SetOrClearFlag0x2000(struct D2UnitStrc * pUnit, int32_t bSet);
void __stdcall PeriodicPathRecalc(struct D2UnitStrc * pUnit);
int32_t __stdcall GetDistanceSquaredXY(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
void __stdcall AddUnitCollision(struct D2UnitStrc * pUnit);
BOOL __stdcall RemoveUnitCollision(struct D2UnitStrc * pUnit, int32_t bForce);
uint32_t __stdcall CalcPath(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit, int32_t bIgnoreAreaCheck);
void __stdcall UpdateCollisionWidth(struct D2UnitStrc * pUnit);
void __stdcall AllocDynamicPath(struct D2PoolManagerStrc * pMemory, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, struct D2UnitStrc * pUnit, int32_t bClient);
void __stdcall SetDirectionToTarget(struct D2DynamicPathStrc * pDynamicPath, int32_t nTargetX, int32_t nTargetY, int32_t bImmediate);
void __stdcall RemoveCollision(struct D2UnitStrc * pUnit);
void __stdcall SetCorpseCollision(struct D2UnitStrc * pUnit, int32_t bServer);
void __stdcall RestoreMonsterCollision(struct D2UnitStrc * pUnit, int32_t bSkip);
void __stdcall AddUnitCollisionThunk(struct D2UnitStrc * pUnit);
} // namespace D2Common::PATH::DynamicPath
namespace D2Common::PATH::Path {
void __stdcall GetScreenVelocity(struct D2UnitStrc * pUnit, int * pnVelocityX, int * pnVelocityY);
uint32_t __stdcall DrlgPathGetDirectionFromCoords(uint32_t nX, int32_t nY, int32_t nNewX, int32_t nNewY);
void __stdcall SnapPositionToTile(struct D2DynamicPathStrc * pDynamicPath);
uint32_t __stdcall Get8FlagsFromDynamicPath(struct D2DynamicPathStrc * pDynamicPath);
void __stdcall MoveUnitToUnitPosition(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
BOOL __stdcall AdvanceUnitAlongPath(struct D2UnitStrc * pUnit, int pExternalPath);
BOOL __stdcall GetCollisionMaskAt(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, uint16_t wPosX, uint16_t wPosY);
int32_t __stdcall GetCollisionTypeAt(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * dwUnused, struct D2RoomStrc * pRoom, int wPosX, int wPosY);
BOOL __stdcall MoveUnitToRoomPosition(struct D2DynamicPathStrc * pDynamicPath, struct D2UnitStrc * dwUnused, struct D2RoomStrc * pRoom, uint16_t wPosX, uint16_t wPosY);
BOOL __stdcall IsAllyOf(struct D2UnitStrc * pUnit, struct D2UnitStrc * pRosterUnit);
} // namespace D2Common::PATH::Path
namespace D2Common::QuestRecord {
BOOL __stdcall GetQuestState(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId, eD2QuestState eQuestState);
void __stdcall SetQuestState(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId, eD2QuestState eQuestState);
void __stdcall UnsetQuestState(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId, eD2QuestState eQuestState);
void __stdcall UnsetQuestStepStates(struct D2BitBufferStrc * pBitBuffer, eD2Quests nQuestId);
struct D2BitBufferStrc * __stdcall CreateBitBuffer(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeQuestRecordPool(struct D2PoolManagerStrc * pMemory, struct D2BitBufferStrc * pBitBuffer);
void __stdcall ReadQuestRecordFromBuffer(struct D2BitBufferStrc * pBitBuffer, char * szText, int16_t nSize, int32_t bResetQuestFlags);
void __stdcall CopyQuestBitBuffer(struct D2BitBufferStrc * pBitBuffer, uint8_t * pOutputBuffer, int16_t nLength, uint32_t dwUnused);
} // namespace D2Common::QuestRecord
namespace D2Common::Seed {
__attribute__((noinline)) inline uint32_t __fastcall UnitGetModuloFromSeed(struct D2SeedStrc * pSeed, uint32_t nModulo);
__attribute__((noinline)) inline uint32_t __fastcall RandomRandomNumberSelector(struct D2SeedStrc * pSeed, uint32_t nModulo);
uint32_t __fastcall RngGetRandomInRange(struct D2SeedStrc * pSeed, int32_t nMax);
uint32_t __fastcall GenerateRandomSeed(int32_t nSeedOffset);
void __fastcall InitDefault(struct D2SeedStrc * pSeed);
void __fastcall InitSeedParam666(struct D2SeedStrc * pSeed, int32_t nInitSeed);
uint32_t __fastcall GetSeedSeedLow2(struct D2SeedStrc * pSeed);
void __fastcall SetSeed(struct D2SeedStrc * pSeed, uint32_t nSeedLow, uint32_t nSeedHigh);
void __fastcall GetSeed(struct D2SeedStrc * pSeed, uint32_t * nSeedLow, uint32_t * nSeedHigh);
} // namespace D2Common::Seed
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
} // namespace D2Common::Skills
namespace D2Common::Src::LogManager {
void __fastcall LoggingEnableLogFile(BOOL bEnable);
} // namespace D2Common::Src::LogManager
namespace D2Common::Stats::StatsEx {
struct D2StatListStrc * __stdcall AllocStatList(struct D2PoolManagerStrc * pMemory, int32_t nFlags, int32_t nFrame, eD2UnitType eUnitType, int32_t dwUnitGUID);
eD2UnitType __stdcall GetOwnerType(struct D2StatListExStrc * pStatList);
int32_t __stdcall GetUnitTotalStats(struct D2UnitStrc * pUnit);
int32_t __stdcall GetOwnerGUID(struct D2StatListExStrc * pStatList);
void __stdcall SetState(struct D2StatListExStrc * pStatsEx, eD2States eState);
eD2States __stdcall GetState(struct D2StatListExStrc * pStatList);
void __stdcall SetTimeoutWithFlag(struct D2StatListExStrc * pStatList, int32_t nTimeout);
int __stdcall GetExpireFrame(struct D2StatListExStrc * pStatList);
int32_t __stdcall GetUnitStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint16_t nLayer);
// Returns unsigned stat value for the given stat ID and layer from the unit's D2StatListExStrc. Uses ItemStatCost.txt minimum/shifted calculation.
int __stdcall StatsGetCurrentStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint16_t nLayer);
int32_t __stdcall UnitGetStatValueUnchecked(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint32_t nLayer);
int32_t __stdcall GetStatBonusFromLists(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, uint32_t nLayer);
struct D2StatListExStrc * __stdcall GetStatsByState(struct D2UnitStrc * pUnit, eD2States eState);
struct D2StatListExStrc * __stdcall FindStatListWithFlags(struct D2StatListExStrc * pStatList, uint32_t nFlags);
struct D2StatListExStrc * __stdcall GetStatsByFlags(struct D2UnitStrc * pUnit, uint32_t nStatListFlags);
struct D2StatListExStrc * __stdcall GetStatListByStateOrFlagsIfNotExists(struct D2UnitStrc * pUnit, eD2States eState, uint32_t nStatListFlags);
struct D2StatListExStrc * __stdcall GetStatList(struct D2UnitStrc * pUnit, eD2States eState, uint32_t eStatListFlags);
struct D2UnitStrc * __stdcall SeverItemGetOwner(struct D2UnitStrc * pUnit, uint32_t * pbStatNotDynamic);
void __stdcall DispatchUnchangedStatToCallback(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, eD2UnitStat eUnitStat, pfnStatChangedCb pfnCallback);
// Only runs if pUnit has a root StatsEx with at least one changed stat.
void __stdcall IterateChangedStats(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, pfnStatChangedCb pfnCallback);
void __stdcall ClearChangedStatFlags(struct D2UnitStrc * pUnit);
int32_t __stdcall StatsGetAlignment(struct D2UnitStrc * pUnit);
uint32_t __stdcall IsOverlayPending(struct D2UnitStrc * pUnit);
int32_t __stdcall GetStatByState(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat);
int32_t __stdcall CopyStatsToBuffer(struct D2StatListExStrc * pStatListEx, struct D2StatStrc * pOutput, int32_t nOutputSize);
void __stdcall SetExpireFunc(struct D2StatListExStrc * pStatsEx, PFN_StatExpireCallback pfnExpire);
int __stdcall GetBaseStatValue(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, uint32_t nLayer);
int32_t __stdcall GetMaxLifeFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxManaFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxStaminaFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxDurabilityFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetMaxDamageFromUnit(struct D2UnitStrc * pUnit, BOOL bCheckSecondaryDamage);
int32_t __stdcall GetMinDamageFromUnit(struct D2UnitStrc * pUnit, BOOL bCheckSecondaryDamage);
int32_t __stdcall GetDefenseFromUnit(struct D2UnitStrc * pUnit);
int32_t __stdcall GetStatForDamageCalc(struct D2UnitStrc * pUnit2, struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat);
int __stdcall GetFullListPtr(struct D2StatListExStrc * pStatList);
void __stdcall SetStatListTimeout(struct D2StatListExStrc * pStatList, int32_t nTimeout);
void __stdcall SetSkillId(struct D2StatListExStrc * pStatsEx, eD2Skills eSkill);
eD2Skills __stdcall GetSkillId(struct D2StatListExStrc * pStatList);
void __stdcall SetSkillLevel(struct D2StatListExStrc * pStatsEx, int32_t nSkillLevel);
int __stdcall GetSkillLevel(struct D2StatListExStrc * pStatListEx);
int32_t __stdcall CopyStatPairsFromStatList(struct D2StatListExStrc * nStatListPtr, uint32_t nStatId, struct D2StatStrc * pOutStatPairs, int32_t nMaxCount);
int32_t __stdcall GetItemStatBonusValues(struct D2UnitStrc * pItem, uint32_t nStatIndex, struct D2StatStrc * pOutStatPairs, int32_t nMaxCount);
void __stdcall FreeStatList(struct D2StatListStrc * pStatList);
struct D2StatListExStrc * __stdcall AllocStatListEx(struct D2UnitStrc * pUnit, uint32_t dwFlags, fpStatListExChangeCb pfnStatChangeCb, ::SGAMEDATA * pGame);
void __stdcall AttachStatListToUnit(struct D2UnitStrc * pOp45Owner, struct D2StatListExStrc * pStatsEx, int32_t bActive);
void __stdcall AddStatValue(struct D2StatListExStrc * pStatsEx, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nSubIndex);
BOOL __stdcall SetStatValue(struct D2StatListExStrc * pStatEx, eD2UnitStat eUnitStat, int32_t nValue, uint16_t low);
void __stdcall D2AddStatToStatsListEx(struct D2StatListExStrc * pStatsEx, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nLayer);
void __stdcall SetStatValueInBaseArraySafe(struct D2StatListExStrc * pStatList, eD2UnitStat eUnitStat, int32_t nValue, uint32_t nLayer, struct D2UnitStrc * pUnit);
void __stdcall SetUnitStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nValue, uint16_t nLayer);
void __stdcall AddUnitStat(struct D2UnitStrc * pUnit, eD2UnitStat eUnitStat, int32_t nValue, int16_t nLayer);
void __stdcall MarkUnitStatsChanged(struct D2UnitStrc * pUnit);
// Iteratively removes all stats from pStatList whose value is non-zero (treating them as child-list references). Loops until no stats remain. No-op on NULL input.
void __stdcall RemoveAllStats(struct D2StatListExStrc * pStatList);
void __stdcall RemoveAllStatsFromOverlay(struct D2UnitStrc * pUnit);
void __stdcall RemoveStatListAfterTimeout(struct D2UnitStrc * pUnit, int32_t nFrameNumber);
void __stdcall MergeBaseStats(struct D2StatListExStrc * pStatListExDest, struct D2StatListExStrc * pStatListExSource);
void __stdcall RecalcAfterRemove(struct D2UnitStrc * pUnit);
void __stdcall UpdateResourceStats(struct D2UnitStrc * pUnit);
void __stdcall ItemUpdateStatsAfterSocketing(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2);
void __stdcall RemoveAndRecalc(struct D2UnitStrc * pUnit, struct D2StatListExStrc * pStatListEx);
void __stdcall RemoveFromOwnerAndRecalc(struct D2UnitStrc * pOwner, struct D2UnitStrc * pUnit);
void __stdcall SetItemStatActive(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem, int32_t bActive);
} // namespace D2Common::Stats::StatsEx
namespace D2Common::Text {
struct D2SCmdPresetTalkMessageListStrc * __stdcall AllocTxtMessageForPacket0x27(struct D2PoolManagerStrc * pMemory);
void __stdcall FreeTxtMessageForPacket0x27(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text);
void __stdcall AddNewGossipText(struct D2SCmdPresetTalkMessageListStrc * pGossipText, int32_t nStringIndex, int32_t bMenu);
int32_t __stdcall CountMessagesOfType2(struct D2SCmdPresetTalkMessageListStrc * pMsgList);
uint16_t __stdcall GetMessageByIndex(struct D2SCmdPresetTalkMessageListStrc * pMsgList, int32_t nTargetIndex);
uint16_t __stdcall OverheadGetMessageType0(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text, int32_t nIndex);
uint16_t __stdcall OverheadGetMessageType1(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text, int32_t nTargetIndex);
void __stdcall BuildPacket0x27Messages(struct D2SCmdPresetTalkMessageListStrc * pTxtMsg, uint8_t * pOutMessageData);
void __stdcall StoreMessages(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text, uint8_t * pPacketData);
void __stdcall SortMessageList(struct D2SCmdPresetTalkMessageListStrc * pGSPacketSrv0x27_Text);
} // namespace D2Common::Text
namespace D2Common::Txt::Cube {
// Returns a pointer to a cube recipe by index. Validates index against nTxtCubeMainSize and returns pTxtCubeMain[index]. Returns NULL if index is out of bounds.
struct D2CubeMainTxt * __stdcall GetRecipeByIndex(int32_t nIndex);
// Returns the total number of cube recipes loaded from CubMain.txt. Returns nTxtCubeMainSize global.
int32_t __stdcall GetRecipeCount();
void __stdcall DebugTraceHitRoll(struct D2UnitStrc * pUnit, uint32_t dwUnused);
} // namespace D2Common::Txt::Cube
namespace D2Common::Unit {
void __stdcall RoomLinkUnitToUpdateList(struct D2UnitStrc * pUnit);
void __stdcall RoomClearUnitUpdateList(struct D2RoomStrc * pRoom);
// DrlgRoomIsUnitInRoom - Checks whether a unit exists in a given room's unit list by iterating the pRoomFirstUnit chain. Returns 1 if found, 0 otherwise.
BOOL __stdcall DrlgRoomIsUnitInRoom(struct D2RoomStrc * pRoom, struct D2UnitStrc * pUnit);
BOOL __stdcall DrlgRoomAddUnitToRoomList(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, eD2UnitType nUnitType);
void __stdcall DrlgRoomAddUnitToRoom(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom);
void __stdcall RemoveUnitFromRoom(struct D2UnitStrc * pUnit);
void __stdcall DrlgRoomClearUnitRoomLink(struct D2UnitStrc * pUnit);
} // namespace D2Common::Unit
namespace D2Common::Units {
inline eD2UnitType __fastcall GetType(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline uint32_t __fastcall CheckFlags(struct D2UnitStrc * pUnit, eD2UnitFlags nFlagsC4);
__attribute__((noinline)) inline int32_t __fastcall GetGUID(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline int32_t __fastcall GetClassId(struct D2UnitStrc * pUnit);
inline eD2PlayerAnimMode __fastcall GetAnimMode(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline int32_t __fastcall GetXPosFromDynamicPathUnit(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline int32_t __fastcall GetYPosFromDynamicPathUnit(struct D2UnitStrc * pUnit);
__attribute__((noinline)) inline uint32_t __fastcall CheckFlagWithMask(struct D2UnitStrc * pUnit, uint32_t dwMask);
inline struct D2PoolManagerStrc * __fastcall GetMemPool(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetDirection(struct D2UnitStrc * pUnit);
struct D2SkillStrc * __stdcall GetFirstSkill(struct D2UnitStrc * pUnit);
struct D2SkillStrc * __stdcall GetLeftSkill(struct D2UnitStrc * pUnit);
struct D2SkillStrc * __stdcall GetRightSkill(struct D2UnitStrc * pUnit);
void __stdcall SetCurrentSkill(struct D2UnitStrc * pUnit, struct D2SkillStrc * pSkill);
struct D2SkillStrc * __stdcall GetCurrentSkill(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall AllocUnit(struct D2PoolManagerStrc * pMemory, eD2UnitType eUnitType);
void __stdcall Free(struct D2UnitStrc * pUnit);
int32_t __stdcall GetPrecisionX(struct D2UnitStrc * pUnit);
int32_t __stdcall GetPrecisionY(struct D2UnitStrc * pUnit);
void __stdcall SetXForStaticUnit(struct D2UnitStrc * pUnit, int32_t nX);
void __stdcall SetYForStaticUnit(struct D2UnitStrc * pUnit, int32_t nY);
int32_t __stdcall GetUnitSizeX(struct D2UnitStrc * pUnit);
int32_t __stdcall GetUnitSizeY(struct D2UnitStrc * pUnit);
int32_t __stdcall GetScreenX(struct D2UnitStrc * pUnit);
int32_t __stdcall GetScreenY(struct D2UnitStrc * pUnit);
void __stdcall GetCoords(struct D2UnitStrc * pUnit, POINT * pPoint);
void __stdcall GetScreenCoords(struct D2UnitStrc * pUnit, POINT * pPoint);
void __stdcall BlockCollisionPath(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
void __stdcall InitStaticPath(struct D2UnitStrc * pUnit, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY);
struct D2RoomStrc * __stdcall UnitGetRoom(struct D2UnitStrc * pUnit);
void __stdcall SetTargetUnitForDynamicUnit(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTargetUnit);
void __stdcall GetRunAndWalkVelocityForPlayer(struct D2UnitStrc * nUnused, int32_t ePlayerClassId, int * pWalkVelocity, int * pRunVelocity);
void __stdcall SetAnimData(struct D2UnitStrc * pUnit, int32_t nUnitType, int32_t nClassId, int32_t nMode);
uint32_t __stdcall NeedsRoomUpdate(struct D2UnitStrc * pUnit);
void __stdcall SetCurrentRoomInvalid(struct D2UnitStrc * pUnit, int32_t bInvalid);
void __stdcall RefreshInventory(struct D2UnitStrc * pUnit, BOOL bHasInventory);
int32_t __stdcall GetInventoryRecordId(struct D2UnitStrc * pUnit, uint8_t nInvPage, BOOL bLoD);
struct D2LightMapStrc * __stdcall GetLightMap(struct D2UnitStrc * pUnit);
int32_t __stdcall GetAnimOrSeqMode(struct D2UnitStrc * pUnit);
void __stdcall InitSequence(struct D2UnitStrc * pUnit);
void __stdcall SetSequenceFrame(struct D2UnitStrc * pUnit, int32_t nSequenceFrame);
void __stdcall UpdateFrame(struct D2UnitStrc * pUnit);
void __stdcall SetFrameNonRate(struct D2UnitStrc * pUnit, int32_t nRate, int32_t nFailRate);
void __stdcall SetAnimationSpeed(struct D2UnitStrc * pUnit, int32_t nSpeed);
uint32_t __stdcall IsAtEndOfFrameCycle(struct D2UnitStrc * pUnit);
void __stdcall GetShiftedFrameMetrics(struct D2UnitStrc * pUnit, int * pCurrentFrame, int * pFrameCount);
BOOL __stdcall HasCollision(struct D2UnitStrc * pUnit);
BOOL __stdcall IsDoor(struct D2UnitStrc * pUnit);
BOOL __stdcall IsShrine(struct D2UnitStrc * pUnit);
struct D2ObjectsTxt * __stdcall GetObjectTxtRecordFromObject(struct D2UnitStrc * pUnit);
struct D2ShrinesTxt * __stdcall GetShrineTxtRecordFromObject(struct D2UnitStrc * pUnit);
void __stdcall SetShrineTxtRecordInObjectData(struct D2UnitStrc * pUnit, struct D2ShrinesTxt * pShrinesTxt);
void __stdcall UpdateDirectionAndSpeed(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY);
void __stdcall StoreOwnerInfo(struct D2UnitStrc * pUnit, eD2UnitType eUnitType, int32_t nOwnerId);
void __stdcall StoreOwner(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner);
void __stdcall StoreLastAttacker(struct D2UnitStrc * pUnit, struct D2UnitStrc * pKiller);
int __stdcall GetDirectionToCoords(struct D2UnitStrc * pUnit, int32_t nNewX, int32_t nNewY);
void __stdcall SetOverlay(struct D2UnitStrc * pUnit, uint32_t nOverlay, int32_t nLayer);
int32_t __stdcall GetBeltType(struct D2UnitStrc * pUnit);
int32_t __stdcall GetCurrentLifePercentage(struct D2UnitStrc * pUnit);
BOOL __stdcall IsSoftMonster(struct D2UnitStrc * pUnit);
void __stdcall AllocPlayerData(struct D2UnitStrc * pUnit);
void __stdcall FreePlayerData(struct D2PoolManagerStrc * pMemory, struct D2UnitStrc * pUnit);
void __stdcall SetNameInPlayerData(struct D2UnitStrc * pUnit, char * szName);
char * __stdcall GetPlayerName(struct D2UnitStrc * pUnit);
struct D2UnitDataPlayerStrc * __stdcall GetPlayerData(struct D2UnitStrc * pUnit);
void __stdcall SetPlayerPortalFlags(struct D2UnitStrc * pUnit, int32_t nPortalFlags);
int32_t __stdcall GetPlayerPortalFlags(struct D2UnitStrc * pUnit);
int32_t __stdcall GetNameOffsetFromObject(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetObjectPortalFlags(struct D2UnitStrc * pUnit);
void __stdcall SetObjectPortalFlags(struct D2UnitStrc * pUnit, uint8_t nPortalFlag);
BOOL __stdcall CheckObjectPortalFlag(struct D2UnitStrc * pUnit, uint8_t nPortalFlag);
int32_t __stdcall GetOverlayHeight(struct D2UnitStrc * pUnit);
int32_t __stdcall GetDefense(struct D2UnitStrc * pUnit);
int32_t __stdcall GetAttackRate(struct D2UnitStrc * pUnit);
int32_t __stdcall GetBlockRate(struct D2UnitStrc * pUnit, BOOL bExpansion);
int32_t __stdcall GetMeleeRange(struct D2UnitStrc * pUnit);
BOOL __stdcall TestCollisionByCoordinates(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t eCollisionFlag);
BOOL __stdcall TestCollisionWithUnit(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t eCollisionFlag);
BOOL __stdcall TestCollisionBetweenInteractingUnits(struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, int32_t eCollisionFlag);
BOOL __stdcall IsInMeleeRange(struct D2UnitStrc * pUnit, struct D2UnitStrc * pTarget, int32_t nAttackerExtendRange);
BOOL __stdcall IsInMovingMode(struct D2UnitStrc * pUnit);
BOOL __stdcall IsInMovingModeEx(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetHealingCost(struct D2UnitStrc * nMpDeficit);
int32_t __stdcall GetInventoryGoldLimit(struct D2UnitStrc * pUnit);
void __stdcall InitRightSkill(struct D2UnitStrc * pUnit);
void __stdcall InitLeftSkill(struct D2UnitStrc * pUnit);
void __stdcall InitSwitchRightSkill(struct D2UnitStrc * pUnit);
void __stdcall InitSwitchLeftSkill(struct D2UnitStrc * pUnit);
void __stdcall GetRightSkillData(struct D2UnitStrc * pUnit, eD2Skills * pRightSkillId, int * pRightSkillOwnerGUID);
void __stdcall GetLeftSkillData(struct D2UnitStrc * pUnit, eD2Skills * pLeftSkillId, int * pLeftSkillOwnerGUID);
void __stdcall GetSwitchRightSkillDataResetRightSkill(struct D2UnitStrc * pUnit, eD2Skills * pShiftRightSkillId, int * pShiftRightSkillOwnerGUID);
void __stdcall GetSwitchLeftSkillDataResetLeftSkill(struct D2UnitStrc * pUnit, eD2Skills * pShiftLeftSkillId, int * pShiftLeftSkillOwnerGUID);
void __stdcall GetShiftLeftSkillData(struct D2UnitStrc * pUnit, eD2Skills * pShiftLeftSkillId, int * pShiftLeftSkillOwnerGUID);
void __stdcall GetShiftRightSkillData(struct D2UnitStrc * pUnit, eD2Skills * pShiftRightSkillId, int * pShiftRightSkillOwnerGUID);
void __stdcall SetShiftLeftSkillData(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nShiftLeftSkillOwnerGUID);
void __stdcall SetShiftRightSkillData(struct D2UnitStrc * pUnit, eD2Skills eSkill, int32_t nShiftRightSkillOwnerGUID);
void __stdcall SetWeaponGUID(struct D2UnitStrc * pUnit, struct D2UnitStrc * pWeapon);
int32_t __stdcall GetWeaponGUID(struct D2UnitStrc * pUnit);
uint32_t __stdcall GetStashGoldLimit(struct D2UnitStrc * pUnit);
BOOL __fastcall CanSwitchAI(int32_t nMonsterId);
void __fastcall SetTimerArg(struct D2UnitStrc * pUnit, struct D2TimerArgStrc * pTimerArg);
struct D2TimerArgStrc * __fastcall GetTimerArg(struct D2UnitStrc * pUnit);
void __stdcall AllocStaticPath(struct D2UnitStrc * pUnit);
void __stdcall FreeStaticPath(struct D2UnitStrc * pUnit);
BOOL __stdcall CanDualWield(struct D2UnitStrc * pUnit);
BOOL __stdcall IsCorpseUseable(struct D2UnitStrc * pUnit);
BOOL __stdcall IsObjectInInteractRange(struct D2UnitStrc * pUnit, struct D2UnitStrc * pObject);
void __stdcall RemoveCollisionVector(struct D2UnitStrc * pUnit);
uint8_t __stdcall PathGetCurrentDirection(struct D2UnitStrc * pUnit);
struct D2UnitStrc * __stdcall GetWeaponBySkill(struct D2UnitStrc * pUnit, int32_t bCheckHand);
uint32_t __stdcall GetFrameBonus(struct D2UnitStrc * pUnit);
uint32_t __fastcall GetHitClassForPlayerOrMonster(struct D2UnitStrc * pUnit);
uint32_t __fastcall GetWeaponClass(struct D2UnitStrc * pUnit);
uint8_t __stdcall GetItemComponent(struct D2UnitStrc * pUnit, struct D2UnitStrc * pItem);
void __stdcall AdvanceAnimFrame(struct D2UnitStrc * pUnit);
void __stdcall UpdateAnimSpeed(struct D2UnitStrc * pUnit, char * szFile, int32_t nLine);
BOOL __stdcall InitAnimMode(struct D2UnitStrc * pUnitArg);
int32_t __stdcall ChangeAnimMode(struct D2UnitStrc * pUnit, int32_t nMode);
} // namespace D2Common::Units
namespace D2Common::Units::Missile {
void __stdcall AllocMissileData(struct D2UnitStrc * pUnit);
void __stdcall FreeMissileData(struct D2UnitStrc * pUnit);
int32_t __stdcall GetFlags(struct D2UnitStrc * pUnit);
void __stdcall SetFlags(struct D2UnitStrc * pUnit, int32_t dwFlags);
void __stdcall SetLevel(struct D2UnitStrc * pUnit, int nLevel);
int32_t __stdcall GetLevel(struct D2UnitStrc * pUnit);
void __stdcall SetSkill(struct D2UnitStrc * pUnit, eD2Skills eSkill);
eD2Skills __stdcall GetSkillId(struct D2UnitStrc * pUnit);
void __stdcall SetTotalFrames(struct D2UnitStrc * pUnit, int32_t nTotalFrames);
int32_t __stdcall GetTotalFrames(struct D2UnitStrc * pUnit);
void __stdcall SetCurrentFrame(struct D2UnitStrc * pUnit, int32_t nCurrentFrame);
int32_t __stdcall GetCurrentFrame(struct D2UnitStrc * pUnit);
int32_t __stdcall GetRemainingFrames(struct D2UnitStrc * pUnit);
int32_t __stdcall GetClassId(struct D2UnitStrc * pUnit);
void __stdcall SetOwner(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner);
BOOL __stdcall CheckUnitIfOwner(struct D2UnitStrc * pMissile, struct D2UnitStrc * pUnit);
void __stdcall SetStreamMissile(struct D2UnitStrc * pUnit, int nStreamMissile);
int32_t __stdcall GetStreamMissile(struct D2UnitStrc * pUnit);
void __stdcall SetStreamRange(struct D2UnitStrc * pUnit, int16_t nStreamRange);
int32_t __stdcall GetStreamRange(struct D2UnitStrc * pUnit);
int32_t __stdcall GetHitClass(struct D2UnitStrc * pUnit);
void __stdcall SetActivateFrame(struct D2UnitStrc * pUnit, int32_t nActivateFrame);
int32_t __stdcall GetActivateFrame(struct D2UnitStrc * pUnit);
void __stdcall SetAnimSpeed(struct D2UnitStrc * pUnit, int32_t nAnimSpeed);
void __stdcall SetTargetX(struct D2UnitStrc * pUnit, int32_t nTargetX);
int32_t __stdcall GetTargetX(struct D2UnitStrc * pUnit);
void __stdcall SetTargetY(struct D2UnitStrc * pUnit, int32_t nTargetY);
int32_t __stdcall GetTargetY(struct D2UnitStrc * pUnit);
void __stdcall SetDamageStats(struct D2UnitStrc * pUnit, struct D2UnitStrc * pMissile, struct D2MissileDamageDataStrc * pMissileDamageData, int32_t nLevel);
int32_t __stdcall GetMinDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
int32_t __stdcall GetMaxDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
uint8_t __stdcall GetElemTypeFromMissileId(int32_t nMissileId);
int32_t __stdcall GetMinElemDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
int32_t __stdcall GetMaxElemDamage(struct D2UnitStrc * pUnit, struct D2UnitStrc * pOwner, int32_t nMissileId, int32_t nLevel);
int32_t __stdcall GetElementalLength(struct D2UnitStrc * nUnused, struct D2UnitStrc * pUnit, int32_t nMissileId, int32_t nLevel);
// Evaluates missile calc expression using missile/owner context and resolved missile id/level; dispatches into the calc VM callback path.
int32_t __stdcall EvalMissileCalc(struct D2UnitStrc * pMissile, struct D2UnitStrc * pOwner, uint32_t nCalcExpression, int32_t nMissileId, int32_t nMissileLevel);
void __stdcall EvaluateMissileFormula(struct D2MissileDamageDataStrc * pMissileDamageData, struct D2UnitStrc * pUnit, struct D2UnitStrc * pUnit2, struct D2UnitStrc * pMissile, int32_t nLevel);
} // namespace D2Common::Units::Missile
namespace D2Common::Units::MissileStream {
void __stdcall FreeMissileStream(struct D2UnitStrc * pUnit);
} // namespace D2Common::Units::MissileStream
namespace D2Common::Units::UnitFinds {
BOOL __stdcall AreUnitsInNeighboredRooms(struct D2UnitStrc * pUnit, struct D2UnitStrc * pSrcUnit);
struct D2UnitStrc * __stdcall FindUnitInNeighboredRooms(struct D2RoomStrc * pRoom, eD2UnitType eUnitType, int32_t nClassId);
struct D2UnitStrc * __stdcall GetNearestTestedUnit(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nRoomIdx, fpUnitTest nfpUnitTest);
void __stdcall InitUnitFindData(struct D2PoolManagerStrc * pMemPool, struct D2UnitFindDataStrc * pUnitFindData, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nDistance, UNITFINDTEST nfpUnitTest, struct D2UnitFindArgStrc * pUnitFindArg);
void __stdcall FreeUnitFindData(struct D2UnitFindDataStrc * pUnitFindData);
int32_t __stdcall TestUnit(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
int32_t __stdcall UnitFindCullRange(struct D2UnitFindDataStrc * pUnitFindData);
} // namespace D2Common::Units::UnitFinds
namespace D2Common::Waypoints {
BOOL __stdcall FindLevelIdByWaypointId(uint16_t nWaypointId, eD2LevelId * pLevelId);
BOOL __stdcall FindWaypointIdByLevelId(eD2LevelId eLevel, int16_t * pWaypointId);
uint32_t __stdcall CheckWaypoint(struct D2WaypointStrc * pWaypoint, uint16_t nWaypointId);
void __stdcall EnableWaypoint(struct D2WaypointStrc * pWaypoint, uint16_t nWaypointId);
struct D2WaypointStrc * __stdcall Alloc(struct D2PoolManagerStrc * pMemory);
void __stdcall Free(struct D2PoolManagerStrc * pMemory, struct D2WaypointStrc * pWaypoint);
void __stdcall CopyWaypointBits(struct D2WaypointStrc * pWaypoint, uint8_t * nWaypointBits);
void __stdcall CopyWaypoint(struct D2WaypointStrc * pWaypoint, struct D2WaypointStrc * pEntry);
} // namespace D2Common::Waypoints

namespace D2Common::DATATBLS::ItemTbls {
extern D2RunesTxtTableStrc nTxtRunesSize;
} // namespace D2Common::DATATBLS::ItemTbls
namespace D2Common::ITEMS::Items {
extern D2DataTableTxtStrc * sgptDataTable;
} // namespace D2Common::ITEMS::Items

namespace D2Common::DATATBLS::DataTbls {
#ifndef D2_DEFINED_INLINE_StatesGetLine
#define D2_DEFINED_INLINE_StatesGetLine
__attribute__((noinline)) inline D2StatesTxt * __fastcall StatesGetLine(eD2States eState) {
    if ((int)eState >= 0 && (int)eState < ITEMS::Items::sgptDataTable->nTxtStatesSize) {
      return ITEMS::Items::sgptDataTable->pTxtStates + eState;
    }

    return nullptr;
}
#endif
#ifndef D2_DEFINED_INLINE_D2ApplyPercent
#define D2_DEFINED_INLINE_D2ApplyPercent
__attribute__((noinline)) inline int32_t __fastcall D2ApplyPercent(int32_t nValue, int32_t nPercent, int32_t n100Percent) {
    if (!n100Percent) {
      return 0;
    }
    if (nValue > 0x100000) {
      if (n100Percent > nValue >> 4) {
        return (int32_t)((int64_t)nValue * nPercent / n100Percent);
      }
      return nValue / n100Percent * nPercent;
    }
    if (nPercent > 0x10000) {
      if (n100Percent > nPercent >> 4) {
        return (int32_t)((int64_t)nValue * nPercent / n100Percent);
      }
      return nPercent / n100Percent * nValue;
    }
    return nValue * nPercent / n100Percent;
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkillParam41
#define D2_DEFINED_INLINE_GetSkillParam41
inline int32_t __fastcall GetSkillParam4(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[4];
}
#endif
} // namespace D2Common::DATATBLS::DataTbls
namespace D2Common::DATATBLS::ItemStats {
#ifndef D2_DEFINED_INLINE_ItemStatCostGetLine
#define D2_DEFINED_INLINE_ItemStatCostGetLine
__attribute__((noinline)) inline D2ItemStatCostTxt * __fastcall ItemStatCostGetLine(eD2UnitStat eUnitStat) {
    if ((int)eUnitStat >= 0 && (int)eUnitStat < ITEMS::Items::sgptDataTable->nTxtItemStatCostSize) {
      return ITEMS::Items::sgptDataTable->pTxtItemStatCost + eUnitStat;
    }

    return nullptr;
}
#endif
} // namespace D2Common::DATATBLS::ItemStats
namespace D2Common::DATATBLS::ItemTbls {
#ifndef D2_DEFINED_INLINE_GetSetsLine
#define D2_DEFINED_INLINE_GetSetsLine
__attribute__((noinline)) inline D2SetsTxt * __fastcall GetSetsLine(int32_t nSetId) {
    if (nSetId >= 0 && nSetId < ITEMS::Items::sgptDataTable->nTxtSetsSize) {
      return ITEMS::Items::sgptDataTable->pTxtSets + nSetId;
    }

    return nullptr;
}
#endif
#ifndef D2_DEFINED_INLINE_GetSetItemsLine
#define D2_DEFINED_INLINE_GetSetItemsLine
__attribute__((noinline)) inline D2SetItemsTxt * __fastcall GetSetItemsLine(int32_t nSetItemId) {
    if (nSetItemId >= 0 && nSetItemId < ITEMS::Items::sgptDataTable->nTxtSetItemsSize) {
      return ITEMS::Items::sgptDataTable->pTxtSetItems + nSetItemId;
    }

    return nullptr;
}
#endif
#ifndef D2_DEFINED_INLINE_InvGetUniqueItemsTxtLine
#define D2_DEFINED_INLINE_InvGetUniqueItemsTxtLine
inline D2UniqueItemsTxt * __fastcall InvGetUniqueItemsTxtLine(int32_t nFileIndex) {
    if (nFileIndex >= 0 && nFileIndex < ITEMS::Items::sgptDataTable->nTxtUniqueItemsSize) {
      return ITEMS::Items::sgptDataTable->pTxtUniqueItems + nFileIndex;
    }

    return nullptr;
}
#endif
} // namespace D2Common::DATATBLS::ItemTbls
namespace D2Common::DATATBLS::MissileTbls {
#ifndef D2_DEFINED_INLINE_GetMissleById
#define D2_DEFINED_INLINE_GetMissleById
__attribute__((noinline)) inline D2MissilesTxt * __fastcall GetMissleById(int32_t nMissileId) {
    if (nMissileId >= 0 && nMissileId < ITEMS::Items::sgptDataTable->nTxtMissilesSize) {
      return ITEMS::Items::sgptDataTable->pTxtMissiles + nMissileId;
    }

    return nullptr;
}
#endif
} // namespace D2Common::DATATBLS::MissileTbls
namespace D2Common::DATATBLS::MonsterTbls {
#ifndef D2_DEFINED_INLINE_MonStatsGetLine
#define D2_DEFINED_INLINE_MonStatsGetLine
__attribute__((noinline)) inline D2MonStatsTxt * __fastcall MonStatsGetLine(int32_t nMonStatsId) {
    if (nMonStatsId >= 0 && nMonStatsId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize) {
      return ITEMS::Items::sgptDataTable->pTxtMonStats + nMonStatsId;
    }

    return nullptr;
}
#endif
#ifndef D2_DEFINED_INLINE_MonStatsGetFlagsByBitOffset
#define D2_DEFINED_INLINE_MonStatsGetFlagsByBitOffset
inline BOOL __fastcall MonStatsGetFlagsByBitOffset(int32_t nMonStatsId, TxtMonStatsField0x0c nBitOffset) {
    D2MonStatsTxt* pMonStatsTxt = nMonStatsId >= 0 && nMonStatsId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize ? ITEMS::Items::sgptDataTable->pTxtMonStats + nMonStatsId : nullptr;
    if (!pMonStatsTxt) {
      return 0;
    }

    return (uint32_t)(uint8_t)pMonStatsTxt->Code[((int)nBitOffset >> 3) - 4] & Fog::BitBuffer::gadwBitMasks[nBitOffset & primeevil];
}
#endif
#ifndef D2_DEFINED_INLINE_CheckClassId
#define D2_DEFINED_INLINE_CheckClassId
__attribute__((noinline)) inline int32_t __fastcall CheckClassId(int32_t nClassId) {
    if (!(nClassId < 0 || nClassId >= ITEMS::Items::sgptDataTable->nTxtMonStatsSize)) {
      return nClassId;
    }

    nClassId = -1;
    return nClassId;
}
#endif
#ifndef D2_DEFINED_INLINE_CheckMonStatId
#define D2_DEFINED_INLINE_CheckMonStatId
inline int32_t __fastcall CheckMonStatId(int32_t nMonStatsId) {
    if (!(nMonStatsId < 0 || nMonStatsId >= ITEMS::Items::sgptDataTable->nTxtMonStatsSize)) {
      return nMonStatsId;
    }

    nMonStatsId = -1;
    return nMonStatsId;
}
#endif
} // namespace D2Common::DATATBLS::MonsterTbls
namespace D2Common::Monsters::MONSTERS {
#ifndef D2_DEFINED_INLINE_GetMonsterClassByDifficulty
#define D2_DEFINED_INLINE_GetMonsterClassByDifficulty
inline int32_t __fastcall GetMonsterClassByDifficulty(int32_t nMonstatId, int32_t nDifficulty) {
    int nDiffStep;
    D2MonStatsTxt* pMonStatLine = nMonstatId >= 0 && nMonstatId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize ? ITEMS::Items::sgptDataTable->pTxtMonStats + nMonstatId : nullptr;
    if (!pMonStatLine) {
      return -1;
    }

    int32_t nClassId = (int32_t)pMonStatLine->BaseId;
    for (nDiffStep = 0; nDiffStep < nDifficulty; nDiffStep++) {
      nClassId = (int32_t)pMonStatLine->NextInClass;
      pMonStatLine = nClassId >= 0 && nClassId < ITEMS::Items::sgptDataTable->nTxtMonStatsSize ? ITEMS::Items::sgptDataTable->pTxtMonStats + nClassId : nullptr;
      if (!pMonStatLine) {
        return nClassId;
      }
    }

    return nClassId;
}
#endif
} // namespace D2Common::Monsters::MONSTERS
namespace D2Common::Seed {
#ifndef D2_DEFINED_INLINE_UnitGetModuloFromSeed
#define D2_DEFINED_INLINE_UnitGetModuloFromSeed
__attribute__((noinline)) inline uint32_t __fastcall UnitGetModuloFromSeed(D2SeedStrc * pSeed, uint32_t nModulo) {
    if ((int)nModulo <= 0) {
      return 0;
    }
    if (nModulo & nModulo - 1) {
      return D2_SeedRoll(pSeed) % nModulo;
    }

    return nModulo - 1 & D2_SeedRoll(pSeed);
}
#endif
#ifndef D2_DEFINED_INLINE_RandomRandomNumberSelector
#define D2_DEFINED_INLINE_RandomRandomNumberSelector
__attribute__((noinline)) inline uint32_t __fastcall RandomRandomNumberSelector(D2SeedStrc * pSeed, uint32_t nModulo) {
#ifdef D2_SEED_SELECTOR_LIMITED_ROLL
    return D2_SeedRollLimited(pSeed, (int)nModulo);
#else
    uint32_t nSeedRoll;
    if ((int)nModulo <= 0) {
      return 0;
    }
    if (nModulo & nModulo - 1) {
      nSeedRoll = D2_SeedRoll(pSeed);
      return (uint32_t)(nSeedRoll % nModulo);
    }

    nSeedRoll = D2_SeedRoll(pSeed);
    return nModulo - 1 & nSeedRoll;
#endif
}
#endif
} // namespace D2Common::Seed
namespace D2Common::Skills {
#ifndef D2_DEFINED_INLINE_GetLine
#define D2_DEFINED_INLINE_GetLine
__attribute__((noinline)) inline D2SkillsTxt * __fastcall GetLine(eD2Skills eSkill) {
    if ((int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount) {
      return ITEMS::Items::sgptDataTable->pTxtSkills + eSkill;
    }

    return nullptr;
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkillDescription
#define D2_DEFINED_INLINE_GetSkillDescription
inline D2SkillDescTxt * __fastcall GetSkillDescription(eD2Skills eSkillId) {
    D2SkillsTxt* pSkillsTxt = (int)eSkillId >= 0 && (int)eSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkillId : nullptr;
    if (pSkillsTxt) {
      int nSkillDescIdx;
      nSkillDescIdx = (int)pSkillsTxt->skilldesc;
      if (nSkillDescIdx >= 0 && nSkillDescIdx < ITEMS::Items::sgptDataTable->nTxtSkillDescSize) {
        return ITEMS::Items::sgptDataTable->pTxtSkillDesc + nSkillDescIdx;
      }
    }

    return nullptr;
}
#endif
#ifndef D2_DEFINED_INLINE_GetMaxLevelForSkill
#define D2_DEFINED_INLINE_GetMaxLevelForSkill
__attribute__((noinline)) inline int32_t __fastcall GetMaxLevelForSkill(int32_t skillId) {
    int32_t nMaxLevel;
    if (!(skillId < 0 || skillId >= ITEMS::Items::sgptDataTable->nTxtSkillsCount || (nMaxLevel = (int32_t)ITEMS::Items::sgptDataTable->pTxtSkills[skillId].maxlvl , nMaxLevel <= 0))) {
      return nMaxLevel;
    }

    nMaxLevel = 0x14;
    return nMaxLevel;
}
#endif
#ifndef D2_DEFINED_INLINE_GetManaCostMultiplier
#define D2_DEFINED_INLINE_GetManaCostMultiplier
inline int32_t __fastcall GetManaCostMultiplier(int32_t nSkillId) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[0];
}
#endif
#ifndef D2_DEFINED_INLINE_MissileGetBoltSpeed
#define D2_DEFINED_INLINE_MissileGetBoltSpeed
inline int32_t __fastcall MissileGetBoltSpeed(int32_t nSkillId, int32_t nSkillLevel) {
    D2SkillsTxt* pSkillsTxtLine = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxtLine) {
      return 0;
    }
    if (nSkillLevel <= 0) {
      return 0;
    }

    return (nSkillLevel - 1) * pSkillsTxtLine->Param[3] + pSkillsTxtLine->Param[2];
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkillRange
#define D2_DEFINED_INLINE_GetSkillRange
__attribute__((noinline)) inline int32_t __fastcall GetSkillRange(eD2Skills eSkill, int32_t pnSkillLevel) {
    D2SkillsTxt* pSkillsTxtLine = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxtLine) {
      return 0;
    }
    if (pnSkillLevel <= 0) {
      return 0;
    }

    return (pnSkillLevel - 1) * pSkillsTxtLine->Param[1] + pSkillsTxtLine->Param[0];
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkilParam1
#define D2_DEFINED_INLINE_GetSkilParam1
inline int32_t __fastcall GetSkilParam1(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[1];
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkilParam2
#define D2_DEFINED_INLINE_GetSkilParam2
__attribute__((noinline)) inline int32_t __fastcall GetSkilParam2(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[2];
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkilParam3
#define D2_DEFINED_INLINE_GetSkilParam3
__attribute__((noinline)) inline int32_t __fastcall GetSkilParam3(eD2Skills eSkill) {
    D2SkillsTxt* pSkillsTxt = (int)eSkill >= 0 && (int)eSkill < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + eSkill : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[3];
}
#endif
#ifndef D2_DEFINED_INLINE_GetSkillParam42
#define D2_DEFINED_INLINE_GetSkillParam42
inline int32_t __fastcall GetSkillParam4(int32_t nSkillId, int32_t nSkillLevel) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }
    if (nSkillLevel <= 0) {
      return 0;
    }

    return (nSkillLevel - 1) * pSkillsTxt->Param[5] + pSkillsTxt->Param[4];
}
#endif
#ifndef D2_DEFINED_INLINE_GetTxtSkillParam5
#define D2_DEFINED_INLINE_GetTxtSkillParam5
__attribute__((noinline)) inline int32_t __fastcall GetTxtSkillParam5(int32_t nSkillId) {
    D2SkillsTxt* pSkillsTxt = nSkillId >= 0 && nSkillId < ITEMS::Items::sgptDataTable->nTxtSkillsCount ? ITEMS::Items::sgptDataTable->pTxtSkills + nSkillId : nullptr;
    if (!pSkillsTxt) {
      return 0;
    }

    return pSkillsTxt->Param[5];
}
#endif
} // namespace D2Common::Skills
