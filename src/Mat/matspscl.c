#include "CPA_std.h"
#define OPTIMIZED_FOR_PC_FLOATS_WITH_ASM
#include "Mat/MatPriv.h"
#undef OPTIMIZED_FOR_PC_FLOATS_WITH_ASM

extern unsigned char Erm_fn_ucInitErrMsg(void);

void FUN_00524360(void)
{
    if (g_ucMATModuleId == 0xFF)
        g_ucMATModuleId = Erm_fn_ucInitErrMsg();
}

/* 0x00524380 */
void MAT_fn_vSetIdentity(MAT_tdstTransformation* _hTransform)
{
    _hTransform->eType = MAT_eTransform_Identity;
    _hTransform->stTransformMatrix.stCol_0.xX = 1.0f; _hTransform->stTransformMatrix.stCol_0.xY = 0.0f; _hTransform->stTransformMatrix.stCol_0.xZ = 0.0f; _hTransform->stTransformMatrix.stCol_0.xW = 0.0f; _hTransform->stTransformMatrix.stCol_1.xX = 0.0f; _hTransform->stTransformMatrix.stCol_1.xY = 1.0f; _hTransform->stTransformMatrix.stCol_1.xZ = 0.0f; _hTransform->stTransformMatrix.stCol_1.xW = 0.0f; _hTransform->stTransformMatrix.stCol_2.xX = 0.0f; _hTransform->stTransformMatrix.stCol_2.xY = 0.0f; _hTransform->stTransformMatrix.stCol_2.xZ = 1.0f; _hTransform->stTransformMatrix.stCol_2.xW = 0.0f; _hTransform->stTransformMatrix.stCol_3.xX = 0.0f; _hTransform->stTransformMatrix.stCol_3.xY = 0.0f; _hTransform->stTransformMatrix.stCol_3.xZ = 0.0f; _hTransform->stTransformMatrix.stCol_3.xW = 1.0f;
    _hTransform->stScaleVector.xX = 1.0f; _hTransform->stScaleVector.xY = 1.0f; _hTransform->stScaleVector.xZ = 1.0f; _hTransform->stScaleVector.xW = 1.0f;
}

void MAT_fn_vScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale)
{
    MTH4D_tdstMatrix* p_stMatrix;

    if (MTH_M_bEqualWithEpsilon(_p_stScale->xX, _p_stScale->xY, 0.0001f) && MTH_M_bEqualWithEpsilon(_p_stScale->xX, _p_stScale->xZ, 0.0001f))
    {
        MAT_fn_vZoom(_hTransform, _p_stScale->xX);
        return;
    }

    p_stMatrix = &_hTransform->stTransformMatrix;
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        _hTransform->eType = MAT_eTransform_Scale;
        p_stMatrix->stCol_0.xX = _p_stScale->xX;
        p_stMatrix->stCol_1.xY = _p_stScale->xY;
        p_stMatrix->stCol_2.xZ = _p_stScale->xZ;
        MTH3D_M_vCopyVector(&_hTransform->stScaleVector, _p_stScale);
        break;
    case MAT_eTransform_Zoom:
        _hTransform->eType = MAT_eTransform_Scale;
    case MAT_eTransform_Scale:
        p_stMatrix->stCol_0.xX *= _p_stScale->xX;
        p_stMatrix->stCol_1.xY *= _p_stScale->xY;
        p_stMatrix->stCol_2.xZ *= _p_stScale->xZ;
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
        _hTransform->eType = MAT_eTransform_RotationScale;
    case MAT_eTransform_RotationScale:
        MTH3D_M_vScaleVectorASM((MTH3D_tdstVector*)&_hTransform->stScaleVector, (MTH3D_tdstVector*)&_hTransform->stScaleVector, _p_stScale);
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _p_stScale->xX, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _p_stScale->xY, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _p_stScale->xZ, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        break;
    }
}

