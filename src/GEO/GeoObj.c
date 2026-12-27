#include "MEC.h"
#include "GEO.h"
#include "GEO/GeoObj.h"
#include "GEO/Element.h"
#include "GEO/GeoMem.h"
#include "TMP/Tmp_Ext.h"
#include "MTH/MTH3D.h"
#include "GMT/GmtFunct.h"
#include <string.h>
#pragma intrinsic(memcpy)

#include <stdio.h>
#include "ERM/CpaError.h"
#define C_lMaxVertexPerObject 5000

#include "GEO/Fmd.h"

extern void* GEO_p_stAllocElementIndexedTriangles(short xNbFaces, short xNbElementUV, short xNbUVStages);

#include "GLI/Material.h"

extern long FUN_0040E530();

/* 0x0050CE10 */
void GEO_vCreateElementIndexedTriangles(GEO_tdstGeometricObject* hObject, short* p_hElement, short xNbFaces, short xNbElementUV, short xNbUVStages)
{
    short xElementToBuild;

    for (xElementToBuild = 0; xElementToBuild < hObject->xNbElements; xElementToBuild++)
    {
        if (hObject->d_xListOfElementsTypes[xElementToBuild] == 0)
            break;
    }
    if (xElementToBuild == hObject->xNbElements)
        return;
    hObject->d_xListOfElementsTypes[xElementToBuild] = 1;
    *p_hElement = xElementToBuild;
    hObject->d_stListOfElements[xElementToBuild] = GEO_p_stAllocElementIndexedTriangles(xNbFaces, xNbElementUV, xNbUVStages);
}

/* 0x0050D160 */
void GEO_xComputeNormalWeightedBySurf(
    MTH3D_tdstVector *p_stPResult,
    MTH3D_tdstVector *p_stPA,
    MTH3D_tdstVector *p_stPB,
    MTH3D_tdstVector *p_stPC)
{
    MTH3D_tdstVector stEdgeAB, stEdgeAC;

    MTH3D_M_vSubVector(&stEdgeAB, p_stPB, p_stPA);
    MTH3D_M_vSubVector(&stEdgeAC, p_stPC, p_stPA);

    MTH3D_M_vCrossProductVectorWithoutBuffer(p_stPResult, &stEdgeAB, &stEdgeAC);
}

