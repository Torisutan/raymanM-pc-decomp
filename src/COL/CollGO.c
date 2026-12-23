#include "CPA_std.h"
#include "COL/CollGO.h"
#include "COL/CollObj.h"
#include "COL/CollGOUt.h"
#include "COL/CsSphElt.h"
#include "COL/Box.h"
#include "POS.h"

void __cdecl COL_fn_vInitCollideStaticGeomObjWithStaticGeomObj(COL_tdstGVForCollision *p_stGV)
{

    POS_fn_vSetIdentityMatrix(&p_stGV->stInvMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stD2ST0TransformMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stD2ST1TransformMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stS2DT0TransformMatrix);
    POS_fn_vSetIdentityMatrix(&p_stGV->stS2DT1TransformMatrix);

    POS_fn_vInvertMatrix(&p_stGV->stInvMatrix, p_stGV->p_stStaticGeomObjMatrix);
    POS_fn_vMulMatrixMatrix(&p_stGV->stD2ST0TransformMatrix, &p_stGV->stInvMatrix, p_stGV->p_stT0DynamicGeomObjMatrix);
    POS_fn_vMulMatrixMatrix(&p_stGV->stD2ST1TransformMatrix, &p_stGV->stInvMatrix, p_stGV->p_stT1DynamicGeomObjMatrix);

    if (!COL_fn_bGetSurfaceInGeometricObject(p_stGV->p_stDynamicColObj))
    {
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEltWithStaticPts;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEdgWithStaticEdg;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEdgWithStaticElt;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEltWithStaticEdg;
        p_stGV->ulSelectedCollisionCases &= ~COL_C_ulDynamicEltWithStaticElt;
    }

    p_stGV->p_stOctree = p_stGV->p_stStaticColObj->p_stOctree;

    if (p_stGV->bStaticGeomObjHasNoTransformationMatrix)
    {
        p_stGV->xStaticScale = MTH_C_ONE;
    }
    else
    {
        p_stGV->xStaticScale = POS_fn_xGetMaxScale(p_stGV->p_stStaticGeomObjMatrix);
    }
}

void __cdecl COL_fn_vComputeCollisionStaticGeomObjWithStaticGeomObj(COL_tdstGVForCollision *p_stGV)
{
	ACP_tdxIndex xDynamicElementIndex;
    COL_fn_vInitCollideStaticGeomObjWithStaticGeomObj(p_stGV);

    if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicEltWithStaticElt)
    {
        for (xDynamicElementIndex = 0;
             xDynamicElementIndex < p_stGV->p_stDynamicColObj->xNbElements;
             xDynamicElementIndex++)
        {
            switch (p_stGV->p_stDynamicColObj->d_xListOfElementsTypes[xDynamicElementIndex])
            {
            case GEO_C_xElementSpheres:
                if (p_stGV->ulSelectedCollisionCases & COL_C_ulDynamicSphWithStaticElt)
                {
                    p_stGV->p_stDynamicElementSpheres =
                        (COL_tdstElementSpheres *)(p_stGV->p_stDynamicColObj->d_stListOfElements[xDynamicElementIndex]);

                    if (p_stGV->p_stDynamicElementSpheres->xNbSpheres)
                        COL_fn_vCollideStaticElementSpheresWithStaticElements(p_stGV);
                }
                break;
            }
        }
    }
}

void __cdecl COL_fn_vCollideStaticGeomObj1WithStaticGeomObj2(
    COL_tdstCollideObject *     _hGeometricObject1,
    POS_tdstCompletePosition *_p_stGeometricObjectStartMatrix1,
    POS_tdstCompletePosition *_p_stGeometricObjectEndMatrix1,
    COL_tdstCollideObject *     _hGeometricObject2,
    POS_tdstCompletePosition *_p_stGeometricObjectMatrix2,
    void                     *_p_vParameter1,
    short                     _sParameter2,
    ACP_tdxBool               _bStaticGeomObjHasNoTransformationMatrix,
    ACP_tdxBool               _bDynamicGeomObjHasZoomInsteadOfScale)
{
    COL_g_stGVForCol.bStaticGeomObjHasNoTransformationMatrix = _bStaticGeomObjHasNoTransformationMatrix;
    COL_g_stGVForCol.bDynamicGeomObjHasZoomInsteadOfScale    = _bDynamicGeomObjHasZoomInsteadOfScale;
    COL_g_stGVForCol.p_stDynamicColObj                      = _hGeometricObject1;
    COL_g_stGVForCol.p_stT0DynamicGeomObjMatrix             = _p_stGeometricObjectEndMatrix1;
    COL_g_stGVForCol.p_stT1DynamicGeomObjMatrix             = _p_stGeometricObjectStartMatrix1;
    COL_g_stGVForCol.p_stStaticColObj                      = _hGeometricObject2;
    COL_g_stGVForCol.p_stStaticGeomObjMatrix               = _p_stGeometricObjectMatrix2;
    COL_g_stGVForCol.ulSelectedCollisionCases              = COL_C_ulDynamicAllWithStaticAll;
    COL_g_stGVForCol.p_vParameter1                         = _p_vParameter1;
    COL_g_stGVForCol.sParameter2                           = _sParameter2;

    if (_hGeometricObject1 == NULL ||
        _hGeometricObject2 == NULL ||
        _hGeometricObject1->xNbPoints   == 0 ||
        _hGeometricObject2->xNbPoints   == 0 ||
        _hGeometricObject1->xNbElements == 0 ||
        _hGeometricObject2->xNbElements == 0)
    {
        return;
    }

    COL_fn_vComputeCollisionStaticGeomObjWithStaticGeomObj(&COL_g_stGVForCol);
}

