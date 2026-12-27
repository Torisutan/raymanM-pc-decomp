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

extern long FUN_0049C7F0(HIE_tdstSuperObject *hPerso);
extern long FUN_0049C8E0(HIE_tdstSuperObject *hPerso);
extern long FUN_0040FB40(HIE_tdstSuperObject *hPerso);
extern long FUN_0049B710(void);
extern long FUN_0049B730(void);
extern long FUN_0049C900(void);
extern long FUN_0049EF90(void);
extern long FUN_0049C970(void);
extern long FUN_0049C980(void);
extern char *FUN_0049CA20(long l1);
extern char FUN_0049CAB0(void);
extern long FUN_0049B660(void);
extern long FUN_0049B430(void);
extern float FUN_0049CAD0(void);
extern char FUN_0049CAF0(void);
extern float FUN_0049CB10(void);
extern long FUN_0049B500(char *szText1, char *szText2, long l3);
extern long FUN_0049B470(long l1);
extern long FUN_0049B5D0(long l1, char *szText, char *szResult);
extern long FUN_0049B590(void);
extern long __stdcall SND_fn_s32GetSoundHandleState(HIE_tdstSuperObject *hPerso, long lType, long l3);
extern long g_lSoundObjectTypeAnim, g_lSoundObjectTypeVoice, g_lSoundObjectTypeMenu, g_lSoundObjectTypeMusic, g_lSoundObjectTypeAmbiance;

tdstNodeInterpret *FUN_00500830(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	switch (eFuncId)
	{
	case eFunc_NetGetClientID:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049B710());
		break;

	case eFunc_NetGetPlayerID:
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049B730());
		break;

	case eFunc_NetGetCurrentTime:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049C900());
		break;

	case eFunc_RM410:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049EF90());
		break;

	case eFunc_RM411:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049C970());
		break;

	case eFunc_RM413:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049C980());
		break;

	case eFunc_RM414:
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_String(p_stValue, FUN_0049CA20(M_GetSetParam_lValue(&stParam)));
		break;

	case eFunc_RM415:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049CAB0());
		break;

	case eFunc_RM416:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049B660());
		break;

	case eFunc_RM417:
		if (FUN_0049B660() == 3)
		{
			M_Full_GetSetParam_Integer(p_stValue, FUN_0049B430());
		}
		else
		{
			M_Full_GetSetParam_Integer(p_stValue, 0);
		}

	case eFunc_RM422:
		M_Full_GetSetParam_Float(p_stValue, FUN_0049CAD0());
		break;

	case eFunc_RM423:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049CAF0());
		break;

	case eFunc_RM424:
		M_Full_GetSetParam_Float(p_stValue, FUN_0049CB10());
		break;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}

	return p_stTree;
}

tdstNodeInterpret *FUN_00500AD0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	if (eFuncId == eFunc_RM418)
	{
		long hText1, hText2;

		M_EvalNextParameter(&stParam);
		hText1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		hText2 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049B500(FON_fn_szGetTextPointerForHandle(hText1), FON_fn_szGetTextPointerForHandle(hText2), M_GetSetParam_lValue(&stParam)));
		return p_stTree;
	}
	if (eFuncId == eFunc_RM419)
	{
		M_EvalNextParameter(&stParam);
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049B470(M_GetSetParam_lValue(&stParam)));
		return p_stTree;
	}
	if (eFuncId == eFunc_RM420)
	{
		char szText[256];
		long l1;

		M_EvalNextParameter(&stParam);
		l1 = M_GetSetParam_lValue(&stParam);
		M_EvalNextParameter(&stParam);
		if (FUN_0049B5D0(l1, FON_fn_szGetTextPointerForHandle(M_GetSetParam_lValue(&stParam)), szText))
		{
			M_Full_GetSetParam_String(p_stValue, szText);
		}
		else
		{
			M_Full_GetSetParam_String(p_stValue, "");
		}
		return p_stTree;
	}
	if (eFuncId == eFunc_RM421)
	{
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049B590());
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

tdstNodeInterpret *FUN_005005C0(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	long lType;
	tdstGetSetParam stParam;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	switch (eFuncId)
	{
	case eFunc_RM426:
		lType = g_lSoundObjectTypeAnim;
		break;
	case eFunc_RM427:
		lType = g_lSoundObjectTypeVoice;
		break;
	case eFunc_RM428:
		lType = g_lSoundObjectTypeMusic;
		break;
	case eFunc_RM429:
		lType = g_lSoundObjectTypeAmbiance;
		break;
	case eFunc_RM430:
		lType = g_lSoundObjectTypeMenu;
		break;
	default:
		lType = -1;
		break;
	}
	M_EvalNextParameter(&stParam);
	M_Full_GetSetParam_Integer(p_stValue, SND_fn_s32GetSoundHandleState(p_SuperObjPerso, lType, M_GetSetParam_lValue(&stParam)));
	return p_stTree;
}

tdstNodeInterpret *FUN_00500720(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	switch (eFuncId)
	{
	case eFunc_NetGetPersoRole:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049C7F0(hNewSuperObjPerso));
		return p_stTree;

	case eFunc_NetGetCreationTime:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0049C8E0(hNewSuperObjPerso));
		return p_stTree;

	case eFunc_ActGetAlwaysGenerator:
		{
			HIE_tdstSuperObject *hGenerator;
			long lIndex;

			lIndex = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType - C_AlwaysObjectType;
			hGenerator = lIndex >= 0 ? g_stAlways.d_hAlwaysGenerator[lIndex] : NULL;
			M_Full_GetSetParam_Perso(p_stValue, hGenerator);
			return p_stTree;
		}

	case eFunc_RM412:
		M_Full_GetSetParam_Integer(p_stValue, FUN_0040FB40(hNewSuperObjPerso));
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

tdstNodeInterpret *FUN_00500A50(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	if (eFuncId == eFunc_RM409)
	{
		long lNumber = 0;
		MS_tdxHandleTo3dData h_3dData = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;
		tdxHandleToState hCurrentState = h_3dData->h_CurrentState;
		tdxHandleToState hState = LST2_M_StaticGetFirstElement(&h_3dData->h_Family->hForStateArray);

		while (hState != NULL && hState != hCurrentState)
		{
			hState = LST2_M_StaticGetNextElement(hState);
			lNumber++;
		}
		M_Full_GetSetParam_Integer(p_stValue, lNumber);
		return p_stTree;
	}

	M_AIFatalError(E_uwAIFatalNotValidFunction);
	return p_stTree;
}

long FUN_0040FB40(HIE_tdstSuperObject *hPerso)
{
    return 0;
}
