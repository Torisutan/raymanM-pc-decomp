#ifndef _COL_COLLGOCO_H_
#define _COL_COLLGOCO_H_

#include "acp_base.h"
#include "HDL/HDL.h"
#include "MTH/MTH3D.h"
#include "POS.h"
#include "GEO.h"
#include "COL/OctreeGO.h"

#define COL_C_xMaxStaticPoints  500
#define COL_C_xMaxStaticEdges   500
#include "COL/Box.h"

#define COL_C_ulDynamicEltWithStaticPts 0x000000F0
#define COL_C_ulDynamicEdgWithStaticEdg 0x00000100
#define COL_C_ulDynamicEdgWithStaticElt 0x00000600
#define COL_C_ulDynamicEltWithStaticEdg 0x00001800
#define COL_C_ulDynamicEltWithStaticElt 0x01FFE000
#define COL_C_ulDynamicSphWithStaticEdg 0x00000800
#define COL_C_ulDynamicSphWithStaticITr 0x00020000
#define COL_C_ulDynamicSphWithStaticSph 0x00080000
#define COL_C_ulDynamicSphWithStaticElt 0x001E0000
#define COL_C_ulDynamicAllWithStaticAll 0x01FFFFFF
#define COL_C_xMaxStaticBoundingBoxes   50

#define COL_C_xMaxNumberOfCollisions 75

#ifndef COL_C_xHighEdgeEntity
#define COL_C_xTriangleEntity   1
#define COL_C_xSphereEntity     3
#define COL_C_xAlignedBoxEntity 4
#define COL_C_xHighEdgeEntity   7
#define COL_C_xLowEdgeEntity    8
#define COL_C_xNoEntity         99
#endif

typedef struct COL_tdstCollisionCase_
{
    MTH_tdxReal      xCollisionTime;
    MTH3D_tdstVector stCollisionNormal;
    MTH3D_tdstVector stCollisionPoint;
    void            *hDynamicMaterial;
    void            *hStaticMaterial;
    void            *p_vParameter1;
    long             sParameter2;
    ACP_tdxIndex     xDynamicGeomEntity;
    ACP_tdxIndex     xStaticGeomEntity;
    MTH3D_tdstVector stTranslation;
    MTH3D_tdstVector stMovement;
    MTH3D_tdstVector stEndPosition;
    MTH_tdxReal      xSphereRadius;
    MTH_tdxReal      m_xSlide1;
    MTH_tdxReal      m_xRebound1;
    MTH_tdxReal      m_xSlide2;
    MTH_tdxReal      m_xRebound2;
} COL_tdstCollisionCase;

struct GEO_tdstDoubledIndex_;

