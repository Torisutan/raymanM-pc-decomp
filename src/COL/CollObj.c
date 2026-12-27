#include <string.h>
#include "COL/CollObj.h"
#include "GEO/Specif/PC_GeoBdVol.h"
#include "HMU.h"

extern void GEO_fn_vUpdateMinMaxBoxWithPoint(MTH3D_tdstVector *p_stMinPoint, MTH3D_tdstVector *p_stMaxPoint, MTH3D_tdstVector *p_stPoint);

COL_tdstCollideObject *FUN_00509940(ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    COL_tdstCollideObject *hObject;

    hObject = (COL_tdstCollideObject *)HMU_fn_p_vMalloc(sizeof(COL_tdstCollideObject), 0);
    hObject->xNbElements = xNbElements;
    hObject->xNbPoints = xNbPoints;
    hObject->d_xListOfElementsTypes = (ACP_tdxIndex *)HMU_fn_p_vMalloc(sizeof(ACP_tdxIndex) * xNbElements, 0);
    hObject->d_stListOfElements = (void **)HMU_fn_p_vMalloc(sizeof(void *) * xNbElements, 0);
    hObject->d_stListOfPoints = (MTH3D_tdstVector *)HMU_fn_p_vMalloc(sizeof(MTH3D_tdstVector) * xNbPoints, 0);

    return hObject;
}

void FUN_005099A0(COL_tdstCollideObject *hObject)
{
    ACP_tdxIndex i;
    ACP_tdxIndex xNb;

    xNb = hObject->xNbElements;
    for (i = 0; i < xNb; i++)
        hObject->d_xListOfElementsTypes[i] = GEO_C_xElementNULL;

    hObject->p_stOctree = NULL;
    hObject->xNbParallelBoxes = 0;
    hObject->d_stListOfParallelBoxes = NULL;
    hObject->xBoudingSphereRadius = 0.0f;
    hObject->xBoudingSphereCenter.xX = 0.0f;
    hObject->xBoudingSphereCenter.xY = 0.0f;
    hObject->xBoudingSphereCenter.xZ = 0.0f;
}

void COL_vCreateObjectListOfParallelBox(COL_tdstCollideObject *hObject, ACP_tdxIndex xNumberOfParallelBoxes)
{
    ACP_tdxIndex xIndex;

    hObject->xNbParallelBoxes = xNumberOfParallelBoxes;
    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes != NULL) return;
    hObject->d_stListOfParallelBoxes =
        (COL_tdstParallelBox *)HMU_fn_p_vMalloc(sizeof(COL_tdstParallelBox) * hObject->xNbParallelBoxes, 0);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
    {
        hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xZ =
            hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xY =
            hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xX = MTH_C_InfinitPlus;
        hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xZ =
            hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xY =
            hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xX = MTH_C_InfinitMinus;
    }
}

