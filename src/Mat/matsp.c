#include "CPA_std.h"
#define OPTIMIZED_FOR_PC_FLOATS_WITH_ASM
#include "Mat/MatPriv.h"
#undef OPTIMIZED_FOR_PC_FLOATS_WITH_ASM

extern void MTH4D_vMulMatrix3DVectorWithoutBuffer(MTH3D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stVector);

static __inline void MTH4D_vMulMatrix3DVector(MTH3D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stVector)
{
    if (_p_stVector == _p_stDest)
    {
        MTH3D_tdstVector stBuffer;

        MTH3D_M_vCopyVector(&stBuffer, _p_stVector);
        MTH4D_vMulMatrix3DVectorWithoutBuffer(_p_stDest, _p_stMatrix, &stBuffer);
    }
    else
        MTH4D_vMulMatrix3DVectorWithoutBuffer(_p_stDest, _p_stMatrix, _p_stVector);
}

static __inline void MTH4D_vMulMatrix3DVectorInline(MTH3D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stVector)
{
    _p_stDest->xX = MTH_M_xMulAddMulAddMul(_p_stMatrix->stCol_0.xX, _p_stVector->xX, _p_stMatrix->stCol_1.xX, _p_stVector->xY, _p_stMatrix->stCol_2.xX, _p_stVector->xZ);
    _p_stDest->xY = MTH_M_xMulAddMulAddMul(_p_stMatrix->stCol_0.xY, _p_stVector->xX, _p_stMatrix->stCol_1.xY, _p_stVector->xY, _p_stMatrix->stCol_2.xY, _p_stVector->xZ);
    _p_stDest->xZ = MTH_M_xMulAddMulAddMul(_p_stMatrix->stCol_0.xZ, _p_stVector->xX, _p_stMatrix->stCol_1.xZ, _p_stVector->xY, _p_stMatrix->stCol_2.xZ, _p_stVector->xZ);
}

static __inline void MTH4D_vMulMatrix3DVectorAllInline(MTH3D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stVector)
{
    if (_p_stVector == _p_stDest)
    {
        MTH3D_tdstVector stBuffer;

        MTH3D_M_vCopyVector(&stBuffer, _p_stVector);
        MTH4D_vMulMatrix3DVectorInline(_p_stDest, _p_stMatrix, &stBuffer);
    }
    else
        MTH4D_vMulMatrix3DVectorInline(_p_stDest, _p_stMatrix, _p_stVector);
}

static __inline void MTH4D_vInvertTranslation(MTH4D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH4D_tdstVector* _p_stVector)
{
    MTH4D_vNegVector(_p_stDest, _p_stVector);
    MTH4D_vMulMatrixVector(_p_stDest, _p_stMatrix, _p_stDest);
}

static __inline void MTH4D_vScaleRotation(MTH4D_tdstMatrix* _p_stDest, MTH4D_tdstMatrix* _p_stA, MTH4D_tdstVector* _p_stScale)
{
    MTH4D_vMulScalarVector(&_p_stDest->stCol_0, _p_stScale->xX, &_p_stA->stCol_0);
    MTH4D_vMulScalarVector(&_p_stDest->stCol_1, _p_stScale->xY, &_p_stA->stCol_1);
    MTH4D_vMulScalarVector(&_p_stDest->stCol_2, _p_stScale->xZ, &_p_stA->stCol_2);
    _p_stDest->stCol_3 = _p_stA->stCol_3;
    _p_stDest->stCol_0.xW = _p_stDest->stCol_1.xW = _p_stDest->stCol_2.xW = 0.0f;
}

static __inline void MTH4D_vScaleVector(MTH4D_tdstVector* _p_stDest, MTH4D_tdstVector* _p_stA, MTH4D_tdstVector* _p_stB)
{
    MTH3D_M_vScaleVectorORG(_p_stDest, _p_stA, _p_stB);
    _p_stDest->xW = 1.0f;
}

void MAT_fn_vApplyOnVertex(MTH3D_tdstVector* _p_stDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stSource)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
        if (_p_stDest != _p_stSource)
            MTH3D_M_vCopyVector(_p_stDest, _p_stSource);
        break;
    case MAT_eTransform_Translation:
        MTH3D_M_vAddVectorASM(_p_stDest, (MTH3D_tdstVector*)&_hTransform->stTransformMatrix.stCol_3, _p_stSource);
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH3D_M_vScaleVectorASM(_p_stDest, _p_stSource, (MTH3D_tdstVector*)&_hTransform->stScaleVector);
        MTH3D_M_vAddVectorASM(_p_stDest, (MTH3D_tdstVector*)&_hTransform->stTransformMatrix.stCol_3, _p_stDest);
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_vMulMatrixVertexASM(_p_stDest, &_hTransform->stTransformMatrix, _p_stSource);
        break;
    }
}

void MAT_fn_vApplyOnVector(MTH3D_tdstVector* _p_stDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stSource)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
        if (_p_stDest != _p_stSource)
            MTH3D_M_vCopyVector(_p_stDest, _p_stSource);
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH3D_M_vScaleVectorASM(_p_stDest, _p_stSource, (MTH3D_tdstVector*)&_hTransform->stScaleVector);
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        MTH4D_vMulMatrix3DVectorAllInline(_p_stDest, &_hTransform->stTransformMatrix, _p_stSource);
        break;
    }
}

void MAT_fn_vRotateVector(MTH3D_tdstVector* _p_stDest, MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stSource)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (_p_stDest != _p_stSource)
            MTH3D_M_vCopyVector(_p_stDest, _p_stSource);
        break;
    case MAT_eTransform_Rotation:
        MTH4D_vMulMatrix3DVector(_p_stDest, &_hTransform->stTransformMatrix, _p_stSource);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    {
        MAT_tdstTransformation stTemp;

        MAT_fn_vRemoveScale(&stTemp, _hTransform);
        MTH4D_vMulMatrix3DVector(_p_stDest, &stTemp.stTransformMatrix, _p_stSource);
        break;
    }
    case MAT_eTransform_ComplexRotationScale:
    {
        MTH4D_tdstMatrix TmpMat;

        MAT_vQuatToMatrix(&TmpMat, &_hTransform->stScaleVector);
        MTH4D_vMulMatrix3DVectorAllInline(_p_stDest, &TmpMat, _p_stSource);
        break;
    }
    }
}

