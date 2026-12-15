#include "AI/AI_types.h"
#include "AI/CFast.h"
#include "AI/EnumFunc.h"
#include "AI/ProtFunc.h"

/* 0x004F1E30 */
unsigned char __cdecl fn_ucGetFunctionUltraOperator(enum tdeFuncId_ eFuncId)
{
    return a_stFunctionTable[eFuncId].bUltraFunctionFlag;
}

/* 0x004F1E40 */
tdp_fn_p_stFunctionFunctionPtr __cdecl fn_p_fn_pGetFunctionFunctionPtr(enum tdeFuncId_ eFuncId)
{
    return a_stFunctionTable[eFuncId].p_fn_p_stFunctionFunction;
}
