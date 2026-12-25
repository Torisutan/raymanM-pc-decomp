#include "CPA_std.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/Intell.h"
#include "AI/AITools.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/STRUCTUR/Objects.h"
#include "GAM/Actions/MSlight.h"
#include "GLI/light.h"
#include "GLI/Material.h"
#include "AI/AIMacros.h"
#define _WP_D_WAYPOINT_FRIEND_
#include "AI/WPWayPt.h"
#include "AI/Array.h"
#include "COL/CollObj.h"
#include "AI/ConvProc.h"
#include "AI/EnumVar.h"
#include "AI/WPgraphe.h"
#include "ai/dataray2.h"
#include "ai/ai_struc.h"
#include "AI/DsgMem.h"
#include "GAM/SOL.h"
#include "GAM/Actions/3dData.h"
#include "GLD/GLD_Pub.h"
#include "AI/GSParam.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "SPO/HieExt.h"
#include "GAM/ZdxStuff.h"

extern void fn_v_TranslateSOL_FromWhere(struct tdstSuperObjectLinks_* _hSOL, MTH3D_tdstVector* _p_stCoordinatesAfter, tdeProcedureId _eProcId);

extern void MAT_fn_vSetRotationVectors(MAT_tdstTransformation *, MTH3D_tdstVector *, MTH3D_tdstVector *, MTH3D_tdstVector *);
extern void GAM_fn_vAddMovedOneToTable(HIE_tdstSuperObject *_hSpo, MTH3D_tdstVector *_p_stMove);
extern tdstNodeInterpret *fn_v_TranslateObjectsLinkedToSpos(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue, MTH3D_tdstVector *p_stMove, HIE_tdstSuperObject *hSpo, unsigned char ucNbArrays);
extern void MAT_fn_vScale(MAT_tdstTransformation *hTransform, MTH3D_tdstVector *p_stScale);
extern void MAT_fn_vInvert(MAT_tdstTransformation *hDest, MAT_tdstTransformation *hSource);
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *p_stDest, MAT_tdstTransformation *hTransform, MTH3D_tdstVector *p_stSource);

#include "AI/AI_Erm.h"
extern void fn_vSetDistanceActMin(float xDistACT);
extern void fn_vSetDistanceActMax(float xDistACT);
extern unsigned char fn_ucGetDsgVarComport(void *pMyVarAddr, unsigned char ucIndex, tdstGetSetParam *p_stGetSetParam);
extern tdstNodeInterpret *fn_p_stEvalSubRoutine(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue, tdstMacro *p_stMacro);

#include "AI/AI_Erm.h"
extern void fn_vAddSubAnimation(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim, unsigned char bStop, unsigned long ulLoop);
extern void fn_vRemoveSubAnimation(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim);
extern void fn_vStopSubAnimationAtEnd(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim);
extern void fn_vSetCustombitSubAnim(HIE_tdstSuperObject *_hCharacter, unsigned long ulNumberOfSubAnim, unsigned long ulBitNumber, long bValue);

extern int fn_b_ObjectAlreadyTreatedWithSPO(int _iNbOfTreatedObjects, void **_p_a_TreatedObjects, void *hObject);
extern void fn_v_TranslateOneSpoImmediateTeleportation(HIE_tdstSuperObject *_hSpo, MTH3D_tdstVector *_p_stTranslation);
extern void fn_v_TranslateOneWaypointImmediateTeleportation(WP_tdhWayPoint _hWP, MTH3D_tdstVector *_p_stTranslation);
extern void fn_v_TranslateOneCharacterImmediateTeleportation(HIE_tdstSuperObject *_hPerso, MTH3D_tdstVector *_p_stTranslation);
extern void fn_v_RotateOneSpoLinkedToOneSPO(HIE_tdstSuperObject *_hSpo, MAT_tdstTransformation *_p_stRotation);
extern void fn_v_RotateOneWayPointLinkedToOneSPO(WP_tdhWayPoint _hWP, MAT_tdstTransformation *_p_stRotation);
extern void fn_v_RotateOneCharacterLinkedToOneSPO(HIE_tdstSuperObject *_hPerso, MAT_tdstTransformation *_p_stRotation);
extern long WPG_fn_lNumberOfWaypointOfGraph(WP_tdHandleOfGraph hGraph);
extern void MAT_fn_vNormalize(MAT_tdstTransformation *hTransform);
extern void MAT_fn_vCompose(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hA, MAT_tdstTransformation *_hB);

