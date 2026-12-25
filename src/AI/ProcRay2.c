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

/* 0x004D1290 */
tdstNodeInterpret *fn_p_stCode4FormateTexte(HIE_tdstSuperObject * p_SuperObjPerso, tdstNodeInterpret * p_stTree)
{
	tdstGetSetParam stParam;
	char *p_szStringFormat;
	char *p_szStringDestination;
	char *p_szStringModif;
	char szTempString[5];
	unsigned long ulTimeInMilli;
	unsigned long ulTimeInSec;
	unsigned long ulHour;
	unsigned long ulMinute;
	unsigned long ulSecond;
	unsigned long ulMilliSecond;
	unsigned long ulComplexDate;
	unsigned long ulYear;
	unsigned long ulMounth;
	unsigned long ulDay;
	char *pszStringFormat;
	char *pszStringSource;
	char *pszStringDestination;
	char szTmpString[255];

	switch (M_eProcedureIdInterpret(p_stTree-1))
	{
	case eProc_FormateTexteTime:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		ulTimeInMilli = stParam.uParam.ulValue;
		ulComplexDate = ulTimeInMilli;
		ulTimeInSec = ulTimeInMilli / 1000;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		p_szStringDestination = fn_szGetStringFromTextOrStringParam(&stParam);
		strcpy(p_szStringDestination, p_szStringFormat);
		ulHour = ulTimeInSec / 3600;
		ulMinute = (ulTimeInSec % 3600) / 60;
		ulSecond = ulTimeInSec % 60;
		ulMilliSecond = ulTimeInMilli % 1000;
		ulYear = ulComplexDate / 372;
		ulMounth = (ulComplexDate / 31) % 12;
		ulDay = ulComplexDate % 31;
		p_szStringModif = p_szStringDestination;
		while (*p_szStringModif != 0)
		{
			if (*p_szStringModif == '%')
			{
				if (((p_szStringModif[1] == 'y') || (p_szStringModif[1] == 'Y')) && ((p_szStringModif[2] == 'y') || (p_szStringModif[2] == 'Y')) && ((p_szStringModif[3] == 'y') || (p_szStringModif[3] == 'Y')))
				{
					sprintf(szTempString, "%04d", ulYear);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
					p_szStringModif[2] = szTempString[2];
					p_szStringModif[3] = szTempString[3];
				}
				if ((p_szStringModif[1] == 'y') || (p_szStringModif[1] == 'Y'))
				{
					sprintf(szTempString, "%04d", ulYear);
					p_szStringModif[0] = szTempString[2];
					p_szStringModif[1] = szTempString[3];
				}
				else if ((p_szStringModif[1] == 'n') || (p_szStringModif[1] == 'N'))
				{
					sprintf(szTempString, "%02d", ulMounth);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 'd') || (p_szStringModif[1] == 'D'))
				{
					sprintf(szTempString, "%02d", ulDay);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 'h') || (p_szStringModif[1] == 'H'))
				{
					sprintf(szTempString, "%02d", ulHour);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 'm') || (p_szStringModif[1] == 'M'))
				{
					sprintf(szTempString, "%02d", ulMinute);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else if ((p_szStringModif[1] == 's') || (p_szStringModif[1] == 'S'))
				{
					sprintf(szTempString, "%02d", ulSecond);
					p_szStringModif[0] = szTempString[0];
					p_szStringModif[1] = szTempString[1];
				}
				else
				{
					if (((p_szStringModif[1] == 'i') || (p_szStringModif[1] == 'I')) && ((p_szStringModif[2] == 'i') || (p_szStringModif[2] == 'I')))
					{
						sprintf(szTempString, "%03d", ulMilliSecond);
						p_szStringModif[0] = szTempString[0];
						p_szStringModif[1] = szTempString[1];
						p_szStringModif[2] = szTempString[2];
					}
					else if ((p_szStringModif[1] == 'i') || (p_szStringModif[1] == 'I'))
					{
						sprintf(szTempString, "%02d", ulMilliSecond);
						p_szStringModif[0] = szTempString[0];
						p_szStringModif[1] = szTempString[1];
					}
				}
			}
			p_szStringModif++;
		}
		break;
	case eProc_FormateTexte:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszStringSource = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		pszStringDestination = fn_szGetStringFromTextOrStringParam(&stParam);
		strcpy(szTmpString, pszStringSource);
		if (_stricmp(pszStringFormat, "\\0") != 0)
			strcat(szTmpString, pszStringFormat);
		strcpy(pszStringDestination, szTmpString);
		break;
	}
	return p_stTree;
}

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

extern void HIE_fn_SO_SetSuperImposedClipping(HIE_tdstSuperObject *_hSO, int _lTop, int _lLeft, int _lBottom, int _lRight);
extern void HIE_fn_SO_UnsetSuperImposedClipping(HIE_tdstSuperObject *_hSO);

