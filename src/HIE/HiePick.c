#include "SND/SND.h"
#include "SPO.h"
#include "HIE/Specif/PC_HiePick.h"
#include "MTH/MTH_flt.h"
#include "AI.h"
#include "COL/Inters.h"
#include "INT/IntersGO.h"
#include "PO/POProto.h"
#include "IPO/IPOFunct.h"
#include "PCS/PCS_Prt.h"
#include "GLI/VisuSet.h"

MTH_tdxReal VoidReal;
ACP_tdxHandleOfObject GeoHandle;

unsigned long g_ulSpoMask = 0;

#include "HIE/HieSpObj.h"

#include "GAM/ZdxStuff.h"

#include "GAM/Actions/StdGame.h"
#include "GAM/ToolCam.h"

#include "SPO/HieExt.h"

#include "PIC/Picking.h"

#include "GEO/GeoObj.h"
#include "GEO/GeoBdVol.h"
#include "SCT/SectExt.h"

#include "SCT/Sector.h"
#include "GAM.h"
#include "GAM/Actions/SectInfo.h"
#include "SPO/HiePick.h"
#include "GMT/GmtFunct.h"
#include "COL/CollObj.h"

#define M_hGetRepositionZoneFromPo(Po) \
    (GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(Po), 0, &VoidReal, &GeoHandle), GeoHandle)

static __inline void HiePick_vCopyTranslationVector(MTH3D_tdstVector *_p_stTrs, MTH3D_tdstVector *_p_stMatrixTrs)
{
    *_p_stTrs = *_p_stMatrixTrs;
}
#define HiePick_vGetTranslationVector(_hMatrix, _p_stTrs) \
    HiePick_vCopyTranslationVector((_p_stTrs), POS_fn_vGetTranslationVectorReadOnly(_hMatrix))

short fn_xIntersectSegmentWithRepositioningSuperObject( MTH3D_tdstVector *p_stVertexA, MTH3D_tdstVector *p_stVectAB, HIE_tdstSuperObject *_hSprObj, HIE_tdstPickInfo *p_stPickInfo, short *p_xNbPickInfo);
extern unsigned char SHW_g_bCurrentlyDrawingShadow;

ACP_tdxBool HIE_bIntersectSegmentWithFirstSuperObject( MTH3D_tdstVector *_p_stVertexA, MTH3D_tdstVector *_p_stVectAB, HIE_tdstSuperObject *hSprObj, MTH3D_tdstVector *_p_stHit, MTH3D_tdstVector *_p_stNormal, HIE_tdstSuperObject **_p_hSprObjHit, struct GMT_tdstCollideMaterial_ **_p_hColMat);

extern struct COL_tdstCollideObject_ *fn_hMakeOneObjectFromManyZdx(unsigned char _ucZoneType, HIE_tdstSuperObject *_hCharacter);
extern void GEO_vGetGameMaterialOfIndexedTriangles(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, struct GMT_tdstGameMaterial_ **p_hMaterial);
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *VectDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *VectA);
extern void MAT_fn_vApplyOnVector(MTH3D_tdstVector *VectDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *VectA);
extern void MAT_fn_vInvert(MAT_tdstTransformation *_hDest, MAT_tdstTransformation *_hSource);
extern float MAT_fn_xGetMaxScale(MAT_tdstTransformation *_hTransform);
extern MTH3D_tdstVector *COL_fn_pGetMinPointOfParallelBox(void *_hBox);
extern MTH3D_tdstVector *COL_fn_pGetMaxPointOfParallelBox(void *_hBox);
extern float COL_fn_xGetRadiusOfBoundingSphere(void *_hSphere);
extern unsigned char INT_fn_bDetectIntersectSegmentWithFaceOfGeometricObject(MTH3D_tdstVector *p_stVertexA, MTH3D_tdstVector *p_stVectAB, ACP_tdxHandleOfObject p_stGeomObj);
extern unsigned char INT_fn_bDetectIntersectSegmentWithFaceOfCollideObject(MTH3D_tdstVector *p_stVertexA, MTH3D_tdstVector *p_stVectAB, struct COL_tdstCollideObject_ *p_stGeomObj);