extern void RAY_vComputeAllSector(HIE_tdstSuperObject *p_stSuperObj, long bShadows);

tdstNodeInterpret *fn_p_stCode4AirPointsProcedures(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	{
	float xSign = 1.0f;
	M_EvalNextParameter(&stParam);
	switch (eProcedureId)
	{
	case eProc_FixePointsDair:
	case eProc_InitPointsDair:
		stExtendDatas4Ray.xAirPoints4Ray = M_GetSetParam_xValue(&stParam);
		break;
	case eProc_FixePointsDairMax:
	case eProc_InitPointsDairMax:
		stExtendDatas4Ray.xAirPointsMax4Ray = M_GetSetParam_xValue(&stParam);
		break;
	case eProc_EnlevePointsDair:
		xSign = -1.0f;
	case eProc_AjoutePointsDair:
		stExtendDatas4Ray.xAirPoints4Ray += xSign * M_GetSetParam_xValue(&stParam);
		if (stExtendDatas4Ray.xAirPoints4Ray > stExtendDatas4Ray.xAirPointsMax4Ray)
			stExtendDatas4Ray.xAirPoints4Ray = stExtendDatas4Ray.xAirPointsMax4Ray;
		else if (stExtendDatas4Ray.xAirPoints4Ray < 0.0f)
			stExtendDatas4Ray.xAirPoints4Ray = 0.0f;
		break;
	case eProc_EnlevePointsDairMax:
		xSign = -1.0f;
	case eProc_AjoutePointsDairMax:
		stExtendDatas4Ray.xAirPointsMax4Ray += xSign * M_GetSetParam_xValue(&stParam);
		if (stExtendDatas4Ray.xAirPointsMax4Ray < 0.0f)
			stExtendDatas4Ray.xAirPointsMax4Ray = 0.0f;
		if (stExtendDatas4Ray.xAirPoints4Ray > stExtendDatas4Ray.xAirPointsMax4Ray)
			stExtendDatas4Ray.xAirPoints4Ray = stExtendDatas4Ray.xAirPointsMax4Ray;
		break;
	}
	}
	return p_stTree;
}

/* 0x004D18A0 */
tdstNodeInterpret* fn_p_stCode4MagicPointsProcedures(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    unsigned char iMagicPoints;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    iMagicPoints = (unsigned char)stParam.uParam.ulValue;
    switch (eProcedureId) {
    case eProc_FixePointsDeMagie:
    case eProc_InitPointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray = iMagicPoints;
        return p_stTree;
    case eProc_FixePointsDeMagieMax:
    case eProc_InitPointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray = iMagicPoints;
        return p_stTree;
    case eProc_AjoutePointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray += iMagicPoints;
        if (stExtendDatas4Ray.iMagicPoints4Ray > stExtendDatas4Ray.iMagicPointsMax4Ray)
            stExtendDatas4Ray.iMagicPoints4Ray = stExtendDatas4Ray.iMagicPointsMax4Ray;
        return p_stTree;
    case eProc_EnlevePointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray -= iMagicPoints;
        if (stExtendDatas4Ray.iMagicPoints4Ray < 0)
            stExtendDatas4Ray.iMagicPoints4Ray = 0;
        return p_stTree;
    case eProc_AjoutePointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray += iMagicPoints;
        return p_stTree;
    case eProc_EnlevePointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray -= iMagicPoints;
        if (stExtendDatas4Ray.iMagicPointsMax4Ray < 0)
            stExtendDatas4Ray.iMagicPointsMax4Ray = 0;
        return p_stTree;
    }
    return p_stTree;
}

/* 0x004D1AF0 */
tdstNodeInterpret* fn_p_stSetLocalLightOnOff(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    unsigned char bOnOff;
    HIE_tdstSuperObject* p_SuperObjPersoTreated;
    struct tdstMSLight_* hMSLight;
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    if (eProcedureId == eProc_FixeLumierePersoOnOff) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_SuperObjPersoTreated = fn_h_StandardGameGetSuperObject(((tdstEngineObject*)stParam.uParam.lValue)->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        bOnOff = (unsigned char)stParam.uParam.lValue;
        hMSLight = p_SuperObjPersoTreated->hLinkedObject.p_stCharacter->h_MSLight;
        if (!hMSLight)
            return p_stTree;
        fn_vMSLightSetOnOff(hMSLight, bOnOff);
        return p_stTree;
    }
    return p_stTree;
}

