#include <stddef.h>

#include "acp_base.h"
#include "HDL/HDL.h"
#include "GAM.h"
#include "SPO/HieExt.h"
#include "GAM/STRUCTUR/Engmode.h"
#include "MEC/MecBase.h"
#include "MEC/MECTools.h"
#include "MEC/MECOpt.h"
#include "MEC/MECBhv.h"
#include "MEC/MECCol.h"
#include "MEC/MECPfm.h"
#include "MEC.h"
#include "SPO.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS.h"

#include "MEC/MECDef.h"
#include "MEC/DNMSurSt.h"
#include "MEC/DNMMth.h"
#include "MEC/mbase.h"

extern void MAT_fn_vGetRotationVectorBaseJ(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stVector);
extern void MAT_fn_vGetRotationMatrix(MAT_tdstTransformation* _hTransform, MTH3D_tdstMatrix* _p_stMatrix);
extern void MAT_fn_vSetScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale);

DNM_tdstMecReport g_stReport;

MTH_tdxReal MEC_g_xBaseCoeff = C_xDNM_BASE_COEF;
MTH_tdxReal MEC_g_xWalkCoeff = C_xDNM_WALK_COEF;

extern long g_lCallCounter;
extern ACP_tdxBool g_bHighSpeed;

POS_tdstCompletePosition *POS_g_p_stIdentityMatrix;

MTH_tdxReal MEC_g_xClimbSpeedLimit = 0.7f;
long g_iNewMecaTribe = 1;
#define MEC_C_lNbFrame	1

extern long lZWaterValidity;
extern unsigned char MAT_fn_bAreEquivalent(MAT_tdstTransformation* _hTransform1, MAT_tdstTransformation* _hTransform2);
extern void MAT_fn_vGetScale(MAT_tdstTransformation *_hMatrix, MTH3D_tdstVector *_p_stScale);
extern void MAT_fn_vSetRotationMatrix(MAT_tdstTransformation *_hMatrix, MTH3D_tdstMatrix *_p_stMatrix);
extern void MEC_fn_vSwimObstacleManagement(DNM_tdstDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT);

#include "GAM/Actions/CollSet.h"

extern void MAT_fn_vInitTransformationAndType(MAT_tdstTransformation* _hTransform, MAT_tdeTranformationType _eType, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK, MTH3D_tdstVector* _p_stTranslation);
extern void MAT_fn_vCompose(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hA, MAT_tdstTransformation* _hB);

int g_iNewImpulseTribe = 1;

long MEC_fn_lComputeCall(DNM_tdstDynamics *p_stDynamic,
HIE_tdstSuperObject *hSupObj,
MTH_tdxReal xDT, MTH_tdxReal xCoef)
{
    long lNbFrame, lCall;
    POS_tdxHandleToPosition hPreviousMatrix, hCurrentMatrix;
    MTH3D_tdstVector *p_stPreviousPosition, *p_stCurrentPosition;
    MTH3D_tdstVector stVector;

    hCurrentMatrix       = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix      = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    p_stPreviousPosition = POS_fn_p_stGetTranslationVector(hPreviousMatrix);
    p_stCurrentPosition  = POS_fn_p_stGetTranslationVector(hCurrentMatrix);

    MTH3D_M_vSubVector(&stVector, p_stCurrentPosition, p_stPreviousPosition);

    if ((fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_RAYMAN_CUSTOM_BIT)
        == C_ulDNM_RAYMAN_CUSTOM_BIT)
    {
        lCall = MTH_M_xRealToLong(MTH_M_xAdd(
        MTH_M_xMul(MTH_M_xDiv(MTH3D_M_xNormVector(&stVector),
        C_ulDNM_RAYMAN_ZDM_RADIUS),
        xCoef),
        MTH_C_ONE));
    }
    else
    {

        lNbFrame = MTH_M_xRealToLong(ceil(MTH_M_xDiv(xDT, M_xGetFrameLength(g_stEngineStructure.stEngineTimer))));
        lCall = 1;
        if (lNbFrame > 4 && MTH_M_bGreater(MTH3D_M_xNormVector(&stVector), MTH_C_Inv2))
            lCall = 2;
    }

    return lCall;
}

/* 0x00529950 */
void __cdecl MEC_vImposeRotationVector(DNM_tdstDynamics *p_stDynamic,
                                       MTH3D_tdstVector *p_stX,
                                       MTH3D_tdstVector *p_stY,
                                       MTH3D_tdstVector *p_stZ)
{
    MTH3D_tdstMatrix *p_stImposeRotationMatrix;

    if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;

    p_stImposeRotationMatrix = DNM_M_p_stDynamicsGetImposeRotationMatrix(p_stDynamic);
    MTH3D_M_vSetVectorsInMatrix(p_stImposeRotationMatrix, p_stX, p_stY, p_stZ);

    DNM_M_vDynamicsSetImposeRotation(p_stDynamic, 1  );
}

/* 0x005299D0 */
void MEC_vImposeRelativeRotation(DNM_tdstDynamics* p_stDynamic, MTH3D_tdstMatrix* p_stRotationMatrix)
{
    MAT_tdstTransformation stTmp;
    MAT_tdstTransformation* hCurrentMatrix;
    if (!((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 0x80) ? 1 : 0))
    {
        hCurrentMatrix = &p_stDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix;
        MAT_fn_vInitTransformationAndType(&stTmp, MAT_eTransform_Rotation, &p_stRotationMatrix->stCol_0, &p_stRotationMatrix->stCol_1, &p_stRotationMatrix->stCol_2, NULL);
        MAT_fn_vCompose(hCurrentMatrix, hCurrentMatrix, &stTmp);
        if ((p_stDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4) ? 1 : 0) { MEC_fn_vCancelTilt(p_stDynamic); }
    }
}