void COL_vComputeObjectParallelBox(COL_tdstCollideObject *hObject, ACP_tdxIndex xParallelBox)
{
    COL_tdstElementIndexedTriangles *p_stETIT;
    COL_tdstElementSpheres          *p_stES;
    COL_tdstElementAlignedBoxes     *p_stEAB;
    ACP_tdxIndex                     xIndexElement, xIndexInElement;
    MTH3D_tdstVector                *p_stMinPoint, *p_stMaxPoint;
    COL_tdstParallelBox             *hParallelBox;
    long                             bInit;

    bInit = FALSE;
    hParallelBox = hObject->d_stListOfParallelBoxes + xParallelBox;
    p_stMinPoint = &hParallelBox->stMinPoint;
    p_stMaxPoint = &hParallelBox->stMaxPoint;
    for (xIndexElement = 0; xIndexElement < hObject->xNbElements; xIndexElement++)
    {
        if (COL_xGetParallelBoxIndexOfElement(hObject, xIndexElement) == xParallelBox)
        {
            switch (hObject->d_xListOfElementsTypes[xIndexElement])
            {
            case GEO_C_xElementIndexedTriangles:
                p_stETIT = (COL_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xIndexElement];
                if (!bInit && p_stETIT->xNbFaces)
                {
                    MTH3D_M_vCopyVector(p_stMinPoint, hObject->d_stListOfPoints + p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]);
                    MTH3D_M_vCopyVector(p_stMaxPoint, hObject->d_stListOfPoints + p_stETIT->d_stListOfFacesTripled[0].a3_xIndex[0]);
                    bInit = TRUE;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stETIT->xNbFaces; xIndexInElement++)
                {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, hObject->d_stListOfPoints + p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[0]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, hObject->d_stListOfPoints + p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[1]);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, hObject->d_stListOfPoints + p_stETIT->d_stListOfFacesTripled[xIndexInElement].a3_xIndex[2]);
                }
                break;
            case GEO_C_xElementSpheres:
                p_stES = (COL_tdstElementSpheres *)hObject->d_stListOfElements[xIndexElement];
                if (!bInit && p_stES->xNbSpheres)
                {
                    MTH3D_M_vCopyVector(p_stMinPoint, hObject->d_stListOfPoints + p_stES->d_stListOfSpheres[0].xCenterPoint);
                    MTH3D_M_vCopyVector(p_stMaxPoint, hObject->d_stListOfPoints + p_stES->d_stListOfSpheres[0].xCenterPoint);
                    bInit = TRUE;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stES->xNbSpheres; xIndexInElement++)
                {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, hObject->d_stListOfPoints + p_stES->d_stListOfSpheres[xIndexInElement].xCenterPoint);
                }
                break;
            case GEO_C_xElementAlignedBoxes:
                p_stEAB = (COL_tdstElementAlignedBoxes *)hObject->d_stListOfElements[xIndexElement];
                if (!bInit && p_stEAB->xNbAlignedBoxes)
                {
                    MTH3D_M_vCopyVector(p_stMinPoint, hObject->d_stListOfPoints + p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint);
                    MTH3D_M_vCopyVector(p_stMaxPoint, hObject->d_stListOfPoints + p_stEAB->d_stListOfAlignedBoxes[0].xMinPoint);
                    bInit = TRUE;
                }
                for (xIndexInElement = 0; xIndexInElement < p_stEAB->xNbAlignedBoxes; xIndexInElement++)
                {
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, hObject->d_stListOfPoints + p_stEAB->d_stListOfAlignedBoxes[xIndexInElement].xMinPoint);
                    GEO_fn_vUpdateMinMaxBoxWithPoint(p_stMinPoint, p_stMaxPoint, hObject->d_stListOfPoints + p_stEAB->d_stListOfAlignedBoxes[xIndexInElement].xMaxPoint);
                }
                break;
            }
        }
    }
}

void FUN_00509DE0(COL_tdstCollideObject *hObject)
{
    ACP_tdxIndex xIndex;

    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes == NULL)
        COL_vCreateObjectListOfParallelBox(hObject, hObject->xNbParallelBoxes);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
        COL_vComputeObjectParallelBox(hObject, xIndex);
}

void COL_vEndModifyObject(COL_tdstCollideObject *hObject)
{
    FUN_00509DE0(hObject);

    hObject->xBoudingSphereCenter = hObject->d_stListOfPoints[0];
    hObject->xBoudingSphereRadius = 0.0f;
    COL_fn_vAddObjectToSphere(hObject, &hObject->xBoudingSphereCenter, &hObject->xBoudingSphereRadius);
}

ACP_tdxIndex COL_xGetElementType(COL_tdstCollideObject *hObject, ACP_tdxIndex xElement)
{
    return (hObject->d_xListOfElementsTypes[xElement]);
}

void COL_vSetPointOfObject(COL_tdstCollideObject *hObject, MTH3D_tdstVector *p_stPoint, ACP_tdxIndex xIndexOfPoint)
{
    *(hObject->d_stListOfPoints + xIndexOfPoint) = *p_stPoint;
}

void COL_vGetPointOfObject(COL_tdstCollideObject *hObject, MTH3D_tdstVector *p_stPoint, ACP_tdxIndex xIndexOfPoint)
{
    *p_stPoint = *(hObject->d_stListOfPoints + xIndexOfPoint);
}

void COL_vCreateCollideObject(COL_tdstCollideObject **p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    *p_hObject = FUN_00509940(xNbPoints, xNbElements);
    FUN_005099A0(*p_hObject);
}

ACP_tdxIndex COL_xGetCollideObjectNumberOfPoints(COL_tdstCollideObject *hObject)
{
    return hObject->xNbPoints;
}

ACP_tdxIndex COL_xGetParallelBoxIndexOfElement(COL_tdstCollideObject *hObject, ACP_tdxIndex xIndexElement)
{
    switch (hObject->d_xListOfElementsTypes[xIndexElement])
    {
    case GEO_C_xElementIndexedTriangles:
        return ((COL_tdstElementIndexedTriangles *)(hObject->d_stListOfElements[xIndexElement]))->xIndexOfParallelBox;
    case GEO_C_xElementSpheres:
        return ((COL_tdstElementSpheres *)(hObject->d_stListOfElements[xIndexElement]))->xIndexOfParallelBox;
    case GEO_C_xElementAlignedBoxes:
        return ((COL_tdstElementAlignedBoxes *)(hObject->d_stListOfElements[xIndexElement]))->xIndexOfParallelBox;
    default:
        return GEO_C_xNoParallelBox;
    }
}