ACP_tdxBool __cdecl COL_fn_bDetectCollisionStaticGeomObjWithStaticGeomObj(
    COL_tdstBoundingSphere *  _hDynamicGeometricObject,
    POS_tdstCompletePosition      *_p_stDynamicGeometricObjectMatrix,
    void                          *_hStaticGeometricObject,
    POS_tdstCompletePosition      *_p_stStaticGeometricObjectMatrix,
    ACP_tdxBool                    _bStaticGeomObjHasNoTransformationMatrix,
    ACP_tdxBool                    _bDynamicGeomObjHasZoomInsteadOfScale,
    ACP_tdxBool                    _bHasABoxBoundingVolume)
{
    MTH3D_tdstVector  stDinGPoint;
    MTH3D_tdstVector  stSinGPoint;
    MTH3D_tdstVector *p_stSMaxBoxPoint;
    MTH3D_tdstVector *p_stSMinBoxPoint;
    MTH3D_tdstVector  stMaxDinGPoint;
    MTH3D_tdstVector  stMinDinGPoint;
    MTH3D_tdstVector  stMaxSinGPoint;
    MTH3D_tdstVector  stMinSinGPoint;

    MTH_tdxReal xRadiusSum;
    MTH_tdxReal xRadiusDinG;

    (void)_bDynamicGeomObjHasZoomInsteadOfScale;

    POS_fn_vMulMatrixVertex(&stDinGPoint, _p_stDynamicGeometricObjectMatrix,
                            COL_fn_pGetCenterPointOfBoundingSphere(_hDynamicGeometricObject));

    if (!_bHasABoxBoundingVolume)
    {

        if (_bStaticGeomObjHasNoTransformationMatrix)
        {
            MTH3D_M_vAddVector(&stSinGPoint,
                &((COL_tdstBoundingSphere *)_hStaticGeometricObject)->stCenterPoint,
                POS_fn_vGetTranslationVectorReadOnly(_p_stStaticGeometricObjectMatrix));
        }
        else
        {
            POS_fn_vMulMatrixVertex(&stSinGPoint, _p_stStaticGeometricObjectMatrix,
                &((COL_tdstBoundingSphere *)_hStaticGeometricObject)->stCenterPoint);
        }

        xRadiusSum = MTH_M_xAdd(
            _bStaticGeomObjHasNoTransformationMatrix
                ? COL_fn_xGetRadiusOfBoundingSphere((COL_tdstBoundingSphere *)_hStaticGeometricObject)
                : MTH_M_xMul(COL_fn_xGetRadiusOfBoundingSphere((COL_tdstBoundingSphere *)_hStaticGeometricObject),
                             POS_fn_xGetMaxScale(_p_stStaticGeometricObjectMatrix)),
            MTH_M_xMul(COL_fn_xGetRadiusOfBoundingSphere(_hDynamicGeometricObject),
                       POS_fn_xGetMaxScale(_p_stDynamicGeometricObjectMatrix)));

        return MTH_M_bLessEqual(MTH3D_M_xVectorGapSqr(&stDinGPoint, &stSinGPoint),
                                MTH_M_xSqr(xRadiusSum));
    }
    else
    {

        p_stSMaxBoxPoint = COL_fn_pGetMaxPointOfParallelBox((COL_tdstParallelBox *)_hStaticGeometricObject);
        p_stSMinBoxPoint = COL_fn_pGetMinPointOfParallelBox((COL_tdstParallelBox *)_hStaticGeometricObject);

        MTH3D_M_vAddVector(&stMaxSinGPoint,
            POS_fn_vGetTranslationVectorReadOnly(_p_stStaticGeometricObjectMatrix), p_stSMaxBoxPoint);
        MTH3D_M_vAddVector(&stMinSinGPoint,
            POS_fn_vGetTranslationVectorReadOnly(_p_stStaticGeometricObjectMatrix), p_stSMinBoxPoint);

        xRadiusDinG = MTH_M_xMul(COL_fn_xGetRadiusOfBoundingSphere(_hDynamicGeometricObject),
                                 POS_fn_xGetMaxScale(_p_stDynamicGeometricObjectMatrix));
        COL_fn_vComputeBoundingBoxOfSphere(&stMinDinGPoint, &stMaxDinGPoint, &stDinGPoint, xRadiusDinG);

        return COL_fn_bDetectCollisionBetweenTwoParallelBoxes(&stMaxSinGPoint, &stMinSinGPoint,
                                                              &stMaxDinGPoint, &stMinDinGPoint);
    }
}