/* 0x00529A30 */
void __cdecl MEC_vImposeTranslation(DNM_tdstDynamics *p_stDynamic,
                                    MTH3D_tdstVector *p_stVector)
{
    MTH3D_tdstVector stVector;
    MTH3D_tdstVector *p_stCurrentTranslation;
    POS_tdxHandleToPosition hCurrentMatrix;

    if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;

    DNM_M_vDynamicsSetImposeTranslation(p_stDynamic, 1  );
    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    p_stCurrentTranslation = POS_fn_p_stGetTranslationVector(hCurrentMatrix);

    MTH3D_M_vSubVector(&stVector, p_stVector, p_stCurrentTranslation);
    MTH3D_M_vCopyVector(DNM_M_pDynamicsGetAddTranslation(p_stDynamic), &stVector);
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
}

void __cdecl MEC_vInitTranslation(DNM_tdstDynamics *p_stDynamic,
                                  HIE_tdstSuperObject *hSupObj,
                                  MTH3D_tdstVector *p_stVector)
{
    POS_tdxHandleToPosition hCurrentMatrix, hPreviousMatrix;
    POS_tdxHandleToPosition hAbsolutePreviousMatrix, hPrevPreviousMatrix;
    POS_tdxHandleToPosition hGlobalMatrix;

    if (DNM_M_bDynamicsIsInit(p_stDynamic))
    {
        hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj);
        POS_fn_vSetTranslationVector(hGlobalMatrix, p_stVector);
    }
    else
    {

        hCurrentMatrix  = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
        hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
        hGlobalMatrix   = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj);

        POS_fn_vSetTranslationVector(hCurrentMatrix, p_stVector);
        POS_fn_vSetTranslationVector(hPreviousMatrix, p_stVector);
        POS_fn_vCopyMatrix(hGlobalMatrix, hCurrentMatrix);

        if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
        {
            hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(p_stDynamic);
            hPrevPreviousMatrix     = DNM_M_p_stDynamicsGetPrevPreviousMatrix(p_stDynamic);

            POS_fn_vSetTranslationVector(hAbsolutePreviousMatrix, p_stVector);
            POS_fn_vSetTranslationVector(hPrevPreviousMatrix, p_stVector);
        }
    }

    HIE_fn_vComputeNewRelativeMatrix(hSupObj);

    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetAddTranslation(p_stDynamic));

    if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
    {
        MTH3D_M_vNullVector(DNM_M_pDynamicsGetInertiaTranslation(p_stDynamic));
    }
}

/* 0x00529C10 */
void __cdecl MEC_fn_vImposeActorMatrix(HIE_tdstSuperObject *hSupObj)
{
    POS_tdxHandleToPosition hCurrentMatrix, hPreviousMatrix;
    POS_tdxHandleToPosition hAbsolutePreviousMatrix, hPrevPreviousMatrix;
    POS_tdxHandleToPosition hGlobalMatrix;
    DNM_tdstDynamics *p_stDynamic;

    p_stDynamic = fn_p_stDynamGetDynamicsSO(hSupObj);
    if (!p_stDynamic) return;

    hCurrentMatrix  = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic);
    hGlobalMatrix   = HIE_fn_hGetSuperObjectGlobalMatrix(hSupObj);

    POS_fn_vCopyMatrix(hCurrentMatrix, hGlobalMatrix);
    POS_fn_vCopyMatrix(hPreviousMatrix, hGlobalMatrix);
    MTH3D_M_vNullVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic));
    DNM_M_vDynamicsSetActorMove(p_stDynamic, 1  );

    if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
    {
        hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(p_stDynamic);
        hPrevPreviousMatrix     = DNM_M_p_stDynamicsGetPrevPreviousMatrix(p_stDynamic);

        POS_fn_vCopyMatrix(hAbsolutePreviousMatrix, hGlobalMatrix);
        POS_fn_vCopyMatrix(hPrevPreviousMatrix, hGlobalMatrix);
    }
}

void __cdecl MEC_vTurnAroundZAxis(struct DNM_stDynamics *p_stDynamic, MTH_tdxReal xAngle)
{
    POS_tdxHandleToPosition hCurrentMatrix;
    MTH3D_tdstVector stVectorZ;
    MTH3D_tdstVector stMove;

    if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;
    if (MTH_M_bIsNull(xAngle)) return;

    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);

    if (DNM_M_bDynamicsIsTilt(p_stDynamic))
    {
        MTH3D_tdstVector stI, stJ, stK;
        MTH_tdxReal xCos, xSin;
        POS_tdstCompletePosition stMatrix;

        xCos = MTH_M_xCos(xAngle);
        xSin = MTH_M_xSin(xAngle);

        POS_fn_vGetTranslationVector(hCurrentMatrix, &stMove);
        MAT_fn_vSetIdentity(&stMatrix);
        MTH3D_M_vSetVectorElements(&stI, xCos, xSin, MTH_C_ZERO);
        MTH3D_M_vSetVectorElements(&stJ, MTH_M_xNeg(xSin), xCos, MTH_C_ZERO);
        MTH3D_M_vSetBaseKVector(&stK);

        MAT_fn_vSetRotationVectors(&stMatrix, &stI, &stJ, &stK);
        MAT_fn_vCompose(hCurrentMatrix, &stMatrix, hCurrentMatrix);
        POS_fn_vSetTranslationVectorInlined(hCurrentMatrix, &stMove);
        return;
    }

    POS_fn_vGetTranslationVector(hCurrentMatrix, &stMove);
    MTH3D_M_vSetVectorElements(&stVectorZ, MTH_C_ZERO, MTH_C_ZERO, MTH_C_MinusONE);
    MAT_fn_vRotateAroundAxis(hCurrentMatrix, &stVectorZ, xAngle);
    POS_fn_vSetTranslationVectorInlined(hCurrentMatrix, &stMove);
}