static __inline void MTH4D_fn_vMulMatrixVertexWithoutBuffer(MTH4D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH4D_tdstVector* _p_stVertex)
{
    _p_stDest->xX = MTH_M_xAdd(MTH_M_xMul(_p_stMatrix->stCol_0.xX, _p_stVertex->xX), MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xX, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xX, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xX, _p_stVertex->xW)));
    _p_stDest->xY = MTH_M_xAdd(MTH_M_xMul(_p_stMatrix->stCol_0.xY, _p_stVertex->xX), MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xY, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xY, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xY, _p_stVertex->xW)));
    _p_stDest->xZ = MTH_M_xAdd(MTH_M_xMul(_p_stMatrix->stCol_0.xZ, _p_stVertex->xX), MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xZ, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xZ, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xZ, _p_stVertex->xW)));
    _p_stDest->xW = MTH_M_xAdd(MTH_M_xMul(_p_stMatrix->stCol_0.xW, _p_stVertex->xX), MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_1.xW, _p_stVertex->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xW, _p_stVertex->xZ), MTH_M_xMul(_p_stMatrix->stCol_3.xW, _p_stVertex->xW)));
}

static __inline void MTH4D_vMulMatrixVertex(MTH4D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH4D_tdstVector* _p_stVertex)
{
    if (_p_stVertex == _p_stDest)
    {
        MTH4D_tdstVector stBuffer;

        stBuffer = *_p_stVertex;
        MTH4D_fn_vMulMatrixVertexWithoutBuffer(_p_stDest, _p_stMatrix, &stBuffer);
    }
    else
        MTH4D_fn_vMulMatrixVertexWithoutBuffer(_p_stDest, _p_stMatrix, _p_stVertex);
}

static __inline unsigned char MAT_bEqualScale(MTH4D_tdstVector* _p_stScale)
{
    return MTH_M_bEqualWithEpsilon(_p_stScale->xX, _p_stScale->xY, 0.0001f) && MTH_M_bEqualWithEpsilon(_p_stScale->xX, _p_stScale->xZ, 0.0001f);
}

static __inline void MTH4D_vCopyRotation(MTH4D_tdstMatrix* _p_stDest, MTH4D_tdstMatrix* _p_stSource)
{
    MTH4D_vCopyRotationMatrix(_p_stDest, _p_stSource);
}

static __inline void MTH4D_vAddVector(MTH4D_tdstVector* _p_stDest, MTH4D_tdstVector* _p_stA, MTH4D_tdstVector* _p_stB)
{
    MTH3D_M_vAddVectorORG(_p_stDest, _p_stA, _p_stB);
    _p_stDest->xW = 1.0f;
}

static __inline void FUN_00524f60(MTH4D_tdstMatrix* _p_stDest, MTH4D_tdstMatrix* _p_stA)
{
    float xDet;

    _p_stDest->stCol_0.xX = MTH_M_xMulSubMul(_p_stA->stCol_1.xY, _p_stA->stCol_2.xZ, _p_stA->stCol_1.xZ, _p_stA->stCol_2.xY);
    xDet = MTH_M_xMul(_p_stA->stCol_0.xX, _p_stDest->stCol_0.xX);
    _p_stDest->stCol_1.xX = MTH_M_xMulSubMul(_p_stA->stCol_1.xZ, _p_stA->stCol_2.xX, _p_stA->stCol_1.xX, _p_stA->stCol_2.xZ);
    xDet = MTH_M_xAdd(xDet, MTH_M_xMul(_p_stA->stCol_0.xY, _p_stDest->stCol_1.xX));
    _p_stDest->stCol_2.xX = MTH_M_xMulSubMul(_p_stA->stCol_1.xX, _p_stA->stCol_2.xY, _p_stA->stCol_1.xY, _p_stA->stCol_2.xX);
    xDet = MTH_M_xAdd(xDet, MTH_M_xMul(_p_stA->stCol_0.xZ, _p_stDest->stCol_2.xX));
    _p_stDest->stCol_0.xY = MTH_M_xMulSubMul(_p_stA->stCol_0.xZ, _p_stA->stCol_2.xY, _p_stA->stCol_0.xY, _p_stA->stCol_2.xZ);
    xDet = MTH_M_xInv(xDet);
    _p_stDest->stCol_0.xZ = MTH_M_xMulSubMul(_p_stA->stCol_0.xY, _p_stA->stCol_1.xZ, _p_stA->stCol_0.xZ, _p_stA->stCol_1.xY);
    _p_stDest->stCol_1.xY = MTH_M_xMulSubMul(_p_stA->stCol_0.xX, _p_stA->stCol_2.xZ, _p_stA->stCol_0.xZ, _p_stA->stCol_2.xX);
    _p_stDest->stCol_1.xZ = MTH_M_xMulSubMul(_p_stA->stCol_0.xZ, _p_stA->stCol_1.xX, _p_stA->stCol_0.xX, _p_stA->stCol_1.xZ);
    _p_stDest->stCol_2.xY = MTH_M_xMulSubMul(_p_stA->stCol_0.xY, _p_stA->stCol_2.xX, _p_stA->stCol_0.xX, _p_stA->stCol_2.xY);
    _p_stDest->stCol_2.xZ = MTH_M_xMulSubMul(_p_stA->stCol_0.xX, _p_stA->stCol_1.xY, _p_stA->stCol_0.xY, _p_stA->stCol_1.xX);
    MTH4D_vMulScalarVector(&_p_stDest->stCol_0, xDet, &_p_stDest->stCol_0);
    MTH4D_vMulScalarVector(&_p_stDest->stCol_1, xDet, &_p_stDest->stCol_1);
    MTH4D_vMulScalarVector(&_p_stDest->stCol_2, xDet, &_p_stDest->stCol_2);
    _p_stDest->stCol_0.xW = _p_stDest->stCol_1.xW = _p_stDest->stCol_2.xW = 0.0f;
    MTH4D_vNegVector(&_p_stDest->stCol_3, &_p_stA->stCol_3);
    MTH4D_vMulMatrixVector(&_p_stDest->stCol_3, _p_stDest, &_p_stDest->stCol_3);
}

