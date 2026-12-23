#include "CPA_std.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/GSParam.h"
#include "MTH/MTH3D.h"
#include "AI/Intell.h"
#include "GAM/ChanList.h"
#include "PCS/PCS_Str.h"
#include "COL/CollObj.h"
#include "GAM/ZdxStuff.h"
#include "GAM/Actions/3dData.h"
#include "PO/POProto.h"
#include "PCS/PCS_Prt.h"
#include "AI/WPgraphe.h"
#include "AI/WPWayPt.h"
#include "AI/AIMacros.h"
#include "GAM/Actions/MSWay.h"
#include "AI/ConvFunc.h"
#include "GAM/Caps.h"
#include "POS/PosPubSt.h"
#include "AI/EnumFunc.h"
#include "AI/VarType.h"
#include "AI/AITools.h"
#include "AI/FuncRay2.h"
#include "GAM/TextFrmt.h"
#include "MEC/dnmdynam.h"

extern float g_DistanceActMin;
extern float g_DistanceActMax;

extern HIE_tdstSuperObject* g_hCharacterMaskedForResearch;

#include "AI/AI_Erm.h"

#include "AI/AI_Erm.h"
extern WP_tdHandleOfGraph WPG_fn_hGetNearestGraph(MTH3D_tdstVector *_p_stPos);

/* 0x004DC6A0 */
void fn_vInitDistanceAct(void)
{
    g_DistanceActMin = 0.0f;
    g_DistanceActMax = 0.0f;
}

/* 0x004DC6C0 */
void fn_vSetDistanceActMin(float xDistACT)
{
    g_DistanceActMin = xDistACT;
}

/* 0x004DC6D0 */
void fn_vSetDistanceActMax(float xDistACT)
{
    g_DistanceActMax = xDistACT;
}

float FUN_004dc6e0(void)
{
    return g_DistanceActMin;
}

float FUN_004dc6f0(void)
{
    return g_DistanceActMax;
}

/* 0x004DD400 */
void fn_vInitRecherchePerso(void)
{
    g_hCharacterMaskedForResearch = NULL;
}

/* 0x004DD410 */
void fn_vSetCharacterMaskedForResearch(HIE_tdstSuperObject* hCharacter)
{
    g_hCharacterMaskedForResearch = hCharacter;
}

extern void MAT_M_vSetTranslation(MAT_tdstTransformation* h, MTH3D_tdstVector* v);
extern HIE_tdstSuperObject* fn_hGetNearestActorInSectorWithAnyCustombit(HIE_tdstSuperObject* _hMe, HIE_tdstSuperObject* _hSector, unsigned int _ulFilterCustomBits, tdeFuncId _eFuncId);

long FUN_004dd420(HIE_tdstSuperObject *hCharacter)
{
    return g_hCharacterMaskedForResearch == hCharacter;
}

tdstNodeInterpret *fn_p_stGetCloserNetwork(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	WP_tdHandleOfGraph hGraph;
	MTH3D_tdstVector stPos;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	M_EvalNextParameter(p_stValue);
	stPos = M_GetSetParam_stVertexValue(p_stValue);

	switch (eFuncId)
	{
	case eFunc_GetCloserNetwork:
		hGraph = WPG_fn_hGetNearestGraph(&stPos);
		M_Full_GetSetParam_Graph(p_stValue, hGraph);
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return p_stTree;
}

tdstNodeInterpret *fn_p_stGetSPOCoordinates(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hSpo;
	MTH3D_tdstVector stResult;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	MTH3D_M_vNullVector(&stResult);

	if (hSpo != NULL)
	{
		switch (eFuncId)
		{
		case eFunc_GetSPOCoordinates:
			{
				MTH3D_tdstVector *p_stVector = (MTH3D_tdstVector *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_3;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
			}
			break;
		case eFunc_GetSPOSighting:
			{
				MTH3D_tdstVector *p_stVector = (MTH3D_tdstVector *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_1;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
				MTH3D_M_vNegVector(&stResult, &stResult);
			}
			break;
		case eFunc_GetSPOHorizon:
			{
				MTH3D_tdstVector *p_stVector = (MTH3D_tdstVector *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_0;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
			}
			break;
		case eFunc_GetSPOBanking:
			{
				MTH3D_tdstVector *p_stVector = (MTH3D_tdstVector *)&hSpo->hLocalMatrix->stTransformMatrix.stCol_2;
				MTH3D_M_vCopyVector(&stResult, p_stVector);
			}
			break;
		default:
			M_AIFatalError(E_uwAIFatalNotValidFunction);
			break;
		}
	}
	M_Full_GetSetParam_p_stVertex(p_stValue, &stResult);
	return p_stTree;
}

tdstNodeInterpret* fn_p_stCINEGetGenerateEvent(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    int lLastEvent;
    char* p_szString;
    tdstGetSetParam stParam;
    CINE_tdstCine* hCine;
    eFuncId = *((tdeFuncId*)p_stTree - 2);
    if (eFuncId == eFunc_CINEGetGenerateEvent) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        hCine = CINE_fn_pFindCine(p_szString);
        if (hCine != NULL) {
            lLastEvent = hCine->lGenerateEvent;
            hCine->lGenerateEvent = 0;
        } else
            lLastEvent = 0;
        p_stValue->uParam.lValue = lLastEvent; p_stValue->eType = (tdeVariableType)6;
        return p_stTree;
    } else {
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
    }
    return p_stTree;
}
