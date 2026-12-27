#include "CPA_std.h"
#include "COL/CsSphElt.h"
#include "COL/CsEltEdg.h"
#include "COL/OctreeGO.h"
#include "COL/CollObj.h"
#include "COL/Inters.h"
#include "COL/Box.h"
#include "POS.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations = 0;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations = NULL;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

#define COL_M_vSetBitOfLong(lValue, lBitNumber) ((lValue) |= (1 << (lBitNumber)))
#define COL_C_lUsesAllElements 0xFFFFFFFF
#define COL_M_bIsSetBitOfLong(lValue, lBitNumber) ((lValue) & (1 << (lBitNumber)))
ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision, ACP_tdxBool _bPartialResult);
#define C_xTwoEpsilon         (MTH_M_xConstFloatToReal (0.002f))
#define C_xOneMinusTwoEpsilon (MTH_M_xConstFloatToReal (0.998f))
MTH_tdxReal COL_g_xEdgeCoeffForNewComputations;
MTH3D_tdstVector *COL_g_p_stEdgeNormalForNewComputations;
void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV );
void COL_fn_vCollideStaticSphereWithStaticAlignedBox( COL_tdstGVForCollision *p_stGV );
#ifndef COL_C_ulDynamicSphWithStaticAlB
#define COL_C_ulDynamicSphWithStaticAlB 0x00100000
#endif

void __cdecl COL_fn_vEnlargeSphereIfNecessary(COL_tdstGVForCollision *p_stGV)
{
    MTH_tdxReal      xSqrDistance;
    MTH_tdxReal      xDistance;
    MTH_tdxReal      xNewRadius;
    MTH_tdxReal      xCoef;
    MTH3D_tdstVector stDeplacement;

    p_stGV->xSwapRadius = p_stGV->xDynamicRadius;
    MTH3D_M_vCopyVector(&p_stGV->stSwapDinST0Point, &p_stGV->stDinST0Point);

    xSqrDistance = MTH3D_M_xSqrVector(&p_stGV->stDinST01Vector);

    if (MTH_M_bLess(xSqrDistance, (MTH_tdxReal)0.001f))
    {
        p_stGV->bUseEnlargeSphere = FALSE;
        return;
    }

    xDistance  = MTH_M_xSqrt(xSqrDistance);

    xNewRadius = MTH_M_xDiv(MTH_M_xAdd(xDistance, MTH_M_xMul(p_stGV->xDynamicRadius, MTH_C_2)), MTH_C_2);

    xCoef      = MTH_M_xDiv(MTH_M_xSub(xNewRadius, p_stGV->xDynamicRadius), xDistance);

    MTH3D_M_vMulScalarVector(&stDeplacement, xCoef, &p_stGV->stDinST01Vector);
    MTH3D_M_vAddVector(&p_stGV->stDinST0Point, &p_stGV->stDinST0Point, &stDeplacement);

    p_stGV->xDynamicRadius = xNewRadius;

    p_stGV->bUseEnlargeSphere = TRUE;
}

void __cdecl COL_fn_vUseInitialSphere(COL_tdstGVForCollision *p_stGV)
{
    MTH_tdxReal      xTmpRadius;
    MTH3D_tdstVector stTmpVector;

    if (p_stGV->bUseEnlargeSphere)
    {
        xTmpRadius          = p_stGV->xDynamicRadius;
        p_stGV->xDynamicRadius = p_stGV->xSwapRadius;
        p_stGV->xSwapRadius = xTmpRadius;

        MTH3D_M_vCopyVector(&stTmpVector, &p_stGV->stDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stDinST0Point, &p_stGV->stSwapDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stSwapDinST0Point, &stTmpVector);

        p_stGV->bUseEnlargeSphere = FALSE;
    }
}

void __cdecl COL_fn_vUseEnlargeSphere(COL_tdstGVForCollision *p_stGV)
{
    MTH_tdxReal      xTmpRadius;
    MTH3D_tdstVector stTmpVector;

    if (!p_stGV->bUseEnlargeSphere)
    {
        xTmpRadius          = p_stGV->xDynamicRadius;
        p_stGV->xDynamicRadius = p_stGV->xSwapRadius;
        p_stGV->xSwapRadius = xTmpRadius;

        MTH3D_M_vCopyVector(&stTmpVector, &p_stGV->stDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stDinST0Point, &p_stGV->stSwapDinST0Point);
        MTH3D_M_vCopyVector(&p_stGV->stSwapDinST0Point, &stTmpVector);

        p_stGV->bUseEnlargeSphere = TRUE;
    }
}

