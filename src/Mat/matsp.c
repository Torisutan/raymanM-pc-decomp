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
    _p_stDest->xX = _p_stMatrix->stCol_0.xX * _p_stVertex->xX + _p_stMatrix->stCol_1.xX * _p_stVertex->xY + _p_stMatrix->stCol_2.xX * _p_stVertex->xZ + _p_stMatrix->stCol_3.xX * _p_stVertex->xW;
    _p_stDest->xY = _p_stMatrix->stCol_0.xY * _p_stVertex->xX + _p_stMatrix->stCol_1.xY * _p_stVertex->xY + _p_stMatrix->stCol_2.xY * _p_stVertex->xZ + _p_stMatrix->stCol_3.xY * _p_stVertex->xW;
    _p_stDest->xZ = _p_stMatrix->stCol_0.xZ * _p_stVertex->xX + _p_stMatrix->stCol_1.xZ * _p_stVertex->xY + _p_stMatrix->stCol_2.xZ * _p_stVertex->xZ + _p_stMatrix->stCol_3.xZ * _p_stVertex->xW;
    _p_stDest->xW = _p_stMatrix->stCol_0.xW * _p_stVertex->xX + _p_stMatrix->stCol_1.xW * _p_stVertex->xY + _p_stMatrix->stCol_2.xW * _p_stVertex->xZ + _p_stMatrix->stCol_3.xW * _p_stVertex->xW;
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

static __inline void MTH4D_vScaleVector(MTH4D_tdstVector* _p_stDest, MTH4D_tdstVector* _p_stA, MTH4D_tdstVector* _p_stB)
{
    MTH3D_M_vScaleVectorORG(_p_stDest, _p_stA, _p_stB);
    _p_stDest->xW = 1.0f;
}

static __inline void MTH4D_vAddVector(MTH4D_tdstVector* _p_stDest, MTH4D_tdstVector* _p_stA, MTH4D_tdstVector* _p_stB)
{
    MTH3D_M_vAddVectorORG(_p_stDest, _p_stA, _p_stB);
    _p_stDest->xW = 1.0f;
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

extern void MAT_fn_vNormQuatToMatrix(MTH4D_tdstMatrix* _p_stMatrix, float _xX, float _xY, float _xZ, float _xW);

void MAT_fn_vInitTransformationWithNormQuaternion(MAT_tdstTransformation* _hTransform, MTH4D_tdstVector* _p_stQuat)
{
    _hTransform->eType = MAT_eTransform_Rotation;
    MTH4D_vSetVector(&_hTransform->stScaleVector, 1.0f, 1.0f, 1.0f, 1.0f);
    MAT_fn_vNormQuatToMatrix(&_hTransform->stTransformMatrix, _p_stQuat->xX, _p_stQuat->xY, _p_stQuat->xZ, _p_stQuat->xW);
}
