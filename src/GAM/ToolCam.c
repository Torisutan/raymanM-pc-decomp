#include "GAM.h"
#include <string.h>
#include "GAM/Specif/PC_WinMain.h"
#include "GAM/Actions/cineinfo.h"

#include "SPO.h"
#include "POS.h"

#include "MTH/MTH_flt.h"
#include "GLI/Camera.h"
#include "GLI/Specif/PC_DisplayMode.h"
#include "GAM/Specif/PC_DrawLock.h"

#include "GAM/ToolCam.h"

#include "GAM/ZeMem.h"
#define CAM_p_pGameMallocInHLM(sz)   fnp_vGameMallocInHLM((unsigned int)(sz))
void CAM_fn_vLoadCameraConstants(void);

tdstViewportManagement *CAM_fn_p_stGetViewPortManagement(long lViewport)
{
    if (lViewport > 4 || lViewport < 0)
        return NULL;
    return &g_stEngineStructure.a_hViewportArray[lViewport];
}

HIE_tdstSuperObject *__cdecl CAM_fn_hGetActiveCamera(long _lViewportNumber)
{
	tdxHandleToViewportManagement	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	return (hViewport->hCamera);
}

/* 0x00437710 */
void __cdecl CAM_fn_vAssignCameraToAViewport(long _lViewportNumber, void *_hCamera)
{
	tdxHandleToViewportManagement	hViewport;

	hViewport = CAM_fn_p_stGetViewPortManagement(_lViewportNumber);
	hViewport->hCamera = _hCamera;
	hViewport->bValid = TRUE;
}

void CAM_fn_vInitCameras(void)
{
    long i;
    tdstViewportManagement *p_stViewport;

    CAM_fn_vReInitCameras();
    for (i = 0; i <= 4; i++)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        GLI_xCreateCamera(&p_stViewport->p_stCamera, 0x67);
        GLI_xSetCameraAspectAndRatio(p_stViewport->p_stCamera, 1.5f, 0.75f);
        g_stEngineStructure.a_p_stGameViewportCamera[i] = p_stViewport->p_stCamera;
    }
    CAM_fn_vLoadCameraConstants();
    CAM_fn_vReInitCameras();
}

void CAM_fn_vReInitCameras(void)
{
    long i;
    tdxHandleToNodeCamera p_stNodeCamera;
    tdxHandleToNodeCamera p_stNextNodeCamera;
    tdstViewportManagement *p_stViewport;
    struct tdstInternalStructurCineinfo_ *hIntCineinfo;

    for (i = 0; i <= 4; i++)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        p_stViewport->hTempCamera = NULL;
        p_stViewport->bValid = 0;
    }
    LST2_M_DynamicForEachMovingElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, p_stNextNodeCamera, i)
    {
        if (p_stNodeCamera)
        {
            hIntCineinfo = p_stNodeCamera->p_stSuperObjectCamera->hLinkedObject.p_stCharacter->h_Cineinfo->hInit;
            if (hIntCineinfo->bIsActive && hIntCineinfo->eTypeOfViewport != CAM_e_NoViewport)
                CAM_fn_vAssignCameraToAViewport(hIntCineinfo->eTypeOfViewport, p_stNodeCamera->p_stSuperObjectCamera);
        }
    }
}

/* 0x004377E0 */
ACP_tdxBool __cdecl CAM_fn_bSuperObjectIsACamera(HIE_tdstSuperObject *hSuperObj)
{
    if (hSuperObj->ulTypeOfLinkedObject != HIE_C_ulActor)
        return FALSE;

    if ((struct tdstCineinfo_ *)M_GetMSHandle(hSuperObj,Cineinfo) != NULL)
        return TRUE;
    return FALSE;
}

unsigned char CAM_fn_bCineInfoGetIsDebugCamera(struct tdstInternalStructurCineinfo_ *hIntCineinfo);
HIE_tdxHandleToSuperObject fn_hGetDebugCamera(long index)
{
    tdxHandleToNodeCamera p_stNodeCamera;
    long i;
    long j;
    struct tdstCineinfo_ *hCineinfo;

    j = 0;
    LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, i)
    {
        hCineinfo = M_GetMSHandle(p_stNodeCamera->p_stSuperObjectCamera, Cineinfo);
        if (CAM_fn_bCineInfoGetIsDebugCamera(hCineinfo->hCurrent))
            j++;
        if (j == index)
            return p_stNodeCamera->p_stSuperObjectCamera;
    }
    return NULL;
}

