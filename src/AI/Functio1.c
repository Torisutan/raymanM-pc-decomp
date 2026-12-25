#include "CPA_std.h"
#include "AI/StrIntel.h"
#include "HIE/HieSpObj.h"
#include "AI/GSParam.h"
#include "COL/CollObj.h"
#include "AI/Intell.h"
#include "AI/ConvFunc.h"
#include "AI/AIMacros.h"
#include "AI/AITools.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/3dData.h"
#include "GAM/STRUCTUR/Objects.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "mec/dnmdynam.h"
#include "ai/ai_struc.h"
#include "SCT/SectExt.h"
#include "COL/Inters.h"
#include "SCT/Sector.h"
#include "GMT/GmtProto.h"

#include "AI/AI_Erm.h"
extern float fn_xStandardGameGetCustomFloatSO(HIE_tdstSuperObject *_hSO, long _lIndex);
extern int fn_lStandardGameGetCustomLongSO(HIE_tdstSuperObject *_hSO, long _lIndex);
extern void fn_vStandardGameGetCustomVectorSO(HIE_tdstSuperObject *_hSO, long _lIndex, MTH3D_tdstVector *_p_stVec);

extern unsigned long g_ulTypeMode;
extern int g_iNewImpulseTribe;

extern void fn_vComputeCollideResult(HIE_tdstSuperObject* hSender);
extern MTH3D_tdstVector g_stCollideParameterPoint;
extern MTH3D_tdstVector g_stCollideParameterVector;
extern MTH3D_tdstVector g_stCollideResultPoint;
extern MTH3D_tdstVector g_stCollideResultVector;
extern unsigned long g_ulMode;
extern unsigned long g_ulCollideTimeCounter;
extern unsigned long g_xMask;
extern unsigned long g_ulOverRideRayTraceSpoMask;
extern HIE_tdstSuperObject* g_hSuperObjectHit;