void COL_vGetNormalOfGeometricObjectElement(
    COL_tdstCollideObject *hObject,
    ACP_tdxIndex           xElementIndex,
    ACP_tdxIndex           xDataElementIndex,
    MTH3D_tdstVector      *p_stNormal)
{
    COL_tdstElementIndexedTriangles *p_stElementIndexedTriangles;

    MTH3D_M_vNullVector ( p_stNormal );

    switch ( hObject->d_xListOfElementsTypes[xElementIndex] )
    {
    case GEO_C_xElementIndexedTriangles :
        p_stElementIndexedTriangles = (COL_tdstElementIndexedTriangles *)(hObject->d_stListOfElements[xElementIndex]);
        MTH3D_M_vCopyVector ( p_stNormal, (p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex) );
        break;
    }
}

MTH3D_tdstVector *COL_fn_pGetMinPointOfParallelBox(COL_tdstParallelBox *_p_stParallelBox)
{
    return &_p_stParallelBox->stMinPoint;
}

MTH3D_tdstVector *COL_fn_pGetMaxPointOfParallelBox(COL_tdstParallelBox *_p_stParallelBox)
{
    return &_p_stParallelBox->stMaxPoint;
}

void COL_fn_vGetInfoFromGeometricSphere(
    MTH3D_tdstVector      *_p_stSphereCenter,
    MTH_tdxReal           *_p_xSphereRadius,
    COL_tdstCollideObject *_hBoundingVolume)
{
    COL_tdstIndexedSphere *p_stOneSphere;
    MTH3D_tdstVector      *p_stCenter;

    p_stOneSphere = ((COL_tdstElementSpheres *)_hBoundingVolume->d_stListOfElements[0])->d_stListOfSpheres;
    p_stCenter = &_hBoundingVolume->d_stListOfPoints[p_stOneSphere->xCenterPoint];
    MTH3D_M_vCopyVector(_p_stSphereCenter, p_stCenter);
    *_p_xSphereRadius = p_stOneSphere->xRadius;
}

void COL_fn_vAddObjectToSphere(
    COL_tdstCollideObject *_hGeometricObject,
    MTH3D_tdstVector      *_p_stSphereCenter,
    MTH_tdxReal           *_p_xSphereRadius)
{
    long              i, lElementCounter;
    MTH3D_tdstVector *p_stVertex;
    MTH3D_tdstVector  stSphereCenterLocal;
    MTH_tdxReal       xSphereRadiusLocal;

    p_stVertex = _hGeometricObject->d_stListOfPoints;
    for (i = 0; i < _hGeometricObject->xNbPoints; i++, p_stVertex++)
        GEO_xGrowSphereWithPoint(_p_stSphereCenter, _p_xSphereRadius, _p_stSphereCenter, *_p_xSphereRadius, p_stVertex);

    for (lElementCounter = 0; lElementCounter < _hGeometricObject->xNbElements; lElementCounter++)
    {
        switch (_hGeometricObject->d_xListOfElementsTypes[lElementCounter])
        {
        case GEO_C_xElementSpheres:
            {
                COL_tdstElementSpheres *p_stLocalElementSphere = (COL_tdstElementSpheres *)_hGeometricObject->d_stListOfElements[lElementCounter];
                for (i = 0; i < p_stLocalElementSphere->xNbSpheres; i++)
                {
                    stSphereCenterLocal = _hGeometricObject->d_stListOfPoints[p_stLocalElementSphere->d_stListOfSpheres[i].xCenterPoint];
                    xSphereRadiusLocal = p_stLocalElementSphere->d_stListOfSpheres[i].xRadius;
                    GEO_xMergeSpheres(_p_stSphereCenter, _p_xSphereRadius, _p_stSphereCenter, *_p_xSphereRadius, &stSphereCenterLocal, xSphereRadiusLocal);
                }
            }
            break;
        }
    }
}

#pragma intrinsic(memcpy)

