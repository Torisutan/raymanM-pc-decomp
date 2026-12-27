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

GEO_tdstElementIndexedTriangles *GEO_p_stAllocElementIndexedTriangles( ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, ACP_tdxIndex xNbUVStages);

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

long FUN_0050CD80(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    return p->xNbFaces;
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

void GEO_vSetVisualMaterialOfIndexedTriangles(
    ACP_tdxHandleOfObject       hObject,
    ACP_tdxHandleOfElement      hElement,
    ACP_tdxHandleOfMaterial     hVisualMaterial)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    p->hVisualMaterial = hVisualMaterial;
}

/* 0x0050CDF0 */
void GEO_vGetGameMaterialOfIndexedTriangles(
    ACP_tdxHandleOfObject        hObject,
    ACP_tdxHandleOfElement       hElement,
    GMT_tdxHandleToGameMaterial *p_hMaterial)
{
    GEO_tdstElementIndexedTriangles *p =
        (GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[hElement];
    *p_hMaterial = (GMT_tdxHandleToGameMaterial)p->hVisualMaterial;
}

GEO_tdstElementPoints *GEO_p_stAllocElementPoints(ACP_tdxIndex xNumberOfPoints);

/* 0x0050CE70 */
GEO_tdstElementIndexedTriangles *GEO_p_stAllocElementIndexedTriangles(ACP_tdxIndex xNbFaces, ACP_tdxIndex xNbElementUV, ACP_tdxIndex xNbUVStages)
{
    GEO_tdstElementIndexedTriangles *p_stLocalElement;

    GEO_M_CPAMalloc(p_stLocalElement, GEO_tdstElementIndexedTriangles *, sizeof(GEO_tdstElementIndexedTriangles), E_uwGEONotEnoughtMemory);
    if (xNbFaces)
    {
        GEO_M_CPAMalloc(p_stLocalElement->d_stListOfFacesTripled, GEO_tdstTripledIndex *, xNbFaces * sizeof(GEO_tdstTripledIndex), E_uwGEONotEnoughtMemory);
        if (xNbUVStages)
        {
            GEO_M_CPAMalloc(p_stLocalElement->d_stListOfFacesTripledIndexUV, GEO_tdstTripledIndex *, xNbUVStages * xNbFaces * sizeof(GEO_tdstTripledIndex), E_uwGEONotEnoughtMemory);
        }
        else
            p_stLocalElement->d_stListOfFacesTripledIndexUV = NULL;
        GEO_M_CPAMalloc(p_stLocalElement->d_stListOfFacesNormals, MTH3D_tdstVector *, xNbFaces * sizeof(MTH3D_tdstVector), E_uwGEONotEnoughtMemory);
    }
    else
    {
        p_stLocalElement->d_stListOfFacesTripled = NULL;
        p_stLocalElement->d_stListOfFacesTripledIndexUV = NULL;
        p_stLocalElement->d_stListOfFacesNormals = NULL;
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(4, g_ucGEOModuleId, 0, 9, -1, 255, 255, NULL);
    }
    if (xNbElementUV)
    {
        GEO_M_CPAMalloc(p_stLocalElement->d_stListOfElementUV, ACP_tdst2DUVValues *, xNbElementUV * sizeof(ACP_tdst2DUVValues), E_uwGEONotEnoughtMemory);
    }
    else
        p_stLocalElement->d_stListOfElementUV = NULL;
    p_stLocalElement->xNbElementUV = xNbElementUV;
    p_stLocalElement->xNbUVStages = xNbUVStages;
    p_stLocalElement->xNbFaces = xNbFaces;
    p_stLocalElement->xNumberOfIndexsUsed = 0;
    p_stLocalElement->d_stListOfIndexUsedByThisElement = NULL;
    p_stLocalElement->xIndexOfParallelBox = -1;
    p_stLocalElement->bVisibleInPortal = 1;
    p_stLocalElement->xUnknown32 = 0;
    return p_stLocalElement;
}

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

void GEO_vSetRadiusOfIndexedSphere(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement, ACP_tdxIndex xNumberOfSphere, MTH_tdxReal xRadius)
{
    ((GEO_tdstElementSpheres *)hObject->d_stListOfElements[hElement])->d_stListOfSpheres[xNumberOfSphere].xRadius = xRadius;
}
