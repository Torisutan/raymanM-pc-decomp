#include "AI/AI_types.h"
#include "AI/AI_Struc.h"
#include "AI/DsgVarTable.h"
#include "AI/DsgMem.h"
#include "AI/ProtVar.h"

/* 0x004EBC10 */
tdp_fn_ucGetDsgVarFunctionPtr fn_p_fn_pGetDsgVarGetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId)
{
	return(a_stDsgVarTypeTable[eDsgVarTypeId].p_fn_ucGetDsgVarFunction);
}
