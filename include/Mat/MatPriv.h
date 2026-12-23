#ifndef MATPRIV_H
#define MATPRIV_H

#include "HMU.h"
#include "ERM/CpaError.h"
#include "POS/PosPubSt.h"
#include "MTH/MTH3D.h"
#include "MTH/MTH4D.h"

extern unsigned char g_ucMATModuleId;
extern void MAT_fn_vQuatToMatrix(MTH4D_tdstMatrix* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW);
extern void MAT_fn_v_MatrixToQuat(MTH4D_tdstMatrix* _p_stMatrix, float* _p_xX, float* _p_xY, float* _p_xZ, float* _p_xW);
extern void MAT_fn_vRemoveScale(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hSource);
extern void MAT_fn_vScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale);
extern void MAT_fn_vZoom(MAT_tdstTransformation* _hTransform, float _xZoomFactor);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation* _hTransform);
extern unsigned char MAT_fn_bAreEquivalent(MAT_tdstTransformation* _hTransform1, MAT_tdstTransformation* _hTransform2);
extern unsigned char MAT_fn_bAreEquivalentWithEps(MAT_tdstTransformation* _hTransform1, MAT_tdstTransformation* _hTransform2, float _xEps);

static __inline void MTH4D_vMulScalarVector3D(MTH3D_tdstVector* _p_stDest, float _xScalar, MTH4D_tdstVector* _p_stVector)
{
    MTH3D_M_vMulScalarVector(_p_stDest, _xScalar, _p_stVector);
}

static __inline float MAT_xComponent(float _xValue) { return _xValue; }

static __inline void MAT_vQuatToMatrix(MTH4D_tdstMatrix* _p_stMatrix, MTH4D_tdstVector* _p_stQuat)
{
    MAT_fn_vQuatToMatrix(_p_stMatrix, MAT_xComponent(_p_stQuat->xX), MAT_xComponent(_p_stQuat->xY), MAT_xComponent(_p_stQuat->xZ), MAT_xComponent(_p_stQuat->xW));
}

static __inline void MAT_vSetIdentityRotation(MAT_tdstTransformation* _hTransform)
{
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_0, 1.0f, 0.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_1, 0.0f, 1.0f, 0.0f, 0.0f);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_2, 0.0f, 0.0f, 1.0f, 0.0f);
}

static __inline void MTH4D_fn_vCopy3DTo4DVector(MTH4D_tdstVector* _p_stDest, MTH3D_tdstVector* _p_stVector)
{
    MTH3D_M_vCopyVector(_p_stDest, _p_stVector);
    _p_stDest->xW = 1.0f;
}

#define MTH4D_vCopyRotationMatrix(_p_stDest, _p_stSource) { \
    (_p_stDest)->stCol_0 = (_p_stSource)->stCol_0; \
    (_p_stDest)->stCol_1 = (_p_stSource)->stCol_1; \
    (_p_stDest)->stCol_2 = (_p_stSource)->stCol_2; }

#endif
