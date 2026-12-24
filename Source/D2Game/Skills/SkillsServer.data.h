#pragma once

#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2UnitStrc;
struct SGAMEDATA;
typedef BOOL (__fastcall *D2SkillSrvDoFunc)(::SGAMEDATA * pGame, D2UnitStrc * pAttacker, eD2Skills eD2Skill, int nSkillLvl);

extern D2SkillSrvDoFunc SKILLSRVDOFUNCS[191];