/* 0x0050D220 */
void GEO_xComputeObjectNormals(GEO_tdstGeometricObject *p_stObj)
{
    MTH3D_tdstVector *p_stVertex, *p_stLastVertex, stNormalResult;
    GEO_tdstTripledIndex *p_stITStart, *p_stITLast;
    GEO_tdstElementIndexedTriangles *p_stLocalElement;
    ACP_tdxIndex      xIndex, xTriangleIndex;

    if (p_stObj->xNbPoints == 0)
        return;

    if (p_stObj->d_stListOfPointsNormals == NULL) {
        GEO_M_CPAMalloc(p_stObj->d_stListOfPointsNormals, MTH3D_tdstVector *,
            sizeof(MTH3D_tdstVector) * p_stObj->xNbPoints, E_uwGEONotEnoughtMemory);
    }

    p_stVertex     = p_stObj->d_stListOfPointsNormals;
    p_stLastVertex = p_stVertex + p_stObj->xNbPoints;
    for (; p_stVertex < p_stLastVertex; p_stVertex++)
        MTH3D_M_vNullVector(p_stVertex);

    for (xIndex = 0; xIndex < p_stObj->xNbElements; xIndex++) {
        if (p_stObj->d_xListOfElementsTypes[xIndex] == GEO_C_xElementIndexedTriangles) {
            p_stLocalElement = ((GEO_tdstElementIndexedTriangles *)p_stObj->d_stListOfElements[xIndex]);

            p_stITStart = p_stLocalElement->d_stListOfFacesTripled;
            p_stITLast = p_stITStart + p_stLocalElement->xNbFaces;
            for (xTriangleIndex = 0; p_stITStart < p_stITLast; p_stITStart++, xTriangleIndex++) {
                GEO_xComputeNormalWeightedBySurf(&stNormalResult,
                    p_stObj->d_stListOfPoints + p_stITStart->a3_xIndex[0],
                    p_stObj->d_stListOfPoints + p_stITStart->a3_xIndex[1],
                    p_stObj->d_stListOfPoints + p_stITStart->a3_xIndex[2]);
                p_stLocalElement->d_stListOfFacesNormals[xTriangleIndex] = stNormalResult;

                if (!MTH3D_M_bIsNullVector(&stNormalResult)) {
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[0],
                        p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[0], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[1],
                        p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[1], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[2],
                        p_stObj->d_stListOfPointsNormals + p_stITStart->a3_xIndex[2], &stNormalResult);
                    MTH3D_M_vNormalizeVector(&p_stLocalElement->d_stListOfFacesNormals[xTriangleIndex],
                        &p_stLocalElement->d_stListOfFacesNormals[xTriangleIndex]);
                }
            }
        }
        else if (p_stObj->d_xListOfElementsTypes[xIndex] == GEO_C_xElementFaceMapDescriptors) {

            GEO_tdstElementFaceMapDescriptors *p_stEl =
                (GEO_tdstElementFaceMapDescriptors *)p_stObj->d_stListOfElements[xIndex];
            GEO_tdstFaceMapTriangle *p_stFMStart = p_stEl->d_stListOfFacesQuadrupled;
            GEO_tdstFaceMapTriangle *p_stFMLast  = p_stFMStart + p_stEl->xNbFaces;
            for (xTriangleIndex = 0; p_stFMStart < p_stFMLast; p_stFMStart++, xTriangleIndex++) {
                GEO_xComputeNormalWeightedBySurf(&stNormalResult,
                    p_stObj->d_stListOfPoints + p_stFMStart->stFaceTripled.a3_xIndex[0],
                    p_stObj->d_stListOfPoints + p_stFMStart->stFaceTripled.a3_xIndex[1],
                    p_stObj->d_stListOfPoints + p_stFMStart->stFaceTripled.a3_xIndex[2]);
                p_stEl->d_stListOfFacesNormals[xTriangleIndex] = stNormalResult;

                if (!MTH3D_M_bIsNullVector(&stNormalResult)) {
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[0],
                        p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[0], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[1],
                        p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[1], &stNormalResult);
                    MTH3D_M_vAddVector(p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[2],
                        p_stObj->d_stListOfPointsNormals + p_stFMStart->stFaceTripled.a3_xIndex[2], &stNormalResult);
                    MTH3D_M_vNormalizeVector(&p_stEl->d_stListOfFacesNormals[xTriangleIndex],
                        &p_stEl->d_stListOfFacesNormals[xTriangleIndex]);
                }
            }
        }
    }

    p_stVertex     = p_stObj->d_stListOfPointsNormals;
    p_stLastVertex = p_stVertex + p_stObj->xNbPoints;
    for (; p_stVertex < p_stLastVertex; p_stVertex++) {
        if (MTH3D_M_bIsNullVector(p_stVertex))
        {   MTH3D_M_vSetVectorElements(p_stVertex, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);   }
        else
            MTH3D_M_vNormalizeVector(p_stVertex, p_stVertex);
    }
}