void __cdecl
COL_fn_vCollideStaticSphereWithStaticEdge(COL_tdstGVForCollision *p_stGV,
                                          MTH3D_tdstVector       *p_stNormal)
{
    COL_fn_vUseEnlargeSphere(p_stGV);

    if (MTH3D_M_bIsNullVector(&p_stGV->stEdgeVector))
        return;

    if (INT_fn_bDetectIntersectSegmentWithSphere(p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                 &p_stGV->stDinST0Point, p_stGV->xDynamicRadius))
    {
        MTH3D_tdstVector stMovementVector;

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

        COL_fn_vUseInitialSphere(p_stGV);

        if (INT_fn_bDetectIntersectSegmentWithSphere(p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                     &p_stGV->stDinST1Point, p_stGV->xDynamicRadius))
        {

            MTH3D_tdstVector stVertex1ToCenter;
            MTH3D_tdstVector stNormalizedDistance;
            MTH_tdxReal      xDotProduct;
            MTH3D_tdstVector stTempHit;
            MTH3D_tdstVector stTempNormal;
            MTH3D_tdstVector stTempDistance;
            MTH3D_tdstVector stEndPosition;
            ACP_tdxIndex     xEdgeEntity;

            MTH3D_M_vSubVector(&stVertex1ToCenter, &p_stGV->stDinST0Point, p_stGV->p_stVertex1);
            xDotProduct = MTH3D_M_xDotProductVector(&stVertex1ToCenter, &p_stGV->stEdgeVector);
            xDotProduct = MTH_M_xDiv(xDotProduct, MTH3D_M_xSqrVector(&p_stGV->stEdgeVector));

            if (MTH_M_bLess(xDotProduct, C_xTwoEpsilon))
                xDotProduct = C_xTwoEpsilon;
            else if (MTH_M_bGreater(xDotProduct, C_xOneMinusTwoEpsilon))
                xDotProduct = C_xOneMinusTwoEpsilon;

            MTH3D_M_vMulAddVector(&stTempHit, xDotProduct, &p_stGV->stEdgeVector, p_stGV->p_stVertex1);

            MTH3D_M_vSubVector(&stTempDistance, &p_stGV->stDinST0Point, &stTempHit);
            MTH3D_M_vNormalizeVector(&stNormalizedDistance, &stTempDistance);
            if (MTH_M_bLess(MTH3D_M_xDotProductVector(&stNormalizedDistance, p_stNormal), COL_g_xEdgeCoeffForNewComputations))
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);
            else
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stNormalizedDistance);
            POS_fn_vMulMatrixVector(&stTempDistance, p_stGV->p_stStaticGeomObjMatrix, &stTempDistance);

            xDotProduct = MTH_M_xSub(MTH_M_xMul(p_stGV->xDynamicRadius, p_stGV->xStaticScale),
                                     MTH3D_M_xDotProductVector(&stTempDistance, &stTempNormal));
            MTH3D_M_vMulScalarVector(&stTempDistance, xDotProduct, &stTempNormal);

            if (MTH_M_bGreaterEqual(MTH3D_M_xGetZofVector(p_stGV->p_stVertex2),
                                    MTH3D_M_xGetZofVector(&stTempHit)))
                xEdgeEntity = COL_C_xHighEdgeEntity;
            else
                xEdgeEntity = COL_C_xLowEdgeEntity;

            POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stTempHit);
            POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
            POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(MTH_C_MinusONE, &stTempDistance, &stTempHit, &stTempNormal,
                                              p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                              COL_C_xSphereEntity, xEdgeEntity,
                                              p_stGV->p_vParameter1, p_stGV->sParameter2,
                                              &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
        }
        else
        {

            MTH_tdxReal      xT;
            MTH3D_tdstVector stTempVector;
            MTH3D_tdstVector stHit;
            MTH3D_tdstVector stNormal;
            MTH3D_tdstVector stTempHit;
            MTH3D_tdstVector stTempDistance;
            MTH3D_tdstVector stTempNormal;
            MTH3D_tdstVector stEndPosition;
            ACP_tdxIndex     xEdgeEntity;

            if (INT_fn_bIntersectSegmentWithCylinder(&p_stGV->stDinST1Point, &stMovementVector,
                                                     p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                     p_stGV->xDynamicRadius, &xT, &stHit, &stNormal))
            {

                if (MTH_M_bGreaterEqual(MTH3D_M_xGetZofVector(p_stGV->p_stVertex2),
                                        MTH3D_M_xGetZofVector(&stNormal)))
                    xEdgeEntity = COL_C_xHighEdgeEntity;
                else
                    xEdgeEntity = COL_C_xLowEdgeEntity;

                POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stNormal);

                MTH3D_M_vSubVector(&stTempVector, &stHit, &stNormal);
                MTH3D_M_vDivScalarVector(&stTempVector, &stTempVector, p_stGV->xDynamicRadius);

                if (MTH_M_bLess(MTH3D_M_xDotProductVector(&stTempVector, p_stNormal), COL_g_xEdgeCoeffForNewComputations))
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);
            else
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stTempVector);

                MTH3D_M_vNullVector(&stTempDistance);

                POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
                POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

                COL_fn_vAddInStaticCollisionTable(xT, &stTempDistance, &stTempHit, &stTempNormal,
                                                  p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                  COL_C_xSphereEntity, xEdgeEntity,
                                                  p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                  &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
            }
            else
            {

                if (INT_fn_bDetectIntersectSegmentWithSphere(p_stGV->p_stVertex1, &p_stGV->stEdgeVector,
                                                             &p_stGV->stDinST0Point, p_stGV->xDynamicRadius))
                {
                    MTH3D_tdstVector stVertex1ToCenter;
                    MTH_tdxReal      xDotProduct;

                    MTH3D_M_vSubVector(&stVertex1ToCenter, &p_stGV->stDinST0Point, p_stGV->p_stVertex1);
                    xDotProduct = MTH3D_M_xDotProductVector(&stVertex1ToCenter, &p_stGV->stEdgeVector);
                    xDotProduct = MTH_M_xDiv(xDotProduct, MTH3D_M_xSqrVector(&p_stGV->stEdgeVector));
                    MTH3D_M_vMulAddVector(&stTempHit, xDotProduct, &p_stGV->stEdgeVector, p_stGV->p_stVertex1);

                    MTH3D_M_vSubVector(&stTempDistance, &p_stGV->stDinST0Point, &stTempHit);
                    POS_fn_vMulMatrixVector(&stTempDistance, p_stGV->p_stStaticGeomObjMatrix, &stTempDistance);
                    MTH3D_M_vNormalizeVector(&stTempNormal, &stTempDistance);

                    MTH3D_M_vNegVector(&stTempDistance, &stTempDistance);

                    POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stTempHit);

                    if (MTH_M_bLess(MTH3D_M_xDotProductVector(&stTempNormal, p_stNormal), COL_g_xEdgeCoeffForNewComputations))
                    {
                        MTH3D_M_vMulAddVector(&stTempDistance, p_stGV->xDynamicRadius, COL_g_p_stEdgeNormalForNewComputations, &stTempDistance);
                        POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, COL_g_p_stEdgeNormalForNewComputations);
                    }
                    else
                    {
                        MTH3D_M_vMulAddVector(&stTempDistance, p_stGV->xDynamicRadius, &stTempNormal, &stTempDistance);
                        POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stTempNormal);
                    }
                    POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
                    POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

                    COL_fn_vAddInStaticCollisionTable(MTH_M_xConstFloatToReal(1.5f), &stTempDistance, &stTempHit, &stTempNormal,
                                                      p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                      COL_C_xSphereEntity, COL_C_xLowEdgeEntity,
                                                      p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                      &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
                }
            }
        }
    }
}

