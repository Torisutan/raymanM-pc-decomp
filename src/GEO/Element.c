#include "GEO.h"
#include "GEO/Element.h"
#include "acp_base.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "MEC/hMecMatC.h"
#include "GMT/GmtProto.h"
#include "GMT/GmtStruc.h"
#include "GMT/GmtFunct.h"
#include "GEO/GeoMem.h"

GEO_tdstElementSpheres *GEO_p_stAllocElementSpheres(ACP_tdxIndex xNbSpheres);

GEO_tdstElementIndexedTriangles *GEO_p_stAllocElementIndexedTriangles( ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV);

extern float GEO_g_xZFar;

void GEO_vSetFaceOfIndexedTriangles(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xIndexOfFace,
    ACP_tdxIndex           xPoint1,
    ACP_tdxIndex           xPoint2,
    ACP_tdxIndex           xPoint3)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    p->d_stListOfFacesTripled[xIndexOfFace].a3_xIndex[0] = xPoint1;
    p->d_stListOfFacesTripled[xIndexOfFace].a3_xIndex[1] = xPoint2;
    p->d_stListOfFacesTripled[xIndexOfFace].a3_xIndex[2] = xPoint3;
}

void GEO_vSetIndexedUVOfFaceOfIndexedTriangles(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xIndexOfFace,
    ACP_tdxIndex           xUV1,
    ACP_tdxIndex           xUV2,
    ACP_tdxIndex           xUV3)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    p->d_stListOfFacesTripledIndexUV[xIndexOfFace].a3_xIndex[0] = xUV1;
    p->d_stListOfFacesTripledIndexUV[xIndexOfFace].a3_xIndex[1] = xUV2;
    p->d_stListOfFacesTripledIndexUV[xIndexOfFace].a3_xIndex[2] = xUV3;
}

/* 0x0050CDA0 */
void GEO_vSetUVOfIndexedTriangles(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xIndexOfUV,
    ACP_tdst2DUVValues    *p_stUV)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    p->d_stListOfElementUV[xIndexOfUV] = *p_stUV;
}

void GEO_vSetGameMaterialOfIndexedTriangles(
    ACP_tdxHandleOfObject       hObject,
    ACP_tdxHandleOfElement      hElement,
    GMT_tdxHandleToGameMaterial hMaterial)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    p->hMaterial = hMaterial;
}

/* 0x0050CDF0 */
void GEO_vGetGameMaterialOfIndexedTriangles(
    ACP_tdxHandleOfObject        hObject,
    ACP_tdxHandleOfElement       hElement,
    GMT_tdxHandleToGameMaterial *p_hMaterial)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    *p_hMaterial = p->hMaterial;
}

GEO_tdstElementPoints *GEO_p_stAllocElementPoints(ACP_tdxIndex xNumberOfPoints);

/* 0x0050CF60 */
void GEO_vCreateElementSpheres(
    ACP_tdxHandleOfObject   hObject,
    ACP_tdxHandleOfElement *p_hElement,
    ACP_tdxIndex            xNbSpheres)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementSpheres;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementSpheres(xNbSpheres);
}

/* 0x0050D000 */
void GEO_vSetCenterPointOfIndexedSphere(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfSphere,
    ACP_tdxIndex           xIndexOfPoint)
{
    ((GEO_tdstElementSpheres *)hObject->d_stListOfElements[hElement])
        ->d_stListOfSpheres[xNumberOfSphere].xCenterPoint = xIndexOfPoint;
}

/* 0x0050D030 */
void GEO_vSetGameMaterialOfIndexedSphere(
    ACP_tdxHandleOfObject       hObject,
    ACP_tdxHandleOfElement      hElement,
    ACP_tdxIndex                xNumberOfSphere,
    GMT_tdxHandleToGameMaterial hMaterial)
{
    GEO_tdstElementSpheres *p = (GEO_tdstElementSpheres *)hObject->d_stListOfElements[hElement];
    p->d_stListOfSpheres[xNumberOfSphere].hMaterial = hMaterial;
}