extern ACP_tdxHandleOfObject GEO_hAllocGeometricObject(ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
extern void GEO_vInitGeometricObject(ACP_tdxHandleOfObject p_stObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);

void GEO_xComputeIndexUsedByElements(GEO_tdstGeometricObject *p_stObj)
{
    GEO_tdstElementIndexedTriangles *p_stLocalElement;
    ACP_tdxIndex  xIndex, xTriangleIndex;
    unsigned long xObjIndex, xIndexCounter;
    unsigned char aDEF_ulCountBuffer[(C_lMaxVertexPerObject + 7) >> 3];

    if (p_stObj->xNbPoints > C_lMaxVertexPerObject)
    {
        char szText[200];

        sprintf(szText, "(GEO_xComputeIndexUsedByElements) Too much points in object : %d (C_lMaxVertexPerObject = %d)\n", p_stObj->xNbPoints, C_lMaxVertexPerObject);
        Erm_fn_iMessageBox(szText, "Info", 0);
    }

    for (xIndex = 0; xIndex < p_stObj->xNbElements; xIndex++) {
        if (p_stObj->d_xListOfElementsTypes[xIndex] == GEO_C_xElementIndexedTriangles) {
            p_stLocalElement = (GEO_tdstElementIndexedTriangles *)p_stObj->d_stListOfElements[xIndex];

            memset(aDEF_ulCountBuffer, 0, ((p_stObj->xNbPoints + 7) >> 3));

            for (xTriangleIndex = 0; xTriangleIndex < p_stLocalElement->xNbFaces; xTriangleIndex++) {
                xObjIndex = p_stLocalElement->d_stListOfFacesTripled[xTriangleIndex].a3_xIndex[0];
                aDEF_ulCountBuffer[xObjIndex >> 3] |= (unsigned char)(1 << (xObjIndex & 7));
                xObjIndex = p_stLocalElement->d_stListOfFacesTripled[xTriangleIndex].a3_xIndex[1];
                aDEF_ulCountBuffer[xObjIndex >> 3] |= (unsigned char)(1 << (xObjIndex & 7));
                xObjIndex = p_stLocalElement->d_stListOfFacesTripled[xTriangleIndex].a3_xIndex[2];
                aDEF_ulCountBuffer[xObjIndex >> 3] |= (unsigned char)(1 << (xObjIndex & 7));
            }

            p_stLocalElement->xNumberOfIndexsUsed = 0;
            for (xObjIndex = 0; xObjIndex < (((unsigned long)p_stObj->xNbPoints) + 7) >> 3; xObjIndex++) {
                if (aDEF_ulCountBuffer[xObjIndex] & 0x01) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x02) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x04) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x08) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x10) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x20) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x40) p_stLocalElement->xNumberOfIndexsUsed++;
                if (aDEF_ulCountBuffer[xObjIndex] & 0x80) p_stLocalElement->xNumberOfIndexsUsed++;
            }

            p_stLocalElement->d_stListOfIndexUsedByThisElement = (ACP_tdxIndex *)HMU_fn_p_vMalloc(sizeof(ACP_tdxIndex) * p_stLocalElement->xNumberOfIndexsUsed, 0);

            xIndexCounter = 0;
            for (xObjIndex = 0; xObjIndex < (((unsigned long)p_stObj->xNbPoints) + 7) >> 3; xObjIndex++) {
                if (aDEF_ulCountBuffer[xObjIndex] & 0x01) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 0);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x02) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 1);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x04) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 2);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x08) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 3);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x10) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 4);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x20) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 5);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x40) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 6);
                if (aDEF_ulCountBuffer[xObjIndex] & 0x80) p_stLocalElement->d_stListOfIndexUsedByThisElement[xIndexCounter++] = (ACP_tdxIndex)(xObjIndex*8 + 7);
            }
        }
    }
}

