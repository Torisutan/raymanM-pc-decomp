#ifndef MTH4D_H
#define MTH4D_H

#include <math.h>
#include "MTH/MTH3D.h"
#include "POS/PosPubSt.h"

static __inline void MTH4D_vCopyVector(MTH4D_tdstVector *_p_stDest, MTH4D_tdstVector *_p_stSource)
{
    *_p_stDest = *_p_stSource;
}

static __inline void MTH4D_vSetVector(MTH4D_tdstVector *_p_stDest, float _xX, float _xY, float _xZ, float _xW)
{
    _p_stDest->xX = _xX;
    _p_stDest->xY = _xY;
    _p_stDest->xZ = _xZ;
    _p_stDest->xW = _xW;
}

static __inline float MTH4D_fn_xSqrVector(MTH4D_tdstVector *_p_stVector)
{
    return MTH3D_M_xSqrVector(_p_stVector);
}

static __inline void MTH4D_vMulScalarVector(MTH4D_tdstVector *_p_stDest, float _xScalar, MTH4D_tdstVector *_p_stVector)
{
    MTH3D_M_vMulScalarVectorORG(_p_stDest, _xScalar, _p_stVector);
    _p_stDest->xW = 1.0f;
}

static __inline void MTH4D_vCrossProductVector(MTH4D_tdstVector *_p_stDest, MTH4D_tdstVector *_p_stA, MTH4D_tdstVector *_p_stB)
{
    _p_stDest->xX = MTH_M_xMulSubMul(_p_stA->xY, _p_stB->xZ, _p_stA->xZ, _p_stB->xY);
    _p_stDest->xY = MTH_M_xMulSubMul(_p_stA->xZ, _p_stB->xX, _p_stA->xX, _p_stB->xZ);
    _p_stDest->xZ = MTH_M_xMulSubMul(_p_stA->xX, _p_stB->xY, _p_stA->xY, _p_stB->xX);
    _p_stDest->xW = 1.0f;
}

static __inline void MTH4D_vNormalizeVector(MTH4D_tdstVector *_p_stVector)
{
    MTH4D_vMulScalarVector(_p_stVector, 1.0f / (float)sqrt((double)MTH4D_fn_xSqrVector(_p_stVector)), _p_stVector);
}

static __inline void MTH4D_vNegVector(MTH4D_tdstVector *_p_stDest, MTH4D_tdstVector *_p_stVector)
{
    _p_stDest->xX = MTH_M_xNeg(_p_stVector->xX);
    _p_stDest->xY = MTH_M_xNeg(_p_stVector->xY);
    _p_stDest->xZ = MTH_M_xNeg(_p_stVector->xZ);
    _p_stDest->xW = 1.0f;
}

static __inline void MTH4D_vCopyMatrix(MTH4D_tdstMatrix *_p_stDest, MTH4D_tdstMatrix *_p_stSource)
{
    _p_stDest->stCol_0 = _p_stSource->stCol_0;
    _p_stDest->stCol_1 = _p_stSource->stCol_1;
    _p_stDest->stCol_2 = _p_stSource->stCol_2;
    _p_stDest->stCol_3 = _p_stSource->stCol_3;
}

static __inline void MTH4D_fn_vMulMatrixVectorWithoutBuffer(MTH4D_tdstVector *_p_stDest, MTH4D_tdstMatrix *_p_stMatrix, MTH4D_tdstVector *_p_stVector)
{
    _p_stDest->xX = MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_0.xX, _p_stVector->xX), MTH_M_xMul(_p_stMatrix->stCol_1.xX, _p_stVector->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xX, _p_stVector->xZ));
    _p_stDest->xY = MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_0.xY, _p_stVector->xX), MTH_M_xMul(_p_stMatrix->stCol_1.xY, _p_stVector->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xY, _p_stVector->xZ));
    _p_stDest->xZ = MTH_M_xAdd3(MTH_M_xMul(_p_stMatrix->stCol_0.xZ, _p_stVector->xX), MTH_M_xMul(_p_stMatrix->stCol_1.xZ, _p_stVector->xY), MTH_M_xMul(_p_stMatrix->stCol_2.xZ, _p_stVector->xZ));
    _p_stDest->xW = 1.0f;
}

