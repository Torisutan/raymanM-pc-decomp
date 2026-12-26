#define ONLY4DEBUG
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
#include "SCT/SectExt.h"
#include "AI/AI_Struc.h"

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

void fn_vInternGetZDxCenter(HIE_tdstSuperObject *, GMT_tdxMask, unsigned char, unsigned char, MTH3D_tdstVector *);

HIE_tdstSuperObject *fn_hGetClosestPersoInSector(
	HIE_tdstSuperObject *_hCloserSO, MTH_tdxReal *_p_xBestDist, MTH_tdxReal *_p_xPrevWeight,
	HIE_tdstSuperObject *_hMe, MTH3D_tdstVector *_p_stMyVector, MTH3D_tdstVector *_p_stActorSighting,
	MAT_tdstTransformation *_p_stGlobToPerso, HIE_tdstSuperObject *_hSector,
	unsigned long _ulFilterCustomBits, MTH_tdxReal _xXWeight, MTH_tdxReal _x2DWeight,
	MTH_tdxReal _x3DWeight, GMT_tdxMask _xMask, MTH_tdxReal _xCosXoY, MTH_tdxReal _xCosYoZ,
	tdxHandleToFamilyList _hFamily, enum tdeFuncId_ _eFuncId)
{
	SECT_tdxHandleOfElementLstCharacter hCharacterElement;
	HIE_tdstSuperObject *hCharacterSO;
	int j;
	MTH_tdxReal xTmp;
	MTH3D_tdstVector stVector;
	MS_tdxHandleToStandardGame hStdGame;
	unsigned long ulCustomBits;
#ifdef ONLY4DEBUG
	char *cName, *cCloserName;
	MS_tdxHandleToBrain hBrain;
#endif

	SECT_M_ForEachCharListInSector(_hSector, hCharacterElement, j)
	{
		hCharacterSO = SECT_GetCharacterInList(hCharacterElement);

		if ((hCharacterSO != _hMe) && (!_hFamily || (_hFamily == M_GetMSHandle(hCharacterSO, 3dData)->h_Family)) && !FUN_004dd420(hCharacterSO))
		{
#ifdef ONLY4DEBUG
			hBrain = M_GetMSHandle(hCharacterSO, Brain);
			if (hBrain)
				cName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
			hStdGame = M_GetMSHandle(hCharacterSO, StandardGame);
			if (hStdGame)
			{
				switch (_eFuncId)
				{
				case eFunc_PersoLePlusProcheExtended:
				case eFunc_NearerActorInFieldOfVisionExtended:
				case eFunc_NearerActorOfFamilyInFieldOfVisionExtended:
				case eFunc_NearerActorInFieldOfVisionWithOffsetExtended:
				case eFunc_NearerActorOfFamilyInFOVWithOffsetExtended:
				case eFunc_CibleLaPlusProcheExtended:
				case eFunc_CibleLaPlusProcheAvecAnglesExtended:
					ulCustomBits = fn_ulStandardGameGetAICustomBits(hStdGame);
					break;
				default:
					ulCustomBits = fn_ulStandardGameGetCustomBits(hStdGame);
					break;
				}
				if (!fn_bf1StandardGameGetIsDesactivateAtAll(hStdGame) && ((ulCustomBits & _ulFilterCustomBits) == _ulFilterCustomBits))
				{
					POS_fn_vGetTranslationVector(hCharacterSO->hGlobalMatrix, &stVector);
					if (_xMask)
						fn_vInternGetZDxCenter(hCharacterSO, _xMask, C_ucTypeZde, TRUE, &stVector);

					if ((_eFuncId == eFunc_PersoLePlusProche) || (_eFuncId == eFunc_PersoLePlusProcheExtended))
					{
						xTmp = MTH3D_M_xVectorGap(&stVector, _p_stMyVector);
						if (MTH_M_bLess(xTmp, *_p_xBestDist) && (MTH_M_bGreater(xTmp, FUN_004dc6e0()) || MTH_M_bIsNullWithEpsilon(FUN_004dc6e0(), 0.001f)) && (MTH_M_bLess(xTmp, FUN_004dc6f0()) || MTH_M_bIsNullWithEpsilon(FUN_004dc6f0(), 0.001f)))
						{
							*_p_xBestDist = xTmp;
							_hCloserSO = hCharacterSO;
#ifdef ONLY4DEBUG
							hBrain = M_GetMSHandle(hCharacterSO, Brain);
							if (hBrain)
								cCloserName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
						}
					}
					else if ((_eFuncId == eFunc_NearerActorInFieldOfVision) || (_eFuncId == eFunc_NearerActorInFieldOfVisionExtended) || (_eFuncId == eFunc_NearerActorOfFamilyInFieldOfVision) || (_eFuncId == eFunc_NearerActorOfFamilyInFieldOfVisionExtended) || (_eFuncId == eFunc_NearerActorInFieldOfVisionWithOffset) || (_eFuncId == eFunc_NearerActorInFieldOfVisionWithOffsetExtended) || (_eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffset) || (_eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffsetExtended))
					{
						MTH3D_M_vSubVector(&stVector, _p_stMyVector, &stVector);
						MTH3D_M_vNormalizeVector(&stVector, &stVector);
						xTmp = MTH3D_M_xDotProductVector(_p_stActorSighting, &stVector);
						if (MTH_M_bGreater(xTmp, MTH_C_Inv2))
						{
							xTmp = MTH3D_M_xVectorGap(&stVector, _p_stMyVector);
							if (MTH_M_bLess(xTmp, *_p_xBestDist) && (MTH_M_bGreater(xTmp, FUN_004dc6e0()) || MTH_M_bIsNullWithEpsilon(FUN_004dc6e0(), 0.001f)) && (MTH_M_bLess(xTmp, FUN_004dc6f0()) || MTH_M_bIsNullWithEpsilon(FUN_004dc6f0(), 0.001f)))
							{
								*_p_xBestDist = xTmp;
								_hCloserSO = hCharacterSO;
#ifdef ONLY4DEBUG
								hBrain = M_GetMSHandle(hCharacterSO, Brain);
								if (hBrain)
									cCloserName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
							}
						}
					}
					else
					{
						MTH3D_tdstVector stTargetPosition;
						MTH_tdxReal xNorm, xX, xY, xZ, xWeight, xNormXoY, xNormYoZ;

						MAT_fn_vApplyOnVertex(&stTargetPosition, _p_stGlobToPerso, &stVector);
						MTH3D_M_vGetVectorElements(&xX, &xY, &xZ, &stTargetPosition);
						stTargetPosition.xZ = MTH_C_ZERO;
						xNormXoY = MTH3D_M_xNormVector(&stTargetPosition);
						stTargetPosition.xZ = xZ;
						stTargetPosition.xX = MTH_C_ZERO;
						xNormYoZ = MTH3D_M_xNormVector(&stTargetPosition);
						stTargetPosition.xX = xX;
						if (MTH_M_bGreater(MTH_M_xNeg(xY), MTH_M_xMul(_xCosXoY, xNormXoY)) && MTH_M_bGreater(MTH_M_xNeg(xY), MTH_M_xMul(_xCosYoZ, xNormYoZ)))
						{
							xNorm = MTH3D_M_xNormVector(&stTargetPosition);
							if (MTH_M_bEqualZero(xX))
								xWeight = MTH_C_InfinitPlus;
							else
							{
								xX = MTH_M_xAbs(xX);
								xWeight = MTH_M_xDiv(_xXWeight, xX);
								xWeight = MTH_M_xAdd(xWeight, MTH_M_xDiv(_x2DWeight, MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xSqr(xX), MTH_M_xSqr(xY)))));
								xWeight = MTH_M_xAdd(xWeight, MTH_M_xDiv(_x3DWeight, xNorm));
							}
							if (MTH_M_bGreater(xWeight, *_p_xPrevWeight) && (MTH_M_bGreater(xNorm, FUN_004dc6e0()) || MTH_M_bIsNullWithEpsilon(FUN_004dc6e0(), 0.001f)) && (MTH_M_bLess(xNorm, FUN_004dc6f0()) || MTH_M_bIsNullWithEpsilon(FUN_004dc6f0(), 0.001f)))
							{
								*_p_xPrevWeight = xWeight;
								_hCloserSO = hCharacterSO;
#ifdef ONLY4DEBUG
								hBrain = M_GetMSHandle(hCharacterSO, Brain);
								if (hBrain)
									cCloserName = AI_M_szGetPersoName(AI_M_stGetMindOfSuperObj(hCharacterSO));
#endif
							}
						}
					}

				}
			}
		}
	}
	return _hCloserSO;
}

