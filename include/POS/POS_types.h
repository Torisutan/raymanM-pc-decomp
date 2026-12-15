#ifndef POS_TYPES_H
#define POS_TYPES_H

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

void POS_fn_vSetIdentityMatrix(POS_tdstCompletePosition *p_stPos);
void POS_fn_vMulMatrixVertex(MTH3D_tdstVector *_p_stDest, POS_tdstCompletePosition *_hMatrix, MTH3D_tdstVector *_p_stSource);
void POS_fn_vMulMatrixVector(MTH3D_tdstVector *_p_stDest, POS_tdstCompletePosition *_hMatrix, MTH3D_tdstVector *_p_stSource);
void POS_fn_vRotateVector(MTH3D_tdstVector *_p_stDest, POS_tdstCompletePosition *_hMatrix, MTH3D_tdstVector *_p_stSource);
void POS_fn_vNormalizeMatrix(POS_tdstCompletePosition *_hMatrix);
void POS_fn_vGetRotationVector(POS_tdstCompletePosition *_hMatrix,
                               MTH3D_tdstVector **_p_p_stI,
                               MTH3D_tdstVector **_p_p_stJ,
                               MTH3D_tdstVector **_p_p_stK);
void POS_fn_vSetRotationMatrix(POS_tdstCompletePosition *_hMatrix,
                               MTH3D_tdstVector *_p_stI,
                               MTH3D_tdstVector *_p_stJ,
                               MTH3D_tdstVector *_p_stK);
void POS_fn_vGetRotationMatrix(POS_tdstCompletePosition *_hMatrix,
                               MTH3D_tdstVector *_p_stI,
                               MTH3D_tdstVector *_p_stJ,
                               MTH3D_tdstVector *_p_stK);
void POS_fn_vSetScaleMatrix(POS_tdstCompletePosition *_hMatrix,
                            MTH3D_tdstVector *_p_stI,
                            MTH3D_tdstVector *_p_stJ,
                            MTH3D_tdstVector *_p_stK);
void POS_fn_vGetScaleMatrix(POS_tdstCompletePosition *_hMatrix,
                            MTH3D_tdstVector *_p_stI,
                            MTH3D_tdstVector *_p_stJ,
                            MTH3D_tdstVector *_p_stK);
void POS_fn_vGetTransformMatrix(POS_tdstCompletePosition *_hMatrix,
                                MTH3D_tdstVector *_p_stI,
                                MTH3D_tdstVector *_p_stJ,
                                MTH3D_tdstVector *_p_stK);
void POS_fn_vInvertIsoMatrix(POS_tdstCompletePosition *_hDest, POS_tdstCompletePosition *_hSrc);
void POS_fn_vInvertMatrix(POS_tdstCompletePosition *_hDest, POS_tdstCompletePosition *_hSrc);
void POS_fn_vMulMatrixMatrix(POS_tdstCompletePosition *_hDest, POS_tdstCompletePosition *_hA, POS_tdstCompletePosition *_hB);
void POS_fn_vGetTranslationVector(POS_tdstCompletePosition *_hMatrix, MTH3D_tdstVector *_p_stTrs);
void POS_fn_vSetTranslationVector(POS_tdstCompletePosition *_hMatrix, MTH3D_tdstVector *_p_stTrs);
void POS_fn_vSetTransformMatrix(POS_tdstCompletePosition *_hMatrix, MTH3D_tdstVector *_p_stI, MTH3D_tdstVector *_p_stJ, MTH3D_tdstVector *_p_stK);
void POS_fn_vSetZoomMatrix(POS_tdstCompletePosition *_hMatrix, MTH_tdxReal _xZoom);
MTH_tdxReal POS_fn_xGetXScale(POS_tdstCompletePosition *_hMatrix);
MTH_tdxReal POS_fn_xGetYScale(POS_tdstCompletePosition *_hMatrix);
MTH_tdxReal POS_fn_xGetMaxScale(POS_tdstCompletePosition *_hMatrix);
void POS_fn_vQuatToMat(MTH3D_tdstMatrix *_p_stMatrix, MTH_tdxReal _xX, MTH_tdxReal _xY, MTH_tdxReal _xZ, MTH_tdxReal _xW);
void fn_vTurnMatrixX(POS_tdstCompletePosition *_p_stMatrix, MTH_tdxReal _xAngle);
void fn_vTurnMatrixY(POS_tdstCompletePosition *_p_stMatrix, MTH_tdxReal _xAngle);
void fn_vTurnMatrixZ(POS_tdstCompletePosition *_p_stMatrix, MTH_tdxReal _xAngle);
void POS_fn_vRotateX(POS_tdstCompletePosition *hMatrix, MTH_tdxReal xXAngle);
void POS_fn_vRotateZ(POS_tdstCompletePosition *hMatrix, MTH_tdxReal xZAngle);
void POS_fn_vRotatePositionAroundAxis(POS_tdxHandleToPosition _hPos, MTH3D_tdstVector *_p_stAxisVector, MTH_tdxReal _xAngle);
void POS_fn_vRotatePositionAroundAxisNoTranslation(POS_tdxHandleToPosition _hPos, MTH3D_tdstVector *_p_stAxisVector, MTH_tdxReal _xAngle);

static inline MTH3D_tdstVector *POS_fn_p_stGetTranslationVector(POS_tdxHandleToPosition _hMatrix)
{
    return (MTH3D_tdstVector *)&_hMatrix->stTransformMatrix.stCol_3;
}

static inline MTH3D_tdstVector *POS_fn_vGetTranslationVectorReadOnly(POS_tdxHandleToPosition _hMatrix)
{
    return (MTH3D_tdstVector *)&_hMatrix->stTransformMatrix.stCol_3;
}

static inline void POS_fn_vGetTransformMatrixCol0(POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_Vec)
{
    _p_Vec->xX = _hMatrix->stTransformMatrix.stCol_0.xX;
    _p_Vec->xY = _hMatrix->stTransformMatrix.stCol_0.xY;
    _p_Vec->xZ = _hMatrix->stTransformMatrix.stCol_0.xZ;
}

static inline void POS_fn_vGetTransformMatrixCol1(POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_Vec)
{
    _p_Vec->xX = _hMatrix->stTransformMatrix.stCol_1.xX;
    _p_Vec->xY = _hMatrix->stTransformMatrix.stCol_1.xY;
    _p_Vec->xZ = _hMatrix->stTransformMatrix.stCol_1.xZ;
}

static inline void POS_fn_vGetTransformMatrixCol2(POS_tdxHandleToPosition _hMatrix, MTH3D_tdstVector *_p_Vec)
{
    _p_Vec->xX = _hMatrix->stTransformMatrix.stCol_2.xX;
    _p_Vec->xY = _hMatrix->stTransformMatrix.stCol_2.xY;
    _p_Vec->xZ = _hMatrix->stTransformMatrix.stCol_2.xZ;
}

#define POS_fn_ulIsIdentityMatrix(_hMatrix) ((_hMatrix)->eType == MAT_eTransform_Identity)

static inline void POS_fn_vCopyMatrix(POS_tdxHandleToPosition _hDst, POS_tdxHandleToPosition _hSrc)
{
    *_hDst = *_hSrc;
}

#endif