void MAT_fn_vInvert(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hSource)
{
    MTH4D_tdstMatrix* p_stMatrixDest;
    MTH4D_tdstVector* p_stVec;
    MTH4D_tdstVector* p_stScale;
    float xZoom;
    MTH4D_tdstVector stScale;
    float xQX;
    float xQY;
    float xQZ;
    float xQW;

    switch (_hSource->eType)
    {
    case MAT_eTransform_Identity:
        if (_hDest != _hSource)
            MAT_fn_vSetIdentity(_hDest);
        break;
    case MAT_eTransform_Translation:
        if (_hDest != _hSource)
        {
            MAT_fn_vSetIdentity(_hDest);
            _hDest->eType = MAT_eTransform_Translation;
        }
        MTH4D_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (_hDest != _hSource)
            *_hDest = *_hSource;
        _hDest->stScaleVector.xX = _hDest->stTransformMatrix.stCol_0.xX = 1.0f / _hSource->stTransformMatrix.stCol_0.xX;
        xZoom = _hSource->stTransformMatrix.stCol_1.xY;
        _hDest->stScaleVector.xY = _hDest->stTransformMatrix.stCol_1.xY = MTH_M_xInv(xZoom);
        xZoom = _hSource->stTransformMatrix.stCol_2.xZ;
        _hDest->stScaleVector.xZ = _hDest->stTransformMatrix.stCol_2.xZ = MTH_M_xInv(xZoom);
        MTH4D_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        p_stScale = &_hDest->stScaleVector;
        MTH4D_vScaleVector(p_stVec, p_stScale, &_hDest->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_Rotation:
        p_stMatrixDest = &_hDest->stTransformMatrix;
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        _hDest->eType = MAT_eTransform_Rotation;
        MTH4D_vInvertRotationMatrix(p_stMatrixDest, &_hSource->stTransformMatrix);
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, p_stMatrixDest, p_stVec);
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_RotationZoom:
        p_stMatrixDest = &_hDest->stTransformMatrix;
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        _hDest->eType = MAT_eTransform_RotationZoom;
        MTH4D_vInvertRotationMatrix(p_stMatrixDest, &_hSource->stTransformMatrix);
        xZoom = _hSource->stScaleVector.xX;
        xZoom = MTH_M_xInv(MTH_M_xSqr(xZoom));
        MTH4D_vMulScalarVector(&p_stMatrixDest->stCol_0, xZoom, &p_stMatrixDest->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrixDest->stCol_1, xZoom, &p_stMatrixDest->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrixDest->stCol_2, xZoom, &p_stMatrixDest->stCol_2);
        p_stMatrixDest->stCol_0.xW = p_stMatrixDest->stCol_1.xW = p_stMatrixDest->stCol_2.xW = 0.0f;
        xZoom = MTH_M_xInv(_hSource->stScaleVector.xX);
        MTH4D_vSetVector(&_hDest->stScaleVector, xZoom, xZoom, xZoom, 1.0f);
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, p_stMatrixDest, p_stVec);
        break;
    case MAT_eTransform_RotationScale:
        MAT_fn_vInvertRotation(_hDest, _hSource);
        MAT_fn_v_MatrixToQuat(&_hDest->stTransformMatrix, &xQX, &xQY, &xQZ, &xQW);
        _hDest->eType = MAT_eTransform_ComplexRotationScale;
        stScale.xX = MTH_M_xInv(MTH_M_xSqr(_hSource->stScaleVector.xX));
        stScale.xY = MTH_M_xInv(MTH_M_xSqr(_hSource->stScaleVector.xY));
        stScale.xZ = MTH_M_xInv(MTH_M_xSqr(_hSource->stScaleVector.xZ));
        MTH4D_vScaleRotation(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix, &stScale);
        MTH4D_vInvertRotationMatrix(&_hDest->stTransformMatrix, &_hDest->stTransformMatrix);
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, &_hDest->stTransformMatrix, p_stVec);
        MTH4D_vSetVector(&_hDest->stScaleVector, xQX, xQY, xQZ, xQW);
        break;
    case MAT_eTransform_ComplexRotationScale:
        _hDest->eType = MAT_eTransform_ComplexRotationScale;
        FUN_00524f60(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix);
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, &_hDest->stTransformMatrix, p_stVec);
        break;
    }
}