extern unsigned short g_DEMO_KeybTest;
void CAM_fn_vActualizeAViewport(long _lViewport);
void fn_vTreatCameraHierarchy(HIE_tdxHandleToSuperObject hSuperObj, unsigned char bIsActive);
void CAM_fn_vCameraManagement(void)
{
    struct tdstInternalStructurCineinfo_ *hIntCineinfo;
    HIE_tdxHandleToSuperObject hCamera;
    tdxHandleToNodeCamera p_stNodeCamera;
    long i;
    tdstViewportManagement *p_stViewport;

    if (g_DEMO_KeybTest != 2)
    {
        LST2_M_DynamicForEachElementOf(&g_stEngineStructure.hCameraList, p_stNodeCamera, i)
        {
            if (p_stNodeCamera)
            {
                hCamera = p_stNodeCamera->p_stSuperObjectCamera;
                hIntCineinfo = (M_GetMSHandle(hCamera, Cineinfo)->ucVolIAFlags & 1) ? M_GetMSHandle(hCamera, Cineinfo)->hWork : M_GetMSHandle(hCamera, Cineinfo)->hCurrent;
                if (hIntCineinfo->bIsActive || hIntCineinfo->eTypeOfViewport != CAM_e_NoViewport)
                {
                    if (hIntCineinfo->eTypeOfViewport != CAM_e_NoViewport)
                        fn_vTreatCameraHierarchy(hCamera, TRUE);
                    else
                        fn_vTreatCameraHierarchy(hCamera, FALSE);
                }
            }
        }
    }
    for (i = 3; i >= 0; i--)
    {
        p_stViewport = CAM_fn_p_stGetViewPortManagement(i);
        if (p_stViewport->bValid)
            CAM_fn_vActualizeAViewport(i);
    }
}

unsigned char CAM_fn_bGetMirrorFlag(struct tdstCineinfo_* _hCineinfo);
void MAT_fn_vInvertRotation(MAT_tdstTransformation* _hDst, MAT_tdstTransformation* _hSrc);
void GEO_fn_vComputeCameraParametersForCulling(GLD_tdstViewportAttributes *p_stVpt, MTH_tdxReal _xZFar);
void CAM_fn_vActualizeAViewport(long _lViewport)
{
    tdstViewportManagement *p_stViewport;
    HIE_tdxHandleToSuperObject hCamera;
    MTH3D_tdstVector K;
    MTH3D_tdstVector J;
    MTH_tdxReal xFocal;
    MTH_tdxReal xAngle;
    MTH_tdxReal xRatio;
    MAT_tdstTransformation stMatrix;
    GLI_tdstCamera *p_Camera;
    MAT_tdstTransformation *p_stGlobalMatrix;

    p_stViewport = CAM_fn_p_stGetViewPortManagement(_lViewport);
    hCamera = p_stViewport->hCamera;
    if (hCamera)
    {
        MTH3D_tdstVector I;
        p_stGlobalMatrix = hCamera->hGlobalMatrix;
        MAT_fn_vGetRotationVectors(p_stGlobalMatrix, &K, &J, &I);
        stMatrix = *p_stGlobalMatrix;
        MTH3D_M_vNegVector(&J, &J);
        MAT_fn_vSetRotationVectors(&stMatrix, &K, &I, &J);
        MAT_fn_vInvertRotation(&stMatrix, &stMatrix);
        p_Camera = p_stViewport->p_stCamera;
        GLI_xSetCameraMatrix(p_Camera, &stMatrix);
        GLI_xGetCameraAspectAndRatio(p_Camera, &xAngle, &xRatio);
        GLI_fn_vSetCameraMirrorMode(p_Camera, CAM_fn_bGetMirrorFlag(M_GetMSHandle(hCamera, Cineinfo)));
        xFocal = M_GetMSHandle(hCamera, Cineinfo)->hWork->xFocal;
        if (MTH_M_bIsNull(xFocal))
            xFocal = M_GetMSHandle(hCamera, Cineinfo)->hCurrent->xFocal;
        if (xFocal != xAngle)
        {
            GLI_xSetCameraAspectAndRatio(p_Camera, xFocal, xRatio);
            GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_lViewport], p_Camera);
            GLI_xAdjustCameraToViewport(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_lViewport], p_Camera);
        }
        else
        {
            GLI_xSetViewportCamera(g_stEngineStructure.hGLDDevice, g_stEngineStructure.a_hGLDViewport[_lViewport], p_Camera);
            GEO_fn_vComputeCameraParametersForCulling(&g_stEngineStructure.a_stViewportAttr[_lViewport], 10000.0f);
        }
    }
}

void CAM_vDisplayInfo(void)
{
}