void __cdecl MEC_vTurnAbsolute(DNM_tdstDynamics *p_stDynamic,
                               MTH3D_tdstVector *p_stVector)
{
    POS_tdxHandleToPosition hCurrentMatrix;
    MTH3D_tdstMatrix stMatrix;

    if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;
    if (MTH3D_M_bIsNullVector(p_stVector)) return;

    hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);

    MAT_fn_vGetRotationMatrix(hCurrentMatrix, &stMatrix);

    MTH3D_M_vNormalizeVector(&stMatrix.stCol_1, p_stVector);
    MTH3D_M_vNegVector(&stMatrix.stCol_1, &stMatrix.stCol_1);
    MTH3D_M_vCrossProductVector(&stMatrix.stCol_0, &stMatrix.stCol_1, &stMatrix.stCol_2);
    MTH3D_M_vCrossProductVector(&stMatrix.stCol_1, &stMatrix.stCol_2, &stMatrix.stCol_0);
    MAT_fn_vInitTransformationAndType(hCurrentMatrix, MAT_eTransform_Rotation, &stMatrix.stCol_0, &stMatrix.stCol_1, &stMatrix.stCol_2, POS_fn_p_stGetTranslationVector(hCurrentMatrix));
    MAT_fn_vSetScale(hCurrentMatrix, &p_stDynamic->m_tdstDynamicsBaseBlock.m_stScale);

    if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
        MEC_fn_vCancelTilt(p_stDynamic);
}

/* 0x00529FD0 */
void __cdecl DNM_fn_vSetHangingLimit(DNM_tdstDynamics *p_stDynamic,
                                     MTH_tdxReal xValue)
{
    if (MEC_fn_bIsPlatform(p_stDynamic))
    {
        HIE_tdstSuperObject *hPlatformSO = DNM_M_hDynamicsGetPlatformSO(p_stDynamic);
        POS_tdxHandleToPosition hGlobal = HIE_fn_hGetSuperObjectGlobalMatrix(hPlatformSO);
        MTH_tdxReal xPlatformZ = MTH3D_M_xGetZofVector(
            POS_fn_p_stGetTranslationVector(hGlobal));
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, MTH_M_xSub(xValue, xPlatformZ));
    }
    else
    {
        DNM_M_vDynamicsSetHangingLimit(p_stDynamic, xValue);
    }
}

void __cdecl MEC_fn_vUpdateSpeed(HIE_tdstSuperObject *hSupObj)
{
    MS_tdxHandleToDynam h_Dynam;
    DNM_tdstDynamics *p_stDynamic;
    MTH3D_tdstVector *p_stSpeed;
    POS_tdxHandleToPosition hPreviousMatrix;
    MTH3D_tdstVector stCurrentY;
    MTH3D_tdstVector stPreviousY;
    MTH3D_tdstVector stAxis;
    MTH3D_tdstVector  stCrossProduct;
    MTH_tdstMove* p_stMove;
    MTH_tdxReal xDotProd, xAngle;

    h_Dynam = M_GetMSHandle(hSupObj,Dynam);
    if (!h_Dynam) return;
    p_stDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if ( !DNM_M_bDynamicsIsComplexSize(p_stDynamic) || !DNM_M_bDynamicsIsCollisionReport(p_stDynamic) ) return;

    p_stSpeed = DNM_M_pDynamicsGetPreviousSpeed (p_stDynamic);
    hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);

    MAT_fn_vGetRotationVectorBaseJ ( hPreviousMatrix, &stCurrentY );

    p_stMove = DNM_M_p_stReportGetAbsoluteCurrSpeed ( DNM_M_p_stDynamicsGetReport (p_stDynamic) );
    MTH3D_M_vCopyVector (&stPreviousY,MTH_M_p_stRotationGetAxis(MTH_M_p_stMoveGetAngular(p_stMove)));

    xDotProd = MTH3D_M_xDotProductVector (&stPreviousY,&stCurrentY);
    MTH3D_M_vCrossProductVectorWithoutBuffer (&stCrossProduct, &stPreviousY, &stCurrentY);

    xDotProd = MTH_M_xMin ( MTH_M_xMax ( xDotProd, MTH_C_MinusONE ), MTH_C_ONE );

    if (MTH_M_bGreater(MTH3D_M_xGetZofVector(&stCrossProduct),MTH_C_ZERO))
    {
        xAngle = MTH_M_xACos (xDotProd);
    }
    else
    {
        xAngle = MTH_M_xNeg (MTH_M_xACos(xDotProd));
    }

    MTH3D_M_vSetBaseKVector (&stAxis);
    MTH_M_MoveSetAngularPosition ( p_stMove, xAngle, &stAxis );
}

/* 0x00528800 */
void MEC_fn_vBaseManager(DNM_tdstDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT)
{
	long lCall, lCounter;

	lCall = MEC_fn_lComputeCall ( p_stDynamic, hSupObj, xDT, MEC_g_xBaseCoeff );

	MEC_fn_vSlowMode (p_stDynamic,lCall);
	MEC_fn_vBaseObstacleManagement ( p_stDynamic, hSupObj, xDT );
	for (lCounter=1; lCounter<lCall; lCounter++)
	{
		MEC_fn_vRepeatMove (p_stDynamic);
		MEC_fn_vBaseObstacleManagement ( p_stDynamic, hSupObj, xDT );
	}
	MEC_fn_vNormalMode (p_stDynamic,lCall);
}