void MAT_fn_vFastInvert(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hSource)
{
    MTH4D_tdstMatrix* p_stMatrixDest;
    MTH4D_tdstVector* p_stVec;
    float xZoom;
    MTH4D_tdstVector stScale;

    switch (_hSource->eType)
    {
    case MAT_eTransform_Identity:
        if (_hDest != _hSource)
            MAT_fn_vSetIdentity(_hDest);
        break;
    case MAT_eTransform_Translation:
        if (_hDest != _hSource)
        {
            MAT_fn_vSetIdentity(_hDest);
            _hDest->eType = MAT_eTransform_Translation;
        }
        MTH4D_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (_hDest != _hSource)
            *_hDest = *_hSource;
        _hDest->stScaleVector.xX = _hDest->stTransformMatrix.stCol_0.xX = 1.0f / _hSource->stTransformMatrix.stCol_0.xX;
        _hDest->stScaleVector.xY = _hDest->stTransformMatrix.stCol_1.xY = MTH_M_xInv(_hSource->stTransformMatrix.stCol_1.xY);
        _hDest->stScaleVector.xZ = _hDest->stTransformMatrix.stCol_2.xZ = MTH_M_xInv(_hSource->stTransformMatrix.stCol_2.xZ);
        MTH4D_vNegVector(&_hDest->stTransformMatrix.stCol_3, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vScaleVector(&_hDest->stTransformMatrix.stCol_3, &_hDest->stTransformMatrix.stCol_3, &_hDest->stScaleVector);
        break;
    case MAT_eTransform_Rotation:
        p_stMatrixDest = &_hDest->stTransformMatrix;
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        _hDest->eType = MAT_eTransform_Rotation;
        MTH4D_vInvertRotationMatrix(p_stMatrixDest, &_hSource->stTransformMatrix);
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, p_stMatrixDest, p_stVec);
        MTH4D_vSetVector(&_hDest->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_RotationZoom:
        p_stMatrixDest = &_hDest->stTransformMatrix;
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        _hDest->eType = MAT_eTransform_RotationZoom;
        MTH4D_vInvertRotationMatrix(p_stMatrixDest, &_hSource->stTransformMatrix);
        xZoom = _hSource->stScaleVector.xX;
        xZoom = MTH_M_xInv(MTH_M_xSqr(xZoom));
        MTH4D_vMulScalarVector(&p_stMatrixDest->stCol_0, xZoom, &p_stMatrixDest->stCol_0);
        MTH4D_vMulScalarVector(&p_stMatrixDest->stCol_1, xZoom, &p_stMatrixDest->stCol_1);
        MTH4D_vMulScalarVector(&p_stMatrixDest->stCol_2, xZoom, &p_stMatrixDest->stCol_2);
        p_stMatrixDest->stCol_0.xW = p_stMatrixDest->stCol_1.xW = p_stMatrixDest->stCol_2.xW = 0.0f;
        xZoom = MTH_M_xInv(_hSource->stScaleVector.xX);
        MTH4D_vSetVector(&_hDest->stScaleVector, xZoom, xZoom, xZoom, 1.0f);
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, p_stMatrixDest, p_stVec);
        break;
    case MAT_eTransform_RotationScale:
        _hDest->eType = MAT_eTransform_ComplexRotationScale;
        stScale.xX = MTH_M_xInv(MTH_M_xSqr(_hSource->stScaleVector.xX));
        stScale.xY = MTH_M_xInv(MTH_M_xSqr(_hSource->stScaleVector.xY));
        stScale.xZ = MTH_M_xInv(MTH_M_xSqr(_hSource->stScaleVector.xZ));
        MTH4D_vScaleRotation(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix, &stScale);
        MTH4D_vInvertRotationMatrix(&_hDest->stTransformMatrix, &_hDest->stTransformMatrix);
        p_stVec = &_hDest->stTransformMatrix.stCol_3;
        MTH4D_vNegVector(p_stVec, &_hSource->stTransformMatrix.stCol_3);
        MTH4D_vMulMatrixVector(p_stVec, &_hDest->stTransformMatrix, p_stVec);
        break;
    case MAT_eTransform_ComplexRotationScale:
        _hDest->eType = MAT_eTransform_ComplexRotationScale;
        FUN_00524f60(&_hDest->stTransformMatrix, &_hSource->stTransformMatrix);
        MTH4D_vInvertTranslation(&_hDest->stTransformMatrix.stCol_3, &_hDest->stTransformMatrix, &_hSource->stTransformMatrix.stCol_3);
        break;
    }
}

void MAT_fn_vCompose(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hA, MAT_tdstTransformation* _hB)
{
    MAT_tdstTransformation* hResult;
    unsigned char bComposeMatrixes;
    unsigned char bComposeTranslations;
    unsigned char bTestScale;
    MAT_tdstTransformation stTemp;
    static unsigned int uiSimplification;
    static unsigned int uiTotal;

    if (_hA->eType == MAT_eTransform_Identity)
    {
        *_hDest = *_hB;
        return;
    }

    if (_hB->eType == MAT_eTransform_Identity)
    {
        *_hDest = *_hA;
        return;
    }

    if (_hDest == _hA || _hDest == _hB)
    {
        stTemp.eType = MAT_eTransform_Identity;
        hResult = &stTemp;
    }
    else
        hResult = _hDest;

    bComposeMatrixes = 0;
    bComposeTranslations = 0;
    bTestScale = 0;

    switch (_hA->eType)
    {
    case MAT_eTransform_Translation:
        hResult->eType = _hB->eType;
        MTH4D_vAddVector(&hResult->stTransformMatrix.stCol_3, &_hA->stTransformMatrix.stCol_3, &_hB->stTransformMatrix.stCol_3);
        MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hB->stTransformMatrix);
        hResult->stScaleVector = _hB->stScaleVector;
        break;

    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
        bComposeTranslations = 1;
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Rotation:
            hResult->eType = _hA->eType;
            bComposeMatrixes = 1;
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Zoom:
        case MAT_eTransform_RotationZoom:
            hResult->eType = MAT_eTransform_RotationZoom;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationScale:
            hResult->eType = MAT_eTransform_RotationScale;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            hResult->stScaleVector = _hB->stScaleVector;
            break;
        }
        break;

    case MAT_eTransform_Zoom:
        bComposeTranslations = 1;
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Rotation:
            hResult->eType = MAT_eTransform_RotationZoom;
            bComposeMatrixes = 1;
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
            bTestScale = 1;
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = _hB->eType;
            bComposeMatrixes = 1;
            hResult->stScaleVector = _hB->stScaleVector;
            break;
        }
        break;

    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        bComposeTranslations = 1;
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
            hResult->eType = _hA->eType;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        case MAT_eTransform_Rotation:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
            bTestScale = 1;
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            hResult->stScaleVector = _hB->stScaleVector;
            break;
        }
        break;
    }

    if (bComposeMatrixes)
        MTH4D_vMulMatrixMatrix(&hResult->stTransformMatrix, &_hA->stTransformMatrix, &_hB->stTransformMatrix);
    else if (bComposeTranslations)
    {
        MTH4D_vMulMatrixVertex(&hResult->stTransformMatrix.stCol_3, &_hA->stTransformMatrix, &_hB->stTransformMatrix.stCol_3);
        hResult->stTransformMatrix.stCol_3.xW = 1.0f;
    }

    if (bTestScale)
    {
        uiTotal++;
        switch (hResult->eType)
        {
        case MAT_eTransform_Scale:
            if (!MAT_bEqualScale(&hResult->stScaleVector))
                break;
            hResult->eType = MAT_eTransform_Zoom;
            uiSimplification++;
        case MAT_eTransform_Zoom:
            if (MTH_M_bEqualWithEpsilon(hResult->stScaleVector.xX, 1.0f, 0.0001f))
            {
                hResult->eType = MAT_eTransform_Translation;
                uiSimplification++;
            }
            break;
        case MAT_eTransform_RotationScale:
            if (!MAT_bEqualScale(&hResult->stScaleVector))
                break;
            hResult->eType = MAT_eTransform_RotationZoom;
            uiSimplification++;
        case MAT_eTransform_RotationZoom:
            if (MTH_M_bEqualWithEpsilon(hResult->stScaleVector.xX, 1.0f, 0.0001f))
            {
                uiSimplification++;
                hResult->eType = MAT_eTransform_Rotation;
            }
            break;
        }
    }

    if (_hDest != hResult)
        *_hDest = *hResult;
}

