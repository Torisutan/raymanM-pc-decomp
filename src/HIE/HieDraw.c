#include "SPO.h"
#include "HIE/Specif/PC_HiePick.h"
#include "HIE/Specif/PC_HieDraw.h"
#include "HIE/HieSpObj.h"
#include "POS.h"
#include "POS/PosProto.h"
#include "MTH/MTH_flt.h"
#include "GEO.h"
#include "GEO/GeoBdVol.h"
#include "GLI/light.h"
#include "GLI.h"
#include "GLI/Specif/PC_DllInterface.h"
#include "GLI/sprite.h"
#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "PO/POProto.h"
#include "IPO/IPOFunct.h"
#include "GLI/VisuSet.h"
#include "GEO/MMGGEO.h"
#include "MMG/CpaMmg.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GLI/Vpt3D.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "SPO/HieDrw.h"
#include "SPO/HieDraw.h"
#include "GLI/GLI_Defn.h"

POS_tdstCompletePosition *g_p_stCurrentInCamCoordsMatrix;

ACP_tdxIndex g_xFixIndex	= 0;
ACP_tdxIndex g_xFixIndexSave	= 0;

unsigned char g_ucNbRLIUse = 0;
unsigned char g_ucIndex1 = 0;
unsigned char g_ucIndex2 = 0;
float g_xPercent;

ACP_tdxBool bViewingInMirror;

#include "GAM/Actions/StdGame.h"

#include "SPO/HieExt.h"

#include "ISI/ISI_Ext.h"
#include "ISI/ISI_Func.h"
#include "ISI/Specif/PC_Func.h"

#include "GLI/VisuSet.h"

#include "GLI/VisuS_st.h"

#include "GAM.h"
#include "SPO/HieMtStk.h"

#include "GAM/Actions/MSlight.h"
#include "GLI/light.h"

#include "GAM/Actions/3dData.h"
#include "PO/POStruc.h"

extern unsigned char g_ucCurrentViewport;
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *VectDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *VectA);
extern float MAT_fn_xGetMaxScale(MAT_tdstTransformation *_hTransform);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation *_hTransform);
extern MTH3D_tdstVector *COL_fn_pGetMinPointOfParallelBox(void *_hBox);
extern MTH3D_tdstVector *COL_fn_pGetMaxPointOfParallelBox(void *_hBox);
extern float COL_fn_xGetRadiusOfBoundingSphere(void *_hSphere);
extern void FUN_00416990(long a, unsigned long b, float c);
extern float VoidReal;
extern ACP_tdxHandleOfObject GeoHandle;
extern struct IPO_tdstInstanciatedPhysicalObject_ *GLI_g_hCurrentIPO;
extern long GLI_g_lDrawPriority;

extern POS_tdstCompletePosition *FUN_00409000(void);

POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void)
{
    return FUN_00409000();
}

void HIE_fn_vSendStaticWorldToViewport(GLD_tdxHandleToViewportAttributes _hVpt,
                                        HIE_tdstSuperObject *_hSprObj,
                                        long _DrawMask,
                                        long _lCullingResult)
{
    ACP_tdxIndex i;
    HIE_tdstSuperObject *hChild;
    long lCullingResult;
    void * hParallelBox;
    MTH3D_tdstVector *p_stBdvMinPoint, *p_stBdvMaxPoint;
    MTH3D_tdstVector stMinPoint, stMaxPoint;
    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
    HIE_fn_vPushMatrix(_hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    if (_hSprObj->ulFlags & 0x80000)
        FUN_00416990(1, _hSprObj->ulOutlineColor, 0.5f);
    if (_lCullingResult != GEO_C_lCullingOut)
    {
        if (HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ))
        {
            fn_vSendOneModuleToViewPort(_hVpt, _hSprObj, _DrawMask);
        }
    }

    HIE_M_ForEachChildOf(_hSprObj, hChild, i)
    {
        hParallelBox = hChild->hVisualBoundingVolume;
        if ( hParallelBox )
        {
            MAT_tdstTransformation *hMatrix;
            p_stBdvMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stBdvMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
            hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hChild);
            if(hMatrix->eType != MAT_eTransform_Identity)
            {
                MTH3D_M_vAddVector(&stMinPoint, ((MTH3D_tdstVector *)&hMatrix->stTransformMatrix.stCol_3), p_stBdvMinPoint);
                MTH3D_M_vAddVector(&stMaxPoint, ((MTH3D_tdstVector *)&hMatrix->stTransformMatrix.stCol_3), p_stBdvMaxPoint);
                p_stBdvMinPoint = &stMinPoint;
                p_stBdvMaxPoint = &stMaxPoint;
            }

            lCullingResult = GEO_lCullingBox(_hVpt, p_stBdvMinPoint, p_stBdvMaxPoint, _lCullingResult);
        }
        else
        {
            lCullingResult = GEO_C_lCullingIntersect;
        }
        if ( (lCullingResult != GEO_C_lCullingOut) || (unsigned char)((hChild->ulFlags & HIE_C_Flag_ulCheckVisibleChildren) >> 10) )
        {
            HIE_fn_vSendStaticWorldToViewport(_hVpt,
                hChild,
                _DrawMask,
                lCullingResult);
        }
    }
    if (_hSprObj->ulFlags & 0x80000)
        FUN_00416990(0, _hSprObj->ulOutlineColor, 0.5f);
    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

