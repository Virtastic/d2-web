#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include "Source/D2Headers/d2_platform.h"

// Forward declarations
struct D2ItemsEventMethodStrc;
struct D2QuestDataA5Q2Strc;
#ifndef D2_DEFINED_FN_CalcGetFunctionParameterCount_t
#define D2_DEFINED_FN_CalcGetFunctionParameterCount_t
typedef int (__fastcall *CalcGetFunctionParameterCount_t)(int nFunctionIndex);
#endif
#ifndef D2_DEFINED_FN_CalcGetKeyWordToNumber_t
#define D2_DEFINED_FN_CalcGetKeyWordToNumber_t
typedef int (__fastcall *CalcGetKeyWordToNumber_t)(char * szKey);
#endif
#ifndef D2_DEFINED_FN_CalcGetLinkerIndex_t
#define D2_DEFINED_FN_CalcGetLinkerIndex_t
typedef int (__fastcall *CalcGetLinkerIndex_t)(char * szText, int * pOutHasResolvedToConstant, int nAST, int nKeywordNumber);
#endif
#ifndef D2_DEFINED_FN_fnSkillCalcMethod
#define D2_DEFINED_FN_fnSkillCalcMethod
typedef int (__fastcall *fnSkillCalcMethod)(int32_t nCalcCode, void * pContext);
#endif

struct D2SkillCalcOperandStackStrc {
    uint8_t abTokenTypes[64];
    uint32_t adwTokenValues[64];
    int32_t nTop;
    int32_t nPrecedenceDepth;
};

// EvaluateCalcExpression's value stack: 64 entries, then the count.
struct D2CalcValueStackStrc {
    int aValues[64];
    int nCount;
};

namespace Fog::Skills {

// Stack-based bytecode evaluator for compiled skill and missile calc formulas. The
// value stack is a D2CalcValueStackStrc local (64 entries).
uint32_t __stdcall EvaluateCalcExpression(uint32_t * pFormula, int nFormulaSize, fnSkillCalcMethod pFunction, struct D2ItemsEventMethodStrc * pFunctionArray, int32_t nFunctionArraySize, void * pContext);
// Parse calc expression from skill desc into bytecode formula
int __stdcall ParseCalcExpression(char * szExpressionString, uint8_t * pbByteCodeOutput, int nMaxOutputSize, CalcGetKeyWordToNumber_t pDescTable, CalcGetFunctionParameterCount_t pOpcodeInfo, CalcGetLinkerIndex_t pfnGetLinkerIndex);
// *pTokenType out is eD2SkillCalcToken:
// 0=TOKEN_PAREN_OPEN '(' 1=TOKEN_PAREN_CLOSE ')' 2=TOKEN_COMMA ',' 3=TOKEN_PLUS '+'
// 4=TOKEN_MINUS '-' 5=TOKEN_ASTERISK '*' 6=TOKEN_SLASH '/' 7=TOKEN_QUESTION_MARK '?'
// 8=TOKEN_COLON ':' 9=TOKEN_CIRCUM '^' 10=TOKEN_LESS_OR_EQ '<=' 11=TOKEN_LESS '<'
// 12=TOKEN_GREATER_OR_EQ '>=' 13=TOKEN_GREATER '>' 14=TOKEN_LOGIC_EQUALS '==' 15=TOKEN_LOGIC_DIFFERENT '!='
// 16=TOKEN_CUSTOM_RAW_CONSTANT (int literal / '.'id / 'string') 17=TOKEN_CUSTOM_FUNCTION_PARAMETER_CONSTANT (identifier)
// 18=TOKEN_CUSTOM_FUNCTION_TABLE (identifier followed by '(').
// 5 internal functions (defined in .cpp)

} // namespace Fog::Skills