ACP_tdxHandleOfObject GEO_hAllocGeometricObject(
    ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    GEO_tdstGeometricObject *p_stObjectToCreate;

    GEO_M_CPAMalloc(p_stObjectToCreate, GEO_tdstGeometricObject *,
        sizeof(GEO_tdstGeometricObject), E_uwGEONotEnoughtMemory);

    p_stObjectToCreate->xNbElements = xNbElements;
    p_stObjectToCreate->xNbPoints   = xNbPoints;

    GEO_M_CPAMalloc(p_stObjectToCreate->d_xListOfElementsTypes, ACP_tdxIndex *,
        sizeof(ACP_tdxIndex) * xNbElements, E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stObjectToCreate->d_stListOfElements, void **,
        sizeof(void *) * xNbElements, E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stObjectToCreate->d_stListOfPoints, MTH3D_tdstVector *,
        sizeof(MTH3D_tdstVector) * xNbPoints, E_uwGEONotEnoughtMemory);
    GEO_M_CPAMalloc(p_stObjectToCreate->d_stListOfPointsNormals, MTH3D_tdstVector *,
        sizeof(MTH3D_tdstVector) * xNbPoints, E_uwGEONotEnoughtMemory);

    p_stObjectToCreate->d_stListOfEdges = NULL;
    p_stObjectToCreate->bIsStatic       = FALSE;

    return (ACP_tdxHandleOfObject)p_stObjectToCreate;
}

/* 0x0050DAA0 */
void GEO_vInitGeometricObject(ACP_tdxHandleOfObject p_stObjectToCreate, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    ACP_tdxIndex xInitCount;

    for (xInitCount = 0; xInitCount < xNbElements; xInitCount++)
        p_stObjectToCreate->d_xListOfElementsTypes[xInitCount] = 0;
    p_stObjectToCreate->xNbParallelBoxes = 0;
    p_stObjectToCreate->d_stListOfParallelBoxes = NULL;
    p_stObjectToCreate->ulType = 0;
    p_stObjectToCreate->d_dfVertexTransparency = 0;
    p_stObjectToCreate->bUsedForShadowDrawing = 1;
    p_stObjectToCreate->bUsedForShadowCreating = 1;
}

void GEO_vCreateGeometricObject(
    ACP_tdxHandleOfObject *p_hObject,
    ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    *p_hObject = GEO_hAllocGeometricObject(xNbPoints, xNbElements);
    GEO_vInitGeometricObject((GEO_tdstGeometricObject *)*p_hObject, xNbPoints, xNbElements);
    (*p_hObject)->xNbEdges = 0;
}

/* 0x0050DB20 */
void GEO_vSetPointOfObject(
    ACP_tdxHandleOfObject hObject,
    MTH3D_tdstVector *p_stPoint,
    ACP_tdxIndex xIndexOfPoint)
{
    *(hObject->d_stListOfPoints + xIndexOfPoint) = *p_stPoint;
}

/* 0x0050DB50 */
void GEO_vGetPointOfObject(
    ACP_tdxHandleOfObject hObject,
    MTH3D_tdstVector *p_stPoint,
    ACP_tdxIndex xIndexOfPoint)
{
    *p_stPoint = *(hObject->d_stListOfPoints + xIndexOfPoint);
}

extern void GEO_xComputeIndexUsedByElements(ACP_tdxHandleOfObject hObject);
extern void FUN_004158A0(ACP_tdxHandleOfObject hObject);
void GEO_vEndModifyObject(ACP_tdxHandleOfObject hObject)
{
    GEO_xComputeObjectNormals(hObject);
    GEO_xComputeIndexUsedByElements(hObject);
    GEO_vComputeObjectListOfParallelBox(hObject);
    FUN_004158A0(hObject);

    hObject->xBoudingSphereCenter = hObject->d_stListOfPoints[0];
    hObject->xBoudingSphereRadius = 0.0f;
    GEO_fn_vAddObjectToSphere(hObject, &hObject->xBoudingSphereCenter, &hObject->xBoudingSphereRadius);
}