/* 0x00528870 */
void MEC_fn_vWalkManager(DNM_tdstDynamics *p_stDynamic, HIE_tdxHandleToSuperObject hSupObj, MTH_tdxReal xDT)
{
	long lCall, lCounter;

	lCall = MEC_fn_lComputeCall ( p_stDynamic, hSupObj, xDT, MEC_g_xWalkCoeff );

	MEC_fn_vSlowMode (p_stDynamic,lCall);
	MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
	for (lCounter=1; lCounter<lCall; lCounter++)
	{
		g_lCallCounter = 0;
		MEC_fn_vRepeatMove (p_stDynamic);
		MEC_fn_vGroundObstacleManagement ( p_stDynamic, hSupObj, xDT );
	}
	MEC_fn_vNormalMode (p_stDynamic,lCall);
}

void FUN_005288E0(DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT)
{
    if (!DNM_M_bDynamicsIsNoGravity(p_stDynamic))
        POS_fn_vSetZTranslationInlined(DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic),
            MTH_M_xAdd(MTH_M_xMul(MTH3D_M_xGetZofVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), xDT), POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic))->xZ));
}

static __inline MTH_tdxReal MEC_fn_xNormVector(MTH3D_tdstVector *_p_stVector)
{
	MTH_tdxReal xX, xY, xZ;

	xX = _p_stVector->xX;
	xY = _p_stVector->xY;
	xZ = _p_stVector->xZ;
	return MTH_M_xSqrt(MTH_M_xAdd(MTH_M_xAdd(MTH_M_xMul(xX,xX),MTH_M_xMul(xY,xY)),MTH_M_xMul(xZ,xZ)));
}