extern int strcasecmp(const char* s1, const char* s2);
extern void fn_vSetDistanceWaypointMin(float xDistWP);
extern void fn_vSetDistanceWaypointMax(float xDistWP);
extern void HIE_fn_SO_vSetOutLineMode(HIE_tdstSuperObject * _hSO, char bMode, unsigned int ulColor);

tdstNodeInterpret *fn_p_stSetLight(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	GLI_tdxHandleToLight hLight = NULL;
	float xNear, xFar;
	GEO_tdstColor stColor;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	if (eProcedureId != eProc_CalculeLumiere && eProcedureId != eProc_CalculeLumiereAvecOmbres)
	{
		M_EvalNextParameter(&stParam);
		hLight = (GLI_tdxHandleToLight)M_GetSetParam_lValue(&stParam);
	}
	switch (eProcedureId)
	{
	case eProc_FixeLumiereStaticOnOff:
		M_EvalNextParameter(&stParam);
		GLI_xSetLightState(hLight, M_GetSetParam_ucValue(&stParam));
		return p_stTree;
	case eProc_FixeLumiereStaticNearFar:
		M_EvalNextParameter(&stParam);
		xNear = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		xFar = M_GetSetParam_xValue(&stParam);
		GLI_vSetLightNearFar(hLight, xNear, xFar);
		return p_stTree;
	case eProc_FixeLumiereStaticColor:
		M_EvalNextParameter(&stParam);
		stColor.xR = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stColor.xG = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stColor.xB = M_GetSetParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stColor.xA = M_GetSetParam_xValue(&stParam);
		GLI_xSetLightColor(hLight, &stColor);
		return p_stTree;
	case eProc_CalculeLumiere:
		RAY_vComputeAllSector(SECT_hFatherSector, 0);
		return p_stTree;
	case eProc_CalculeLumiereAvecOmbres:
		RAY_vComputeAllSector(SECT_hFatherSector, 1);
		return p_stTree;
	}
	return p_stTree;
}

tdstNodeInterpret *fn_p_stSetRadiusWP(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam1, stParam2;

	M_EvalNextTwoParameter();
	WP_fnv_WayPoint_SetRadius(M_GetSetParam_WayPointValue(&stParam1), M_GetSetParam_xValue(&stParam2));
	return p_stTree;
}

tdstNodeInterpret *fn_p_stSetCoordWP(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam1, stParam2;
	WP_tdhWayPoint hWP;
	MTH3D_tdstVector stVertex;

	M_EvalNextTwoParameter();
	hWP = M_GetSetParam_WayPointValue(&stParam1);
	MTH3D_M_vCopyVector(&stVertex, &M_GetSetParam_stVertexValue(&stParam2));

	if (WP_fnb_WayPoint_IsDynamic(hWP))
	{
		switch (M_eProcedureIdInterpret(p_stTree-1))
		{
		case eProc_SetPositionRelWP:
			WP_fnv_WayPoint_SetVertex(hWP, &stVertex);
			break;
		case eProc_SetPositionAbsWP:
			{
				MAT_tdstTransformation *hMatrix = hWP->m_hSuperObject->hGlobalMatrix;

				MAT_fn_vInvert(hMatrix, hMatrix);
				MAT_fn_vApplyOnVertex(&stVertex, hMatrix, &stVertex);
				MTH3D_M_vCopyVector(&hWP->m_stVertex, &stVertex);
			}
			break;
		}
	}
	else
		WP_fnv_WayPoint_SetVertex(hWP, &stVertex);
	return p_stTree;
}

tdstNodeInterpret *fn_p_stACTSetRangeValue(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;

	M_EvalNextParameter(&stParam);
	fn_vSetDistanceActMin(M_GetSetParam_xValue(&stParam));
	M_EvalNextParameter(&stParam);
	fn_vSetDistanceActMax(M_GetSetParam_xValue(&stParam));
	return p_stTree;
}