unsigned char fn_bDetectIntersectSegmentWithBoundingSphere(MAT_tdstTransformation *_p_stCurrentMatrix, MTH3D_tdstVector *_p_stVertexA, MTH3D_tdstVector *_p_stVectAB, void *_hBoundingSphere)
{
    MTH3D_tdstVector stGlobalSphereCenter;
    MTH_tdxReal xScaledRadius;

    MAT_fn_vApplyOnVertex(&stGlobalSphereCenter, _p_stCurrentMatrix, COL_fn_pGetMinPointOfParallelBox(_hBoundingSphere));
    xScaledRadius = COL_fn_xGetRadiusOfBoundingSphere(_hBoundingSphere);
    xScaledRadius *= MAT_fn_xGetMaxScale(_p_stCurrentMatrix);
    return INT_fn_bDetectIntersectSegmentWithSphere(_p_stVertexA, _p_stVectAB, &stGlobalSphereCenter, xScaledRadius);
}

/* 0x00409070 */
short HIE_bIntersectSegmentWithSuperObject(
    MTH3D_tdstVector    *p_stVertexA,
    MTH3D_tdstVector    *p_stVectAB,
    HIE_tdstSuperObject *hSprObj,
    HIE_tdstPickInfo    *p_stPickInfo)
{
    short xNbPickInfo = 0, xReturnValue;

    HIE_fn_bLoadIdentity();
    xReturnValue = fn_xIntersectSegmentWithRepositioningSuperObject(
        p_stVertexA, p_stVectAB, hSprObj, p_stPickInfo, &xNbPickInfo);
    HIE_fn_bPopMatrix();
    return xReturnValue;
}