/* 0x004D2100 */
tdstNodeInterpret *fn_p_stSPOSuperimpoed(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	unsigned char DestinationViewport = 0xff;
	unsigned char ViewportIndex = 4;
	HIE_tdstSuperObject *hNewSuperObjPerso;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	switch (eProcedureId)
	{
	case eProc_ReleaseSuperimposed:
		HIE_fn_SO_vClearSuperimposedFlag(hNewSuperObjPerso);
		fn_vSectInfoSetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo), fn_h_SectInfoGetCurrentSector(M_GetMSHandle(MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()), SectInfo)));
		fn_vInsertObjectInSectorList(fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo)), hNewSuperObjPerso);
		return p_stTree;

	case eProc_MJ_SetSuperimposed:
		M_EvalNextParameter(&stParam);
		DestinationViewport = M_GetSetParam_ucValue(&stParam);
		if (DestinationViewport == 0)
		{
			DestinationViewport = 0xff;
			ViewportIndex = 4;
		}
		else
		{
			DestinationViewport--;
			if (DestinationViewport >= 4)
				DestinationViewport = 0;
			ViewportIndex = DestinationViewport;
		}
	case eProc_SetSuperimposed:
		{
			MAT_tdstTransformation *hPersoGlobalMatrix;
			long lX, lY, lZ;
			float xX, xY, xZ;
			MTH3D_tdstVector stVertex;
			MS_tdxHandleToDynam h_Dynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);

			HIE_fn_SO_vSetSuperimposedFlag(hNewSuperObjPerso);
			p_SuperObjPerso->ucSuperImposedOnWhichViewport = DestinationViewport;
			hNewSuperObjPerso->ucSuperImposedOnWhichViewport = DestinationViewport;
			fn_vRemoveObjectInSectorList(hNewSuperObjPerso);
			hPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
			M_EvalNextParameter(&stParam);
			lX = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lY = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lZ = M_GetSetParam_lValue(&stParam);
			xX = (float)lX / 1000.0f;
			xY = (float)lY / 1000.0f;
			xZ = (float)lZ / 1000.0f;
			GLI_vGet3DVertexFromScreenPos(&g_stEngineStructure.a_stFixViewportAttr[ViewportIndex], &stVertex, xX, xY, xZ);
			POS_fn_vSetTranslationVectorInlined(hPersoGlobalMatrix, &stVertex);
			if (h_Dynam)
			{
				struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);

				MEC_vInitTranslation(p_stDynamics, hNewSuperObjPerso, &stVertex);
			}
			HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
		}
		return p_stTree;

	case eProc_SetSuperimposed2:
		{
			MAT_tdstTransformation *hPersoGlobalMatrix;
			MTH3D_tdstVector stVertex;
			MS_tdxHandleToDynam h_Dynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);

			HIE_fn_SO_vSetSuperimposedFlag(hNewSuperObjPerso);
			fn_vRemoveObjectInSectorList(hNewSuperObjPerso);
			hPersoGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
			M_EvalNextParameter(&stParam);
			stVertex.xX = M_GetSetParam_xValue(&stParam);
			M_EvalNextParameter(&stParam);
			stVertex.xY = M_GetSetParam_xValue(&stParam);
			M_EvalNextParameter(&stParam);
			stVertex.xZ = M_GetSetParam_xValue(&stParam);
			POS_fn_vSetTranslationVectorInlined(hPersoGlobalMatrix, &stVertex);
			if (h_Dynam)
			{
				struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);

				MEC_vInitTranslation(p_stDynamics, hNewSuperObjPerso, &stVertex);
			}
			HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
		}
		return p_stTree;

	case eProc_SwitchSuperimposedTab:
		M_EvalNextParameter(&stParam);
		HIE_fn_SO_SwitchSuperImposedTab(M_GetSetParam_lValue(&stParam));
		return p_stTree;

	case eProc_SuperimposedClipping:
		{
			long lTop, lLeft, lBottom, lRight;
			float fSize, fPos, fRate;

			M_EvalNextParameter(&stParam);
			lTop = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lLeft = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lBottom = M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			lRight = M_GetSetParam_lValue(&stParam);
			fSize = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwHeight;
			fPos = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwTopInPix;
			fRate = (float)lTop / 1000.0f;
			lTop = (long)(fRate * fSize + fPos);
			fRate = (float)lBottom / 1000.0f;
			lBottom = (long)(fRate * fSize + fPos);
			fSize = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwWidth;
			fPos = (float)g_stEngineStructure.a_stFixViewportAttr[4].dwLeftInPix;
			fRate = (float)lLeft / 1000.0f;
			lLeft = (long)(fRate * fSize + fPos);
			fRate = (float)lRight / 1000.0f;
			lRight = (long)(fRate * fSize + fPos);
			HIE_fn_SO_SetSuperImposedClipping(hNewSuperObjPerso, lTop, lLeft, lBottom, lRight);
		}
		return p_stTree;

	case eProc_ResetSuperimposedClipping:
		HIE_fn_SO_UnsetSuperImposedClipping(hNewSuperObjPerso);
		return p_stTree;
	}
	M_AIFatalError(E_uwAIFatalNotValidFunction);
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

extern char *fn_p_szGetLevelName(void);
extern int fn_lGetSubMapNumber(void);
extern void DEMO_fn_vAllocateMemory(void);

