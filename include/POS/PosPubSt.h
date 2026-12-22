#ifndef __POSPUBST_H__
#define __POSPUBST_H__

#include "MTH/MTH3D.h"

typedef struct MTH4D_tdstVector_
{
    MTH_tdxReal xX;
    MTH_tdxReal xY;
    MTH_tdxReal xZ;
    MTH_tdxReal xW;
} MTH4D_tdstVector;

typedef struct MTH4D_tdstMatrix_
{
    MTH4D_tdstVector stCol_0;
    MTH4D_tdstVector stCol_1;
    MTH4D_tdstVector stCol_2;
    MTH4D_tdstVector stCol_3;
} MTH4D_tdstMatrix;

typedef enum MAT_tdeTranformationType_
{
    MAT_eTransform_Uninitialized = 0,
    MAT_eTransform_Identity = 1,
    MAT_eTransform_Translation = 2,
    MAT_eTransform_Zoom = 3,
    MAT_eTransform_Scale = 4,
    MAT_eTransform_Rotation = 5,
    MAT_eTransform_RotationZoom = 6,
    MAT_eTransform_RotationScale = 7,
    MAT_eTransform_ComplexRotationScale = 8,
    MAT_eTransform_Undefined = 9
} MAT_tdeTranformationType;

typedef struct MAT_tdstTransformation_
{
    MAT_tdeTranformationType eType;
    MTH4D_tdstMatrix         stTransformMatrix;
    MTH4D_tdstVector         stScaleVector;
} MAT_tdstTransformation;

typedef MAT_tdstTransformation *MAT_tdxHandleToTransformation;

typedef MAT_tdstTransformation POS_tdstCompletePosition;

typedef POS_tdstCompletePosition *POS_tdxHandleToPosition;

#endif
