#include "CPA_std.h"
#include "Mat/MatPriv.h"

void MAT_fn_vZoom(MAT_tdstTransformation* _hTransform, float _xZoomFactor)
{
    MTH4D_tdstMatrix* p_stMatrix;

    if (MTH_M_bEqualWithEpsilon(_xZoomFactor, 1.0f, 0.0001f))
        return;

    p_stMatrix = &_hTransform->stTransformMatrix;
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Zoom;
        p_stMatrix->stCol_0.xX = p_stMatrix->stCol_1.xY = p_stMatrix->stCol_2.xZ = _xZoomFactor;
        MTH4D_vSetVector(&_hTransform->stScaleVector, _xZoomFactor, _xZoomFactor, _xZoomFactor, 1.0f);
        break;
    case MAT_eTransform_Rotation:
        _hTransform->eType = MAT_eTransform_RotationZoom;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH3D_M_vMulScalarVector(&_hTransform->stScaleVector, _xZoomFactor, &_hTransform->stScaleVector);
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _xZoomFactor, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _xZoomFactor, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _xZoomFactor, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        p_stMatrix->stCol_0.xX = MTH_M_xMul(_xZoomFactor, p_stMatrix->stCol_0.xX);
        p_stMatrix->stCol_1.xY = MTH_M_xMul(_xZoomFactor, p_stMatrix->stCol_1.xY);
        p_stMatrix->stCol_2.xZ = MTH_M_xMul(_xZoomFactor, p_stMatrix->stCol_2.xZ);
        MTH3D_M_vMulScalarVector(&_hTransform->stScaleVector, _xZoomFactor, &_hTransform->stScaleVector);
        break;
    }
}