/* 0x004D2FA0 */
tdstNodeInterpret *fn_p_stPlayDemo(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	char szMapName[40];
	char *szDemoFileName;
	long bTestInput;
	char szNextMapName[40];
	char szDemoCompleteFileName[40];
	char *p_cDelimiter;
	char *p_cNextMapName;
	long lSubMapNumber;
	char *p_cMapName;
	long lCurrentSubMapNumber;
	char szName[40];

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	p_cMapName = fn_szGetStringFromTextOrStringParam(&stParam);
	lCurrentSubMapNumber = fn_lGetSubMapNumber();
	if (*p_cMapName == '*')
	{
		strcpy(szMapName, fn_p_szGetLevelName());
		p_cDelimiter = strchr(p_cMapName, '$');
		if ((p_cDelimiter == NULL) || (p_cDelimiter[1] == '*'))
			lSubMapNumber = lCurrentSubMapNumber;
		else
			lSubMapNumber = atol(p_cDelimiter + 1);
	}
	else
	{
		strcpy(szMapName, p_cMapName);
		p_cDelimiter = strchr(szMapName, '$');
		if (p_cDelimiter == NULL)
			lSubMapNumber = 0;
		else
		{
			*p_cDelimiter = 0;
			if (p_cDelimiter[1] == '*')
				lSubMapNumber = lCurrentSubMapNumber;
			else
				lSubMapNumber = atol(p_cDelimiter + 1);
		}
	}
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	szDemoFileName = fn_szGetStringFromTextOrStringParam(&stParam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	bTestInput = stParam.uParam.ucValue;
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	p_cNextMapName = fn_szGetStringFromTextOrStringParam(&stParam);
	if (*p_cNextMapName == '*')
	{
		p_cDelimiter = strchr(p_cNextMapName, '$');
		if ((p_cDelimiter == NULL) || (p_cDelimiter[1] == '*'))
		{
			if (lCurrentSubMapNumber != 0)
				sprintf(szNextMapName, "%s$%02d", fn_p_szGetLevelName(), lCurrentSubMapNumber);
			else
				strcpy(szNextMapName, fn_p_szGetLevelName());
		}
		else
			sprintf(szNextMapName, "%s%s", fn_p_szGetLevelName(), p_cDelimiter);
	}
	else
	{
		strcpy(szNextMapName, p_cNextMapName);
		p_cDelimiter = strchr(szNextMapName, '$');
		if ((p_cDelimiter != NULL) && (p_cDelimiter[1] == '*'))
		{
			if (lCurrentSubMapNumber != 0)
				sprintf(p_cDelimiter + 1, "%02d", lCurrentSubMapNumber);
			else
				*p_cDelimiter = 0;
		}
	}
	if ((_stricmp(szMapName, fn_p_szGetLevelName()) != 0) || (lSubMapNumber != lCurrentSubMapNumber))
	{
		if (lSubMapNumber != 0)
			sprintf(szName, "%s$%02d", szMapName, lSubMapNumber);
		else
			strcpy(szName, szMapName);
		GAM_fn_vAskToChangeLevel(szName, 1);
	}
	if (lSubMapNumber == 0)
		sprintf(szDemoCompleteFileName, "Demos\\%s\\%s", szMapName, szDemoFileName);
	else
		sprintf(szDemoCompleteFileName, "Demos\\%s\\%02d\\%s", szMapName, lSubMapNumber, szDemoFileName);
	DEMO_fn_vAllocateMemory();
	DEMO_fn_vAskToLoadDemo(szDemoCompleteFileName);
	DEMO_fn_vSetTestInputDuringDemo(bTestInput);
	DEMO_fn_vSetMapToLoadWhenDemoFinished(szNextMapName);
	DEMO_fn_vPrepareForRead(2);
	return p_stTree;
}

/* 0x004D3380 */
tdstNodeInterpret *fn_v_TranslateObjectsLinkedToSpos(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stParam, MTH3D_tdstVector *_p_stTranslation, HIE_tdstSuperObject *_hSpo, unsigned char _ucNbArrays)
{
	void *TreatedObjects[1020];
	int NbOfTreatedObjects;
	tdstArray *p_stArray;
	unsigned char ucVarId;
	unsigned long ulMyVarSize;
	unsigned long ul;
	unsigned char uc;
	tdeDsgVarTypeId eDsgVarTypeId;
	HIE_tdstSuperObject *hLinkedSpo;
	WP_tdHandleOfGraph hGraph;
	long ulNumberOfWP;
	long nb;
	long TypeOfWP;
	WP_tdhWayPoint hWP;
	HIE_tdstSuperObject *hPerso;

	NbOfTreatedObjects = 0;
	TreatedObjects[NbOfTreatedObjects] = _hSpo;
	NbOfTreatedObjects++;
	for (uc = 0; uc < _ucNbArrays; uc++)
	{
		ucVarId = p_stTree->uParam.ucValue;
		p_stTree++;
		p_stArray = (tdstArray *)M_GetDsgVarAddr(AI_M_stGetMindOfSuperObj(p_SuperObjPerso), ucVarId);
		ulMyVarSize = M_ARRAY_SIZE(p_stArray);
		eDsgVarTypeId = M_ARRAY_TYPE(p_stArray);
		for (ul = 0; ul < ulMyVarSize; ul++)
		{
			if (fn_ucGetDsgVar(ucVarId, (unsigned char)ul, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stParam) == 1)
			{
				switch (eDsgVarTypeId)
				{
				case 0x16:
					hLinkedSpo = M_GetSetParam_SuperObjectValue(p_stParam);
					if (hLinkedSpo != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hLinkedSpo))
					{
						TreatedObjects[NbOfTreatedObjects] = hLinkedSpo;
						NbOfTreatedObjects++;
						fn_v_TranslateOneSpoImmediateTeleportation(hLinkedSpo, _p_stTranslation);
					}
					break;
				case 0x13:
					hWP = (WP_tdhWayPoint)p_stParam->uParam.lValue;
					if (hWP != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hWP))
					{
						TreatedObjects[NbOfTreatedObjects] = hWP;
						NbOfTreatedObjects++;
						fn_v_TranslateOneWaypointImmediateTeleportation(hWP, _p_stTranslation);
					}
					break;
				case 0x14:
					hGraph = M_GetSetParam_GraphValue(p_stParam);
					if (hGraph != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hGraph))
					{
						TreatedObjects[NbOfTreatedObjects] = hGraph;
						NbOfTreatedObjects++;
						ulNumberOfWP = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
						for (nb = 0; nb < ulNumberOfWP; nb++)
						{
							hWP = WPG_fn_hGetWaypointOfGraph(hGraph, nb, &TypeOfWP);
							if (hWP != NULL)
								fn_v_TranslateOneWaypointImmediateTeleportation(hWP, _p_stTranslation);
						}
					}
					break;
				case 0x12:
					hPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject *)p_stParam->uParam.lValue)->h_StandardGame);
					if (hPerso != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hPerso))
					{
						TreatedObjects[NbOfTreatedObjects] = hPerso;
						NbOfTreatedObjects++;
						fn_v_TranslateOneCharacterImmediateTeleportation(hPerso, _p_stTranslation);
					}
					break;
				}
			}
		}
	}
	return p_stTree;
}