tdstNodeInterpret *fn_p_stCode4PersoLePlusProche(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	HIE_tdstSuperObject *hCurrentSectorPerso, *hGraphicSectorSO, *hCloserSO = NULL;
	SECT_tdxHandleOfElementLstGraphicInteraction hGraphicElement;
	MTH3D_tdstVector stMyVector;
	MAT_tdstTransformation stGlobToPerso;
	MTH_tdxReal xBestDist = MTH_C_InfinitPlus;
	unsigned long ulCustomBitValue;
	MTH_tdxReal xXWeight = MTH_C_ZERO, x2DWeight = MTH_C_ZERO, x3DWeight = MTH_C_ZERO;
	MTH_tdxReal xPrevWeight = -1.70141102e38f;
	MTH3D_tdstVector stActorSighting, stDirection;
	GMT_tdxMask xMask = 0;
	MTH_tdxReal xCosXoY = 0.8944f, xCosYoZ = 0.8944f;
	tdxHandleToFamilyList hFamily = NULL;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	int i;
	HIE_tdstSuperObject *hNewSuperObjPerso;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	M_EvalNextParameter(&stParam);
	ulCustomBitValue = M_ReturnParam_lValue(&stParam);

	switch (eFuncId)
	{
	case eFunc_CibleLaPlusProche:
	case eFunc_CibleLaPlusProcheExtended:
	case eFunc_CibleLaPlusProcheAvecAngles:
	case eFunc_CibleLaPlusProcheAvecAnglesExtended:
		M_EvalNextParameter(&stParam);
		xXWeight = M_ReturnParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		x2DWeight = M_ReturnParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		x3DWeight = M_ReturnParam_xValue(&stParam);
		M_EvalNextParameter(&stParam);
		stDirection = M_GetSetParam_stVectorValue(&stParam);
		xMask = 0x0001;
		if ((eFuncId == eFunc_CibleLaPlusProcheAvecAngles) || (eFuncId == eFunc_CibleLaPlusProcheAvecAnglesExtended))
		{
			M_EvalNextParameter(&stParam);
			xCosXoY = M_ReturnParam_xValue(&stParam);
			xCosXoY = MTH_M_xCos(MTH_M_xDegToRad(xCosXoY));
			M_EvalNextParameter(&stParam);
			xCosYoZ = M_ReturnParam_xValue(&stParam);
			xCosYoZ = MTH_M_xCos(MTH_M_xDegToRad(xCosYoZ));
		}
		{
			MTH3D_tdstVector vI, vJ, vK;
			MAT_tdstTransformation stGlobPerso;

			POS_fn_vCopyMatrix(&stGlobPerso, hNewSuperObjPerso->hGlobalMatrix);
			if (!MTH3D_M_bIsNullVector(&stDirection))
			{
				MAT_fn_vGetRotationVectors(&stGlobPerso, &vI, &vJ, &vK);
				MTH3D_M_vNegVector(&stDirection, &stDirection);
				MTH3D_M_vNormalizeVector(&vJ, &stDirection);
				if (MTH_M_bEqualWithEpsilon(MTH3D_M_xDotProductVector(&vJ, &vK), MTH_C_ONE, 0.002f))
				{
					MTH3D_M_vCrossProductVectorWithoutBuffer(&vK, &vI, &vJ);
					MTH3D_M_vCrossProductVectorWithoutBuffer(&vI, &vJ, &vK);
				}
				else
				{
					MTH3D_M_vCrossProductVectorWithoutBuffer(&vI, &vJ, &vK);
					MTH3D_M_vCrossProductVectorWithoutBuffer(&vK, &vI, &vJ);
				}
				MAT_fn_vSetRotationVectors(&stGlobPerso, &vI, &vJ, &vK);
			}
			MAT_fn_vInvertRotation(&stGlobToPerso, &stGlobPerso);
		}
		break;

	case eFunc_PersoLePlusProche:
	case eFunc_PersoLePlusProcheExtended:
		POS_fn_vGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix, &stMyVector);
		break;

	case eFunc_NearerActorOfFamilyInFieldOfVision:
	case eFunc_NearerActorOfFamilyInFieldOfVisionExtended:
	case eFunc_NearerActorOfFamilyInFOVWithOffset:
	case eFunc_NearerActorOfFamilyInFOVWithOffsetExtended:
		M_EvalNextParameter(&stParam);
		hFamily = stParam.uParam.hFamily;

	case eFunc_NearerActorInFieldOfVision:
	case eFunc_NearerActorInFieldOfVisionExtended:
	case eFunc_NearerActorInFieldOfVisionWithOffset:
	case eFunc_NearerActorInFieldOfVisionWithOffsetExtended:
		{
			MAT_tdstTransformation *hMatrix = hNewSuperObjPerso->hGlobalMatrix;

			POS_fn_vGetTranslationVector(hMatrix, &stMyVector);
			MAT_fn_vGetRotationVectorBaseJ(hMatrix, &stActorSighting);
			if ((eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffset) || (eFuncId == eFunc_NearerActorOfFamilyInFOVWithOffsetExtended) || (eFuncId == eFunc_NearerActorInFieldOfVisionWithOffset) || (eFuncId == eFunc_NearerActorInFieldOfVisionWithOffsetExtended))
			{
				MTH3D_tdstVector stOffSet;

				M_EvalNextParameter(&stParam);
				stOffSet = M_GetSetParam_stVectorValue(&stParam);
				MAT_fn_vApplyOnVector(&stOffSet, hMatrix, &stOffSet);
				MTH3D_M_vAddVector(&stMyVector, &stMyVector, &stOffSet);
			}
		}
		break;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}

	hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo));
	hCloserSO = fn_hGetClosestPersoInSector(
		hCloserSO, &xBestDist, &xPrevWeight, hNewSuperObjPerso, &stMyVector,
		&stActorSighting, &stGlobToPerso, hCurrentSectorPerso, ulCustomBitValue,
		xXWeight, x2DWeight, x3DWeight, xMask, xCosXoY, xCosYoZ, hFamily, eFuncId);
	SECT_M_ForEachGraphicNodeInGraphicInteractionList(hCurrentSectorPerso, hGraphicElement, i)
	{
		hGraphicSectorSO = SECT_GetSectorInGraphicList(hGraphicElement);
		hCloserSO = fn_hGetClosestPersoInSector(
			hCloserSO, &xBestDist, &xPrevWeight, hNewSuperObjPerso, &stMyVector,
			&stActorSighting, &stGlobToPerso, hGraphicSectorSO, ulCustomBitValue,
			xXWeight, x2DWeight, x3DWeight, xMask, xCosXoY, xCosYoZ, hFamily, eFuncId);
	}
	M_Full_GetSetParam_Perso(p_stValue, hCloserSO);
	return p_stTree;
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

