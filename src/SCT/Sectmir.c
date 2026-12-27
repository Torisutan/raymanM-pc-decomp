#include "SND/SND.h"
#include "GLI/light.h"
#include "SPO.h"
#include "HIE/HieSpObj.h"
#include "GLI.h"
#include "GLI/send.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GLI/Camera.h"
#include "GLI/Object.h"
#include "POS.h"
#include "AGO/AGO.h"
#include "SPO/HieMtStk.h"
#include "SPO/HieExt.h"
#include "GLD/GLD_Pub.h"
#include "SPO/HieDraw.h"
#include "GEO.h"
#include "SCT/Sector.h"
#include "SCT/Specif/PC_Sectmir.h"
#include "SCT/SectExt.h"
#include "MTH/MTH3D.h"
#include "GEO/GeoObj.h"
#include "GEO/Culling.h"
#include "GAM/GameEng.h"
#include <stdlib.h>
#include "IPO/IPOFunct.h"
#include "PO/POProto.h"
#include "Mat/MatPriv.h"

void __cdecl SCT_fn_vGetSymMatrixOfCameraInMirror(POS_tdstCompletePosition *_p_stSourceMatrix,
                                            POS_tdstCompletePosition *_p_stMirrorMatrix,
                                            MTH3D_tdstVector         *_p_stReflectedPoint,
                                            MTH3D_tdstVector         *_p_stPlaneNormal,
                                            MTH3D_tdstVector         *_p_stPlanePoint)
{
    POS_tdstCompletePosition stInvSource;
    POS_tdstCompletePosition stReflection;
    POS_tdstCompletePosition stTmp;
    MTH3D_tdstVector         stReflected;
    MTH_tdxReal              t;
    MTH3D_tdstVector         stTrans;
    MTH3D_tdstMatrix         stSymmetry;
    MTH_tdxReal              xXX, xYY, xZZ, xXY, xXZ, xYZ;

    MAT_fn_vSetIdentity(&stInvSource);
    MAT_fn_vInvert(&stInvSource, _p_stSourceMatrix);
    MAT_fn_vSetIdentity(&stReflection);

    xXX = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xX)));
    xYY = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xY, _p_stPlaneNormal->xY)));
    xZZ = MTH_M_xSub(MTH_C_ONE, MTH_M_xMul(MTH_C_2, MTH_M_xMul(_p_stPlaneNormal->xZ, _p_stPlaneNormal->xZ)));
    xXY = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xY), -2.0f);
    xXZ = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xX, _p_stPlaneNormal->xZ), -2.0f);
    xYZ = MTH_M_xMul(MTH_M_xMul(_p_stPlaneNormal->xY, _p_stPlaneNormal->xZ), -2.0f);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_0, xXX, xXY, xXZ);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_1, xXY, xYY, xYZ);
    MTH3D_M_vSetVectorElements(&stSymmetry.stCol_2, xXZ, xYZ, xZZ);
    MAT_fn_vSetRotationVectors(&stReflection, &stSymmetry.stCol_0, &stSymmetry.stCol_1, &stSymmetry.stCol_2);

    MTH3D_M_vCopyVector(&stTrans, POS_fn_p_stGetTranslationVector(&stInvSource));
    MTH3D_M_vSubVector(&stReflected, &stTrans, _p_stPlanePoint);
    t = MTH_M_xMul(MTH3D_M_xDotProductVector(&stReflected, _p_stPlaneNormal), -2.0f);
    MTH3D_M_vMulScalarVector(&stReflected, t, _p_stPlaneNormal);
    MTH3D_M_vAddVector(&stReflected, &stReflected, &stTrans);

    stTmp = stInvSource;
    MAT_fn_vCompose(&stInvSource, &stReflection, &stTmp);
    POS_fn_vSetTranslationVector(&stInvSource, &stReflected);
    MTH3D_M_vCopyVector(_p_stReflectedPoint, &stReflected);

    MAT_fn_vSetIdentity(_p_stMirrorMatrix);
    MAT_fn_vInvert(_p_stMirrorMatrix, &stInvSource);
}

