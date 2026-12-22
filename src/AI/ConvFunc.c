#include "AI.h"
#include "AI/CFast.h"
#include "AI/EnumFunc.h"
#if defined(RAYMAN2_DREAMCAST_LEVELS)
#endif

#include "AI/ProtFunc.h"

tdstFunctionEntry a_stFunctionTable[eNbFunc] =
{
#define M_DEFINE_FUNCTION(a,b,english,c,d,e,f,g) { d, g },
#include "AI/DefFunc.h"
#undef M_DEFINE_FUNCTION
};
typedef char AI_PC_ac_CheckNbFunc[(eNbFunc == 490) ? 1 : -1];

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
