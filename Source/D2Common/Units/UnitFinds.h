#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2PoolManagerStrc;
struct D2RoomStrc;
struct D2UnitFindArgStrc;
struct D2UnitFindDataStrc;
struct D2UnitStrc;
typedef uint32_t eD2UnitType;
#ifndef D2_DEFINED_FN_UNITFINDTEST
#define D2_DEFINED_FN_UNITFINDTEST
typedef int (__fastcall *UNITFINDTEST)(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
#endif
#ifndef D2_DEFINED_FN_fpUnitTest
#define D2_DEFINED_FN_fpUnitTest
typedef int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitStrc *);
#endif

#ifndef D2_DEFINED_D2UnitFindArgStrc
#define D2_DEFINED_D2UnitFindArgStrc
struct D2UnitFindArgStrc {
    int nFlags;
    int nPad04; // Unused; zeroed.
    struct D2UnitStrc * pAttacker;
    int nX;
    int nY;
    int nDistance;
    int nMaxArrayEntries;
    int nIndex;
    POINT * pCoords;
    int (__fastcall *fpUnitTest)(struct D2UnitStrc *, struct D2UnitFindArgStrc *);
    int nReserved28; // Unused; zeroed.
    int nReserved2c; // Unused; zeroed.
    int nReserved30; // Unused; zeroed.
    int nReserved34; // Unused; zeroed.
};

#endif // D2_DEFINED_D2UnitFindArgStrc

namespace D2Common::Units::UnitFinds {

// Returns TRUE if pUnit and pSrcUnit are in the same room or adjacent (neighbored)
// rooms. Gets the adjacent room list of pSrcUnit's room via DrlgRoomGetAdjacentRoomsList, then linearly scans
// for pUnit's room. Asserts non-null inputs; halts with an internal error if either unit is null.
BOOL __stdcall AreUnitsInNeighboredRooms(struct D2UnitStrc * pUnit, struct D2UnitStrc * pSrcUnit);
struct D2UnitStrc * __stdcall FindUnitInNeighboredRooms(struct D2RoomStrc * pRoom, eD2UnitType eUnitType, int32_t nClassId);
struct D2UnitStrc * __stdcall GetNearestTestedUnit(struct D2UnitStrc * pUnit, int32_t nX, int32_t nY, int32_t nRoomIdx, fpUnitTest nfpUnitTest);
void __stdcall InitUnitFindData(struct D2PoolManagerStrc * pMemPool, struct D2UnitFindDataStrc * pUnitFindData, struct D2RoomStrc * pRoom, int32_t nX, int32_t nY, int32_t nDistance, UNITFINDTEST nfpUnitTest, struct D2UnitFindArgStrc * pUnitFindArg);
void __stdcall FreeUnitFindData(struct D2UnitFindDataStrc * pUnitFindData);
int32_t __stdcall TestUnit(struct D2UnitStrc * pUnit, struct D2UnitFindArgStrc * pUnitFindArg);
int32_t __stdcall UnitFindCullRange(struct D2UnitFindDataStrc * pUnitFindData);
int32_t __stdcall GetTestedUnitsFromRoom(struct D2RoomStrc * pRoom, struct D2UnitStrc * * ppUnitList, UNITFINDTEST nfpUnitTest, struct D2UnitFindArgStrc * pUnitFindArg);
// 3 internal functions (defined in .cpp)

} // namespace D2Common::Units::UnitFinds