tdstNodeInterpret* fn_p_stWPSetRangeValue(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vSetDistanceWaypointMin(stParam.uParam.xValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fn_vSetDistanceWaypointMax(stParam.uParam.xValue);
    return p_stTree;
}

tdstNodeInterpret *fn_p_stMiscProcOnTypeOfWP(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	WP_tdHandleOfGraph hGraph;
	WP_tdhWayPoint hWayPoint;
	WP_tdhGraphNode hNode, hTheNode;
	long i;
	long lTypeOfWP, lValue;

	M_EvalNextParameter(&stParam);
	hGraph = M_GetSetParam_GraphValue(&stParam);
	M_EvalNextParameter(&stParam);
	hWayPoint = M_GetSetParam_WayPointValue(&stParam);
	M_EvalNextParameter(&stParam);
	lTypeOfWP = M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lValue = M_GetSetParam_ucValue(&stParam);

	hTheNode = NULL;
	LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hNode, i)
	{
		if (hNode->m_hWayPoint == hWayPoint)
		{
			hTheNode = hNode;
			break;
		}
	}
	if (lValue == 2)
	{
		LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hNode, i)
			hNode->m_lTypeOfWP &= ~lTypeOfWP;
	}
	else if (lValue == 3)
	{
		LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hNode, i)
			hNode->m_lTypeOfWP = 0;
	}
	if (hTheNode != NULL)
	{
		switch (lValue)
		{
		case 0:
		case 2:
			hTheNode->m_lTypeOfWP |= lTypeOfWP;
			break;
		case 1:
		case 3:
			hTheNode->m_lTypeOfWP = lTypeOfWP;
			break;
		case 4:
			hTheNode->m_lTypeOfWP &= ~lTypeOfWP;
			break;
		case 5:
			hTheNode->m_lTypeOfWP = 0;
			break;
		}
	}
	return p_stTree;
}

tdstNodeInterpret *fn_p_stFixePositionFade(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hSpo;
	MAT_tdstTransformation *hMatrix;
	long lX, lY;
	MTH3D_tdstVector stVertex, stScale;

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	HIE_fn_SO_vSetSuperimposedFlag(hSpo);
	fn_vRemoveObjectInSectorList(hSpo);
	hMatrix = hSpo->hLocalMatrix;
	M_EvalNextParameter(&stParam);
	lX = M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	lY = M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	GLI_vGet3DVertexFromScreenPos(&g_stEngineStructure.a_stFixViewportAttr[0], &stVertex, (float)lX / 100.0f, (float)lY / 100.0f, (float)M_GetSetParam_lValue(&stParam) / 1000.0f);
	POS_fn_vSetTranslationVectorInlined(hMatrix, &stVertex);
	stScale.xZ = stScale.xX = (float)g_stEngineStructure.a_stFixViewportAttr[0].dwWidth / 640.0f;
	stScale.xY = 1.0f;
	MAT_fn_vScale(hMatrix, &stScale);
	return p_stTree;
}

tdstNodeInterpret* fn_p_stSetZDxSize(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    int lZoneNumber;
    COL_tdstCollideObject* hGeoObj;
    tdeProcedureId eProcedureId;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uParam.lValue;
    switch (eProcedureId) {
    case eProc_SetZDMSizeSphere:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hNewSuperObjPerso);
        break;
    case eProc_SetZDDSizeCone:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hNewSuperObjPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(40, 0);
        return p_stTree;
    }
    if (hGeoObj) {
        switch (eProcedureId) {
        case eProc_SetZDMSizeSphere:
            if (*hGeoObj->d_xListOfElementsTypes == 7) {
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                { float xRadius = stParam.uParam.xValue; COL_vSetRadiusOfIndexedSphere(hGeoObj, 0, 0, xRadius); }
            }
            return p_stTree;
        case eProc_SetZDDSizeCone:
            fn_vOnAIErm_M_UpdateLastError(39, 0);
            return p_stTree;
        default:
            break;
        }
    }
    return p_stTree;
}

tdstNodeInterpret* fn_p_stPlayAutoDemo(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    char* p_cMapName;
    char* p_cDemoName;
    char* p_cNextMapName;
    char szDemoName[0x28];
    p_cDemoName = p_cMapName = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    DEMO_fn_vSetTestInputDuringDemo((unsigned char)stParam.uParam.ulValue);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_cNextMapName = fn_szGetStringFromTextOrStringParam(&stParam);
    if (*p_cNextMapName == '*') {
        DEMO_fn_vSetMapToLoadWhenDemoFinished(fn_p_szGetLevelName());
    } else {
        DEMO_fn_vSetMapToLoadWhenDemoFinished(p_cNextMapName);
    }
    GAM_fn_vGetRandomMapAndDemoName(&p_cMapName, &p_cDemoName);
    if (!p_cMapName)
        return p_stTree;
    GAM_fn_vAskToChangeLevel(p_cMapName, 1);
    sprintf(szDemoName, "Demos\\%s\\%s", p_cMapName, p_cDemoName);
    DEMO_fn_vAskToLoadDemo(szDemoName);
    DEMO_fn_vPrepareForRead(2);
    return p_stTree;
}