void MAT_fn_vSetZoom(MAT_tdstTransformation* _hTransform, float _xZoomFactor)
{
    MTH4D_tdstMatrix* p_stMatrix;
    MTH4D_tdstMatrix TmpMat;

    if (MTH_M_bEqualWithEpsilon(_xZoomFactor, 1.0f, 0.0001f))
    {
        MAT_fn_vRemoveScale(_hTransform, _hTransform);
        return;
    }

    p_stMatrix = &_hTransform->stTransformMatrix;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Scale:
        _hTransform->eType = MAT_eTransform_Zoom;
    case MAT_eTransform_Zoom:
        p_stMatrix->stCol_0.xX = p_stMatrix->stCol_1.xY = p_stMatrix->stCol_2.xZ = _xZoomFactor;
        MTH4D_vSetVector(&_hTransform->stScaleVector, _xZoomFactor, _xZoomFactor, _xZoomFactor, 1.0f);
        break;
    case MAT_eTransform_Rotation:
        _hTransform->eType = MAT_eTransform_RotationZoom;
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _xZoomFactor, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _xZoomFactor, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _xZoomFactor, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MTH4D_vSetVector(&_hTransform->stScaleVector, _xZoomFactor, _xZoomFactor, _xZoomFactor, 1.0f);
        break;
    case MAT_eTransform_RotationScale:
        _hTransform->eType = MAT_eTransform_RotationZoom;
    case MAT_eTransform_RotationZoom:
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _xZoomFactor / _hTransform->stScaleVector.xX, &p_stMatrix->stCol_0);
        { float x = _hTransform->stScaleVector.xY; x = _xZoomFactor / x; MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, x, &p_stMatrix->stCol_1); }
        { float x = _hTransform->stScaleVector.xZ; x = _xZoomFactor / x; MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, x, &p_stMatrix->stCol_2); }
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MTH4D_vSetVector(&_hTransform->stScaleVector, _xZoomFactor, _xZoomFactor, _xZoomFactor, 1.0f);
        break;
    case MAT_eTransform_ComplexRotationScale:
        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH4D_vCopyRotationMatrix(p_stMatrix, &TmpMat);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _xZoomFactor, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _xZoomFactor, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _xZoomFactor, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MTH4D_vSetVector(&_hTransform->stScaleVector, _xZoomFactor, _xZoomFactor, _xZoomFactor, 1.0f);
        _hTransform->eType = MAT_eTransform_RotationZoom;
        break;
    }
}

void MAT_fn_vSetScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale)
{
    MTH4D_tdstMatrix* p_stMatrix;
    MTH4D_tdstMatrix TmpMat;

    if (MTH_M_bEqualWithEpsilon(_p_stScale->xX, _p_stScale->xY, 0.0001f) && MTH_M_bEqualWithEpsilon(_p_stScale->xX, _p_stScale->xZ, 0.0001f))
    {
        MAT_fn_vSetZoom(_hTransform, _p_stScale->xX);
        return;
    }

    p_stMatrix = &_hTransform->stTransformMatrix;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
        _hTransform->eType = MAT_eTransform_Scale;
    case MAT_eTransform_Scale:
        p_stMatrix->stCol_0.xX = _p_stScale->xX;
        p_stMatrix->stCol_1.xY = _p_stScale->xY;
        p_stMatrix->stCol_2.xZ = _p_stScale->xZ;
        MTH3D_M_vCopyVector(&_hTransform->stScaleVector, _p_stScale);
        break;
    case MAT_eTransform_Rotation:
        _hTransform->eType = MAT_eTransform_RotationScale;
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _p_stScale->xX, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _p_stScale->xY, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _p_stScale->xZ, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MTH3D_M_vCopyVector(&_hTransform->stScaleVector, _p_stScale);
        break;
    case MAT_eTransform_RotationZoom:
        _hTransform->eType = MAT_eTransform_RotationScale;
    case MAT_eTransform_RotationScale:
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _p_stScale->xX / _hTransform->stScaleVector.xX, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _p_stScale->xY / _hTransform->stScaleVector.xY, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _p_stScale->xZ / _hTransform->stScaleVector.xZ, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MTH3D_M_vCopyVector(&_hTransform->stScaleVector, _p_stScale);
        break;
    case MAT_eTransform_ComplexRotationScale:
        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH4D_vCopyRotationMatrix(p_stMatrix, &TmpMat);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_0, _p_stScale->xX, &p_stMatrix->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_1, _p_stScale->xY, &p_stMatrix->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrix->stCol_2, _p_stScale->xZ, &p_stMatrix->stCol_2);
        p_stMatrix->stCol_0.xW = p_stMatrix->stCol_1.xW = p_stMatrix->stCol_2.xW = 0.0f;
        MTH3D_M_vCopyVector(&_hTransform->stScaleVector, _p_stScale);
        _hTransform->eType = MAT_eTransform_RotationScale;
        break;
    }
}

