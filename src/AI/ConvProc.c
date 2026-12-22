#include "AI.h"
#include "AI/CFast.h"
#include "AI/EnumProc.h"

#include "AI/ProtProc.h"
#if defined(RAYMAN2_ADVANCED_SETTINGS)
#endif
#if defined(RAYMAN2_DREAMCAST_LEVELS)
#endif

tdstProcedureEntry a_stProcedureTable[eNbProcedure] =
{
#define M_DEFINE_PROCEDURE(a,b,english,c,d,e,f) { d, f },
#include "AI/DefProc.h"
#undef M_DEFINE_PROCEDURE
};
typedef char AI_PC_ac_CheckNbProcedure[(eNbProcedure == 866) ? 1 : -1];

/* 0x004ECAF0 */
unsigned char __cdecl fn_ucGetProcedureUltraOperator(enum tdeProcedureId_ eProcId)
{
    return (a_stProcedureTable[eProcId].bUltraProcedureFlag);
}

/* 0x004ECB00 */
tdp_fn_p_stProcedureFunctionPtr __cdecl fn_p_fn_pGetProcedureFunctionPtr(enum tdeProcedureId_ eProcedureId)
{
    return a_stProcedureTable[eProcedureId].p_fn_p_stProcedureFunction;
}