extern float fn_xGetDistanceWaypointMax(void);
extern float fn_xGetDistanceWaypointMin(void);

/* 0x004DEC40 */
tdstNodeInterpret *fn_p_stCloserAndCollisionWPInGraph(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	long lIndex, lNbWPInGraph, lTypeOfWP;
	WP_tdHandleOfGraph hGraph;
	WP_tdhWayPoint hBestWP = NULL;
	WP_tdhWayPoint hWayPoint;
	MTH3D_tdstVector stCurrentWPVector, stVectPosition, stTempVector;
	MTH_tdxReal xBestDist = MTH_C_MinusONE;
	MTH_tdxReal xDistMin, xDistMax, xTmp;

	xDistMax = fn_xGetDistanceWaypointMax();
	xDistMin = fn_xGetDistanceWaypointMin();
	M_EvalNextParameter(p_stValue);
	stVectPosition = M_GetSetParam_stVertexValue(p_stValue);
	M_EvalNextParameter(p_stValue);
	hGraph = M_GetSetParam_GraphValue(p_stValue);

	switch (eFuncId)
	{
	case eFunc_NetWorkCloserCollisionWP:
		if (hGraph == NULL)
		{
			M_Full_GetSetParam_WayPoint(p_stValue, (WP_tdhWayPoint)NULL);
			return p_stTree;
		}
		lNbWPInGraph = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
		for (lIndex = 0; lIndex < lNbWPInGraph; lIndex++)
		{
			hWayPoint = WPG_fn_hGetWaypointOfGraph(hGraph, lIndex, &lTypeOfWP);
			WP_fnv_WayPoint_ComputeLocation(hWayPoint, &stCurrentWPVector);
			MTH3D_M_vSubVector(&stTempVector, &stCurrentWPVector, &stVectPosition);
			xTmp = MTH3D_M_xNormVector(&stTempVector);
			if (MTH_M_bLessEqual(xTmp, WP_fnx_WayPoint_GetRadius(hWayPoint)))
			{
				if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
				{
					if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
					{
						xBestDist = MTH3D_M_xNormVector(&stTempVector);
						hBestWP = hWayPoint;
					}
				}
			}
		}
		M_Full_GetSetParam_WayPoint(p_stValue, hBestWP);
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}
	return p_stTree;
}