/* 0x004D35C0 */
tdstNodeInterpret *fn_v_RotateObjectsLinkedToSpos(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stParam, MAT_tdstTransformation *p_stLocalSPORotation, HIE_tdstSuperObject *_hSpo, unsigned char _ucNbArrays)
{
	void *TreatedObjects[1020];
	int NbOfTreatedObjects;
	tdstArray *p_stArray;
	unsigned char ucVarId;
	unsigned long ulMyVarSize;
	unsigned long ul;
	unsigned char uc;
	tdeDsgVarTypeId eDsgVarTypeId;
	MAT_tdstTransformation stTransformation;
	HIE_tdstSuperObject *hLinkedSpo;
	WP_tdHandleOfGraph hGraph;
	long ulNumberOfWP;
	long nb;
	long TypeOfWP;
	WP_tdhWayPoint hWP;
	HIE_tdstSuperObject *hPerso;

	NbOfTreatedObjects = 0;
	{
		MAT_tdstTransformation *hGlobal = _hSpo->hGlobalMatrix;

		MAT_fn_vNormalize(hGlobal);
		MAT_fn_vInvert(&stTransformation, hGlobal);
		MAT_fn_vCompose(&stTransformation, p_stLocalSPORotation, &stTransformation);
		MAT_fn_vCompose(&stTransformation, hGlobal, &stTransformation);
		MAT_fn_vNormalize(&stTransformation);
	}
	TreatedObjects[NbOfTreatedObjects] = _hSpo;
	NbOfTreatedObjects++;
	for (uc = 0; uc < _ucNbArrays; uc++)
	{
		ucVarId = p_stTree->uParam.ucValue;
		p_stTree++;
		p_stArray = (tdstArray *)M_GetDsgVarAddr(AI_M_stGetMindOfSuperObj(p_SuperObjPerso), ucVarId);
		ulMyVarSize = M_ARRAY_SIZE(p_stArray);
		eDsgVarTypeId = M_ARRAY_TYPE(p_stArray);
		for (ul = 0; ul < ulMyVarSize; ul++)
		{
			if (fn_ucGetDsgVar(ucVarId, (unsigned char)ul, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), p_stParam) == 1)
			{
				switch (eDsgVarTypeId)
				{
				case 0x16:
					hLinkedSpo = M_GetSetParam_SuperObjectValue(p_stParam);
					if (hLinkedSpo != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hLinkedSpo))
					{
						TreatedObjects[NbOfTreatedObjects] = hLinkedSpo;
						NbOfTreatedObjects++;
						fn_v_RotateOneSpoLinkedToOneSPO(hLinkedSpo, &stTransformation);
					}
					break;
				case 0x13:
					hWP = (WP_tdhWayPoint)p_stParam->uParam.lValue;
					if (hWP != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hWP))
					{
						TreatedObjects[NbOfTreatedObjects] = hWP;
						NbOfTreatedObjects++;
						fn_v_RotateOneWayPointLinkedToOneSPO(hWP, &stTransformation);
					}
					break;
				case 0x14:
					hGraph = M_GetSetParam_GraphValue(p_stParam);
					if (hGraph != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hGraph))
					{
						TreatedObjects[NbOfTreatedObjects] = hGraph;
						NbOfTreatedObjects++;
						ulNumberOfWP = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
						for (nb = 0; nb < ulNumberOfWP; nb++)
						{
							hWP = WPG_fn_hGetWaypointOfGraph(hGraph, nb, &TypeOfWP);
							if (hWP != NULL)
								fn_v_RotateOneWayPointLinkedToOneSPO(hWP, &stTransformation);
						}
					}
					break;
				case 0x12:
					hPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject *)p_stParam->uParam.lValue)->h_StandardGame);
					if (hPerso != NULL && !fn_b_ObjectAlreadyTreatedWithSPO(NbOfTreatedObjects, TreatedObjects, hPerso))
					{
						TreatedObjects[NbOfTreatedObjects] = hPerso;
						NbOfTreatedObjects++;
						fn_v_RotateOneCharacterLinkedToOneSPO(hPerso, &stTransformation);
					}
					break;
				}
			}
		}
	}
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

extern tdstNodeInterpret *fn_v_RotateObjectsLinkedToSpos(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stParam, MAT_tdstTransformation *p_stLocalSPORotation, HIE_tdstSuperObject *_hSpo, unsigned char _ucNbArrays);

