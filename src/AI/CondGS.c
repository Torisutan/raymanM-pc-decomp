#include "COL/COL.h"
#include "AI.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/StrIntel.h"
#include "AI/GSParam.h"
#include "AI/Operator.h"
#include "AI/ConvProc.h"
#include "AI/Intell.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "MEC.h"
#include "GAM/Family.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/STRUCTUR/State.h"
#include "SPO.h"
#include <string.h>
#include <stdlib.h>

extern char *FON_fn_szGetTextPointerForHandle(long lTextHandle);

#define M_GS_vGetVariableOwner(hOwner) \
    if (p_stTree->eType == 2) \
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner); \
    else \
        hOwner = p_SuperObjPerso;

extern long FUN_0049B750(HIE_tdstSuperObject *hPerso);
extern long FUN_0049C840(HIE_tdstSuperObject *hPerso);
extern long FUN_0049C870(HIE_tdstSuperObject *hPerso, unsigned char ucVarId);
extern long FUN_0049EEE0(char *p_cVariable1, char *p_cVariable2, HIE_tdstSuperObject **p_hPerso);
extern char FUN_0049C9A0(long lPlayer);

#include "COL/COL.h"
#include "AI.h"
#include "AI/ProtProc.h"
#include "AI/AI_Struc.h"
#include "AI/StrIntel.h"
#include "AI/GSParam.h"
#include "AI/Operator.h"
#include "AI/ConvProc.h"
#include "AI/Intell.h"
#include "AI/DsgMem.h"
#include "GAM.h"
#include "MEC.h"
#include "GAM/Family.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/STRUCTUR/State.h"
#include "SPO.h"
#include <string.h>
#include <stdlib.h>

#define M_GS_vGetVariableOwner(hOwner) \
    if (p_stTree->eType == 2) \
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner); \
    else \
        hOwner = p_SuperObjPerso;

extern long FUN_0049C870(HIE_tdstSuperObject *hPerso, long lVarId);

tdstNodeInterpret *FUN_00502330(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
	tdstGetSetParam stParam;

	if (M_eCondIdInterpret(p_stTree-1) == eCond_NetIsPlayerConnected)
	{
		M_EvalNextParameter(&stParam);
		*p_lValue = FUN_0049C9A0(M_GetSetParam_lValue(&stParam));
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

tdstNodeInterpret *FUN_005020C0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
	if (M_eCondIdInterpret(p_stTree-1) == eCond_NetNeedDataDescription)
	{
		*p_lValue = FUN_0049B750(p_SuperObjPerso);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidCondition);
	*p_lValue = FALSE;
	return p_stTree;
}

tdstNodeInterpret *FUN_00502100(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeCondId_ eCondId = M_eCondIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

	if (eCondId == eCond_NetWasPersoUpdated)
	{
		*p_lValue = FUN_0049C840(hNewSuperObjPerso);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidCondition);
	*p_lValue = FALSE;
	return p_stTree;
}

tdstNodeInterpret *FUN_00502160(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	struct AI_tdstMind_ *p_stMind;
	unsigned char ucVarId;
	enum tdeCondId_ eCondId = M_eCondIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

	M_vEvalNextVarId(p_stMind, ucVarId);

	if (eCondId >= eCond_NetWasBooleanUpdated && eCondId <= eCond_NetWasRealUpdated)
	{
		*p_lValue = FUN_0049C870(p_SuperObjPerso, ucVarId);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidCondition);
	*p_lValue = FALSE;
	return p_stTree;
}

tdstNodeInterpret *FUN_00502200(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, long *p_lValue)
{
	struct AI_tdstMind_ *p_stMind;
	unsigned char ucVarId;
	char *p_cVariable1, *p_cVariable2;
	enum tdeCondId_ eCondId = M_eCondIdInterpret(p_stTree-1);

	M_vEvalNextVarId(p_stMind, ucVarId);
	p_cVariable1 = M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);
	p_cVariable2 = M_GetDsgVarAddr(p_stMind, ucVarId);
	M_vEvalNextVarId(p_stMind, ucVarId);

	if (eCondId == eCond_NetGetEvent)
	{
		HIE_tdstSuperObject *hPerso;

		*p_lValue = FUN_0049EEE0(p_cVariable1, p_cVariable2, &hPerso);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}
