#ifndef GEO_SPECIF_PC_GEOBDVOL_H
#define GEO_SPECIF_PC_GEOBDVOL_H

void GEO_xGrowSphereWithPoint(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stInCenter,  MTH_tdxReal  xInRadius,
    MTH3D_tdstVector *p_stPoint);

void GEO_xMergeSpheres(
    MTH3D_tdstVector *p_stOutCenter, MTH_tdxReal *p_xOutRadius,
    MTH3D_tdstVector *p_stCenterA,   MTH_tdxReal  xRadiusA,
    MTH3D_tdstVector *p_stCenterB,   MTH_tdxReal  xRadiusB);

void GEO_xComputeSpriteRadius(GEO_tdstIndexedSprite *p_stSprite,
    MTH_tdxReal *p_xOutRadius);

#endif
