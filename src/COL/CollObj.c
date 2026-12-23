#include <string.h>
#include "COL/CollObj.h"
#include "GEO/Specif/PC_GeoBdVol.h"
#include "HMU.h"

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