void MAT_fn_vRemoveScale(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hSource)
{
    float xScale;
    MTH4D_tdstMatrix* p_stMatrix;
    MTH4D_tdstMatrix TmpMat;

    switch (_hSource->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Rotation:
        if (_hDest != _hSource)
            *_hDest = *_hSource;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        _hDest->eType = MAT_eTransform_Translation;
        MAT_vSetIdentityRotation(_hDest);
        MTH4D_vCopyVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        _hDest->eType = MAT_eTransform_Rotation;
        MTH4D_vMulScalarVector(&_hDest->stTransformMatrix.stCol_0, 1.0f / _hSource->stScaleVector.xX, &_hSource->stTransformMatrix.stCol_0);
        xScale = _hSource->stScaleVector.xY;
        MTH4D_vMulScalarVector(&_hDest->stTransformMatrix.stCol_1, MTH_M_xInv(xScale), &_hSource->stTransformMatrix.stCol_1);
        xScale = _hSource->stScaleVector.xZ;
        MTH4D_vMulScalarVector(&_hDest->stTransformMatrix.stCol_2, MTH_M_xInv(xScale), &_hSource->stTransformMatrix.stCol_2);
        MTH4D_vCopyVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        _hDest->stTransformMatrix.stCol_0.xW = _hDest->stTransformMatrix.stCol_1.xW = _hDest->stTransformMatrix.stCol_2.xW = 0.0f;
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_ComplexRotationScale:
        p_stMatrix = &_hDest->stTransformMatrix;
        MAT_vQuatToMatrix(&TmpMat, &_hDest->stScaleVector);
        MTH4D_vCopyRotationMatrix(p_stMatrix, &TmpMat);
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        _hDest->eType = MAT_eTransform_Rotation;
        break;
    }
}

void MAT_fn_vGetScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScaleVector)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Rotation:
        _p_stScaleVector->xX = 1.0f; _p_stScaleVector->xY = 1.0f; _p_stScaleVector->xZ = 1.0f;
        break;

    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH3D_M_vCopyVector(_p_stScaleVector, &_hTransform->stScaleVector);
        break;

    }
}

float MAT_fn_xGetMaxScale(MAT_tdstTransformation* _hTransform)
{
    float xMax;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Rotation:
        return 1.0f;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_RotationZoom:
        return _hTransform->stScaleVector.xX;
    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationScale:
        xMax = (_hTransform->stScaleVector.xY < _hTransform->stScaleVector.xX) ? _hTransform->stScaleVector.xX : _hTransform->stScaleVector.xY;
        return MTH_M_xMax(xMax, _hTransform->stScaleVector.xZ);
    case MAT_eTransform_ComplexRotationScale:
        xMax = MTH_M_xMax(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_0), MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_1));
        xMax = MTH_M_xMax(xMax, MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_2));
        return MTH_M_xQuickSqrt(xMax) * 1.4142135f;
    }
    return 0.0f;
}

float MAT_fn_xGetXScale(MAT_tdstTransformation* _hTransform)
{
    float xScale;

    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Rotation:
        xScale = 1.0f;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        xScale = _hTransform->stScaleVector.xX;
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        {
            float x0 = _hTransform->stTransformMatrix.stCol_0.xX;
            float x1 = _hTransform->stTransformMatrix.stCol_1.xX;
            float x2 = _hTransform->stTransformMatrix.stCol_2.xX;
            xScale = (float)sqrt(x0 * x0 + x1 * x1 + x2 * x2);
        }
        break;
    default:
        xScale = 0.0f;
    }

    return xScale;
}
