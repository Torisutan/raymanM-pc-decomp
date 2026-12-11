#pragma once

#include "GEO/GEO_types.h"

GEO_tdxHandleToParallelBox GEO_hGetParallelBox(
    ACP_tdxHandleOfObject hObject,
    ACP_tdxIndex          xParallelBox);

ACP_tdxIndex GEO_xGetParallelBoxIndexOfElement(
    ACP_tdxHandleOfObject hObject,
    ACP_tdxIndex          xIndexOfElement);

void GEO_vComputeObjectParallelBox(
    ACP_tdxHandleOfObject hObject,
    ACP_tdxIndex          xParallelBox);

void GEO_vCreateTMPGeometricObject(
    ACP_tdxHandleOfObject *p_hObject,
    ACP_tdxIndex           xNbPoints,
    ACP_tdxIndex           xNbElements);

void GEO_vCreateGeometricObject(
    ACP_tdxHandleOfObject *p_hObject,
    ACP_tdxIndex           xNbPoints,
    ACP_tdxIndex           xNbElements);

void GEO_vEndModifyObject2(ACP_tdxHandleOfObject hObject);

void GEO_vEndModifyObject(ACP_tdxHandleOfObject hObject);

void GEO_vSetPointOfObject(ACP_tdxHandleOfObject hObject,
    MTH3D_tdstVector *p_stPoint, ACP_tdxIndex xIndexOfPoint);
void GEO_vGetPointOfObject(ACP_tdxHandleOfObject hObject,
    MTH3D_tdstVector *p_stPoint, ACP_tdxIndex xIndexOfPoint);

ACP_tdxIndex GEO_xGetGeometricObjectNumberOfPoints(ACP_tdxHandleOfObject hObject);

ACP_tdxHandleOfObject GEO_fn_hTransformTableOfObjectInOneObjectForGAM(
    ACP_tdxHandleOfObject  _hGeoObj,
    ACP_tdxHandleOfObject *a_hTableOfGeoObj,
    ACP_tdxIndex           xNbOfgEOoBJ);

void GEO_vCreateObjectListOfPointsMaterial(ACP_tdxHandleOfObject hObject);
void GEO_vComputeObjectListOfPointsMaterial(ACP_tdxHandleOfObject hObject);

#include "cpa_expt.h"
extern CPA_EXPORT void
GEO_vGetNormalOfGeometricObjectElement
(
        ACP_tdxHandleOfObject hObject,
        ACP_tdxIndex xElementIndex,
        ACP_tdxIndex xDataElementIndex,
        MTH3D_tdstVector *p_stNormal
);

void GEO_xComputeNormalWeightedBySurf(
    MTH3D_tdstVector *p_stPResult,
    MTH3D_tdstVector *p_stPA,
    MTH3D_tdstVector *p_stPB,
    MTH3D_tdstVector *p_stPC);

void GEO_xComputeObjectNormals(GEO_tdstGeometricObject *p_stObj);
void GEO_xComputeObjectNormals2(GEO_tdstGeometricObject *p_stObj);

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

void GEO_xComputeObjectSphereBox(
    GEO_tdstGeometricObject *p_stObj,
    MTH3D_tdstVector        *p_stCenter,
    MTH_tdxReal             *p_xRadius);

ACP_tdxBool GEO_bIsLookAt (GEO_tdstGeometricObject *p_stObj) ;
