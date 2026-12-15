#include "AI/AI_types.h"
#include "AI/CFast.h"
#include "AI/EnumProc.h"
#include "AI/ProtProc.h"

/* 0x004ECB00 */
tdp_fn_p_stProcedureFunctionPtr __cdecl fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId)
{
    return a_stProcedureTable[eProcedureId].p_fn_p_stProcedureFunction;
}