typedef struct COL_tdstGVForCollision_
{
	struct MTH3D_tdstVector_* p_stVertex1;
	struct MTH3D_tdstVector_ stEdgeVector;
	struct MTH3D_tdstVector_* p_stVertex2;
	struct MTH3D_tdstVector_ stDinST0Point;
	float xDynamicRadius;
	struct MAT_tdstTransformation_* p_stStaticGeomObjMatrix;
	struct MTH3D_tdstVector_ stDinST1Point;
	struct MTH3D_tdstVector_ stDinST01Vector;
	struct GMT_tdstGameMaterial_* hDynamicMaterial;
	struct GMT_tdstGameMaterial_* hStaticMaterial;
	void* p_vParameter1;
	short sParameter2;
	struct COL_tdstCollideObject_* p_stStaticColObj;
	struct COL_tdstElementIndexedTriangles_* p_stStaticElementIndexedTriangles;
	unsigned int ulSelectedCollisionCases;
	short xStaticElementIndex;
	short xStaticIndexedTriangleIndex;
	struct COL_tdstIndexedSphere_* p_stDynamicIndexedSphere;
	struct COL_tdstOctree_* p_stOctree;
	unsigned char bStaticGeomObjHasNoTransformationMatrix;
	unsigned char bDynamicGeomObjHasZoomInsteadOfScale;
	struct COL_tdstCollideObject_* p_stDynamicColObj;
	struct MAT_tdstTransformation_* p_stT0DynamicGeomObjMatrix;
	struct MAT_tdstTransformation_* p_stT1DynamicGeomObjMatrix;
	struct MAT_tdstTransformation_ stInvMatrix;
	struct MAT_tdstTransformation_ stD2ST0TransformMatrix;
	struct MAT_tdstTransformation_ stD2ST1TransformMatrix;
	struct MAT_tdstTransformation_ stS2DT0TransformMatrix;
	struct MAT_tdstTransformation_ stS2DT1TransformMatrix;
	float xStaticScale;
	struct COL_tdstElementSpheres_* p_stDynamicElementSpheres;
	struct COL_tdstElementSpheres_* p_stStaticElementSpheres;
	int lBitsFieldOfIndexedSpheresInCollision;
	struct COL_tdstIndexedSphere_* p_stStaticIndexedSphere;
	struct MTH3D_tdstVector_ stSwapDinST0Point;
	struct MTH3D_tdstVector_* p_stDynamicCenter;
	struct MTH3D_tdstVector_* p_stStaticCenter;
	float xSwapRadius;
	unsigned char bUseEnlargeSphere;
	short xNumberOfSelectedNodes;
	struct COL_tdstOctreeNode_* aDEF_pstSelectedNode[100];
	float aDEF_xSelectedT[100];
	struct COL_tdstElementAlignedBoxes_* p_stDynamicElementAlignedBoxes;
	short xDynamicIndexedAlignedBoxIndex;
	struct COL_tdstIndexedAlignedBox_* p_stDynamicIndexedAlignedBox;
	struct MTH3D_tdstVector_* p_stDynamicMinPoint;
	struct MTH3D_tdstVector_* p_stDynamicMaxPoint;
	struct MTH3D_tdstVector_ stDinST0MaxPoint;
	struct MTH3D_tdstVector_ stDinST0MinPoint;
	struct MTH3D_tdstVector_ stDinST1MaxPoint;
	struct MTH3D_tdstVector_ stDinST1MinPoint;
	struct MTH3D_tdstVector_ a8_stDinST08VBox[8];
	struct MTH3D_tdstVector_ a8_stDinST18VBox[8];
	struct MTH3D_tdstVector_ a8_stDinST01Vect[8];
	short xStaticIndexedSphereIndex;
	struct COL_tdstElementAlignedBoxes_* p_stStaticElementAlignedBoxes;
	struct COL_tdstIndexedAlignedBox_* p_stStaticIndexedBox;
	struct MTH3D_tdstVector_* p_stStaticMinPoint;
	struct MTH3D_tdstVector_* p_stStaticMaxPoint;
	struct MTH3D_tdstVector_ StaticMinPoint;
	struct MTH3D_tdstVector_ StaticMaxPoint;
	struct MTH3D_tdstVector_ a8_stStatic8VBox[8];
} COL_tdstGVForCollision;

extern COL_tdstCollisionCase COL_g_stCollisionCase [COL_C_xMaxNumberOfCollisions + 1];

extern COL_tdstGVForCollision COL_g_stGVForCol;
extern long COL_g_lNbElementsInTable;

void __cdecl COL_fn_vAddInStaticCollisionTable(MTH_tdxReal       _xT,
                                               MTH3D_tdstVector *_p_stTranslation,
                                               MTH3D_tdstVector *_p_stHit,
                                               MTH3D_tdstVector *_p_stNormal,
                                               void             *_hDynMat,
                                               void             *_hStatMat,
                                               ACP_tdxIndex      _xDynamicGeomEntity,
                                               ACP_tdxIndex      _xStaticGeomEntity,
                                               void             *_p_vParameter1,
                                               short             _sParameter2,
                                               MTH3D_tdstVector *_p_stMovement,
                                               MTH_tdxReal       _xSphereRadius,
                                               MTH3D_tdstVector *_p_stEndPosition);

#endif