/* 0x004D3990 */
tdstNodeInterpret *fn_p_stSPORotate(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hSpo;
	MAT_tdstTransformation *hMatrix;
	MAT_tdstTransformation stRotation;
	unsigned char ucNbArrays;
	float xAngle, xCos, xSin;
	MTH3D_tdstVector stV1, stV2, stV3, stAxis;

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	xAngle = M_ReturnParam_xValue(&stParam) * 0.017453292f;
	xCos = MTH_M_xCos(xAngle);
	xSin = MTH_M_xSin(xAngle);
	HIE_fn_vUpdateGlobalMatrix(hSpo);
	hMatrix = hSpo->hGlobalMatrix;
	switch (eProcedureId)
	{
	case eProc_RotateSPOAroundX:
	case eProc_RotateSPOAroundXType1:
	case eProc_RotateSPOAroundXType2:
	case eProc_RotateSPOAroundXType3:
	case eProc_RotateSPOAroundXType4:
		{
			MTH3D_M_vSetVectorElements(&stV1, 1.0f, 0.0f, 0.0f);
			MTH3D_M_vSetVectorElements(&stV2, 0.0f, xCos, xSin);
			MTH3D_M_vSetVectorElements(&stV3, 0.0f, MTH_M_xNeg(xSin), xCos);
			MAT_fn_vSetIdentity(&stRotation);
			MAT_fn_vSetRotationVectors(&stRotation, &stV1, &stV2, &stV3);
		}
		break;
	case eProc_RotateSPOAroundY:
	case eProc_RotateSPOAroundYType1:
	case eProc_RotateSPOAroundYType2:
	case eProc_RotateSPOAroundYType3:
	case eProc_RotateSPOAroundYType4:
		{
			MTH3D_M_vSetVectorElements(&stV1, xCos, 0.0f, MTH_M_xNeg(xSin));
			MTH3D_M_vSetVectorElements(&stV2, 0.0f, 1.0f, 0.0f);
			MTH3D_M_vSetVectorElements(&stV3, xSin, 0.0f, xCos);
			MAT_fn_vSetIdentity(&stRotation);
			MAT_fn_vSetRotationVectors(&stRotation, &stV1, &stV2, &stV3);
		}
		break;
	case eProc_RotateSPOAroundZ:
	case eProc_RotateSPOAroundZType1:
	case eProc_RotateSPOAroundZType2:
	case eProc_RotateSPOAroundZType3:
	case eProc_RotateSPOAroundZType4:
		{
			MTH3D_M_vSetVectorElements(&stV1, xCos, xSin, 0.0f);
			MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(xSin), xCos, 0.0f);
			MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
			MAT_fn_vSetIdentity(&stRotation);
			MAT_fn_vSetRotationVectors(&stRotation, &stV1, &stV2, &stV3);
		}
		break;
	case eProc_RotateSPOAroundAxis:
	case eProc_RotateSPOAroundAxisType1:
	case eProc_RotateSPOAroundAxisType2:
	case eProc_RotateSPOAroundAxisType3:
	case eProc_RotateSPOAroundAxisType4:
		{
			M_EvalNextParameter(&stParam);
			stAxis = M_GetSetParam_stVectorValue(&stParam);
			MTH3D_M_vQuickNormalizeVector(&stAxis, &stAxis);
			if (MTH_M_bLess(MTH_M_xAbs(stAxis.xX), 0.001f) && MTH_M_bLess(MTH_M_xAbs(stAxis.xY), 0.001f))
			{
				if (stAxis.xZ > 0.0f)
				{
					MTH3D_M_vSetVectorElements(&stV1, xCos, xSin, 0.0f);
					MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(xSin), xCos, 0.0f);
					MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
				}
				else
				{
					MTH3D_M_vSetVectorElements(&stV1, xCos, MTH_M_xNeg(xSin), 0.0f);
					MTH3D_M_vSetVectorElements(&stV2, xSin, xCos, 0.0f);
					MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
				}
				MAT_fn_vSetIdentity(&stRotation);
				MAT_fn_vSetRotationVectors(&stRotation, &stV1, &stV2, &stV3);
			}
			else
			{
				MTH3D_tdstVector stAxis2, stAxis3;
				MAT_tdstTransformation stAxisToLocal, stLocalToAxis, stAxisRotation;

				MTH3D_M_vSetVectorElements(&stAxis2, stAxis.xY, MTH_M_xNeg(stAxis.xX), 0.0f);
				MTH3D_M_vSetVectorElements(&stAxis3, stAxis.xX * stAxis.xZ, stAxis.xY * stAxis.xZ, MTH_M_xNeg(MTH_M_xAdd(MTH_M_xSqr(stAxis.xX), MTH_M_xSqr(stAxis.xY))));
				MAT_fn_vSetIdentity(&stAxisToLocal);
				MAT_fn_vSetRotationVectors(&stAxisToLocal, &stAxis2, &stAxis3, &stAxis);
				MAT_fn_vNormalize(&stAxisToLocal);
				MAT_fn_vSetIdentity(&stLocalToAxis);
				MAT_fn_vInvert(&stLocalToAxis, &stAxisToLocal);
				MTH3D_M_vSetVectorElements(&stV1, xCos, xSin, 0.0f);
				MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(xSin), xCos, 0.0f);
				MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
				MAT_fn_vSetIdentity(&stAxisRotation);
				MAT_fn_vSetRotationVectors(&stAxisRotation, &stV1, &stV2, &stV3);
				MAT_fn_vSetIdentity(&stRotation);
				MAT_fn_vCompose(&stRotation, &stAxisRotation, &stLocalToAxis);
				MAT_fn_vCompose(&stRotation, &stAxisToLocal, &stRotation);
				MAT_fn_vNormalize(&stRotation);
			}
		}
		break;
	}
	MAT_fn_vCompose(hMatrix, hMatrix, &stRotation);
	MAT_fn_vNormalize(hMatrix);
	hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
	HIE_fn_vComputeNewRelativeMatrix(hSpo);
	switch (eProcedureId)
	{
	case eProc_RotateSPOAroundX:
	case eProc_RotateSPOAroundY:
	case eProc_RotateSPOAroundZ:
	case eProc_RotateSPOAroundAxis:
		return p_stTree;
	case eProc_RotateSPOAroundXType1:
	case eProc_RotateSPOAroundYType1:
	case eProc_RotateSPOAroundZType1:
	case eProc_RotateSPOAroundAxisType1:
		ucNbArrays = 1;
		break;
	case eProc_RotateSPOAroundXType2:
	case eProc_RotateSPOAroundYType2:
	case eProc_RotateSPOAroundZType2:
	case eProc_RotateSPOAroundAxisType2:
		ucNbArrays = 2;
		break;
	case eProc_RotateSPOAroundXType3:
	case eProc_RotateSPOAroundYType3:
	case eProc_RotateSPOAroundZType3:
	case eProc_RotateSPOAroundAxisType3:
		ucNbArrays = 3;
		break;
	case eProc_RotateSPOAroundXType4:
	case eProc_RotateSPOAroundYType4:
	case eProc_RotateSPOAroundZType4:
	case eProc_RotateSPOAroundAxisType4:
		ucNbArrays = 4;
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return fn_v_RotateObjectsLinkedToSpos(p_SuperObjPerso, p_stTree, &stParam, &stRotation, hSpo, ucNbArrays);
}