ACP_tdxBool __cdecl
COL_fn_bCollideStaticSphereWithStaticIndexedTriangle(COL_tdstGVForCollision *p_stGV,
                                                     ACP_tdxBool bFaceMapInsteadOfIndexedTriangle)
{
    MTH3D_tdstVector *p_stVertex1;
    MTH3D_tdstVector *p_stVertex2;
    MTH3D_tdstVector *p_stVertex3;
    MTH3D_tdstVector *p_stNormal;
    MTH_tdxReal       xDPlan;
    MTH3D_tdstVector  stTempNormal;
    MTH3D_tdstVector  stSegmentStartPoint;
    MTH3D_tdstVector  stSegmentVector;

    p_stVertex1 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[0];
    p_stVertex2 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[1];
    p_stVertex3 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[2];
    p_stNormal = &p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesNormals[p_stGV->xStaticIndexedTriangleIndex];

    xDPlan = MTH_M_xNeg(MTH3D_M_xDotProductVector(p_stNormal, p_stVertex1));

    COL_fn_vUseEnlargeSphere(p_stGV);

    MTH3D_M_vMulScalarVector(&stTempNormal, p_stGV->xDynamicRadius, p_stNormal);
    MTH3D_M_vAddVector(&stSegmentStartPoint, &p_stGV->stDinST0Point, &stTempNormal);
    MTH3D_M_vMulScalarVector(&stSegmentVector, MTH_C_Minus2, &stTempNormal);

    if (INT_fn_bDetectIntersectSegmentWithTriangle(&stSegmentStartPoint, &stSegmentVector,
                                                   p_stVertex1, p_stVertex2, p_stVertex3, p_stNormal, xDPlan))
    {
        MTH3D_tdstVector stMovementVector;

        COL_fn_vUseInitialSphere(p_stGV);
        MTH3D_M_vMulScalarVector(&stTempNormal, p_stGV->xDynamicRadius, p_stNormal);
        MTH3D_M_vMulScalarVector(&stSegmentVector, MTH_C_Minus2, &stTempNormal);

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);
        MTH3D_M_vAddVector(&stSegmentStartPoint, &p_stGV->stDinST1Point, &stTempNormal);

        if (INT_fn_bDetectIntersectSegmentWithTriangle(&stSegmentStartPoint, &stSegmentVector,
                                                       p_stVertex1, p_stVertex2, p_stVertex3, p_stNormal, xDPlan))
        {

            MTH3D_tdstVector stT0AVector;
            MTH3D_tdstVector stT1AVector;
            MTH_tdxReal      xDotProduct;
            MTH_tdxReal      xDistance;
            MTH3D_tdstVector stTempDistance;
            MTH3D_tdstVector stTempHit;
            MTH3D_tdstVector stTempNormal;
            MTH3D_tdstVector stEndPosition;

            MTH3D_M_vSubVector(&stT0AVector, p_stVertex1, &p_stGV->stDinST0Point);
            MTH3D_M_vSubVector(&stT1AVector, p_stVertex1, &p_stGV->stDinST1Point);
            xDotProduct = MTH3D_M_xDotProductVector(&stT0AVector, p_stNormal);
            xDistance   = MTH_M_xAdd(xDotProduct, p_stGV->xDynamicRadius);

            if (MTH_M_bLessEqualZero(xDistance))
                return FALSE;

            MTH3D_M_vMulScalarVector(&stTempDistance, xDistance, p_stNormal);
            POS_fn_vMulMatrixVector(&stTempDistance, p_stGV->p_stStaticGeomObjMatrix, &stTempDistance);

            MTH3D_M_vMulScalarVector(&stTempHit, xDotProduct, p_stNormal);
            MTH3D_M_vAddVector(&stTempHit, &p_stGV->stDinST0Point, &stTempHit);

            if (!INT_fn_bGetPointInTriangle(&stTempHit, p_stVertex1, p_stVertex2, p_stVertex3, p_stNormal))
                return FALSE;

            POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stTempHit);
            POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, p_stNormal);
            POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
            POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(MTH_C_MinusONE, &stTempDistance, &stTempHit, &stTempNormal,
                                              p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                              COL_C_xSphereEntity, COL_C_xTriangleEntity,
                                              p_stGV->p_vParameter1, p_stGV->sParameter2,
                                              &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
        }
        else
        {

            MTH3D_tdstVector stT1Center;
            MTH_tdxReal      xDotProduct;
            MTH_tdxReal      xT;
            MTH3D_tdstVector stHit;

            xDotProduct = MTH3D_M_xDotProductVector(p_stNormal, &stMovementVector);
            MTH3D_M_vMulAddVector(&stT1Center, MTH_M_xNeg(p_stGV->xDynamicRadius), p_stNormal, &p_stGV->stDinST1Point);

            if (INT_fn_bIntersectSegmentWithTriangle2(&stT1Center, &stMovementVector,
                                                      p_stVertex1, p_stVertex2, p_stVertex3,
                                                      p_stNormal, xDPlan, xDotProduct, &xT, &stHit))
            {
                MTH3D_tdstVector stTempHit;
                MTH3D_tdstVector stTempNormal;
                MTH3D_tdstVector stTempDistance;
                MTH3D_tdstVector stEndPosition;

                POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stHit);
                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, p_stNormal);
                MTH3D_M_vNullVector(&stTempDistance);
                POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
                POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

                COL_fn_vAddInStaticCollisionTable(xT, &stTempDistance, &stTempHit, &stTempNormal,
                                                  p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                  COL_C_xSphereEntity, COL_C_xTriangleEntity,
                                                  p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                  &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
            }
            return FALSE;
        }
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void COL_fn_vCollideStaticElementSpheresWithStaticElementIndexedTriangles ( COL_tdstGVForCollision *p_stGV )
{
	ACP_tdxIndex xEdgeIndex;
	MTH3D_tdstVector *p_stEdgeNormal;
	ACP_tdxIndex xStaticEdgeIndex;
	ACP_tdxIndex xDynamicIndexedSphereIndex;

  for ( xDynamicIndexedSphereIndex = 0 ; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres ; xDynamicIndexedSphereIndex++ )
  {
	if( (p_stGV->lBitsFieldOfIndexedSpheresInCollision == COL_C_lUsesAllElements) ||
		 COL_M_bIsSetBitOfLong( p_stGV->lBitsFieldOfIndexedSpheresInCollision, xDynamicIndexedSphereIndex )
	  )
	{

        p_stGV->p_stDynamicIndexedSphere = p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres + xDynamicIndexedSphereIndex;

        p_stGV->p_stDynamicCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV->p_stDynamicIndexedSphere->xCenterPoint;

        POS_fn_vMulMatrixVertex ( &p_stGV->stDinST0Point, &p_stGV->stD2ST0TransformMatrix, p_stGV->p_stDynamicCenter );

        POS_fn_vMulMatrixVertex ( &p_stGV->stDinST1Point, &p_stGV->stD2ST1TransformMatrix, p_stGV->p_stDynamicCenter );
        MTH3D_M_vSubVector ( &p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point );

		p_stGV->xDynamicRadius = MTH_M_xDiv ( p_stGV->p_stDynamicIndexedSphere->xRadius, p_stGV->xStaticScale );

        COL_fn_vEnlargeSphereIfNecessary (p_stGV);

        for ( p_stGV->xStaticIndexedTriangleIndex = 0 ; p_stGV->xStaticIndexedTriangleIndex < p_stGV->p_stStaticElementIndexedTriangles->xNbFaces ; p_stGV->xStaticIndexedTriangleIndex++ )
        {
          p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
          p_stGV->hStaticMaterial = p_stGV->p_stStaticElementIndexedTriangles->hMaterial;
          COL_fn_bCollideStaticSphereWithStaticIndexedTriangle ( p_stGV , FALSE);

			for ( xStaticEdgeIndex = 0 ; xStaticEdgeIndex < 3 ; xStaticEdgeIndex++ )
			{
			  p_stGV->p_stVertex1 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[xStaticEdgeIndex];
			  p_stGV->p_stVertex2 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[(xStaticEdgeIndex+1)%3];
			  MTH3D_M_vSubVector ( &p_stGV->stEdgeVector, p_stGV->p_stVertex2, p_stGV->p_stVertex1 );

			  p_stGV->p_stVertex2 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[(xStaticEdgeIndex+2)%3];

			  xEdgeIndex = (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesEdges + p_stGV->xStaticIndexedTriangleIndex)->a3_xIndex[xStaticEdgeIndex];
			  p_stEdgeNormal = p_stGV->p_stStaticElementIndexedTriangles->d_stListOfEdgesNormals + xEdgeIndex;
			  COL_g_xEdgeCoeffForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_xListOfEdgesCoeff[xEdgeIndex];
			  COL_g_p_stEdgeNormalForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesNormals + p_stGV->xStaticIndexedTriangleIndex;
			  COL_fn_vCollideStaticSphereWithStaticEdge (p_stGV, p_stEdgeNormal);

			}
        }
    }
  }
}