static __inline void MTH4D_vMulMatrixVector(MTH4D_tdstVector *_p_stDest, MTH4D_tdstMatrix *_p_stMatrix, MTH4D_tdstVector *_p_stVector)
{
    if (_p_stDest == _p_stVector)
    {
        MTH4D_tdstVector stBuffer;

        stBuffer = *_p_stVector;
        MTH4D_fn_vMulMatrixVectorWithoutBuffer(_p_stDest, _p_stMatrix, &stBuffer);
    }
    else
        MTH4D_fn_vMulMatrixVectorWithoutBuffer(_p_stDest, _p_stMatrix, _p_stVector);
}

static __inline void MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(MTH4D_tdstMatrix *_p_stDest, MTH4D_tdstMatrix *_p_stA, MTH4D_tdstMatrix *_p_stB)
{
    _p_stDest->stCol_0.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_0.xX, _p_stA->stCol_1.xX, _p_stB->stCol_0.xY, _p_stA->stCol_2.xX, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_0.xX, _p_stA->stCol_1.xY, _p_stB->stCol_0.xY, _p_stA->stCol_2.xY, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_0.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_0.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_0.xZ);
    _p_stDest->stCol_0.xW = 0.0f;
    _p_stDest->stCol_1.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_1.xX, _p_stA->stCol_1.xX, _p_stB->stCol_1.xY, _p_stA->stCol_2.xX, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_1.xX, _p_stA->stCol_1.xY, _p_stB->stCol_1.xY, _p_stA->stCol_2.xY, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_1.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_1.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_1.xZ);
    _p_stDest->stCol_1.xW = 0.0f;
    _p_stDest->stCol_2.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_2.xX, _p_stA->stCol_1.xX, _p_stB->stCol_2.xY, _p_stA->stCol_2.xX, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_2.xX, _p_stA->stCol_1.xY, _p_stB->stCol_2.xY, _p_stA->stCol_2.xY, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_2.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_2.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_2.xZ);
    _p_stDest->stCol_2.xW = 0.0f;
    _p_stDest->stCol_3.xX = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xX, _p_stB->stCol_3.xX, _p_stA->stCol_1.xX, _p_stB->stCol_3.xY, _p_stA->stCol_2.xX, _p_stB->stCol_3.xZ);
    _p_stDest->stCol_3.xY = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xY, _p_stB->stCol_3.xX, _p_stA->stCol_1.xY, _p_stB->stCol_3.xY, _p_stA->stCol_2.xY, _p_stB->stCol_3.xZ);
    _p_stDest->stCol_3.xZ = MTH_M_xMulAddMulAddMul(_p_stA->stCol_0.xZ, _p_stB->stCol_3.xX, _p_stA->stCol_1.xZ, _p_stB->stCol_3.xY, _p_stA->stCol_2.xZ, _p_stB->stCol_3.xZ);
    _p_stDest->stCol_3.xX += _p_stA->stCol_3.xX;
    _p_stDest->stCol_3.xY += _p_stA->stCol_3.xY;
    _p_stDest->stCol_3.xZ += _p_stA->stCol_3.xZ;
    _p_stDest->stCol_3.xW = 1.0f;
}

static __inline void MTH4D_vMulMatrixMatrix(MTH4D_tdstMatrix *_p_stDest, MTH4D_tdstMatrix *_p_stA, MTH4D_tdstMatrix *_p_stB)
{
    if (_p_stDest == _p_stA || _p_stDest == _p_stB)
    {
        MTH4D_tdstMatrix stBuffer;

        MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(&stBuffer, _p_stA, _p_stB);
        MTH4D_vCopyMatrix(_p_stDest, &stBuffer);
    }
    else
        MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(_p_stDest, _p_stA, _p_stB);
}