tdstNodeInterpret* fn_p_stGetPersoSighting(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdeFuncId eFuncId;
    HIE_tdstSuperObject* hNewSuperObjPerso;

    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MAT_fn_vGetRotationVectorBaseJ(hNewSuperObjPerso->hGlobalMatrix, &p_stValue->uParam.stVectorValue);
    MTH3D_M_vNegVector(&p_stValue->uParam.stVectorValue, &p_stValue->uParam.stVectorValue);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stGetCollision(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	MTH3D_tdstVector *p_stPoint;
	MTH3D_tdstVector *p_stVector,stVectorSave;
	unsigned long ulMode;
	int	bCompute = FALSE;

	M_EvalNextParameter(p_stValue);
	p_stPoint=&M_GetSetParam_stVectorValue(p_stValue);
	if (!MTH3D_M_bEqualVector (&g_stCollideParameterPoint,p_stPoint))
	{
		MTH3D_M_vCopyVector (&g_stCollideParameterPoint,p_stPoint);
		bCompute = TRUE;
	}

	M_EvalNextParameter(p_stValue);
	p_stVector=&M_GetSetParam_stVectorValue(p_stValue);
	if (!MTH3D_M_bEqualVector (&g_stCollideParameterVector,p_stVector))
	{
		MTH3D_M_vCopyVector (&g_stCollideParameterVector,p_stVector);
		bCompute = TRUE;
	}

	M_EvalNextParameter(p_stValue);
	ulMode=M_GetSetParam_ulValue (p_stValue);

	if (bCompute ||
		g_ulCollideTimeCounter != g_stEngineStructure.stEngineTimer.ulCurrentTimerCount ||
		g_ulMode != ulMode ||
		g_ulTypeMode != 2
	)
	{
		MTH3D_M_vCopyVector (&stVectorSave,&g_stCollideParameterVector);
		g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
		g_ulMode = ulMode;
		g_ulTypeMode = 2;
		g_xMask = 0;
		fn_vComputeCollideResult (p_SuperObjPerso);
		MTH3D_M_vCopyVector (&g_stCollideParameterVector,&stVectorSave);
	}

	switch (eFuncId)
	{
		case eFunc_GetCollisionPoint:
		M_Full_GetSetParam_p_stVertex(p_stValue,&g_stCollideResultPoint);
		break;

		case eFunc_GetCollisionVector:
		M_Full_GetSetParam_p_stVertex(p_stValue,&g_stCollideResultVector);
		break;

		case eFunc_GetCollisionPerso:
		M_Full_GetSetParam_Perso(p_stValue,g_hSuperObjectHit);
		break;

		default:
break;
	}

	g_ulOverRideRayTraceSpoMask = HIE_C_Flag_ulNotHitByRayTrace;

	return(p_stTree);
}

extern GMT_tdxHandleToCollideMaterial g_hColMatHit;
extern unsigned char fn_ucSetDsgVar(unsigned char ucDsgVarId, unsigned char ucIndex, AI_tdstMind *p_stMind, tdstGetSetParam *p_stGetSetParam);

/* 0x004E2360 */
tdstNodeInterpret *fn_p_stGetFirstCollisionInfo(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	tdstGetSetParam stParam;
	MTH3D_tdstVector stVectorSave;
	unsigned long ulMaterialId;
	unsigned long ulMode;
	unsigned char ucVarId;
	AI_tdstMind *p_stMind;

	M_EvalNextParameter(&stParam);
	MTH3D_M_vCopyVector(&g_stCollideParameterPoint, &M_GetSetParam_stVertexValue(&stParam));
	M_EvalNextParameter(&stParam);
	MTH3D_M_vCopyVector(&g_stCollideParameterVector, &M_GetSetParam_stVectorValue(&stParam));
	M_EvalNextParameter(&stParam);
	ulMode = M_GetSetParam_ulValue(&stParam);
	MTH3D_M_vCopyVector(&stVectorSave, &g_stCollideParameterVector);
	g_xMask = 0;
	g_ulCollideTimeCounter = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
	g_ulMode = ulMode;
	g_ulTypeMode = 1;
	fn_vComputeCollideResult(p_SuperObjPerso);
	MTH3D_M_vCopyVector(&g_stCollideParameterVector, &stVectorSave);
	g_xMask = 0;
	if ((g_hColMatHit != NULL) && (g_hColMatHit != (GMT_tdxHandleToCollideMaterial)-1))
		ulMaterialId = GMT_fn_hGetCollideMaterialIdentifier(g_hColMatHit);
	else
		ulMaterialId = 0;
	g_ulOverRideRayTraceSpoMask = 0x40;

	M_vEvalNextVarId(p_stMind, ucVarId);
	stParam.uParam.ulValue = ulMaterialId;
	stParam.eType = E_vt_Mask;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_vEvalNextVarId(p_stMind, ucVarId);
	MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &g_stCollideResultPoint);
	stParam.eType = E_vt_Vector;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_vEvalNextVarId(p_stMind, ucVarId);
	MTH3D_M_vCopyVector(&stParam.uParam.stVectorValue, &g_stCollideResultVector);
	stParam.eType = E_vt_Vector;
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_vEvalNextVarId(p_stMind, ucVarId);
	M_Full_GetSetParam_Perso(&stParam, g_hSuperObjectHit);
	fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);

	M_Full_GetSetParam_Integer(p_stValue, (g_hSuperObjectHit != NULL));
	p_stValue->eType = (enum tdeVariableType_)6;
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_GetMechanicParameter(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    DNM_tdstDynamics     *pstDynamic;
    MS_tdxHandleToDynam   h_Dynam;
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    MTH_tdxReal           xNulValue = MTH_C_ZERO;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
    if (!h_Dynam)
    {
        M_Full_GetSetParam_Float ( p_stValue, xNulValue );
        return (p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eFuncId)
    {
    case eFunc_GetMechanicGravityFactor:
        {
            MTH_tdxReal xGravity = DNM_M_xDynamicsGetGravityFactor (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xGravity );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicSlide:
        {
            MTH_tdxReal xSlide = DNM_M_xDynamicsGetSlide (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlide );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicRebound:
        {
            MTH_tdxReal xRebound = DNM_M_xDynamicsGetRebound (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xRebound );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicSlopeLimit:
        {
            MTH_tdxReal xSlopeLimit = MTH_M_xTan (MTH_M_xDegToRad (DNM_M_xDynamicsGetSlopeLimit (pstDynamic)));
            M_Full_GetSetParam_Float ( p_stValue, xSlopeLimit );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicInertiaX:
        {
            MTH_tdxReal xInertiaX = DNM_M_xDynamicsGetInertiaFactorX (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xInertiaX );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicInertiaY:
        {
            MTH_tdxReal xInertiaY = DNM_M_xDynamicsGetInertiaFactorY (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xInertiaY );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicInertiaZ:
        {
            MTH_tdxReal xInertiaZ = DNM_M_xDynamicsGetInertiaFactorZ (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xInertiaZ );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicTiltIntensity:
        {
            MTH_tdxReal xTiltIntensity = DNM_M_xDynamicsGetTiltIntensity (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xTiltIntensity );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicTiltInertia:
        {
            MTH_tdxReal xTiltInertia = DNM_M_xDynamicsGetTiltInertia (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xTiltInertia );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicTiltOrigin:
        {
            MTH_tdxReal xTiltOrigin = DNM_M_xDynamicsGetTiltOrigin (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xTiltOrigin );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicMaxSpeed:
        {
            MTH3D_tdstVector stSpeedLimit;
            MTH3D_M_vCopyVector ( &stSpeedLimit, DNM_M_pDynamicsGetMaxSpeed (pstDynamic) );
            M_Full_GetSetParam_p_stVertex (p_stValue,&stSpeedLimit);
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicStreamPriority:
        {
            MTH_tdxReal xStreamPriority = DNM_M_xDynamicsGetStreamPriority (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xStreamPriority );
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicStreamSpeed:
        {
            MTH3D_tdstVector stStreamSpeed;
            MTH3D_M_vCopyVector ( &stStreamSpeed, DNM_M_pDynamicsGetStreamSpeed (pstDynamic) );
            M_Full_GetSetParam_p_stVertex (p_stValue,&stStreamSpeed);
        }
        return (p_stTree);
        break;

    case eFunc_GetMechanicStreamFactor:
        {
            MTH_tdxReal xStreamFactor = DNM_M_xDynamicsGetStreamFactor (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xStreamFactor );
        }
        return (p_stTree);
        break;

    case eFunc_GetSlideFactorX:
        {
            MTH_tdxReal xSlideFactorX = DNM_M_xDynamicsGetSlideFactorX (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlideFactorX );
        }
        return (p_stTree);
        break;

    case eFunc_GetSlideFactorY:
        {
            MTH_tdxReal xSlideFactorY = DNM_M_xDynamicsGetSlideFactorY (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlideFactorY );
        }
        return (p_stTree);
        break;

    case eFunc_GetSlideFactorZ:
        {
            MTH_tdxReal xSlideFactorZ = DNM_M_xDynamicsGetSlideFactorZ (pstDynamic);
            M_Full_GetSetParam_Float ( p_stValue, xSlideFactorZ );
        }
        return (p_stTree);
        break;

    case eFunc_GetSpeedAnim:
        M_Full_GetSetParam_p_stVertex (p_stValue,DNM_M_p_stDynamicsGetSpeedAnim (pstDynamic));
        return (p_stTree);
        break;

    default:
        break;
    }

    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

/* 0x004E3070 */
tdstNodeInterpret* fn_p_GetCollidedSPO(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    DNM_tdstReport* p_stDynamReport;
    HIE_tdstSuperObject* hNewSuperObjPerso;
    HIE_tdstSuperObject* p_CollidedSPO;
    tdeFuncId eValue;
    p_CollidedSPO = NULL;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFunc_GetSPO_GetCollidedSPO), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam == NULL) {
        return p_stTree;
    }
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport != NULL) {
        eValue = p_stTree[-1].uId.eFuncId;
        switch (eValue) {
        case eFunc_GetSPO_GetCollidedSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 1) == 1) {
                p_CollidedSPO = p_stDynamReport->m_stGround.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedWallSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 4) == 4) {
                p_CollidedSPO = p_stDynamReport->m_stWall.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedCeilingSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 16) == 16) {
                p_CollidedSPO = p_stDynamReport->m_stCeil.mp_stSupObj;
            }
            break;
        default:
            break;
        }
    }
    p_stValue->uParam.lValue = p_CollidedSPO;
    p_stValue->eType = (tdeVariableType)30;
    return p_stTree;
}

tdstNodeInterpret *fn_p_GetCustomValuesFunc(HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	HIE_tdstSuperObject *hNewSuperObjPerso;
	tdstGetSetParam stParam;
	MTH3D_tdstVector stVector;
	short xIndex;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
	M_EvalNextParameter(&stParam);
	xIndex = (short)M_GetSetParam_lValue(&stParam);

	switch (eFuncId)
	{
	case eFunc_GetOneCustomFloat:
		M_Full_GetSetParam_Float(p_stValue, fn_xStandardGameGetCustomFloatSO(hNewSuperObjPerso, xIndex));
		break;
	case eFunc_GetOneCustomLong:
		M_Full_GetSetParam_Integer(p_stValue, fn_lStandardGameGetCustomLongSO(hNewSuperObjPerso, xIndex));
		break;
	case eFunc_GetOneCustomVector:
		fn_vStandardGameGetCustomVectorSO(hNewSuperObjPerso, xIndex, &stVector);
		M_Full_GetSetParam_p_stVertex(p_stValue, &stVector);
		break;
	default:
		M_AIFatalError(E_uwAIFatalNotValidFunction);
		return p_stTree;
	}
	return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_ComputeJumpImpulsion(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hPerso;
    tdstGetSetParam    stParam;
    MTH3D_tdstVector      stStartPosition;
    MTH3D_tdstVector      stEndPosition;
    MTH3D_tdstVector      stImpulsion;
    MTH3D_tdstVector      stNullVector;
    MTH_tdxReal           xDeltaZ;
    MTH_tdxReal           xZmax;
    MTH_tdxReal           xG;
    MTH_tdxReal           xDelta;
    MTH_tdxReal           xt;
    MTH_tdxReal           xa, xb, xc;
    DNM_tdstDynamics     *p_stDynamic;
    void                 *h_Dynam;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    MTH3D_M_vNullVector(&stNullVector);

    M_EvalNextParameter(&stParam);
    stStartPosition = M_GetSetParam_stVectorValue(&stParam);

    M_EvalNextParameter(&stParam);
    stEndPosition = M_GetSetParam_stVectorValue(&stParam);

    M_EvalNextParameter(&stParam);
    xDeltaZ = M_ReturnParam_xValue(&stParam);

    if (MTH_M_bLessEqual(xDeltaZ, MTH_C_ZERO))
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    xZmax = MTH_M_xAdd(xDeltaZ, MTH3D_M_xGetZofVector(&stEndPosition));
    if (MTH_M_bLess(xZmax, MTH3D_M_xGetZofVector(&stStartPosition)))
        xZmax = MTH_M_xAdd(xDeltaZ, MTH3D_M_xGetZofVector(&stStartPosition));

    MTH3D_M_vNullVector(&stImpulsion);
    MTH3D_M_vNullVector(&stNullVector);
    M_Full_GetSetParam_p_stVertex(p_stValue, &stImpulsion);

    h_Dynam = M_GetMSHandle(hPerso,Dynam);
    if (!h_Dynam)
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }
    p_stDynamic = (DNM_tdstDynamics *)fn_p_stDynamGetDynamics(h_Dynam);
    if (!p_stDynamic)
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    xG = DNM_M_xDynamicsGetGravityFactor(p_stDynamic);
    if (MTH_M_bIsNull(xG))
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    MTH3D_M_vSetZofVector(&stImpulsion, MTH_M_xSqrt(MTH_M_xMul(MTH_M_xMul(MTH_M_xSub(xZmax, MTH3D_M_xGetZofVector(&stStartPosition)), MTH_C_2), xG)));

    xa = MTH_M_xMul(xG, MTH_C_MinusInv2);
    xb = MTH3D_M_xGetZofVector(&stImpulsion);
    xc = MTH_M_xSub(MTH3D_M_xGetZofVector(&stStartPosition), MTH3D_M_xGetZofVector(&stEndPosition));
    xDelta = MTH_M_xTrinomeDelta(xa, xb, xc);
    if (MTH_M_bLess(xDelta, MTH_C_ZERO))
    {
        M_Full_GetSetParam_p_stVertex(p_stValue, &stNullVector);
        return (p_stTree);
    }

    xt = MTH_M_xDiv(MTH_M_xSub(MTH_M_xNeg(xb), MTH_M_xSqrt(xDelta)), MTH_M_xMul(MTH_C_2, xa));

    MTH3D_M_vSetXofVector(&stImpulsion, MTH_M_xDiv(MTH_M_xSub(MTH3D_M_xGetXofVector(&stEndPosition), MTH3D_M_xGetXofVector(&stStartPosition)), xt));

    MTH3D_M_vSetYofVector(&stImpulsion, MTH_M_xDiv(MTH_M_xSub(MTH3D_M_xGetYofVector(&stEndPosition), MTH3D_M_xGetYofVector(&stStartPosition)), xt));

    if (g_iNewImpulseTribe)
    {
        xZmax = MTH_M_xAdd(xZmax, MTH_M_xMul(MTH3D_M_xGetZofVector(&stImpulsion), 0.08f));
        MTH3D_M_vSetZofVector(&stImpulsion, MTH_M_xSqrt(MTH_M_xMul(MTH_M_xMul(MTH_M_xSub(xZmax, MTH3D_M_xGetZofVector(&stStartPosition)), MTH_C_2), xG)));
    }

    M_Full_GetSetParam_p_stVertex(p_stValue, &stImpulsion);
    return (p_stTree);
}

/* 0x004E3950 */
tdstNodeInterpret* fn_p_stGetDriversAvailable(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.lValue = 0; p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

/* 0x004E3990 */
tdstNodeInterpret* fn_p_stGetNbLanguages(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.lValue = g_stEngineStructure.ucNbLanguages; p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

/* 0x004E3B20 */
tdstNodeInterpret* fn_p_stGetVideoOptions(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    p_stValue->uParam.lValue = 1;
    p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

/* 0x004E3C70 */
tdstNodeInterpret* fn_p_stGetCurrentFrame(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    HIE_tdstSuperObject* hPerso;
    tdeFuncId eFuncId;
    tdst3dData* h3dData;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = (p_stTree - 1)->uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    h3dData = hPerso->hLinkedObject.p_stCharacter->h_3dData;
    if (h3dData != NULL) {
        switch (eFuncId) {
        case eFunc_GetCurrentFrame:
            ulValue = (unsigned short)MTH_M_xRealToLong(h3dData->xCurrentFrame);
            break;
        default:
            fn_vOnAIErm_M_UpdateLastError(39, NULL);
            break;
        }
    }
    p_stValue->uParam.lValue = ulValue; p_stValue->eType = (tdeVariableType)6;
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stComputeProtectKey(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    HIE_tdstSuperObject  *hNewSuperObjPerso;
    tdstGetSetParam    stParam;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);

    M_Full_GetSetParam_Integer(p_stValue, 0);
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stComputeXor(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
    tdstGetSetParam       stParam1, stParam2;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned long         ulResult = 0;
    unsigned long         ulModule;
    unsigned long         ulValue1;

    ulModule = (unsigned long)GetModuleHandleA(NULL);

    M_EvalNextParameter(&stParam1);
    ulValue1 = (unsigned long)M_GetSetParam_lValue(&stParam1);
    if (eFuncId == eFunc_GetMemoryValue)
    {
        ulResult = *(unsigned long *)(ulModule + ulValue1);
    }
    else
    {
        M_EvalNextParameter(&stParam2);
        switch (eFuncId)
        {
        case eFunc_Xor:         ulResult = ulValue1 ^ (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case AI_PC_C_And:       ulResult = ulValue1 & (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case AI_PC_C_Or:        ulResult = ulValue1 | (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_DivUnsigned: ulResult = ulValue1 / (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_MulUnsigned: ulResult = ulValue1 * (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_AddUnsigned: ulResult = ulValue1 + (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_SubUnsigned: ulResult = ulValue1 - (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        }
    }

    M_GetSetParam_lValue(p_stValue) = (long)ulResult;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

/* 0x004E4030 */
tdstNodeInterpret* fn_p_stComputeNot(HIE_tdstSuperObject* p_SuperObjPerso, tdstNodeInterpret* p_stTree, tdstGetSetParam* p_stValue)
{
    tdstGetSetParam stParam1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    p_stValue->uParam.lValue = ~stParam1.uParam.lValue;
    p_stValue->eType = (tdeVariableType)7;
    return p_stTree;
}

tdstNodeInterpret *__cdecl fn_p_stMiscFunction(
    HIE_tdstSuperObject *p_SuperObjPerso, tdstNodeInterpret *p_stTree, tdstGetSetParam *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	switch(eFuncId)
	{
	case eFunc_GetSubMapId:
		M_Full_GetSetParam_Integer(p_stValue, GAM_M_GetSubMap(fn_lGetSubMapNumber()));
		return p_stTree;
		break;

  case eFunc_GetGlobalCounter:
		M_Full_GetSetParam_Integer(p_stValue, g_stEngineStructure.ucLevelGlobalCounter);
    return p_stTree;
    break;

  case eFunc_CountGeneratedObjects:
    {
      long lNbAlways;

			M_EvalNextParameter(p_stValue);

      lNbAlways = fn_ulGetNumberOfAlwaysBelongingToMe(M_GetSetParam_p_stSupObjValue(p_stValue));

			M_Full_GetSetParam_Integer(p_stValue, lNbAlways);
    }
		return p_stTree;
		break;

	case eFunc_CastIntegerToChannel:

		M_EvalNextParameter(p_stValue);

		M_GetSetParam_Type(p_stValue) = E_vt_Module;
		return p_stTree;
		break;

	case eFunc_GenerateObject:
		{
			struct tdstEngineObject_ *p_stEngineObject=NULL;
			HIE_tdstSuperObject *p_SuperObjPersoGenerated=NULL;
			MTH3D_tdstVector *p_stVertex;

			M_EvalNextParameter(p_stValue);
			p_stEngineObject=M_GetSetParam_p_stEngineObjValue(p_stValue);

			M_EvalNextParameter(p_stValue);
			p_stVertex = &M_GetSetParam_stVertexValue(p_stValue);

			if (p_stEngineObject!= NULL)
			{
				if (fn_ucIsAnAlwaysModel(p_stEngineObject))
				{
					POS_tdstCompletePosition stMatrix;
					tdObjectType otObjectModelType = M_ObjectGetModelType(p_stEngineObject);

					MAT_fn_vSetIdentity(&stMatrix);
					POS_fn_vSetTranslationVector(&stMatrix,p_stVertex);

					p_SuperObjPersoGenerated = fn_p_stAllocateAlways(otObjectModelType, gp_stDynamicWorld, p_SuperObjPerso, 0, &stMatrix);
				}
			}
      M_Full_GetSetParam_Perso(p_stValue, p_SuperObjPersoGenerated);
		}
		return p_stTree;
		break;

	default:
		return(p_stTree);
		break;
	}
}