/* 0x00409CE0 */
void HIE_fn_vSendCharacterModulesToViewPort(void *hVpt,
                                             HIE_tdstSuperObject *hSprObj,
                                             long DrawMask)
{
    HIE_tdstSuperObject *hChild;
    GLI_tdxHandleToLight hLight;

    if (HIE_fn_SO_bIsSuperimposed(hSprObj))
        return;

    HIE_fn_vPushMatrix(hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(hSprObj);

    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(0);
    hLight = HIE_fn_hGetSuperObjectLight(hSprObj);
    if (hLight)
        GLI_vAddLightToViewport(hVpt, hLight);

    DrawMask &= HIE_fn_lGetSuperObjectDrawMask(hSprObj);
    if (HIE_M_MustBeDisplayed(DrawMask) && !HIE_fn_SO_bIsHidden(hSprObj))
        fn_vSendOneModuleToViewPort(hVpt, hSprObj, DrawMask);

    for (hChild = hSprObj->hFirstElementDyn;
         hChild != NULL;
         hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            HIE_fn_vSendCharacterModulesToViewPort(hVpt, hChild, DrawMask);
    }

    if (hLight)
        GLI_vPopLightsInViewport(hVpt, 1);
    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(1);

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

void HIE_vSetCharactereRLI ( unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, MTH_tdxReal xPercent);

#define SPO_M_UpdateLightsBeforeSending(_hSO,_hLight,_hVpt) \
{                                                           \
    if (HIE_fn_bGetSuperObjectExcluLight(_hSO))             \
        GLI_xSetViewportLightsOnOff(0);                     \
    _hLight=HIE_fn_hGetSuperObjectLight(_hSO);              \
    if(_hLight)                                             \
        GLI_vAddLightToViewport(_hVpt,_hLight);             \
}

#define SPO_M_UpdateLightsAfterSending(_hSO,_hLight,_hVpt)  \
{                                                           \
    if(_hLight)                                             \
    {                                                       \
        GLI_vPopLightsInViewport(_hVpt , 1);                \
    }                                                       \
    if (HIE_fn_bGetSuperObjectExcluLight(_hSO))             \
        GLI_xSetViewportLightsOnOff(1);                     \
}

extern struct GLI_tdstLight_ *gs_aDEF_p_CurrentListOfLight[C_lMaxLightInViewport];

extern long gs_CurrentNumberOfLightInViewport;

extern HIE_tdxHandleToSuperObject	gd_hFixSPO[HIE_C_MaxNumberOfSPOInTheFix] ;

extern unsigned char g_ucCurrentViewport;
extern void MAT_fn_vApplyOnVertex(MTH3D_tdstVector *VectDest, MAT_tdstTransformation *_hTransform, MTH3D_tdstVector *VectA);
extern float MAT_fn_xGetMaxScale(MAT_tdstTransformation *_hTransform);
extern void MAT_fn_vSetIdentity(MAT_tdstTransformation *_hTransform);
extern MTH3D_tdstVector *COL_fn_pGetMinPointOfParallelBox(void *_hBox);
extern MTH3D_tdstVector *COL_fn_pGetMaxPointOfParallelBox(void *_hBox);
extern float COL_fn_xGetRadiusOfBoundingSphere(void *_hSphere);
extern void FUN_00416990(long a, unsigned long b, float c);
extern float VoidReal;
extern ACP_tdxHandleOfObject GeoHandle;
extern struct IPO_tdstInstanciatedPhysicalObject_ *GLI_g_hCurrentIPO;
extern long GLI_g_lDrawPriority;

extern unsigned char g_ucCurrentViewport;
extern struct GLI_tdstMaterial_ *GLI_g_CurrentSkinMaterial;
extern long GLI_g_CurrentSkinIndex;
extern long GLI_g_lUnknown5C0250;
extern void FUN_004176E0(void *_hVpt, MTH3D_tdstVector *_p_stAmbientColor, MTH3D_tdstVector *_p_stDirection, MTH3D_tdstVector *_p_stColor);
extern void fn_vComputeGeometricJobs(HIE_tdstSuperObject *p_stActorSO);
extern void fn_vPutBackOldGeometricObjectsBeforeAnimPlayer(void);
extern void GLI_vSetCurrentAnimatedTextureNumber(struct GLI_tdstMaterial_ *hMaterial, long lTextureNumber);
extern void GLI_vLockAnimatedTexture(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_0040B0B0(HIE_tdstSuperObject *_hSprObj);
extern void FUN_00416870(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask);

void HIE_fn_vSendCharacterToViewport
(
    GLD_tdxHandleToViewportAttributes    _hVpt,
    HIE_tdstSuperObject                 *_hSprObj,
    long                                _DrawMask,
    long                                _lCullingResult
)
{
    ACP_tdxIndex                        i;
    struct tdst3dData_ *h_3dData;
    ACP_tdxBool bIsACinematicActor;
    HIE_tdstSuperObject                 *hChild;
    void                                *hLight;
    void *       hBoundingSphere;
    ACP_tdxBool                         bCanComputeLight , bDisplayed , bOnPlatform;
    MTH_tdxReal                         xTransparencyZoneLevel,xTransparencyZoneMax,xMaxZone,xMinZone;
    unsigned long                       ulCustomBit , ulFlags , ulDrawMask;
    unsigned char                       ucIndex1, ucIndex2, ucNbRLIUse ;
    MTH_tdxReal                         xPercent ;
    MTH3D_tdstVector                    *p_stSphereCenter;
    MTH_tdxReal                         xSphereRadius;
    HIE_tdstSuperObject                 *hFather;
    MTH3D_tdstVector                    stTransformedCenter;
    int                                 iLight;
    MAT_tdstTransformation *             hMatrix;

    hLight = NULL;
    xTransparencyZoneLevel = 0.0f;
    xTransparencyZoneMax = 0.0f;
    ulFlags = 0;
    ulDrawMask = 0;
    p_stSphereCenter = NULL;
    xSphereRadius = 0.0f;
    if ( HIE_fn_SO_bIsSuperimposed (_hSprObj) || !M_ObjectIsActive((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(_hSprObj)) )
    {
        return ;
    }
    ulCustomBit = fn_ulStandardGameGetCustomBitsSO(_hSprObj);
    if( HIE_fn_SO_bIsHidden(_hSprObj) )
    {
        MS_tdxHandleToStandardGame hStdGame = M_GetMSHandle(_hSprObj,StandardGame);
        fn_vStandardGameSetCustomBits(hStdGame, ulCustomBit | GAM_C_CustBitOutOfVisibility);
        fn_vStandardGameSetUselessCulling(hStdGame,FALSE);
        return;
    }

    HIE_fn_vRefreshHierarchy(_hSprObj);
    bOnPlatform = FALSE;
    hFather = HIE_M_hGetSuperObjectFather(_hSprObj);
    if( hFather && (HIE_fn_ulGetSuperObjectType(hFather) == HIE_C_ulActor) && (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hFather, StandardGame)) != 0) )
    {
        bOnPlatform = TRUE;
        HIE_fn_vPushMatrix (hFather);
        HIE_fn_vPushOnCameraMatrixStack(hFather);
    }

    HIE_fn_vPushMatrix (_hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    h_3dData = ((struct tdstEngineObject_ *)HIE_fn_hGetSuperObjectObject(_hSprObj))->h_3dData;
    bIsACinematicActor = (ACP_tdxBool)(h_3dData->h_CurrentCineActor != NULL);
    GLI_g_CurrentSkinIndex = -1;
    GLI_g_CurrentSkinMaterial = NULL;
    if (h_3dData->hSkinMaterial)
    {
        GLI_vSetCurrentAnimatedTextureNumber(h_3dData->hSkinMaterial, h_3dData->xSkinIndex);
        GLI_vLockAnimatedTexture(h_3dData->hSkinMaterial);
        GLI_g_CurrentSkinMaterial = h_3dData->hSkinMaterial;
        GLI_g_CurrentSkinIndex = h_3dData->xSkinIndex;
    }

    hBoundingSphere = _hSprObj->hVisualBoundingVolume;
    if (hBoundingSphere)
    {
        p_stSphereCenter = COL_fn_pGetMinPointOfParallelBox(hBoundingSphere);
        xSphereRadius = COL_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
    }
    if( ulCustomBit & GAM_C_CustBitUsesTransparencyZone )
    {
        xTransparencyZoneMax    = GEO_xGetZFar();
        xTransparencyZoneLevel  = GEO_xGetZFarTransparencyZone();
        xMaxZone                = MTH_M_xLongToReal(fn_ucStandardGameGetTransparencyZoneMaxSO(_hSprObj));
        xMinZone                = MTH_M_xLongToReal(fn_ucStandardGameGetTransparencyZoneMinSO(_hSprObj));

        if( MTH_M_bIsNull(xTransparencyZoneMax) )
        {
            GEO_vSetZFar( xMaxZone );
            GEO_vSetZFarTransparencyZone( MTH_M_xSub( xMaxZone , xMinZone ) );
        }
        else if( MTH_M_bLess( xMinZone , xTransparencyZoneMax ) )
        {
            GEO_vSetZFar( MTH_M_xMin(xTransparencyZoneMax , xMaxZone) );
            GEO_vSetZFarTransparencyZone( MTH_M_xSub( GEO_xGetZFar() , xMinZone ) );
        }
        ulFlags = HIE_fn_SO_ulGetFlags(_hSprObj);
        HIE_fn_SO_vSetFlags(_hSprObj, ulFlags | HIE_C_Flag_ModuleTransparency);
        ulDrawMask = HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
        HIE_fn_vSetSuperObjectDrawMask(_hSprObj , ulDrawMask & ~GLI_C_lIsNotGrided );
        _lCullingResult &= ~(GEO_C_lCullingNear | GEO_C_lCullingFar);
    }
    if( (_lCullingResult != GEO_C_lCullingIn) && hBoundingSphere )
        _lCullingResult = GEO_lCullingSphereNoMMM(_hVpt, p_stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), _lCullingResult);
    else
        _lCullingResult  = GEO_C_lCullingIn;

    _DrawMask |= ~HIE_C_InheritableFlags;
    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
    if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) && ((_lCullingResult != GEO_C_lCullingOut) || bIsACinematicActor) )
    {
        ulCustomBit &= ~GAM_C_CustBitOutOfVisibility;
        bDisplayed = TRUE;
        fn_vStandardGameSetUselessCulling(M_GetMSHandle(_hSprObj,StandardGame),TRUE);
    }
    else
    {
        if (g_ucCurrentViewport == 0)
            ulCustomBit |= GAM_C_CustBitOutOfVisibility;
        bDisplayed = FALSE;
        fn_vStandardGameSetUselessCulling(M_GetMSHandle(_hSprObj,StandardGame),FALSE);
    }
    fn_vStandardGameSetCustomBits(M_GetMSHandle(_hSprObj,StandardGame), ulCustomBit);

    if( bDisplayed && (HIE_M_lGetNumberOfChildren(_hSprObj) > 0) )
    {

        if (_hSprObj->ulFlags & 0x80000)
            FUN_00416990(1, _hSprObj->ulOutlineColor, 0.5f);
        ucNbRLIUse = fn_ucGetNumberOfRLIFromCharacter (_hSprObj, &ucIndex1, &ucIndex2, &xPercent) ;
        HIE_vSetCharactereRLI ( ucNbRLIUse, ucIndex1, ucIndex2, xPercent ) ;
        fn_v3dDataUpdateLightCounter(_hSprObj);
        bCanComputeLight = fn_b3dDataCanComputeLight(_hSprObj);

        if ( ucNbRLIUse > 0 )
        {
            GLI_xSetViewportLightsOnOff(0);
        }
        else
        {
            SPO_M_UpdateLightsBeforeSending(_hSprObj , hLight , _hVpt);
        }
        if (_hSprObj->lIL_Status != 0)
        {
            if (_hSprObj->lIL_Status == 2)
                GLI_xSetViewportLightsOnOff(0);
            FUN_004176E0(_hVpt, &_hSprObj->stIL_AmbientColor, &_hSprObj->stIL_ParallelDirection, &_hSprObj->stIL_ParallelColor);
        }
        if (_hSprObj->lIL_Status != 2)
        {
        if (hBoundingSphere) {
            hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj);
            xSphereRadius = MTH_M_xMul(MAT_fn_xGetMaxScale(hMatrix), xSphereRadius);
            MAT_fn_vApplyOnVertex(&stTransformedCenter, hMatrix, p_stSphereCenter);
            for (iLight = 0; iLight < gs_CurrentNumberOfLightInViewport; iLight++) {
                if (GLI_bDoesLightAffectBV(gs_aDEF_p_CurrentListOfLight[iLight], &stTransformedCenter, xSphereRadius))
                    GLI_vSetLightActivityForChar(iLight, 1);
                else
                    GLI_vSetLightActivityForChar(iLight, 0);
            }
        } else {
            GLI_vResetTableOfActiveLightsForChar((char)(bCanComputeLight != 0));
        }
        }
        fn_vComputeGeometricJobs(_hSprObj);

        HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        if (HIE_fn_ulGetSuperObjectType(hChild)!=HIE_C_ulActor)
            HIE_fn_vSendCharacterModulesToViewPort(_hVpt, hChild, _DrawMask);
        if ( ucNbRLIUse > 0 )
        {
            GLI_xSetViewportLightsOnOff(1);
        }
        else
        {
            SPO_M_UpdateLightsAfterSending(_hSprObj , hLight , _hVpt);
        }

        HIE_vSetCharactereRLI ( 0, 0, 0, 0 ) ;
        fn_vPutBackOldGeometricObjectsBeforeAnimPlayer();
        if (_hSprObj->ulFlags & 0x80000)
            FUN_00416990(0, _hSprObj->ulOutlineColor, 0.5f);
    }
    if( ulCustomBit & GAM_C_CustBitUsesTransparencyZone )
    {
        GEO_vSetZFar( xTransparencyZoneMax );
        GEO_vSetZFarTransparencyZone( xTransparencyZoneLevel );
        HIE_fn_SO_vSetFlags(_hSprObj, ulFlags);
        HIE_fn_vSetSuperObjectDrawMask(_hSprObj , ulDrawMask );
    }

    HIE_fn_vPopMatrix();
    HIE_fn_bPopOnCameraMatrixStack();

    if( bOnPlatform )
    {
        HIE_fn_vPopMatrix ();
        HIE_fn_bPopOnCameraMatrixStack();
    }
    GLI_g_CurrentSkinIndex = -1;
    GLI_g_CurrentSkinMaterial = NULL;
}