static __inline void MTH4D_vMulMatrixMatrixWithBuffer(MTH4D_tdstMatrix *_p_stDest, MTH4D_tdstMatrix *_p_stA, MTH4D_tdstMatrix *_p_stB)
{
    MTH4D_tdstMatrix stBuffer;

    MTH4D_fn_vSpecializedMulMatrixMatrixWithoutBuffer(&stBuffer, _p_stA, _p_stB);
    MTH4D_vCopyMatrix(_p_stDest, &stBuffer);
}

static __inline void MTH4D_fn_vInvertRotationMatrix2(MTH4D_tdstMatrix *_p_stDest, MTH4D_tdstMatrix *_p_stA)
{
    _p_stDest->stCol_0.xX = _p_stA->stCol_0.xX;
    _p_stDest->stCol_0.xY = _p_stA->stCol_1.xX;
    _p_stDest->stCol_0.xZ = _p_stA->stCol_2.xX;
    _p_stDest->stCol_0.xW = _p_stA->stCol_0.xW;
    _p_stDest->stCol_1.xX = _p_stA->stCol_0.xY;
    _p_stDest->stCol_1.xY = _p_stA->stCol_1.xY;
    _p_stDest->stCol_1.xZ = _p_stA->stCol_2.xY;
    _p_stDest->stCol_1.xW = _p_stA->stCol_1.xW;
    _p_stDest->stCol_2.xX = _p_stA->stCol_0.xZ;
    _p_stDest->stCol_2.xY = _p_stA->stCol_1.xZ;
    _p_stDest->stCol_2.xZ = _p_stA->stCol_2.xZ;
    _p_stDest->stCol_2.xW = _p_stA->stCol_2.xW;
    _p_stDest->stCol_3.xX = _p_stA->stCol_3.xX;
    _p_stDest->stCol_3.xY = _p_stA->stCol_3.xY;
    _p_stDest->stCol_3.xZ = _p_stA->stCol_3.xZ;
    _p_stDest->stCol_3.xW = _p_stA->stCol_3.xW;
}

static __inline void MTH4D_vTransposeRotationMatrix(MTH4D_tdstMatrix *_p_stMatrix)
{
    float xTemp;

    xTemp = _p_stMatrix->stCol_0.xY; _p_stMatrix->stCol_0.xY = _p_stMatrix->stCol_1.xX; _p_stMatrix->stCol_1.xX = xTemp;
    xTemp = _p_stMatrix->stCol_0.xZ; _p_stMatrix->stCol_0.xZ = _p_stMatrix->stCol_2.xX; _p_stMatrix->stCol_2.xX = xTemp;
    xTemp = _p_stMatrix->stCol_1.xZ; _p_stMatrix->stCol_1.xZ = _p_stMatrix->stCol_2.xY; _p_stMatrix->stCol_2.xY = xTemp;
}

static __inline void MTH4D_vInvertRotationMatrix(MTH4D_tdstMatrix *_p_stDest, MTH4D_tdstMatrix *_p_stA)
{
    if (_p_stDest == _p_stA)
        MTH4D_vTransposeRotationMatrix(_p_stA);
    else
        MTH4D_fn_vInvertRotationMatrix2(_p_stDest, _p_stA);
}

static __inline void MTH4D_fn_vCopy3DTo4DVector(MTH4D_tdstVector* _p_stDest, MTH3D_tdstVector* _p_stVector)
{
    MTH3D_M_vCopyVector(_p_stDest, _p_stVector);
    _p_stDest->xW = 1.0f;
}

#if defined(OPTIMIZED_FOR_PC_FLOATS_WITH_ASM)

static __inline void MTH4D_vMulMatrixVertexASM(MTH3D_tdstVector* _p_stDest, MTH4D_tdstMatrix* _p_stMatrix, MTH3D_tdstVector* _p_stVertex)
{
    if (_p_stVertex == _p_stDest)
    {
        MTH3D_tdstVector stBuffer;

        MTH3D_M_vCopyVector(&stBuffer, _p_stVertex);
        MTH4D_M_vMulMatrixVertexWithoutBufferASM(_p_stDest, _p_stMatrix, &stBuffer);
    }
    else
        MTH4D_M_vMulMatrixVertexWithoutBufferASM(_p_stDest, _p_stMatrix, _p_stVertex);
}
#endif

#endif