tdstNodeInterpret *fn_p_stSetSPOCoordinates(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hSpo;
	MTH3D_tdstVector *p_stCoordinates;
	MTH3D_tdstVector stBefore, stMove;
	unsigned char ucNbArrays;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	p_stCoordinates = &M_GetSetParam_stVertexValue(&stParam);
	{
		MTH3D_tdstVector *p_stVector = (MTH3D_tdstVector *)&hSpo->hGlobalMatrix->stTransformMatrix.stCol_3;
		MTH3D_M_vCopyVector(&stBefore, p_stVector);
	}
	MTH3D_M_vSubVectorASM(&stMove, p_stCoordinates, &stBefore);
	POS_fn_vSetTranslationVectorInlined(hSpo->hGlobalMatrix, &M_GetSetParam_stVertexValue(&stParam));
	hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
	HIE_fn_vComputeNewRelativeMatrix(hSpo);
	GAM_fn_vAddMovedOneToTable(hSpo, &stMove);

	switch (eProcedureId)
	{
	case eProc_SetCoordinates:
		return p_stTree;
	case eProc_SetCoordinatesAndMoveType1:
		ucNbArrays = 1;
		break;
	case eProc_SetCoordinatesAndMoveType2:
		ucNbArrays = 2;
		break;
	case eProc_SetCoordinatesAndMoveType3:
		ucNbArrays = 3;
		break;
	case eProc_SetCoordinatesAndMoveType4:
		ucNbArrays = 4;
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	p_stTree = fn_v_TranslateObjectsLinkedToSpos(p_SuperObjPerso, p_stTree, &stParam, &stMove, hSpo, ucNbArrays);
	return p_stTree;
}

/* 0x004D4BC0 */
tdstNodeInterpret* fn_p_stSetSOLCoordinates_SPOParam(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcId;
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hSpo;
    tdstSuperObjectLinks* hSOL;
    MTH3D_tdstVector* p_stCoordinatesAfter;
    eProcId = (p_stTree - 1)->uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSpo = (HIE_tdstSuperObject*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stCoordinatesAfter = &stParam.uParam.stVectorValue;
    hSOL = SOL_SearchSOLFromSPO(hSpo);
    if (!hSOL)
        return p_stTree;
    fn_v_TranslateSOL_FromWhere(hSOL, p_stCoordinatesAfter, eProcId);
    return p_stTree;
}

/* 0x004D4C20 */
tdstNodeInterpret* fn_p_stSetSOLCoordinates_SOLParam(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcId;
    tdstGetSetParam stParam;
    struct tdstSuperObjectLinks_* hSOL;
    MTH3D_tdstVector* p_stCoordinatesAfter;
    eProcId = (p_stTree - 1)->uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSOL = (struct tdstSuperObjectLinks_*)stParam.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stCoordinatesAfter = &stParam.uParam.stVectorValue;
    if (!hSOL)
        return p_stTree;
    fn_v_TranslateSOL_FromWhere(hSOL, p_stCoordinatesAfter, eProcId);
    return p_stTree;
}

tdstNodeInterpret *fn_p_stSubAnimProc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	tdstGetSetParam stParam;
	unsigned long ulSubAnimNumber;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	ulSubAnimNumber = M_GetSetParam_ulValue(&stParam);

	switch (eProcedureId)
	{
	case eProc_StartSubAnim:
		{
			unsigned char bStop;

			M_EvalNextParameter(&stParam);
			bStop = (unsigned char)(M_GetSetParam_lValue(&stParam) != 0);
			M_EvalNextParameter(&stParam);
			fn_vAddSubAnimation(hNewSuperObjPerso, ulSubAnimNumber, bStop, M_GetSetParam_ulValue(&stParam));
			return p_stTree;
		}
	case eProc_StopSubAnim:
		fn_vRemoveSubAnimation(hNewSuperObjPerso, ulSubAnimNumber);
		break;
	case eProc_EndSubAnim:
		fn_vStopSubAnimationAtEnd(hNewSuperObjPerso, ulSubAnimNumber);
		break;
	case eProc_WriteCustomBitSubAnim:
		{
			unsigned long ulBitNumber;

			M_EvalNextParameter(&stParam);
			ulBitNumber = M_GetSetParam_ulValue(&stParam);
			M_EvalNextParameter(&stParam);
			fn_vSetCustombitSubAnim(hNewSuperObjPerso, ulSubAnimNumber, ulBitNumber, M_GetSetParam_lValue(&stParam));
			break;
		}
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return p_stTree;
}

/* 0x004D4F70 */
tdstNodeInterpret* fn_p_stSetCharacterMaskedForResearch(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    HIE_tdstSuperObject* hCharacter;
    tdstGetSetParam stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharacter = fn_h_StandardGameGetSuperObject(((tdstEngineObject*)stParam.uParam.lValue)->h_StandardGame);
    fn_vSetCharacterMaskedForResearch(hCharacter);
    return p_stTree;
}

tdstNodeInterpret* fn_p_stSetOutlineMode(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hSuperObj;
    unsigned int ulRed;
    unsigned int ulGreen;
    unsigned char bMode;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_SetOutlineMode:
        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
        break;
    case eProc_SetOutlineModeSPO:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj = (HIE_tdstSuperObject*)stParam.uParam.lValue;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        return p_stTree;
    }
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    bMode = (unsigned char)stParam.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulRed = stParam.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulGreen = stParam.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    HIE_fn_SO_vSetOutLineMode(hSuperObj, bMode, stParam.uParam.ulValue | ((ulRed << 16) | (ulGreen << 8)));
    return p_stTree;
}

tdstNodeInterpret *fn_p_stSHWSetDynShadow(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	tdstGetSetParam stParam;
	MS_tdxHandleTo3dData h_3dData;
	unsigned char ucLevel;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	h_3dData = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;

	switch (eProcedureId)
	{
	case eProc_SetDynShadowLevel:
		M_EvalNextParameter(&stParam);
		ucLevel = M_GetSetParam_ucValue(&stParam);
		if (ucLevel >= 1)
			h_3dData->ucShadowRecLevel = ucLevel;
		else
			h_3dData->ucShadowRecLevel = 1;
		break;
	case eProc_SetDynShadowClosed:
		M_EvalNextParameter(&stParam);
		h_3dData->ucIsShadowClosed = M_GetSetParam_ucValue(&stParam);
		break;
	case eProc_SetDynShadowSensitive:
		M_EvalNextParameter(&stParam);
		if (M_GetSetParam_ucValue(&stParam))
			hNewSuperObjPerso->lDrawModeMask |= 0x200;
		else
			hNewSuperObjPerso->lDrawModeMask &= ~0x200;
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return p_stTree;
}

/* 0x004D5180 */
tdstNodeInterpret* fn_p_stPS2SetLanguageProc(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdstGetSetParam stParam;
    tdeProcedureId eProcedureId;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_PS2_SetCurrentLanguage:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        return p_stTree;
    }
    return p_stTree;
}

/* 0x004D51C0 */
tdstNodeInterpret* fn_p_stSetDiscreetSpeed(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hSuperObj;
    tdst3dData* h_3dData;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
    h_3dData = hSuperObj->hLinkedObject.p_stCharacter->h_3dData;
    switch (eProcedureId) {
    case eProc_DiscreetSpeed:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        h_3dData->bDiscreetSpeed = (unsigned char)stParam.uParam.ulValue;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }
    return p_stTree;
}

/* 0x004D5310 */
tdstNodeInterpret* fn_p_stCode4InternalLights(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree)
{
    tdeProcedureId eProcedureId;
    tdstGetSetParam stParam;
    HIE_tdstSuperObject* hSuperObj;
    eProcedureId = (p_stTree - 1)->uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
    switch (eProcedureId) {
    case eProc_ActivateInternalLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->lIL_Status = (unsigned char)stParam.uParam.ulValue;
        break;
    case eProc_SetInternalLightParams:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_AmbientColor.xX = stParam.uParam.stVectorValue.xX;
        hSuperObj->stIL_AmbientColor.xY = stParam.uParam.stVectorValue.xY;
        hSuperObj->stIL_AmbientColor.xZ = stParam.uParam.stVectorValue.xZ;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_ParallelDirection.xX = stParam.uParam.stVectorValue.xX;
        hSuperObj->stIL_ParallelDirection.xY = stParam.uParam.stVectorValue.xY;
        hSuperObj->stIL_ParallelDirection.xZ = stParam.uParam.stVectorValue.xZ;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_ParallelColor.xX = stParam.uParam.stVectorValue.xX;
        hSuperObj->stIL_ParallelColor.xY = stParam.uParam.stVectorValue.xY;
        hSuperObj->stIL_ParallelColor.xZ = stParam.uParam.stVectorValue.xZ;
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, 0);
        break;
    }
    return p_stTree;
}
