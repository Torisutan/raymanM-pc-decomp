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

#define M_hGetRepositionZoneFromPo(Po) \
    (GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(Po), 0, &VoidReal, &GeoHandle), GeoHandle)

static __inline void HiePick_vCopyTranslationVector(MTH3D_tdstVector *_p_stTrs, MTH3D_tdstVector *_p_stMatrixTrs)
{
    *_p_stTrs = *_p_stMatrixTrs;
}
#define HiePick_vGetTranslationVector(_hMatrix, _p_stTrs) \
    HiePick_vCopyTranslationVector((_p_stTrs), POS_fn_vGetTranslationVectorReadOnly(_hMatrix))

static short fn_xIntersectSegmentWithRepositioningSuperObject( MTH3D_tdstVector *p_stVertexA, MTH3D_tdstVector *p_stVectAB, HIE_tdstSuperObject *_hSprObj, HIE_tdstPickInfo *p_stPickInfo, short *p_xNbPickInfo);

ACP_tdxBool HIE_bIntersectSegmentWithFirstSuperObject( MTH3D_tdstVector *_p_stVertexA, MTH3D_tdstVector *_p_stVectAB, HIE_tdstSuperObject *hSprObj, MTH3D_tdstVector *_p_stHit, MTH3D_tdstVector *_p_stNormal, HIE_tdstSuperObject **_p_hSprObjHit);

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