void __cdecl COL_fn_vCollideStaticSphereWithStaticSphere(COL_tdstGVForCollision *p_stGV)
{
    MTH_tdxReal xRadiusSum;

    p_stGV->p_stStaticCenter = p_stGV->p_stStaticColObj->d_stListOfPoints + p_stGV->p_stStaticIndexedSphere->xCenterPoint;

    xRadiusSum = MTH_M_xAdd(p_stGV->xDynamicRadius, p_stGV->p_stStaticIndexedSphere->xRadius);

    if (INT_fn_bGetInclusionPointInSphere(&p_stGV->stDinST0Point, p_stGV->p_stStaticCenter, xRadiusSum))
    {

        MTH3D_tdstVector stMovementVector;

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

        COL_fn_vUseInitialSphere(p_stGV);
        xRadiusSum = MTH_M_xAdd(p_stGV->xDynamicRadius, p_stGV->p_stStaticIndexedSphere->xRadius);

        if (INT_fn_bGetInclusionPointInSphere(&p_stGV->stDinST1Point, p_stGV->p_stStaticCenter, xRadiusSum))
        {

            MTH3D_tdstVector stCenterToCenter;
            MTH3D_tdstVector stTempNormal;
            MTH3D_tdstVector stTempHit;
            MTH3D_tdstVector stTempDistance;
            MTH3D_tdstVector stEndPosition;

            MTH3D_M_vSubVector(&stCenterToCenter, &p_stGV->stDinST0Point, p_stGV->p_stStaticCenter);
            POS_fn_vMulMatrixVector(&stCenterToCenter, p_stGV->p_stStaticGeomObjMatrix, &stCenterToCenter);
            MTH3D_M_vNormalizeVector(&stTempNormal, &stCenterToCenter);

            POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, p_stGV->p_stStaticCenter);
            MTH3D_M_vMulAddVector(&stTempHit, p_stGV->p_stStaticIndexedSphere->xRadius, &stTempNormal, &stTempHit);

            MTH3D_M_vMulScalarVector(&stTempDistance, MTH_M_xAdd(xRadiusSum, (MTH_tdxReal)0.001f), &stTempNormal);
            MTH3D_M_vSubVector(&stTempDistance, &stTempDistance, &stCenterToCenter);

            POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);
            POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(MTH_C_MinusONE, &stTempDistance, &stTempHit, &stTempNormal,
                                              p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                              COL_C_xSphereEntity, COL_C_xSphereEntity,
                                              p_stGV->p_vParameter1, p_stGV->sParameter2,
                                              &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
        }
        else
        {

            MTH_tdxReal      xT;
            MTH3D_tdstVector stHit;
            MTH3D_tdstVector stNormal;

            MTH3D_tdstVector stTempHit;
            MTH3D_tdstVector stTempNormal;
            MTH3D_tdstVector stTempDistance;
            MTH3D_tdstVector stEndPosition;

            POS_fn_vMulMatrixVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            if (INT_fn_bIntersectSegmentWithSphere(&p_stGV->stDinST1Point, &stMovementVector,
                                                   p_stGV->p_stStaticCenter, xRadiusSum, &xT, &stHit, &stNormal))
            {

                MTH3D_M_vLinearInterpolVector(&stHit, &stHit, p_stGV->p_stStaticCenter,
                                              MTH_M_xDiv(p_stGV->xDynamicRadius, xRadiusSum));
                POS_fn_vMulMatrixVertex(&stTempHit, p_stGV->p_stStaticGeomObjMatrix, &stHit);

                POS_fn_vRotateVector(&stTempNormal, p_stGV->p_stStaticGeomObjMatrix, &stNormal);

                MTH3D_M_vNullVector(&stTempDistance);

                POS_fn_vMulMatrixVector(&stMovementVector, p_stGV->p_stStaticGeomObjMatrix, &stMovementVector);

                COL_fn_vAddInStaticCollisionTable(xT, &stTempDistance, &stTempHit, &stTempNormal,
                                                  p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial,
                                                  COL_C_xSphereEntity, COL_C_xSphereEntity,
                                                  p_stGV->p_vParameter1, p_stGV->sParameter2,
                                                  &stMovementVector, p_stGV->p_stDynamicIndexedSphere->xRadius, &stEndPosition);
            }
        }
    }
}

void COL_fn_vCollideStaticElementSpheresWithStaticElementSpheres ( COL_tdstGVForCollision *p_stGV )
{
	ACP_tdxIndex xStaticIndexedSphereIndex;
	ACP_tdxIndex xDynamicIndexedSphereIndex;

  for ( xDynamicIndexedSphereIndex = 0 ; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres ; xDynamicIndexedSphereIndex++ )
  {

    p_stGV->p_stDynamicIndexedSphere = p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres + xDynamicIndexedSphereIndex;

    p_stGV->p_stDynamicCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV->p_stDynamicIndexedSphere->xCenterPoint;

    p_stGV->xDynamicRadius = MTH_M_xDiv ( p_stGV->p_stDynamicIndexedSphere->xRadius, p_stGV->xStaticScale );

    POS_fn_vMulMatrixVertex ( &p_stGV->stDinST0Point, &p_stGV->stD2ST0TransformMatrix, p_stGV->p_stDynamicCenter );

    POS_fn_vMulMatrixVertex ( &p_stGV->stDinST1Point, &p_stGV->stD2ST1TransformMatrix, p_stGV->p_stDynamicCenter );
    MTH3D_M_vSubVector ( &p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point );

    COL_fn_vEnlargeSphereIfNecessary (p_stGV);

    for ( xStaticIndexedSphereIndex = 0 ; xStaticIndexedSphereIndex < p_stGV->p_stStaticElementSpheres->xNbSpheres ; xStaticIndexedSphereIndex++ )
    {

      p_stGV->p_stStaticIndexedSphere = p_stGV->p_stStaticElementSpheres->d_stListOfSpheres + xStaticIndexedSphereIndex;

      p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
      p_stGV->hStaticMaterial = p_stGV->p_stStaticIndexedSphere->hMaterial;
      COL_fn_vCollideStaticSphereWithStaticSphere ( p_stGV );
    }
  }
}