void MAT_fn_vComposeWithoutTranslation(MAT_tdstTransformation* _hDest, MAT_tdstTransformation* _hA, MAT_tdstTransformation* _hB)
{
    MAT_tdstTransformation* hResult;
    unsigned char bComposeMatrixes;
    unsigned char bTestScale;
    MAT_tdstTransformation stTemp;
    MTH4D_tdstVector* p_stS;
    static unsigned int uiSimplification;
    static unsigned int uiTotal;

    if (_hA->eType == MAT_eTransform_Identity || _hA->eType == MAT_eTransform_Translation)
    {
        if (_hDest != _hB)
            *_hDest = *_hB;
        return;
    }

    if (_hB->eType == MAT_eTransform_Identity)
    {
        if (_hDest != _hA)
            *_hDest = *_hA;
        return;
    }

    if (_hDest == _hA || _hDest == _hB)
    {
        stTemp.eType = MAT_eTransform_Identity;
        hResult = &stTemp;
    }
    else
        hResult = _hDest;

    MTH4D_vSetVector(&hResult->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
    bComposeMatrixes = 0;
    bTestScale = 0;

    switch (_hA->eType)
    {
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Rotation:
            hResult->eType = MAT_eTransform_Rotation;
            bComposeMatrixes = 1;
            MTH4D_vSetVector(&hResult->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
            break;
        case MAT_eTransform_Zoom:
            hResult->eType = MAT_eTransform_RotationZoom;
            MTH4D_vScaleRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix, &_hB->stScaleVector);
            p_stS = &_hB->stScaleVector;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, p_stS);
            break;
        case MAT_eTransform_RotationZoom:
            hResult->eType = MAT_eTransform_RotationZoom;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationScale:
            hResult->eType = MAT_eTransform_RotationScale;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            hResult->stScaleVector = _hB->stScaleVector;
            break;
        }
        break;

    case MAT_eTransform_Zoom:
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Rotation:
            hResult->eType = MAT_eTransform_RotationZoom;
            MTH4D_vScaleRotation(&hResult->stTransformMatrix, &_hB->stTransformMatrix, &_hA->stScaleVector);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = _hB->eType;
            MTH4D_vScaleRotation(&hResult->stTransformMatrix, &_hB->stTransformMatrix, &_hA->stScaleVector);
            bTestScale = 1;
            if (_hB->eType != MAT_eTransform_ComplexRotationScale)
                MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        }
        break;

    case MAT_eTransform_Scale:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        switch (_hB->eType)
        {
        case MAT_eTransform_Translation:
            hResult->eType = _hA->eType;
            MTH4D_vCopyRotation(&hResult->stTransformMatrix, &_hA->stTransformMatrix);
            hResult->stScaleVector = _hA->stScaleVector;
            break;
        case MAT_eTransform_Zoom:
        case MAT_eTransform_Scale:
            hResult->eType = _hA->eType;
            bComposeMatrixes = 1;
            bTestScale = 1;
            MTH4D_vScaleVector(&hResult->stScaleVector, &_hA->stScaleVector, &_hB->stScaleVector);
            break;
        case MAT_eTransform_Rotation:
        case MAT_eTransform_RotationZoom:
        case MAT_eTransform_RotationScale:
        case MAT_eTransform_ComplexRotationScale:
            hResult->eType = MAT_eTransform_ComplexRotationScale;
            bComposeMatrixes = 1;
            bTestScale = 1;
            hResult->stScaleVector = _hB->stScaleVector;
            break;
        }
        break;
    }

    if (bComposeMatrixes)
        MTH4D_vMulMatrixMatrix(&hResult->stTransformMatrix, &_hA->stTransformMatrix, &_hB->stTransformMatrix);

    hResult->stTransformMatrix.stCol_3 = _hB->stTransformMatrix.stCol_3;

    if (bTestScale)
    {
        uiTotal++;
        switch (hResult->eType)
        {
        case MAT_eTransform_Scale:
            if (!MAT_bEqualScale(&hResult->stScaleVector))
                break;
            hResult->eType = MAT_eTransform_Zoom;
            uiSimplification++;
        case MAT_eTransform_Zoom:
            if (MTH_M_bEqualWithEpsilon(hResult->stScaleVector.xX, 1.0f, 0.0001f))
            {
                hResult->eType = MAT_eTransform_Translation;
                uiSimplification++;
            }
            break;
        case MAT_eTransform_RotationScale:
            if (!MAT_bEqualScale(&hResult->stScaleVector))
                break;
            hResult->eType = MAT_eTransform_RotationZoom;
            uiSimplification++;
        case MAT_eTransform_RotationZoom:
            if (MTH_M_bEqualWithEpsilon(hResult->stScaleVector.xX, 1.0f, 0.0001f))
            {
                uiSimplification++;
                hResult->eType = MAT_eTransform_Rotation;
            }
            break;
        }
    }

    if (_hDest != hResult)
        *_hDest = *hResult;
}