void HIE_fn_hFindAllMirrorsInHierarchy(GLD_tdxHandleToViewportAttributes hVpt, HIE_tdstSuperObject *hSprObj,
    HIE_tdstSuperObject **p_hHandleOfMirror, ACP_tdxHandleOfObject *p_hHandleOfGeometricMirror,
    short *p_shNbOfMirrors, short shNbMaxOfMirrors)
{
    ACP_tdxIndex                    i;
    HIE_tdstSuperObject             *hChild;
    void *   hBoundingSphere = NULL;
    MTH3D_tdstVector                stSphereCenter;
    MTH_tdxReal                     xSphereRadius;
    void *      hParallelBox = NULL;
    MTH3D_tdstVector                stMinPoint;
    MTH3D_tdstVector                stMaxPoint;
    MAT_tdstTransformation        stIdentityMatrix;
    ACP_tdxBool                     bHasABoxBoundingVolume;
    long                            lType;

    lType = HIE_fn_ulGetSuperObjectType(hSprObj);
    bHasABoxBoundingVolume = HIE_fn_SO_bHasABoxBoundingVolume(hSprObj);
    if( bHasABoxBoundingVolume )
        hParallelBox = hSprObj->hVisualBoundingVolume;
    else
        hBoundingSphere = hSprObj->hVisualBoundingVolume;

    if ( (bHasABoxBoundingVolume) && (hParallelBox) )
    {
        MTH3D_tdstVector    *p_stMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
        MTH3D_tdstVector    *p_stMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
        MTH3D_tdstVector    *p_stTranslation = ((MTH3D_tdstVector *)&HIE_fn_hGetSuperObjectGlobalMatrix(hSprObj)->stTransformMatrix.stCol_3);

        MTH3D_M_vAddVector(&stMinPoint, p_stMinPoint , p_stTranslation);
        MTH3D_M_vAddVector(&stMaxPoint, p_stMaxPoint , p_stTranslation);

        MAT_fn_vSetIdentity(&stIdentityMatrix);
    }
    if ( (!bHasABoxBoundingVolume) && (hBoundingSphere) )
    {
        MTH3D_M_vCopyVector(&stSphereCenter, COL_fn_pGetMinPointOfParallelBox(hBoundingSphere));
        xSphereRadius = COL_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
    }

    if
    (
        ( (!hBoundingSphere) && (!hParallelBox) )
        ||
        (
            (!bHasABoxBoundingVolume)
            && (GEO_lCullingSphere(hVpt, &stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(hSprObj), 0) != GEO_C_lCullingOut)
        )
        ||
        (
            (bHasABoxBoundingVolume)
            && (GEO_lCullingBox(hVpt, &stMinPoint, &stMaxPoint, 0) != GEO_C_lCullingOut)
        )
    )
    {
        if (lType & (HIE_C_ulMirror | HIE_C_ulPO_Mirror | HIE_C_ulIPO_Mirror))
        {
            if (*p_shNbOfMirrors < shNbMaxOfMirrors)
            {
                p_hHandleOfMirror[*p_shNbOfMirrors] = hSprObj;
                if (lType == HIE_C_ulMirror)
                    p_hHandleOfGeometricMirror[*p_shNbOfMirrors] = HIE_fn_hGetSuperObjectObject(hSprObj);
                else if (lType == HIE_C_ulPO_Mirror)
                {
                    GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(HIE_fn_hGetSuperObjectObject(hSprObj)), 0, &VoidReal, &GeoHandle);
                    p_hHandleOfGeometricMirror[*p_shNbOfMirrors] = GeoHandle;
                }
                else if (lType == HIE_C_ulIPO_Mirror)
                {
                    GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(hSprObj))), 0, &VoidReal, &GeoHandle);
                    p_hHandleOfGeometricMirror[*p_shNbOfMirrors] = GeoHandle;
                }
                (*p_shNbOfMirrors)++;
            }
        }
        HIE_M_ForEachChildOf(hSprObj, hChild, i)
        {
            HIE_fn_hFindAllMirrorsInHierarchy(hVpt, hChild, p_hHandleOfMirror,
                                               p_hHandleOfGeometricMirror,
                                               p_shNbOfMirrors, shNbMaxOfMirrors);
        }
    }
}