void COL_fn_vCollideStaticElementSpheresWithStaticOctree ( COL_tdstGVForCollision *p_stGV )
{
	ACP_tdxIndex xStaticEdgeIndex;
	ACP_tdxIndex xDynamicIndexedSphereIndex;
	COL_tdxFaceIndex	*p_xListIndex;

	ACP_tdxIndex		xNodeIndex;
	COL_tdxFaceIndex	xIndex;
	ACP_tdxIndex		xDataElementIndex;

	MTH3D_tdstVector	stMinPoint;
	MTH3D_tdstVector	stMaxPoint;
	ACP_tdxIndex		xNbElements;

	for ( xDynamicIndexedSphereIndex = 0 ; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres ; xDynamicIndexedSphereIndex++ )
	{

		p_stGV->p_stDynamicIndexedSphere = p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres + xDynamicIndexedSphereIndex;

		p_stGV->p_stDynamicCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV->p_stDynamicIndexedSphere->xCenterPoint;

		p_stGV->xDynamicRadius = MTH_M_xDiv ( p_stGV->p_stDynamicIndexedSphere->xRadius, p_stGV->xStaticScale );

		POS_fn_vMulMatrixVertex ( &p_stGV->stDinST0Point, &p_stGV->stD2ST0TransformMatrix, p_stGV->p_stDynamicCenter );

		POS_fn_vMulMatrixVertex ( &p_stGV->stDinST1Point, &p_stGV->stD2ST1TransformMatrix, p_stGV->p_stDynamicCenter );
		MTH3D_M_vSubVector ( &p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point );

		COL_fn_vEnlargeSphereIfNecessary (p_stGV);

		COL_fn_vComputeBoundingBoxOfSphere ( &stMinPoint, &stMaxPoint, &p_stGV->stDinST0Point, p_stGV->xDynamicRadius );

		COL_fn_vExploreOctreeWithBox ( p_stGV->p_stOctree, &stMinPoint, &stMaxPoint,
			p_stGV->aDEF_pstSelectedNode, &p_stGV->xNumberOfSelectedNodes );

		COL_g_lFacesTagCounter ++;

		for ( xNodeIndex = 0 ; xNodeIndex < p_stGV->xNumberOfSelectedNodes ; xNodeIndex++ )
		{

			xNbElements  = *((COL_tdxFaceIndexDouble*)p_stGV->aDEF_pstSelectedNode[xNodeIndex]->d_xFaceIndexList);
			p_xListIndex = (COL_tdxFaceIndex*)(((COL_tdxFaceIndexDouble*)p_stGV->aDEF_pstSelectedNode[xNodeIndex]->d_xFaceIndexList)+1);

			for (xIndex = 0 ; xIndex < xNbElements ; xIndex++)
			{
				if ((*p_xListIndex) < COL_C_MaxIndex)
					p_stGV->xStaticElementIndex = (ACP_tdxIndex) (* (p_xListIndex ++));
				else
				{
					ACP_tdxIndex xData;

					xData=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData<<=8;
					xData+=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData&=~COL_C_OverflowIndex;
					p_stGV->xStaticElementIndex = xData;
				}

				if ((*p_xListIndex) < COL_C_MaxIndex)
					xDataElementIndex = (ACP_tdxIndex) (* (p_xListIndex ++));
				else
				{
					ACP_tdxIndex xData;

					xData=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData<<=8;
					xData+=(ACP_tdxIndex)(* (p_xListIndex ++));
					xData&=~COL_C_OverflowIndex;
					xDataElementIndex = xData;
				}

				if
					(
					COL_g_d_lTaggedFacesTable[p_stGV->p_stOctree->d_xElementBasesTable[p_stGV->xStaticElementIndex] + xDataElementIndex]
					!= COL_g_lFacesTagCounter
					)
				{
					switch ( p_stGV->p_stStaticColObj->d_xListOfElementsTypes[p_stGV->xStaticElementIndex] )
					{
					case GEO_C_xElementIndexedTriangles :
						if ( p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticITr )
						{
							p_stGV->p_stStaticElementIndexedTriangles = (COL_tdstElementIndexedTriangles *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);

							p_stGV->xStaticIndexedTriangleIndex = xDataElementIndex;

							p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
							p_stGV->hStaticMaterial = p_stGV->p_stStaticElementIndexedTriangles->hMaterial;

							if (COL_fn_bCollideStaticSphereWithStaticIndexedTriangle ( p_stGV , FALSE))  break;
						}

						if ( p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticEdg )
						{

							MTH3D_tdstVector *p_stEdgeNormal;
							long xEdgeIndex;

							for ( xStaticEdgeIndex = 0 ; xStaticEdgeIndex < 3 ; xStaticEdgeIndex++ )
							{
								p_stGV->p_stVertex1 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[xStaticEdgeIndex];
								p_stGV->p_stVertex2 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[(xStaticEdgeIndex+1)%3];
								MTH3D_M_vSubVector ( &p_stGV->stEdgeVector, p_stGV->p_stVertex2, p_stGV->p_stVertex1 );
								p_stGV->p_stVertex2 = p_stGV->p_stStaticColObj->d_stListOfPoints + (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesTripled + xDataElementIndex)->a3_xIndex[(xStaticEdgeIndex+2)%3];

								p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
								p_stGV->hStaticMaterial = p_stGV->p_stStaticElementIndexedTriangles->hMaterial;
								xEdgeIndex = (p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesEdges + xDataElementIndex)->a3_xIndex[xStaticEdgeIndex];
								p_stEdgeNormal = p_stGV->p_stStaticElementIndexedTriangles->d_stListOfEdgesNormals + xEdgeIndex;
								COL_g_xEdgeCoeffForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_xListOfEdgesCoeff[xEdgeIndex];
								COL_g_p_stEdgeNormalForNewComputations = p_stGV->p_stStaticElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex;
								COL_fn_vCollideStaticSphereWithStaticEdge (p_stGV, p_stEdgeNormal);
							}
						}
						break;

					case GEO_C_xElementSpheres :
						if ( p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticSph )
						{
							p_stGV->p_stStaticElementSpheres = (COL_tdstElementSpheres *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);

							p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
							p_stGV->hStaticMaterial = p_stGV->p_stStaticIndexedSphere->hMaterial;
							COL_fn_vCollideStaticSphereWithStaticSphere ( p_stGV );
						}
						break;
					}

					COL_g_d_lTaggedFacesTable[p_stGV->p_stOctree->d_xElementBasesTable[p_stGV->xStaticElementIndex] + xDataElementIndex]
						= COL_g_lFacesTagCounter;
				}
				}
    }
  }
}