/* 0x0050A250 */
COL_tdstCollideObject* COL_fn_hTransformTableOfObjectInOneObjectForGAM(COL_tdstCollideObject* _hGeoObj, COL_tdstCollideObject** a_hTableOfGeoObj, short xNbOfObjects)
{
    short xNbPoints;
    short xNbP;
    COL_tdstElementSpheres* p_stESTarget;
    COL_tdstIndexedSphere* p_stISTarget;
    COL_tdstIndexedSphere* p_stISTargetEnd;
    COL_tdstIndexedSphere* param0;
    COL_tdstElementAlignedBoxes* p_stEBTarget;
    COL_tdstIndexedAlignedBox* p_stIBTarget;
    COL_tdstIndexedAlignedBox* p_stIBTargetEnd;
    COL_tdstCollideObject** p_hGeoObjInTableAtIndex;
    COL_tdstCollideObject** p_hGeoObjInTableEnd;
    short xNbSubElt;
    void** p_hCurrentElementSource;
    void** p_hCurrentElementSourceEnd;
    short* p_xCurrentElementTypeSource;
    unsigned int ulSize;

    p_stESTarget = ((COL_tdstElementSpheres**)_hGeoObj->d_stListOfElements)[0];
    p_stEBTarget = ((COL_tdstElementAlignedBoxes**)_hGeoObj->d_stListOfElements)[1];

    p_stISTarget = p_stESTarget->d_stListOfSpheres;
    p_stIBTarget = p_stEBTarget->d_stListOfAlignedBoxes;

    p_stESTarget->xNbSpheres = 0;
    p_stEBTarget->xNbAlignedBoxes = 0;

    xNbPoints = 0;
    p_hGeoObjInTableEnd = a_hTableOfGeoObj + xNbOfObjects;
    for (p_hGeoObjInTableAtIndex = a_hTableOfGeoObj; p_hGeoObjInTableAtIndex < p_hGeoObjInTableEnd; p_hGeoObjInTableAtIndex++)
    {
        xNbP = (*p_hGeoObjInTableAtIndex)->xNbPoints;
        ulSize = xNbP * sizeof(MTH3D_tdstVector);
        if (ulSize)
        {
            memcpy(_hGeoObj->d_stListOfPoints + xNbPoints, (*p_hGeoObjInTableAtIndex)->d_stListOfPoints, ulSize);

            p_hCurrentElementSource = (void**)(*p_hGeoObjInTableAtIndex)->d_stListOfElements;
            p_hCurrentElementSourceEnd = p_hCurrentElementSource + (*p_hGeoObjInTableAtIndex)->xNbElements;
            p_xCurrentElementTypeSource = (short*)(*p_hGeoObjInTableAtIndex)->d_xListOfElementsTypes;

            for (; p_hCurrentElementSource < p_hCurrentElementSourceEnd; p_hCurrentElementSource++, p_xCurrentElementTypeSource++)
            {
                switch (*p_xCurrentElementTypeSource)
                {
                case 7:
                    xNbSubElt = ((COL_tdstElementSpheres*)*p_hCurrentElementSource)->xNbSpheres;
                    memcpy(p_stISTarget, ((COL_tdstElementSpheres*)*p_hCurrentElementSource)->d_stListOfSpheres, xNbSubElt * sizeof(COL_tdstIndexedSphere));
                    if (xNbPoints)
                    {
                        p_stISTargetEnd = p_stISTarget + xNbSubElt;
                        param0 = p_stISTarget;
                        while (param0 < p_stISTargetEnd)
                        {
                            param0->xCenterPoint += xNbPoints;
                            param0++;
                        }
                    }
                    p_stISTarget += xNbSubElt;
                    p_stESTarget->xNbSpheres += xNbSubElt;
                    break;

                case 8:
                    xNbSubElt = ((COL_tdstElementAlignedBoxes*)*p_hCurrentElementSource)->xNbAlignedBoxes;
                    memcpy(p_stIBTarget, ((COL_tdstElementAlignedBoxes*)*p_hCurrentElementSource)->d_stListOfAlignedBoxes, xNbSubElt * sizeof(COL_tdstIndexedAlignedBox));
                    if (xNbPoints)
                    {
                        p_stIBTargetEnd = p_stIBTarget + xNbSubElt;
                        while (p_stIBTarget < p_stIBTargetEnd)
                        {
                            p_stIBTarget->xMinPoint += xNbPoints;
                            p_stIBTarget->xMaxPoint += xNbPoints;
                            p_stIBTarget++;
                        }
                    }
                    else
                    {
                        p_stIBTarget += xNbSubElt;
                    }
                    p_stEBTarget->xNbAlignedBoxes += xNbSubElt;
                    break;
                }
            }
            xNbPoints += xNbP;
        }
    }
    _hGeoObj->xNbPoints = xNbPoints;
    return _hGeoObj;
}

MTH_tdxReal COL_fn_xGetRadiusOfBoundingSphere(COL_tdstBoundingSphere *_hBoundingSphere)
{
    return _hBoundingSphere->xRadius;
}

MTH3D_tdstVector *COL_fn_pGetCenterPointOfBoundingSphere(COL_tdstBoundingSphere *_hBoundingSphere)
{
    return &_hBoundingSphere->stCenterPoint;
}

short COL_xGetCollideObjectNumberOfElementsMax(COL_tdstCollideObject *hObject)
{
    return hObject->xNbElements;
}