/* 0x00528920 */
DNM_tdstDynamics *MEC_p_stDynamicsBaseMechanics(
	struct DNM_stDynamics	*p_stDynamic,
	HIE_tdxHandleToSuperObject hSupObj,
	DNM_tdstParsingDatas *p_stParsingDatas,
	DNM_tdxHandleToMecIdentityCard h_MecIdCard,
	MTH_tdxReal		  xDT)
{
	POS_tdxHandleToPosition hGlobalMatrix;
	POS_tdxHandleToPosition hCurrentMatrix;
	POS_tdxHandleToPosition hPreviousMatrix;
	POS_tdxHandleToPosition hPrevPreviousMatrix = NULL;
	POS_tdxHandleToPosition hAbsolutePreviousMatrix = NULL;
	POS_tdxHandleToPosition hPreviousReferenceMatrix;
	POS_tdxHandleToPosition hInvPreviousReferenceMatrix;
	POS_tdxHandleToPosition hPrevPreviousReferenceMatrix;
	POS_tdxHandleToPosition hRefMatrix;
	POS_tdxHandleToPosition hInvRefMatrix;
	POS_tdstCompletePosition stPreviousReferenceMatrix, stInvPreviousReferenceMatrix, stPrevPreviousReferenceMatrix, stInvMatrix, stRefMatrix;
	MTH3D_tdstVector *p_stCurrentTranslation, *p_stAbsolutePreviousTranslation;
	MTH3D_tdstVector stSpeed;
	MTH3D_tdstVector *p_stSpeedAnim;
	MTH3D_tdstVector stStablePreviousPosition;
	DNM_tdstReport* p_stReport=NULL;
	ACP_tdxBool bNeedToCollide;
	ACP_tdxBool bPlatform=FALSE;
	ACP_tdxBool bPlatformChange=FALSE;
	ACP_tdxBool bImposeRotation;
	MTH3D_tdstVector stI, stJ;
	long lNbFrame, lFrame;
	MTH_tdxReal xDelta;
	MTH_tdstMove stMove;
	MTH3D_tdstVector stVector;
	MTH3D_tdstVector stMatrixTranslation;
	DNM_tdstMecObstacle* p_stObstacle;
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		MTH_M_MoveSetNull(&stMove);
	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
	{
		p_stReport = DNM_M_p_stDynamicsGetReport (p_stDynamic);
		if ( DNM_M_ulReportGetSurfaceState (p_stReport) & C_WOT_ulForceMobile )
			DNM_M_ulReportSetSurfaceState (p_stReport,C_WOT_ulMobile);
		else
			DNM_M_ulReportSetSurfaceState (p_stReport,C_WOT_ulNoObstacle);
	}
	DNM_M_vDynamicsSetExec ( p_stDynamic, TRUE );
	DNM_M_vDynamicsSetActorMove (p_stDynamic,FALSE);
	DNM_M_vDynamicsSetOnSlideGround (p_stDynamic,FALSE);
	if ( !fn_bGetCharacterForceCollisionWhenNotMoving(hSupObj) && MEC_fn_bNoMove(p_stDynamic) && !DNM_M_bDynamicsIsInit(p_stDynamic) && !DNM_M_bDynamicsIsChangeScale(p_stDynamic) )
	{
		return p_stDynamic;
	}
	lNbFrame = MEC_C_lNbFrame;
	xDelta = xDT * (1.0f / lNbFrame);
	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix (p_stDynamic);
	hPreviousMatrix = DNM_M_p_stDynamicsGetPreviousMatrix (p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
	{
		hPrevPreviousMatrix = DNM_M_p_stDynamicsGetPrevPreviousMatrix (p_stDynamic);
		hAbsolutePreviousMatrix = DNM_M_p_stDynamicsGetAbsolutePreviousMatrix (p_stDynamic);
	}
	hPreviousReferenceMatrix = &stPreviousReferenceMatrix;
	MAT_fn_vSetIdentity (hPreviousReferenceMatrix);
	hPrevPreviousReferenceMatrix = &stPrevPreviousReferenceMatrix;
	MAT_fn_vSetIdentity (hPrevPreviousReferenceMatrix);
	hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix (hSupObj);
	hRefMatrix = &stRefMatrix;
	MAT_fn_vSetIdentity (hRefMatrix);
	hInvRefMatrix = (POS_tdxHandleToPosition)&stInvMatrix;
	DNM_M_vDynamicsSetComputeInvertMatrix (p_stDynamic,TRUE);
	DNM_M_ulReportSetSurfaceState ( &g_stReport, 0 );
	g_lCallCounter = 0;
	g_bHighSpeed = FALSE;
	if (lZWaterValidity<10)
		lZWaterValidity++;
  	if ( DNM_M_bDynamicsIsInit(p_stDynamic))
	{
		POS_fn_vCopyMatrix ( hCurrentMatrix, hGlobalMatrix );
		POS_fn_vCopyMatrix ( hPreviousMatrix, hGlobalMatrix );
		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
		{
			POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hGlobalMatrix );
			POS_fn_vCopyMatrix ( hAbsolutePreviousMatrix, hGlobalMatrix );
		}
		if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
			MEC_fn_vRegisterCollisionTranslation ( p_stDynamic, hCurrentMatrix );
		if (!DNM_M_bDynamicsIsChangeScale(p_stDynamic))
		{
			MAT_fn_vGetScale (hGlobalMatrix, &stI);
			DNM_M_vDynamicsSetScale (p_stDynamic, MTH3D_M_xGetXofVector(&stI), MTH3D_M_xGetYofVector(&stI), MTH3D_M_xGetZofVector(&stI) );
		}
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed ( p_stDynamic ) );
		DNM_M_vDynamicsSetInit (p_stDynamic,FALSE);
	}
	if ( DNM_M_bDynamicsIsMechanicChange (p_stDynamic) && DNM_M_bDynamicsIsComplexSize(p_stDynamic))
		MEC_fn_vCancelTilt (p_stDynamic);
	POS_fn_vCopyMatrix ( hRefMatrix ,  hPreviousMatrix );
	if (DNM_M_bDynamicsIsImposeRotation(p_stDynamic))
		MAT_fn_vSetRotationMatrix ( hRefMatrix, DNM_M_p_stDynamicsGetImposeRotationMatrix(p_stDynamic) );
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		if ( DNM_M_cDynamicsGetCollideCounter(p_stDynamic) <= 0 )
			DNM_M_vDynamicsSetCollideCounter ( p_stDynamic, fn_ucCollSetGetCollComputeFrequencySO(hSupObj) );
	}
	if (DNM_M_bDynamicsIsShoot (p_stDynamic))
	{
		bImposeRotation = (ACP_tdxBool)DNM_M_bDynamicsIsImposeRotation(p_stDynamic);
		MTH3D_M_vMulScalarVector ( &stVector, xDT, DNM_M_pDynamicsGetPreviousSpeed ( p_stDynamic ) );
		MEC_fn_vSetInitialFrameTranslation ( p_stDynamic, &stVector );
		POS_fn_vCopyMatrix ( hPreviousReferenceMatrix, hPreviousMatrix );
		if (DNM_M_bDynamicsIsImposeSpeed(p_stDynamic))
		{
			MEC_fn_vImposeSpeed (p_stDynamic,xDT,hRefMatrix,hInvRefMatrix);
			DNM_M_vDynamicsSetImposeSpeedX ( p_stDynamic, FALSE );
			DNM_M_vDynamicsSetImposeSpeedY ( p_stDynamic, FALSE );
			DNM_M_vDynamicsSetImposeSpeedZ ( p_stDynamic, FALSE );
		}
		if ( bImposeRotation )
		{
			MEC_fn_vImposeRotation (p_stDynamic);
			DNM_M_vDynamicsSetImposeRotation ( p_stDynamic, FALSE );
		}
		if (DNM_M_bDynamicsIsCollide(p_stDynamic))
		{
			if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
			{
				DNM_M_vDynamicsDecCollideCounter (p_stDynamic);
				if ( DNM_M_cDynamicsGetCollideCounter (p_stDynamic)==0  )
				{
					MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
					if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj)>1)
						MEC_fn_vRegisterCollisionTranslation (p_stDynamic,hCurrentMatrix);
				}
			}
			else MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
		}
		MEC_fn_vComputeSpeed ( p_stDynamic, xDT );
		MEC_fn_vCorrectMatrix ( p_stDynamic, hCurrentMatrix );
		if(!MAT_fn_bAreEquivalent (hGlobalMatrix,hCurrentMatrix))
		{
			POS_fn_vCopyMatrix ( hGlobalMatrix, hCurrentMatrix );
			HIE_fn_vComputeNewRelativeMatrix (hSupObj);
		}
		if ( fn_bStandardGameIsAPlatform(hSupObj) )
		{
			if(!MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
			{
				HIE_fn_vRefreshHierarchy (hSupObj);
				if (bImposeRotation)
				{
					hInvPreviousReferenceMatrix = (POS_tdxHandleToPosition)&stInvPreviousReferenceMatrix;
					MAT_fn_vInvert (hInvPreviousReferenceMatrix,hPreviousReferenceMatrix);
				}
				else
				{
					MEC_fn_vInvertMatrix (p_stDynamic,hInvRefMatrix,hRefMatrix);
					hInvPreviousReferenceMatrix = hInvRefMatrix;
				}
				MEC_fn_vUpdatePlatform (p_stDynamic,hSupObj, hPreviousReferenceMatrix, hInvPreviousReferenceMatrix);
			}
		}
		else if ( (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_COMPUTE_CHANNEL) && !MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
		{
			HIE_fn_vRefreshHierarchy (hSupObj);
		}
		MEC_fn_vInitMatrix (p_stDynamic);
		MEC_fn_vFillCollisionReport (p_stDynamic);
		return p_stDynamic;
	}
	MTH3D_M_vCopyVector ( &stStablePreviousPosition, POS_fn_p_stGetTranslationVector(hPreviousMatrix) );
	POS_fn_vCopyMatrix ( hPreviousReferenceMatrix, hPreviousMatrix );
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) POS_fn_vCopyMatrix ( hPrevPreviousReferenceMatrix, hPrevPreviousMatrix );
	DNM_M_bDynamicsSetPlatformCrash (p_stDynamic,FALSE);
	DNM_M_bDynamicsSetCanFall (p_stDynamic,FALSE);
	if ( DNM_M_bDynamicsIsScale(p_stDynamic) && MEC_fn_bIsScale(p_stDynamic)  )
		MEC_fn_vAdjustScaleData (p_stDynamic,hRefMatrix,hInvRefMatrix);
	MTH3D_M_vMulScalarVector ( DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic), M_xGetFrameLength(g_stEngineStructure.stEngineTimer), DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic) );
	MAT_fn_vRotateVector ( DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic), hCurrentMatrix, DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic) );
	MTH3D_M_vDivScalarVector (DNM_M_pDynamicsGetAddTranslation(p_stDynamic),DNM_M_pDynamicsGetAddTranslation(p_stDynamic), MTH_M_xLongToReal(lNbFrame));
	MEC_fn_vTranslateMatrixOn (p_stDynamic,&stMatrixTranslation);
	for (lFrame=0; lFrame<lNbFrame; lFrame++)
	{
		if (DNM_M_bDynamicsIsAnimation(p_stDynamic))
		{
			p_stSpeedAnim = DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic);
			MTH3D_M_vMulScalarVector ( p_stSpeedAnim, MTH_M_xDiv(xDelta,M_xGetFrameLength(g_stEngineStructure.stEngineTimer)), p_stSpeedAnim );
			MEC_fn_vSetInitialFrameTranslation (p_stDynamic,p_stSpeedAnim);
		}
		if (DNM_M_bDynamicsIsProposeSpeed(p_stDynamic))
			MEC_fn_vProposeSpeed (p_stDynamic, xDelta, hRefMatrix, hInvRefMatrix);
		if ( DNM_M_bDynamicsIsStream(p_stDynamic) )
		{
			if ( DNM_M_xDynamicsGetStreamPriority(p_stDynamic) == MTH_C_ZERO )
				MEC_fn_vAddStream (p_stDynamic, xDelta, TRUE);
		}
		MEC_fn_vInertia (p_stDynamic, xDelta, hRefMatrix, hInvRefMatrix);
		if (!g_iNewMecaTribe)
		{
			if ( DNM_M_bDynamicsIsGravity(p_stDynamic) )
				MEC_fn_vGravitySpeed (p_stDynamic,xDelta);
		}
		else if ( DNM_M_bDynamicsIsGravity(p_stDynamic) )
			FUN_005288E0 (p_stDynamic,xDelta);
		if (DNM_M_bDynamicsIsImposeSpeed(p_stDynamic))
		{
			MEC_fn_vImposeSpeed (p_stDynamic,xDelta,hRefMatrix,hInvRefMatrix);
			if (g_iNewMecaTribe && lFrame)
				FUN_005288E0 (p_stDynamic,xDelta);
		}
		if (g_iNewMecaTribe)
		{
			MEC_fn_vComputeSpeed (p_stDynamic,xDelta);
			if ( DNM_M_bDynamicsIsGravity(p_stDynamic) )
				MEC_fn_vGravitySpeed (p_stDynamic,xDelta);
		}
		if(DNM_M_bDynamicsIsAddSpeed(p_stDynamic))
			MEC_fn_vAddSpeed (p_stDynamic,xDelta,hRefMatrix,hInvRefMatrix);
		if ( DNM_M_bDynamicsIsImposeRotation(p_stDynamic) )
		{
			MEC_fn_vImposeRotation (p_stDynamic);
			MEC_fn_vAdditionnalTranslation (p_stDynamic);
		}
		else if (DNM_M_bDynamicsIsImposeTranslation(p_stDynamic))
			MEC_fn_vAdditionnalTranslation (p_stDynamic);
		if (DNM_M_bDynamicsIsStream(p_stDynamic))
		{
			if ( DNM_M_xDynamicsGetStreamPriority(p_stDynamic) == MTH_C_ONE )
				MEC_fn_vAddStream (p_stDynamic,xDelta,FALSE);
		}
		if (DNM_M_bDynamicsIsSpeedLimit(p_stDynamic))
			MEC_fn_vSpeedLimit ( p_stDynamic, xDelta, hRefMatrix, hInvRefMatrix );
		MEC_fn_vComputeSpeed (p_stDynamic,xDelta);
		if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
			MEC_fn_vComputeInertiaTranslation ( p_stDynamic, xDelta );
		if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
			POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hPreviousMatrix );
		POS_fn_vCopyMatrix ( hPreviousMatrix, hCurrentMatrix );
		if ( MTH3D_M_bIsNullVector (DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)) )
			lFrame = lNbFrame;
	}
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic))
		POS_fn_vCopyMatrix ( hPrevPreviousMatrix, hPrevPreviousReferenceMatrix );
	POS_fn_vCopyMatrix ( hPreviousMatrix, hPreviousReferenceMatrix );
	MEC_fn_vTranslateMatrixOff (p_stDynamic,&stMatrixTranslation);
	MEC_fn_vAdjustSpeed (p_stDynamic, xDT);
	if (DNM_M_bDynamicsIsTilt(p_stDynamic))
		MEC_fn_vAddTiltSpeed (p_stDynamic,xDT);
	bNeedToCollide = (ACP_tdxBool)MEC_fn_bDynamicsNeedCollide(p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) bPlatform = MEC_fn_bIsPlatform(p_stDynamic);
	DNM_M_vDynamicsSetNoGravity (p_stDynamic,FALSE);
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		DNM_M_vDynamicsDecCollideCounter (p_stDynamic);
		if (DNM_M_cDynamicsGetCollideCounter (p_stDynamic)==0)
		{
			if ( bNeedToCollide || bPlatform || fn_bGetCharacterForceCollisionWhenNotMoving(hSupObj) )
			{
				if (DNM_M_bDynamicsIsGi (p_stDynamic))
					MEC_fn_vGiObstacleManagement ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsClimb (p_stDynamic))
				{
					MEC_fn_vClimbObstacleManagement ( p_stDynamic, hSupObj, xDT );
					if (MTH_M_bLess ( MEC_fn_xNormVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), MEC_g_xClimbSpeedLimit))
					{
						POS_fn_vSetTranslationVector ( hCurrentMatrix, POS_fn_p_stGetTranslationVector(hPreviousMatrix) );
						MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
					}
				}
				else if (DNM_M_bDynamicsIsOnGround (p_stDynamic))
					MEC_fn_vWalkManager ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsSpider (p_stDynamic))
					MEC_fn_vSpiderObstacleManagement ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsSwim (p_stDynamic))
					MEC_fn_vSwimObstacleManagement ( p_stDynamic, hSupObj, xDT );
				else if (DNM_M_bDynamicsIsCollide(p_stDynamic))
					MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
			}
			if (fn_ucCollSetGetCollComputeFrequencySO(hSupObj)>1)
				MEC_fn_vRegisterCollisionTranslation (p_stDynamic,hCurrentMatrix);
		}
		else
		{
			if (DNM_M_bDynamicsIsOnGround (p_stDynamic))
				MEC_fn_vGroundGuess (p_stDynamic,xDT);
			if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
				DNM_M_ulReportSetSurfaceState ( p_stReport, DNM_M_ulReportGetPrevSurfaceState (p_stReport) );
		}
	}
	else
	{
		if ( bNeedToCollide || fn_bGetCharacterForceCollisionWhenNotMoving(hSupObj) )
		{
			if (DNM_M_bDynamicsIsGi (p_stDynamic))
				MEC_fn_vGiObstacleManagement ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsClimb (p_stDynamic))
			{
				MEC_fn_vClimbObstacleManagement ( p_stDynamic, hSupObj, xDT );
				if (MTH_M_bLess ( MEC_fn_xNormVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), MEC_g_xClimbSpeedLimit ))
				{
					POS_fn_vSetTranslationVector ( hCurrentMatrix, POS_fn_p_stGetTranslationVector(hPreviousMatrix) );
					MTH3D_M_vNullVector ( DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic) );
				}
			}
			else if (DNM_M_bDynamicsIsOnGround (p_stDynamic))
				MEC_fn_vWalkManager ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsSpider (p_stDynamic))
				MEC_fn_vSpiderObstacleManagement ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsSwim (p_stDynamic))
				MEC_fn_vSwimObstacleManagement ( p_stDynamic, hSupObj, xDT );
			else if (DNM_M_bDynamicsIsCollide(p_stDynamic))
				MEC_fn_vBaseManager ( p_stDynamic, hSupObj, xDT );
		}
	}
	MEC_fn_vPositionLimit ( p_stDynamic, &stStablePreviousPosition );
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) bPlatformChange = MEC_fn_vBasePlatformManagement ( p_stDynamic, hSupObj );
	MEC_fn_vCorrectMatrix ( p_stDynamic, hCurrentMatrix );
	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector (hCurrentMatrix);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
	{
		p_stAbsolutePreviousTranslation = POS_fn_p_stGetTranslationVector (hAbsolutePreviousMatrix);
		MTH3D_M_vSubVector (&stSpeed,p_stCurrentTranslation,p_stAbsolutePreviousTranslation);
		MTH3D_M_vDivScalarVector (&stSpeed, &stSpeed, xDT);
		MAT_fn_vGetRotationVectorBaseJ ( hAbsolutePreviousMatrix, &stJ );
		MTH_M_MoveSetAngularPosition ( &stMove, MTH_C_ONE, &stJ );
		MTH_M_MoveSetLinear ( &stMove, &stSpeed );
		DNM_M_ReportSetAbsoluteCurrSpeed ( DNM_M_p_stDynamicsGetReport (p_stDynamic), &stMove );
	}
	if(!MAT_fn_bAreEquivalent (hGlobalMatrix,hCurrentMatrix) || bPlatformChange)
	{
		POS_fn_vCopyMatrix ( hGlobalMatrix, hCurrentMatrix );
		HIE_fn_vComputeNewRelativeMatrix (hSupObj);
		DNM_M_vDynamicsSetActorMove (p_stDynamic,TRUE);
	}
	if ( fn_bStandardGameIsAPlatform(hSupObj) )
	{
		if(!MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
		{
			HIE_fn_vRefreshHierarchy (hSupObj);
			if (DNM_M_bDynamicsIsImposeRotation(p_stDynamic))
			{
				hInvPreviousReferenceMatrix = (POS_tdxHandleToPosition)&stInvPreviousReferenceMatrix;
				MAT_fn_vInvert (hInvPreviousReferenceMatrix,hPreviousReferenceMatrix);
			}
			else
			{
				MEC_fn_vInvertMatrix (p_stDynamic,hInvRefMatrix,hRefMatrix);
				hInvPreviousReferenceMatrix = hInvRefMatrix;
			}
			MEC_fn_vUpdatePlatform (p_stDynamic,hSupObj, hPreviousReferenceMatrix, hInvPreviousReferenceMatrix);
		}
	}
	else if ( (fn_ulStandardGameGetCustomBitsSO(hSupObj) & C_ulDNM_COMPUTE_CHANNEL) && !MAT_fn_bAreEquivalent (hPreviousMatrix,hCurrentMatrix))
	{
		HIE_fn_vRefreshHierarchy (hSupObj);
	}
	MEC_fn_vInitMatrix (p_stDynamic);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic) && DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
	{
		MTH3D_M_vCopyVector ( &stVector, p_stCurrentTranslation );
		MTH_M_MoveSetAngularToNull ( &stMove );
		MTH_M_MoveSetLinear ( &stMove, &stVector );
		DNM_M_ReportSetAbsoluteCurrPosition (DNM_M_p_stDynamicsGetReport (p_stDynamic),&stMove);
	}
	MEC_fn_vFillCollisionReport (p_stDynamic);
	if (DNM_M_bDynamicsIsCollisionReport(p_stDynamic))
		DNM_M_ulReportSetPrevSurfaceState ( p_stReport, DNM_M_ulReportGetSurfaceState (p_stReport) );
	DNM_M_vDynamicsSetNbFrame ( p_stDynamic, (unsigned char)lNbFrame );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetImposeSpeed (p_stDynamic) );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetProposeSpeed (p_stDynamic) );
	MTH3D_M_vNullVector ( DNM_M_p_stDynamicsGetSpeedAnim(p_stDynamic) );
	MTH3D_M_vNullVector ( DNM_M_pDynamicsGetAddTranslation(p_stDynamic) );
	DNM_M_bDynamicsSetAbsoluteImposeSpeed ( p_stDynamic, FALSE );
	DNM_M_bDynamicsSetAbsoluteProposeSpeed ( p_stDynamic, FALSE );
	DNM_M_bDynamicsSetAbsoluteAddSpeed ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeSpeedX ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeSpeedY ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeSpeedZ ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetProposeSpeedX ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetProposeSpeedY ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetProposeSpeedZ ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetAddSpeedX ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetAddSpeedY ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetAddSpeedZ ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeRotation ( p_stDynamic, FALSE );
	DNM_M_vDynamicsSetImposeTranslation ( p_stDynamic, FALSE );
	DNM_M_bDynamicsSetMechanicChange( p_stDynamic,FALSE);
	DNM_M_vDynamicsSetChangeScale( p_stDynamic, FALSE );
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		p_stObstacle = DNM_M_p_stReportGetObstacle (&g_stReport);
		if ( p_stObstacle && ((DNM_M_ulReportGetSurfaceState(&g_stReport))!=C_WOT_ulNoObstacle) )
			DNM_M_vDynamicsSetPreviousSlide(p_stDynamic,MEC_fn_xGetSlide (p_stDynamic,p_stObstacle));
		else
			DNM_M_vDynamicsSetPreviousSlide(p_stDynamic,MTH_C_ZERO);
	}
	p_stObstacle = DNM_M_p_stReportGetGround(&g_stReport);
	if
	(
		p_stObstacle
	&&	((DNM_M_ulReportGetSurfaceState(&g_stReport)&C_WOT_ulGround)==C_WOT_ulGround)
	&&	MTH_M_bDifferent(MEC_fn_xGetSlide (p_stDynamic,p_stObstacle),MTH_C_ZERO)
	)
		DNM_M_vDynamicsSetSlidingGround(p_stDynamic,TRUE);
	else
		DNM_M_vDynamicsSetSlidingGround(p_stDynamic,FALSE);
	if (DNM_M_bDynamicsIsAdvancedSize(p_stDynamic))
	{
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetAddSpeed (p_stDynamic) );
		MTH3D_M_vNullVector ( DNM_M_pDynamicsGetStreamSpeed (p_stDynamic) );
	}
	return p_stDynamic;
}