void __cdecl
COL_fn_vCollideStaticElementSpheresWithStaticElements(COL_tdstGVForCollision *p_stGV)
{
    long         a_DEF_lBitsFieldOfCollisionsWithBoundingBox[COL_C_xMaxStaticBoundingBoxes];
    ACP_tdxIndex xIndexBox;

    if (p_stGV->p_stStaticColObj->xNbParallelBoxes &&
        !COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes(
            p_stGV, a_DEF_lBitsFieldOfCollisionsWithBoundingBox,
            (ACP_tdxBool)(p_stGV->p_stOctree != NULL)))
        return;

    if (p_stGV->p_stOctree == NULL)
    {
        for (p_stGV->xStaticElementIndex = 0;
             p_stGV->xStaticElementIndex < p_stGV->p_stStaticColObj->xNbElements;
             p_stGV->xStaticElementIndex++)
        {
            if (p_stGV->p_stStaticColObj->xNbParallelBoxes)
            {
                xIndexBox = COL_xGetParallelBoxIndexOfElement(p_stGV->p_stStaticColObj, p_stGV->xStaticElementIndex);
                p_stGV->lBitsFieldOfIndexedSpheresInCollision =
                    (xIndexBox == GEO_C_xNoParallelBox) ? COL_C_lUsesAllElements
                                                        : a_DEF_lBitsFieldOfCollisionsWithBoundingBox[xIndexBox];
                if (p_stGV->lBitsFieldOfIndexedSpheresInCollision == 0)
                    continue;
            }
            else
            {
                p_stGV->lBitsFieldOfIndexedSpheresInCollision = COL_C_lUsesAllElements;
            }

            switch (p_stGV->p_stStaticColObj->d_xListOfElementsTypes[p_stGV->xStaticElementIndex])
            {
            case GEO_C_xElementIndexedTriangles:
                if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticITr)
                {
                    p_stGV->p_stStaticElementIndexedTriangles =
                        (COL_tdstElementIndexedTriangles *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);
                    COL_fn_vCollideStaticElementSpheresWithStaticElementIndexedTriangles(p_stGV);
                }
                break;
            case GEO_C_xElementSpheres:
                if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticSph)
                {
                    p_stGV->p_stStaticElementSpheres =
                        (COL_tdstElementSpheres *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);
                    COL_fn_vCollideStaticElementSpheresWithStaticElementSpheres(p_stGV);
                }
                break;
            case GEO_C_xElementAlignedBoxes:
                if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticAlB)
                {
                    p_stGV->p_stStaticElementAlignedBoxes =
                        (COL_tdstElementAlignedBoxes *)(p_stGV->p_stStaticColObj->d_stListOfElements[p_stGV->xStaticElementIndex]);
                    COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes(p_stGV);
                }
                break;
            }
        }
    }
    else
    {
        if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticElt)
        {
            COL_fn_vCollideStaticElementSpheresWithStaticOctree(p_stGV);
        }
    }
}

ACP_tdxBool COL_fn_bCollideStaticElementSpheresWithStaticBoundingVolumes( COL_tdstGVForCollision *p_stGV , long *_aDEF_lBitsFieldInCollision,
                                                                          ACP_tdxBool _bPartialResult)
{
	ACP_tdxIndex				xIndexBox , xIndexSphere;
	long						*p_lCurrentBitsField;
	COL_tdstParallelBox *	hBox;
	MTH3D_tdstVector			*p_stMinPointBox , *p_stMaxPointBox;
	MTH3D_tdstVector			*p_stCenter , stFirstCenter ,
								 stMinPointSphere , stMaxPointSphere ,
								 stMinPointLocalSphere , stMaxPointLocalSphere ;
	MTH_tdxReal					xRadius;
	ACP_tdxBool					bResult;

	bResult = FALSE;

	p_stCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ 0 ] . xCenterPoint;
	POS_fn_vMulMatrixVertex ( & stFirstCenter , & p_stGV -> stD2ST0TransformMatrix , p_stCenter );

	xRadius = MTH_M_xDiv ( p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ 0 ] . xRadius, p_stGV -> xStaticScale );

	COL_fn_vComputeBoundingBoxOfSphere ( & stMinPointSphere , & stMaxPointSphere , & stFirstCenter , xRadius );

	for ( xIndexSphere = 1 ; xIndexSphere < p_stGV -> p_stDynamicElementSpheres -> xNbSpheres ; xIndexSphere++ )
	{

		p_stCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xCenterPoint;
		POS_fn_vMulMatrixVertex ( & stFirstCenter , & p_stGV -> stD2ST0TransformMatrix , p_stCenter );

		xRadius = MTH_M_xDiv ( p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xRadius, p_stGV -> xStaticScale );

		COL_fn_vComputeBoundingBoxOfSphereAndBox ( & stMinPointSphere , & stMaxPointSphere , & stFirstCenter , xRadius ,
                                                   & stMinPointSphere , & stMaxPointSphere );
	}

	for ( xIndexBox = 0 , hBox = p_stGV->p_stStaticColObj->d_stListOfParallelBoxes , p_lCurrentBitsField = _aDEF_lBitsFieldInCollision ;
		  xIndexBox < p_stGV->p_stStaticColObj->xNbParallelBoxes ;
		  xIndexBox++ , hBox++, p_lCurrentBitsField++ )
	{
		*p_lCurrentBitsField = 0;

		p_stMinPointBox = & hBox -> stMinPoint ;
		p_stMaxPointBox = & hBox -> stMaxPoint ;

		if( COL_fn_bDetectCollisionBetweenTwoParallelBoxes( & stMaxPointSphere , & stMinPointSphere , p_stMaxPointBox , p_stMinPointBox ) )
		{
			for ( xIndexSphere = 0 ; xIndexSphere < p_stGV -> p_stDynamicElementSpheres -> xNbSpheres ; xIndexSphere++ )
			{

				p_stCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xCenterPoint;
				POS_fn_vMulMatrixVertex ( & stFirstCenter , & p_stGV -> stD2ST0TransformMatrix , p_stCenter );

				xRadius = MTH_M_xDiv ( p_stGV -> p_stDynamicElementSpheres -> d_stListOfSpheres [ xIndexSphere ] . xRadius, p_stGV -> xStaticScale );

				COL_fn_vComputeBoundingBoxOfSphere ( & stMinPointLocalSphere , & stMaxPointLocalSphere , & stFirstCenter , xRadius );
				if( COL_fn_bDetectCollisionBetweenTwoParallelBoxes( & stMaxPointLocalSphere , & stMinPointLocalSphere , p_stMaxPointBox , p_stMinPointBox ) )
				{
					COL_M_vSetBitOfLong( *p_lCurrentBitsField, xIndexSphere );
					bResult = TRUE;
                    if (_bPartialResult)  return TRUE;
				}
			}
		}
	}
	return bResult;
}

