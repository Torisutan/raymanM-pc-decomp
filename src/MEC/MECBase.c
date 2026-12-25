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

#include "GAM/Actions/CollSet.h"

extern void MAT_fn_vInitTransformationAndType(MAT_tdstTransformation* _hTransform, MAT_tdeTranformationType _eType, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK, MTH3D_tdstVector* _p_stTranslation);
extern void MAT_fn_vCompose(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hA, MAT_tdstTransformation* _hB);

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

void FUN_005288E0(DNM_tdstDynamics *p_stDynamic, MTH_tdxReal xDT)
{
    if (!DNM_M_bDynamicsIsNoGravity(p_stDynamic))
        POS_fn_vSetZTranslationInlined(DNM_M_p_stDynamicsGetCurrentMatrix(p_stDynamic),
            MTH_M_xAdd(MTH_M_xMul(MTH3D_M_xGetZofVector(DNM_M_pDynamicsGetPreviousSpeed(p_stDynamic)), xDT), POS_fn_p_stGetTranslationVector(DNM_M_p_stDynamicsGetPreviousMatrix(p_stDynamic))->xZ));
}