/* 0x0050DBD0 */
void
GEO_vGetNormalOfGeometricObjectElement
(
        ACP_tdxHandleOfObject hObject,
        ACP_tdxIndex xElementIndex,
        ACP_tdxIndex xDataElementIndex,
        MTH3D_tdstVector *p_stNormal
)
{
  GEO_tdstElementIndexedTriangles *p_stElementIndexedTriangles;
  GEO_tdstElementFaceMapDescriptors *p_stElementFaceMapDescriptors;

  MTH3D_M_vNullVector ( p_stNormal );

  switch ( hObject->d_xListOfElementsTypes[xElementIndex] )
  {
    case GEO_C_xElementIndexedTriangles :
      p_stElementIndexedTriangles = (GEO_tdstElementIndexedTriangles *)(hObject->d_stListOfElements[xElementIndex]);

      MTH3D_M_vCopyVector ( p_stNormal, (p_stElementIndexedTriangles->d_stListOfFacesNormals + xDataElementIndex) );
    break;

    case GEO_C_xElementFaceMapDescriptors :
      p_stElementFaceMapDescriptors = (GEO_tdstElementFaceMapDescriptors *)(hObject->d_stListOfElements[xElementIndex]);

      MTH3D_M_vCopyVector ( p_stNormal, (p_stElementFaceMapDescriptors->d_stListOfFacesNormals + xDataElementIndex) );
    break;
  }
}

/* 0x0050DC60 */
ACP_tdxBool GEO_vGetFaceSurfaceSpeed(ACP_tdxHandleOfObject hObject,
							  ACP_tdxIndex xElement,
							  ACP_tdxIndex xFace,
							  MTH3D_tdstVector * p_vSpeed,
							  long _lMultiTextureIndex) {
	GEO_tdstElementIndexedTriangles * p_stElement;
	GEO_tdstTripledIndex * p_stListOfTripled;
	MTH3D_tdstVector * p_vA,* p_vB,* p_vC;
	ACP_tdst2DUVValues * p_uvA,* p_uvB,* p_uvC;
	long bScrollMode;
	MTH_tdxReal xUSpeed,xVSpeed;
	MTH2D_tdstVector vABCSpeed2D;

	MTH3D_M_vNullVector(p_vSpeed);

	if (hObject->d_xListOfElementsTypes[xElement] != GEO_C_xElementIndexedTriangles)
		return 0;

	p_stElement=hObject->d_stListOfElements[xElement];

	if (_lMultiTextureIndex == -1)
	{
		GLI_xGetMaterialTextureScrollingCoef(
			p_stElement->hVisualMaterial,
			0,
			&bScrollMode,
			&xUSpeed ,
			&xVSpeed );
	}
	else
	{
		FUN_0040E530(p_stElement->hVisualMaterial, _lMultiTextureIndex, &xUSpeed, &xVSpeed);
		bScrollMode = 1;
	}
	if (!bScrollMode)
		return 0;

	xUSpeed= MTH_M_xMul(MTH_M_xLongToReal(60),MTH_M_xNeg(xUSpeed));
	xVSpeed= MTH_M_xMul(MTH_M_xLongToReal(60),MTH_M_xNeg(xVSpeed));

    p_stListOfTripled = p_stElement->d_stListOfFacesTripled + xFace;
	p_vA = hObject->d_stListOfPoints + p_stListOfTripled->a3_xIndex[0];
	p_vB = hObject->d_stListOfPoints + p_stListOfTripled->a3_xIndex[1];
	p_vC = hObject->d_stListOfPoints + p_stListOfTripled->a3_xIndex[2];

    p_stListOfTripled = p_stElement->d_stListOfFacesTripledIndexUV + xFace;
	p_uvA = p_stElement->d_stListOfElementUV + p_stListOfTripled->a3_xIndex[0];
	p_uvB = p_stElement->d_stListOfElementUV + p_stListOfTripled->a3_xIndex[1];
	p_uvC = p_stElement->d_stListOfElementUV + p_stListOfTripled->a3_xIndex[2];

	{
		MTH2D_tdstMatrix mUVToABC,mABCToUV;
		MTH2D_tdstVector vUVSpeed,vAB,vAC;

		MTH2D_M_vSetVectorElements(&vUVSpeed,xUSpeed,xVSpeed);

		MTH2D_M_vSetVectorElements(&vAB,p_uvB->xU-p_uvA->xU,p_uvB->xV-p_uvA->xV);
		MTH2D_M_vSetVectorElements(&vAC,p_uvC->xU-p_uvA->xU,p_uvC->xV-p_uvA->xV);

		MTH2D_M_vSetVectorsInMatrix(&mABCToUV,&vAB,&vAC);
		MTH2D_M_vInverMatrix(&mUVToABC,&mABCToUV);

		MTH2D_M_vMulMatrixVectorWithoutBuffer(&vABCSpeed2D,&mUVToABC,&vUVSpeed);
	}

	{
		MTH3D_tdstMatrix mABCToXYZ;
		MTH3D_tdstVector vABCSpeed3D,vAB,vAC,vN;

		MTH3D_M_vSetVectorElements(&vABCSpeed3D,MTH2D_M_xGetXofVector(&vABCSpeed2D),MTH2D_M_xGetYofVector(&vABCSpeed2D),MTH_C_ZERO);

		MTH3D_M_vSubVector(&vAB,p_vB,p_vA);
		MTH3D_M_vSubVector(&vAC,p_vC,p_vA);
		MTH3D_M_vNullVector(&vN);

		MTH3D_M_vSetVectorsInMatrix(&mABCToXYZ,&vAB,&vAC,&vN);

		MTH3D_M_vMulMatrixVectorWithoutBuffer(p_vSpeed,&mABCToXYZ,&vABCSpeed3D);
	}
	return 1;
}

