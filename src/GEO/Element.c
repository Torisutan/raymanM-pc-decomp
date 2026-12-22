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

/* 0x0050CC90 */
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

/* 0x0050A4B0 */
void GEO_vSetRadiusOfIndexedSphere(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfSphere,
    MTH_tdxReal            xRadius)
{
    GEO_tdstElementSpheres *p = (GEO_tdstElementSpheres *)hObject->d_stListOfElements[hElement];
    p->d_stListOfSpheres[xNumberOfSphere].xRadius = xRadius;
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

/* 0x0050A470 */
GMT_tdxHandleToGameMaterial GEO_hGetGameMaterialOfIndexedSphere(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfSphere)
{
    return ((GEO_tdstElementSpheres *)hObject->d_stListOfElements[hElement])
        ->d_stListOfSpheres[xNumberOfSphere].hMaterial;
}

GEO_tdstElementAlignedBoxes *GEO_p_stAllocElementAlignedBoxes(ACP_tdxIndex xNbAlignedBoxes);

/* 0x0050A580 */
void GEO_vGetMinMaxPointOfIndexedAlignedBox(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfAlignedBox,
    ACP_tdxIndex          *p_xMinPoint,
    ACP_tdxIndex          *p_xMaxPoint)
{

    *p_xMinPoint = ((GEO_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])
                       ->d_stListOfAlignedBoxes[xNumberOfAlignedBox].xMinPoint;
    *p_xMaxPoint = ((GEO_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])
                       ->d_stListOfAlignedBoxes[xNumberOfAlignedBox].xMaxPoint;
}

/* 0x0050A5C0 */
GMT_tdxHandleToGameMaterial GEO_vGetGameMaterialOfIndexedAlignedBox(
    ACP_tdxHandleOfObject  hObject,
    ACP_tdxHandleOfElement hElement,
    ACP_tdxIndex           xNumberOfAlignedBox)
{
    return ((GEO_tdstElementAlignedBoxes *)hObject->d_stListOfElements[hElement])
        ->d_stListOfAlignedBoxes[xNumberOfAlignedBox].hMaterial;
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
