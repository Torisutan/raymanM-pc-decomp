#ifndef __COLLOBJ_H__
#define __COLLOBJ_H__

#include "acp_base.h"
#include "MTH/MTH3D.h"
#include "HDL/HDL.h"
#include "HDL/GmtHandl.h"
#include "GEO.h"

typedef struct COL_tdstTripledIndex_
{
	ACP_tdxIndex a3_xIndex[3];
} COL_tdstTripledIndex;

typedef struct COL_tdstElementIndexedTriangles_
{
	GMT_tdxHandleToGameMaterial	hMaterial;
	COL_tdstTripledIndex		*d_stListOfFacesTripled;
	MTH3D_tdstVector			*d_stListOfFacesNormals;
	ACP_tdxIndex				xNbFaces;
	ACP_tdxIndex				xIndexOfParallelBox;
	GEO_tdstElementIndexedTriangles	*p_stGeometricElementForVisualisation;
	COL_tdstTripledIndex		*d_stListOfFacesEdges;
	MTH3D_tdstVector			*d_stListOfEdgesNormals;
	MTH_tdxReal					*d_xListOfEdgesCoeff;
	ACP_tdxIndex				xNbEdges;
} COL_tdstElementIndexedTriangles;

typedef struct COL_tdstIndexedSphere_
{
	MTH_tdxReal					xRadius;
	GMT_tdxHandleToGameMaterial	hMaterial;
	ACP_tdxIndex				xCenterPoint;
} COL_tdstIndexedSphere;

typedef struct COL_tdstElementSpheres_
{
	COL_tdstIndexedSphere		*d_stListOfSpheres;
	ACP_tdxIndex				xNbSpheres;
	ACP_tdxIndex				xIndexOfParallelBox;
} COL_tdstElementSpheres;

typedef struct COL_tdstIndexedAlignedBox_
{
	ACP_tdxIndex				xMinPoint;
	ACP_tdxIndex				xMaxPoint;
	GMT_tdxHandleToGameMaterial	hMaterial;
} COL_tdstIndexedAlignedBox;

typedef struct COL_tdstElementAlignedBoxes_
{
	COL_tdstIndexedAlignedBox	*d_stListOfAlignedBoxes;
	ACP_tdxIndex				xNbAlignedBoxes;
	ACP_tdxIndex				xIndexOfParallelBox;
} COL_tdstElementAlignedBoxes;

typedef struct COL_tdstParallelBox_
{
	MTH3D_tdstVector			stMinPoint;
	MTH3D_tdstVector			stMaxPoint;
} COL_tdstParallelBox;

typedef struct COL_tdstCollideObject_
{
	ACP_tdxIndex				xNbPoints;
	ACP_tdxIndex				xNbElements;
	ACP_tdxIndex				xNbParallelBoxes;
	MTH3D_tdstVector			*d_stListOfPoints;
	ACP_tdxIndex				*d_xListOfElementsTypes;
	void						**d_stListOfElements;
	struct COL_tdstOctree_		*p_stOctree;
	COL_tdstParallelBox			*d_stListOfParallelBoxes;
	MTH_tdxReal					xBoudingSphereRadius;
	MTH3D_tdstVector			xBoudingSphereCenter;
} COL_tdstCollideObject;

typedef struct COL_tdstBoundingSphere_
{
	MTH3D_tdstVector			stCenterPoint;
	MTH_tdxReal					xRadius;
} COL_tdstBoundingSphere;

MTH3D_tdstVector *COL_fn_pGetCenterPointOfBoundingSphere(COL_tdstBoundingSphere *_hBoundingSphere);
MTH_tdxReal COL_fn_xGetRadiusOfBoundingSphere(COL_tdstBoundingSphere *_hBoundingSphere);