/* 0x0050DF70 */
void GEO_vCreateObjectListOfParallelBox(
    ACP_tdxHandleOfObject hObject,
    ACP_tdxIndex          xNumberOfParallelBoxes)
{
    ACP_tdxIndex xIndex;
    hObject->xNbParallelBoxes = xNumberOfParallelBoxes;
    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes != NULL) return;
    GEO_M_CPAMalloc(hObject->d_stListOfParallelBoxes, GEO_tdstParallelBox *,
        sizeof(GEO_tdstParallelBox) * hObject->xNbParallelBoxes, E_uwGEONotEnoughtMemory);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++) {

        hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xZ =
            hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xY =
            hObject->d_stListOfParallelBoxes[xIndex].stMinPoint.xX = MTH_C_InfinitPlus;
        hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xZ =
            hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xY =
            hObject->d_stListOfParallelBoxes[xIndex].stMaxPoint.xX = MTH_C_InfinitMinus;
    }
}

/* 0x0050E000 */
void GEO_vComputeObjectListOfParallelBox(ACP_tdxHandleOfObject hObject)
{
    ACP_tdxIndex xIndex;
    if (hObject->xNbParallelBoxes == 0) return;
    if (hObject->d_stListOfParallelBoxes == NULL)
        GEO_vCreateObjectListOfParallelBox(hObject, hObject->xNbParallelBoxes);
    for (xIndex = 0; xIndex < hObject->xNbParallelBoxes; xIndex++)
        GEO_vComputeObjectParallelBox(hObject, xIndex);
}

/* 0x0050E040 */
GEO_tdxHandleToParallelBox GEO_hGetParallelBox(
    ACP_tdxHandleOfObject hObject,
    ACP_tdxIndex          xParallelBox)
{
    if (xParallelBox < hObject->xNbParallelBoxes)
        return hObject->d_stListOfParallelBoxes + xParallelBox;
    return NULL;
}

#include "GLI/Vpt3D.h"
#include "POS/PosProto.h"