/* 0x004DEE50 */
tdstNodeInterpret *fn_p_stCloserWPInGraph(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
	long lValue = 0, lIndex, lNbWPInGraph, lTypeOfWPToTest = 0, lTypeOfWP;
	WP_tdHandleOfGraph hGraph;
	WP_tdhWayPoint hBestWP = NULL;
	WP_tdhWayPoint hWayPoint = NULL, hWayPoint1 = NULL, hWayPoint2 = NULL;
	MTH_tdxReal xBestDist = MTH_C_MinusONE;
	MTH_tdxReal xTmp, xDistMin, xDistMax, xAngle, xZWeight;
	MTH3D_tdstVector stCurrentWPVector, stPosPerso, stTempVector;
	MTH3D_tdstVector stConeTop, stConeDir;
	HIE_tdstSuperObject *hCurrentSectorPerso;
	unsigned char bTestCollisionOk;
	HIE_tdstSuperObject *hNewSuperObjPerso;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	xDistMax = fn_xGetDistanceWaypointMax();
	xDistMin = fn_xGetDistanceWaypointMin();
	M_EvalNextParameter(p_stValue);
	hGraph = M_GetSetParam_GraphValue(p_stValue);
	if (eFuncId != eFunc_ReseauWPLePlusProcheAvecAngle)
	{
		M_EvalNextParameter(p_stValue);
		lValue = M_GetSetParam_lValue(p_stValue);
	}
	xAngle = 0.0f;
	stConeDir.xX = 0.0f;
	stConeDir.xY = 0.0f;
	stConeDir.xZ = 0.0f;
	if (eFuncId == eFunc_ReseauWPLePlusProcheAvecAngle)
	{
		M_EvalNextParameter(p_stValue);
		stConeTop = M_GetSetParam_stVertexValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		stConeDir = M_GetSetParam_stVertexValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		xAngle = M_ReturnParam_xValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);
	}
	if (eFuncId == eFunc_ReseauWPLePlusProcheZPoids)
	{
		M_EvalNextParameter(p_stValue);
		xZWeight = M_GetSetParam_xValue(p_stValue) * M_GetSetParam_xValue(p_stValue);
	}
	else
		xZWeight = 1.0f;

	switch (eFuncId)
	{
	case eFunc_NetworkCloserWPOfType:
	case eFunc_NetworkCloserCollisionWPOfType:
	case eFunc_NetworkCloserWPOfExactType:
		M_EvalNextParameter(p_stValue);
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);

	case eFunc_ReseauWPLePlusProche:
	case eFunc_ReseauWPLePlusProcheZPoids:
	case eFunc_ReseauWPLePlusProcheAvecAngle:
		if (hGraph == NULL)
		{
			M_Full_GetSetParam_WayPoint(p_stValue, (WP_tdhWayPoint)NULL);
			return p_stTree;
		}
		POS_fn_vGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix, &stPosPerso);
		hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo));
		lNbWPInGraph = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
		for (lIndex = 0; lIndex < lNbWPInGraph; lIndex++)
		{
			hWayPoint = WPG_fn_hGetWaypointOfGraph(hGraph, lIndex, &lTypeOfWP);
			if (eFuncId == eFunc_ReseauWPLePlusProche
				|| ((hWayPoint != hWayPoint1) && (hWayPoint != hWayPoint2) && ((lTypeOfWPToTest & lTypeOfWP) == lTypeOfWPToTest) && (eFuncId != eFunc_NetworkCloserWPOfExactType))
				|| ((hWayPoint != hWayPoint1) && (hWayPoint != hWayPoint2) && (lTypeOfWPToTest == lTypeOfWP) && (eFuncId == eFunc_NetworkCloserWPOfExactType)))
			{
				WP_fnv_WayPoint_ComputeLocation(hWayPoint, &stCurrentWPVector);
				MTH3D_M_vSubVector(&stTempVector, &stCurrentWPVector, &stPosPerso);
				xTmp = MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(stTempVector.xX, stTempVector.xX), MTH_M_xSqr(stTempVector.xY)), MTH_M_xSqr((stTempVector.xZ * xZWeight))));
				if (eFuncId != eFunc_ReseauWPLePlusProcheAvecAngle)
				{
					if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
					{
						if (eFuncId == eFunc_NetworkCloserCollisionWPOfType)
						{
							bTestCollisionOk = FALSE;
							if (MTH_M_bLessEqual(xTmp, WP_fnx_WayPoint_GetRadius(hWayPoint)))
							{
								if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
								{
									if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
										bTestCollisionOk = TRUE;
								}
							}
						}
						else
							bTestCollisionOk = TRUE;
						if ((MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin))) && bTestCollisionOk)
						{
							if (lValue)
							{
								if (!HIE_bDetectIntersectSegmentWithSuperObject(&stPosPerso, &stTempVector, hCurrentSectorPerso))
								{
									xBestDist = MTH3D_M_xNormVector(&stTempVector);
									hBestWP = hWayPoint;
								}
							}
							else
							{
								xBestDist = MTH3D_M_xNormVector(&stTempVector);
								hBestWP = hWayPoint;
							}
						}
					}
				}
				else
				{
					if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bLess(xTmp, xBestDist))
					{
						if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
						{
							MTH_tdxReal xNorm;

							MTH3D_M_vSubVector(&stTempVector, &stCurrentWPVector, &stConeTop);
							xNorm = MTH3D_M_xNormVector(&stTempVector);
							if (xNorm > 0.00001f)
							{
								if (MTH3D_M_xDotProductVector(&stTempVector, &stConeDir) > MTH3D_M_xNormVector(&stConeDir) * xNorm * MTH_M_xCos(MTH_M_xDegToRad(xAngle)))
								{
									xBestDist = xTmp;
									hBestWP = hWayPoint;
								}
							}
						}
					}
				}
			}
		}
		M_Full_GetSetParam_WayPoint(p_stValue, hBestWP);
		return p_stTree;

	case eFunc_ReseauWPLePlusDansLAxe2:
		M_EvalNextParameter(p_stValue);
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);

	case eFunc_ReseauWPLePlusDansLAxe:
		{
			MTH3D_tdstVector stAxisVector, stPersoWaypointVector;
			tdstGetSetParam stParam;

			M_EvalNextParameter(p_stValue);
			hWayPoint1 = M_GetSetParam_WayPointValue(p_stValue);
			M_EvalNextParameter(p_stValue);
			hWayPoint2 = M_GetSetParam_WayPointValue(p_stValue);
			M_EvalNextParameter(&stParam);
			stAxisVector = M_GetSetParam_stVectorValue(&stParam);
			if (hGraph == NULL)
			{
				M_Full_GetSetParam_WayPoint(p_stValue, (WP_tdhWayPoint)NULL);
				return p_stTree;
			}
			POS_fn_vGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix, &stPosPerso);
			hCurrentSectorPerso = fn_h_SectInfoGetCurrentSector(M_GetMSHandle(hNewSuperObjPerso, SectInfo));
			lNbWPInGraph = WPG_fn_lNumberOfWaypointOfGraph(hGraph);
			hBestWP = NULL;
			for (lIndex = 0; lIndex < lNbWPInGraph; lIndex++)
			{
				hWayPoint = WPG_fn_hGetWaypointOfGraph(hGraph, lIndex, &lTypeOfWP);
				if ((hWayPoint != hWayPoint1) && (hWayPoint != hWayPoint2) && ((eFuncId != eFunc_ReseauWPLePlusDansLAxe2) || ((lTypeOfWPToTest & lTypeOfWP) == lTypeOfWPToTest)))
				{
					WP_fnv_WayPoint_ComputeLocation(hWayPoint, &stCurrentWPVector);
					MTH3D_M_vSubVector(&stPersoWaypointVector, &stCurrentWPVector, &stPosPerso);
					xTmp = MTH3D_M_xNormVector(&stPersoWaypointVector);
					if (MTH_M_bEqualZero(xDistMax) || (MTH_M_bLessEqual(xTmp, xDistMax) && MTH_M_bGreaterEqual(xTmp, xDistMin)))
					{
						xTmp = MTH3D_M_xDotProductVector(&stAxisVector, &stPersoWaypointVector) / xTmp;
						if (MTH_M_bEqual(xBestDist, MTH_C_MinusONE) || MTH_M_bGreater(xTmp, xBestDist))
						{
							if (lValue)
							{
								if (!HIE_bDetectIntersectSegmentWithSuperObject(&stPosPerso, &stPersoWaypointVector, hCurrentSectorPerso))
								{
									xBestDist = xTmp;
									hBestWP = hWayPoint;
								}
							}
							else
							{
								xBestDist = xTmp;
								hBestWP = hWayPoint;
							}
						}
					}
				}
			}
			M_Full_GetSetParam_WayPoint(p_stValue, hBestWP);
			return p_stTree;
		}

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}
	return p_stTree;
}