/* 0x004D4000 */
tdstNodeInterpret *fn_p_stSPORotateToIdentity(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hSpo;

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	if (hSpo)
	{
		MTH3D_tdstVector stV1, stV2, stV3;

		MTH3D_M_vSetVectorElements(&stV1, 1.0f, 0.0f, 0.0f);
		MTH3D_M_vSetVectorElements(&stV2, 0.0f, 1.0f, 0.0f);
		MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
		MAT_fn_vSetRotationVectors(hSpo->hGlobalMatrix, &stV1, &stV2, &stV3);
		hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
		HIE_fn_vComputeNewRelativeMatrix(hSpo);
	}
	return p_stTree;
}

extern void MAT_fn_vGetRotationVectorBaseI(MAT_tdstTransformation *, MTH3D_tdstVector *);
extern void MAT_fn_vGetRotationVectorBaseJ(MAT_tdstTransformation *, MTH3D_tdstVector *);
extern void MAT_fn_vGetRotationVectorBaseK(MAT_tdstTransformation *, MTH3D_tdstVector *);

/* 0x004D40B0 */
tdstNodeInterpret *fn_p_stSPOChangeSighting(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hSpo;
	MTH3D_tdstVector stSightVector;
	MTH3D_tdstVector stV1, stV2, stV3;
	MAT_tdstTransformation stRotation;
	MAT_tdstTransformation stMatrixBefore;
	MAT_tdstTransformation *hMatrix;
	unsigned char ucNbArrays;

	M_EvalNextParameter(&stParam);
	hSpo = M_GetSetParam_SuperObjectValue(&stParam);
	M_EvalNextParameter(&stParam);
	stSightVector = M_GetSetParam_stVectorValue(&stParam);
	hMatrix = hSpo->hGlobalMatrix;
	MAT_fn_vGetRotationVectorBaseI(hMatrix, &stV1);
	MAT_fn_vGetRotationVectorBaseJ(hMatrix, &stV2);
	MAT_fn_vGetRotationVectorBaseK(hMatrix, &stV3);
	stMatrixBefore = *hMatrix;
	switch (eProcedureId)
	{
	case eProc_ChangeSPOSighting:
	case eProc_ChangeSPOSightingType1:
	case eProc_ChangeSPOSightingType2:
	case eProc_ChangeSPOSightingType3:
	case eProc_ChangeSPOSightingType4:
		stSightVector.xZ = 0.0f;
		if (MTH_M_bEqualZero(stSightVector.xX) && MTH_M_bEqualZero(stSightVector.xY) && MTH_M_bEqualZero(stSightVector.xZ))
		{
			MTH3D_M_vNegVector(&stSightVector, &stV2);
			stSightVector.xZ = 0.0f;
			if (MTH_M_bEqualZero(stSightVector.xX) && MTH_M_bEqualZero(stSightVector.xY) && MTH_M_bEqualZero(stSightVector.xZ))
				stSightVector = stV3;
		}
		MTH3D_M_vQuickNormalizeVector(&stSightVector, &stSightVector);
		MTH3D_M_vSetVectorElements(&stV1, MTH_M_xNeg(stSightVector.xY), stSightVector.xX, 0.0f);
		MTH3D_M_vSetVectorElements(&stV2, MTH_M_xNeg(stSightVector.xX), MTH_M_xNeg(stSightVector.xY), 0.0f);
		MTH3D_M_vSetVectorElements(&stV3, 0.0f, 0.0f, 1.0f);
		MAT_fn_vSetRotationVectors(hMatrix, &stV1, &stV2, &stV3);
		hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
		HIE_fn_vComputeNewRelativeMatrix(hSpo);
		break;
	case eProc_ChangeSPOAnySighting:
	case eProc_ChangeSPOAnySightingType1:
	case eProc_ChangeSPOAnySightingType2:
	case eProc_ChangeSPOAnySightingType3:
	case eProc_ChangeSPOAnySightingType4:
		{
		MTH3D_tdstVector stTmpVector1, stTmpVector2, stTmpVector3;

		if (MTH_M_bEqualZero(stSightVector.xX) && MTH_M_bEqualZero(stSightVector.xY) && MTH_M_bEqualZero(stSightVector.xZ))
		{
			MTH3D_M_vNegVector(&stSightVector, &stV2);
		}
		MTH3D_M_vQuickNormalizeVector(&stSightVector, &stSightVector);
		if (MTH_M_bLess(MTH_M_xAbs(stSightVector.xX), 0.001f) && MTH_M_bLess(MTH_M_xAbs(stSightVector.xY), 0.001f))
		{
			MTH3D_M_vNegVector(&stTmpVector1, &stV2);
			if (MTH_M_bLess(MTH_M_xAbs(stTmpVector1.xX), 0.001f) && MTH_M_bLess(MTH_M_xAbs(stTmpVector1.xY), 0.001f))
				stTmpVector1 = stV3;
		}
		else
		{
			MTH3D_M_vSetVectorElements(&stTmpVector1, 0.0f, 0.0f, 1.0f);
		}
		MTH3D_M_vCrossProductVector(&stTmpVector2, &stTmpVector1, &stSightVector);
		stTmpVector2.xZ = 0.0f;
		MTH3D_M_vCrossProductVector(&stTmpVector3, &stSightVector, &stTmpVector2);
		if (stV3.xX * stTmpVector3.xX + stV3.xY * stTmpVector3.xY + stV3.xZ * stTmpVector3.xZ < 0.0f)
		{
			MTH3D_M_vNegVector(&stV1, &stTmpVector2);
			MTH3D_M_vNegVector(&stV2, &stSightVector);
			MTH3D_M_vNegVector(&stV3, &stTmpVector3);
		}
		else
		{
			stV1 = stTmpVector2;
			MTH3D_M_vNegVector(&stV2, &stSightVector);
			stV3 = stTmpVector3;
		}
		MTH3D_M_vQuickNormalizeVector(&stV1, &stV1);
		MTH3D_M_vQuickNormalizeVector(&stV2, &stV2);
		MTH3D_M_vQuickNormalizeVector(&stV3, &stV3);
		MAT_fn_vSetRotationVectors(hMatrix, &stV1, &stV2, &stV3);
		MAT_fn_vNormalize(hMatrix);
		hSpo->lLastComputeFrame = HIE_gs_lCurrentFrame;
		HIE_fn_vComputeNewRelativeMatrix(hSpo);
		}
		break;
	}
	MAT_fn_vInvert(&stMatrixBefore, &stMatrixBefore);
	MAT_fn_vCompose(&stMatrixBefore, &stMatrixBefore, hMatrix);
	MAT_fn_vNormalize(&stMatrixBefore);
	MAT_fn_vGetRotationVectorBaseI(&stMatrixBefore, &stV1);
	MAT_fn_vGetRotationVectorBaseJ(&stMatrixBefore, &stV2);
	MAT_fn_vGetRotationVectorBaseK(&stMatrixBefore, &stV3);
	MAT_fn_vSetIdentity(&stRotation);
	MAT_fn_vSetRotationVectors(&stRotation, &stV1, &stV2, &stV3);
	ucNbArrays = 0;
	switch (eProcedureId)
	{
	case eProc_ChangeSPOSighting:
	case eProc_ChangeSPOAnySighting:
		return p_stTree;
	case eProc_ChangeSPOSightingType1:
	case eProc_ChangeSPOAnySightingType1:
		ucNbArrays = 1;
		break;
	case eProc_ChangeSPOSightingType2:
	case eProc_ChangeSPOAnySightingType2:
		ucNbArrays = 2;
		break;
	case eProc_ChangeSPOSightingType3:
	case eProc_ChangeSPOAnySightingType3:
		ucNbArrays = 3;
		break;
	case eProc_ChangeSPOSightingType4:
	case eProc_ChangeSPOAnySightingType4:
		ucNbArrays = 4;
		break;
	}
	return fn_v_RotateObjectsLinkedToSpos(p_SuperObjPerso, p_stTree, &stParam, &stRotation, hSpo, ucNbArrays);
}

