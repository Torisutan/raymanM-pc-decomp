#include "GEO.h"
#include "GEO/Specif/PC_GeoBdVol.h"
#include "GEO/GeoObj.h"
#include "MTH/MTH_flt.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "SPO.h"
#include "MMG/CpaMmg.h"
#include "GEO/GeoMem.h"
#include "GEO/MMGGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GEO/GeoBdVol.h"
#include "GLI/Vpt3D.h"
#include "POS/PosProto.h"
#include "HDL/HDL.h"
#include "GEO/GeoSprit.h"

GMT_tdxHandleToGameMaterial gs_hMaterial = NULL;

/* 0x0050A020 */
void GEO_xMergeSpheres(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stCenterA,   MTH_tdxReal  xRadiusA,
    MTH3D_tdstVector *p_stCenterB,   MTH_tdxReal  xRadiusB)
{
    MTH3D_tdstVector stDiff;
    MTH_tdxReal xDist, xT;

    MTH3D_M_vSubVector(&stDiff, p_stCenterA, p_stCenterB);
    xDist = MTH_M_xSqrt(MTH3D_M_xDotProductVector(&stDiff, &stDiff));

    if (xDist + xRadiusA <= xRadiusB) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stCenterB);
        *p_xOutRadius = xRadiusB;
        return;
    }
    if (xDist + xRadiusB < xRadiusA) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stCenterA);
        *p_xOutRadius = xRadiusA;
        return;
    }

    xT = (1.0f - (xRadiusA - xRadiusB) / xDist) * 0.5f;
    MTH3D_M_vLinearInterpolVector(p_stOutCenter, p_stCenterA, p_stCenterB, xT);
    *p_xOutRadius = (xRadiusA + xDist + xRadiusB) * 0.5f;
}

/* 0x0050ED20 */
void GEO_xGrowSphereWithPoint(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stInCenter,  MTH_tdxReal  xInRadius,
    MTH3D_tdstVector *p_stPoint)
{
    MTH3D_tdstVector stDiff;
    MTH_tdxReal xDist, xT;

    MTH3D_M_vSubVector(&stDiff, p_stInCenter, p_stPoint);
    xDist = MTH_M_xSqrt(MTH3D_M_xDotProductVector(&stDiff, &stDiff));

    if (xDist <= xInRadius) {
        MTH3D_M_vCopyVector(p_stOutCenter, p_stInCenter);
        *p_xOutRadius = xInRadius;
        return;
    }

    xT = (1.0f - xInRadius / xDist) * 0.5f;
    MTH3D_M_vLinearInterpolVector(p_stOutCenter, p_stInCenter, p_stPoint, xT);
    *p_xOutRadius = (xDist + xInRadius) * 0.5f;
}

void GEO_xComputeSpriteRadius(GEO_tdstIndexedSprite *p_stSprite, MTH_tdxReal *p_xOutRadius)
{
    MTH2D_tdstVector *p_xDimB = p_stSprite->hSprite->d_xDisplacementOfSprite;
    MTH2D_tdstVector *p_xDimA = p_stSprite->hSprite->d_xSizeOfSprite;
    MTH_tdxReal xW = (p_xDimA->xX + p_xDimB->xX) * p_stSprite->stSize.xX;
    MTH_tdxReal xH = (p_xDimB->xY + p_xDimA->xY) * p_stSprite->stSize.xY;

    *p_xOutRadius = MTH_M_xSqrt(xW * xW + xH * xH);
}