void MAT_fn_vTranslate(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stTranslation)
{
    switch (_hTransform->eType)
    {
    case MAT_eTransform_Identity:
        _hTransform->eType = MAT_eTransform_Translation;
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
        break;
    case MAT_eTransform_Translation:
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        MTH3D_M_vAddVectorASM((MTH3D_tdstVector*)&_hTransform->stTransformMatrix.stCol_3, (MTH3D_tdstVector*)&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
        break;
    }
}

static __inline void MTH4D_vSetScaleAndGet(MTH4D_tdstVector* _p_stDest, float* _p_xX, float* _p_xY, float* _p_xZ, float _xX, float _xY, float _xZ)
{
    *_p_xX = _xX;
    _p_stDest->xX = *_p_xX;
    *_p_xY = _xY;
    _p_stDest->xY = *_p_xY;
    *_p_xZ = _xZ;
    _p_stDest->xZ = *_p_xZ;
    _p_stDest->xW = 1.0f;
}

static __inline void MTH4D_vSetZoom(MTH4D_tdstVector* _p_stDest, float _xZoom)
{
    _p_stDest->xZ = _p_stDest->xY = _p_stDest->xX = _xZoom;
    _p_stDest->xW = 1.0f;
}

void FUN_00526490(MAT_tdstTransformation* _hTransform)
{
    unsigned char bDiagonal;
    unsigned char bIdentity;
    unsigned char bNullTranslation;
    MTH4D_tdstMatrix* p_stMatrix;
    MTH4D_tdstVector* p_stScale;
    float xSqrX, xSqrY, xSqrZ, xMax;

    p_stMatrix = &_hTransform->stTransformMatrix;
    bDiagonal = MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_0.xY, 0.0001f) && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_0.xZ, 0.0001f)
        && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_1.xX, 0.0001f) && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_1.xZ, 0.0001f)
        && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_2.xX, 0.0001f) && MTH_M_bIsNullWithEpsilon(p_stMatrix->stCol_2.xY, 0.0001f);
    bIdentity = bDiagonal && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_0.xX, 1.0f, 0.0001f) && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_1.xY, 1.0f, 0.0001f)
        && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_2.xZ, 1.0f, 0.0001f);
    bNullTranslation = MTH_M_bEqualZero(p_stMatrix->stCol_3.xX) && MTH_M_bEqualZero(p_stMatrix->stCol_3.xY) && MTH_M_bEqualZero(p_stMatrix->stCol_3.xZ);

    if (bIdentity)
    {
        if (bNullTranslation)
            MAT_fn_vSetIdentity(_hTransform);
        else
        {
            _hTransform->eType = MAT_eTransform_Translation;
            MAT_vSetIdentityRotation(_hTransform);
        }
    }
    else if (bDiagonal)
    {
        if (MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_0.xX, p_stMatrix->stCol_1.xY, 0.0001f) && MTH_M_bEqualWithEpsilon(p_stMatrix->stCol_0.xX, p_stMatrix->stCol_2.xZ, 0.0001f))
        {
            _hTransform->eType = MAT_eTransform_Zoom;
            _hTransform->stScaleVector.xZ = _hTransform->stScaleVector.xY = _hTransform->stScaleVector.xX = p_stMatrix->stCol_0.xX;
            _hTransform->stScaleVector.xW = 1.0f;
        }
        else if (MTH_M_bEqualWithEpsilon(MTH_M_xAbs(p_stMatrix->stCol_0.xX), MTH_M_xAbs(p_stMatrix->stCol_1.xY), 0.0001f) && MTH_M_bEqualWithEpsilon(MTH_M_xAbs(p_stMatrix->stCol_1.xY), MTH_M_xAbs(p_stMatrix->stCol_2.xZ), 0.0001f))
        {
            xMax = MTH_M_xAbs(p_stMatrix->stCol_0.xX);
            if (p_stMatrix->stCol_0.xX * p_stMatrix->stCol_1.xY * p_stMatrix->stCol_2.xZ > 0.0f)
            {
                if (!MTH_M_bEqualWithEpsilon(xMax, 1.0f, 0.0001f))
                {
                    _hTransform->eType = MAT_eTransform_RotationZoom;
                    MTH4D_vSetVector(&_hTransform->stScaleVector, xMax, xMax, xMax, 1.0f);
                }
                else
                {
                    _hTransform->eType = MAT_eTransform_Rotation;
                    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
            else
            {
                _hTransform->eType = MAT_eTransform_Scale;
                MTH4D_vSetVector(&_hTransform->stScaleVector, p_stMatrix->stCol_0.xX, p_stMatrix->stCol_1.xY, p_stMatrix->stCol_2.xZ, 1.0f);
            }
        }
    }
    else
    {
        p_stScale = &_hTransform->stScaleVector;
        MTH4D_vSetScaleAndGet(&_hTransform->stScaleVector, &xSqrX, &xSqrY, &xSqrZ, MTH4D_fn_xSqrVector(&p_stMatrix->stCol_0), MTH4D_fn_xSqrVector(&p_stMatrix->stCol_1), MTH4D_fn_xSqrVector(&p_stMatrix->stCol_2));
        xMax = MTH_M_xMax(xSqrX, xSqrY);
        xMax = MTH_M_xMax(xMax, xSqrZ);
        if (MTH_M_bEqualWithEpsilon(xMax, 1.0f, 0.0001f))
        {
            _hTransform->eType = MAT_eTransform_Rotation;
            MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        }
        else if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&p_stMatrix->stCol_0, &p_stMatrix->stCol_1), 0.0001f)
            && MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&p_stMatrix->stCol_0, &p_stMatrix->stCol_2), 0.0001f)
            && MTH_M_bIsNullWithEpsilon(MTH3D_M_xDotProductVector(&p_stMatrix->stCol_1, &p_stMatrix->stCol_2), 0.0001f))
        {
            if (MTH_M_bEqualWithEpsilon(xSqrX, xSqrY, 0.0001f) && MTH_M_bEqualWithEpsilon(xSqrX, xSqrZ, 0.0001f))
            {
                _hTransform->eType = MAT_eTransform_RotationZoom;
                xMax = MTH_M_xSqrt(p_stScale->xX);
                MTH4D_vSetZoom(&_hTransform->stScaleVector, xMax);
            }
            else
            {
                _hTransform->eType = MAT_eTransform_RotationScale;
                p_stScale->xX = MTH_M_xSqrt(p_stScale->xX);
                p_stScale->xY = MTH_M_xSqrt(p_stScale->xY);
                p_stScale->xZ = MTH_M_xSqrt(p_stScale->xZ);
                p_stScale->xW = 1.0f;
            }
        }
        else
            _hTransform->eType = MAT_eTransform_ComplexRotationScale;
    }
}

