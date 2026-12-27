#include "AI.h"
#include "AI/EnumCond.h"
#include "AI/ConvCst.h"
#include "AI/ProtCond.h"
#include "AI/CFast.h"

tdstConditionEntry a_stConditionTable[eNbCond]
=
{

		#define M_DEFINE_CONDITION(a,b,english,c,d,e,f) { d,f },
	#include "AI/DefCond.h"
	#undef M_DEFINE_CONDITION
}
;
typedef char AI_PC_ac_CheckNbCond[(eNbCond == 182) ? 1 : -1];

/* 0x004F1F40 */
unsigned char fn_ucGetConditionUltraOperator(enum tdeCondId_ eCondId)
{
  return(a_stConditionTable[eCondId].bUltraCondtionFlag);
}

/* 0x004F1F50 */
tdp_fn_p_stConditionFunctionPtr fn_p_fn_pGetConditionFunctionPtr(enum tdeCondId_ eCondId)
{
  return(a_stConditionTable[eCondId].p_fn_p_stConditionFunction);
}