GEO_tdstElementAlignedBoxes *GEO_p_stAllocElementAlignedBoxes(ACP_tdxIndex xNbAlignedBoxes);

/* 0x0050A4E0 */
GEO_tdstElementAlignedBoxes *GEO_p_stAllocElementAlignedBoxes(ACP_tdxIndex xNbAlignedBoxes)
{
    GEO_tdstElementAlignedBoxes *p_stLocalElement;

    GEO_M_CPAMalloc(p_stLocalElement, GEO_tdstElementAlignedBoxes *,
        sizeof(GEO_tdstElementAlignedBoxes), E_uwGEONotEnoughtMemory);

    GEO_M_CPAMalloc(p_stLocalElement->d_stListOfAlignedBoxes, GEO_tdstIndexedAlignedBox *,
        sizeof(GEO_tdstIndexedAlignedBox) * xNbAlignedBoxes, E_uwGEONotEnoughtMemory);

    p_stLocalElement->xNbAlignedBoxes = xNbAlignedBoxes;
    p_stLocalElement->xIndexOfParallelBox = GEO_C_xNoParallelBox;

    return p_stLocalElement;
}

/* 0x0050D060 */
void GEO_vCreateElementCones(
    ACP_tdxHandleOfObject   hObject,
    ACP_tdxHandleOfElement *p_hElement,
    ACP_tdxIndex            xNbCones)
{
    ACP_tdxIndex xElementToBuild;

    for (xElementToBuild = 0;
         xElementToBuild < hObject->xNbElements;
         xElementToBuild++)
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == GEO_C_xElementNULL)
            break;
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = GEO_C_xElementCones;
    *p_hElement = xElementToBuild;

    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementSpheres(xNbCones);
}

/* 0x0050CFC0 */
GEO_tdstElementSpheres *GEO_p_stAllocElementSpheres(ACP_tdxIndex xNbSpheres)
{
    GEO_tdstElementSpheres *p_stLocalElement;

    GEO_M_CPAMalloc(p_stLocalElement, GEO_tdstElementSpheres *,
        sizeof(GEO_tdstElementSpheres), E_uwGEONotEnoughtMemory);

    GEO_M_CPAMalloc(p_stLocalElement->d_stListOfSpheres, GEO_tdstIndexedSphere *,
        sizeof(GEO_tdstIndexedSphere) * xNbSpheres, E_uwGEONotEnoughtMemory);

    p_stLocalElement->xNbSpheres = xNbSpheres;
    p_stLocalElement->xIndexOfParallelBox = GEO_C_xNoParallelBox;

    return p_stLocalElement;
}

/* 0x0050D0C0 */
void GEO_vSetPointsOfIndexedCone(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfCone,
    ACP_tdxIndex           xTopPoint,
    ACP_tdxIndex           xBasePoint)
{

    ((GEO_tdstElementCones *)hObject->d_stListOfElements[hElement])
        ->d_stListOfCones[xNumberOfCone].xTopPoint = xTopPoint;
    ((GEO_tdstElementCones *)hObject->d_stListOfElements[hElement])
        ->d_stListOfCones[xNumberOfCone].xBasePoint = xBasePoint;
}

/* 0x0050D100 */
void GEO_vSetRadiusOfIndexedCone(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfCone,
    MTH_tdxReal            xRadius)
{
    GEO_tdstElementCones *p = (GEO_tdstElementCones *)hObject->d_stListOfElements[hElement];
    p->d_stListOfCones[xNumberOfCone].xBaseRadius = xRadius;
}

/* 0x0050D130 */
void GEO_vSetGameMaterialOfIndexedCone(
    ACP_tdxHandleOfObject       hObject,
    ACP_tdxHandleOfElement      hElement,
    ACP_tdxIndex                xNumberOfCone,
    GMT_tdxHandleToGameMaterial hMaterial)
{
    GEO_tdstElementCones *p = (GEO_tdstElementCones *)hObject->d_stListOfElements[hElement];
    p->d_stListOfCones[xNumberOfCone].hMaterial = hMaterial;
}

/* 0x0050E0F0 */
float GEO_xGetZFar(void)
{
    return GEO_g_xZFar;
}