void FUN_00526b10(MAT_tdstTransformation* _hTransform, MTH3D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stTranslation)
{
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_0, &_p_stMatrix->stCol_0);
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_1, &_p_stMatrix->stCol_1);
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_2, &_p_stMatrix->stCol_2);
    MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
    MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
    FUN_00526490(_hTransform);
}

#define MTH4D_M_vSetVectorXZYW(_p_stDest, _xX, _xY, _xZ, _xW) { \
    (_p_stDest)->xX = _xX; \
    (_p_stDest)->xZ = _xZ; \
    (_p_stDest)->xY = _xY; \
    (_p_stDest)->xW = _xW; }

void MAT_fn_vInitTransformationAndType(MAT_tdstTransformation* _hTransform, MAT_tdeTranformationType _eType, MTH3D_tdstVector* _p_stI, MTH3D_tdstVector* _p_stJ, MTH3D_tdstVector* _p_stK, MTH3D_tdstVector* _p_stTranslation)
{
    _hTransform->eType = _eType;

    if (_p_stI != NULL)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_0, _p_stI);
    else
        MTH4D_M_vSetVectorXZYW(&_hTransform->stTransformMatrix.stCol_0, 1.0f, 0.0f, 0.0f, 1.0f)
    _hTransform->stTransformMatrix.stCol_0.xW = 0.0f;

    if (_p_stJ != NULL)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_1, _p_stJ);
    else
        MTH4D_M_vSetVectorXZYW(&_hTransform->stTransformMatrix.stCol_1, 0.0f, 0.0f, 1.0f, 1.0f)
    _hTransform->stTransformMatrix.stCol_1.xW = 0.0f;

    if (_p_stK != NULL)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_2, _p_stK);
    else
        MTH4D_M_vSetVectorXZYW(&_hTransform->stTransformMatrix.stCol_2, 0.0f, 1.0f, 0.0f, 1.0f)
    _hTransform->stTransformMatrix.stCol_2.xW = 0.0f;

    if (_p_stTranslation != NULL)
        MTH4D_fn_vCopy3DTo4DVector(&_hTransform->stTransformMatrix.stCol_3, _p_stTranslation);
    else
        MTH4D_vSetVector(&_hTransform->stTransformMatrix.stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);

    switch (_eType)
    {
    case MAT_eTransform_Identity:
    case MAT_eTransform_Translation:
    case MAT_eTransform_Rotation:
        MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        MTH4D_vSetVector(&_hTransform->stScaleVector, _hTransform->stTransformMatrix.stCol_0.xX, _hTransform->stTransformMatrix.stCol_1.xY, _hTransform->stTransformMatrix.stCol_2.xZ, 1.0f);
        break;
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
        MTH4D_vSetVector(&_hTransform->stScaleVector, MTH_M_xQuickSqrt(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_0)), MTH_M_xQuickSqrt(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_1)), MTH_M_xQuickSqrt(MTH4D_fn_xSqrVector(&_hTransform->stTransformMatrix.stCol_2)), 1.0f);
        break;
    }
}

unsigned char MAT_fn_bAreEquivalent(MAT_tdstTransformation* _hTransform1, MAT_tdstTransformation* _hTransform2)
{
    unsigned char bEquivalent;

    if (_hTransform1->eType != _hTransform2->eType)
        return 0;

    switch (_hTransform1->eType)
    {
    case MAT_eTransform_Identity:
        bEquivalent = 1;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (!(MTH_M_bEqual(_hTransform1->stScaleVector.xX, _hTransform2->stScaleVector.xX) &&
            MTH_M_bEqual(_hTransform1->stScaleVector.xY, _hTransform2->stScaleVector.xY) &&
            MTH_M_bEqual(_hTransform1->stScaleVector.xZ, _hTransform2->stScaleVector.xZ)))
            return 0;
    case MAT_eTransform_Translation:
        bEquivalent = (MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xX, _hTransform2->stTransformMatrix.stCol_3.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xY, _hTransform2->stTransformMatrix.stCol_3.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xZ, _hTransform2->stTransformMatrix.stCol_3.xZ));
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        bEquivalent = (_hTransform1->stTransformMatrix.stCol_0.xX == _hTransform2->stTransformMatrix.stCol_0.xX &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_0.xY, _hTransform2->stTransformMatrix.stCol_0.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_0.xZ, _hTransform2->stTransformMatrix.stCol_0.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_0.xW, _hTransform2->stTransformMatrix.stCol_0.xW) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xX, _hTransform2->stTransformMatrix.stCol_1.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xY, _hTransform2->stTransformMatrix.stCol_1.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xZ, _hTransform2->stTransformMatrix.stCol_1.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_1.xW, _hTransform2->stTransformMatrix.stCol_1.xW) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xX, _hTransform2->stTransformMatrix.stCol_2.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xY, _hTransform2->stTransformMatrix.stCol_2.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xZ, _hTransform2->stTransformMatrix.stCol_2.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_2.xW, _hTransform2->stTransformMatrix.stCol_2.xW) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xX, _hTransform2->stTransformMatrix.stCol_3.xX) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xY, _hTransform2->stTransformMatrix.stCol_3.xY) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xZ, _hTransform2->stTransformMatrix.stCol_3.xZ) &&
            MTH_M_bEqual(_hTransform1->stTransformMatrix.stCol_3.xW, _hTransform2->stTransformMatrix.stCol_3.xW));
        break;
    default:
        bEquivalent = 0;
        break;
    }
    return bEquivalent;
}

static __inline int MTH4D_bEqualVectorWithEpsilon(MTH4D_tdstVector* _p_stA, MTH4D_tdstVector* _p_stB, float _xEps)
{
    return MTH_M_bEqualWithEpsilon(_p_stA->xX, _p_stB->xX, _xEps) &&
        MTH_M_bEqualWithEpsilon(_p_stA->xY, _p_stB->xY, _xEps) &&
        MTH_M_bEqualWithEpsilon(_p_stA->xX, _p_stB->xZ, _xEps);
}