static short fn_xIntersectSegmentWithRepositioningSuperObject(
    MTH3D_tdstVector    *p_stVertexA,
    MTH3D_tdstVector    *p_stVectAB,
    HIE_tdstSuperObject *_hSprObj,
    HIE_tdstPickInfo    *p_stPickInfo,
    short               *p_xNbPickInfo)
{
    static GEO_tdxHandleToBoundingSphere hBoundingSphere;
    static GEO_tdxHandleToParallelBox    hParallelBox;
    static void                         *hSentObject;
    static MTH3D_tdstVector              stMinPoint;
    static MTH3D_tdstVector              stMaxPoint;
    static ACP_tdxBool                   bBoxBoundingVolume, bIntersect;
    short                                i;
    static long                          lType;
    HIE_tdstSuperObject                 *hChild;
    static MTH3D_tdstVector              stVertexALocal, stVectAB;
    static POS_tdstCompletePosition      stInvMatrix;
    static GLI_tdstPickedObject          stPickedObject;
    register unsigned long               ulSpoFlags;

    ulSpoFlags = _hSprObj->ulFlags;

    if (ulSpoFlags & HIE_C_Flag_ulNotPickable)
        return *p_xNbPickInfo;

    lType = HIE_fn_ulGetSuperObjectType(_hSprObj);

    if (lType != HIE_C_ulActor)
    {
        if (ulSpoFlags & g_ulSpoMask)
            return *p_xNbPickInfo;
    }
    else
    {
        if (!fn_ulStandardGameGetCustomBitsSO(_hSprObj) & GAM_C_CustBitShadowOnMe)
        {
            return *p_xNbPickInfo;
        }
    }

    hBoundingSphere = NULL;
    hParallelBox    = NULL;
    hSentObject     = NULL;

    HIE_fn_vPushMatrix(_hSprObj);

    bBoxBoundingVolume = (unsigned char)(ulSpoFlags & HIE_C_Flag_ulTypeOfBoundingVolume);

    if (bBoxBoundingVolume) {
        hParallelBox = (GEO_tdxHandleToParallelBox)HIE_fn_hGetSuperObjectBoundingVolume(_hSprObj);
        if (hParallelBox) {

            MTH3D_tdstVector *p_stMinPoint;
            MTH3D_tdstVector *p_stMaxPoint;
            MTH3D_tdstVector  stTranslation;

            p_stMinPoint = GEO_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stMaxPoint = GEO_fn_pGetMaxPointOfParallelBox(hParallelBox);
            HiePick_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), &stTranslation);

            MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint , &stTranslation);
            MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint , &stTranslation);
        }
    } else {
        hBoundingSphere = (GEO_tdxHandleToBoundingSphere)HIE_fn_hGetSuperObjectBoundingVolume(_hSprObj);
    }

    if (!hBoundingSphere && !hParallelBox)
        bIntersect = TRUE;
    else if (!bBoxBoundingVolume)
        bIntersect = fn_bDetectIntersectSegmentWithBoundingSphere(
            HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), p_stVertexA, p_stVectAB, hBoundingSphere);
    else
        bIntersect = INT_fn_bDetectIntersectSegmentWithBox(p_stVertexA, p_stVectAB, &stMinPoint, &stMaxPoint, NULL);

    if (bIntersect) {

        if (lType & (HIE_C_ulMirror | HIE_C_ulEDT_Geometric)) {
            hSentObject = HIE_fn_hGetSuperObjectObject(_hSprObj);
        } else if (lType & (HIE_C_ulPO | HIE_C_ulPO_Mirror)) {
            void *hCollSet = PO_fn_hGetCollideSet(HIE_fn_hGetSuperObjectObject(_hSprObj));
            hSentObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        } else if (lType & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror)) {
            void *hCollSet = PO_fn_hGetCollideSet(
                IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            hSentObject = hCollSet ? PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hCollSet) : NULL;
        } else if (lType == HIE_C_ulActor) {
            hSentObject = fn_hMakeOneObjectFromManyZdx(C_ucTypeZdr, _hSprObj);
        }

        if (hSentObject) {
            if (ulSpoFlags & HIE_C_Flag_ulNoTransformationMatrix) {

                MTH3D_tdstVector *p_stMatTransVec;

                p_stMatTransVec = POS_fn_vGetTranslationVectorReadOnly(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj));

                MTH3D_M_vSubVector (&stVertexALocal , p_stVertexA , p_stMatTransVec);

                MTH3D_M_vCopyVector(&stVectAB,p_stVectAB);
            } else {
                POS_fn_vInvertMatrix(&stInvMatrix, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj));
                POS_fn_vMulMatrixVertex(&stVertexALocal, &stInvMatrix, p_stVertexA);
                POS_fn_vMulMatrixVector(&stVectAB, &stInvMatrix, p_stVectAB);
            }

            if (PIC_bIntersectSegmentWithGeometricObject(&stVertexALocal, &stVectAB,
                                                          hSentObject, &stPickedObject)) {
                if (*p_xNbPickInfo == 0) {
                    p_stPickInfo[0].stPickedObject = stPickedObject;
                    p_stPickInfo[0].hSprObject     = _hSprObj;
                    p_stPickInfo[0].hGeoObject      = hSentObject;
                    *p_xNbPickInfo = 1;
                    MTH3D_M_vSubVector(p_stVectAB,
                                       &stPickedObject.aDEF_stDataOfElement[0].stHit,
                                       p_stVertexA);
                } else {
                    if (stPickedObject.aDEF_stDataOfElement[0].xDistance <
                        p_stPickInfo[0].stPickedObject.aDEF_stDataOfElement[0].xDistance) {
                        p_stPickInfo[0].stPickedObject = stPickedObject;
                        p_stPickInfo[0].hSprObject     = _hSprObj;
                        p_stPickInfo[0].hGeoObject      = hSentObject;
                        MTH3D_M_vSubVector(p_stVectAB,
                                           &stPickedObject.aDEF_stDataOfElement[0].stHit,
                                           p_stVertexA);
                    }
                }
            }
        }
    }

    if (bIntersect || HIE_fn_SO_bCheckChildren(_hSprObj)) {
        HIE_M_ForEachChildOf(_hSprObj, hChild, i)
            fn_xIntersectSegmentWithRepositioningSuperObject(
                p_stVertexA, p_stVectAB, hChild, p_stPickInfo, p_xNbPickInfo);
    }

    HIE_fn_vPopMatrix();
    return *p_xNbPickInfo;
}