void FUN_0053ceb0(HIE_tdstSuperObject* _hCamera, float _xX, float _xY, float _xZ)
{
    MTH3D_tdstVector stPosition;

    fn_vReputCharacterSuperObjectAtTheWorld(_hCamera);
    MTH3D_M_vSetVectorElements(&stPosition, _xX, _xY, _xZ);
    {
        MAT_tdstTransformation* hMatrix = _hCamera->hLocalMatrix;

        if (hMatrix->eType == 1)
            hMatrix->eType = 2;
        MTH3D_M_vCopyVector((MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_3, &stPosition);
        hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
    }
    MAT_fn_vCompose(_hCamera->hGlobalMatrix, _hCamera->hFatherDyn->hGlobalMatrix, _hCamera->hLocalMatrix);
}

void SCT_fn_vFindAllMirrorsInVisibleSector(GLD_tdstViewportAttributes* _p_stVpt, HIE_tdstSuperObject* _hSprObjSector, HIE_tdstSuperObject** p_hHandleOfMirror, GEO_tdstGeometricObject** p_hHandleOfGometricMirror, HIE_tdstSuperObject** p_hSectorOfMirror, short* p_shNbOfMirrors)
{
    SECT_tdstListOfSOSectorsInGraphicInteraction* hGraphicElement;
    short xI;
    short i;
    short shTempNbOfMirrors;
    SECT_tdstSector* p_stSector;

    *p_shNbOfMirrors = 0;

    if (!(_hSprObjSector->lDrawModeMask & 0x10000000))
        HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, _hSprObjSector, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

    for (i = 0; i < *p_shNbOfMirrors; i++)
        p_hSectorOfMirror[i] = _hSprObjSector;

    p_stSector = (SECT_tdstSector*)_hSprObjSector->hLinkedObject.p_stSector;
    xI = (short)LST2_M_StaticGetNumberOfElements(&p_stSector->stListOfSectorsInGraphicInteraction);
    for (hGraphicElement = LST2_M_StaticGetFirstElement(&p_stSector->stListOfSectorsInGraphicInteraction); xI > 0; xI--, hGraphicElement = LST2_M_StaticGetNextElement(hGraphicElement))
    {
        shTempNbOfMirrors = *p_shNbOfMirrors;
        if (!(hGraphicElement->hPointerOfSectorSO->lDrawModeMask & 0x10000000))
            HIE_fn_hFindAllMirrorsInHierarchy(_p_stVpt, hGraphicElement->hPointerOfSectorSO, p_hHandleOfMirror, p_hHandleOfGometricMirror, p_shNbOfMirrors, 6);

        for (i = shTempNbOfMirrors; i < *p_shNbOfMirrors; i++)
            p_hSectorOfMirror[i] = hGraphicElement->hPointerOfSectorSO;
    }
}

/* 0x0053CF20 */
int fn_iZCompare(void* arg1, void* arg2)
{
    float x;
    x = ((MTH3D_tdstVector*)arg2)->xZ -
        ((MTH3D_tdstVector*)arg1)->xZ;
    return x;
}

extern unsigned char GAM_MultiVP_fn_ucGetNumberOfPlayers(void);
extern void FUN_00424670(void);
extern void FUN_00424860(void);
extern struct GLI_tdstTexture_ *FUN_004248A0(void);
extern void GEO_vGetFaceOfIndexedTriangles(GEO_tdstGeometricObject *hObject, short hElement, short xIndexOfFace, short *p_xPoint1, short *p_xPoint2, short *p_xPoint3);
extern long FUN_0050CD80(ACP_tdxHandleOfObject hObject, ACP_tdxHandleOfElement hElement);
extern void FUN_0040D980(GLD_tdstViewportAttributes *pstViewAttrib);
extern void FUN_004141A0(void);
extern void FUN_0040E390(long, long, long, long);
extern ACP_tdxHandleOfMaterial FUN_0050F180(ACP_tdxHandleOfObject hObject, ACP_tdxIndex xElement, ACP_tdxIndex xIndex);
extern struct GLI_tdstTexture_ *FUN_00415490(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
extern unsigned long FUN_00415550(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex);
extern void GLI_vGetVisualSetLOD(GEO_tdxHandleToVisualSet p_stVisualSet, long lNumberOfLodToGet, MTH_tdxReal *p_xThreshold, GEO_tdstGeometricObject **h_stObject);
unsigned char g_bMirrorOnly = 0;
extern HIE_tdstSuperObject *CAM_fn_hGetActiveCamera(long _lViewportNumber);
extern HIE_tdstSuperObject *GAM_fn_hGetCurrentSector(HIE_tdstSuperObject *_hCharacter);
extern HIE_tdstSuperObject *fn_hGetPortalCamera(IPO_tdxHandleToInstanciatedPhysicalObject _hIPO);
unsigned long SCT_g_ulDisplayingAgos = 0;
extern unsigned char bViewingInMirror;

void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(MTH3D_tdstVector* _p_stAbsolutePositionOfCamera, GLD_tdhDevice _hDevice, GLD_tdhViewport _hViewport, struct GLD_tdstViewportAttributes_* _p_stVpt, HIE_tdstSuperObject* _hSprObjSector, long _lDrawMask)
{
    HIE_tdstSuperObject* hHandleOfMirror[6];
    HIE_tdstSuperObject* hSectorOfMirror[6];
    short shNbOfMirror;
    unsigned char p_bIDrawTheMirror[6];
    char bRejected[6];
    short i;
    GEO_tdstGeometricObject* p_hHandleOfGeometricMirror[6];
    MTH3D_tdstVector stNormalOfMirror;
    MTH3D_tdstVector stPointOfMirror;
    MAT_tdstTransformation* p_hGlobalMatrixOfMirror[6];
    MTH3D_tdstVector stI;
    MTH3D_tdstVector stGlobalPositionOfSymCamera;
    MAT_tdstTransformation stTransMatrix;
    GLI_tdstCamera stSymCam;
    GLI_tdstCamera stCopyCam;
    GLI_tdstCamera* p_stCpyCam;
    float xWaterDistance;
    GLD_tdstDeviceAttributes stDevAttrib;
    HIE_tdstSuperObject* hSprObjPortalSector;
    MTH3D_tdstVector stPreviousICam;
    MTH3D_tdstVector stPreviousJCam;
    MTH3D_tdstVector stPreviousKCam;
    MTH3D_tdstVector stPreviousPos = { 0.0f, 0.0f, 0.0f };
    HIE_tdstSuperObject* hMainCamera;
    HIE_tdstSuperObject* hPortalCamera;
    IPO_tdxHandleToInstanciatedPhysicalObject hMirrorIPO;
    unsigned char bTVMode;
    MTH3D_tdstVector stVector;
    unsigned long dwClipLeft, dwClipRight, dwClipTop, dwClipBottom;

    hMainCamera = CAM_fn_hGetActiveCamera(0);
    hMirrorIPO = NULL;
    bTVMode = 0;
    GEO_fn_vComputeCameraParametersForCulling(_p_stVpt, fn_xGetSectorZFar(_hSprObjSector));
    if (GLI_cGlobalFogIsOn)
    {
        GLI_vSetFog2(GLI_xFogBlendNear, GLI_xFogNear, GLI_xFogBlendFar, GLI_xFogFar, GLI_xFogInfinite, &GLI_stFogColor);
        GLI_vFogOn();
    }

    if (GAM_MultiVP_fn_ucGetNumberOfPlayers() >= 2)
        shNbOfMirror = 0;
    else
        SCT_fn_vFindAllMirrorsInVisibleSector(_p_stVpt, _hSprObjSector, hHandleOfMirror, p_hHandleOfGeometricMirror, hSectorOfMirror, &shNbOfMirror);

    if (shNbOfMirror)
    {
        dwClipLeft = _p_stVpt->dwClipLeftInPix;
        dwClipRight = _p_stVpt->dwClipRightInPix;
        dwClipTop = _p_stVpt->dwClipTopInPix;
        dwClipBottom = _p_stVpt->dwClipBottomInPix;
        for (i = 0; i < shNbOfMirror; i++)
            bRejected[i] = 0;

        GLD_bGetDeviceAttributes(_hDevice, &stDevAttrib);
        for (i = 0; i < 1; i++)
        {
            p_bIDrawTheMirror[i] = 1;
            p_hGlobalMatrixOfMirror[i] = hHandleOfMirror[i]->hGlobalMatrix;
            GEO_vGetPointOfObject(p_hHandleOfGeometricMirror[i], &stVector, 0);
            MAT_fn_vApplyOnVertex(&stPointOfMirror, p_hGlobalMatrixOfMirror[i], &stVector);
            GEO_vGetNormalOfGeometricObjectElement(p_hHandleOfGeometricMirror[i], 0, 0, &stVector);
            stTransMatrix = *p_hGlobalMatrixOfMirror[i];
            MAT_fn_vRemoveScale(&stTransMatrix, &stTransMatrix);
            MAT_fn_vApplyOnVector(&stNormalOfMirror, &stTransMatrix, &stVector);
            MTH3D_M_vSubVector(&stI, _p_stAbsolutePositionOfCamera, &stPointOfMirror);
            if (MTH3D_M_xDotProductVector(&stI, &stNormalOfMirror) < 0.0f)
                p_bIDrawTheMirror[i] = 0;

            if (p_bIDrawTheMirror[i])
            {
                hMirrorIPO = hHandleOfMirror[i]->hLinkedObject.p_stInstanciatedPhysicalObject;
                hPortalCamera = fn_hGetPortalCamera(hMirrorIPO);
                if (!hPortalCamera)
                {
                    GLI_xGetViewportCamera(_hDevice, _hViewport, &p_stCpyCam);
                    GLI_vCopyCamera(&stSymCam, p_stCpyCam);
                    GLI_vCopyCamera(&stCopyCam, p_stCpyCam);
                    GLI_xGetCameraMatrix(&stSymCam, &stTransMatrix);
                    SCT_fn_vGetSymMatrixOfCameraInMirror(&stTransMatrix, &stTransMatrix, &stGlobalPositionOfSymCamera, &stNormalOfMirror, &stPointOfMirror);
                    GLI_xSetCameraMatrix(&stSymCam, &stTransMatrix);
                    GLI_xSetViewportCamera(_hDevice, _hViewport, &stSymCam);
                    if (!GLI_vAdjustCameraToMirror(p_hHandleOfGeometricMirror[i], p_hGlobalMatrixOfMirror[i], &stTransMatrix, &stSymCam, _p_stVpt, _lDrawMask))
                        bRejected[i] = 1;
                    GLI_xAdjustCameraToViewport2(&stDevAttrib, _p_stVpt, &stSymCam);
                    if (!GLI_vAdjustCameraToMirror(p_hHandleOfGeometricMirror[i], p_hGlobalMatrixOfMirror[i], &stTransMatrix, &stSymCam, _p_stVpt, _lDrawMask))
                        bRejected[i] = 1;
                    GLI_xAdjustCameraToViewport2(&stDevAttrib, _p_stVpt, &stSymCam);
                    GEO_fn_vComputeCameraParametersForCulling(_p_stVpt, fn_xGetSectorZFar(_hSprObjSector));
                    FUN_0040D980(_p_stVpt);
                    if (!bRejected[i])
                    {
                        SECT_tdstSector* hSectorObject;

                        hSectorObject = hSectorOfMirror[i]->hLinkedObject.p_stSector;
                        if (p_hHandleOfGeometricMirror[i]->xNbElements != 1)
                            GLI_vSetWaterplaneOff();
                        else
                        {
                            xWaterDistance = MTH3D_M_xDotProductVector(&stPointOfMirror, &stNormalOfMirror);
                            GLI_vSetWaterplane(_p_stVpt, &stNormalOfMirror, xWaterDistance);
                        }
                        if (hSectorObject->xVirtual)
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, _hSprObjSector, _lDrawMask + 0xFDF00000);
                        else
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, hSectorOfMirror[i], _lDrawMask + 0xFDF00000);
                        SCT_g_ulDisplayingAgos = 1;
                        AGO_vProcessAllParts(_p_stVpt);
                        SCT_g_ulDisplayingAgos = 0;
                    }
                }
                else
                {
                    MAT_tdstTransformation* hMatrix;
                    MTH3D_tdstVector stICam;
                    MTH3D_tdstVector stJCam;
                    MTH3D_tdstVector stKCam;

                    bTVMode = ((unsigned char)fn_ulStandardGameGetCustomBitsSO(hPortalCamera) >> 2) & 1;
                    GLI_xGetViewportCamera(_hDevice, _hViewport, &p_stCpyCam);
                    hMatrix = hMainCamera->hGlobalMatrix;
                    POS_fn_vGetTranslationVector(hMatrix, &stPreviousPos);
                    MTH3D_M_vCopyVector(&stPreviousICam, (MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_0);
                    MTH3D_M_vCopyVector(&stPreviousJCam, (MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_1);
                    MTH3D_M_vCopyVector(&stPreviousKCam, (MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_2);
                    if (!bTVMode)
                    {
                        short idxPt1;
                        short idxPt2;
                        short idxPt3;
                        short idxPt[12];
                        short xNbFaces;
                        short k;
                        short kk;
                        MTH3D_tdstVector stVect1;
                        MTH3D_tdstVector stVect2;
                        MTH3D_tdstVector stNormal;
                        MTH3D_tdstVector stPoint[12];
                        MAT_tdstTransformation stMirrorMatrix;
                        MAT_tdstTransformation stTmpMatrix;
                        float fDot;

                        xNbFaces = FUN_0050CD80(p_hHandleOfGeometricMirror[i], 0);
                        for (k = 0; k < 12; k++)
                            idxPt[k] = 0;
                        for (k = 0; k < xNbFaces; k++)
                        {
                            GEO_vGetFaceOfIndexedTriangles(p_hHandleOfGeometricMirror[i], 0, k, &idxPt1, &idxPt2, &idxPt3);
                            idxPt[idxPt1] = 1;
                            idxPt[idxPt2] = 1;
                            idxPt[idxPt3] = 1;
                        }
                        for (kk = 0, k = 0; k < 12; k++)
                        {
                            if (idxPt[k])
                                GEO_vGetPointOfObject(p_hHandleOfGeometricMirror[i], &stPoint[kk++], k);
                        }
                        qsort(stPoint, kk, sizeof(MTH3D_tdstVector), (int (__cdecl *)(const void*, const void*))fn_iZCompare);
                        MTH3D_M_vSubVector(&stVect1, &stPoint[1], &stPoint[0]);
                        fDot = MTH3D_M_xDotProductVector(&stVect1, &stPreviousICam);
                        if (fDot < 0.0f)
                        {
                            MTH3D_M_vSubVector(&stVect1, &stPoint[1], &stPoint[0]);
                        }
                        else
                        {
                            MTH3D_M_vSubVector(&stVect1, &stPoint[0], &stPoint[1]);
                        }
                        MTH3D_M_vNormalizeVector(&stVect1, &stVect1);
                        GEO_vGetNormalOfGeometricObjectElement(p_hHandleOfGeometricMirror[i], 0, 0, &stNormal);
                        MTH3D_M_vCrossProductVector(&stVect2, &stVect1, &stNormal);
                        MTH3D_M_vNormalizeVector(&stVect2, &stVect2);
                        MAT_fn_vSetIdentity(&stMirrorMatrix);
                        MAT_fn_vSetRotationVectors(&stMirrorMatrix, &stVect1, &stNormal, &stVect2);
                        if (fDot < 0.0f)
                            POS_fn_vSetTranslationVector(&stMirrorMatrix, &stPoint[0]);
                        else
                            POS_fn_vSetTranslationVector(&stMirrorMatrix, &stPoint[1]);
                        stTransMatrix = *hPortalCamera->hGlobalMatrix;
                        MAT_fn_vInvert(&stTmpMatrix, &stMirrorMatrix);
                        MAT_fn_vApplyOnVertex(&stGlobalPositionOfSymCamera, &stTmpMatrix, &stPreviousPos);
                        MAT_fn_vApplyOnVertex(&stGlobalPositionOfSymCamera, &stTransMatrix, &stGlobalPositionOfSymCamera);
                        MAT_fn_vCompose(&stTmpMatrix, &stMirrorMatrix, hMatrix);
                        MAT_fn_vCompose(&stTransMatrix, &stTransMatrix, &stTmpMatrix);
                        MTH3D_M_vCopyVector(&stICam, (MTH3D_tdstVector*)&stTransMatrix.stTransformMatrix.stCol_0);
                        MTH3D_M_vCopyVector(&stJCam, (MTH3D_tdstVector*)&stTransMatrix.stTransformMatrix.stCol_1);
                        MTH3D_M_vCopyVector(&stKCam, (MTH3D_tdstVector*)&stTransMatrix.stTransformMatrix.stCol_2);
                    }
                    else
                    {
                        FUN_00424670();
                        POS_fn_vGetTranslationVector(hPortalCamera->hGlobalMatrix, &stGlobalPositionOfSymCamera);
                        hMatrix = hPortalCamera->hGlobalMatrix;
                        MTH3D_M_vCopyVector(&stICam, (MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_0);
                        MTH3D_M_vCopyVector(&stJCam, (MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_1);
                        MTH3D_M_vCopyVector(&stKCam, (MTH3D_tdstVector*)&hMatrix->stTransformMatrix.stCol_2);
                    }
                    FUN_0053ceb0(hMainCamera, stGlobalPositionOfSymCamera.xX, stGlobalPositionOfSymCamera.xY, stGlobalPositionOfSymCamera.xZ);
                    fn_v_SetRotationOneCharacterImmediateTeleportation(hMainCamera, &stICam, &stJCam, &stKCam);
                    CAM_fn_vActualizeAViewport(0);
                    FUN_0040D980(_p_stVpt);
                    hSprObjPortalSector = GAM_fn_hGetCurrentSector(hPortalCamera);
                    {
                        SECT_tdstSector* hSectorObject;

                        hSectorObject = hSprObjPortalSector->hLinkedObject.p_stSector;
                        if (hSectorObject->xVirtual)
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, hSprObjPortalSector, _lDrawMask + 0xFDF00000);
                        else
                            SCT_fn_vSendSectorWhereIAmToViewport(&stGlobalPositionOfSymCamera, _p_stVpt, hSprObjPortalSector, _lDrawMask + 0xFF000000);
                    }
                    if (bTVMode)
                        FUN_00424860();
                    SCT_g_ulDisplayingAgos = 1;
                    AGO_vProcessAllParts(_p_stVpt);
                    SCT_g_ulDisplayingAgos = 0;
                }

                _p_stVpt->dwClipLeftInPix = dwClipLeft;
                _p_stVpt->dwClipRightInPix = dwClipRight;
                _p_stVpt->dwClipTopInPix = dwClipTop;
                _p_stVpt->dwClipBottomInPix = dwClipBottom;
                if (!bRejected[i])
                {
                    if (p_hHandleOfGeometricMirror[i]->xNbElements != 1)
                        GLI_vSetWaterplaneOn();
                    GLI_xSendListToViewport(_p_stVpt);
                    FUN_004141A0();
                    FUN_0040E390(0, 0, 0, 0);
                }
                if (!hPortalCamera)
                {
                    GLI_vCopyCamera(p_stCpyCam, &stCopyCam);
                    GLI_xSetViewportCamera(_hDevice, _hViewport, p_stCpyCam);
                    GEO_fn_vComputeCameraParametersForCulling(_p_stVpt, fn_xGetSectorZFar(_hSprObjSector));
                    FUN_0040D980(_p_stVpt);
                }
                else
                {
                    FUN_0053ceb0(hMainCamera, stPreviousPos.xX, stPreviousPos.xY, stPreviousPos.xZ);
                    fn_v_SetRotationOneCharacterImmediateTeleportation(hMainCamera, &stPreviousICam, &stPreviousJCam, &stPreviousKCam);
                    CAM_fn_vActualizeAViewport(0);
                    FUN_0040D980(_p_stVpt);
                }
            }
        }

        for (i = 0; i < shNbOfMirror; i++)
        {
            if (!bRejected[i])
            {
                bViewingInMirror = 1;
                GLI_vWaterplaneDisable2DSinus();
                HIE_fn_bInitCameraMatrixStack(_p_stVpt);
                HIE_fn_vPushMatrix(hHandleOfMirror[i]);
                HIE_fn_vPushOnCameraMatrixStack(hHandleOfMirror[i]);
                SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(_p_stVpt, hSectorOfMirror[i]);
                SECT_fn_vSendFogToViewport(_p_stVpt, hSectorOfMirror[i]);
                if (bTVMode)
                {
                    GEO_tdxHandleToVisualSet hVisualSet;
                    GEO_tdstGeometricObject* hObject;
                    MTH_tdxReal xThreshold;
                    ACP_tdxHandleOfMaterial hMaterial;
                    struct GLI_tdstTexture_* p_stTexture;
                    unsigned long ulTextureOp;

                    hVisualSet = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(hMirrorIPO));
                    GLI_vGetVisualSetLOD(hVisualSet, 0, &xThreshold, &hObject);
                    hMaterial = FUN_0050F180(hObject, 0, 0);
                    p_stTexture = FUN_00415490(hMaterial, 0);
                    ulTextureOp = FUN_00415550(hMaterial, 0);
                    GLI_xSetMaterialTexture(hMaterial, FUN_004248A0());
                    GLI_Material_fn_lSetTextureOp(hMaterial, 0, 2);
                    fn_vSendOneModuleToViewPort(_p_stVpt, hHandleOfMirror[i], _lDrawMask & 0xF7FFFFFF);
                    GLI_xSendListToViewport(_p_stVpt);
                    GLI_xSetMaterialTexture(hMaterial, p_stTexture);
                    GLI_Material_fn_lSetTextureOp(hMaterial, 0, ulTextureOp);
                }
                else
                    fn_vSendOneModuleToViewPort(_p_stVpt, hHandleOfMirror[i], _lDrawMask & 0xF7FFFFFF);
                GLI_xSendListToViewport(_p_stVpt);
                FUN_004141A0();
                GLI_vClearListOfLightInViewport(_p_stVpt);
                HIE_fn_bPopMatrix();
                HIE_fn_bPopOnCameraMatrixStack();
                bViewingInMirror = 0;
            }
        }
    }

    if (!g_bMirrorOnly)
        SCT_fn_vSendSectorWhereIAmToViewport(_p_stAbsolutePositionOfCamera, _p_stVpt, _hSprObjSector, _lDrawMask);
}