void COL_fn_vCollideStaticElementSpheresWithStaticElementAlignedBoxes( COL_tdstGVForCollision *p_stGV )
{
	ACP_tdxIndex xDynamicIndexedSphereIndex;
	ACP_tdxIndex xStaticIndexedBoxIndex;

	for ( xDynamicIndexedSphereIndex = 0 ; xDynamicIndexedSphereIndex < p_stGV->p_stDynamicElementSpheres->xNbSpheres ; xDynamicIndexedSphereIndex++ )
	{
		MTH3D_tdstVector *p_stStaticTranslation;
		MTH3D_tdstVector stT0, stT1;

		p_stGV->p_stDynamicIndexedSphere = p_stGV->p_stDynamicElementSpheres->d_stListOfSpheres + xDynamicIndexedSphereIndex;
		p_stGV->p_stDynamicCenter = p_stGV->p_stDynamicColObj->d_stListOfPoints + p_stGV->p_stDynamicIndexedSphere->xCenterPoint;
		p_stGV->xDynamicRadius = MTH_M_xDiv ( p_stGV->p_stDynamicIndexedSphere->xRadius, p_stGV->xStaticScale );

		p_stStaticTranslation = POS_fn_vGetTranslationVectorReadOnly(p_stGV->p_stStaticGeomObjMatrix);
		MTH3D_M_vSubVector ( &stT0, POS_fn_vGetTranslationVectorReadOnly(p_stGV->p_stT0DynamicGeomObjMatrix), p_stStaticTranslation );
		MTH3D_M_vSubVector ( &stT1, POS_fn_vGetTranslationVectorReadOnly(p_stGV->p_stT1DynamicGeomObjMatrix), p_stStaticTranslation );
		MTH3D_M_vAddVector ( &p_stGV->stDinST0Point, &stT0, p_stGV->p_stDynamicCenter );
		MTH3D_M_vAddVector ( &p_stGV->stDinST1Point, &stT1, p_stGV->p_stDynamicCenter );
		MTH3D_M_vSubVector ( &p_stGV->stDinST01Vector, &p_stGV->stDinST1Point, &p_stGV->stDinST0Point );

		COL_fn_vEnlargeSphereIfNecessary (p_stGV);

		for ( xStaticIndexedBoxIndex = 0 ; xStaticIndexedBoxIndex < p_stGV->p_stStaticElementAlignedBoxes->xNbAlignedBoxes ; xStaticIndexedBoxIndex++ )
		{
			p_stGV->p_stStaticIndexedBox = p_stGV->p_stStaticElementAlignedBoxes->d_stListOfAlignedBoxes + xStaticIndexedBoxIndex;
			p_stGV->p_stStaticMinPoint = p_stGV->p_stStaticColObj->d_stListOfPoints + p_stGV->p_stStaticIndexedBox->xMinPoint;
			p_stGV->p_stStaticMaxPoint = p_stGV->p_stStaticColObj->d_stListOfPoints + p_stGV->p_stStaticIndexedBox->xMaxPoint;
			p_stGV->hDynamicMaterial = p_stGV->p_stDynamicIndexedSphere->hMaterial;
			p_stGV->hStaticMaterial = p_stGV->p_stStaticIndexedBox->hMaterial;
			COL_fn_vCollideStaticSphereWithStaticAlignedBox ( p_stGV );
		}
	}
}