void HIE_fn_vSendSPOToFixViewport
(
    GLD_tdxHandleToViewportAttributes   _hVpt,
    HIE_tdstSuperObject                 *_hSprObj,
    long                                _DrawMask,
    long                                _lCullingResult
)
{
    ACP_tdxIndex                        i;
    HIE_tdstSuperObject                 *hChild;
    GLI_tdxHandleToLight                hLight;
    void *       hBoundingSphere = NULL;
    ACP_tdxBool                         bDisplayed;
    MTH3D_tdstVector                    stSphereCenter;
    MTH_tdxReal                         xSphereRadius = 0.0f;
    unsigned long                       ulCustomBit;
    unsigned char                       ucIndex1, ucIndex2, ucNbRLIUse ;
    MTH_tdxReal                         xPercent ;

    if (_hSprObj->ucSuperImposedOnWhichViewport != g_ucCurrentViewport)
        return;
    HIE_fn_vPushMatrix (_hSprObj);

    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    if ( HIE_fn_ulGetSuperObjectType(_hSprObj) == HIE_C_ulActor )
    {
        if( HIE_M_lGetNumberOfChildren(_hSprObj) > 0)
        {
            MS_tdxHandleToStandardGame hStdGame = M_GetMSHandle(_hSprObj,StandardGame);

            hBoundingSphere = _hSprObj->hVisualBoundingVolume;
            if ( hBoundingSphere )
            {
                MTH3D_M_vCopyVector(&stSphereCenter, COL_fn_pGetMinPointOfParallelBox(hBoundingSphere));
                xSphereRadius = COL_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
            }

            if( (_lCullingResult != GEO_C_lCullingIn) && hBoundingSphere )
                _lCullingResult = GEO_lCullingSphereNoMMM(_hVpt, &stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), _lCullingResult);
            else
                _lCullingResult = GEO_C_lCullingIn;

            _DrawMask |= ~HIE_C_InheritableFlags;
            _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
            ulCustomBit = fn_ulStandardGameGetCustomBitsSO(_hSprObj);
            if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) && (_lCullingResult != GEO_C_lCullingOut))
            {
                ulCustomBit &= ~GAM_C_CustBitOutOfVisibility;
                bDisplayed = TRUE;
                fn_vStandardGameSetUselessCulling(hStdGame,TRUE);
            }
            else
            {
                if (g_ucCurrentViewport == 0)
                    ulCustomBit |= GAM_C_CustBitOutOfVisibility;
                bDisplayed = FALSE;
                fn_vStandardGameSetUselessCulling(hStdGame,FALSE);
            }
            fn_vStandardGameSetCustomBits(hStdGame,ulCustomBit);

            if(bDisplayed)
            {

                SPO_M_UpdateLightsBeforeSending(_hSprObj , hLight , _hVpt);
                ucNbRLIUse = fn_ucGetNumberOfRLIFromCharacter (_hSprObj, &ucIndex1, &ucIndex2, &xPercent) ;
                HIE_vSetCharactereRLI ( ucNbRLIUse, ucIndex1, ucIndex2, xPercent ) ;

                HIE_M_ForEachChildOf(_hSprObj, hChild, i)
                if (HIE_fn_ulGetSuperObjectType(hChild)!=HIE_C_ulActor)
                {
                    {
            hChild->ucSuperImposedOnWhichViewport = _hSprObj->ucSuperImposedOnWhichViewport;
            HIE_fn_vSendSPOToFixViewport(_hVpt, hChild, _DrawMask , _lCullingResult);
        }
                }

                SPO_M_UpdateLightsAfterSending(_hSprObj , hLight , _hVpt);
                HIE_vSetCharactereRLI(0, 0, 0, 0) ;
            }
        }
        else
        {
        }
    }
    else
    {

        _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
        if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) )
            fn_vSendOneModuleToViewPort(_hVpt ,_hSprObj, _DrawMask);

        HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        if ( HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor )
            {
            hChild->ucSuperImposedOnWhichViewport = _hSprObj->ucSuperImposedOnWhichViewport;
            HIE_fn_vSendSPOToFixViewport(_hVpt, hChild, _DrawMask, _lCullingResult);
        }
    }

    HIE_fn_vPopMatrix ();
    HIE_fn_vPopOnCameraMatrixStack();
}