COL_tdstCollideObject *FUN_00509940(ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
void FUN_005099A0(COL_tdstCollideObject *hObject);
void COL_vCreateObjectListOfParallelBox(COL_tdstCollideObject *hObject, ACP_tdxIndex xNumberOfParallelBoxes);
void COL_vComputeObjectParallelBox(COL_tdstCollideObject *hObject, ACP_tdxIndex xParallelBox);
void FUN_00509DE0(COL_tdstCollideObject *hObject);
void COL_vEndModifyObject(COL_tdstCollideObject *hObject);
ACP_tdxIndex COL_xGetElementType(COL_tdstCollideObject *hObject, ACP_tdxIndex xElement);
void COL_vSetPointOfObject(COL_tdstCollideObject *hObject, MTH3D_tdstVector *p_stPoint, ACP_tdxIndex xIndexOfPoint);
void COL_vGetPointOfObject(COL_tdstCollideObject *hObject, MTH3D_tdstVector *p_stPoint, ACP_tdxIndex xIndexOfPoint);
void COL_vCreateCollideObject(COL_tdstCollideObject **p_hObject, ACP_tdxIndex xNbPoints, ACP_tdxIndex xNbElements);
ACP_tdxIndex COL_xGetCollideObjectNumberOfPoints(COL_tdstCollideObject *hObject);
ACP_tdxIndex COL_xGetParallelBoxIndexOfElement(COL_tdstCollideObject *hObject, ACP_tdxIndex xIndexElement);
void COL_vGetNormalOfGeometricObjectElement(COL_tdstCollideObject *hObject, ACP_tdxIndex xElementIndex, ACP_tdxIndex xDataElementIndex, MTH3D_tdstVector *p_stNormal);
MTH3D_tdstVector *COL_fn_pGetMinPointOfParallelBox(COL_tdstParallelBox *_p_stParallelBox);
MTH3D_tdstVector *COL_fn_pGetMaxPointOfParallelBox(COL_tdstParallelBox *_p_stParallelBox);
void COL_fn_vGetInfoFromGeometricSphere(MTH3D_tdstVector *_p_stSphereCenter, MTH_tdxReal *_p_xSphereRadius, COL_tdstCollideObject *_hBoundingVolume);
void COL_fn_vAddObjectToSphere(COL_tdstCollideObject *_hGeometricObject, MTH3D_tdstVector *_p_stSphereCenter, MTH_tdxReal *_p_xSphereRadius);
COL_tdstCollideObject *COL_fn_hTransformTableOfObjectInOneObjectForGAM(COL_tdstCollideObject *_hGeoObj, COL_tdstCollideObject **a_hTableOfGeoObj, ACP_tdxIndex xNbOfObjects);

void COL_vCreateElementSpheres(COL_tdstCollideObject *hObject, ACP_tdxIndex *p_hElement, ACP_tdxIndex xNbSpheres);
GMT_tdxHandleToGameMaterial COL_hGetGameMaterialOfIndexedSphere(COL_tdstCollideObject *hObject, ACP_tdxIndex hElement, ACP_tdxIndex xNumberOfSphere);
ACP_tdxIndex COL_lGetIndexedSphereNbSpheres(COL_tdstCollideObject *hObject, ACP_tdxIndex hElement);
void COL_vSetRadiusOfIndexedSphere(COL_tdstCollideObject *hObject, ACP_tdxIndex hElement, ACP_tdxIndex xNumberOfSphere, MTH_tdxReal xRadius);
void COL_vCreateElementAlignedBoxes(COL_tdstCollideObject *hObject, ACP_tdxIndex *p_hElement, ACP_tdxIndex xNbAlignedBoxes);
void COL_vGetMinMaxPointOfIndexedAlignedBox(COL_tdstCollideObject *hObject, ACP_tdxIndex hElement, ACP_tdxIndex xNumberOfAlignedBox, ACP_tdxIndex *p_xMinPoint, ACP_tdxIndex *p_xMaxPoint);
GMT_tdxHandleToGameMaterial COL_hGetGameMaterialOfIndexedAlignedBox(COL_tdstCollideObject *hObject, ACP_tdxIndex hElement, ACP_tdxIndex xNumberOfAlignedBox);

#endif
