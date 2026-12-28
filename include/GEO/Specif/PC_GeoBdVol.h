#ifndef GEO_SPECIF_PC_GEOBDVOL_H
#define GEO_SPECIF_PC_GEOBDVOL_H

void FUN_0050ED20(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stInCenter,  MTH_tdxReal  xInRadius,
    MTH3D_tdstVector *p_stPoint);

void FUN_0050A020(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stCenterA,   MTH_tdxReal  xRadiusA,
    MTH3D_tdstVector *p_stCenterB,   MTH_tdxReal  xRadiusB);

void FUN_0050EE20(GEO_tdstIndexedSprite *p_stSprite,
    MTH_tdxReal *p_xOutRadius);

#endif