/* 0x005298B0 */
void MEC_vImposeRotationMatrix(DNM_tdstDynamics *p_stDynamic, POS_tdxHandleToPosition hRotationMatrix)
{
	POS_tdxHandleToPosition hCurrentMatrix;
	MTH3D_tdstVector *p_stCurrentTranslation, *p_stMatrixTranslation;
	MTH3D_tdstVector stMove;

	if (DNM_M_bDynamicsIsInit(p_stDynamic)) return;

	hCurrentMatrix = DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic);
	DNM_M_vDynamicsSetImposeRotation(p_stDynamic, TRUE);
	MAT_fn_vGetRotationMatrix(hRotationMatrix, DNM_M_p_stDynamicsGetImposeRotationMatrix(p_stDynamic));
	p_stCurrentTranslation = POS_fn_p_stGetTranslationVector(hCurrentMatrix);
	p_stMatrixTranslation = POS_fn_p_stGetTranslationVector(hRotationMatrix);
	MTH3D_M_vSubVector(&stMove, p_stMatrixTranslation, p_stCurrentTranslation);
	DNM_M_vDynamicsSetAddTranslation(p_stDynamic, &stMove);
	if (DNM_M_bDynamicsIsComplexSize(p_stDynamic)) MEC_fn_vCancelTilt(p_stDynamic);
}