/* 0x0056C170 */
void COL_fn_vCollideStaticSphereWithStaticAlignedBox(COL_tdstGVForCollision * p_stGV)
{
    MTH3D_tdstVector stHitPoint;
    MTH3D_tdstVector stVectCenterHit;
    MTH3D_tdstVector stPointBox;
    MTH3D_tdstVector stNormal;
    MTH3D_tdstVector stTrans;
    MTH3D_tdstVector stMovementVector;
    float xTrans;
    float a6_Distance[6];
    short xIndexClosest;
    short xIndex;
    MTH3D_tdstVector stEndPosition;
    float xHalfEdge;
    float yHalfEdge;
    float zHalfEdge;
    unsigned char bCollide = 0;
    float tempTime = 0.0f;
    MTH3D_tdstVector tempHit;
    MTH3D_tdstVector tempNormal;
    MTH3D_tdstVector stCenterPoint;
    MTH3D_tdstVector * p_stTranslation;

    MTH3D_M_vAddVector(&stCenterPoint, p_stGV->p_stStaticMinPoint, p_stGV->p_stStaticMaxPoint);
    MTH3D_M_vMulScalarVector(&stCenterPoint, 0.5f, &stCenterPoint);

    xHalfEdge = MTH_M_xSub(p_stGV->p_stStaticMaxPoint->xX, stCenterPoint.xX);
    yHalfEdge = MTH_M_xSub(p_stGV->p_stStaticMaxPoint->xY, stCenterPoint.xY);
    zHalfEdge = MTH_M_xSub(p_stGV->p_stStaticMaxPoint->xZ, stCenterPoint.xZ);

    p_stGV->StaticMaxPoint.xX = stCenterPoint.xX + xHalfEdge;
    p_stGV->StaticMinPoint.xX = stCenterPoint.xX - xHalfEdge;
    p_stGV->StaticMaxPoint.xY = stCenterPoint.xY + yHalfEdge;
    p_stGV->StaticMinPoint.xY = stCenterPoint.xY - yHalfEdge;
    p_stGV->StaticMaxPoint.xZ = stCenterPoint.xZ + zHalfEdge;
    p_stGV->StaticMinPoint.xZ = stCenterPoint.xZ - zHalfEdge;

    COL_fn_vMinMaxBox2VerticesBox(p_stGV->a8_stStatic8VBox, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint);

    if (INT_fn_bIntersectSphereWithBox(&p_stGV->stDinST0Point, p_stGV->xDynamicRadius, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint))
    {
        COL_fn_vUseInitialSphere(p_stGV);

        MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

        if (INT_fn_bIntersectSphereWithBox(&p_stGV->stDinST1Point, p_stGV->xDynamicRadius, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint))
        {
            bCollide = 0xFF;
        }
        else if (INT_fn_bIntersectSphereWithBox(&p_stGV->stDinST0Point, p_stGV->xDynamicRadius, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint))
        {
            bCollide = 0xFF;
        }
        else if (INT_fn_bIntersectSegmentWithBox(&p_stGV->stDinST1Point, &p_stGV->stDinST0Point, &stMovementVector, &p_stGV->StaticMinPoint, &p_stGV->StaticMaxPoint, &tempTime, &tempHit, &tempNormal))
        {
            if (tempTime >= 0.0f && tempTime <= 1.0f)
            {
                bCollide = 0xFF;
            }
        }

        if (bCollide)
        {
            xIndex = 0;
            if (MTH_M_bGreater(p_stGV->stDinST0Point.xX, p_stGV->StaticMaxPoint.xX))
                stHitPoint.xX = p_stGV->StaticMaxPoint.xX;
            else if (MTH_M_bLess(p_stGV->stDinST0Point.xX, p_stGV->StaticMinPoint.xX))
                stHitPoint.xX = p_stGV->StaticMinPoint.xX;
            else
            {
                stHitPoint.xX = p_stGV->stDinST0Point.xX;
                xIndex++;
            }

            if (MTH_M_bGreater(p_stGV->stDinST0Point.xY, p_stGV->StaticMaxPoint.xY))
                stHitPoint.xY = p_stGV->StaticMaxPoint.xY;
            else if (MTH_M_bLess(p_stGV->stDinST0Point.xY, p_stGV->StaticMinPoint.xY))
                stHitPoint.xY = p_stGV->StaticMinPoint.xY;
            else
            {
                stHitPoint.xY = p_stGV->stDinST0Point.xY;
                xIndex++;
            }

            if (MTH_M_bGreater(p_stGV->stDinST0Point.xZ, p_stGV->StaticMaxPoint.xZ))
                stHitPoint.xZ = p_stGV->StaticMaxPoint.xZ;
            else if (MTH_M_bLess(p_stGV->stDinST0Point.xZ, p_stGV->StaticMinPoint.xZ))
                stHitPoint.xZ = p_stGV->StaticMinPoint.xZ;
            else
            {
                stHitPoint.xZ = p_stGV->stDinST0Point.xZ;
                xIndex++;
            }

            MTH3D_M_vCopyVector(&stPointBox, &stHitPoint);

            if (xIndex == 3)
            {
                a6_Distance[0] = MTH_M_xSub(p_stGV->StaticMaxPoint.xX, p_stGV->stDinST0Point.xX);
                xIndexClosest = 0;
                a6_Distance[1] = MTH_M_xSub(p_stGV->stDinST0Point.xX, p_stGV->StaticMinPoint.xX);
                if (MTH_M_bLess(a6_Distance[1], a6_Distance[xIndexClosest]))
                    xIndexClosest = 1;
                a6_Distance[2] = MTH_M_xSub(p_stGV->StaticMaxPoint.xY, p_stGV->stDinST0Point.xY);
                if (MTH_M_bLess(a6_Distance[2], a6_Distance[xIndexClosest]))
                    xIndexClosest = 2;
                a6_Distance[3] = MTH_M_xSub(p_stGV->stDinST0Point.xY, p_stGV->StaticMinPoint.xY);
                if (MTH_M_bLess(a6_Distance[3], a6_Distance[xIndexClosest]))
                    xIndexClosest = 3;
                a6_Distance[4] = MTH_M_xSub(p_stGV->StaticMaxPoint.xZ, p_stGV->stDinST0Point.xZ);
                if (MTH_M_bLess(a6_Distance[4], a6_Distance[xIndexClosest]))
                    xIndexClosest = 4;
                a6_Distance[5] = MTH_M_xSub(p_stGV->stDinST0Point.xZ, p_stGV->StaticMinPoint.xZ);
                if (MTH_M_bLess(a6_Distance[5], a6_Distance[xIndexClosest]))
                    xIndexClosest = 5;

                switch (xIndexClosest)
                {
                    case 0:
                        stPointBox.xX = p_stGV->StaticMaxPoint.xX;
                        break;
                    case 1:
                        stPointBox.xX = p_stGV->StaticMinPoint.xX;
                        break;
                    case 2:
                        stPointBox.xY = p_stGV->StaticMaxPoint.xY;
                        break;
                    case 3:
                        stPointBox.xY = p_stGV->StaticMinPoint.xY;
                        break;
                    case 4:
                        stPointBox.xZ = p_stGV->StaticMaxPoint.xZ;
                        break;
                    case 5:
                        stPointBox.xZ = p_stGV->StaticMinPoint.xZ;
                        break;
                }

                MTH3D_M_vSubVector(&stVectCenterHit, &stPointBox, &p_stGV->stDinST0Point);

                MTH3D_M_vNormalizeVector(&stNormal, &stVectCenterHit);

                xTrans = MTH3D_M_xDotProductVector(&stNormal, &stVectCenterHit) + p_stGV->xDynamicRadius;

                MTH3D_M_vMulScalarVector(&stTrans, xTrans, &stNormal);
            }
            else
            {
                MTH3D_M_vSubVector(&stVectCenterHit, &stPointBox, &p_stGV->stDinST0Point);

                MTH3D_M_vNormalizeVector(&stNormal, &stVectCenterHit);

                MTH3D_M_vNegVector(&stNormal, &stNormal);

                xTrans = MTH3D_M_xDotProductVector(&stNormal, &stVectCenterHit) + p_stGV->xDynamicRadius;

                MTH3D_M_vMulScalarVector(&stTrans, xTrans, &stNormal);
            }

            MTH3D_M_vNegVector(&stMovementVector, &p_stGV->stDinST01Vector);

            p_stTranslation = (MTH3D_tdstVector *)&p_stGV->p_stStaticGeomObjMatrix->stTransformMatrix.stCol_3;

            MTH3D_M_vAddVector(&stHitPoint, &stHitPoint, p_stTranslation);

            MAT_fn_vApplyOnVertex(&stEndPosition, p_stGV->p_stStaticGeomObjMatrix, &p_stGV->stDinST0Point);

            COL_fn_vAddInStaticCollisionTable(-1.0f, &stTrans, &stHitPoint, &stNormal, p_stGV->hDynamicMaterial, p_stGV->hStaticMaterial, 3, 4, (void*)p_stGV->p_vParameter1, p_stGV->sParameter2, &stMovementVector, p_stGV->xDynamicRadius, &stEndPosition);
        }
    }
}