/* 0x004DF760 */
tdstNodeInterpret *fn_p_stTravelOnAGraph(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_		         eFuncId = M_eFuncIdInterpret(p_stTree-1);
	long                       lIndex;
	unsigned long ulCapaToTest = 0;
	long lTypeOfWPToTest = 0;
	WP_tdHandleOfListOfArc		hListOfArc = NULL;
	long lWeightToTest = 0;
	long lTypeOfWP = 0L;
	long lValue = 0;
	WP_tdHandleOfGraph         hGraph;
	WP_tdhWayPoint		         hWayPoint, hWayPoint2;
	WP_tdhGraphNode				hCurrentNode;
	M_EvalNextParameter(p_stValue);
	hGraph = M_GetSetParam_GraphValue(p_stValue) ;

	if ( (eFuncId == eFunc_NetworkAffectTypeOfConnectedWP) || (eFuncId == eFunc_NetworkAffectTypeOfConnectedWPWithCapa) ) {
		M_EvalNextParameter( p_stValue );
		lTypeOfWP = (long)M_GetSetParam_CapsValue(p_stValue);
	}
	M_EvalNextParameter( p_stValue );
	hWayPoint = M_GetSetParam_WayPointValue(p_stValue) ;

	switch (eFuncId)
	{
	case eFunc_NetworkNextWPWithCapaOptimalWeight:
		M_EvalNextParameter( p_stValue );
		lWeightToTest = M_GetSetParam_lValue(p_stValue);
		M_EvalNextParameter( p_stValue );
		ulCapaToTest = (unsigned long)M_GetSetParam_CapsValue(p_stValue);
		break;
	case eFunc_NetworkNextWPWithCapa:
	case eFunc_NetworkNextWPWithExactCapa:
	case eFunc_NetworkAffectTypeOfConnectedWPWithCapa:
		M_EvalNextParameter( p_stValue );
		ulCapaToTest = (unsigned long)M_GetSetParam_CapsValue(p_stValue);
		break;
	case eFunc_NetworkNextWPOfType:
	case eFunc_NetworkNextWPOfExactType:
		M_EvalNextParameter( p_stValue );
		lTypeOfWPToTest = (long)M_GetSetParam_CapsValue(p_stValue);
		break;
	}

	if ( (eFuncId == eFunc_NetworkAffectTypeOfConnectedWP) || (eFuncId == eFunc_NetworkAffectTypeOfConnectedWPWithCapa) ) {
		M_EvalNextParameter(p_stValue);
		lValue = (unsigned char) M_GetSetParam_lValue(p_stValue);
	}
	lIndex = -1;
	hWayPoint2 = (WP_tdhWayPoint)NULL;
	LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
		if ( hCurrentNode->m_hWayPoint == hWayPoint ) {
			hWayPoint2 = hWayPoint;
			break ;
		}
	}
	if ( hWayPoint2 ) {
		hListOfArc = WPG_fn_hGetArcList(hCurrentNode);
	}

	switch(eFuncId)
	{
	case eFunc_NetworkNextWPWithCapa:
	case eFunc_NetworkNextWPWithExactCapa:
	case eFunc_NetworkNextWPWithCapaOptimalWeight:
	case eFunc_NetworkNextWPOfType:
	case eFunc_NetworkNextWPOfExactType:
		{
			hWayPoint2 = (WP_tdhWayPoint) NULL;
			if ( hListOfArc ) {
				long lBestWeight = (long) ( ((unsigned long) (1 << 31)) - 1 );
				long lMaxWeight = 0;
				WP_tdHandleOfArc hElement;
				LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, lIndex) {

					hWayPoint = hElement->m_hNode->m_hWayPoint;
					if ( ( ((eFuncId == eFunc_NetworkNextWPWithCapa) && ((hElement->m_ulCapability & ulCapaToTest) == ulCapaToTest))
						|| ((eFuncId == eFunc_NetworkNextWPWithExactCapa) && (hElement->m_ulCapability == ulCapaToTest))
						|| ((eFuncId == eFunc_NetworkNextWPOfType) && ((hElement->m_hNode->m_lTypeOfWP & lTypeOfWPToTest) == lTypeOfWPToTest))
						|| ((eFuncId == eFunc_NetworkNextWPOfExactType) && (hElement->m_hNode->m_lTypeOfWP == lTypeOfWPToTest)) )
						&& (hElement->m_lWeight < lBestWeight) ) {
						lBestWeight = hElement->m_lWeight;
						hWayPoint2 = hWayPoint;
					}
					else if ( (eFuncId == eFunc_NetworkNextWPWithCapaOptimalWeight) && ((hElement->m_ulCapability & ulCapaToTest) == ulCapaToTest)
						&& (hElement->m_lWeight <= lWeightToTest) && (hElement->m_lWeight >= lMaxWeight) ) {
						lMaxWeight = hElement->m_lWeight;
						hWayPoint2 = hWayPoint;
					}
				}
			}
			M_Full_GetSetParam_WayPoint(p_stValue, hWayPoint2);
		}
		break;

	case eFunc_NetworkAffectTypeOfConnectedWP:
	case eFunc_NetworkAffectTypeOfConnectedWPWithCapa:
		{
			long lNbOfConnectedWP = 0;
			if (lValue == 2)
			{
				LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
					hCurrentNode->m_lTypeOfWP &= ~lTypeOfWP;
				}
			}
			if (lValue == 3)
			{
				LST2_M_DynamicForEachElementOf(&hGraph->m_hListOfNode, hCurrentNode, lIndex) {
					hCurrentNode->m_lTypeOfWP = 0;
				}
			}

			if ( hListOfArc ) {
				WP_tdHandleOfArc hElement;
				LST2_M_DynamicForEachElementOf(&hListOfArc->m_hArc, hElement, lIndex) {

					if ( (eFuncId != eFunc_NetworkAffectTypeOfConnectedWPWithCapa)
						|| ((hElement->m_ulCapability & ulCapaToTest) == ulCapaToTest) ) {
						lNbOfConnectedWP++;
						switch (lValue)
						{
						case 0:
						case 2:
							hElement->m_hNode->m_lTypeOfWP |= lTypeOfWP;
							break;
						case 1:
						case 3:
							hElement->m_hNode->m_lTypeOfWP = lTypeOfWP;
							break;
						case 4:
							hElement->m_hNode->m_lTypeOfWP &= ~lTypeOfWP;;
							break;
						case 5:
							hElement->m_hNode->m_lTypeOfWP = 0;
							break;
						}

					}
				}
			}
			M_Full_GetSetParam_Integer(p_stValue, lNbOfConnectedWP );

		}
		break;

	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		break;
	}
	return(p_stTree);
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