char HIE_cDetectObjectIntersectSegmentWithSuperObject(MTH3D_tdstVector *p_stVertexA, MTH3D_tdstVector *p_stVectAB, HIE_tdstSuperObject *_hSprObj, char cTypeOfSearch, long *a_lHandleOnResult, short *p_NbOfObjectsFound)
{
    static void *hBoundingSphere;
    static void *hParallelBox;
    static ACP_tdxHandleOfObject hSentGeometricObject;
    static struct COL_tdstCollideObject_ *hSentCollideObject;
    static MTH3D_tdstVector *p_stTranslation;
    static unsigned char bBoxBoundingVolume;
    static MTH3D_tdstVector stMinPoint;
    static MTH3D_tdstVector stMaxPoint;
    static unsigned char bIntersect;
    static long lType;
    static MTH3D_tdstVector stVertexALocal, stVectAB;
    static MAT_tdstTransformation stInvMatrix;
    HIE_tdstSuperObject *hChild;
    long a_lTempHandleOnResult[50];

    *p_NbOfObjectsFound = 0;
    hBoundingSphere = NULL;
    hParallelBox = NULL;
    hSentGeometricObject = NULL;
    hSentCollideObject = NULL;
    if ((unsigned char)(_hSprObj->ulFlags & 2) && (_hSprObj->ulFlags & 1))
        return 0;
    p_stTranslation = (MTH3D_tdstVector *)&_hSprObj->hGlobalMatrix->stTransformMatrix.stCol_3;
    bBoxBoundingVolume = (unsigned char)(_hSprObj->ulFlags & 0x10);
    if (bBoxBoundingVolume)
    {
        hParallelBox = _hSprObj->hVisualBoundingVolume;
        if (hParallelBox)
        {
            MTH3D_tdstVector *p_stMinPoint;
            MTH3D_tdstVector *p_stMaxPoint;

            p_stMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
            MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint, p_stTranslation);
            MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint, p_stTranslation);
        }
    }
    else
        hBoundingSphere = _hSprObj->hVisualBoundingVolume;
    if (!hBoundingSphere && !hParallelBox)
        bIntersect = 1;
    else if (!bBoxBoundingVolume)
        bIntersect = fn_bDetectIntersectSegmentWithBoundingSphere(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), p_stVertexA, p_stVectAB, hBoundingSphere);
    else
        bIntersect = INT_fn_bDetectIntersectSegmentWithBox(p_stVertexA, p_stVectAB, &stMinPoint, &stMaxPoint, NULL);
    if (bIntersect)
    {
        lType = HIE_fn_ulGetSuperObjectType(_hSprObj);
        if (lType & 0x600)
        {
            hSentGeometricObject = NULL;
            hSentCollideObject = NULL;
        }
        else if (lType & 0x18)
        {
            hSentGeometricObject = M_hGetRepositionZoneFromPo((void *)HIE_fn_hGetSuperObjectObject(_hSprObj));
            hSentCollideObject = NULL;
        }
        else if (lType & 0x60)
        {
            hSentGeometricObject = M_hGetRepositionZoneFromPo(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            hSentCollideObject = NULL;
        }
        else if (lType == 2)
        {
            hSentGeometricObject = NULL;
            hSentCollideObject = fn_hMakeOneObjectFromManyZdx(3, _hSprObj);
        }
        if (hSentGeometricObject || hSentCollideObject)
        {
            if ((unsigned char)(_hSprObj->ulFlags & 4))
            {
                MTH3D_M_vSubVector(&stVertexALocal, p_stVertexA, p_stTranslation);
                MTH3D_M_vCopyVector(&stVectAB, p_stVectAB);
            }
            else
            {
                MAT_fn_vInvert(&stInvMatrix, _hSprObj->hGlobalMatrix);
                MAT_fn_vApplyOnVertex(&stVertexALocal, &stInvMatrix, p_stVertexA);
                MAT_fn_vApplyOnVector(&stVectAB, &stInvMatrix, p_stVectAB);
            }
            if (hSentGeometricObject && INT_fn_bDetectIntersectSegmentWithFaceOfGeometricObject(&stVertexALocal, &stVectAB, hSentGeometricObject))
            {
                if (cTypeOfSearch == 0)
                {
                    *a_lHandleOnResult = (long)hSentGeometricObject;
                    *p_NbOfObjectsFound = 1;
                    return 1;
                }
                else if (*p_NbOfObjectsFound < 50)
                {
                    a_lHandleOnResult[*p_NbOfObjectsFound] = (long)hSentGeometricObject;
                    (*p_NbOfObjectsFound)++;
                }
            }
            if (hSentCollideObject && INT_fn_bDetectIntersectSegmentWithFaceOfCollideObject(&stVertexALocal, &stVectAB, hSentCollideObject))
            {
                if (cTypeOfSearch == 0)
                {
                    *a_lHandleOnResult = (long)hSentCollideObject;
                    *p_NbOfObjectsFound = 1;
                    return 2;
                }
            }
        }
    }
    if (bIntersect || (unsigned char)((_hSprObj->ulFlags & 0x200) >> 8))
    {
        for (hChild = _hSprObj->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        {
            if (HIE_fn_ulGetSuperObjectType(hChild) != 2)
            {
                char cTempResult;
                short TempNb;
                short i;

                cTempResult = HIE_cDetectObjectIntersectSegmentWithSuperObject(p_stVertexA, p_stVectAB, hChild, cTypeOfSearch, a_lTempHandleOnResult, &TempNb);
                if (cTypeOfSearch == 0)
                {
                    if (cTempResult != 0)
                    {
                        *a_lHandleOnResult = a_lTempHandleOnResult[0];
                        return cTempResult;
                    }
                }
                else
                {
                    for (i = 0; i < TempNb; i++)
                    {
                        if (*p_NbOfObjectsFound < 50)
                        {
                            a_lHandleOnResult[*p_NbOfObjectsFound] = a_lTempHandleOnResult[i];
                            (*p_NbOfObjectsFound)++;
                        }
                        else
                            break;
                    }
                }
            }
        }
    }
    if (cTypeOfSearch == 0)
    {
        *a_lHandleOnResult = 0;
        *p_NbOfObjectsFound = 0;
        return 0;
    }
    return 3;
}

ACP_tdxBool HIE_bDetectIntersectSegmentWithSuperObject(MTH3D_tdstVector *p_stVertexA, MTH3D_tdstVector *p_stVectAB, HIE_tdstSuperObject *_hSprObj)
{
    short NumberOfObjectsFound = 0;
    long lResult;

    return (ACP_tdxBool)(HIE_cDetectObjectIntersectSegmentWithSuperObject(p_stVertexA, p_stVectAB, _hSprObj, 0, &lResult, &NumberOfObjectsFound) != 0);
}

short fn_xIntersectSegmentWithRepositioningSuperObject(MTH3D_tdstVector* p_stVertexA, MTH3D_tdstVector* p_stVectAB, HIE_tdstSuperObject* _hSprObj, HIE_tdstPickInfo* p_stPickInfo, short* p_xNbPickInfo)
{
    static void* hBoundingSphere;
    static void* hParallelBox;
    static struct COL_tdstCollideObject_* hSentObject;
    static MTH3D_tdstVector stMinPoint;
    static MTH3D_tdstVector stMaxPoint;
    static unsigned char bBoxBoundingVolume;
    static unsigned char bIntersect;
    static long lType;
    static MTH3D_tdstVector stVertexALocal;
    static MTH3D_tdstVector stVectAB;
    static MAT_tdstTransformation stInvMatrix;
    static GLI_tdstPickedObject stPickedObject;
    void* hCollSet;
    MTH3D_tdstVector* p_stMaxPoint;
    MTH3D_tdstVector* p_stMinPoint;
    unsigned long ulSpoFlags;
    HIE_tdstSuperObject* hChild;

    ulSpoFlags = _hSprObj->ulFlags;
    if (!SHW_g_bCurrentlyDrawingShadow && HIE_fn_SO_bIsNotPickable(_hSprObj))
        return *p_xNbPickInfo;

    lType = _hSprObj->ulTypeOfLinkedObject;
    if (lType != 2) {
        if (ulSpoFlags & g_ulSpoMask)
            return *p_xNbPickInfo;
    } else {
        if (!fn_ulStandardGameGetCustomBitsSO(_hSprObj) & 0x200)
            return *p_xNbPickInfo;
    }

    hBoundingSphere = NULL;
    hParallelBox = NULL;
    hSentObject = NULL;
    HIE_fn_vPushMatrix(_hSprObj);

    bBoxBoundingVolume = ulSpoFlags & 0x10;
    if (bBoxBoundingVolume) {
        hParallelBox = (void*)_hSprObj->hCollideBoundingVolume;
        if (hParallelBox) {
            MTH3D_tdstVector* p_stTranslation;

            p_stMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
            p_stTranslation = (MTH3D_tdstVector*)&_hSprObj->hGlobalMatrix->stTransformMatrix.stCol_3;
            MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint, p_stTranslation);
            MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint, p_stTranslation);
        }
    } else {
        hBoundingSphere = (void*)_hSprObj->hCollideBoundingVolume;
    }

    if (!hBoundingSphere && !hParallelBox) {
        bIntersect = 1;
    } else if (!bBoxBoundingVolume) {
        bIntersect = fn_bDetectIntersectSegmentWithBoundingSphere(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), p_stVertexA, p_stVectAB, hBoundingSphere);
    } else {
        bIntersect = INT_fn_bDetectIntersectSegmentWithBox(p_stVertexA, p_stVectAB, &stMinPoint, &stMaxPoint, NULL);
    }

    if (bIntersect) {
        if (lType & 0x600) {
            hSentObject = NULL;
        } else if (lType & 0x18) {
            hCollSet = PO_fn_hGetCollideSet((void *)HIE_fn_hGetSuperObjectObject(_hSprObj));
            hSentObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        } else if (lType & 0x60) {
            hCollSet = PO_fn_hGetCollideSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            hSentObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        } else if (lType == 2) {
            hSentObject = fn_hMakeOneObjectFromManyZdx(3, _hSprObj);
        }

        if (hSentObject) {
            if (ulSpoFlags & 4) {
                {
                    MTH3D_tdstVector *p_stTranslation = (MTH3D_tdstVector *)&HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj)->stTransformMatrix.stCol_3;

                    MTH3D_M_vSubVector(&stVertexALocal, p_stVertexA, p_stTranslation);
                }
                MTH3D_M_vCopyVector(&stVectAB, p_stVectAB);
            } else {
                MAT_fn_vInvert(&stInvMatrix, _hSprObj->hGlobalMatrix);
                MAT_fn_vApplyOnVertex(&stVertexALocal, &stInvMatrix, p_stVertexA);
                MAT_fn_vApplyOnVector(&stVectAB, &stInvMatrix, p_stVectAB);
            }

            if (PIC_bIntersectSegmentWithGeometricObject(&stVertexALocal, &stVectAB, (ACP_tdxHandleOfObject)hSentObject, &stPickedObject)) {
                if (*p_xNbPickInfo == 0) {
                    p_stPickInfo->stPickedObject = stPickedObject;
                    p_stPickInfo->hSprObject = _hSprObj;
                    p_stPickInfo->hGeoObject = NULL;
                    p_stPickInfo->hCollideObject = hSentObject;
                    *p_xNbPickInfo = 1;
                    MTH3D_M_vSubVector(p_stVectAB, &stPickedObject.aDEF_stDataOfElement[0].stHit, p_stVertexA);
                } else if (stPickedObject.aDEF_stDataOfElement[0].xDistance < p_stPickInfo->stPickedObject.aDEF_stDataOfElement[0].xDistance) {
                    p_stPickInfo->stPickedObject = stPickedObject;
                    p_stPickInfo->hSprObject = _hSprObj;
                    p_stPickInfo->hGeoObject = NULL;
                    p_stPickInfo->hCollideObject = hSentObject;
                    MTH3D_M_vSubVector(p_stVectAB, &stPickedObject.aDEF_stDataOfElement[0].stHit, p_stVertexA);
                }
            }
        }
    }

    if (bIntersect || (unsigned char)((_hSprObj->ulFlags & 0x200) >> 8)) {
        for (hChild = _hSprObj->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
            fn_xIntersectSegmentWithRepositioningSuperObject(p_stVertexA, p_stVectAB, hChild, p_stPickInfo, p_xNbPickInfo);
    }

    HIE_fn_bPopMatrix();
    return *p_xNbPickInfo;
}