unsigned char MAT_fn_bAreEquivalentWithEps(MAT_tdstTransformation* _hTransform1, MAT_tdstTransformation* _hTransform2, float _xEps)
{
    unsigned char bEquivalent;

    if (_hTransform1->eType != _hTransform2->eType)
        return 0;

    switch (_hTransform1->eType)
    {
    case MAT_eTransform_Identity:
        bEquivalent = 1;
        break;
    case MAT_eTransform_Zoom:
    case MAT_eTransform_Scale:
        if (!(MTH4D_bEqualVectorWithEpsilon(&_hTransform1->stScaleVector, &_hTransform2->stScaleVector, _xEps)))
            return 0;
    case MAT_eTransform_Translation:
        bEquivalent = (MTH4D_bEqualVectorWithEpsilon(&_hTransform1->stTransformMatrix.stCol_3, &_hTransform2->stTransformMatrix.stCol_3, _xEps));
        break;
    case MAT_eTransform_Rotation:
    case MAT_eTransform_RotationZoom:
    case MAT_eTransform_RotationScale:
    case MAT_eTransform_ComplexRotationScale:
        bEquivalent = (MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xX, _hTransform2->stTransformMatrix.stCol_0.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xY, _hTransform2->stTransformMatrix.stCol_0.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xZ, _hTransform2->stTransformMatrix.stCol_0.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_0.xW, _hTransform2->stTransformMatrix.stCol_0.xW, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xX, _hTransform2->stTransformMatrix.stCol_1.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xY, _hTransform2->stTransformMatrix.stCol_1.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xZ, _hTransform2->stTransformMatrix.stCol_1.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_1.xW, _hTransform2->stTransformMatrix.stCol_1.xW, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xX, _hTransform2->stTransformMatrix.stCol_2.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xY, _hTransform2->stTransformMatrix.stCol_2.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xZ, _hTransform2->stTransformMatrix.stCol_2.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_2.xW, _hTransform2->stTransformMatrix.stCol_2.xW, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xX, _hTransform2->stTransformMatrix.stCol_3.xX, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xY, _hTransform2->stTransformMatrix.stCol_3.xY, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xZ, _hTransform2->stTransformMatrix.stCol_3.xZ, _xEps) &&
            MTH_M_bEqualWithEpsilon(_hTransform1->stTransformMatrix.stCol_3.xW, _hTransform2->stTransformMatrix.stCol_3.xW, _xEps));
        break;
    default:
        bEquivalent = 0;
        break;
    }
    return bEquivalent;
}

static __inline void MTH4D_vMulTransposedMatrixMatrix(MTH4D_tdstMatrix* _p_stDest, MTH4D_tdstMatrix* _p_stA, MTH4D_tdstMatrix* _p_stB)
{
    _p_stDest->stCol_0.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_0.xX, _p_stA->stCol_0.xY, _p_stB->stCol_0.xY, _p_stA->stCol_0.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_1.xX, _p_stB->stCol_0.xX, _p_stA->stCol_1.xY, _p_stB->stCol_0.xY, _p_stA->stCol_1.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_2.xX, _p_stB->stCol_0.xX, _p_stA->stCol_2.xY, _p_stB->stCol_0.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_1.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_1.xX, _p_stA->stCol_0.xY, _p_stB->stCol_1.xY, _p_stA->stCol_0.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_1.xX, _p_stB->stCol_1.xX, _p_stA->stCol_1.xY, _p_stB->stCol_1.xY, _p_stA->stCol_1.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_2.xX, _p_stB->stCol_1.xX, _p_stA->stCol_2.xY, _p_stB->stCol_1.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_2.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_2.xX, _p_stA->stCol_0.xY, _p_stB->stCol_2.xY, _p_stA->stCol_0.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_1.xX, _p_stB->stCol_2.xX, _p_stA->stCol_1.xY, _p_stB->stCol_2.xY, _p_stA->stCol_1.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_2.xX, _p_stB->stCol_2.xX, _p_stA->stCol_2.xY, _p_stB->stCol_2.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_0.xW = _p_stDest->stCol_1.xW = _p_stDest->stCol_2.xW = 0.0f;
    _p_stDest->stCol_3.xW = 1.0f;
}

void MAT_fn_vInitTransformationWithNonDiagonalScale(MAT_tdstTransformation* _hTransform, MTH3D_tdstVector* _p_stScale, MTH4D_tdstVector* _p_stQuat)
{
    MTH4D_tdstVector stScale;
    MTH4D_tdstMatrix stRotation;
    MTH4D_tdstMatrix stTemp;
    MTH4D_tdstMatrix* p_stResult;

    p_stResult = &_hTransform->stTransformMatrix;
    MTH4D_fn_vCopy3DTo4DVector(&stScale, _p_stScale);
    MAT_fn_vQuatToMatrix(&stRotation, _p_stQuat->xX, _p_stQuat->xY, _p_stQuat->xZ, _p_stQuat->xW);
    MTH4D_vScaleVector(&stTemp.stCol_0, &stRotation.stCol_0, &stScale);
    MTH4D_vScaleVector(&stTemp.stCol_1, &stRotation.stCol_1, &stScale);
    MTH4D_vScaleVector(&stTemp.stCol_2, &stRotation.stCol_2, &stScale);
    MTH4D_vMulTransposedMatrixMatrix(p_stResult, &stTemp, &stRotation);
    MTH4D_vSetVector(&p_stResult->stCol_3, 0.0f, 0.0f, 0.0f, 1.0f);
    _hTransform->eType = MAT_eTransform_ComplexRotationScale;
    MTH4D_vSetVector(&_hTransform->stScaleVector, MAT_xComponent(_p_stQuat->xX), MAT_xComponent(_p_stQuat->xY), MAT_xComponent(_p_stQuat->xZ), MAT_xComponent(_p_stQuat->xW));
}

void MAT_fn_vInitTransformationWithNormQuaternion(MAT_tdstTransformation* _hTransform, MTH4D_tdstVector* _p_stQuat)
{
    _hTransform->eType = MAT_eTransform_Rotation;
    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
    MAT_fn_vNormQuatToMatrix(&_hTransform->stTransformMatrix, _p_stQuat->xX, _p_stQuat->xY, _p_stQuat->xZ, _p_stQuat->xW);
}
