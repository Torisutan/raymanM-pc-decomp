#include <string.h>
#include "AI/AI_types.h"
#include "AI/AI_Struc.h"
#include "AI/DsgVarTable.h"
#include "GMT/GMT_types.h"
#include "GAM/GAM_types.h"
#include "HIE/HieSpObj.h"
#include "AI/DsgMem.h"
#include "AI/List.h"
#include "FON/FonPub.h"
#include "AI/AITools.h"
#include "AI/ProtVar.h"

/* 0x004EBBC0 */
unsigned char __cdecl fn_ucSetDsgVar(unsigned char ucId, unsigned char ucIndex,
                                     AI_tdstMind *p_stPerso, AI_tdstGetSetParam *p_stGetSetParam)
{
	tdeDsgVarTypeId eDsgVarTypeId=M_GetDsgVarType(p_stPerso,ucId);
	tdp_fn_ucSetDsgVarFunctionPtr p_fn_ucSetDsgVar=fn_p_fn_pGetDsgVarSetFunctionPtr(eDsgVarTypeId);
    void *pMyVarAddr=(void*) M_GetDsgVarAddr(p_stPerso,ucId);

	return(p_fn_ucSetDsgVar(pMyVarAddr,ucIndex,p_stGetSetParam));
}