extern void COL_vGetNormalOfGeometricObjectElement(COL_tdstCollideObject *p_stObject, ACP_tdxIndex xElement, ACP_tdxIndex xFace, MTH3D_tdstVector *p_stNormal);

ACP_tdxBool HIE_bIntersectSegmentWithFirstSuperObject(MTH3D_tdstVector *_p_stVertexA, MTH3D_tdstVector *_p_stVectAB, HIE_tdstSuperObject *hSprObj, MTH3D_tdstVector *_p_stHit, MTH3D_tdstVector *_p_stNormal, HIE_tdstSuperObject **_p_hSprObjHit, struct GMT_tdstCollideMaterial_ **_p_hColMat)
{
    HIE_aDEF_stTabOfPickInfo aDEF_stIntersInfo;
    struct COL_tdstCollideObject_ *p_stCollObject;
    GLI_tdstDataOfElement *p_stDataOfElement;
    MTH3D_tdstVector stNormal;

    if (HIE_bIntersectSegmentWithSuperObject(_p_stVertexA, _p_stVectAB, hSprObj, aDEF_stIntersInfo) > 0)
    {
        p_stCollObject = aDEF_stIntersInfo[0].hCollideObject;
        p_stDataOfElement = &aDEF_stIntersInfo[0].stPickedObject.aDEF_stDataOfElement[0];
        if (HIE_fn_ulGetSuperObjectType(aDEF_stIntersInfo[0].hSprObject) & 0x67A)
            *_p_hSprObjHit = aDEF_stIntersInfo[0].hSprObject;
        else
            *_p_hSprObjHit = NULL;
        MTH3D_M_vCopyVector(_p_stHit, &p_stDataOfElement->stHit);
        if (_p_hSprObjHit && p_stCollObject->d_xListOfElementsTypes[p_stDataOfElement->xElements] == 7)
        {
            MTH3D_tdstVector stSphereCenter;
            GEO_tdstElementSpheres *p_stElementSpheres = (GEO_tdstElementSpheres *)p_stCollObject->d_stListOfElements[p_stDataOfElement->xElements];

            MAT_fn_vApplyOnVertex(&stSphereCenter, HIE_fn_hGetSuperObjectGlobalMatrix(*_p_hSprObjHit), &p_stCollObject->d_stListOfPoints[p_stElementSpheres->d_stListOfSpheres[p_stDataOfElement->xIndexOfFace].xCenterPoint]);
            MTH3D_M_vSubVector(_p_stNormal, _p_stHit, &stSphereCenter);
            MTH3D_M_vNormalizeVector(_p_stNormal, _p_stNormal);
        }
        else
        {
            COL_vGetNormalOfGeometricObjectElement(p_stCollObject, p_stDataOfElement->xElements, p_stDataOfElement->xIndexOfFace, &stNormal);
            MAT_fn_vApplyOnVector(_p_stNormal, HIE_fn_hGetSuperObjectGlobalMatrix(*_p_hSprObjHit), &stNormal);
            MTH3D_M_vNormalizeVector(_p_stNormal, _p_stNormal);
        }
        if (_p_hColMat)
        {
            struct GMT_tdstGameMaterial_ *hMaterial = NULL;

            GEO_vGetGameMaterialOfIndexedTriangles((ACP_tdxHandleOfObject)p_stCollObject, p_stDataOfElement->xElements, &hMaterial);
            if (hMaterial)
                *_p_hColMat = GMT_fn_hGetCollideMaterial(hMaterial);
        }
        return 1;
    }
    return 0;
}