/* 0x0040B080 */
void HIE_vSetCharactereRLI ( unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, MTH_tdxReal xPercent)
{
    g_ucNbRLIUse = ucNbRLI;
    g_ucIndex1  = (unsigned char)(ucIndex1 - 1);
    g_ucIndex2  = (unsigned char)(ucIndex2 - 1);
    g_xPercent = xPercent;
}

extern unsigned char g_ucCurrentViewport;
extern struct GLI_tdstMaterial_ *GLI_g_CurrentSkinMaterial;
extern long GLI_g_CurrentSkinIndex;
extern long GLI_g_lUnknown5C0250;
extern void FUN_004176E0(void *_hVpt, MTH3D_tdstVector *_p_stAmbientColor, MTH3D_tdstVector *_p_stDirection, MTH3D_tdstVector *_p_stColor);
extern void fn_vComputeGeometricJobs(HIE_tdstSuperObject *p_stActorSO);
extern void fn_vPutBackOldGeometricObjectsBeforeAnimPlayer(void);
extern void GLI_vSetCurrentAnimatedTextureNumber(struct GLI_tdstMaterial_ *hMaterial, long lTextureNumber);
extern void GLI_vLockAnimatedTexture(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_0040B0B0(HIE_tdstSuperObject *_hSprObj);
extern void FUN_00416870(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask);

void FUN_0040B0B0(HIE_tdstSuperObject *_hSprObj)
{
    HIE_tdstSuperObject *hChild;
    long i;
    GEO_tdstVisualSet *p_stVisualSet;

    if (HIE_fn_ulGetSuperObjectType(_hSprObj) == HIE_C_ulPO)
    {
        p_stVisualSet = (GEO_tdstVisualSet *)((PO_tdstPhysicalObject *)HIE_fn_hGetSuperObjectObject(_hSprObj))->_hVisualSet;
        if (p_stVisualSet->xType == 0)
        {
            if (((GEO_tdstGeometricObject *)p_stVisualSet->d_p_stLodDefinitions[0])->xNbPoints > 52)
                _hSprObj->ulFlags &= ~HIE_C_Flag_ulRenderOnNearPlane;
            else
                _hSprObj->ulFlags |= HIE_C_Flag_ulRenderOnNearPlane;
        }
    }
    _hSprObj->ulFlags |= HIE_C_Flag_ulRenderOnNearPlane;
    HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        FUN_0040B0B0(hChild);
}

extern unsigned char g_ucCurrentViewport;
extern struct GLI_tdstMaterial_ *GLI_g_CurrentSkinMaterial;
extern long GLI_g_CurrentSkinIndex;
extern long GLI_g_lUnknown5C0250;
extern void FUN_004176E0(void *_hVpt, MTH3D_tdstVector *_p_stAmbientColor, MTH3D_tdstVector *_p_stDirection, MTH3D_tdstVector *_p_stColor);
extern void fn_vComputeGeometricJobs(HIE_tdstSuperObject *p_stActorSO);
extern void fn_vPutBackOldGeometricObjectsBeforeAnimPlayer(void);
extern void GLI_vSetCurrentAnimatedTextureNumber(struct GLI_tdstMaterial_ *hMaterial, long lTextureNumber);
extern void GLI_vLockAnimatedTexture(struct GLI_tdstMaterial_ *hMaterial);
extern void FUN_0040B0B0(HIE_tdstSuperObject *_hSprObj);
extern void FUN_00416870(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask);

void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt,
									 HIE_tdxHandleToSuperObject   _hSprObj ,
									 long _lDrawMask)
{
    unsigned long	ulType;
    MTH_tdxReal		fGlobalAlphaTemp;
    MTH_tdxReal		fCullingTransparency;
    void * hBV = NULL;
    void * hBBox = NULL;
    MTH3D_tdstVector stCenter;
    MTH_tdxReal xRadius;
    void *hVS;
    struct IPO_tdstInstanciatedPhysicalObject_ *hIPO;
    ACP_tdxHandleToRadiosity hRLI;

    GLI_vSetLensFlareRef(_hSprObj);
    GLI_g_hCurrentIPO = NULL;
    GLI_g_lDrawPriority = 0;
    fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
    fCullingTransparency = GEO_xGetZFarTransparencyLevel();
    GLI_vSetGlobalAlpha( fCullingTransparency * HIE_fn_fGetSuperObjectTransparenceLevel(_hSprObj) );
    if (!(_lDrawMask & GLI_C_lIsNotGrided) && HIE_fn_fGetSuperObjectTransparenceLevel(_hSprObj) < 5.0f)
        return;

    ulType = HIE_fn_ulGetSuperObjectType(_hSprObj);
    if( ulType == HIE_C_ulPO )
    {
        hBV = PO_fn_hGetBoundingVolume(HIE_fn_hGetSuperObjectObject(_hSprObj));
        if ((HIE_M_hGetSuperObjectFather(_hSprObj)->ulTypeOfLinkedObject == HIE_C_ulActor) && (HIE_M_hGetSuperObjectFather(_hSprObj)->ulFlags & HIE_C_Flag_ulRenderOnNearPlane))
            FUN_0040B0B0(HIE_M_hGetSuperObjectFather(_hSprObj));
        MTH3D_M_vCopyVector(&stCenter, COL_fn_pGetMinPointOfParallelBox(hBV));
        xRadius = COL_fn_xGetRadiusOfBoundingSphere(hBV);
        hVS = PO_fn_hGetVisualSet(HIE_fn_hGetSuperObjectObject(_hSprObj));

        if ((g_ucNbRLIUse == 0) && (GLI_lGetVisualSetNumbertOfLOD(hVS) == 1))
        {
            hRLI = GLI_hGetRLI(hVS, 0);
            GLI_lSendVisualSetToViewportWithRLI2Flag(_hVpt, hVS, &stCenter, _lDrawMask, hRLI, _hSprObj->ulFlags);
        }
        else if (g_ucNbRLIUse == 1)
        {
            hRLI = GLI_hGetRLI(hVS, g_ucIndex1);
            GLI_lSendVisualSetToViewportWithRLI2Flag(_hVpt, hVS, &stCenter, _lDrawMask, hRLI, _hSprObj->ulFlags);
        }
        else if (g_ucNbRLIUse == 2)
        {
            hRLI = GLI_hComputeBlendRLI(hVS, g_ucIndex1, g_ucIndex2, 0, g_xPercent);
            if (hRLI != NULL)
            {
                GLI_lSendVisualSetToViewportWithRLI2Flag(_hVpt, hVS, &stCenter, _lDrawMask, hRLI, _hSprObj->ulFlags);
                ISI_fn_vFreeISI(hRLI);
            }
            else
            {
                if ((hBV == NULL) && (hBBox == NULL))
                    FUN_00416870(_hVpt, hVS, &stCenter, _lDrawMask);
                else
                    GLI_lSendVisualSetToViewportBV2(_hVpt, hVS, &stCenter, xRadius, _lDrawMask);
            }
        }
        else
        {
            if ((hBV == NULL) && (hBBox == NULL))
                FUN_00416870(_hVpt, hVS, &stCenter, _lDrawMask);
            else
                GLI_lSendVisualSetToViewportBV2(_hVpt, hVS, &stCenter, xRadius, _lDrawMask);
        }
    }
    else if( ulType == HIE_C_ulIPO )
    {
        hBV = PO_fn_hGetBoundingVolume(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
        MTH3D_M_vCopyVector(&stCenter, COL_fn_pGetMinPointOfParallelBox(hBV));
        xRadius = COL_fn_xGetRadiusOfBoundingSphere(hBV);
        hIPO = HIE_fn_hGetSuperObjectObject(_hSprObj);
        GLI_g_hCurrentIPO = hIPO;
        GLI_g_lDrawPriority = _hSprObj->lDisplayPrioriry;
        hRLI = IPO_fn_hGetRadiosity(hIPO);
        IPO_fn_vComputeRadiosity(hIPO);
        GLI_lSendVisualSetToViewportWithRLI2(_hVpt, PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj))), &stCenter, _lDrawMask, hRLI);
    }
    else if( ulType == HIE_C_ulIPO_Mirror )
    {
        if (bViewingInMirror)
        {
            hBV = PO_fn_hGetBoundingVolume(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            MTH3D_M_vCopyVector(&stCenter, COL_fn_pGetMinPointOfParallelBox(hBV));
            xRadius = COL_fn_xGetRadiusOfBoundingSphere(hBV);
            hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(_hSprObj));
            GLI_fn_vDrawMirror(1);
            GLI_lSendVisualSetToViewportWithRLI2(_hVpt, PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj))), &stCenter, _lDrawMask, hRLI);
            GLI_fn_vDrawMirror(0);
        }
    }
    else if (ulType & (HIE_C_ulEDT_Geometric | HIE_C_ulSpecialEffect))
    {
        GLI_xSendObjectToViewportWithLights(_hVpt, HIE_fn_hGetSuperObjectObject(_hSprObj), _lDrawMask);
    }
    else if (ulType & 0x80000)
    {
        GLI_g_lUnknown5C0250 = 1;
        GLI_xSendObjectToViewportWithLights(_hVpt, *(ACP_tdxHandleOfObject *)HIE_fn_hGetSuperObjectObject(_hSprObj), _lDrawMask);
        GLI_g_lUnknown5C0250 = 0;
    }

    GLI_vSetGlobalAlpha( fGlobalAlphaTemp );
}