extern void fn_vReinitSOL(struct tdstSuperObjectLinks_ *_hSOL);
extern void fn_v_TranslateSOL(struct tdstSuperObjectLinks_ *_hSOL, MTH3D_tdstVector *_p_stTranslation);

/* 0x004D49D0 */
void fn_v_TranslateSOL_FromWhere(tdstSuperObjectLinks *_hSOL, MTH3D_tdstVector *_p_stCoordinatesAfter, tdeProcedureId _eProcId)
{
	MTH3D_tdstVector stRealTranslation;
	MTH3D_tdstVector stPosition;

	POS_fn_vGetTranslationVector(_hSOL->h_SPORef->hGlobalMatrix, &stPosition);
	switch (_eProcId)
	{
	case eProc_SetSOLFromWorldOrigin_SPOParam:
	case eProc_SetSOLFromWorldOrigin_SOLParam:
		MTH3D_M_vSubVector(&stRealTranslation, _p_stCoordinatesAfter, &stPosition);
		break;
	case eProc_SetSOLFromInit_SPOParam:
	case eProc_SetSOLFromInit_SOLParam:
		POS_fn_vGetTranslationVector(&_hSOL->POS_SPO_Init, &stRealTranslation);
		MTH3D_M_vAddVector(&stRealTranslation, &stRealTranslation, _p_stCoordinatesAfter);
		MTH3D_M_vSubVector(&stRealTranslation, &stRealTranslation, &stPosition);
		break;
	case eProc_SetSOLFromHere_SPOParam:
	case eProc_SetSOLFromHere_SOLParam:
		MTH3D_M_vCopyVector(&stRealTranslation, _p_stCoordinatesAfter);
		break;
	case eProc_SetSOLToInit_SPOParam:
	case eProc_SetSOLToInit_SOLParam:
		POS_fn_vGetTranslationVector(&_hSOL->POS_SPO_Init, &stRealTranslation);
		MTH3D_M_vSubVector(&stRealTranslation, &stRealTranslation, &stPosition);
		break;
	case eProc_ReinitSOL_SPOParam:
	case eProc_ReinitSOL_SOLParam:
		fn_vReinitSOL(_hSOL);
		return;
	default:
		return;
	}
	fn_v_TranslateSOL(_hSOL, &stRealTranslation);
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

extern struct HIE_tdstSuperObject_ *fn_h_StandardGameGetSuperObject(struct tdstStandardGame_ *);
extern unsigned int GAM_AlreadyReferencedInSOLinks(tdstSuperObjectLinks *_hSOL, void *_pLinkedObj);
extern void GAM_fn_vAddObjetToSOLinks(tdstSuperObjectLinks *_hSOL, void *_pLinkedObj, tdeSOL_ObjType _eType, MAT_tdstTransformation *p_MatrixInit, tdeSOL_ObjPersistence _ePersistence);
extern void GAM_fn_vDeleteObjetFromSOLinks(tdstSuperObjectLinks *_hSOL, unsigned long _ulRef);

/* 0x004D4DA0 */
tdstNodeInterpret *fn_p_stSOLEdit(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	tdstGetSetParam stParam;
	tdstSuperObjectLinks *hSOL;
	MAT_tdstTransformation stMatrixInit;
	unsigned long ulRef;
	HIE_tdstSuperObject *hPerso;
	void *p_vObject;

	M_EvalNextParameter(&stParam);
	hSOL = (tdstSuperObjectLinks *)M_GetSetParam_lValue(&stParam);
	switch (eProcedureId)
	{
	case eProc_SOL_AddCharacter:
		{
			M_EvalNextParameter(&stParam);
			hPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject *)stParam.uParam.lValue)->h_StandardGame);
			stMatrixInit = *hPerso->hLocalMatrix;
			GAM_fn_vAddObjetToSOLinks(hSOL, hPerso->hLinkedObject.p_stCharacter, eSOL_Character, &stMatrixInit, eSOL_NonPersistent);
		}
		break;
	case eProc_SOL_AddWaypoint:
		{
			WP_tdhWayPoint hWP;
			MTH3D_tdstVector stVertex;

			M_EvalNextParameter(&stParam);
			hWP = (WP_tdhWayPoint)M_GetSetParam_lValue(&stParam);
			MTH3D_M_vCopyVector(&stVertex, &hWP->m_stVertex);
			MAT_fn_vSetIdentity(&stMatrixInit);
			POS_fn_vSetTranslationVectorInlined(&stMatrixInit, &stVertex);
			GAM_fn_vAddObjetToSOLinks(hSOL, hWP, eSOL_Waypoint, &stMatrixInit, eSOL_NonPersistent);
		}
		break;
	case eProc_SOL_AddObject:
		{
			HIE_tdstSuperObject *hSpo;

			M_EvalNextParameter(&stParam);
			hSpo = M_GetSetParam_SuperObjectValue(&stParam);
			stMatrixInit = *hSpo->hLocalMatrix;
			GAM_fn_vAddObjetToSOLinks(hSOL, hSpo, eSOL_SPO, &stMatrixInit, eSOL_NonPersistent);
		}
		break;
	case eProc_SOL_DeleteCharacter:
		M_EvalNextParameter(&stParam);
		hPerso = fn_h_StandardGameGetSuperObject(((tdstEngineObject *)stParam.uParam.lValue)->h_StandardGame);
		p_vObject = hPerso->hLinkedObject.p_stCharacter;
		ulRef = GAM_AlreadyReferencedInSOLinks(hSOL, p_vObject);
		if (ulRef && hSOL->ePersistenceOfLinkedObj[ulRef - 1] == eSOL_NonPersistent)
			GAM_fn_vDeleteObjetFromSOLinks(hSOL, ulRef);
		break;
	case eProc_SOL_DeleteWaypoint:
		M_EvalNextParameter(&stParam);
		ulRef = GAM_AlreadyReferencedInSOLinks(hSOL, (void *)M_GetSetParam_lValue(&stParam));
		if (ulRef && hSOL->ePersistenceOfLinkedObj[ulRef - 1] == eSOL_NonPersistent)
			GAM_fn_vDeleteObjetFromSOLinks(hSOL, ulRef);
		break;
	case eProc_SOL_DeleteObject:
		M_EvalNextParameter(&stParam);
		ulRef = GAM_AlreadyReferencedInSOLinks(hSOL, M_GetSetParam_SuperObjectValue(&stParam));
		if (ulRef && hSOL->ePersistenceOfLinkedObj[ulRef - 1] == eSOL_NonPersistent)
			GAM_fn_vDeleteObjetFromSOLinks(hSOL, ulRef);
		break;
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