/* 0x0050E060 */
short GEO_xGetParallelBoxIndexOfElement(GEO_tdstGeometricObject* hObject, short xIndexElement)
{
    switch (hObject->d_xListOfElementsTypes[xIndexElement])
    {
        case 1:
            return ((GEO_tdstElementIndexedTriangles*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 2:
            return ((GEO_tdstElementFaceMapDescriptors*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 3:
            return ((GEO_tdstElementSprite*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 4:
            return ((GEO_tdstElementTMeshes*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 5:
            return ((GEO_tdstElementPoints*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 6:
            return ((GEO_tdstElementLines*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 7:
            return ((GEO_tdstElementSpheres*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 8:
            return ((GEO_tdstElementAlignedBoxes*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 9:
            return ((GEO_tdstElementCones*)hObject->d_stListOfElements[xIndexElement])->xIndexOfParallelBox;
        case 0:
        default:
            return -1;
    }
}

ACP_tdxHandleOfObject GEO_hAllocTMPGeometricObject(
    ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    GEO_tdstGeometricObject *p_stObjectToCreate;

    p_stObjectToCreate =
        (GEO_tdstGeometricObject *)TMP_M_p_Malloc(sizeof(GEO_tdstGeometricObject));

    p_stObjectToCreate->xNbElements = xNbElements;
    p_stObjectToCreate->xNbPoints   = xNbPoints;

    p_stObjectToCreate->d_xListOfElementsTypes =
        (ACP_tdxIndex *)TMP_M_p_Malloc(sizeof(ACP_tdxIndex) * xNbElements);

    p_stObjectToCreate->d_stListOfElements =
        (void **)TMP_M_p_Malloc(sizeof(void *) * xNbElements);

    p_stObjectToCreate->d_stListOfPoints =
        (MTH3D_tdstVector *)TMP_M_p_Malloc(sizeof(MTH3D_tdstVector) * xNbPoints);

    p_stObjectToCreate->d_stListOfPointsNormals =
        (MTH3D_tdstVector *)TMP_M_p_Malloc(sizeof(MTH3D_tdstVector) * xNbPoints);

    memset(p_stObjectToCreate->d_stListOfPoints, 0, sizeof(MTH3D_tdstVector) * xNbPoints);
    memset(p_stObjectToCreate->d_stListOfPointsNormals, 0, sizeof(MTH3D_tdstVector) * xNbPoints);

    p_stObjectToCreate->d_dfVertexTransparency = 0;
    p_stObjectToCreate->d_stListOfEdges        = NULL;
    p_stObjectToCreate->bIsStatic              = FALSE;

    return (ACP_tdxHandleOfObject)p_stObjectToCreate;
}

ACP_tdxHandleOfObject FUN_0050F0D0(ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements, ACP_tdxIndex xNbEdges)
{
    ACP_tdxHandleOfObject hObject = GEO_hAllocTMPGeometricObject(xNbPoints, xNbElements);

    hObject->d_stListOfEdges = TMP_M_p_Malloc(sizeof(*hObject->d_stListOfEdges) * xNbEdges);
    return hObject;
}

/* 0x0050F110 */
void GEO_vCreateTMPGeometricObject(ACP_tdxHandleOfObject *p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements)
{
    *p_hObject = GEO_hAllocTMPGeometricObject(xNbPoints, xNbElements);
    GEO_vInitGeometricObject(*p_hObject, xNbPoints, xNbElements);
    (*p_hObject)->xNbEdges = 0;
}

/* 0x0050F140 */
void GEO_vCreateTMPGeometricObjectWithEdges(ACP_tdxHandleOfObject *p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements, ACP_tdxIndex xNbEdges)
{
    *p_hObject = FUN_0050F0D0(xNbPoints, xNbElements, xNbEdges);
    GEO_vInitGeometricObject(*p_hObject, xNbPoints, xNbElements);
    (*p_hObject)->xNbEdges = xNbEdges;
}

GMT_tdxHandleToGameMaterial FUN_0050F180(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xIndex)
{
    GMT_tdxHandleToGameMaterial hMaterial;

    switch (hObject->d_xListOfElementsTypes[xElement])
    {
    case 1:
        return (GMT_tdxHandleToGameMaterial)((GEO_tdstElementIndexedTriangles *)hObject->d_stListOfElements[xElement])->hVisualMaterial;
    case 2:
        GEO_xGetFaceMapDescriptorGameMaterial(((GEO_tdstElementFaceMapDescriptors *)hObject->d_stListOfElements[xElement])->d_stListOfFacesQuadrupled[xIndex].hFaceMapDescriptor, &hMaterial);
        return hMaterial;
    case 7:
        return ((GEO_tdstElementSpheres *)hObject->d_stListOfElements[xElement])->d_stListOfSpheres[xIndex].hMaterial;
    case 8:
        return ((GEO_tdstElementAlignedBoxes *)hObject->d_stListOfElements[xElement])->d_stListOfAlignedBoxes[xIndex].hMaterial;
    }
    return NULL;
}

/* 0x0050F220 */
ACP_tdxBool GEO_bIsLookAt(GEO_tdstGeometricObject *p_stObj)
{
    return (ACP_tdxBool)p_stObj->ulType;
}

extern void MAT_fn_vInvertRotation(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hSource);

/* 0x0050F230 */
void GEO_vTurnLookAt(GEO_tdstGeometricObject *p_stObj, struct GLD_tdstViewportAttributes_ *hVpt, struct GLI_tdstCamera_ *_pstCameraFromPushBuffer, MAT_tdstTransformation *p_stCurrentMatrix)
{
    MAT_tdstTransformation hCameraPosInv;
    MTH3D_tdstVector stX, stY, stZ;
    MTH_tdxReal xNorm;

    if (_pstCameraFromPushBuffer == NULL)
        _pstCameraFromPushBuffer = *(struct GLI_tdstCamera_ **)hVpt->p_vSpecificToXD;
    MAT_fn_vInvertRotation(&hCameraPosInv, &_pstCameraFromPushBuffer->stMatrix);
    MTH3D_M_vSubVector(&stX, (MTH3D_tdstVector *)&hCameraPosInv.stTransformMatrix.stCol_3, (MTH3D_tdstVector *)&p_stCurrentMatrix->stTransformMatrix.stCol_3);
    if (MTH3D_M_bIsNullVector(&stX))
        return;
    MTH3D_M_vNormalizeVector(&stX, &stX);
    if (p_stObj->ulType == 3)
    {
        MTH3D_M_vCopyVector(&stY, (MTH3D_tdstVector *)&p_stCurrentMatrix->stTransformMatrix.stCol_1);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stZ, &stX, &stY);
        xNorm = MTH3D_M_xNormVector(&stZ);
        if (!(xNorm > 0.0f))
            return;
        xNorm = MTH_M_xInv(xNorm);
        MTH3D_M_vMulScalarVector(&stZ, xNorm, &stZ);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stX, &stY, &stZ);
    }
    else if (p_stObj->ulType == GEO_C_SemiLookAt)
    {
        MTH3D_M_vCopyVector(&stZ, (MTH3D_tdstVector *)&p_stCurrentMatrix->stTransformMatrix.stCol_2);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stY, &stZ, &stX);
        xNorm = MTH3D_M_xNormVector(&stY);
        if (!(xNorm > 0.0f))
            return;
        xNorm = MTH_M_xInv(xNorm);
        MTH3D_M_vMulScalarVector(&stY, xNorm, &stY);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stX, &stY, &stZ);
    }
    else
    {
        MTH3D_M_vCopyVector(&stZ, (MTH3D_tdstVector *)&hCameraPosInv.stTransformMatrix.stCol_1);
        MTH3D_M_vNormalizeVector(&stZ, &stZ);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stY, &stZ, &stX);
        xNorm = MTH3D_M_xNormVector(&stY);
        if (!(xNorm > 0.0f))
            return;
        xNorm = MTH_M_xInv(xNorm);
        MTH3D_M_vMulScalarVector(&stY, xNorm, &stY);
        MTH3D_M_vCrossProductVectorWithoutBuffer(&stZ, &stX, &stY);
    }
    MAT_fn_vSetRotationVectors(p_stCurrentMatrix, &stX, &stY, &stZ);
}