extern tdstNodeInterpret *fn_p_stOperatorGetPerso(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, HIE_tdstSuperObject **p_hOwner);

/* 0x004D5240 */
tdstNodeInterpret *fn_p_stCallSubRoutine(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hOwner;
	unsigned char ucVarId;
	unsigned char uc;
	AI_tdstMind *p_stMind;
	char *p_vVarAddr;
	tdstMacro *p_stMacro;
	tdstListOfMacro *p_stListOfMacro;
	tdstDsgMem *p_stDsgMem;

	if (p_stTree->eType != 11)
		return p_stTree + 1;
	if (p_stTree->eType == 2)
		p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &hOwner);
	else
		hOwner = p_SuperObjPerso;
	p_stMind = AI_M_stGetMindOfSuperObj(hOwner);
	ucVarId = p_stTree->uParam.ucValue;
	p_stTree++;
	p_stDsgMem = M_GetDsgMem(p_stMind);
	if (M_GetDsgVarType(p_stMind, ucVarId) == 10)
	{
		p_vVarAddr = p_stDsgMem->p_cDsgMemBuffer + (*p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem;
		fn_ucGetDsgVarComport(p_vVarAddr, ucVarId, &stParam);
		p_stMacro = *(tdstMacro **)p_vVarAddr;
		p_stListOfMacro = p_stMind->p_stAIModel->p_stListOfMacro;
		for (uc = 0; uc < p_stListOfMacro->ucNbMacro; uc++)
		{
			if (&p_stListOfMacro->p_stMacro[uc] == p_stMacro)
				return fn_p_stEvalSubRoutine(p_SuperObjPerso, p_stTree - 1, &stParam, p_stMacro);
		}
	}
	return p_stTree + 1;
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
